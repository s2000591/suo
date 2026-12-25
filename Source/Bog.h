#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace bog {
enum Control { peat, water, insects, swarm, wings, bubbles, binding, pace, memory, attack, release, space, count };
using Patch = std::array<float,count>;
struct Scene { const char* name; Patch values; };
inline constexpr Scene scenes[] = {
 {"Halla",        {.64,.54,.19,.41,.19,.15,.93,.28,.66,1.8,7.5,.57}},
 {"Kesäyön parvi",{.38,.42,.49,.82,.35,.08,.82,.42,.7,2.7,9,.62}},
 {"Mustavesi",    {.94,.19,.06,.17,.1,.47,.97,.19,.89,3.8,12,.69}},
 {"Korennon lento",{.36,.74,.15,.27,.92,.35,.9,.72,.35,.25,4,.46}},
 {"Rahkasammal",  {.81,.48,.12,.19,.23,.58,.9,.46,.74,.07,2.6,.33}},
 {"Sudet sumussa",{.76,.29,.43,.7,.43,.14,.53,.2,.86,5,14,.77}},
 {"Lasisiivet",   {.17,.96,.32,.52,.62,.34,1,.36,.53,1.4,8,.54}},
 {"Ojitus",       {.66,.68,.74,.86,.89,.98,.15,.96,.19,.13,2,.29}},
 {"Yötön yö",    {.57,.55,.26,.56,.14,.18,.98,.09,.96,7,18,.84}}
};
inline constexpr float tau=6.28318530718f;
struct Voice {
    bool active=false, down=false, sustained=false;
    int key=0; uint64_t age=0;
    float phase=0, left=0, right=0, group=0, env=0, vel=0, load=0, ripple=0;
    float inc=0, drift=0, pan=0, glow=0, air=0, rise=0, fall=0;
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
    Mist mist;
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
        for(auto& v:voices) if(v.active){
            const float id=wrap(v.key*.618034f);
            // Coupled phases affect brightness only. No quantiser or generated notes.
            const float pull=p[swarm]*level*cloud*.31f*sin1(centre-v.group);
            v.group=wrap(v.group+rate*dt*(.055f+.09f*id+pull));
            const float breath=.5f+.5f*sin1(v.group);
            const float pass=std::pow(std::max(0.f,sin1(flight+id*.43f)),6.f)*p[wings];
            v.pan=.33f*sin1(id)+.22f*sin1(wind+id)+.41f*pass*sin1(2*flight+id);
            v.glow=.17f+.78f*p[water]+.42f*pass+.32f*wheel;
            v.air=p[swarm]*(.2f+.8f*breath)*(.5f+level);
            v.inc=440.f*std::exp2((float(v.key)-69+bend)/12)/sr;
            v.drift=(.00035f+.013f*(1-p[binding]))*(.65f+.55f*breath);
            v.rise=1-std::exp(-4.6f/(sr*p[attack]));
            v.fall=std::exp(-6.91f/(sr*p[release]));
            v.ripple*=std::exp(-dt/(.19f+.54f*p[memory]));
            v.load+=dt*rate*(.12f+.64f*level)*v.env*(.7f+.6f*id);
            if(v.load>=1){v.load-=1;v.ripple=1;}
        }
    }
public:
    Bog(){for(int i=0;i<=4096;i++) sine[i]=std::sin(tau*float(i)/4096);}
    void prepare(float rate){
        sr=std::max(22050.f,rate); mist.prepare(sr);
        fast=1-std::exp(-32/(sr*.035f)); slow=1-std::exp(-1/(sr*.006f));
        dcCoef=1-std::exp(-tau*7/sr); limitRelease=std::exp(-1/(sr*.14f));
        p=target; panic(); output=0; age=0; bend=wheel=wind=flight=0;
    }
    void panic(){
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
        slot->group=wrap(key*.618034f+wind); slot->load=.58f*wrap(key*.4142f);
        slot->fall=std::exp(-6.91f/(sr*p[release]));
    }
    void noteOff(int key){
        for(auto& v:voices) if(v.down && v.key==key){v.down=false;v.sustained=pedal;}
    }
    void sustain(bool enabled){pedal=enabled;if(!enabled)for(auto& v:voices)v.sustained=false;}
    void releaseAll(){sustain(false);for(auto& v:voices)v.down=false;}
    void pitch(float st){bend=std::clamp(st,-2.f,2.f);}
    void mod(float m){wheel=std::clamp(m,0.f,1.f);}
    float reservoir() const{return level;}
    void render(float* l,float* r,int n,float volume){
        for(int i=0;i<n;i++){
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
                const float root=(.42f+.48f*p[peat])*sin1(v.phase)*band(1);
                const float shine=v.glow*(.24f*sin1(2*v.phase)*band(2)+.16f*sin1(3*v.phase)*band(3)
                    +(.034f+.18f*v.air)*sin1(4*v.phase)*band(4)+.09f*v.air*sin1(6*v.phase)*band(6));
                // Pressure releases brighten an existing partial with a soft onset.
                const float ring=p[bubbles]*v.ripple*(1-v.ripple)*.76f*sin1(5*v.phase)*band(5);
                const float wing=p[insects]*(.08f+.16f*v.air)*band(2.04f);
                const float amp=v.vel*v.env*.156f;
                a+=amp*(root+shine+ring+wing*sin1(v.left))*(1-v.pan);
                b+=amp*(root+shine+ring+wing*sin1(v.right))*(1+v.pan);
            }
            if(stolen){tailL=oldL-a;tailR=oldR-b;stolen=false;}
            oldL=a+=tailL; oldR=b+=tailR; tailL*=1-slow; tailR*=1-slow;
            mist.tick(a,b,p[space]);
            output+=slow*(volume-output); a*=output; b*=output;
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
