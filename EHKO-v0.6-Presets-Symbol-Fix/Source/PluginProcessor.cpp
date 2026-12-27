#include "PluginProcessor.h"
#include "PluginEditor.h"
using namespace juce;

AudioProcessorValueTreeState::ParameterLayout EhkoProcessor::layout() {
    AudioProcessorValueTreeState::ParameterLayout p;
    auto fl=[&](const char* id,const char* name,float lo,float hi,float step,float def,float skew=1) {
        p.add(std::make_unique<AudioParameterFloat>(ParameterID{id,1},name,NormalisableRange<float>(lo,hi,step,skew),def));
    };
    auto b=[&](const char* id,const char* name,bool def){p.add(std::make_unique<AudioParameterBool>(ParameterID{id,1},name,def));};
    auto ch=[&](const char* id,const char* name,StringArray opts,int def){p.add(std::make_unique<AudioParameterChoice>(ParameterID{id,1},name,opts,def));};
    StringArray notes; for(auto name:drift::divisionNames) notes.add(name);
    fl("delay","Delay time (ms)",1,3500,.1f,375,.42f);
    ch("mode","Timing mode",{"MS","HOST","BPM"},0);
    ch("division","Delay division",notes,6);
    fl("bpm","Manual tempo",20,400,.1f,120,.8f);
    fl("feedback","Feedback",0,200,.1f,38);
    fl("mix","Mix",0,100,.1f,30);
    fl("hp","High pass",20,20000,1,90,.23f);
    fl("lp","Low pass",20,20000,1,6800,.23f);
    b("hpOn","High pass enabled",true); b("lpOn","Low pass enabled",true);
    b("link","Link filters",false); b("lofi","Lo-fi",false);
    fl("rate","Modulation rate (Hz)",.1f,6000,.01f,.35f,.18f);
    fl("depth","Modulation depth",0,100,.1f,9);
    b("modSync","Sync modulation",false); ch("modDivision","Modulation division",notes,9);
    b("wide","Stereo modulation",true);
    b("pingpong","Ping pong",false); b("invertL","Invert left wet",false); b("invertR","Invert right wet",false);
    ch("analog","Analog character",{"OFF","I  /  SOFT","II  /  AMBER","III  /  AIR","IV  /  WORN"},0);
    fl("input","Input trim",-18,18,.1f,0); fl("output","Output trim",-18,18,.1f,0);
    p.add(std::make_unique<AudioParameterBool>(ParameterID{"muteInput",2},"Mute delay input",false));
    b("presetLimiter","Preset feedback limiter",false);
    fl("limiterDrive","Feedback drive (dB)",0,18,.1f,0);
    fl("limiterCeiling","Feedback ceiling (dB)",-18,0,.1f,0);
    fl("lofiRate","Lo-fi sample rate",1000,48000,1,11025,.55f);
    fl("offsetL","Left delay offset (ms)",-100,100,.1f,0);
    fl("offsetR","Right delay offset (ms)",-100,100,.1f,0);
    return p;
}

EhkoProcessor::EhkoProcessor() : AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true)
                                                            .withOutput("Output",AudioChannelSet::stereo(),true)),
    parameters(*this,nullptr,"EHKO_STATE",layout()) {}
