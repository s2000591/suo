#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace bog {
inline float unit(float x){return std::clamp(x,0.f,1.f);}
inline float randomUnit(uint32_t& seed){
    seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
    return float(seed>>8)*(1.f/16777216);
}

// Sphagnum surface. Coordinates wrap at the edges. The audio thread owns
// everything here. No clocks, storage allocation or GUI calls during a step.
struct Moss {
    enum Kind { springtail, beetle, ant, mite, spider, kinds };
    static constexpr int side=32, cells=side*side, zones=8, hz=25;
    static constexpr int population[kinds]={32,12,34,18,4};
    static constexpr int capacity=100;
    using Densities=std::array<float,kinds>;
    using Pressure=std::array<float,zones>;
    struct Cell {
        float wet=0,food=0,trail=0,dent=0,wave=0,fear=0;
        Densities vibration{};
    };
    struct Animal {
        int position=0,previous=0;
        float wait=0;
        bool carrying=false;
    };
    struct PatchView {
        float dew=0,trail=0,wave=0;
    };
    struct Map {
        struct ShoreView { int cloud,cran,pool; float amber,red,call; };
        ShoreView shore[zones]{};
        PatchView field[cells]{};
        int locations[capacity]{},number[kinds]{};
        std::array<float,128> fresh{},deep{},ghost{}; // peat memory by MIDI key
        float bird=-1; // progress of a snipe's dive, negative when on the ground
    };
    struct Zone {
        float rustle=0,jump=0,weight=0,grazing=0,traffic=0,wet=0,shiver=0;
        // Keep the origin of each impact through diffusion and saturation.
        Densities steps{},ring{};
        float leaps=0,stalk=0;
        void spill(const Zone& other,float attenuation){
            if(other.jump*attenuation>jump){
                jump=other.jump*attenuation;
                leaps=other.leaps*attenuation;
            }
            if(other.shiver*attenuation>shiver){
                shiver=other.shiver*attenuation;
                for(int k=0;k<kinds;k++)ring[k]=other.ring[k]*attenuation;
            }
        }
    };
    struct Location {float x=0,y=0,strength=0;};
    std::array<Location,kinds> source{};
    std::array<Zone,zones> local{};
    std::array<Cell,cells> field{},next{};
    std::array<Animal,capacity> animals{};
    float hollow[cells]{},spring[cells]{};
    uint32_t seed=1;
    int number[kinds]{};
    static int index(int x,int y){return (x&(side-1))+side*(y&(side-1));}
    static int zone(int i){return (i%side)/(side/zones);}
    float noise(){return randomUnit(seed);}
    void reset(){
        seed=0x75aa7c35u;
        local={};source={};
        for(int i=0;i<cells;i++){
            const float x=(i%side)*.19634954f,y=(i/side)*.19634954f;
            hollow[i]=unit(.38f+.23f*std::sin(x+y)+.16f*std::cos(2*x-y)
                         +.14f*std::sin(x+3*y)+.13f*(noise()-.5f));
            spring[i]=.22f+.78f*noise();
            field[i]={hollow[i],.35f+.65f*noise()};
        }
        for(auto& a:animals){
            a.position=a.previous=int(noise()*cells);
            a.wait=noise();a.carrying=false;
        }
        std::fill_n(number,kinds,0);
    }
    void copyMap(Map& m) const{
        for(int i=0;i<cells;i++)m.field[i]={field[i].wet,field[i].trail,field[i].wave};
        for(int i=0;i<capacity;i++)m.locations[i]=animals[i].position;
        std::copy_n(number,kinds,m.number);
    }
    void step(const Pressure& water,float motion,const Densities& density,int touch=-1){
        // Diffuse from the preceding generation only, independent of scan order.
        for(int i=0;i<cells;i++){
            int x=i%side,y=i/side;
            const auto &c=field[i],&l=field[index(x-1,y)],&r=field[index(x+1,y)],
                       &u=field[index(x,y-1)],&d=field[index(x,y+1)];
            auto& o=next[i];
            float target=unit(hollow[i]+.49f*water[zone(i)]+.19f*c.dent);
            o.wet=c.wet+.014f*(target-c.wet)+.025f*(l.wet+r.wet+u.wet+d.wet-4*c.wet);
            o.food=c.food+(.00009f+.00036f*o.wet)*(1-c.food);
            o.trail=c.trail*(.997f-.035f*o.wet*o.wet);
            o.dent=c.dent*(.9992f-.003f*spring[i]);
            o.wave=.50f*c.wave+.096f*(l.wave+r.wave+u.wave+d.wave);
            for(int k=0;k<kinds;k++)o.vibration[k]=.50f*c.vibration[k]+.096f*
                (l.vibration[k]+r.vibration[k]+u.vibration[k]+d.vibration[k]);
            o.fear=.75f*c.fear+.046f*(l.fear+r.fear+u.fear+d.fear);
        }
        field.swap(next);
        if(touch>=0&&touch<cells){
            int x=touch%side,y=touch/side;
            for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
                auto& c=field[index(x+dx,y+dy)];
                c.wave=c.fear=1;c.dent=unit(c.dent+.55f);
            }
            local[zone(touch)].jump=1;
        }
        for(auto& loc:source)loc.strength*=.82f;
        for(auto& z:local){
            z.ring={};z.leaps*=.83f;z.stalk*=.79f;
            for(float& x:z.steps)x*=.71f;
            z.rustle*=.71f; z.jump*=.83f;
            z.weight=z.grazing=z.traffic=z.wet=z.shiver=0;
        }
        int start=0;
        for(int k=0;k<kinds;k++){
            number[k]=int(unit(density[k])*population[k]+.5f);
            for(int j=0;j<number[k];j++)move(animals[start+j],Kind(k),motion);
            start+=population[k];
        }
        for(int i=0;i<cells;i++){
            auto& z=local[zone(i)];
            const auto& c=field[i];
            for(int k=0;k<kinds;k++)z.ring[k]+=c.vibration[k];
            z.weight+=c.dent;z.grazing+=1-c.food;z.traffic+=c.trail;
            z.wet+=c.wet;z.shiver+=c.wave;
        }
        for(auto& z:local){
            z.weight=unit(z.weight*.055f); z.grazing=unit(z.grazing*.013f);
            z.traffic=unit(z.traffic*.052f); z.wet*=float(zones)/cells;
            float scale=1/std::max(1/.22f,z.shiver);
            for(float& f:z.ring)f*=scale;
            z.shiver=unit(z.shiver*.22f);
        }
    }
