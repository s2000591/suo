#include <juce_audio_utils/juce_audio_utils.h>
#include "Bog.h"

namespace {
constexpr const char* ids[]={"peat","water","insects","swarm","wings","bubbles","binding","pace","memory","attack","release","space",
    "grit","fog","erosion","resonance","coupling","activity","acoustic","spectral","modulation","closeup",
    "springtails","beetles","ants","mites","spiders","gain"};
constexpr const char* labels[]={"Turve","Vedenpinta","Hyttyset","Parvi","Korento","Kuplat","Vire","Liike","Muisti","Nousu","Häntä","Sumu",
    "Karheus","Usva","Mureneminen","Yhteisresonanssi","Vuorovaikutus","Levottomuus",
    "Akustinen","Spektraalinen","Modulaatio","Lähikuva","Hyppyhäntäiset","Kovakuoriaiset","Muurahaiset","Sammalpunkit","Hämähäkit","Taso"};
constexpr const char* tips[]={
"Perussävelen paino.","Yläsävelten kirkkaus. Myös modulaatiopyörä avaa pintaa.",
"Kaksi hieman erivireistä siipeä toisen harmonisen ympärillä.","Surviaissääskien yhteinen liike nostaa ylempiä osasäveliä.",
"Lyhyitä valon ja stereokuvan pyyhkäisyjä.","Paineen purkautuminen tuo esiin viidennen osasävelen.",
"Oikealle kääntäessä siipien huojunta pienenee.","Tuulen, korentojen ja veden liikkeen nopeus.",
"Vedenpaineen kertymä ja purkautuminen.","Aika lähes täyteen ääneen.","Aika noin 60 dB vaimenemiseen.",
"Neljän viiveen vaimeneva hajakaiku.",
"Liikkuva painotus aina 18. osasäveleen asti. Perussävel väistyy hieman.",
"Kohinaa soitetun äänen ja sen osasävelten ympärille.",
"Ylä-äänet murenevat kohinaksi eri tahdissa. Kokeile Karheuden kanssa.",
"Korostaa eri koskettimien lähes yhteisiä osasäveliä.",
"Vedenpaine, parvi ja kuplat muuttavat toistensa liikettä.",
"Pieneliöiden liikkumisnopeus. Pintaa kuulee avaamalla jonkin sen kolmesta reitistä.",
"Askeleet ja hypyt herättävät sointuun viritettyjä kohinaresonansseja.",
"Kosteus, syömäjäljet, polut ja painaumat muovaavat osasäveliä.",
"Liike ohjaa kuplia, parvea ja korennon lentoa.",
"Häivyttää pohjan ja nostaa askeleet lähelle. Avaa myös Akustinen.",
"Värähtely voi säikäyttää kokonaisen ryhmän hyppyyn.",
"Painavat askeleet jättävät hitaasti oikenevia painaumia.",
"Etsivät ravintoa ja jättävät kuiville reiteille polkuja.",
"Hitaat laiduntajat jättävät sammaleeseen syömäjälkiä.",
"Väijyvät poluilla. Syöksy pysäyttää hetkeksi kulkijoita.",
"Lähtötaso ennen stereolimitointia."};
constexpr int N=bog::count+1;
static_assert(std::size(ids)==N && std::size(labels)==N && std::size(tips)==N);
using State=juce::AudioProcessorValueTreeState;
juce::String fi(const char* x){return juce::String::fromUTF8(x);}
State::ParameterLayout layout(){
    State::ParameterLayout result;
    // Keep the 0.1 gain at its original host index 12.
    for(int index=0;index<N;index++){
        const int i=index<bog::grit?index:index==bog::grit?bog::count:index-1;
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
    std::atomic<int> program{0},touch{-1};
    juce::SpinLock mapLock;
    bog::Moss::Map map{};
    uint64_t published=0;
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
            // Loading a 0.1 project after a new scene must clear new routes.
            for(int i=bog::grit;i<bog::count;i++){
                if(t.getChildWithProperty("id",ids[i]).isValid())continue;
                juce::ValueTree item("PARAM");
                item.setProperty("id",ids[i],nullptr);
                item.setProperty("value",bog::scenes[0].values[i],nullptr);
                t.appendChild(item,nullptr);
            }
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
        if(int cell=touch.exchange(-1);cell>=0)engine.disturb(cell);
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
        if(published!=engine.mapVersion()){
            juce::SpinLock::ScopedTryLockType lock(mapLock);
            if(lock.isLocked()){engine.readMap(map);published=engine.mapVersion();}
        }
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
    const juce::Colour mint{0xff91d6bb},gold{0xfff0c484},ink{0xff102122},blue{0xff8fcce2};
    const juce::Colour species[5]={juce::Colour{0xffe6f4f4},juce::Colour{0xfffcb762},juce::Colour{0xfff28975},juce::Colour{0xffa4ef83},juce::Colour{0xffd5a5ff}};
    using Moss=bog::Moss;
    Moss::Map map{};
    const juce::Rectangle<int> plot{27,368,224,224};
    void readMap(){
        juce::SpinLock::ScopedLockType lock(synth.mapLock);
        map=synth.map;
    }
    void touch(const juce::MouseEvent& e){
        auto pos=e.getPosition();
        if(plot.contains(pos)){
            auto cell=pos-plot.getPosition();
            synth.touch=Moss::index(cell.x/7,cell.y/7);
        }
    }
    void mouseDown(const juce::MouseEvent& e) override{touch(e);}
    void mouseDrag(const juce::MouseEvent& e) override{touch(e);}
    juce::Colour accent(int i)const{
        if(i==bog::count)return mint;
        if(i>=bog::tails)return species[i-bog::tails];
        if(i>=bog::acoustic)return blue;
        if(i>=bog::grit||(i>=2&&i<=5))return gold;
        return mint;
    }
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
            bool bar=i>=bog::grit;
            k.setSliderStyle(bar?juce::Slider::LinearHorizontal:juce::Slider::RotaryHorizontalVerticalDrag);
            k.setTextBoxStyle(bar?juce::Slider::TextBoxRight:juce::Slider::TextBoxBelow,false,i==bog::count?77:62,19);
            k.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff344a47));
            k.setColour(juce::Slider::rotarySliderFillColourId,accent(i));
            k.setColour(juce::Slider::trackColourId,accent(i).withAlpha(.68f));
            k.setColour(juce::Slider::backgroundColourId,juce::Colour(0xff344a47));
            k.setColour(juce::Slider::thumbColourId,accent(i));
            k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
            k.setTooltip(fi(tips[i])); k.setName(fi(labels[i]));
            addAndMakeVisible(k);
            links[i]=std::make_unique<State::SliderAttachment>(s.state,ids[i],k);
            if(i==bog::attack||i==bog::release)k.setTextValueSuffix(" s");
            if(i==bog::count)k.setTextValueSuffix(" dB");
        }
        readMap();setSize(988,656);startTimerHz(20);
    }
    void timerCallback()override{
        readMap();
        if(!scenes.isPopupActive())scenes.setSelectedId(synth.getCurrentProgram()+1,juce::dontSendNotification);
        repaint(0,0,988,98);repaint(plot);repaint(0,609,555,47);
    }
    void resized()override{
        scenes.setBounds(705,24,248,34);
        for(int i=0;i<bog::grit;i++)knob[i].setBounds(18+i%6*96,128+i/6*105,94,77);
        for(int i=bog::grit;i<bog::acoustic;i++)knob[i].setBounds(741,112+(i-bog::grit)*35,226,28);
        for(int i=bog::acoustic;i<bog::tails;i++)knob[i].setBounds(786,396+(i-bog::acoustic)*36,181,28);
        for(int i=bog::tails;i<bog::count;i++)knob[i].setBounds(418,398+(i-bog::tails)*39,214,28);
        knob[bog::count].setBounds(690,617,277,28);
    }
    void paint(juce::Graphics& g)override{
        g.fillAll(ink);
        const float level=synth.pressure.load();
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff183c40),0,0,juce::Colour(0xff69857b),0,97,false));
        g.fillRect(0,0,988,97);
        g.setColour(gold);g.fillEllipse(485.f,31-level*18,45.f,45.f);
        for(int layer=0;layer<3;layer++){
            juce::Path land;land.startNewSubPath(0,98);
            for(int x=0;x<=988;x+=2){
                float h=69+layer*11+6*std::sin(x*.018f+layer*3)+4*std::cos(.036f*x);
                land.lineTo(float(x),h-std::abs(std::sin(x*14.15f))*float((x*43+layer*23)%15));
            }
            land.lineTo(988,98);land.closeSubPath();
            g.setColour(ink.withAlpha(.35f+.32f*layer));g.fillPath(land);
        }
        constexpr auto left=juce::Justification::centredLeft;
        g.setColour(juce::Colours::ivory);g.setFont(juce::FontOptions(43.f,juce::Font::bold));
        g.drawText("S U O",27,6,170,57,left);
        g.setFont(juce::FontOptions(13.f));
        g.drawText("0.2.0   /   RAHKASAMMAL",173,27,220,24,left);
        g.setColour(mint.withAlpha(.22f));
        g.fillRect(604,111,1,206);g.fillRect(27,337,934,1);
        g.fillRect(648,366,1,224);g.fillRect(27,609,934,1);
        g.setFont(juce::FontOptions(15.f));
        for(int i=0;i<bog::grit;i++){
            g.setColour(accent(i));
            g.drawText(fi(labels[i]),18+i%6*96,106+i/6*105,94,24,juce::Justification::centred);
        }
        for(int i=bog::grit;i<bog::count;i++){
            int y=knob[i].getY();
            g.setColour(juce::Colours::ivory);
            if(i<bog::acoustic)g.drawText(fi(labels[i]),625,y,116,28,left);
            else if(i<bog::tails)g.drawText(fi(labels[i]),672,y,114,28,left);
            else{
                g.drawText(fi(labels[i]),300,y,118,28,left);
                g.setColour(accent(i));g.fillEllipse(281.f,y+10.f,8.f,8.f);
            }
        }
        g.setFont(juce::FontOptions(14.f,juce::Font::bold));
        g.setColour(mint);
        g.drawText("SAMMALEN ASUKKAAT",280,365,286,22,left);
        g.setColour(blue);g.drawText("PINNAN VAIKUTUS",672,365,256,22,left);
        g.setFont(juce::FontOptions(14.f));
        g.setColour(blue.withAlpha(.86f));
        g.drawText("Kosketa tai vedä sammaleella.",672,545,295,21,left);
        g.drawText("Lähikuva tuo askeleet esiin.",672,565,295,21,left);
        for(int i=0;i<Moss::cells;i++){
            auto c=map.field[i];
            auto colour=juce::Colour(0xff525936).interpolatedWith(juce::Colour(0xff184761),c.dew)
                  .interpolatedWith(gold,c.trail*.55f).interpolatedWith(juce::Colours::white,c.wave*.78f);
            g.setColour(colour);
            g.fillRect(plot.getX()+(i%32)*7,plot.getY()+(i/32)*7,7,7);
        }
        int start=0;
        for(int k=0;k<Moss::kinds;k++){
            for(int j=0;j<map.number[k];j++){
                int cell=map.locations[start+j];
                float x=float(plot.getX()+(cell%32)*7),y=float(plot.getY()+(cell/32)*7);
                g.setColour(ink);g.fillEllipse(x,y,7.f,7.f);
                g.setColour(species[k]);g.fillEllipse(x+1,y+1,5.f,5.f);
            }
            start+=Moss::population[k];
        }
        g.setColour(mint.withAlpha(.23f));g.fillRect(147,629,355,4);
        g.setColour(mint);g.fillRect(147,629,int(355*level),4);
        g.drawText("Vedenpaine",29,615,110,34,left);
        g.drawText("Taso",634,615,50,34,left);
    }
};
juce::AudioProcessorEditor* Suo::createEditor(){return new Panel(*this);}
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Suo();}