drift::Settings EhkoProcessor::getSettings() const {
    drift::Settings s;
    s.delayMs=val("delay"); s.bpm=val("bpm"); s.timeMode=(int)val("mode");s.division=(int)val("division");
    s.feedback=val("feedback")*.01f;s.mix=val("mix")*.01f;s.hp=val("hp");s.lp=val("lp");
    s.hpOn=val("hpOn")>.5f;s.lpOn=val("lpOn")>.5f;s.link=val("link")>.5f;s.lofi=val("lofi")>.5f;
    s.rate=val("rate");s.depth=val("depth");s.modSync=val("modSync")>.5f;s.modDivision=(int)val("modDivision");
    s.wide=val("wide")>.5f;s.pingpong=val("pingpong")>.5f;s.invertL=val("invertL")>.5f;s.invertR=val("invertR")>.5f;
    s.analog=(int)val("analog");s.inputDb=val("input");s.outputDb=val("output");s.muteInput=val("muteInput")>.5f;
    s.presetLimiter=val("presetLimiter")>.5f;s.limiterDriveDb=val("limiterDrive");s.limiterCeilingDb=val("limiterCeiling");
    s.lofiRate=val("lofiRate");s.offsetL=val("offsetL");s.offsetR=val("offsetR");return s;
}
String EhkoProcessor::factoryPresetName(int index){
    if(index<=0 || index>=drift::factoryProgramCount)return "Init / Clean Start";
    const auto& preset=drift::factoryPresets[static_cast<std::size_t>((index-1)%12)];
    return String(preset.name)+(index>12?" / Send":"");
}
void EhkoProcessor::selectFactoryPreset(int index){
    if(index<0||index>=drift::factoryProgramCount)return;
    const auto s=drift::factorySettings(index);
    auto set=[&](const char* id,float value){
        if(auto* p=parameters.getParameter(id)){
            const auto normal=p->convertTo0to1(value);
            if(std::abs(p->getValue()-normal)>1.e-7f)p->setValueNotifyingHost(normal);
        }
    };
    // Set both filters without GUI drag linking, then restore preset's link state.
    set("link",0.f);
    set("delay",s.delayMs);set("mode",(float)s.timeMode);set("division",(float)s.division);set("bpm",s.bpm);
    set("feedback",s.feedback*100.f);set("mix",s.mix*100.f);set("hp",s.hp);set("lp",s.lp);
    set("hpOn",(float)s.hpOn);set("lpOn",(float)s.lpOn);set("link",(float)s.link);set("lofi",(float)s.lofi);
    set("rate",s.rate);set("depth",s.depth);set("modSync",(float)s.modSync);set("modDivision",(float)s.modDivision);
    set("wide",(float)s.wide);set("pingpong",(float)s.pingpong);set("invertL",(float)s.invertL);set("invertR",(float)s.invertR);
    set("analog",(float)s.analog);set("input",s.inputDb);set("output",s.outputDb);set("muteInput",(float)s.muteInput);
    set("presetLimiter",(float)s.presetLimiter);set("limiterDrive",s.limiterDriveDb);set("limiterCeiling",s.limiterCeilingDb);
    set("lofiRate",s.lofiRate);set("offsetL",s.offsetL);set("offsetR",s.offsetR);
    factoryIndex.store(index,std::memory_order_relaxed);
    presetRevision.fetch_add(1,std::memory_order_release);
}
void EhkoProcessor::prepareToPlay(double sr,int) { engine.prepare(sr,getSettings());scopeHistory.prepare(sr);appliedPresetRevision=presetRevision.load(std::memory_order_acquire); }
bool EhkoProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    const auto in=l.getMainInputChannelSet(), out=l.getMainOutputChannelSet();
    return (in==AudioChannelSet::mono() && out==AudioChannelSet::mono()) || (in==AudioChannelSet::mono() && out==AudioChannelSet::stereo()) || (in==AudioChannelSet::stereo() && out==AudioChannelSet::stereo());
}
void EhkoProcessor::processBlock(AudioBuffer<float>& buffer,MidiBuffer&) {
    ScopedNoDenormals no;
    const auto revision=presetRevision.load(std::memory_order_acquire);
    const auto s=getSettings(); double tempo=s.bpm;
    if(auto* play=getPlayHead()) if(auto pos=play->getPosition()) if(auto bpm=pos->getBpm()) tempo=*bpm;
    if(!std::isfinite(tempo)||tempo<20||tempo>400)tempo=s.bpm;
    displayDelay.store((float)drift::DelayEngine::delayMs(s,tempo),std::memory_order_relaxed);
    displayBpm.store((float)(s.timeMode==1?tempo:s.bpm),std::memory_order_relaxed);
    if(revision!=appliedPresetRevision){engine.resetLinkedFilters();appliedPresetRevision=revision;}
    engine.update(s,tempo);
    auto* l=buffer.getWritePointer(0);
    auto* r=buffer.getNumChannels()>1?buffer.getWritePointer(1):nullptr;
    const bool stereoIn=getTotalNumInputChannels()>1&&r;
    float inPk=0,outPk=0;
    for(int i=0;i<buffer.getNumSamples();++i){
        const auto a=l[i],b=stereoIn?r[i]:a;
        inPk=std::max({inPk,std::abs(a),std::abs(b)});
        const auto x=engine.process(a,b);
        const auto scope=engine.scopeFrame();scopeHistory.push(scope.feed,scope.echo);
        l[i]=r?x.l:(x.l+x.r)*.5f;if(r)r[i]=x.r;
        outPk=std::max({outPk,std::abs(x.l),std::abs(x.r)});
    }
    inputPeak.store(inPk,std::memory_order_relaxed);outputPeak.store(outPk,std::memory_order_relaxed);
}
void EhkoProcessor::getStateInformation(MemoryBlock& b){
    auto tree=parameters.copyState();
    tree.setProperty("factoryPresetIndex",getFactoryPresetIndex(),nullptr);
    if(auto xml=tree.createXml()) copyXmlToBinary(*xml,b);
}
void EhkoProcessor::setStateInformation(const void* data,int size){
    if(auto xml=getXmlFromBinary(data,size)) if(xml->hasTagName(parameters.state.getType())){
        auto tree=ValueTree::fromXml(*xml);
        const auto i=std::clamp((int)tree.getProperty("factoryPresetIndex",0),0,drift::factoryProgramCount-1);
        parameters.replaceState(tree);factoryIndex.store(i,std::memory_order_relaxed);
        presetRevision.fetch_add(1,std::memory_order_release);
    }
}
AudioProcessorEditor* EhkoProcessor::createEditor(){return new EhkoEditor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new EhkoProcessor();}
