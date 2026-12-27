#pragma once
#include "PluginProcessor.h"
#include <map>

class PencilLook final : public juce::LookAndFeel_V4 {
public:
    PencilLook();
    void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
    void drawToggleButton(juce::Graphics&,juce::ToggleButton&,bool,bool) override;
    void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
    void drawComboBox(juce::Graphics&,int,int,bool,int,int,int,int,juce::ComboBox&) override;
    juce::Font getComboBoxFont(juce::ComboBox&) override;
    juce::Font getTextButtonFont(juce::TextButton&,int) override;
    juce::Font getPopupMenuFont() override;
    void drawButtonText(juce::Graphics&,juce::TextButton&,bool,bool) override;
    static void frame(juce::Graphics&,juce::Rectangle<float>,float radius=9.f);
};
class EhkoEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit EhkoEditor(EhkoProcessor&);
    ~EhkoEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    using State = juce::AudioProcessorValueTreeState;
    EhkoProcessor& proc;
    PencilLook look;
    std::map<juce::String,std::unique_ptr<juce::Slider>> sliders;
    std::map<juce::String,std::unique_ptr<juce::ComboBox>> combos;
    std::map<juce::String,std::unique_ptr<juce::ToggleButton>> toggles;
    std::vector<std::unique_ptr<State::SliderAttachment>> sa;
    std::vector<std::unique_ptr<State::ComboBoxAttachment>> ca;
    std::vector<std::unique_ptr<State::ButtonAttachment>> ba;
    juce::TextButton tap {"TAP"};
    juce::ComboBox presetBox;
    double lastTap=0;
    std::vector<double> tapIntervals;
    bool adjusting=false;
    double linkedHp=90,linkedLp=6800;
    void addKnob(const char*,const char*,int=1);
    void addChoice(const char*,const juce::StringArray&);
    void addToggle(const char*,const char*);
    void filterMoved(bool hpChanged);
    void timerCallback() override;
    void tapTempo();
    void drawCircularScope(juce::Graphics&,juce::Rectangle<float>);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EhkoEditor)
};
