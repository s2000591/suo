#include <juce_audio_utils/juce_audio_utils.h>
#include "Bog.h"

namespace {
constexpr const char* ids[]={"peat","water","insects","swarm","wings","bubbles","binding","pace","memory","attack","release","space","gain"};
constexpr const char* labels[]={"Turve","Vedenpinta","Hyttyset","Parvi","Korento","Kuplat","Vire","Liike","Muisti","Nousu","Häntä","Sumu","Taso"};
constexpr const char* tips[]={
"Perussävelen paino.","Yläsävelten kirkkaus. Myös modulaatiopyörä avaa pintaa.",
"Kaksi hieman erivireistä siipeä toisen harmonisen ympärillä.","Surviaissääskien yhteinen liike nostaa ylempiä osasäveliä.",
"Lyhyitä valon ja stereokuvan pyyhkäisyjä.","Paineen purkautuminen tuo esiin viidennen osasävelen.",
"Oikealle kääntäessä siipien huojunta pienenee.","Tuulen, korentojen ja veden liikkeen nopeus.",
"Vedenpaineen kertymä ja purkautuminen.","Aika lähes täyteen ääneen.","Aika noin 60 dB vaimenemiseen.",
"Neljän viiveen vaimeneva hajakaiku.","Lähtötaso ennen stereolimitointia."};
constexpr int N=bog::count+1;
using State=juce::AudioProcessorValueTreeState;
juce::String fi(const char* x){return juce::String::fromUTF8(x);}
State::ParameterLayout layout(){
    State::ParameterLayout result;
    for(int i=0;i<N;i++){
        float lo=0, hi=1;
        if(i==bog::attack){lo=.01f;hi=8;}
        if(i==bog::release){lo=.1f;hi=20;}
        if(i==bog::count){lo=-48;hi=6;}
        juce::NormalisableRange<float> range(lo,hi,.01f);
        if(i==bog::attack||i==bog::release) range.setSkewForCentre(i==bog::attack?1.f:4.f);
        result.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{ids[i],1},fi(labels[i]),range,
           i==bog::count?-3.f:bog::scenes[0].values[i],juce::AudioParameterFloatAttributes().withLabel(
              i==bog::count?"dB":i==bog::attack||i==bog::release?"s":"")));
    }
    return result;
}
class Suo final: public juce::AudioProcessor {
public:
    Suo():AudioProcessor(BusesProperties().withOutput("Out",juce::AudioChannelSet::stereo(),true)){
        for(int i=0;i<N;i++) raw[i]=state.getRawParameterValue(ids[i]);
    }
    State state{*this,nullptr,"SUO",layout()};
    std::atomic<float> pressure{0};
    std::atomic<int> program{0};
    const juce::String getName()const override{return "Suo";}
    bool acceptsMidi()const override{return true;}
    bool producesMidi()const override{return false;}
    bool isMidiEffect()const override{return false;}
    bool hasEditor()const override{return true;}
    juce::AudioProcessorEditor* createEditor()override;
    double getTailLengthSeconds()const override{return 36;}
    int getNumPrograms()override{return int(std::size(bog::scenes));}
    int getCurrentProgram()override{return program.load();}
    const juce::String getProgramName(int i)override{return i>=0&&i<getNumPrograms()?fi(bog::scenes[i].name):juce::String();}
    void changeProgramName(int,const juce::String&)override{}
    void setCurrentProgram(int i)override{
        if(i<0||i>=getNumPrograms())return;
        for(int j=0;j<bog::count;j++){
            auto* p=state.getParameter(ids[j]);
            p->setValueNotifyingHost(p->convertTo0to1(bog::scenes[i].values[j]));
        }
        program.store(i);
    }
    void getStateInformation(juce::MemoryBlock& dest)override{
        auto t=state.copyState();t.setProperty("scene",program.load(),nullptr);
        if(auto xml=t.createXml())copyXmlToBinary(*xml,dest);
    }
    void setStateInformation(const void* data,int bytes)override{
        if(auto xml=getXmlFromBinary(data,bytes);xml&&xml->hasTagName("SUO")){
            auto t=juce::ValueTree::fromXml(*xml);
            state.replaceState(t);program=std::clamp(int(t.getProperty("scene",0)),0,getNumPrograms()-1);
        }
    }
    bool isBusesLayoutSupported(const BusesLayout& b)const override{
        return b.getMainOutputChannelSet()==juce::AudioChannelSet::stereo();
    }
    void sync(){
        bog::Patch next;
        for(int i=0;i<bog::count;i++)next[i]=raw[i]->load();
        engine.set(next);
    }
    void prepareToPlay(double rate,int)override{sync();engine.prepare(float(rate));}
    void releaseResources()override{engine.panic();}
    void processBlock(juce::AudioBuffer<float>& out,juce::MidiBuffer& midi)override{
        juce::ScopedNoDenormals noDenormals;
        out.clear(); if(out.getNumChannels()<2)return;
        sync();
        int at=0;
        const float gain=juce::Decibels::decibelsToGain(raw[bog::count]->load());
        auto until=[&](int end){
            end=std::clamp(end,at,out.getNumSamples());
            if(end>at)engine.render(out.getWritePointer(0,at),out.getWritePointer(1,at),end-at,gain);
            at=end;
        };
        for(auto event:midi){
            if(event.numBytes>3)continue;
            until(event.samplePosition);
            auto m=event.getMessage();
            if(m.isNoteOn()) engine.noteOn(m.getNoteNumber(),m.getFloatVelocity());
            else if(m.isNoteOff())engine.noteOff(m.getNoteNumber());
            else if(m.isAllSoundOff())engine.panic();
            else if(m.isAllNotesOff())engine.releaseAll();
            else if(m.isControllerOfType(64))engine.sustain(m.getControllerValue()>=64);
            else if(m.isPitchWheel())engine.pitch((m.getPitchWheelValue()-8192)/4096.f);
            else if(m.isControllerOfType(1))engine.mod(m.getControllerValue()/127.f);
        }
        until(out.getNumSamples());midi.clear();pressure=engine.reservoir();
    }
private:
    bog::Bog engine;
    std::atomic<float>* raw[N]{};
};

