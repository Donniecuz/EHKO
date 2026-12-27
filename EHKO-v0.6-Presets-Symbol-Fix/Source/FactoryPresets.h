#pragma once
#include "DelayEngine.h"
#include <array>
namespace drift {
struct FactoryPreset { const char* name; Settings settings; float sendMix; };
// Generated from presets/h-delay-inspired/manifest.json and its 12 JSON files.
inline const std::array<FactoryPreset,12> factoryPresets{{
    { "King Tubby Space Echo", [] { Settings s; s.timeMode=1; s.division=9; s.delayMs=500.0f; s.feedback=0.86f; s.mix=0.32f; s.hp=190.0f; s.lp=3100.0f; s.hpOn=true; s.lpOn=true; s.link=true; s.analog=3; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.32f; s.depth=14.0f; s.pingpong=false; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=1.5f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Kingston Dub Feedback", [] { Settings s; s.timeMode=1; s.division=7; s.delayMs=375.0f; s.feedback=1.15f; s.mix=0.24f; s.hp=250.0f; s.lp=3600.0f; s.hpOn=true; s.lpOn=true; s.link=true; s.analog=4; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.22f; s.depth=18.0f; s.pingpong=false; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=3.0f; s.limiterCeilingDb=-3.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Festival Wide 1/8D", [] { Settings s; s.timeMode=1; s.division=7; s.delayMs=375.0f; s.feedback=0.58f; s.mix=0.29f; s.hp=180.0f; s.lp=8500.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=2; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.45f; s.depth=9.0f; s.pingpong=true; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=0.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Build-Up Tension 1/16", [] { Settings s; s.timeMode=1; s.division=3; s.delayMs=125.0f; s.feedback=0.78f; s.mix=0.25f; s.hp=220.0f; s.lp=5200.0f; s.hpOn=true; s.lpOn=true; s.link=true; s.analog=2; s.lofi=false; s.lofiRate=11025.0f; s.rate=1.1f; s.depth=22.0f; s.pingpong=true; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=1.0f; s.limiterCeilingDb=-2.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Radio Bandpass Throw", [] { Settings s; s.timeMode=1; s.division=9; s.delayMs=500.0f; s.feedback=0.21f; s.mix=0.21f; s.hp=600.0f; s.lp=1400.0f; s.hpOn=true; s.lpOn=true; s.link=true; s.analog=2; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.35f; s.depth=0.0f; s.pingpong=true; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=0.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Silky Stereo Air", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=22.0f; s.feedback=0.12f; s.mix=0.24f; s.hp=150.0f; s.lp=9500.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=1; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.85f; s.depth=28.0f; s.pingpong=false; s.offsetL=-2.5f; s.offsetR=2.5f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=0.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Vintage Tape Slap", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=108.0f; s.feedback=0.13f; s.mix=0.24f; s.hp=220.0f; s.lp=3400.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=2; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.28f; s.depth=6.0f; s.pingpong=false; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=1.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Tight Haas Widener", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=20.0f; s.feedback=0.05f; s.mix=0.25f; s.hp=150.0f; s.lp=2000.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=1; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.3f; s.depth=12.0f; s.pingpong=false; s.offsetL=-2.5f; s.offsetR=2.5f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=0.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Ad-Lib Bounce 1/8T", [] { Settings s; s.timeMode=1; s.division=5; s.delayMs=166.6667f; s.feedback=0.42f; s.mix=0.29f; s.hp=210.0f; s.lp=5800.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=2; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.4f; s.depth=10.0f; s.pingpong=true; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=0.0f; s.limiterCeilingDb=-1.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Dark Sub-Vocal Tail", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=230.0f; s.feedback=0.51f; s.mix=0.23f; s.hp=20.0f; s.lp=750.0f; s.hpOn=false; s.lpOn=true; s.link=false; s.analog=3; s.lofi=true; s.lofiRate=12000.0f; s.rate=8.5f; s.depth=8.0f; s.pingpong=true; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=1.0f; s.limiterCeilingDb=-2.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Jet Flanger / Comb", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=4.5f; s.feedback=0.67f; s.mix=0.48f; s.hp=60.0f; s.lp=11000.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=1; s.lofi=false; s.lofiRate=11025.0f; s.rate=0.28f; s.depth=46.0f; s.pingpong=false; s.offsetL=0.0f; s.offsetR=0.0f; s.invertL=false; s.invertR=true; s.presetLimiter=true; s.limiterDriveDb=1.0f; s.limiterCeilingDb=-2.0f; s.muteInput=false; return s; }(), 1.0f },
    { "Broken Tape Wobble", [] { Settings s; s.timeMode=0; s.division=6; s.delayMs=265.0f; s.feedback=0.46f; s.mix=0.4f; s.hp=180.0f; s.lp=3600.0f; s.hpOn=true; s.lpOn=true; s.link=false; s.analog=4; s.lofi=true; s.lofiRate=12000.0f; s.rate=4.5f; s.depth=40.0f; s.pingpong=false; s.offsetL=-3.0f; s.offsetR=3.0f; s.invertL=false; s.invertR=false; s.presetLimiter=true; s.limiterDriveDb=2.0f; s.limiterCeilingDb=-2.0f; s.muteInput=false; return s; }(), 1.0f },
}};
inline constexpr int factoryProgramCount=25; // Original Init, 12 insert, 12 send variants.
inline Settings factorySettings(int i) {
    if(i<=0 || i>=factoryProgramCount) { Settings s; s.analog=0; return s; }
    const auto& p=factoryPresets[static_cast<std::size_t>((i-1)%12)];
    auto s=p.settings; if(i>12)s.mix=p.sendMix; return s;
}
inline bool presetMatches(const Settings& a,const Settings& b){
    auto eq=[](float x,float y,float tol){return std::abs(x-y)<=tol;};
    return eq(a.delayMs,b.delayMs,.051f)&&eq(a.bpm,b.bpm,.051f)&&eq(a.feedback,b.feedback,.00051f)&&eq(a.mix,b.mix,.00051f)
        && eq(a.hp,b.hp,.51f)&&eq(a.lp,b.lp,.51f)&&eq(a.rate,b.rate,.0051f)&&eq(a.depth,b.depth,.051f)
        && eq(a.inputDb,b.inputDb,.051f)&&eq(a.outputDb,b.outputDb,.051f)&&a.timeMode==b.timeMode&&a.division==b.division
        && a.modDivision==b.modDivision&&a.analog==b.analog&&a.hpOn==b.hpOn&&a.lpOn==b.lpOn&&a.link==b.link&&a.lofi==b.lofi
        && a.pingpong==b.pingpong&&a.invertL==b.invertL&&a.invertR==b.invertR&&a.modSync==b.modSync&&a.wide==b.wide&&a.muteInput==b.muteInput
        && a.presetLimiter==b.presetLimiter&&eq(a.limiterDriveDb,b.limiterDriveDb,.051f)&&eq(a.limiterCeilingDb,b.limiterCeilingDb,.051f)
        && eq(a.lofiRate,b.lofiRate,.51f)&&eq(a.offsetL,b.offsetL,.051f)&&eq(a.offsetR,b.offsetR,.051f);
}
}
