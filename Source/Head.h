#pragma once
#include "Kemar.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace bog {
struct Pair {
    float l=0,r=0;
    Pair operator+(Pair b)const{return {l+b.l,r+b.r};}
    Pair operator*(float x)const{return {l*x,r*x};}
    Pair& operator+=(Pair b){l+=b.l;r+=b.r;return *this;}
};

// Filter bank shared by the nine emitters. Resample once, outside processBlock.
// Sparse sinc splatting preserves the response at DC, including at the first tap.
struct Bank {
    static constexpr int maximum=224;
    struct Filter {float tap[maximum]{};};
    Filter h[21][2]{};
    int length=48,hop=1;
    static constexpr int radius=6,capacity=radius*8+1;
    float lowpass[capacity]{};
    float scale=1;
    void prepare(float sr){
        // At double/quad rates, run only the HRTF at base rate. Share the
        // linear-phase anti-alias and reconstruction kernels across sources.
        hop=sr>=176400?4:sr>=88200?2:1;
        float sum=0;
        for(int i=0;i<=2*radius*hop;i++){
            float x=3.14159265f*(i-radius*hop)/hop;
            float w=.42f+.5f*std::cos(x/radius)+.08f*std::cos(2*x/radius);
            lowpass[i]=w*(i==radius*hop?.94f:std::sin(.94f*x)/x);
            sum+=lowpass[i];
        }
        for(float& w:lowpass)w/=sum;
        scale=std::min(sr/(44100.f*hop),4.5f);
        length=(int(std::ceil(48*scale))+9)&~3;
        for(auto& row:h)for(auto& filter:row)filter={};
        for(int i=0;i<48;i++){
            const float centre=i*scale;
            float w[maximum]{},sum=0;
            int lo=std::max(0,int(centre)-5),hi=std::min(length,int(centre)+7);
            for(int j=lo;j<hi;j++){
                float x=(j-centre)*3.14159265f;
                w[j]=(std::abs(x)<1.e-5f?1.f:std::sin(x)/x)*(.5f+.5f*std::cos(x/6));
                sum+=w[j];
            }
            for(int d=0;d<21;d++)for(int e=0;e<2;e++){
                float a=kemar[d].fir[e][i]/(16384.f*sum);
                for(int j=lo;j<hi;j++)h[d][e].tap[j]+=w[j]*a;
            }
        }
    }
};

// Minimum-phase directional filtering and a separate fractional ear delay.
// Directions are in degrees. Positive azimuth points to the right.
struct Head {
    static constexpr int step=128;
    static constexpr int ring=512;
    float data[2*ring]{};
    int pos=0,remaining=0,phase=0,write=0;
    float input[Bank::capacity*2]{};
    Pair delayed[2*Bank::radius+1]{};
    struct Ear {
        Bank::Filter current,delta;
        float delay=0,advance=0;
        float tick(const float* history,int length){
            delay+=advance;
            int n=std::max(0,int(delay));
            float fraction=delay-n;
            const float* past=history+n;
            // Four independent accumulators allow SIMD even with strict FP.
            float y[4]{};
            for(int i=0;i<length;i+=4){
                for(int lane=0;lane<4;lane++){
                    const int j=i+lane;
                    current.tap[j]+=delta.tap[j];
                    y[lane]+=current.tap[j]*(past[j]+fraction*(past[j+1]-past[j]));
                }
            }
            return (y[0]+y[1])+(y[2]+y[3]);
        }
    } ears[2];
    void aim(const Bank& bank,float az,float el){
        az=std::remainder(az,360.f);
        float a=std::abs(az)/30, b=std::clamp(el,-30.f,50.f);
        int x=std::min(5,int(a)), y=b<0?0:1;
        float u=a-x,v=b<0?1+b/30:b/50;
        int k=x+y*7;
        auto blend=[u,v](float nw,float ne,float sw,float se){
            return (nw+u*(ne-nw))*(1-v)+(sw+u*(se-sw))*v;
        };
        float d=bank.scale*blend(kemar[k].delay,kemar[k+1].delay,kemar[k+7].delay,kemar[k+8].delay);
        for(int e=0;e<2;e++){
            int side=az<0?1-e:e;
            auto& ear=ears[e];
            ear.advance=((side==0?d:0)-ear.delay)/step;
            for(int j=0;j<bank.length;j++){
                float next=blend(bank.h[k][side].tap[j],bank.h[k+1][side].tap[j],
                                 bank.h[k+7][side].tap[j],bank.h[k+8][side].tap[j]);
                ear.delta.tap[j]=(next-ear.current.tap[j])/step;
            }
        }
        remaining=step;
    }
    Pair convolve(const Bank& bank,float mono,float az,float el){
        if(!remaining)aim(bank,az,el);
        --remaining;
        pos=(pos-1)&(ring-1);
        data[pos]=data[pos+ring]=mono;
        return {ears[0].tick(data+pos,bank.length),ears[1].tick(data+pos,bank.length)};
    }
    Pair tick(const Bank& bank,float mono,float az,float el){
        if(bank.hop==1)return convolve(bank,mono,az,el);
        if(--write<0)write=Bank::capacity-1;
        input[write]=input[write+Bank::capacity]=mono;
        const int end=2*Bank::radius*bank.hop;
        if(!phase){
            float filtered=0;
            for(int i=0;i<=end;i++)filtered+=bank.lowpass[i]*input[write+i];
            for(int i=2*Bank::radius;i>0;i--)delayed[i]=delayed[i-1];
            delayed[0]=convolve(bank,filtered,az,el);
        }
        Pair sum{};
        for(int i=phase,j=0;i<=end;i+=bank.hop,j++)sum+=delayed[j]*bank.lowpass[i];
        phase=(phase+1)%bank.hop;
        return sum*float(bank.hop);
    }
};
}
