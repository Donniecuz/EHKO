#include "../Source/DelayEngine.h"
#include "../Source/ScopeHistory.h"
#include "../Source/FactoryPresets.h"
#include <cassert>
#include <iostream>
#include <limits>
using namespace drift;
int main(){
    Settings p; p.delayMs=10; p.feedback=.5; p.mix=1; p.hpOn=p.lpOn=false; p.analog=0; p.depth=0;
    DelayEngine e; e.prepare(48000,p);
    for(int i=0;i<1600;i++){
        auto x=e.process(i==0?.5f:0.f,0.f);
        if(i==480) assert(std::abs(x.l-.5f)<1e-4);
        else if(i==960) assert(std::abs(x.l-.25f)<1e-4);
        else if(i==1440) assert(std::abs(x.l-.125f)<1e-4);
        else assert(std::abs(x.l)<1e-5);
        assert(std::abs(x.r)<1e-5);
    }
    p.pingpong=true; e.prepare(48000,p);
    for(int i=0;i<1000;i++){ auto x=e.process(i==0?.5f:0,i==0?.5f:0); if(i==480) assert(std::abs(x.l-.5)<1e-4&&std::abs(x.r)<1e-5); if(i==960) assert(std::abs(x.r-.25)<1e-4&&std::abs(x.l)<1e-5); }
    p.pingpong=false; p.feedback=2; p.delayMs=5; e.prepare(48000,p);
    float lastMax=0;
    for(int i=0;i<480000;i++){ auto x=e.process(i==0?.2f:0,0); assert(std::isfinite(x.l)&&std::abs(x.l)<2.1f); if(i>100000)lastMax=std::max(lastMax,std::abs(x.l));}
    assert(lastMax>.75f);
    p.feedback=0; p.mix=0; p.inputDb=0; p.outputDb=0; p.analog=0; e.prepare(48000,p);
    auto dry=e.process(.123f,-.321f); assert(std::abs(dry.l-.123f)<1e-6&&std::abs(dry.r+.321f)<1e-6);
    p.timeMode=1;p.division=9; assert(std::abs(DelayEngine::delayMs(p,120)-500)<1e-6);
    p.timeMode=2;p.bpm=100; assert(std::abs(DelayEngine::delayMs(p,150)-600)<1e-6);
    p.timeMode=0;p.mix=1;p.feedback=2;p.depth=100;p.rate=6000;p.analog=4;p.lofi=true;p.hpOn=p.lpOn=true;p.link=true;
    e.prepare(48000,p);
    for(int i=0;i<240000;i++){if(i%256==0){p.delayMs=1+(i%3500);p.hp=20+(i%5000);e.update(p,120);} auto x=e.process(.5f*std::sin(i*.09),.5f*std::cos(i*.1));assert(std::isfinite(x.l)&&std::isfinite(x.r));}
    // Wet-input mute blocks fresh material, keeps the dry path and prior tail.
    Settings m; m.delayMs=10; m.feedback=.5; m.mix=.5; m.hpOn=m.lpOn=false; m.analog=0; m.depth=0;
    e.prepare(48000,m);
    e.process(.5f,0); m.muteInput=true; e.update(m,120);
    for(int i=1;i<1600;++i){
        float input=(i==300?.4f:0.f);
        const auto y=e.process(input,0.f);
        if(i==300){assert(std::abs(y.l-.2f)<1e-5);assert(e.scopeFrame().feed==0.f);}
        else if(i==480){assert(std::abs(y.l-.25f)<1e-5);assert(std::abs(e.scopeFrame().echo-.5f)<1e-5);}
        else if(i==960)assert(std::abs(y.l-.125f)<1e-5);
        else if(i==780)assert(std::abs(y.l)<1e-5); // muted impulse produced no echo
    }
    m.muteInput=false; e.update(m,120);
    for(int i=0;i<250;++i)e.process(0,0);
    e.process(.4f,0); assert(std::abs(e.scopeFrame().feed-.4f)<1e-5);
    m.muteInput=true; e.prepare(48000,m);
    e.process(.4f,.2f);assert(e.scopeFrame().feed==0.f);
    // Scope history: zeros at startup, signed peak buckets, correct wrap order.
    ScopeHistory history;
    auto blank=history.snapshot();for(auto x:blank.feed)assert(x==0.f);
    history.prepare(48000);
    for(int i=0;i<48;++i)history.push(i==3?-.7f:.1f,i==7?.4f:0.f);
    auto frame=history.snapshot();assert(std::abs(frame.feed.back()+.7f)<1e-6);assert(std::abs(frame.echo.back()-.4f)<1e-6);
    for(int i=0;i<300;++i) for(int j=0;j<48;++j)history.push(i/1000.f,-i/1000.f);
    frame=history.snapshot(); assert(std::abs(frame.feed.front()-.044f)<1e-6);assert(std::abs(frame.feed.back()-.299f)<1e-6);
    assert(std::abs(frame.echo.back()+.299f)<1e-6);
    // Exact independent offset timing (20ms +/-2.5ms at 48kHz).
    Settings stereoOffset;stereoOffset.delayMs=20;stereoOffset.offsetL=-2.5f;stereoOffset.offsetR=2.5f;
    stereoOffset.analog=0;stereoOffset.depth=0;stereoOffset.hpOn=stereoOffset.lpOn=false;
    stereoOffset.feedback=0;stereoOffset.mix=1;e.prepare(48000,stereoOffset);
    for(int i=0;i<1200;++i){const auto x=e.process(i==0?.4f:0.f,i==0?.4f:0.f);
        if(i==840)assert(std::abs(x.l-.4f)<1e-4);else assert(std::abs(x.l)<1e-5);
        if(i==1080)assert(std::abs(x.r-.4f)<1e-4);else assert(std::abs(x.r)<1e-5);}
    // New limiter remains bounded even during deliberate self-oscillation.
    Settings limiter;limiter.delayMs=5;limiter.analog=0;limiter.depth=0;limiter.hpOn=limiter.lpOn=false;
    limiter.presetLimiter=true;limiter.limiterDriveDb=3;limiter.limiterCeilingDb=-3;limiter.feedback=1.15f;limiter.mix=1;
    e.prepare(48000,limiter);
    for(int i=0;i<100000;++i){auto y=e.process(i==0?.5f:0.f,0.f);assert(std::isfinite(y.l)&&std::abs(y.l)<=.709f);}
    assert(factoryPresets.size()==12 && factoryProgramCount==25);
    const auto init=factorySettings(0);assert(init.analog==0&&!init.presetLimiter&&presetMatches(init,factorySettings(0)));
    for(int id=1;id<factoryProgramCount;++id){
        const auto f=factorySettings(id);assert(f.feedback>=0.f&&f.feedback<=1.3f&&f.hp<f.lp);
        assert(f.presetLimiter&&f.mix>=0.f&&f.mix<=1.f);
        if(id>12)assert(f.mix==1.f);
        auto modified=f;modified.mix=.051f;assert(!presetMatches(f,modified));
        e.prepare(48000,f);
        for(int i=0;i<144000;++i){
            const float v=i<24000?.15f*std::sin(i*.071f):0.f;
            const auto x=e.process(v,-v*.75f);
            assert(std::isfinite(x.l)&&std::isfinite(x.r)&&std::abs(x.l)<3.f&&std::abs(x.r)<3.f);
        }
    }
    std::cout<<"All DSP tests passed: timing, repeat decay, ping-pong, 200% feedback, dry path, sync, extreme modulation, mute automation, circular scope history and all 24 factory insert/send preset variants.\n";
}
