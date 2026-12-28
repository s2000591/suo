#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include "Colour.h"
#include "Stage.h"
#include "Shore.h"
#include "Peat.h"
#include "Wild.h"
namespace bog {
enum Control { peat, water, insects, swarm, wings, bubbles, binding, pace, memory, attack, release, space,
    grit, fog, erosion, resonance, coupling, activity, acoustic, spectral, modulation, closeup,
    tails, beetles, ants, mites, spiders, separation, sheen,
    ferocity, cloudberries, cranberries, frogs, recall, freedom, snipe, count };
using Patch = std::array<float,count>;
struct Scene { const char* name; Patch values; };
constexpr Patch classic(Patch p){
    p[activity]=.45f;
    for(int k=tails;k<=spiders;k++)p[k]=.65f;
    return p;
}
inline constexpr Scene scenes[] = {
 {"Halla",        classic({.64,.54,.19,.41,.19,.15,.93,.28,.66,1.8,7.5,.57})},
 {"Kesäyön parvi",classic({.38,.42,.49,.82,.35,.08,.82,.42,.7,2.7,9,.62})},
 {"Mustavesi",    classic({.94,.19,.06,.17,.1,.47,.97,.19,.89,3.8,12,.69})},
 {"Korennon lento",classic({.36,.74,.15,.27,.92,.35,.9,.72,.35,.25,4,.46})},
 {"Rahkasammal",  classic({.81,.48,.12,.19,.23,.58,.9,.46,.74,.07,2.6,.33})},
 {"Sudet sumussa",classic({.76,.29,.43,.7,.43,.14,.53,.2,.86,5,14,.77})},
 {"Lasisiivet",   classic({.17,.96,.32,.52,.62,.34,1,.36,.53,1.4,8,.54})},
 {"Ojitus",       classic({.66,.68,.74,.86,.89,.98,.15,.96,.19,.13,2,.29})},
 {"Yötön yö",    classic({.57,.55,.26,.56,.14,.18,.98,.09,.96,7,18,.84})},
 // Original twelve, six colour/behaviour controls, three routes, close-up, five populations.
 {"Kaste",        {.56,.44,.12,.43,.27,.25,.95,.26,.68,2.4,10,.63,  .49,.38,.26,.44,.68,.44, .72,.69,.66, 0, .88,.43,.53,.74,.38}},
 {"Kuiva mätäs",  {.53,.27,.16,.51,.28,.22,.93,.54,.42,.55,6,.45,  .78,.07,.08,.56,.67,.67, .86,.84,.44, 0, .18,.93,1,.34,.63}},
 {"Huurre",       {.39,.29,.07,.29,.12,.15,.99,.14,.87,4,14,.77,  .08,.96,.72,.24,.35,.34, .13,.24,.36, 0, .23,.12,.29,1,.49}},
 {"Hyppyhäntäiset",{.58,.57,.10,.53,.53,.68,.88,.63,.39,.62,5,.52,  .18,.12,.12,.32,.85,.82, 1,.36,.83, 0, 1,.78,.28,.35,.85}},
 {"Maan alla",    {.94,.19,.04,.33,.13,.61,.97,.16,.89,3.8,12,.69,  .32,.15,.61,.66,.58,.24, .24,.43,.47, 0, .09,.89,.19,.96,.16}},
 {"Seitti",       {.47,.38,.35,.81,.61,.46,.81,.48,.75,1.3,9,.69,  .48,.22,.31,.89,1,.75, .68,.66,1, 0, .52,.43,1,.36,1}},
 {"Saran terä",   {.34,.46,.21,.65,.63,.22,.96,.39,.48,.13,4,.37,  1,.06,.12,.71,.64,.55, .14,.74,.82, 0, .48,.56,.78,.14,.29}},
 {"Sammalyö",     {.71,.38,.14,.42,.27,.32,.96,.13,.96,5,16,.82,  .34,.39,.45,.57,.84,.27, .44,.58,.86, 0, .71,.74,.45,1,.46}},
 {"Suurennuslasi", {.46,.36,.15,.39,.61,.28,.96,.33,.79,1.8,9,.71,  0,0,0,0,.68,.39, 1,0,.76, 1, .84,.49,.59,.65,.88}},
 // Separation and upper harmonics are opt-in for the original 18 patches.
 {"Lammen yllä",  {.68,.42,.25,.58,.67,.41,.92,.35,.72,2.4,11,.58, .38,.26,.23,.54,.67,.42, .78,.57,.67,0, .86,.52,.76,.62,.48, .85,.28}},
 {"Sääskiparvi",  {.52,.36,.78,.85,.58,.21,.76,.6,.51,1.3,7,.44, .23,.13,.21,.43,.83,.62, .53,.41,.62,0, .49,.32,.5,.68,.38, .92,.19}},
 {"Kultasiipi",   {.59,.52,.17,.48,.95,.6,.96,.46,.74,2.9,10,.63, .49,.21,.22,.71,.64,.59, .66,.49,.58,0, .78,.42,.68,.45,.67, .78,.57}},
 {"Sammalhuone",  {.68,.36,.17,.28,.31,.38,.97,.29,.86,1.5,8,.33, .24,.13,.41,.48,.66,.57, 1,.58,.79,.68, .94,.82,1,1,.92, 1,.13}},
 {"Marjasuo",    {.61,.31,.11,.21,.23,.26,.92,.28,.66,1.3,9,.47, .12,.14,.08,.42,.50,.48, .47,.51,.52,0, .74,.48,.92,.87,.52, .66,.12, .04,.96,.93,.82}},
 {"Rämeen raivo",{.73,.55,.46,.54,.67,.67,.84,.42,.41,.38,5,.34, .44,.29,.26,.46,.58,.67, .72,.65,.53,0, .93,.74,.85,.58,.84, .83,.17, .87,.54,.62,.92}},
 // 0.5: calm pads over peat memory. Scenes with freedom also sound without keys.
 {"Turpeen muisti",{.72,.30,.03,.26,.10,.10,.97,.12,.90,3.6,14,.72, .08,.24,.16,.50,.36,.22, .08,.34,.24,0, .30,.40,.30,.70,.20, .40,.10, 0,.42,.30,0, 1,0,0}},
 {"Aamu-usva",   {.62,.38,.05,.44,.14,.08,.98,.10,.84,4.6,16,.80, .04,.38,.10,.46,.30,.18, .05,.30,.20,0, .24,.30,.24,.60,.16, .52,.20, 0,.50,.26,0, .80,.12,0}},
 {"Yösuo",       {.68,.28,.30,.32,.14,.12,.95,.18,.80,3.2,14,.66, .06,.24,.12,.44,.42,.32, .34,.34,.28,0, .52,.42,.56,.66,.34, .56,.10, 0,.36,.28,.62, .85,.80,.24}},
 {"Viritetty yö",{.64,.34,.14,.38,.14,.12,.97,.15,.82,2.8,13,.70, .06,.20,.10,.52,.42,.28, .22,.36,.28,0, .46,.36,.44,.60,.28, .54,.16, 0,.44,.32,.56, .90,.22,.26}},
 {"Soidin",      {.56,.40,.20,.42,.20,.08,.95,.20,.74,2.4,13,.74, .05,.22,.08,.42,.44,.34, .24,.30,.26,0, .44,.34,.42,.50,.30, .66,.18, 0,.28,.20,.46, .70,.70,.80}}
};
inline constexpr float tau=6.28318530718f;
struct Voice {
    Colour colour;
    uint32_t grainSeed=1;
    float coarse=0,fine=0,amber=0,red=0,croak=0;
    bool active=false, down=false, sustained=false;
    int key=0; uint64_t age=0;
    float phase=0, left=0, right=0, group=0, env=0, vel=0, load=0, ripple=0;
    float pass=0,swarmAir=0,motion=0, inc=0, drift=0, pan=0, glow=0, air=0, rise=0, fall=0;
};

// Four unequal delay paths with orthogonal feedback and high frequency damping.
struct Mist {
    std::vector<float> line[4];
    size_t cursor[4]{};
    float low[4]{}, damping=0;
    void prepare(float rate) {
        const float times[]={.0713f,.0897f,.1117f,.1291f};
        for(int i=0;i<4;i++) line[i].assign(size_t(rate*times[i])|1u,0);
        damping=1-std::exp(-tau*3600/rate);
        clear();
    }
    void clear() {
        for(int i=0;i<4;i++){
            std::fill(line[i].begin(),line[i].end(),0);
            cursor[i]=0; low[i]=0;
        }
    }
    void tick(float& l,float& r,float wet) {
        float total=0;
        for(int i=0;i<4;i++){
            low[i]+=damping*(line[i][cursor[i]]-low[i]);
            total+=low[i];
        }
        for(int i=0;i<4;i++){
            const float send=(i&1?r:l)*(i<2?.34f:-.34f);
            line[i][cursor[i]]=send+(.56f+.37f*wet)*(low[i]-.5f*total);
            if(++cursor[i]==line[i].size()) cursor[i]=0;
        }
        l=l*(1-.38f*wet)+wet*(low[0]-low[3]);
        r=r*(1-.38f*wet)+wet*(low[1]-low[2]);
    }
};

class Bog {
    std::array<float,4097> sine{};
    std::array<Voice,12> voices{};
    Patch p=scenes[0].values, target=p;
    Stage stage;
    Mist mist;
    Moss moss;
    Shore shore;
    Peat archive;
    Wild wild;
    bool alive=false;
    float grainLow=0,grainHigh=0;
    float surfaceClock=0;
    uint64_t revision=0;
    int touch=-1;
    bool changed=false;

