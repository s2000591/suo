#include <juce_audio_utils/juce_audio_utils.h>
#include "Bog.h"

namespace {
constexpr const char* ids[]={"peat","water","insects","swarm","wings","bubbles","binding","pace","memory","attack","release","space",
    "grit","fog","erosion","resonance","coupling","activity","acoustic","spectral","modulation","closeup",
    "springtails","beetles","ants","mites","spiders","separation","sheen",
    "ferocity","cloudberries","cranberries","frogs","recall","freedom","snipe","gain"};
constexpr const char* labels[]={"Turve","Vedenpinta","Hyttyset","Parvi","Korento","Kuplat","Vire","Liike","Muisti","Nousu","Häntä","Sumu",
    "Karheus","Usva","Mureneminen","Yhteisresonanssi","Vuorovaikutus","Levottomuus",
    "Akustinen","Spektraalinen","Modulaatio","Lähikuva","Hyppyhäntäiset","Kovakuoriaiset","Muurahaiset","Sammalpunkit","Hämähäkit","Erottelu","Kajo",
    "Ärhäkkyys","Lakat","Karpalot","Sammakot","Turvemuisti","Vapaus","Taivaanvuohi","Taso"};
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
"Erottaa kerrokset stereokuvassa. Turve pysyy lähellä keskustaa.",
"Lisää hienovaraisesti oktaaveja ja ohuita ylä-ääniä aina 32. osasäveleen asti.",
"Kohinaa ja pehmeää säröä. Sävelet ja suon liike pysyvät samoina.",
"Kypsyvät lakat tuovat lämpöä toiseen ja neljänteen osasäveleen.",
"Hitaammin kypsyvät karpalot lisäävät korkeita, kirkkaita osasäveliä.",
"Kosteus ja hyönteiset kutsuvat esiin sykkiviä kurnahduksia.",
"Soitetut sävelet painuvat turpeeseen ja palaavat myöhemmin haamuina.",
"Vasemmalla eläimet elävät soitetuissa sävelissä. Oikealla niillä on omat äänensä ja suo soi myös ilman koskettimia.",
"Soidinlennon syöksyt. Vapaus määrää, seuraako hurina soitettuja säveliä.",
"Lähtötaso ennen stereolimitointia."};
constexpr int N=bog::count+1;
static_assert(std::size(ids)==N && std::size(labels)==N && std::size(tips)==N);
using State=juce::AudioProcessorValueTreeState;
juce::String fi(const char* x){return juce::String::fromUTF8(x);}
constexpr const char* sourceName[]={"Hyttyset","Parvi","Korento","Kuplat","Hyppyhäntäiset",
                                     "Kovakuoriaiset","Muurahaiset","Sammalpunkit","Hämähäkit","Sammakot","Taivaanvuohi","Haamut"};
