#pragma once
#include "Shore.h"
#include "Peat.h"

namespace bog {
// Animals with voices of their own. They need no keyboard. "Freedom" moves
// their pitch from the played harmony (0) to their natural voice (1).
struct Wild {
    struct Control { float freedom=0,snipe=0,insects=0,acoustic=0,pace=0,air=0; };
    struct Tuner {
        // Sounding fundamentals in Hz, or the strongest memory when nothing plays.
        float root[13]{};int number=0;
        float pull(float natural,float freedom) const{
            float best=0,least=100;
            for(int i=0;i<number;i++){
                float target=root[i]*std::max(1.f,std::round(natural/root[i]));
                float away=std::log2(target/natural);
                if(std::abs(away)<least){least=std::abs(away);best=away;}
            }
            return std::exp2((1-freedom)*best);
        }
    };
    // A struck, decaying resonance. Pulses enter the sine side: no click.
    struct Ring {
        float x=0,y=0,c=0,s=0;
        void tune(float f,float seconds,float rate){
            float r=std::exp(-1/(seconds*rate)),w=tau2*std::min(f/rate,.45f);
            c=r*std::cos(w);s=r*std::sin(w);
        }
        float tick(float hit){
            y+=hit;
            float t=c*x+s*y;y=c*y-s*x;
            return x=t;
        }
    };
    struct Frog {
        Ring low,high;
        float phase=0,env=0,goal=0,pitch=1,since=1,breath=0;
        bool calling=false;
    };
    struct Gnat {
        float phase=0,orbit=0,wobble=0,wing=0,close=0,goal=1,pan=0,panGoal=0,f=0,inc=0,pitch=1,next=0;
    };
    static constexpr float tau2=6.2831853f;
    static constexpr int gnats=3;
    std::array<Frog,Moss::zones> frogs{};
    std::array<Gnat,gnats> flies{};
    float feet[Moss::kinds]{},feetGoal[Moss::kinds]{},grain[Moss::kinds][2]{};
    Pair gust{},floor{};
    float gustGain=0,gustGoal=0,gustCut=0;
    uint32_t seed=1;
    float rate=48000,soft=0,quick=0,puff=0,noiseScale=1;
    // Snipe: outer tail feathers hum in a dive, chopped by the wing beats.
    float wait=6,time=0,length=0,hum=0,beat=0,birdInc=0,beatInc=0,birdGain=0,birdGoal=0,birdPitch=1;
    float azimuth=0,elevation=45,from=0,sweep=0;
    int series=0;
    Resonator feather;
    int loudest=0;
    void prepare(float sr){
        rate=sr;soft=1-std::exp(-1/(sr*.022f));quick=1-std::exp(-1/(sr*.004f));puff=1-std::exp(-1/(sr*.0007f));
        noiseScale=std::sqrt(sr/48000);
        reset();
    }
    void reset(){
        frogs={};flies={};gust=floor={};gustGain=gustGoal=0;
        for(int k=0;k<Moss::kinds;k++)feet[k]=feetGoal[k]=grain[k][0]=grain[k][1]=0;
        seed=0x2c91e6b3u;wait=4+5*randomUnit(seed);
        time=length=hum=beat=birdGain=birdGoal=0;series=0;feather={};
        for(auto& g:flies){g.orbit=randomUnit(seed);g.phase=randomUnit(seed);g.f=430+230*randomUnit(seed);}
    }
    bool diving() const{return length>0;}
    // Common frogs purr, moor frogs bubble like air leaving a sunken bottle.
    static bool bubbling(int z){return z%2;}
    void dive(const Tuner& tuner,float freedom){
        length=1.7f+.8f*randomUnit(seed);time=0;
        birdPitch=tuner.pull(385,freedom)*(1+.05f*freedom*(randomUnit(seed)-.5f));
        from=-150+300*randomUnit(seed);
        sweep=(randomUnit(seed)<.5f?-1:1)*(70+80*randomUnit(seed));
    }
    void control(float dt,const Control& p,const Shore& shore,const Moss& moss,const Tuner& tuner,float wind,bool allowed){
        const float w=p.freedom,voice=w*(2-w);
        int best=-1;float top=.01f;
        for(int z=0;z<Moss::zones;z++){
            auto& f=frogs[z];
            f.goal=voice*shore.bank[z].body;
            const float natural=(bubbling(z)?355.f:415.f)*(1+.026f*(z-3.5f));
            if(shore.bank[z].body>0&&!f.calling){
                f.calling=true;f.phase=1;f.pitch=tuner.pull(natural,w);
            }
            if(shore.bank[z].body<=0)f.calling=false;
            if(f.goal>top){top=f.goal;best=z;}
            if(!f.calling&&f.env<.0001f)continue;
            f.since+=dt;
            if(bubbling(z)){
                // Pitch climbs inside every bubble.
                float rise=1+.62f*unit(f.since/.075f);
                f.low.tune(natural*f.pitch*rise,.030f,rate);
                f.high.tune(natural*f.pitch*rise*2.02f,.012f,rate);
            }else{
                f.low.tune(natural*f.pitch,.017f,rate);
                f.high.tune(natural*f.pitch*2.71f,.008f,rate);
            }
        }
        if(best>=0)loudest=best;
        for(int j=0;j<gnats;j++){
            auto& g=flies[j];
            const float rough=dt*(.035f+.13f*p.pace)*(1+.37f*j);
            g.orbit+=rough;g.orbit-=std::floor(g.orbit);
            g.wobble+=dt*(.7f+.3f*j);g.wobble-=std::floor(g.wobble);
            if((g.next-=dt)<0){g.next=3+4*randomUnit(seed);g.goal=tuner.pull(g.f,w);}
            g.pitch+=std::min(1.f,dt*3)*(g.goal-g.pitch);
            // Mostly far away, sometimes right past the ear.
            const float a=tau2*g.orbit;
            const float x=std::sin(a)+.45f*std::sin(3*a+j),y=1.15f+std::cos(2*a+2.1f*j)+.3f*std::sin(5*a);
            const float d=.12f+x*x*.5f+y*y;
            g.close=voice*p.insects*.016f/d;
            g.panGoal=std::clamp(x*1.1f,-.92f,.92f);
            const float speed=std::cos(a)*.022f+.012f*std::sin(tau2*g.wobble);
            g.inc=g.f*g.pitch*(1+speed)/rate;
        }
        for(int k=0;k<Moss::kinds;k++){
            float sum=0;
            for(auto& z:moss.local)sum+=z.steps[k]+(k==Moss::springtail?.5f*z.leaps:k==Moss::spider?.3f*z.stalk:0);
            feetGoal[k]=voice*p.acoustic*unit(sum*.55f);
        }
        const float swell=.5f+.32f*std::sin(tau2*wind)+.18f*std::sin(tau2*(3*wind+.2f));
        gustGoal=voice*p.air*(.25f+.75f*swell);
        gustCut=1-std::exp(-tau2*(230+620*swell)/rate);
        if(diving()){
            time+=dt;
            const float u=unit(time/length);
            const float speed=std::sin(3.14159265f*std::pow(u,.8f));
            birdGoal=speed*speed*(.45f+.55f*p.snipe);
            const float f=385*birdPitch*(.84f+.25f*speed-.05f*u);
            birdInc=f/rate;beatInc=(9.6f+1.9f*speed)/rate;
            feather.tune(birdInc,14,rate);
            azimuth=from+sweep*u;elevation=50-46*speed;
            if(u>=1){
                length=0;birdGoal=0;
                series=series>0?series-1:0;
                wait=series>0?2.2f+2*randomUnit(seed):(7+9*randomUnit(seed))*(1+3.2f*(1-p.snipe));
            }
        }else if(p.snipe>.00001f&&allowed&&(wait-=dt)<=0){
            if(series==0)series=1+int(3*randomUnit(seed));
            dive(tuner,w);
        }
    }
    struct Frame { Pair frog,bird,fly,air; float feet[Moss::kinds]; };
    template<class Sine> Frame tick(Sine&& sin1){
        Frame out{};
        for(int z=0;z<Moss::zones;z++){
            auto& f=frogs[z];
            f.env+=soft*(f.goal-f.env);
            if(!f.calling&&f.env<.0001f)continue;
            float hit=0;
            f.phase+=(bubbling(z)?5.4f+.17f*z:25.f+.8f*z)/rate;
            if(f.phase>=1){f.phase-=std::floor(f.phase);f.since=0;hit=.82f+.36f*randomUnit(seed);}
            // Spread the puff over about a millisecond.
            f.breath+=.5f*hit-puff*f.breath;
            const float push=f.breath*puff;
            float x=f.low.tick(push)+(bubbling(z)?.22f:.52f)*f.high.tick(push);
            x*=f.env*(bubbling(z)?1.15f:1.25f);
            const float pan=.8f*(z/3.5f-1);
            out.frog.l+=x*(1-pan);out.frog.r+=x*(1+pan);
        }
        for(auto& g:flies){
            g.pan+=soft*(g.panGoal-g.pan);
            g.wing+=soft*(g.close-g.wing);
            g.phase+=g.inc;g.phase-=std::floor(g.phase);
            if(g.wing<.00001f)continue;
            float x=.5f*sin1(g.phase)+.34f*sin1(2*g.phase)+.21f*sin1(3*g.phase)+.12f*sin1(4*g.phase)+.07f*sin1(6*g.phase);
            x*=g.wing;
            out.fly.l+=x*(1-g.pan);out.fly.r+=x*(1+g.pan);
        }
        static constexpr float lo[]={.32f,.045f,.24f,.11f,.16f},hi[]={.62f,.16f,.45f,.24f,.42f};
        static constexpr float level[]={.20f,.62f,.17f,.42f,.30f};
        for(int k=0;k<Moss::kinds;k++){
            feet[k]+=quick*(feetGoal[k]-feet[k]);
            if(feet[k]<.00001f)continue;
            // Sparse grains instead of a steady hiss: single feet, not rain.
            float r=randomUnit(seed);
            float white=r<.03f?(r/.03f*2-1)*3.2f:0;
            grain[k][0]+=lo[k]/noiseScale*(white-grain[k][0]);
            grain[k][1]+=hi[k]/noiseScale*(white-grain[k][1]);
            out.feet[k]=feet[k]*level[k]*(grain[k][1]-grain[k][0]);
        }
        gustGain+=soft*(gustGoal-gustGain);
        if(gustGain>.00001f){
            auto blow=[&](float& a,float& b){
                a+=gustCut*(2*randomUnit(seed)-1-a);
                b+=.012f/noiseScale*(a-b);
                return (a-b)*gustGain*.16f*noiseScale;
            };
            out.air={blow(gust.l,floor.l),blow(gust.r,floor.r)};
        }
        birdGain+=soft*(birdGoal-birdGain);
        if(birdGain>.00001f){
            hum+=birdInc;hum-=std::floor(hum);
            beat+=beatInc;beat-=std::floor(beat);
            const float chop=.5f+.5f*sin1(beat);
            const float gate=.10f+.90f*chop*chop;
            float x=.62f*sin1(hum)+.27f*sin1(2*hum)+.13f*sin1(3*hum)+.05f*sin1(4*hum)+.20f*feather.tick(seed);
            x*=birdGain*gate*.17f;
            out.bird={x,x};
        }
        return out;
    }
};
}
