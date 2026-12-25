#include "../Source/Bog.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
#define check(b) do{ if(!(b)){std::fprintf(stderr,"Check failed at line %d: %s\n",__LINE__,#b);std::abort();} }while(false)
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
    for(int i=tails;i<=spiders;i++)b[i]=1;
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
static void binaural(){
    using namespace bog;
    Bank bank;
    for(float sr:{22050.f,44100.f,48000.f,96000.f,192000.f}){
        bank.prepare(sr);
        Head left,right,high;
        double height=0;
        int firstLeft=-1,firstRight=-1;
        for(int i=0;i<1024;i++){
            float impulse=i==256?1.f:0.f;
            Pair a=left.tick(bank,impulse,-90,0),b=right.tick(bank,impulse,90,0);
            Pair c=high.tick(bank,impulse,-90,50);
            check(std::abs(a.l-b.r)<1.e-5f && std::abs(a.r-b.l)<1.e-5f);
            if(std::abs(a.l)>.005f && firstLeft<0)firstLeft=i;
            if(std::abs(a.r)>.005f && firstRight<0)firstRight=i;
            height+=std::abs(a.l-c.l);
        }
        check(firstLeft>=256&&firstRight>firstLeft&&height>.05);
    }
}
static void mixer(){
    using namespace bog;
    // A disconnected send always returns to Main. Summed stems reconstruct
    // the dry mix, even for headphone rendering and discontiguous outputs.
    constexpr int n=193;
    for(bool phones:{false,true}){
        auto patch=scenes[18].values;patch[space]=0;patch[attack]=.12f;
        Mixer mix;mix.headphones=phones;
        auto make=[&](){
            auto b=std::make_unique<Bog>();
            b->set(patch);b->mixer(mix);b->prepare(44100);
            b->noteOn(50,.75f);b->noteOn(57,.68f);
            return b;
        };
        auto full=make();
        for(auto& row:mix.strip)row.separate=true;
        auto split=make(),fallback=make();
        float data[stems][2][n],al[n],ar[n],bl[n],br[n],cl[n],cr[n];
        double sum[stems]{};
        Outputs out;
        for(int k=0;k<stems;k++)out[k]={data[k][0],data[k][1]};
        for(int block=0;block<730;block++){
            if(block==150||block==340||block==500){
                for(auto* engine:{full.get(),split.get(),fallback.get()})engine->invite(block==150?int(mosquito):block==340?int(gas):ground+Moss::spider);
            }
            full->render(al,ar,n,.5f);
            split->render(bl,br,n,.5f,out);
            fallback->render(cl,cr,n,.5f);
            if(block==250)check(split->visitor()==mosquito);
            for(int i=0;i<n;i++){
                check(al[i]==cl[i]&&ar[i]==cr[i]);
                for(int k=0;k<stems;k++){
                    float l=out[k].l[i],r=out[k].r[i];
                    check(std::abs(l)<=.871f && std::abs(r)<=.871f);
                    bl[i]+=l;br[i]+=r;sum[k]+=l*l+r*r;
                }
                check(std::abs(al[i]-bl[i])<.00002f&&std::abs(ar[i]-br[i])<.00002f);
            }
        }
        for(double energy:sum)check(energy>1.e-9);
        split->panic();split->render(bl,br,n,1,out);
        for(auto& bus:out)for(int j=0;j<n;j++)check(bus.l[j]==0&&bus.r[j]==0);
        // Missing and non-selected sources must never leak to a different bus.
        patch[ants]=0;patch[insects]=0;
        auto muted=make();
        for(int j=0;j<90;j++){
            muted->render(bl,br,n,1,out);
            for(int k:{int(mosquito),ground+Moss::ant})
                for(int i=0;i<n;i++)check(out[k].l[i]==0&&out[k].r[i]==0);
        }
    }
    auto p=scenes[0].values;p[sheen]=.43f;
    check(sample(p)!=sample(scenes[0].values));
}
int main(){
    ecology();routes();binaural();mixer();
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
