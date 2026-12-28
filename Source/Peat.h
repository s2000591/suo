#pragma once
#include "Colour.h"
#include "Head.h"

namespace bog {
// Played notes sink into the peat and come back minutes later as ghosts.
// A fixed amount per key: "fresh" fills while a note sounds, seeps down into
// "deep" and fades there. Only deep notes can wake. No allocation, no clocks.
struct Peat {
    static constexpr int keys=128,capacity=6;
    struct Memory { std::array<float,keys> fresh{},deep{}; };
    struct Ghost {
        Resonator tone[4];
        int key=-1;
        float delay=0,time=0,rise=1,length=1,strength=0,env=0,dark=0;
        float weight[4]{};
        bool alive() const{return key>=0;}
    };
    Memory memory;
    std::array<Ghost,capacity> ghosts{};
    uint32_t seed=1;
    float slew=0;
    // Voices only. The memory itself survives a panic and a restart of the host.
    void hush(){ghosts={};seed=0x51d7348du;}
    void forget(){memory={};}
    void restore(const Memory& m){
        for(int k=0;k<keys;k++){
            memory.fresh[k]=std::isfinite(m.fresh[k])?unit(m.fresh[k]):0;
            memory.deep[k]=std::isfinite(m.deep[k])?unit(m.deep[k]):0;
        }
    }
    void press(int key,float amount,float dt){
        float& f=memory.fresh[key];
        f+=dt/6*unit(amount)*(1-f);
    }
    void settle(float dt){
        const float fade=std::exp2(-dt/240); // half-life four minutes
        for(int k=0;k<keys;k++){
            float flow=memory.fresh[k]*std::min(1.f,dt/9);
            memory.fresh[k]-=flow;
            memory.deep[k]=unit(memory.deep[k]*fade+flow*(1-memory.deep[k]));
        }
    }
    static float kinship(int a,int b){
        if(a==b)return .5f;
        static constexpr float by[12]={.9f,.1f,.2f,.55f,.6f,.75f,.12f,.85f,.45f,.5f,.25f,.12f};
        const int d=std::abs(a-b);
        return by[d%12]*(d>31?.6f:1.f);
    }
    bool awake(int key) const{
        for(auto& g:ghosts)if(g.key==key)return true;
        return false;
    }
    int strongest() const{
        int best=-1;float most=.03f;
        for(int k=0;k<keys;k++)if(memory.deep[k]>most){most=memory.deep[k];best=k;}
        return best;
    }
    void wake(int key,float rate,float delay){
        if(key<0||key>=keys||awake(key))return;
        for(auto& g:ghosts){
            if(g.alive())continue;
            g={};
            const float depth=memory.deep[key];
            g.key=key;g.delay=delay;g.strength=std::sqrt(depth);
            g.rise=1.8f+2.2f*randomUnit(seed);
            g.length=g.rise+3+4*randomUnit(seed)+6;
            // An old memory has sunk: slightly flat, darker and less certain.
            const float cents=-3-14*(1-depth);
            const float f=440*std::exp2((key-69+cents*.01f)/12)/rate;
            static constexpr float ratio[]={1,2,3,5};
            static constexpr float level[]={.62f,.34f,.17f,.075f};
            for(int i=0;i<4;i++){
                g.tone[i].tune(f*ratio[i],(.45f+.5f*i)*(1+1.4f*(1-depth)),rate);
                g.weight[i]=level[i]*std::pow(.45f+.55f*depth,float(i))*Colour::band(f*ratio[i]);
            }
            // Waking stirs the peat, so a ghost leaves a little of itself again.
            memory.fresh[key]=unit(memory.fresh[key]+.12f*depth);
            return;
        }
    }
    // A new note calls its nearest relatives.
    void strike(int key,float rate){
        int first=-1,second=-1;float a=.02f,b=.02f;
        for(int k=0;k<keys;k++){
            float s=memory.deep[k]*kinship(k,key);
            if(awake(k)||s<=b)continue;
            if(s>a){second=first;b=a;first=k;a=s;}
            else{second=k;b=s;}
        }
        wake(first,rate,.7f+1.8f*randomUnit(seed));
        wake(second,rate,2.4f+3*randomUnit(seed));
    }
    // Footsteps and frogs shake something loose now and then. The peat answers
    // more readily when nothing is played, but never as a crowd.
    void drift(float dt,float unrest,float silence,float rate){
        int up=0;
        for(auto& g:ghosts)up+=g.alive();
        if(randomUnit(seed)>=dt*(.03f+.13f*silence+.07f*unit(unrest))/(1+up*up))return;
        float total=0;
        for(int k=0;k<keys;k++)if(memory.deep[k]>.03f&&!awake(k))total+=memory.deep[k];
        float pick=randomUnit(seed)*total;
        if(total>0)for(int k=0;k<keys;k++)if(memory.deep[k]>.03f&&!awake(k)&&(pick-=memory.deep[k])<=0){
            wake(k,rate,0);return;
        }
    }
    void control(float dt){
        for(auto& g:ghosts)if(g.alive()){
            if(g.delay>0){g.delay-=dt;continue;}
            g.time+=dt;
            float u=unit(std::min(g.time/g.rise,(g.length-g.time)/6));
            g.env=u*u*(3-2*u)*g.strength;
            if(g.time>=g.length)g.key=-1;
        }
    }
    bool sounding() const{
        for(auto& g:ghosts)if(g.alive())return true;
        return false;
    }
    Pair tick(){
        Pair out{};
        for(int j=0;j<capacity;j++){
            auto& g=ghosts[j];
            if(!g.alive()||g.delay>0)continue;
            g.dark+=slew*(g.env-g.dark);
            float x=0;
            for(int i=0;i<4;i++)x+=g.weight[i]*g.tone[i].tick(seed);
            const float pan=.62f*((j*3)%capacity/2.5f-1);
            x*=.075f*g.dark;
            out.l+=x*(1-pan);out.r+=x*(1+pan);
        }
        return out;
    }
};
}
