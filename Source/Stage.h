#pragma once
#include "Head.h"
#include "Moss.h"

namespace bog {
// Each sound has a fixed stereo pair in addition to the main output.
// The indices in this enum are also the order of the VST3 aux buses.
// Residents can make a close visit. Later sources have voices of their own.
enum Stem { mosquito, midges, dragonfly, gas, ground, residents=ground+Moss::kinds,
            frogStem=residents, snipeStem, ghostStem, stems };
struct Outlet {float *l=nullptr,*r=nullptr;};
using Outputs=std::array<Outlet,stems>;
using Layers=std::array<Pair,stems>;
struct Strip {
    float gain=1,angle=0,depth=.5f;
    bool separate=false;
};
struct Mixer {
    bool headphones=false;
    float visits=0;
    std::array<Strip,stems> strip{};
};

struct Protection {
    Pair dc{};
    float limit=1;
    Pair run(Pair x,float alpha,float release){
        if(!std::isfinite(x.l)||!std::isfinite(x.r)){*this={};return {};}
        dc.l+=alpha*(x.l-dc.l);dc.r+=alpha*(x.r-dc.r);
        x.l-=dc.l;x.r-=dc.r;
        float wanted=.87f/std::max({.87f,std::abs(x.l),std::abs(x.r)});
        limit=std::min(wanted,1-(1-limit)*release);
        return x*limit;
    }
};

// A visit only changes a sounding source. Nothing here triggers MIDI notes.
// Independent randomness keeps the moss simulation identical with visits off.
struct Visits {
    uint32_t seed=0x9fe2351b;
    int which=-1,request=-1;
    float time=0,duration=1,wait=2.2f,side=1,amount=0;
    void update(float dt,float frequency,const std::array<float,stems>& audible){
        if(request>=0 && request<residents && audible[request]>0){
            which=request;time=0;
        }else if(which<0 && frequency>0){
            float total=0;
            for(float w:audible)total+=w;
            if(total>0 && (wait-=dt*(.24f+frequency*1.35f))<=0){
                float pick=randomUnit(seed)*total;
                for(int j=0;j<residents;j++)if((pick-=audible[j])<0){which=j;break;}
                time=0;
            }
        }
        request=-1;
        if(which<0){amount=0;return;}
        if(time==0){
            side=randomUnit(seed)<.5f?-1.f:1.f;
            const float length[]={2.6f,2.2f,1.35f,.85f,.63f,1.4f,1.05f,1.9f,.89f};
            duration=length[which]*(.82f+.56f*randomUnit(seed));
        }
        time+=dt;
        float u=unit(time/duration);
        float shape=unit(std::min(u*3.2f,(1-u)*2.1f));
        amount=shape*shape*(3-2*shape);
        if(u>=1 || audible[which]==0){
            which=-1;amount=0;
            wait=3.1f+randomUnit(seed)*7.8f;
        }
    }
};

// Position, distance and filtering move smoothly, even when a bus is switched.
struct Emitter {
    Head head;
    Protection safety;
    float gain=1,send=0,az=0,el=0,pan=0,focus=0,weight=1;
    float blend=0,attenuation=1,proximity=0;
    float tone=0,shading=0,low=0,reading=0;
    bool routed=false;
    Pair last{},residual{};
    void aim(const Strip& strip,float angle,float elevation,float width,
             const Visits& visit,int index,float dt){
        float approach=index==visit.which?visit.amount:0;
        proximity+=std::min(1.f,dt*36)*(approach-proximity);
        float progress=unit(visit.time/visit.duration);
        float flyby=visit.side*(104-95*progress+16*std::sin(12*progress));
        float a=angle+strip.angle;
        // Approach from the nearer side of the circle, never jump across it.
        a+=approach*std::remainder(flyby-a,360.f);
        float h=elevation+approach*(11+22*std::sin(9*progress)-elevation);
        float k=dt*(8+20*approach);
        az=std::remainder(az+k*std::remainder(a-az,360.f),360.f);
        el+=k*(h-el);
        pan=.86f*std::sin(az*.017453293f);

        float d=(strip.depth-.5f)*2;
        focus=std::max({width,unit(std::abs(strip.angle)/35),proximity});
        float range=std::max(0.f,d)*(1-proximity);
        weight=(1-.48f*d)*(1+1.12f*proximity);
        shading=.70f*range-.32f*proximity;
    }
    Pair tick(Pair x,const Strip& strip,const Bank& bank,float ears,float slew,float filter){
        gain+=slew*(strip.gain-gain);
        send+=slew*((routed?1.f:0.f)-send);
        blend+=slew*(focus-blend);
        attenuation+=slew*(weight-attenuation);
        tone+=slew*(shading-tone);
        float mid=.5f*(x.l+x.r),side=.5f*(x.l-x.r);
        low+=filter*(mid-low);
        float point=mid+tone*(low-mid);
        float s=side*(1-.76f*blend);
        float balance=blend*pan;
        float norm=1/(1+.38f*balance*balance);
        Pair normal={(point*(1-balance)+s)*norm,(point*(1+balance)-s)*norm};
        if(ears>0){
            auto spatial=head.tick(bank,point,az,el);
            // Preserve a little of the detuned mosquito pair when it beats in mono.
            spatial.l+=.16f*side;spatial.r-=.16f*side;
            spatial.l*=1-proximity*pan*.54f;
            spatial.r*=1+proximity*pan*.54f;
            normal=normal*(1-ears)+spatial*ears;
        }
        normal=normal*(gain*attenuation);
        reading=std::max(reading,std::max(std::abs(normal.l),std::abs(normal.r)));
        return normal;
    }
};

struct Stage {
    Bank bank;
    Mixer mix;
    Visits visit;
    std::array<Emitter,stems> source{};
    float headphoneMix=0,filter=0,slew=0,dc=0,release=0;
    bool active=false,first=true;
    bool wild=false;                       // free sources in use
    float frogAz=0,birdAz=0,birdEl=45;
    void place(float dt,float wind){
        if(!active)return;
        auto set=[&](int k,float az,float el,float width){source[k].aim(mix.strip[k],az,el,width,visit,k,dt);};
        set(frogStem,frogAz,-16,0);
        set(snipeStem,birdAz,birdEl,1);
        set(ghostStem,70*std::sin(6.28318f*wind),-30,0);
    }
    void reset(){
        for(auto& e:source)e=Emitter{};
        visit={};active=false;first=true;
        headphoneMix=mix.headphones?1:0;
    }
    void prepare(float sr){
        bank.prepare(sr);reset();
        filter=1-std::exp(-6.2831853f*1250/sr);
        slew=1-std::exp(-1/(sr*.009f));
        dc=1-std::exp(-6.2831853f*7/sr);
        release=std::exp(-1/(sr*.14f));
    }
    void begin(const Outputs& out,float width){
        active=active||width>0||mix.headphones||mix.visits>0||visit.request>=0;
        for(int k=0;k<stems;k++){
            auto& e=source[k];
            const auto& s=mix.strip[k];
            e.routed=s.separate && out[k].l && out[k].r;
            if(first){e.send=e.routed?1:0;e.gain=s.gain;}
            active=active||e.routed||s.angle!=0||s.depth!=.5f||s.gain!=1;
        }
        first=false;
    }
    void position(float dt,float width,float wind,float flight,float swarm,
                  const Moss& mat,const std::array<float,stems>& audible){
        if(!active)return;
        visit.update(dt,mix.visits,audible);
        auto set=[&](int k,float az,float el){
            source[k].aim(mix.strip[k],az,el,width,visit,k,dt);
        };
        set(mosquito,wind*720+47,12+29*std::sin(12.56637f*flight));
        set(midges,128+48*std::sin(6.28318f*wind),28+18*swarm);
        set(dragonfly,315-360*flight,17+33*std::cos(6.28318f*flight));
        set(gas,-52+43*std::sin(6.28318f*flight),-28);
        constexpr float offsets[]={-49,73,4,-125,139};
        for(int k=0;k<Moss::kinds;k++){
            auto& loc=mat.source[k];
            set(ground+k,offsets[k]+63*loc.x,-21+9*loc.y);
        }
    }
    Pair mixFrame(const Layers& frame,const Outputs& out,int sample,float volume,bool stolen){
        headphoneMix+=slew*((mix.headphones?1.f:0.f)-headphoneMix);
        if(headphoneMix<.00001f)headphoneMix=0;
        if(headphoneMix>.99998f)headphoneMix=1;
        Pair main{};
        const int used=wild?stems:residents;
        for(int k=used;k<stems;k++)if(out[k].l&&out[k].r)out[k].l[sample]=out[k].r[sample]=0;
        for(int k=0;k<used;k++){
            auto& e=source[k];
            Pair raw=frame[k];
            if(stolen)e.residual=e.last+raw*(-1);
            e.last=raw+e.residual;
            e.residual=e.residual*(1-slew);
            Pair signal=e.tick(e.last,mix.strip[k],bank,headphoneMix,slew,filter);
            if(out[k].l && out[k].r){
                // Aux is post positioning but dry, with its own DC block and limiter.
                auto x=e.safety.run(signal*(volume*e.send),dc,release);
                out[k].l[sample]=x.l;out[k].r[sample]=x.r;
                main+=signal*(1-e.send);
            }else{
                main+=signal;
                e.send=0;e.safety={};
            }
        }
        return main;
    }
};
}
