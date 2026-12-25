#include "../Source/Bog.h"
#include <cstdio>
#include <cstdlib>
static void check(bool b){ if(!b) std::abort(); }
int main(){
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