constexpr const char* sourceId[]={"mosquito","midges","dragonfly","gas","springtail","beetle","ant","mite","spider","frog","snipeDive","ghost"};
static_assert(std::size(sourceName)==bog::stems && std::size(sourceId)==bog::stems);
enum Channel { trim, rotation, depth, soloOut, columns };
const char* const suffix[]={"Gain","Angle","Depth","Aux"};
const char* const heading[]={"Taso","Suunta","Etäisyys","Oma lähtö"};
juce::String channelId(int k,int col){return juce::String(sourceId[k])+suffix[col];}
State::ParameterLayout layout(){
    State::ParameterLayout result;
    // Keep the 0.1 gain at its original host index 12.
    for(int index=0;index<=bog::ferocity;index++){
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
    result.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"phones",1},"Kuuloke-3D",false));
    result.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"visits",1},"Naamatusten",0.f,1.f,0.f));
    auto addStrip=[&](int k){for(int col=0;col<columns;col++){
        juce::ParameterID id{channelId(k,col),1};
        auto title=fi(sourceName[k])+" / "+fi(heading[col]);
        if(col==soloOut)result.add(std::make_unique<juce::AudioParameterBool>(id,title,false));
        else{
            juce::NormalisableRange<float> range(0.f,1.f,.01f);
            if(col==rotation)range={-180.f,180.f,1.f};
            if(col==trim)range={0.f,2.f,.01f};
            result.add(std::make_unique<juce::AudioParameterFloat>(id,title,range,col==trim?1.f:col==rotation?0.f:.5f));
        }
    }};
    for(int k=0;k<bog::residents;k++)addStrip(k);
    // 0.4 controls follow the existing mixer. No earlier parameter index moves.
    for(int i=bog::ferocity;i<bog::count;i++){
        result.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{ids[i],1},
                   fi(labels[i]),juce::NormalisableRange<float>(0.f,1.f,.01f),0.f));
    }
    // 0.5 sources come last for the same reason.
    for(int k=bog::residents;k<bog::stems;k++)addStrip(k);
    return result;
}
class Suo final: public juce::AudioProcessor {
public:
    static BusesProperties buses(){
        BusesProperties properties;
        properties.addBus(false,"Main",juce::AudioChannelSet::stereo(),true);
        for(auto name:sourceName)properties.addBus(false,fi(name),juce::AudioChannelSet::stereo(),false);
        return properties;
    }
    Suo():AudioProcessor(buses()){
        phones=state.getRawParameterValue("phones");
        visits=state.getRawParameterValue("visits");
        for(int k=0;k<bog::stems;k++){
            level[k]=0;
            for(int col=0;col<columns;col++)channel[k][col]=state.getRawParameterValue(channelId(k,col));
        }
        for(int i=0;i<N;i++) raw[i]=state.getRawParameterValue(ids[i]);
    }
    State state{*this,nullptr,"SUO",layout()};
    std::atomic<float> pressure{0},level[bog::stems]{};
    std::atomic<int> call{-1},guest{-1},ports{0};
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
    double getTailLengthSeconds()const override{
        // Free animals and ghosts sound without notes. Do not let a host suspend them.
        const bool endless=raw[bog::freedom]->load()+raw[bog::recall]->load()+raw[bog::snipe]->load()>0;
        return endless?std::numeric_limits<double>::infinity():36;
    }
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
        // Peat memory, one byte per key and layer.
        std::array<juce::uint8,2*bog::Peat::keys> bytes{};
        {
            juce::SpinLock::ScopedLockType lock(mapLock);
            for(int k=0;k<bog::Peat::keys;k++){
                bytes[k]=juce::uint8(255*bog::unit(map.fresh[k])+.5f);
                bytes[k+bog::Peat::keys]=juce::uint8(255*bog::unit(map.deep[k])+.5f);
            }
        }
        t.setProperty("peatMemory",juce::Base64::toBase64(bytes.data(),bytes.size()),nullptr);
        if(auto xml=t.createXml())copyXmlToBinary(*xml,dest);
    }
    void setStateInformation(const void* data,int bytes)override{
        if(auto xml=getXmlFromBinary(data,bytes);xml&&xml->hasTagName("SUO")){
            auto t=juce::ValueTree::fromXml(*xml);
            // Restore missing controls to their original defaults, including the
            // mixer when opening a 0.1 or 0.2 project after using separate buses.
            auto restore=[&](const juce::String& id){
                if(t.getChildWithProperty("id",id).isValid())return;
                auto* param=state.getParameter(id);
                juce::ValueTree item("PARAM");
                item.setProperty("id",id,nullptr);
                item.setProperty("value",param->convertFrom0to1(param->getDefaultValue()),nullptr);
                t.appendChild(item,nullptr);
            };
            restore("phones");restore("visits");
            for(int k=0;k<bog::stems;k++)for(int col=0;col<columns;col++)restore(channelId(k,col));
            for(int i=bog::grit;i<bog::count;i++)restore(ids[i]);
            state.replaceState(t);program=std::clamp(int(t.getProperty("scene",0)),0,getNumPrograms()-1);
            bog::Peat::Memory memory;
            juce::MemoryOutputStream bytes;
            if(juce::Base64::convertFromBase64(bytes,t.getProperty("peatMemory").toString())&&
               bytes.getDataSize()==2*bog::Peat::keys){
                auto* b=static_cast<const juce::uint8*>(bytes.getData());
                for(int k=0;k<bog::Peat::keys;k++){memory.fresh[k]=b[k]/255.f;memory.deep[k]=b[k+bog::Peat::keys]/255.f;}
            }
            remember(memory);
        }
    }
    // Hand a memory to the audio thread. The map gets it at once, so that a
    // project saved before the first block keeps its peat.
    void remember(const bog::Peat::Memory& memory){
        juce::SpinLock::ScopedLockType lock(mapLock);
        pending=memory;hasPending=true;
        map.fresh=memory.fresh;map.deep=memory.deep;
    }
    bool isBusesLayoutSupported(const BusesLayout& b)const override{
        if(b.outputBuses.size()!=bog::stems+1||!b.inputBuses.isEmpty())return false;
        if(b.getMainOutputChannelSet()!=juce::AudioChannelSet::stereo())return false;
        for(int i=1;i<b.outputBuses.size();i++){
            const auto& bus=b.outputBuses.getReference(i);
            if(!bus.isDisabled()&&bus!=juce::AudioChannelSet::stereo())return false;
        }
        return true;
    }
    void sync(){
        bog::Patch next;
        for(int i=0;i<bog::count;i++)next[i]=raw[i]->load();
        engine.set(next);
        bog::Mixer mix;
        mix.headphones=phones->load()>.5f;mix.visits=visits->load();
        for(int k=0;k<bog::stems;k++){
            auto row=channel[k];
            mix.strip[k]={row[trim]->load(),row[rotation]->load(),row[depth]->load(),row[soloOut]->load()>.5f};
        }
        engine.mixer(mix);
    }
    void prepareToPlay(double rate,int)override{sync();engine.prepare(float(rate));}
    void releaseResources()override{engine.panic();}
    void processBlock(juce::AudioBuffer<float>& out,juce::MidiBuffer& midi)override{
        juce::ScopedNoDenormals noDenormals;
        out.clear(); if(out.getNumChannels()<2)return;
        sync();
        if(int cell=touch.exchange(-1);cell>=0)engine.disturb(cell);
        if(int k=call.exchange(-1);k>=0)engine.invite(k);
        // JUCE packs enabled buses contiguously, so do not assume 2*bus.
        int offset[bog::stems]{},active=0;
        for(int k=0;k<bog::stems;k++){
            auto* bus=getBus(false,k+1);
            if(!bus||bus->getNumberOfChannels()!=2)continue;
            int first=bus->getChannelIndexInProcessBlockBuffer(0);
            if(first>=2&&first+1<out.getNumChannels()){offset[k]=first;active|=1<<k;}
        }
        ports=active;
        int at=0;
        const float gain=juce::Decibels::decibelsToGain(raw[bog::count]->load());
        auto until=[&](int end){
            end=std::clamp(end,at,out.getNumSamples());
            if(end>at){
                bog::Outputs aux{};
                for(int k=0;k<bog::stems;k++)if(offset[k])
                    aux[k]={out.getWritePointer(offset[k],at),out.getWritePointer(offset[k]+1,at)};
                engine.render(out.getWritePointer(0,at),out.getWritePointer(1,at),end-at,gain,aux);
            }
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
        guest=engine.visitor();
        for(int k=0;k<bog::stems;k++){
            float peak=engine.meter(k);
            if(peak>level[k].load())level[k]=peak;
        }
        if(published!=engine.mapVersion()||hasPending){
            juce::SpinLock::ScopedTryLockType lock(mapLock);
            if(lock.isLocked()){
                if(hasPending){engine.restore(pending);hasPending=false;}
                engine.readMap(map);published=engine.mapVersion();}
        }
    }
private:
    bog::Bog engine;
    bog::Peat::Memory pending;
    std::atomic<bool> hasPending{false};
    std::atomic<float>* raw[N]{};
    std::atomic<float> *phones=nullptr,*visits=nullptr,*channel[bog::stems][columns]{};
};