    void surface(){
        Moss::Pressure pressure{};
        for(auto& v:voices)if(v.active)
            pressure[v.colour.zone]+=v.env*v.vel;
        for(auto& value:pressure)value=unit(.47f*level+.26f*p[water]+.42f*value);
        moss.step(pressure,p[activity],{p[tails],p[beetles],p[ants],p[mites],p[spiders]},touch);
        shore.step(moss,p[cloudberries],p[cranberries],p[frogs]);
        constexpr float dt=1.f/Moss::hz;
        for(auto& v:voices)if(v.active)archive.press(v.key,v.env*v.vel,dt);
        archive.settle(dt);
        if(p[recall]>.001f){
            float unrest=0;
            for(int z=0;z<Moss::zones;z++)unrest+=.12f*moss.local[z].jump+.06f*moss.local[z].rustle+.2f*shore.bank[z].call;
            archive.drift(dt*(.4f+.6f*p[recall]),unrest,1-unit(4*level),sr);
        }
        touch=-1;
        ++revision;
    }
    void refresh(Voice& v){
        auto& c=v.colour;
        if(!c.enabled){
            c.enabled=p[grit]+p[fog]+p[erosion]+p[resonance]+p[acoustic]+p[spectral]+p[closeup]+p[sheen]>0;
            if(!c.enabled && p[modulation]==0)return;
        }
        auto z=moss.local[c.zone];
        // Strongly local sound, with quiet spill to the rest of the mat.
        for(int i=0;i<Moss::zones;i++)if(i!=c.zone){
            int d=std::abs(i-c.zone);
            float spill=.24f/std::min(d,Moss::zones-d);
            z.spill(moss.local[i],spill);
        }
        // Match physical partials within ~12 cents. Released voices fade out
        // of the comparison. Never feed an oscillator a neighbour's pitch.
        std::fill_n(c.matches,Colour::top+1,0.f);
        if(p[resonance]>0)for(auto& u:voices)if(u.active && &u!=&v && u.inc>0){
            float ratio=v.inc/u.inc;
            for(int h=2;h<=Colour::top;h++){
                float other=h*ratio,m=std::round(other);
                if(m<1||m>Colour::top)continue;
                float closeness=unit(1-142*std::abs(1-other/m));
                c.matches[h]=std::max(c.matches[h],closeness*u.env*u.vel);
            }
        }
        float movement=.5f+.31f*sin1(v.group)+.19f*sin1(wind*2+v.key*.37f);
        c.spectrum(movement,p[grit],p[fog],p[erosion],p[resonance],
                   p[acoustic],p[spectral],p[modulation],z);
    }
    void wildlife(float dt,float energy){
        alive=p[freedom]+p[snipe]+p[recall]>.00001f||wild.birdGain>.00001f||archive.sounding();
        stage.wild=alive;
        if(!alive)return;
        Wild::Tuner tuner;
        for(auto& v:voices)if(v.active&&v.inc>0&&v.env*v.vel>.004f)tuner.root[tuner.number++]=v.inc*sr;
        if(!tuner.number){
            const int key=archive.strongest();
            if(key>=0)tuner.root[tuner.number++]=440*std::exp2((key-69)/12.f);
        }
        // Tuned animals wait for a note, free ones do not.
        const bool allowed=energy>.001f||p[freedom]>.001f;
        archive.control(dt);
        wild.control(dt,{p[freedom],p[snipe],p[insects],p[acoustic]*(1+1.6f*p[closeup]),p[pace],1-p[closeup]},
                     shore,moss,tuner,wind,allowed);
        stage.frogAz=78*(wild.loudest/3.5f-1);
        stage.birdAz=wild.azimuth;stage.birdEl=wild.elevation;
        stage.place(dt,wind);
    }
    float sr=48000, wind=0, flight=0, cloud=0, level=0, bend=0, wheel=0, gain=1;
    float slow=0, fast=0, limitRelease=0, dc[2]{}, dcCoef=0;
    float tailL=0, tailR=0, oldL=0, oldR=0;
    int tick=0;
    uint64_t age=0;
    bool pedal=false;
    static float wrap(float x){return x-std::floor(x);}
    float sin1(float x) const {
        const float t=wrap(x)*4096;
        const int i=std::min(4095,int(t));
        return sine[i]+(t-float(i))*(sine[i+1]-sine[i]);
    }
    void control(){
        const float dt=32/sr;
        for(int i=0;i<count;i++) p[i]+=fast*(target[i]-p[i]);
        const float rate=.18f+2.7f*p[pace]*p[pace];
        wind=wrap(wind+dt*.061f*rate);
        flight=wrap(flight+dt*rate*(.105f+.035f*sin1(wind)));
        float energy=0, x=0, y=0;
        for(auto& v:voices) if(v.active){
            float a=v.env*v.vel;
            energy+=a; x+=a*sin1(v.group+.25f); y+=a*sin1(v.group);
        }
        // A slowly draining reservoir couples notes, including released ones.
        const float desired=energy/(1.6f+energy);
        level+=(desired-level)*(1-std::exp(-dt/(.35f+11*p[memory]*p[memory])));
        cloud=energy>.0001f?std::hypot(x,y)/energy:0;
        const float centre=std::atan2(y,x)/tau;
        const float bed=1-p[closeup];
        const float floor=p[acoustic]*(.2f+.8f*p[closeup]);
        std::array<float,stems> audible={bed*p[insects],bed*p[swarm],bed*p[wings],bed*p[bubbles],
             floor*p[tails],floor*p[beetles],floor*p[ants],floor*p[mites],floor*p[spiders]};
        // Only a sounding voice can attract an animal, never a silent keyboard.
        if(energy<.001f && stage.visit.request<0)audible={};
        if(stage.visit.request!=gas&&stage.visit.which!=gas)audible[gas]=0;
        for(int k=0;k<stems;k++)if(stage.mix.strip[k].gain==0)audible[k]=0;
        stage.position(dt,p[separation],wind,flight,cloud,moss,audible);
        wildlife(dt,energy);
        surfaceClock+=dt*Moss::hz;
        bool step=surfaceClock>=1;
        if(step){surfaceClock-=1;surface();}
        if(step||changed){
            for(auto& v:voices)if(v.active)v.inc=440.f*std::exp2((float(v.key)-69+bend)/12)/sr;
            for(auto& v:voices)if(v.active){
                refresh(v);
                if(v.colour.enabled)v.colour.tune(v.inc,sr,p[fog],p[erosion],p[spectral]*moss.local[v.colour.zone].wet);
            }
            changed=false;
        }
        for(auto& v:voices) if(v.active){
            auto& c=v.colour;
            const float feedback=p[coupling]*level;
            v.motion+=fast*(c.stir+feedback*(.42f*v.ripple+.48f*cloud+.3f*c.unionGain)-v.motion);
            const float agitation=v.motion;
            const float id=wrap(v.key*.618034f);
            // Coupled phases affect brightness only. No quantiser or generated notes.
            const float pull=p[swarm]*level*cloud*.31f*sin1(centre-v.group);
            v.group=wrap(v.group+rate*dt*(.055f+.09f*id+pull+.16f*agitation));
            const float breath=.5f+.5f*sin1(v.group);
            const float pass=std::pow(std::max(0.f,sin1(flight+id*.43f+.08f*agitation)),6.f)*p[wings];
            v.pan=.33f*sin1(id)+.22f*sin1(wind+id)+.41f*pass*sin1(2*flight+id);
            v.glow=.17f+.78f*p[water]+.42f*pass+.32f*wheel;
            v.air=p[swarm]*(.2f+.8f*breath)*(.5f+level);
            v.pan=std::clamp(v.pan+.19f*agitation*sin1(flight+id),-.98f,.98f);
            v.pass=pass;v.swarmAir=v.air;
            v.air+=.51f*agitation;
            v.glow+=.34f*agitation+.27f*feedback*breath;
            v.drift=(.00035f+.013f*(1-p[binding]))*(.65f+.55f*breath);
            v.rise=1-std::exp(-4.6f/(sr*p[attack]));
            v.fall=std::exp(-6.91f/(sr*p[release]));
            v.ripple*=std::exp(-dt/(.19f+.54f*p[memory]));
            v.load+=dt*rate*(.12f+.64f*level)*v.env*(.7f+.6f*id);
            v.load+=dt*rate*agitation*(.63f+.24f*pass)*v.env;
            if(v.load>=1){v.load-=1;v.ripple=1;}
        }
    }
public:
    Bog(){for(int i=0;i<=4096;i++) sine[i]=std::sin(tau*float(i)/4096);}
    void prepare(float rate){
        sr=std::max(22050.f,rate); mist.prepare(sr); stage.prepare(sr); wild.prepare(sr);
        archive.slew=1-std::exp(-1/(sr*.02f));
        fast=1-std::exp(-32/(sr*.035f)); slow=1-std::exp(-1/(sr*.006f));
        dcCoef=1-std::exp(-tau*7/sr); limitRelease=std::exp(-1/(sr*.14f));
        grainLow=1-std::exp(-tau*470/sr);
        grainHigh=1-std::exp(-tau*7800/sr);
        p=target; panic(); output=0; age=0; bend=wheel=wind=flight=0;
    }
    void panic(){
        archive.hush();wild.reset();alive=false;
        stage.reset();moss.reset();shore.reset(moss);surfaceClock=1;touch=-1;changed=true;++revision;
        voices={}; mist.clear(); pedal=stolen=false; tick=0;
        dc[0]=dc[1]=level=cloud=oldL=oldR=tailL=tailR=0; gain=1;
    }
    void set(Patch patch){
        for(int i=0;i<count;i++) target[i]=std::isfinite(patch[i])?
            std::clamp(patch[i],i==attack?.01f:i==release?.1f:0.f,i==attack?8.f:i==release?20.f:1.f):scenes[0].values[i];
    }
    void noteOn(int key,float velocity){
        Voice* slot=&voices[0];
        for(auto& v:voices){
            if(!v.active){slot=&v;break;}
            const float cost=v.env*v.vel+(v.down?2:0);
            const float best=slot->env*slot->vel+(slot->down?2:0);
            if(cost<best || (cost==best && v.age<slot->age)) slot=&v;
        }
        if(slot->active) stolen=true;
        *slot={}; slot->key=std::clamp(key,0,127); slot->vel=std::clamp(velocity,0.f,1.f);
        slot->active=slot->down=true; slot->age=++age;
        slot->group=wrap(slot->key*.618034f+wind); slot->load=.58f*wrap(slot->key*.4142f);
        slot->colour.zone=(slot->key*3+slot->key/7)%Moss::zones;
        slot->colour.seed=0x7890abcdu^(uint32_t(slot->key)*7121u);
        slot->grainSeed=slot->colour.seed^0xb1524713u;
        changed=true;
        slot->fall=std::exp(-6.91f/(sr*p[release]));
        if(p[recall]>.001f)archive.strike(slot->key,sr);
    }
    void noteOff(int key){
        for(auto& v:voices) if(v.down && v.key==key){v.down=false;v.sustained=pedal;}
    }
    void sustain(bool enabled){pedal=enabled;if(!enabled)for(auto& v:voices)v.sustained=false;}
    void releaseAll(){sustain(false);for(auto& v:voices)v.down=false;}
    void pitch(float st){changed=true;bend=std::clamp(st,-2.f,2.f);}
    void mod(float m){wheel=std::clamp(m,0.f,1.f);}
    uint64_t mapVersion() const{return revision;}
    void readMap(Moss::Map& map) const{
        moss.copyMap(map);shore.copyMap(map);
        map.fresh=archive.memory.fresh;map.deep=archive.memory.deep;map.ghost={};
        for(auto& g:archive.ghosts)if(g.alive())map.ghost[g.key]=g.env*p[recall];
        map.bird=wild.diving()?wild.time/wild.length:-1.f;
    }
    // The peat outlives panic and prepare. The host saves it with the project.
    const Peat::Memory& remembered() const{return archive.memory;}
    void restore(const Peat::Memory& m){archive.restore(m);++revision;}
    void forget(){archive.forget();++revision;}
    void disturb(int position){touch=position;}
    void mixer(const Mixer& next){stage.mix=next;}
    void invite(int source){
        if(source<residents){stage.visit.request=source;return;}
        if(source==frogStem)shore.invite(moss);
        if(source==snipeStem&&!wild.diving()&&p[snipe]>.001f)wild.wait=0;
        if(source==ghostStem&&p[recall]>.001f){
            // The deepest memory that is not already awake.
            int best=-1;float most=.03f;
            for(int k=0;k<Peat::keys;k++)if(!archive.awake(k)&&archive.memory.deep[k]>most){most=archive.memory.deep[k];best=k;}
            archive.wake(best,sr,0);
        }
    }
    int visitor() const{return stage.visit.which<0&&wild.diving()?int(snipeStem):stage.visit.which;}
    float meter(int k){float x=stage.source[k].reading;stage.source[k].reading=0;return x;}
    float reservoir() const{return level;}
    void render(float* l,float* r,int n,float volume,const Outputs& out={}){
        stage.begin(out,target[separation]+target[freedom]+target[snipe]+target[recall]);
        for(int i=0;i<n;i++){
            Layers frame{};
            if(!tick) control();
            tick=(tick+1)%32;
            float a=0,b=0;
            for(auto& v:voices) if(v.active){
                if(v.down||v.sustained) v.env+=(1-v.env)*v.rise;
                else if((v.env*=v.fall)<.00003f){v.active=false;continue;}
                v.phase=wrap(v.phase+v.inc);
                v.left=wrap(v.left+v.inc*2*(1-v.drift));
                v.right=wrap(v.right+v.inc*2*(1+v.drift));
                const float f=v.inc;
                auto band=[f](float h){return std::clamp((.47f-f*h)*12.f,0.f,1.f);};
                float root=(.42f+.48f*p[peat])*sin1(v.phase)*band(1);
                const auto& habitat=shore.bank[v.colour.zone];
                v.amber+=slow*(habitat.cloud.fruit-v.amber);
                v.red+=slow*(habitat.cran.fruit-v.red);
                v.croak+=slow*(habitat.call-v.croak);
                // Only change the colour of the played note. No independent notes.
                if(v.amber+v.red+v.croak>.00001f){
                    root+=v.amber*(.21f*sin1(2*v.phase)*band(2)+.09f*sin1(4*v.phase)*band(4))
                         +v.red*(.15f*sin1(5*v.phase)*band(5)+.095f*sin1(9*v.phase)*band(9))
                         +(1-p[freedom])*v.croak*(.21f*sin1(v.phase)*band(1)+.33f*sin1(3*v.phase)*band(3)
                                   +.18f*sin1(7*v.phase)*band(7));
                }
                const float shine=v.glow*(.24f*sin1(2*v.phase)*band(2)+.16f*sin1(3*v.phase)*band(3)
                    +(.034f+.18f*v.air)*sin1(4*v.phase)*band(4)+.09f*v.air*sin1(6*v.phase)*band(6));
                // Pressure releases brighten an existing partial with a soft onset.
                const float ring=p[bubbles]*v.ripple*(1-v.ripple)*.76f*sin1(5*v.phase)*band(5);
                const float wing=p[insects]*(.08f+.16f*v.air)*band(2.04f);
                float amp=v.vel*v.env*.156f;
                const float amount=p[ferocity];
                if(amount>.00001f){
                    // Odd polynomial soft clipping of the fundamental, evaluated
                    // as harmonics so that the third and fifth can fade separately.
                    float drive=amount*amount;
                    root+=(.42f+.48f*p[peat])*drive*(.21f*sin1(3*v.phase)*band(3)
                                                  +.045f*drive*sin1(5*v.phase)*band(5));
                    // Independent band-shaped friction, shared between ears.
                    // Exposure follows the voice (and its pressure releases) before
                    // splitting sources. No noise bed and no feedback into ecology.
                    float white=2*randomUnit(v.grainSeed)-1;
                    v.coarse+=grainLow*(white-v.coarse);
                    v.fine+=grainHigh*(white-v.fine);
                    float gritGain=(.86f+.29f*v.ripple)*amount;
                    amp*=(1+gritGain*(v.fine-v.coarse))/(1+.095f*drive);
                }
                auto& c=v.colour;
                float colour=c.enabled?c.tick(sin1(v.phase),sin1(v.phase+.25f),f,slow,p[sheen],p[separation]):0;
                if(stage.active){
                    const float distance=1-p[closeup],foot=1+2.6f*p[closeup];
                    const float bright=distance*(1-c.mix);
                    const float fourth=sin1(4*v.phase)*band(4),sixth=sin1(6*v.phase)*band(6);
                    const float fly=bright*.42f*v.pass*(.24f*sin1(2*v.phase)*band(2)+
                        .16f*sin1(3*v.phase)*band(3)+(.034f+.18f*v.air)*fourth+.09f*v.air*sixth);
                    const float group=bright*(v.glow-.42f*v.pass)*v.swarmAir*(.18f*fourth+.09f*sixth);
                    const float base=bright*(root+shine)-fly-group+distance*colour+foot*c.contactSound;
                    // Keep the low anchor steady as the different layers move away.
                    float loc=v.pan*(1-.66f*p[separation]);
                    a+=amp*base*(1-loc);b+=amp*base*(1+loc);
                    auto add=[&](int k,float x){
                        frame[k].l+=amp*x*(1-v.pan);
                        frame[k].r+=amp*x*(1+v.pan);
                    };
                    frame[mosquito].l+=amp*distance*wing*sin1(v.left)*(1-v.pan);
                    frame[mosquito].r+=amp*distance*wing*sin1(v.right)*(1+v.pan);
                    add(midges,group);add(dragonfly,fly);add(gas,distance*ring);
                    for(int k=0;k<Moss::kinds;k++)add(ground+k,c.feet[k]*foot);
                    // A close fly-by exposes wing harmonics or a short tuned scrape.
                    for(int guest=0;guest<residents;guest++){
                        float closeness=stage.source[guest].proximity;
                        if(closeness<.0001f)continue;
                        if(guest>=ground){
                            int k=guest-ground;
                            float texture=k==Moss::beetle||k==Moss::mite?c.mid:c.high;
                            add(guest,.082f*p[acoustic]*p[tails+k]*closeness*texture);
                        }else if(guest!=gas){
                            float buzz=sin1(6*v.left)*band(12.3f)+.52f*sin1(9*v.right)*band(18.4f);
                            add(guest,.095f*distance*p[insects+guest]*closeness*buzz);
                        }else{
                            add(gas,.1f*distance*p[bubbles]*closeness*sin1(5*v.phase)*band(5));
                        }
                    }
                    continue;
                }
                if(v.colour.enabled){
                    float distance=1-p[closeup];
                    float body=distance*((root+shine)*(1-v.colour.mix)+ring+colour)
                              +(1+2.6f*p[closeup])*v.colour.footfall;
                    a+=amp*(body+distance*wing*sin1(v.left))*(1-v.pan);
                    b+=amp*(body+distance*wing*sin1(v.right))*(1+v.pan);
                    continue;
                }
                a+=amp*(root+shine+ring+wing*sin1(v.left))*(1-v.pan);
                b+=amp*(root+shine+ring+wing*sin1(v.right))*(1+v.pan);
            }
            if(alive){
                // Free voices do not follow any key. Same buses as the residents.
                auto own=wild.tick([this](float x){return sin1(x);});
                frame[frogStem]+=own.frog;frame[snipeStem]+=own.bird;frame[mosquito]+=own.fly;
                for(int k=0;k<Moss::kinds;k++)frame[ground+k]+=Pair{own.feet[k],own.feet[k]};
                frame[ghostStem]+=archive.tick()*p[recall];
                a+=own.air.l;b+=own.air.r;
            }
            output+=slow*(volume-output);
            if(stage.active){
                auto fx=stage.mixFrame(frame,out,i,output,stolen);
                a+=fx.l;b+=fx.r;
            }else{
                for(auto& o:out)if(o.l&&o.r)o.l[i]=o.r[i]=0;
            }
            if(stolen){tailL=oldL-a;tailR=oldR-b;stolen=false;}
            oldL=a+=tailL; oldR=b+=tailR; tailL*=1-slow; tailR*=1-slow;
            mist.tick(a,b,p[space]);
            a*=output; b*=output;
            if(!std::isfinite(a)||!std::isfinite(b)){panic();output=0;a=b=0;}
            dc[0]+=dcCoef*(a-dc[0]); dc[1]+=dcCoef*(b-dc[1]); a-=dc[0];b-=dc[1];
            const float wanted=.87f/std::max(.87f,std::max(std::abs(a),std::abs(b)));
            gain=std::min(wanted,1-(1-gain)*limitRelease);
            l[i]=a*gain;r[i]=b*gain;
        }
    }
private:
    bool stolen=false;
    float output=0;
};
}
