#include "../Source/Bog.h"
#include <cstdio>
#include <cstdlib>
static void check(bool b){ if(!b) std::abort(); }
static void ecology(){
    using namespace bog;
    Moss m;
    m.reset();
    Moss::Densities all{};
    all.fill(1);
    Moss::Pressure water{};
    water.fill(1);
    for(int t=0;t<Moss::hz*100;t++)m.step(water,.76f,all);
    float traffic=0,weight=0,wet=0;
    for(const auto& c:m.field){
        for(float x:{c.wet,c.trail,c.food,c.dent,c.fear,c.wave})check(x>=0&&x<=1);
        traffic+=c.trail;weight+=c.dent;wet+=c.wet;
    }
    check(traffic>0 && weight>0 && wet>550);
    int total=0;
    for(int n:m.number)total+=n;
    check(total==Moss::capacity);
    for(auto& a:m.animals)check(a.position>=0 && a.position<Moss::cells);
    m.reset();
    m.step({},.5f,{},0);
    check(m.field[0].wave==1 && m.local[0].jump>0);
    for(int i=0;i<200;i++)m.step({},.5f,{});
    check(m.field[0].wave<.001f && m.field[0].dent>.1f);
}
static std::vector<float> sample(bog::Patch p,int block=173,bool chord=true,bool touch=false){
    bog::Bog engine;engine.set(p);engine.prepare(32000);
    engine.noteOn(48,.8f);
    if(chord)engine.noteOn(60,.7f);
    if(touch)engine.disturb(0);
    int n=32000*2;
    std::vector<float> v(2*n);
    for(int at=0;at<n;at+=block)
        engine.render(v.data()+at,v.data()+n+at,std::min(block,n-at),1);
    return v;
}
static void routes(){
    using namespace bog;
    Patch a=scenes[0].values;a[attack]=.05f;
    auto reference=sample(a);
    for(int i=0;i<9;i++){
        auto p=scenes[i].values;
        for(int j=grit;j<=closeup;j++)if(j!=activity)check(p[j]==0);
    }
    for(int j=9;j<17;j++)check(scenes[j].values[closeup]==0);
    auto b=a;b[activity]=1;
    for(int i=tails;i<count;i++)b[i]=1;
    check(reference==sample(b,97,true,true));
    for(auto route:{grit,fog,erosion,resonance,coupling,acoustic,spectral,modulation}){
        b=a;b[route]=1;
        check(reference!=sample(b));
    }
    b=a;b[resonance]=1;
    check(sample(a,173,false)==sample(b,173,false));
    b=scenes[9].values;
    check(sample(b)==sample(b,256));
    check(sample(b)!=sample(b,173,true,true));
    b=scenes[17].values;
    check(b[closeup]==1 && b[acoustic]==1);
    b[acoustic]=0;
    for(auto x:sample(b))check(x==0);
}
int main(){
    ecology();routes();
    for(float sr:{44100.f,48000.f,96000.f}){
        for(auto& scene:bog::scenes){
            bog::Bog engine;
            engine.set(scene.values);engine.prepare(sr);
            float l[257],r[257];double energy=0;
            engine.render(l,r,257,1);
            for(float x:l)check(x==0);
            engine.noteOn(57,.82f);
            for(int i=0;i<420;i++){
                if(i==140){engine.sustain(true);engine.noteOff(57);}
                if(i==300)engine.sustain(false);
                engine.render(l,r,257,1);
                for(int j=0;j<257;j++){
                    check(std::abs(l[j])<=.871f && std::abs(r[j])<=.871f);
                    energy+=l[j]*l[j];
                }
            }
            check(energy>1);
            for(int i=0;i<80;i++){
                engine.noteOn(i%12+52,1);
                engine.render(l,r,257,4);
                for(int j=0;j<257;j++)check(std::abs(l[j])<=.871f && std::abs(r[j])<=.871f);
            }
            engine.panic();engine.render(l,r,257,1);
            for(int j=0;j<257;j++)check(l[j]==0 && r[j]==0);
        }
    }
    puts("Suo OK");
}
