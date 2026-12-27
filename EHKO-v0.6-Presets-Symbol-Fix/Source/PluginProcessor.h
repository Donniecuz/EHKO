#pragma once
#include <JuceHeader.h>
#include "DelayEngine.h"
#include "ScopeHistory.h"
#include "FactoryPresets.h"

class EhkoProcessor final : public juce::AudioProcessor {
public:
    EhkoProcessor();
    void prepareToPlay(double sampleRate,int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "EHKO"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 60.; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    drift::Settings getSettings() const;
    void selectFactoryPreset(int index);
    int getFactoryPresetIndex() const noexcept { return factoryIndex.load(std::memory_order_relaxed); }
    static juce::String factoryPresetName(int index);
    drift::ScopeHistory::Snapshot getScopeSnapshot() const noexcept { return scopeHistory.snapshot(); }
    juce::AudioProcessorValueTreeState parameters;
    std::atomic<float> displayDelay {375}, displayBpm {120}, inputPeak {0}, outputPeak {0};
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    float val(const char* id) const { return parameters.getRawParameterValue(id)->load(); }
    drift::DelayEngine engine;
    drift::ScopeHistory scopeHistory;
    std::atomic<int> factoryIndex{0};
    std::atomic<unsigned> presetRevision{0};
    unsigned appliedPresetRevision=0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EhkoProcessor)
};