private:
    void move(Animal& a,Kind kind,float motion){
        auto& here=field[a.position];
        const bool alarm=kind==springtail && (here.wave>.095f || here.fear>.042f);
        a.wait-=(.22f+motion*1.94f)/hz;
        if(a.wait>(alarm?.14f:0.f))return;
        if(kind!=spider && kind!=springtail && here.fear>.085f){
            a.wait=.31f;return;
        }
        const int x=a.position%side,y=a.position/side;
        const bool dart=kind==spider && (here.trail>.09f || here.wave>.05f);
        const int stride=alarm?2+int(4*noise()):dart?3:1;
        int choice=a.position;
        float best=-100;
        for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){
            if(!dx&&!dy)continue;
            int dest=index(x+stride*dx,y+stride*dy);
            const auto& c=field[dest];
            float score=noise()-(dest==a.previous?.75f:0);
            switch(kind){
                case springtail:score+=1.2f*c.wet-2*c.fear-c.wave;break;
                case beetle:score+=spring[dest]-.65f*c.dent;break;
                case ant:score+=1.25f*c.trail-2.2f*c.wet-3*c.fear+
                          (a.carrying?.75f*(1-c.wet):.92f*c.food);break;
                case mite:score+=1.6f*c.food+.32f*c.wet;break;
                case spider:score+=2*c.trail+2.7f*c.wave;break;
                default:break;
            }
            if(score>best){best=score;choice=dest;}
        }
        a.previous=a.position;a.position=choice;
        auto& dest=field[choice];auto& z=local[zone(choice)];
        float impact=0;
        switch(kind){
            case springtail:{
                bool leap=alarm||noise()<.088f;
                a.wait=leap?.38f+.65f*noise():.17f+.66f*noise();
                if(leap){
                    float before=z.jump;
                    z.jump=unit(z.jump+.36f+.52f*noise());
                    z.leaps+=z.jump-before;
                    impact=.48f;
                }
                else impact=.027f;
                break;
            }
            case beetle:
                dest.dent=unit(dest.dent+.28f+.47f*(1-spring[choice]));
                a.wait=.41f+1.18f*noise();impact=.73f;break;
            case ant:
                if(!a.carrying&&dest.food>.73f){dest.food-=.12f;a.carrying=true;}
                else if(a.carrying&&dest.wet<.36f)a.carrying=false;
                dest.trail=unit(dest.trail+(a.carrying?.38f:.14f));
                a.wait=.075f+.24f*noise();impact=.052f;break;
            case mite:
                dest.food=std::max(0.f,dest.food-.34f);
                a.wait=1.6f+4*noise();impact=.013f;break;
            case spider:
                z.stalk=unit(z.stalk+.28f);
                if(dart){
                    here.fear=dest.fear=1;here.trail*=.25f;dest.trail*=.2f;
                    impact=.96f;
                }
                a.wait=dart?1.6f+3*noise():.42f+.8f*noise();break;
            default:break;
        }
        if(impact>source[kind].strength)
            source[kind]={(choice%side)/15.5f-1,(choice/side)/15.5f-1,impact};
        float waveBefore=dest.wave,stepsBefore=z.rustle;
        dest.wave=unit(dest.wave+impact*(.5f+.5f*spring[choice]));
        z.rustle=unit(z.rustle+impact*(1-.64f*dest.wet));
        z.steps[kind]+=z.rustle-stepsBefore;
        dest.vibration[kind]+=dest.wave-waveBefore;
    }
};
}
