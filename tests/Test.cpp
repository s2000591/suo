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
    auto heap=std::make_unique<bog::Bog>();auto& engine=*heap; // Windows has a 1 MB stack
    engine.set(p);engine.prepare(32000);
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
static void mixer(float amount,float wild){
    using namespace bog;
    // A disconnected send always returns to Main. Summed stems reconstruct
    // the dry mix, even for headphone rendering and discontiguous outputs.
    constexpr int n=193;
    for(bool phones:{false,true}){
        auto patch=scenes[18].values;patch[ferocity]=amount;patch[space]=0;patch[attack]=.12f;
        const bool own=wild>0;const int used=own?int(stems):int(residents);
        patch[freedom]=wild;patch[snipe]=patch[recall]=wild;patch[frogs]=wild;
        Peat::Memory memory;memory.deep[43]=memory.deep[62]=1;
        Mixer mix;mix.headphones=phones;
        auto make=[&](){
            auto b=std::make_unique<Bog>();
            b->set(patch);b->mixer(mix);b->prepare(44100);
            if(own)b->restore(memory);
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
            if(own&&(block==20||block==60))for(auto* engine:{full.get(),split.get(),fallback.get()})
                for(int k=residents;k<stems;k++)engine->invite(k);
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
        for(int k=0;k<used;k++)check(sum[k]>1.e-9);
        for(int k=used;k<stems;k++)check(sum[k]==0);
        if(own)continue; // free animals go on without notes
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
static void seasons(){
    using namespace bog;
    Moss moss;
    moss.reset();
    Shore shore;
    shore.reset(moss);
    for(int z=0;z<Moss::zones;z++){
        auto& b=shore.bank[z];
        check(Moss::zone(b.cloud.position)==z && Moss::zone(b.cran.position)==z);
        check(Moss::zone(b.pool)==z);
        check(moss.hollow[b.cloud.position]<moss.hollow[b.cran.position]);
    }
    auto& site=shore.bank[0];
    auto& amber=moss.field[site.cloud.position];
    auto& red=moss.field[site.cran.position];
    auto& pool=moss.field[site.pool];
    // Hold conditions fixed to distinguish growth rates and test fruit drop.
    amber.wet=.47f; red.wet=1; amber.food=red.food=0;
    site.cloud.age=site.cran.age=0;
    for(int i=0;i<25*Moss::hz;i++)shore.step(moss,1,1,0);
    check(amber.food>.65f && red.food==0 && site.cran.fruit>.6f);
    for(int i=0;i<25*Moss::hz;i++)shore.step(moss,1,1,0);
    check(red.food>.65f);
    site.wait=.4f;
    pool.wet=0;moss.local[0].wet=0;
    for(int i=0;i<Moss::hz;i++)shore.step(moss,0,0,1);
    check(site.remaining==0 && site.wait==.4f);
    pool.wet=1;moss.local[0].wet=1;
    auto quiet=shore;
    for(int i=0;i<7;i++)quiet.step(moss,0,0,1);
    check(quiet.bank[0].remaining==0);
    moss.local[0].rustle=1;moss.local[0].traffic=1;
    for(int i=0;i<7;i++)shore.step(moss,0,0,1);
    check(site.call>0 && pool.fear>.5f);
    shore.step(moss,0,0,0);
    check(site.call==0 && site.cloud.fruit==0 && site.cran.fruit==0);
}

static void interpretation(){
    using namespace bog;
    for(int i=0;i<22;i++)for(int k=ferocity;k<count;k++)check(scenes[i].values[k]==0);
    auto a=scenes[0].values;
    a[attack]=.05f;
    auto clean=sample(a);
    for(auto k:{ferocity,cloudberries,cranberries,frogs}){
        auto b=a;b[k]=1;
        auto y=sample(b);
        check(y!=clean && y==sample(b,128));
    }
    auto energy=[](const std::vector<float>& data,bool detail){
        double sum=0;
        for(size_t i=1;i<data.size()/2;i++){
            double v=detail?data[i]-data[i-1]:data[i];
            sum+=v*v;
        }
        return sum;
    };
    double original=energy(clean,false),edges=energy(clean,true);
    for(float amount:{.25f,.5f,.75f,1.f}){
        auto b=a;b[ferocity]=amount;
        auto y=sample(b);
        check(energy(y,false)>.65*original && energy(y,false)<1.5*original);
        check(energy(y,true)>edges);
        edges=energy(y,true);
    }
    // Same touches, notes and visits with a moving ferocity control. Compare
    // all fields visible to the UI, including fruit growth and frog pulses.
    auto calm=std::make_unique<Bog>(),rough=std::make_unique<Bog>();
    auto patch=scenes[22].values;patch[ferocity]=0;
    Mixer mix;mix.visits=1;
    for(auto* e:{calm.get(),rough.get()}){
        e->set(patch);e->mixer(mix);e->prepare(32000);e->noteOn(57,.8f);
    }
    float l[257],r[257];
    Moss::Map x,y;
    for(int n=0;n<600;n++){
        if(n%50==0){
            patch[ferocity]=n%100?0.f:1.f;
            rough->set(patch);
            calm->disturb(n);rough->disturb(n);
        }
        calm->render(l,r,257,1);rough->render(l,r,257,1);
        for(int i=0;i<257;i++)check(std::abs(l[i])<.871f && std::abs(r[i])<.871f);
        check(calm->reservoir()==rough->reservoir() && calm->visitor()==rough->visitor());
        if(n%8)continue;
        calm->readMap(x);rough->readMap(y);
        for(int i=0;i<Moss::cells;i++){
            auto a1=x.field[i],a2=y.field[i];
            check(a1.dew==a2.dew && a1.wave==a2.wave && a1.trail==a2.trail);
        }
        for(int i=0;i<Moss::capacity;i++)check(x.locations[i]==y.locations[i]);
        for(int i=0;i<Moss::zones;i++){
            auto a1=x.shore[i],a2=y.shore[i];
            check(a1.amber==a2.amber && a1.red==a2.red && a1.call==a2.call);
        }
    }
}

static double loud(bog::Bog& e,float seconds,float rate=32000){
    static float l[320],r[320];double sum=0;long n=0;
    for(int i=0;i<int(seconds*rate/320);i++){
        e.render(l,r,320,1);
        for(int j=0;j<320;j++){check(std::isfinite(l[j])&&std::abs(l[j])<=.871f&&std::abs(r[j])<=.871f);sum+=l[j]*l[j]+r[j]*r[j];n+=2;}
    }
    return std::sqrt(sum/n);
}
static void remembering(){
    using namespace bog;
    for(int i=0;i<24;i++)for(int k=recall;k<count;k++)check(scenes[i].values[k]==0);
    Peat peat;peat.hush();
    for(int i=0;i<8*25;i++){peat.press(50,.7f,.04f);peat.settle(.04f);}
    for(int i=0;i<30*25;i++)peat.settle(.04f);
    const float sunk=peat.memory.deep[50];
    check(sunk>.3f&&peat.memory.fresh[50]<.03f);
    for(int i=0;i<240*25;i++)peat.settle(.04f);
    check(peat.memory.deep[50]<.6f*sunk&&peat.memory.deep[50]>.4f*sunk);
    // A relative wakes the memory, an empty bog has nothing to say.
    peat.strike(62,32000);check(peat.awake(50));
    Peat blank;blank.hush();blank.strike(62,32000);check(!blank.sounding());
    // Constant waking feeds the memory back, but it must stay bounded.
    for(int i=0;i<3600*25;i++){peat.drift(.04f,1,1,32000);peat.control(.04f);peat.settle(.04f);}
    for(float x:peat.memory.deep)check(x>=0&&x<=1);
    // Engine: a chord comes back after silence, only when recall is open, and
    // the memory survives panic, prepare and a save.
    auto patch=scenes[24].values;patch[attack]=.2f;patch[release]=.3f;patch[space]=0;
    auto play=[&](float amount){
        auto e=std::make_unique<Bog>();patch[recall]=amount;e->set(patch);e->prepare(32000);
        e->noteOn(48,.8f);e->noteOn(55,.8f);loud(*e,8);e->noteOff(48);e->noteOff(55);loud(*e,3);
        return e;
    };
    auto open=play(1),shut=play(0);
    const auto saved=open->remembered();
    check(saved.deep[48]>.2f&&saved.deep[55]>.2f&&saved.deep[50]==0);
    check(loud(*open,40)>.004&&loud(*shut,40)<1.e-5);
    open->panic();check(open->remembered().deep[48]>.1f);
    auto heap=std::make_unique<Bog>();auto& fresh=*heap;patch[recall]=1;fresh.set(patch);fresh.prepare(32000);fresh.restore(saved);
    check(loud(fresh,40)>.004);
    fresh.forget();loud(fresh,30);check(loud(fresh,20)<1.e-5);
    Peat::Memory broken;broken.deep.fill(std::nanf(""));fresh.restore(broken);
    for(float x:fresh.remembered().deep)check(x==0);
}
static void freeVoices(){
    using namespace bog;
    // The bog sounds without a single note only when it is free to do so.
    auto patch=scenes[26].values;
    {auto heap=std::make_unique<Bog>();auto& e=*heap;e.set(patch);e.prepare(32000);check(loud(e,20)>.003);}
    patch[freedom]=0;
    {auto heap=std::make_unique<Bog>();auto& e=*heap;e.set(patch);e.prepare(32000);check(loud(e,20)==0);}
    // Full freedom keeps the natural pitch, none lands on a played harmonic.
    Wild::Tuner tuner;tuner.root[tuner.number++]=110;
    check(std::abs(tuner.pull(385,1)-1)<1.e-6f);
    check(std::abs(385*tuner.pull(385,0)-440)<.01f);
    check(Wild::Tuner{}.pull(385,0)==1);
    // Freedom must not change what the animals do, only how they sound.
    auto first=std::make_unique<Bog>(),second=std::make_unique<Bog>();auto &a=*first,&b=*second;auto p=scenes[22].values;
    a.set(p);p[freedom]=1;b.set(p);
    for(auto* e:{&a,&b}){e->prepare(32000);e->noteOn(50,.8f);loud(*e,12);}
    Moss::Map x,y;a.readMap(x);b.readMap(y);
    for(int i=0;i<Moss::capacity;i++)check(x.locations[i]==y.locations[i]);
    for(int z=0;z<Moss::zones;z++)check(x.shore[z].call==y.shore[z].call);
}

int main(){
    ecology();routes();binaural();seasons();interpretation();remembering();freeVoices();mixer(0,0);mixer(1,0);mixer(0,1);
    for(float sr:{44100.f,48000.f,96000.f}){
        for(auto& scene:bog::scenes){
            auto heap=std::make_unique<bog::Bog>();auto& engine=*heap;
            engine.set(scene.values);engine.prepare(sr);
            float l[257],r[257];double energy=0;
            engine.render(l,r,257,1);
            const bool own=scene.values[bog::freedom]>0;
            if(!own)for(float x:l)check(x==0);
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
            if(!own)for(int j=0;j<257;j++)check(l[j]==0 && r[j]==0);
        }
    }
    puts("Suo OK");
}
