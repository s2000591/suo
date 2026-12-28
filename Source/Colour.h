#pragma once
#include "Moss.h"

namespace bog {
// Two quadrature components driven by independent excitations. A damped
// rotation centres the noise on a harmonic of the held note, even in a bend.
struct Resonator {
    float x=0,y=0,c=0,s=0,excite=0;
    void tune(float phase,float width,float rate){
        float r=std::exp(-6.2831853f*width/rate);
        c=r*std::cos(6.2831853f*phase);
        s=r*std::sin(6.2831853f*phase);
        excite=std::sqrt(3.f*(1-r*r));
    }
    float tick(uint32_t& seed){
        float t=c*x-s*y+excite*(2*randomUnit(seed)-1);
        y=s*x+c*y+excite*(2*randomUnit(seed)-1);
        return x=t;
    }
};

struct Colour {
    static constexpr int top=18;
    float partial[top+1]{},goal[top+1]{},matches[top+1]{};
    Resonator haze[4];
    uint32_t seed=1;
    float incidence=0, burst=0, brush=0, sound=0, soften=0, mix=0, wash=0;
    float contactSound=0, footfall=0, area=0, tint=0, stir=0, ripple=0, unionGain=0;
    Moss::Densities steps{},stepTarget{},feet{};
    float leap=0,leapTarget=0,high=0,mid=0,stalk=0,stalkTarget=0;
    int zone=0;
    bool enabled=false;
    static float band(float f){return unit((.47f-f)*12.f);}
    void spectrum(float movement,float grain,float fog,float crumble,
                  float sympathy,float contact,float filter,float influence,
                  const Moss::Zone& z){
        area=filter*(.32f*z.weight+.23f*z.traffic+.56f*z.grazing);
        stir=influence*(.32f*z.traffic+.36f*z.rustle+.5f*z.shiver+.62f*z.jump);
        tint=filter*(.14f*z.wet+.64f*z.rustle+.76f*z.jump+.28f*z.shiver);
        const float erode=crumble*(.24f+.76f*movement);
        const float bow=unit(grain*(.86f+.14f*movement)+(.44f*area+.54f*tint)*(1-.66f*grain));
        wash=fog*(.38f+.52f*movement+.24f*z.shiver*filter)+.49f*erode;
        sound=contact*(.1f*z.traffic+.75f*z.rustle+.41f*z.shiver);
        incidence=contact*z.jump;
        leapTarget=contact*z.leaps;stalkTarget=contact*z.stalk;
        for(int k=0;k<Moss::kinds;k++){
            float traffic=k==Moss::ant?.1f*z.traffic:0;
            stepTarget[k]=contact*(traffic+.75f*z.steps[k]+.41f*z.ring[k]);
        }
        soften=unit(.31f*bow+.28f*fog+.18f*erode);
        float centre=2.7f+6.3f*movement+6*tint-3*area;
        unionGain=0;
        for(int h=2;h<=top;h++){
            // A moving emphasis and two differently paced erosion fronts.
            float a=(h-centre)*.49f;
            float b=(h-14+5*movement+4*area)*.35f;
            float ridge=.16f+.84f/(1+a*a)+.36f/(1+b*b);
            float loss=unit(erode*(.19f+.095f*h)*(.7f+.3f*std::cos(h*2.7f+centre)));
            float related=sympathy*matches[h];
            unionGain+=related*.08f;
            float saw=(h%2?1.f:.74f)*1.16f/(h+1.f)*ridge;
            saw*=1.f/(1+.08f*h*(area+erode));
            float resonance=related*(.1f+.21f*movement)/std::sqrt(float(h));
            goal[h]=((bow*bow*.7f+bow*.42f)*saw*(1-loss)+resonance);
        }
    }
    void tune(float f,float rate,float fog,float crumble,float wet){
        static constexpr int ratios[]={1,3,6,11};
        for(int i=0;i<4;i++){
            float width=(1.1f+1.6f*i*i)*(1+fog*1.25f+crumble*1.9f+wet*.6f);
            haze[i].tune(f*ratios[i],width,rate);
        }
    }
    float tick(float sinPhase,float cosPhase,float f,float slew,float sheen,float detail){
        // Sine recurrence gives exact integer partials with just two lookups.
        float prev=0,now=sinPhase,colour=0;
        for(int h=2;h<=top;h++){
            float next=2*cosPhase*now-prev;
            prev=now;now=next;
            partial[h]+=slew*(goal[h]-partial[h]);
            colour+=(partial[h]+(h%4==0?.036f*sheen:0))*now*band(h*f);
        }
        // A quiet octave-rich shimmer. Spectral taper follows the played pitch.
        if(sheen>0){
            float extra=.058f*sinPhase*cosPhase*2*band(2*f);
            for(int h=19;h<=32;h++){
                float next=2*cosPhase*now-prev;
                prev=now;now=next;
                float level=(h%4==0?.021f:h%2==0?.011f:.004f);
                extra+=level*now*band(h*f);
            }
            colour+=sheen*extra;
        }
        mix+=slew*(soften-mix);
        burst+=slew*(incidence-burst);brush+=slew*(sound-brush);
        float n0=haze[0].tick(seed)*band(f), n1=haze[1].tick(seed)*band(3*f);
        float n2=haze[2].tick(seed)*band(6*f), n3=haze[3].tick(seed)*band(11*f);
        ripple+=slew*(wash-ripple);
        float mist=ripple*(.25f*n0+.20f*n1+.134f*n2+.091f*n3);
        float walk=.14f*n1+.115f*n2+.068f*n3,hop=.079f*n2+.156f*n3;
        footfall=brush*walk+burst*hop;
        high=n3;mid=n2;
        leap+=slew*(leapTarget-leap);
        const float tone[]={.09f*n2+.15f*n3, .18f*n1+.07f*n0,
                            .22f*n2+.14f*n3, .36f*n1+.16f*n2,.11f*n1+.16f*n3};
        for(int k=0;k<Moss::kinds;k++){
            steps[k]+=slew*(stepTarget[k]-steps[k]);
            feet[k]=steps[k]*(walk+detail*(tone[k]-walk));
        }
        feet[Moss::springtail]+=leap*hop;
        // Bring the slow grazers and light spider steps up to a usable level.
        // Leave the short, loud pounce itself unchanged.
        stalk+=slew*(stalkTarget-stalk);
        feet[Moss::mite]*=1+15*detail;
        feet[Moss::spider]+=stalk*detail*(.12f*n1+.15f*n3);
        // A finger touching the moss belongs to Main, never to an animal.
        float remaining=brush;
        for(float amount:steps)remaining-=amount;
        contactSound=(remaining>1.e-5f?remaining*walk:0.f)+(burst-leap>1.e-5f?(burst-leap)*hop:0.f);
        return colour+mist;
    }
};
}