class Panel final:public juce::AudioProcessorEditor, private juce::Timer {
    Suo& synth;
    juce::TooltipWindow help{this,450};
    juce::ComboBox scenes;
    juce::Slider knob[N];
    std::unique_ptr<State::SliderAttachment> links[N];
    const juce::Colour mint{0xff91d6bb},gold{0xfff0c484},ink{0xff102122};
public:
    Panel(Suo& s):AudioProcessorEditor(s),synth(s){
        for(int i=0;i<s.getNumPrograms();i++)scenes.addItem(s.getProgramName(i),i+1);
        scenes.setSelectedId(s.getCurrentProgram()+1,juce::dontSendNotification);
        scenes.onChange=[this]{synth.setCurrentProgram(scenes.getSelectedId()-1);};
        scenes.setColour(juce::ComboBox::backgroundColourId,ink);
        scenes.setColour(juce::ComboBox::outlineColourId,mint.withAlpha(.4f));
        addAndMakeVisible(scenes);
        for(int i=0;i<N;i++){
            auto& k=knob[i];
            k.setSliderStyle(i==bog::count?juce::Slider::LinearHorizontal:juce::Slider::RotaryHorizontalVerticalDrag);
            k.setTextBoxStyle(i==bog::count?juce::Slider::TextBoxRight:juce::Slider::TextBoxBelow,false,78,19);
            k.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff344a47));
            k.setColour(juce::Slider::rotarySliderFillColourId,i>=2&&i<=5?gold:mint);
            k.setColour(juce::Slider::thumbColourId,gold);
            k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
            k.setTooltip(fi(tips[i])); k.setName(fi(labels[i]));
            addAndMakeVisible(k);
            links[i]=std::make_unique<State::SliderAttachment>(s.state,ids[i],k);
            if(i==bog::attack||i==bog::release)k.setTextValueSuffix(" s");
            if(i==bog::count)k.setTextValueSuffix(" dB");
        }
        setSize(806,456);startTimerHz(15);
    }
    void timerCallback()override{
        if(!scenes.isPopupActive())scenes.setSelectedId(synth.getCurrentProgram()+1,juce::dontSendNotification);
        repaint(0,0,806,123);repaint(0,400,410,56);
    }
    void resized()override{
        scenes.setBounds(566,30,209,34);
        for(int i=0;i<bog::count;i++)knob[i].setBounds(18+i%6*129,159+i/6*132,125,94);
        knob[bog::count].setBounds(534,409,243,29);
    }
    void paint(juce::Graphics& g)override{
        g.fillAll(ink);
        const float level=synth.pressure.load();
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff183c40),0,0,juce::Colour(0xff69857b),0,120,false));
        g.fillRect(0,0,806,122);
        g.setColour(gold);g.fillEllipse(413.f,39-level*18,45.f,45.f);
        for(int layer=0;layer<3;layer++){
            juce::Path land;land.startNewSubPath(0,123);
            for(int x=0;x<=806;x+=2){
                float h=81+layer*13+7*std::sin(x*.018f+layer*3)+4*std::cos(.036f*x);
                land.lineTo(float(x),h-std::abs(std::sin(x*14.15f))*float((x*43+layer*23)%17));
            }
            land.lineTo(806,123);land.closeSubPath();
            g.setColour(ink.withAlpha(.35f+.32f*layer));g.fillPath(land);
        }
        g.setColour(juce::Colours::ivory);g.setFont(juce::FontOptions(43.f,juce::Font::bold));
        g.drawText("S U O",29,13,170,57,juce::Justification::left);
        g.setFont(juce::FontOptions(13.f));
        g.drawText("0.1.0   /   AMBIENT",179,33,160,24,juce::Justification::left);
        g.setFont(juce::FontOptions(15.f));
        for(int i=0;i<bog::count;i++){
            g.setColour(i>=2&&i<=5?gold:mint);
            g.drawText(fi(labels[i]),18+i%6*129,135+i/6*132,125,24,juce::Justification::centred);
        }
        g.setColour(mint.withAlpha(.23f));g.fillRect(28,396,750,1);g.fillRect(150,421,232,4);
        g.setColour(mint);g.fillRect(150,421,int(232*level),4);
        g.drawText("Vedenpaine",32,406,110,34,juce::Justification::left);
        g.drawText("Taso",483,406,50,34,juce::Justification::left);
    }
};
juce::AudioProcessorEditor* Suo::createEditor(){return new Panel(*this);}
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Suo();}