class Panel final:public juce::AudioProcessorEditor, private juce::Timer {
    Suo& synth;
    juce::TooltipWindow help{this,450};
    juce::ComboBox scenes;
    juce::Slider knob[N];
    std::unique_ptr<State::SliderAttachment> links[N];
    const juce::Colour mint{0xff91d6bb},gold{0xfff0c484},ink{0xff102122},blue{0xff8fcce2};
    const juce::Colour shoreColours[7]={juce::Colour(0xffff9771),juce::Colour(0xffffbe49),
                                       juce::Colour(0xffff8297),juce::Colour(0xffabe671),
                                       juce::Colour(0xffc3a6f2),juce::Colour(0xff8fe0c0),juce::Colour(0xffe0c39a)};
    const juce::Colour species[5]={juce::Colour{0xffe6f4f4},juce::Colour{0xfffcb762},juce::Colour{0xfff28975},juce::Colour{0xffa4ef83},juce::Colour{0xffd5a5ff}};
    using Moss=bog::Moss;
    Moss::Map map{};
    const juce::Rectangle<int> plot{27,368,224,224};
    juce::TextButton page{"Tila ja lähdöt"},phoneButton{"Kuuloke-3D"},forget;
    static constexpr int row=29; // mixer rows
    juce::Slider visits;
    juce::TextButton select[bog::stems],attract[bog::stems];
    juce::Slider strip[bog::stems][soloOut];
    std::unique_ptr<State::ButtonAttachment> separate[bog::stems],phoneLink;
    std::unique_ptr<State::SliderAttachment> visitLink,mixLinks[bog::stems][soloOut];
    float peaks[bog::stems]{};
    bool mixing=false;
    void changePage(){
        mixing=page.getToggleState();
        page.setButtonText(mixing?fi("Takaisin suolle"):fi("Tila ja lähdöt"));
        for(int i=0;i<bog::ferocity;i++)knob[i].setVisible((i>=bog::separation)==mixing);
        visits.setVisible(mixing);
        for(int k=0;k<bog::stems;k++){
            select[k].setVisible(mixing);
            attract[k].setVisible(mixing);
            for(auto& c:strip[k])c.setVisible(mixing);
        }
        repaint();
    }
    void setupMixer(){
        auto button=[&](juce::TextButton& b,bool toggle){
            b.setClickingTogglesState(toggle);
            b.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff244141));
            b.setColour(juce::TextButton::buttonOnColourId,mint);
            b.setColour(juce::TextButton::textColourOnId,ink);
            b.setColour(juce::TextButton::textColourOffId,juce::Colours::ivory);
            addAndMakeVisible(b);
        };
        auto slider=[&](juce::Slider& v,juce::Colour c){
            v.setSliderStyle(juce::Slider::LinearHorizontal);
            v.setTextBoxStyle(juce::Slider::TextBoxRight,false,56,19);
            v.setColour(juce::Slider::backgroundColourId,juce::Colour(0xff344a47));
            v.setColour(juce::Slider::thumbColourId,c);
            v.setColour(juce::Slider::trackColourId,c.withAlpha(.66f));
            v.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
            addAndMakeVisible(v);
        };
        button(page,true);button(phoneButton,true);button(forget,false);
        forget.setButtonText(fi("Unohda"));
        forget.setTooltip(fi("Tyhjentää turpeen muistin. Jo heränneet haamut soivat loppuun."));
        forget.onClick=[this]{synth.remember({});};
        phoneButton.setTooltip(fi("MIT KEMAR • Bill Gardner & Keith Martin, 1994. Käytä tavallisia stereokuulokkeita."));
        phoneLink=std::make_unique<State::ButtonAttachment>(synth.state,"phones",phoneButton);
        page.onClick=[this]{changePage();};
        slider(visits,gold);
        visitLink=std::make_unique<State::SliderAttachment>(synth.state,"visits",visits);
        visits.setNumDecimalPlacesToDisplay(2);visits.setName("Naamatusten");
        visits.setTooltip(fi("Kuinka usein joku tulee korvan viereen. Nollassa vain omasta kutsusta."));
        for(int k=0;k<bog::stems;k++){
            button(select[k],true);button(attract[k],false);
            select[k].setName(fi(sourceName[k])+" / "+fi(heading[soloOut]));
            select[k].setButtonText("Out "+juce::String(k+2));
            select[k].setTooltip(fi("Siirrä ääni omalle stereoparille. Avaa vastaava lähtö myös DAW:ssa."));
            separate[k]=std::make_unique<State::ButtonAttachment>(synth.state,channelId(k,soloOut),select[k]);
            attract[k].setButtonText(fi("Kutsu"));
            attract[k].setName(fi("Kutsu lähelle / ")+fi(sourceName[k]));
            attract[k].setTooltip(fi("Soita ja kutsu kuuluva lähde hetkeksi korvan viereen."));
            attract[k].onClick=[this,k]{synth.call=k;};
            for(int col=0;col<soloOut;col++){
                auto& v=strip[k][col];
                slider(v,col==rotation?gold:col==depth?blue:mint);
                v.setName(fi(sourceName[k])+" / "+fi(heading[col]));
                mixLinks[k][col]=std::make_unique<State::SliderAttachment>(synth.state,channelId(k,col),v);
                if(col==rotation)v.setTextValueSuffix(fi("°"));
                v.setDoubleClickReturnValue(true,col==rotation?0:col==trim?1:.5);
                v.setTooltip(fi(col==rotation?"Käännä lentorataa asteina.":col==trim?
                    "Tason kerroin. 1,00 on alkuperäinen taso.":"Vasemmalle lähelle, oikealle kauas. Kaksoisnapsautus palauttaa keskelle."));
            }
        }
        changePage();
    }
    void paintMixer(juce::Graphics& g){
        constexpr auto left=juce::Justification::centredLeft;
        constexpr auto centre=juce::Justification::centred;
        g.setFont(juce::FontOptions(15.f));
        g.setColour(mint);
        g.drawText("Erottelu",28,111,85,32,left);g.drawText("Kajo",345,111,64,32,left);
        g.setColour(gold);g.drawText("Naamatusten",640,111,105,32,left);
        g.setFont(juce::FontOptions(13.f,juce::Font::bold));g.setColour(mint);
        g.drawText("KERROS",28,163,155,25,left);
        g.drawText("TASO",207,163,151,25,centre);
        g.drawText("SUUNTA",363,163,167,25,centre);
        g.drawText(fi("ETÄISYYS"),537,163,149,25,centre);
        g.drawText(fi("LÄHELLE"),691,163,77,25,centre);
        g.drawText(fi("OMA LÄHTÖ"),778,163,99,25,centre);
        g.drawText("REITTI",881,163,82,25,centre);
        int available=synth.ports.load(),visitor=synth.guest.load();
        for(int k=0;k<bog::stems;k++){
            int y=189+k*row;
            juce::Colour colour=k<bog::ground?gold:k<bog::residents?species[k-bog::ground]:
                k==bog::frogStem?shoreColours[3]:k==bog::snipeStem?shoreColours[6]:shoreColours[4];
            if(k==visitor||k%2==0){
                g.setColour(k==visitor?gold.withAlpha(.17f):mint.withAlpha(.045f));
                g.fillRoundedRectangle(19.f,float(y),950.f,float(row-1),5.f);
            }
            g.setColour(colour);g.fillEllipse(29.f,y+10.f,8.f,8.f);
            g.setFont(juce::FontOptions(15.f));
            g.drawText(fi(sourceName[k]),47,y,133,row-1,left);
            g.setColour(colour.withAlpha(.15f));g.fillRect(174,y+5,4,18);
            int h=int(18*bog::unit(std::sqrt(peaks[k]*12)));
            g.setColour(colour);g.fillRect(174,y+23-h,4,h);
            bool picked=select[k].getToggleState();
            bool mapped=available&(1<<k);
            g.setColour(picked?(mapped?mint:gold):juce::Colours::ivory);
            g.drawText(picked?(mapped?"Out "+juce::String(k+2):"Main *"):"Main",881,y,82,row-1,centre);
        }
        g.setFont(juce::FontOptions(14.f));
        g.setColour(blue);
        g.drawText(fi("* Avaa valittu stereolähtö myös DAW:ssa. Suljettu lähtö kuuluu pääkanavassa."),28,545,932,22,left);
        g.setColour(mint);
        g.drawText(fi("Kutsu toimii soittaessa. Kolme alinta: sammakko tarvitsee Vapautta, vuohi ja haamu omaa säädintään."),28,567,932,22,left);
    }
    void readMap(){
        juce::SpinLock::ScopedLockType lock(synth.mapLock);
        map=synth.map;
    }
    void touch(const juce::MouseEvent& e){
        auto pos=e.getPosition();
        if(!mixing&&plot.contains(pos)){
            auto cell=pos-plot.getPosition();
            synth.touch=Moss::index(cell.x/7,cell.y/7);
        }
    }
    void mouseDown(const juce::MouseEvent& e) override{touch(e);}
    void mouseDrag(const juce::MouseEvent& e) override{touch(e);}
    juce::Colour accent(int i)const{
        if(i>=bog::ferocity && i<bog::count)return shoreColours[i-bog::ferocity];
        if(i>=bog::separation)return mint;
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
        setupMixer();readMap();setSize(988,752);startTimerHz(20);
    }
    void timerCallback()override{
        readMap();
        if(!scenes.isPopupActive())scenes.setSelectedId(synth.getCurrentProgram()+1,juce::dontSendNotification);
        for(int k=0;k<bog::stems;k++)peaks[k]=std::max(.82f*peaks[k],synth.level[k].exchange(0));
        repaint(0,0,988,98);
        if(mixing)repaint(19,189,950,351);
        else repaint(plot);
        repaint(0,705,610,47);
    }
    void resized()override{
        scenes.setBounds(744,22,214,34);
        phoneButton.setBounds(594,22,137,34);
        page.setBounds(323,22,146,34);
        knob[bog::separation].setBounds(101,111,210,32);
        knob[bog::sheen].setBounds(398,111,210,32);
        visits.setBounds(747,111,210,32);
        for(int k=0;k<bog::stems;k++){
            int y=191+k*row;
            strip[k][trim].setBounds(197,y,158,24);
            strip[k][rotation].setBounds(361,y,167,24);
            strip[k][depth].setBounds(533,y,151,24);
            attract[k].setBounds(695,y,70,24);
            select[k].setBounds(786,y,83,24);
        }
        for(int i=0;i<bog::grit;i++)knob[i].setBounds(18+i%6*96,128+i/6*105,94,77);
        for(int i=bog::grit;i<bog::acoustic;i++)knob[i].setBounds(741,112+(i-bog::grit)*35,226,28);
        for(int i=bog::acoustic;i<bog::tails;i++)knob[i].setBounds(786,396+(i-bog::acoustic)*36,181,28);
        for(int i=bog::tails;i<bog::separation;i++)knob[i].setBounds(418,398+(i-bog::tails)*39,214,28);
        for(int i=bog::ferocity;i<bog::count;i++)
            knob[i].setBounds(125+(i-bog::ferocity)%4*240,618+(i-bog::ferocity)/4*41,126,31);
        forget.setBounds(752,660,120,28);
        knob[bog::count].setBounds(690,713,277,28);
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
        g.drawText("0.5.0   /   SUO MUISTAA",162,27,158,24,left);
        g.setColour(mint.withAlpha(.22f));
        g.fillRect(27,609,934,1);
        g.fillRect(27,705,934,1);
        g.setFont(juce::FontOptions(14.f,juce::Font::bold));
        for(int i=bog::ferocity;i<bog::count;i++){
            g.setColour(accent(i));
            g.drawText(fi(labels[i]),27+(i-bog::ferocity)%4*240,618+(i-bog::ferocity)/4*41,97,31,left);
        }
        g.setColour(mint.withAlpha(.22f));
        if(mixing)paintMixer(g);
        else{
        g.fillRect(604,111,1,206);g.fillRect(27,337,934,1);
        g.fillRect(648,366,1,224);
        g.setFont(juce::FontOptions(15.f));
        for(int i=0;i<bog::grit;i++){
            g.setColour(accent(i));
            g.drawText(fi(labels[i]),18+i%6*96,106+i/6*105,94,24,juce::Justification::centred);
        }
        for(int i=bog::grit;i<bog::separation;i++){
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
        g.drawText(fi("Kosketa tai vedä sammaleella."),672,545,295,21,left);
        g.drawText(fi("Lähikuva tuo askeleet esiin."),672,565,295,21,left);
        for(int i=0;i<Moss::cells;i++){
            auto c=map.field[i];
            auto colour=juce::Colour(0xff525936).interpolatedWith(juce::Colour(0xff184761),c.dew)
                  .interpolatedWith(gold,c.trail*.55f).interpolatedWith(juce::Colours::white,c.wave*.78f);
            g.setColour(colour);
            g.fillRect(plot.getX()+(i%32)*7,plot.getY()+(i/32)*7,7,7);
        }
        // Peat memory: each key keeps the strip that its notes shake, low notes at
        // the bottom. A sounding ghost gets a ring.
        g.saveState();g.reduceClipRegion(plot);
        for(int key=0;key<bog::Peat::keys;key++){
            const float held=std::max(map.deep[key],.6f*map.fresh[key]),up=map.ghost[key];
            if(held<.02f&&up<.02f)continue;
            const float x=float(plot.getX())+28.f*((key*3+key/7)%Moss::zones)+14.f;
            const float y=float(plot.getBottom())-224.f*bog::unit((key-20)/88.f);
            const float size=5.f+13.f*std::sqrt(held);
            g.setColour(shoreColours[4].withAlpha(.10f+.40f*held));
            g.fillEllipse(x-size,y-size*.45f,2*size,.9f*size);
            if(up>.02f){
                g.setColour(shoreColours[4].withAlpha(.35f+.6f*bog::unit(up)));
                g.drawEllipse(x-size-3,y-size*.45f-3,2*size+6,.9f*size+6,1.6f);
            }
        }
        g.restoreState();
        auto mark=[&](int cell,float strength,juce::Colour colour,bool ring){
            if(strength<.02f)return;
            float x=float(plot.getX()+(cell%32)*7)+3.5f,y=float(plot.getY()+(cell/32)*7)+3.5f;
            float radius=ring?3.f+6*strength:1.6f+2.2f*strength;
            g.setColour(colour.withAlpha(.32f+.68f*bog::unit(strength)));
            if(ring)g.drawEllipse(x-radius,y-radius,2*radius,2*radius,1.5f);
            else g.fillEllipse(x-radius,y-radius,2*radius,2*radius);
        };
        for(auto& site:map.shore){
            mark(site.cloud,site.amber,shoreColours[1],false);
            mark(site.cran,site.red,shoreColours[2],false);
            mark(site.pool,site.call,shoreColours[3],true);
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
        }
        g.setFont(juce::FontOptions(14.f));
        g.setColour(mint.withAlpha(.23f));g.fillRect(147,725,216,4);
        int visitor=synth.guest.load();
        if(visitor>=0){
            g.setColour(gold);
            g.drawText(fi("Lähellä  /  ")+fi(sourceName[visitor]),390,711,213,34,left);
        }
        g.setColour(mint);g.fillRect(147,725,int(216*level),4);
        g.drawText("Vedenpaine",29,711,110,34,left);
        g.drawText("Taso",634,711,50,34,left);
    }
};
juce::AudioProcessorEditor* Suo::createEditor(){return new Panel(*this);}
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Suo();}
