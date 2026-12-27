#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace drift {
constexpr double pi = 3.14159265358979323846;
constexpr std::array<double, 15> divisions { .125, .1875, 1.0/6, .25, .375, 1.0/3, .5, .75, 2.0/3, 1, 1.5, 2.0/3*2, 2, 3, 4 };
constexpr std::array<const char*, 15> divisionNames { "1/32", "1/32 D", "1/16 T", "1/16", "1/16 D", "1/8 T", "1/8", "1/8 D", "1/4 T", "1/4", "1/4 D", "1/2 T", "1/2", "1/2 D", "1/1" };

struct Settings {
    float delayMs = 375, bpm = 120, feedback = .38f, mix = .30f;
    float hp = 90, lp = 6800, rate = .35f, depth = 9, inputDb = 0, outputDb = 0;
    int timeMode = 0, division = 6, modDivision = 9, analog = 1;
    bool hpOn = true, lpOn = true, link = false, lofi = false, pingpong = false;
    bool invertL = false, invertR = false, modSync = false, wide = true;
    bool muteInput = false;
    // Extra preset parameters. Defaults preserve the v0.5.1 signal path.
    bool presetLimiter = false;
    float limiterDriveDb = 0, limiterCeilingDb = 0, lofiRate = 11025, offsetL = 0, offsetR = 0;
};
struct Stereo { float l, r; };
struct ScopeFrame { float feed=0, echo=0; };

