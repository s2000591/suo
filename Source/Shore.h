#pragma once
#include "Moss.h"

namespace bog {
// Each strip of moss has a raised bed, a low bed and a pool. Positions are
// chosen from the terrain without consuming the animals' random sequence.
struct Shore {
    struct Bed {
        int position=0;
        float age=0,fruit=0;
        void grow(Moss::Cell& c,float density,float habitat,float rate){
            if(density<.00001f){fruit=0;return;}
            // One cycle: flower, ripen, linger, drop. Fallen fruit feeds grazers.
            age+=rate*(.22f+.78f*habitat)*(1+.4f*c.trail)/Moss::hz;
            if(age>=1){
                age-=1;
                c.food=unit(c.food+.7f*density*habitat);
            }
            float ripe=unit(std::min((age-.05f)*1.8f,(1-age)*4));
            fruit=density*habitat*ripe*ripe*(3-2*ripe);
        }
    };
    struct Habitat {
        Bed cloud,cran;
        int pool=0;
        float wait=0,remaining=0,length=0,call=0;
        float body=0; // the same call without the throat, for frogs with a voice of their own
    };
    std::array<Habitat,Moss::zones> bank{};
    uint32_t seed=1;
    void reset(const Moss& m){
        seed=0x613ab14du;
        bank={};
        for(int z=0;z<Moss::zones;z++){
            auto& b=bank[z];
            auto first=z*Moss::side/Moss::zones;
            b.cloud.position=b.cran.position=b.pool=first;
            for(int i=first;i<Moss::cells;i++){
                if(Moss::zone(i)!=z)continue;
                if(std::abs(m.hollow[i]-.30f)<std::abs(m.hollow[b.cloud.position]-.30f))b.cloud.position=i;
                if(std::abs(m.hollow[i]-.61f)<std::abs(m.hollow[b.cran.position]-.61f))b.cran.position=i;
                if(m.hollow[i]>m.hollow[b.pool])b.pool=i;
            }
            b.cloud.age=.22f+.64f*randomUnit(seed);
            b.cran.age=.24f+.61f*randomUnit(seed);
            b.wait=.35f+.8f*randomUnit(seed);
        }
    }
    void step(Moss& m,float clouds,float crans,float frogs){
        for(int z=0;z<Moss::zones;z++){
            auto& b=bank[z];
            auto& c=m.field[b.cloud.position];
            auto& red=m.field[b.cran.position];
            b.cloud.grow(c,clouds,unit(1-1.6f*std::abs(c.wet-.47f)),.042f);
            b.cran.grow(red,crans,unit((red.wet-.25f)*1.6f),.021f);
            b.call=b.body=0;
            if(frogs<.00001f){b.remaining=0;continue;}
            const auto& zone=m.local[z];
            auto& pool=m.field[b.pool];
            float wet=unit(.7f*pool.wet+.6f*zone.wet-.26f);
            float prey=unit(zone.traffic+.72f*zone.rustle+.65f*zone.jump);
            constexpr float dt=1.f/Moss::hz;
            if(b.remaining<=0){
                b.wait-=dt*(.3f+.7f*frogs)*wet*(.66f+1.6f*prey);
                if(b.wait>0)continue;
                b.length=b.remaining=.44f+.52f*randomUnit(seed);
                b.wait=2.8f+5.1f*randomUnit(seed);
                // Movement at the water's edge can scatter nearby insects.
                pool.fear=unit(pool.fear+frogs*(.4f+.5f*prey));
            }
            const float u=1-b.remaining/b.length;
            float envelope=unit(std::min(u*5,(1-u)*3));
            float throat=.61f-.39f*std::cos(6.2831853f*u*(4+.25f*z));
            b.call=frogs*wet*envelope*throat*(.8f+.5f*prey);
            b.body=frogs*wet*envelope*(.8f+.5f*prey);
            b.remaining-=dt;
        }
    }
    // An invitation: the wettest quiet pool answers on the next step.
    void invite(const Moss& m){
        int best=-1;
        for(int z=0;z<Moss::zones;z++)if(bank[z].remaining<=0&&
            (best<0||m.local[z].wet>m.local[best].wet))best=z;
        if(best>=0)bank[best].wait=0;
    }
    void copyMap(Moss::Map& view)const{
        for(int z=0;z<Moss::zones;z++){
            const auto& b=bank[z];
            view.shore[z]={b.cloud.position,b.cran.position,b.pool,b.cloud.fruit,b.cran.fruit,b.call};
        }
    }
};
}