class DelayEngine {
public:
    void prepare(double newRate, const Settings& initial = {}) {
        sr = std::max(1.0, newRate);
        const auto n = static_cast<size_t>(std::ceil(sr * 3.5)) + 8;
        for (auto& b : data) b.assign(n, 0.0f);
        write = 0; phase = 0; states = {}; rng = { 0x12345678, 0xABCDEF01 };
        delaySmooth = delaySamples(initial, initial.bpm);
        smoothFeedback = initial.feedback; smoothMix = initial.mix;
        inputGain = db(initial.inputDb); outputGain = db(initial.outputDb);
        muteGain = initial.muteInput ? 0.f : 1.f;
        muteStep = static_cast<float>(1.0/(sr*.005));
        scope = {};
        lastHP = effHP = initial.hp; lastLP = effLP = initial.lp; wasLinked = initial.link;
        filterHP = initial.hp; filterLP = initial.lp;
        update(initial, initial.bpm);
    }
    // Called once per block. All memory is allocated by prepare().
    void update(const Settings& next, double hostBpm) {
        s = next;
        targetDelay = delaySamples(s, hostBpm);
        targetInput = db(s.inputDb); targetOutput = db(s.outputDb);
        const auto hp = std::clamp(s.hp, 20.f, 20000.f);
        const auto lp = std::clamp(s.lp, 20.f, 20000.f);
        if (s.link && wasLinked) {
            const bool h = std::abs(hp - lastHP) > .001f, l = std::abs(lp - lastLP) > .001f;
            if (h && !l) shiftBand(hp / lastHP);
            else if (l && !h) shiftBand(lp / lastLP);
            else if (h && l) { effHP = hp; effLP = lp; }
        } else { effHP = hp; effLP = lp; }
        lastHP = hp; lastLP = lp; wasLinked = s.link;
        const double tempo = s.timeMode == 1 ? saneBpm(hostBpm, s.bpm) : saneBpm(s.bpm, 120);
        lfoHz = s.modSync ? tempo / (60.0 * divisions[std::clamp(s.modDivision, 0, 14)]) : std::clamp<double>(s.rate, .1, 6000);
        lfoHz = std::min(lfoHz, sr * .45);
        timeA = onePole(.055); fastA = onePole(.012);
        loCount = std::max(1, static_cast<int>(std::round(sr / std::clamp<double>(s.lofiRate,1000.,48000.))));
        feedbackDrive=db(std::clamp(s.limiterDriveDb,0.f,18.f));
        feedbackCeiling=db(std::clamp(s.limiterCeilingDb,-18.f,0.f));
        loA = cutoffCoef(4600.0); tiltA = cutoffCoef(1050.0); dcA = cutoffCoef(12.0);
    }
    Stereo process(float left, float right) {
        if (data[0].empty()) return {left,right};
        delaySmooth += (targetDelay - delaySmooth) * timeA;
        smoothFeedback += (std::clamp(s.feedback, 0.f, 2.f) - smoothFeedback) * fastA;
        smoothMix += (std::clamp(s.mix, 0.f, 1.f) - smoothMix) * fastA;
        inputGain += (targetInput-inputGain)*fastA; outputGain += (targetOutput-outputGain)*fastA;
        filterHP += (effHP-filterHP)*fastA; filterLP += (effLP-filterLP)*fastA;
        const float hpA = cutoffCoef(filterHP), lpA = cutoffCoef(filterLP);
        const double travel = std::min(sr*.020, delaySmooth*.48) * std::clamp(s.depth/100.f,0.f,1.f);
        const double pR = phase + (s.wide ? pi*0.5 : 0.);
        const double maxD = sr*3.5;
        const float in[] = { clean(left)*inputGain, clean(right)*inputGain };
        // Five-ms linear ramp to exact zero. Only new wet input is affected.
        muteGain=s.muteInput?std::max(0.f,muteGain-muteStep):std::min(1.f,muteGain+muteStep);
        float wet[2] { read(0,std::clamp(delaySmooth+sr*s.offsetL*.001+travel*std::sin(phase),1.,maxD)),
                       read(1,std::clamp(delaySmooth+sr*s.offsetR*.001+travel*std::sin(pR),1.,maxD)) };
        phase += 2*pi*lfoHz/sr; if (phase >= 2*pi) phase -= 2*pi;
        for (int c=0;c<2;++c) {
            auto& st = states[c];
            st.hp += hpA*(wet[c]-st.hp); if (s.hpOn) wet[c] -= st.hp;
            st.lp += lpA*(wet[c]-st.lp); if (s.lpOn) wet[c] = st.lp;
            // Keep hold/filter state ticking even while bypassed to avoid stale samples.
            if (st.counter++ >= loCount-1) {
                st.counter=0;
                st.hold=std::round(std::clamp(wet[c],-4.f,4.f)*256.f)/256.f;
            }
            st.lo += loA*(st.hold-st.lo);
            if (s.lofi) wet[c]=st.lo;
            wet[c]=clean(wet[c]);
        }
        // In ping-pong mode, feed the sum into the left delay, then alternate.
        const float feed[2] {muteGain*(s.pingpong ? .5f*(in[0]+in[1]) : in[0]), muteGain*(s.pingpong ? 0.f : in[1])};
        for(int c=0;c<2;++c) {
            const int source = s.pingpong ? 1-c : c;
            const float feedback=wet[source]*smoothFeedback;
            if(s.presetLimiter){
                const float driven=feed[c]+feedback*feedbackDrive;
                data[c][write]=limitAt(driven,feedbackCeiling);
            } else data[c][write] = limit(feed[c] + feedback);
        }
        write = (write+1) % data[0].size();
        if(s.invertL) wet[0] = -wet[0];
        if(s.invertR) wet[1] = -wet[1];
        scope={signedPeak(feed[0],feed[1]),signedPeak(wet[0],wet[1])};
        float out[2];
        // Linear mix leaves exact unity dry and wet endpoints.
        for(int c=0;c<2;++c) {
            float v = in[c]*(1.f-smoothMix)+wet[c]*smoothMix;
            if(s.analog>0) v = colour(v,c,std::clamp(s.analog,1,4));
            else { states[c].tilt=0; states[c].dc=0; }
            out[c] = clean(v*outputGain);
        }
        return {out[0],out[1]};
    }
    ScopeFrame scopeFrame() const noexcept { return scope; }
    void resetLinkedFilters() noexcept { wasLinked=false; }
    static double delayMs(const Settings& p,double hostBpm) {
        if(p.timeMode==0) return std::clamp<double>(p.delayMs,1,3500);
        const auto b = p.timeMode==1 ? saneBpm(hostBpm,p.bpm) : saneBpm(p.bpm,120);
        return std::clamp(60000./b*divisions[std::clamp(p.division,0,14)],1.,3500.);
    }
private:
    struct Channel { float hp=0,lp=0,hold=0,lo=0,tilt=0,dc=0; int counter=0; };
    std::array<std::vector<float>,2> data;
    std::array<Channel,2> states {};
    std::array<uint32_t,2> rng {};
    Settings s;
    size_t write=0; double sr=44100,phase=0,delaySmooth=1,targetDelay=1,lfoHz=.35;
    float smoothFeedback=0,smoothMix=.3f,inputGain=1,outputGain=1,targetInput=1,targetOutput=1;
    float muteGain=1,muteStep=1.f/240.f; ScopeFrame scope{};
    float feedbackDrive=1.f,feedbackCeiling=1.f;
    float lastHP=90,lastLP=6800,effHP=90,effLP=6800,filterHP=90,filterLP=6800;
    float timeA=.001f,fastA=.002f,loA=.1f,tiltA=.1f,dcA=.001f; bool wasLinked=false;
    int loCount=4;
    float onePole(double secs) const { return static_cast<float>(1-std::exp(-1/(sr*secs))); }
    float cutoffCoef(double hz) const { return static_cast<float>(1-std::exp(-2*pi*std::clamp(hz,0.,sr*.45)/sr)); }
    static float db(float x) { return std::pow(10.f,x/20.f); }
    static double saneBpm(double x,double fallback) { return std::isfinite(x)&&x>=20&&x<=400 ? x : (std::isfinite(fallback)&&fallback>=20&&fallback<=400 ? fallback :120.); }
    double delaySamples(const Settings& p,double host) const { return delayMs(p,host)*sr/1000.; }
    static float signedPeak(float a,float b) { return std::abs(a)>=std::abs(b)?a:b; }
    static float clean(float x) { return std::isfinite(x) && std::abs(x)>1.0e-20f ? x:0.f; }
    static float limitAt(float x,float ceiling) {
        x=clean(x); const float a=std::abs(x), knee=ceiling*.5f;
        return a<=knee?x:std::copysign(knee+knee*std::tanh((a-knee)/knee),x);
    }
    static float limit(float x) {
        x=clean(x); const float a=std::abs(x);
        // Unity for low-level echoes, smooth knee and bounded peak for 200% feedback.
        return a<=.75f ? x : std::copysign(.75f+.75f*std::tanh((a-.75f)/.75f),x);
    }
    void shiftBand(float ratio) {
        const auto low=std::min(effHP,effLP), high=std::max(effHP,effLP);
        ratio=std::clamp(ratio,20.f/low,20000.f/high);
        effHP*=ratio; effLP*=ratio;
    }
    float read(int ch,double delay) const {
        const auto& b=data[ch]; const auto n=static_cast<long long>(b.size());
        const double pos=static_cast<double>(write)-delay;
        const auto i=static_cast<long long>(std::floor(pos)); const float t=static_cast<float>(pos-i);
        auto at=[&](long long k){ return b[static_cast<size_t>((k+n)%n)]; };
        // At delays below 2 samples, use causal linear interpolation, avoiding the current unwritten slot.
        if(delay<2.) return at(i)+(at(i+1)-at(i))*t;
        const float a=at(i-1),bb=at(i),c=at(i+1),d=at(i+2);
        // Catmull-Rom fractional read.
        return bb+.5f*t*(c-a+t*(2*a-5*bb+4*c-d+t*(3*(bb-c)+d-a)));
    }
    float noise(int c) {
        auto x=rng[c]; x^=x<<13; x^=x>>17; x^=x<<5; rng[c]=x;
        return static_cast<float>(x)*(2.f/4294967295.f)-1.f;
    }
    float colour(float x,int c,int m) {
        // Four original voicings: mellow, warm asymmetric, bright, aged.
        constexpr float drive[]{1.12f,1.45f,1.27f,1.85f};
        constexpr float bias[]{.025f,.14f,0.f,.22f};
        constexpr float tilt[]{-.08f,-.15f,.12f,-.26f};
        constexpr float floor[]{.000025f,.00005f,.000035f,.00010f};
        const int i=m-1; auto& st=states[c];
        st.tilt+=tiltA*(x-st.tilt);
        const float shaped=x+tilt[i]*(x-st.tilt), k=drive[i], b=bias[i];
        const float normal=k*(1.f-std::tanh(b)*std::tanh(b));
        const float y=(std::tanh(shaped*k+b)-std::tanh(b))/normal;
        const float z=.65f*y+.35f*x;
        st.dc+=dcA*(z-st.dc);
        return z-st.dc+noise(c)*floor[i];
    }
};
}
