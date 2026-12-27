#include "PluginEditor.h"
#include <EhkoAssets.h>
using namespace juce;
namespace {
const Colour paper(0xff090909), ink(0xfff5f3e9), graphite(0xffaaa9a1), light(0xff373733), accent(0xffffb23a);
const Colour hotYellow(0xffffe557), hotRed(0xffed3e18), hotOrange(0xffff8b27);
Typeface::Ptr babyDoll(){
    static auto font=Typeface::createSystemTypefaceFor(EhkoAssets::BabyDoll_ttf,EhkoAssets::BabyDoll_ttfSize);
    return font;
}
Font face(float size,bool bold=false){
    if(auto type=babyDoll()){Font f(type);f.setHeight(size);return f;}
    return Font(FontOptions(size,bold?Font::bold:Font::plain));
}
// Construct symbols from Unicode code points, not compiler-dependent source bytes.
String glyph(int cp){ return String::charToString(static_cast<juce_wchar>(cp)); }
void words(Graphics& g,const String& s,Rectangle<float> r,float size=13,bool bold=false,Justification j=Justification::centredLeft,Colour c=ink){
    const auto isSymbol=[](juce_wchar ch){return ch==0x00d8 || ch==0x2022;};
    if(!s.containsChar(0x00d8) && !s.containsChar(0x2022)){
        g.setColour(c);g.setFont(face(size,bold));g.drawFittedText(s,r.toNearestInt(),j,1);
        return;
    }
    // Baby Doll for letters, platform sans-serif for the polarity sign and bullet.
    AttributedString styled;
    styled.setJustification(j);
    const auto lettering=face(size,bold);
    const auto symbolFont=Font(FontOptions(size,Font::plain));
    int start=0;
    for(int i=0;i<s.length();++i){
        if(!isSymbol(s[i]))continue;
        if(i>start)styled.append(s.substring(start,i),lettering,c);
        styled.append(s.substring(i,i+1),symbolFont,c);
        start=i+1;
    }
    if(start<s.length())styled.append(s.substring(start),lettering,c);
    styled.draw(g,r);
}
void hatch(Graphics& g,Rectangle<float> r,Colour colour){
    Graphics::ScopedSaveState scope(g);g.reduceClipRegion(r.toNearestInt());g.setColour(colour);
    for(float x=r.getX()-r.getHeight();x<r.getRight()+r.getHeight();x+=5)g.drawLine(x,r.getBottom(),x+r.getHeight(),r.getY(),.75f);
}
// Active controls glow inside their component bounds so no glow is clipped.
void litButton(Graphics& g,Rectangle<float> r,float radius=5.f){
    for(int i=4;i>=1;--i){
        g.setColour(hotOrange.withAlpha(.09f+(.04f*(4-i))));
        g.drawRoundedRectangle(r.reduced(2.f).expanded(i*.35f),radius+1,1.5f);
    }
    auto body=r.reduced(1.5f);
    ColourGradient grad(hotYellow,body.getX(),body.getY(),hotRed,body.getRight(),body.getBottom(),false);
    grad.addColour(.50,hotOrange);g.setGradientFill(grad);g.fillRoundedRectangle(body,radius);
    g.setColour(hotYellow.withAlpha(.85f));g.drawRoundedRectangle(body,radius,1.f);
    hatch(g,body.reduced(1.2f),Colour(0xff2f1205).withAlpha(.12f));
}
void heading(Graphics& g,String title,float x,float y,float w){words(g,title,{x,y,w,18},15,true);}
void panel(Graphics& g,Rectangle<float> r){g.setColour(Colour(0xff131313));g.fillRoundedRectangle(r,9);PencilLook::frame(g,r);}
}
PencilLook::PencilLook(){
    setColour(Slider::textBoxTextColourId,ink);setColour(Slider::textBoxBackgroundColourId,paper);
    setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);
    setColour(ComboBox::textColourId,ink);setColour(ComboBox::backgroundColourId,paper);
    setColour(PopupMenu::backgroundColourId,paper);setColour(PopupMenu::textColourId,ink);
    setColour(PopupMenu::highlightedBackgroundColourId,hotOrange);setColour(PopupMenu::highlightedTextColourId,paper);
    setColour(TextButton::textColourOffId,ink);setColour(TextButton::textColourOnId,paper);
}
void PencilLook::frame(Graphics& g,Rectangle<float> r,float radius){
    g.setColour(ink.withAlpha(.82f));g.drawRoundedRectangle(r,radius,1.5f);
    g.setColour(graphite.withAlpha(.48f));g.drawRoundedRectangle(r.translated(1.7f,-.6f).reduced(1.3f),radius+1,.65f);
}
Font PencilLook::getComboBoxFont(ComboBox&){return face(15,true);}
Font PencilLook::getTextButtonFont(TextButton&,int){return face(15,true);}
Font PencilLook::getPopupMenuFont(){return face(16);}
void PencilLook::drawComboBox(Graphics& g,int w,int h,bool down,int,int,int,int,ComboBox& box){
    auto r=Rectangle<float>(1,1,(float)w-2,(float)h-2);
    if(down){litButton(g,r,6);g.setColour(paper);g.fillRoundedRectangle(r.reduced(3.5f),4.f);}
    else {g.setColour(paper);g.fillRoundedRectangle(r,6);frame(g,r,6);}
    g.setColour(ink);Path p;const auto fw=static_cast<float>(w),fh=static_cast<float>(h);p.startNewSubPath(fw-17.f,fh*.43f);p.lineTo(fw-12.f,fh*.60f);p.lineTo(fw-7.f,fh*.43f);g.strokePath(p,PathStrokeType(1.4f));
    if(!box.isEnabled()){g.setColour(paper.withAlpha(.55f));g.fillRoundedRectangle(r,6);}
}
void PencilLook::drawButtonBackground(Graphics& g,Button& b,const Colour&,bool hover,bool down){
    auto r=b.getLocalBounds().toFloat().reduced(1.5f);
    if(down || b.getToggleState()) litButton(g,r,6);
    else {g.setColour(hover?Colour(0xff262624):paper);g.fillRoundedRectangle(r,6);frame(g,r,6);}
}
void PencilLook::drawButtonText(Graphics& g,TextButton& b,bool,bool down){
    words(g,b.getButtonText(),b.getLocalBounds().toFloat().reduced(2),15,true,Justification::centred,down||b.getToggleState()?paper:ink);
}
void PencilLook::drawToggleButton(Graphics& g,ToggleButton& b,bool hover,bool down){
    auto r=b.getLocalBounds().toFloat().reduced(1.5f);
    const bool on=b.getToggleState()||down;
    if(on)litButton(g,r,5);
    else{g.setColour(hover?Colour(0xff262624):paper);g.fillRoundedRectangle(r,5);frame(g,r,5);}
    words(g,b.getButtonText(),r.reduced(2.f),15,true,Justification::centred,on?paper:ink);
}
void PencilLook::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float a,float b,Slider& slider){
    const float radius=std::max(10.f,std::min(w,h)*.5f-11.f), cx=x+w*.5f, cy=y+h*.5f;
    auto dial=Rectangle<float>(cx-radius,cy-radius,radius*2,radius*2);
    g.setColour(paper.brighter(.02f));g.fillEllipse(dial);
    g.setColour(graphite.withAlpha(.5f));g.drawEllipse(dial.expanded(2.0f),.7f);g.drawEllipse(dial.reduced(3),.6f);
    g.setColour(ink);g.drawEllipse(dial,1.9f);
    Path track,arc;track.addCentredArc(cx,cy,radius+5,radius+5,0,a,b,true);
    g.setColour(light);g.strokePath(track,PathStrokeType(2));
    arc.addCentredArc(cx,cy,radius+5,radius+5,0,a,a+pos*(b-a),true);
    ColourGradient dialGrad(hotYellow,cx-radius,cy-radius,hotRed,cx+radius,cy+radius,false);
    dialGrad.addColour(.52,hotOrange);g.setGradientFill(dialGrad);
    g.strokePath(arc,PathStrokeType(2.3f,PathStrokeType::curved,PathStrokeType::rounded));
    for(int i=0;i<=10;++i){float ang=a+(b-a)*i/10;g.setColour(graphite);
        g.drawLine(cx+std::sin(ang)*(radius+8),cy-std::cos(ang)*(radius+8),cx+std::sin(ang)*(radius+11),cy-std::cos(ang)*(radius+11),.8f);}
    float angle=a+pos*(b-a);g.setColour(ink);
    g.drawLine(cx+std::sin(angle)*radius*.77f,cy-std::cos(angle)*radius*.77f,cx+std::sin(angle)*radius*.95f,cy-std::cos(angle)*radius*.95f,3);
    g.setColour(graphite.withAlpha(.25f));g.drawLine(cx-radius*.42f,cy,cx+radius*.42f,cy,.55f);
    g.drawLine(cx,cy-radius*.42f,cx,cy+radius*.42f,.55f);
    const auto id=slider.getName(); const auto n=slider.getValue();
    String value;
    if(id=="delay") value=String(n,0)+" ms";
    else if(id=="bpm") value=String(n,1);
    else if(id=="rate") value=String(n,n<10?2:0)+" Hz";
    else if(id=="hp"||id=="lp") value=n>=1000?String(n/1000.,1)+"k":String(n,0)+" Hz";
    else if(id=="input"||id=="output") value=String(n,1)+" dB";
    else value=String(n,0)+"%";
    words(g,value,dial.reduced(10),radius>45?23.f:15.f,true,Justification::centred);
}
EhkoEditor::EhkoEditor(EhkoProcessor& p):AudioProcessorEditor(&p),proc(p){
    setLookAndFeel(&look);
    addKnob("delay"," ms",0);addKnob("feedback","%",0);addKnob("mix","%",0);
    addKnob("hp"," Hz",0);addKnob("lp"," Hz",0);
    addKnob("rate"," Hz",2);addKnob("depth","%",0);addKnob("input"," dB",1);addKnob("output"," dB",1);
    addKnob("bpm"," BPM",1);
    StringArray notes;for(auto n:drift::divisionNames)notes.add(n);
    addChoice("mode",{"MS","HOST","BPM"});addChoice("division",notes);addChoice("modDivision",notes);
    addChoice("analog",{"OFF","I / SOFT","II / AMBER","III / AIR","IV / WORN"});
    addToggle("hpOn","HP ON");addToggle("lpOn","LP ON");addToggle("link","LINK");
    addToggle("muteInput","MUTE INPUT");addToggle("lofi","LO-FI");addToggle("pingpong","PING-PONG");addToggle("invertL","\xC3\x98 LEFT");
    addToggle("invertR","\xC3\x98 RIGHT");addToggle("modSync","SYNC");addToggle("wide","STEREO");
    tap.onClick=[this]{tapTempo();};addAndMakeVisible(tap);
    presetBox.addItem(EhkoProcessor::factoryPresetName(0),1);
    presetBox.addSectionHeading("INSERT PRESETS");
    for(int i=1;i<=12;++i)presetBox.addItem(EhkoProcessor::factoryPresetName(i),i+1);
    presetBox.addSeparator();
    presetBox.addSectionHeading("SEND PRESETS");
    for(int i=13;i<drift::factoryProgramCount;++i)presetBox.addItem(EhkoProcessor::factoryPresetName(i),i+1);
    presetBox.setTextWhenNothingSelected("CUSTOM / EDITED");
    presetBox.setTooltip("Factory presets: insert or 100% wet send");
    presetBox.onChange=[this]{
        const auto index=presetBox.getSelectedId()-1;
        if(index>=0)proc.selectFactoryPreset(index);
    };
    addAndMakeVisible(presetBox);
    linkedHp=sliders["hp"]->getValue();linkedLp=sliders["lp"]->getValue();
    // Drag coupling keeps both host parameters visible and saved.
    // DSP also links single-parameter automation without an open editor.
    sliders["hp"]->onDragStart=[this]{linkedHp=sliders["hp"]->getValue();linkedLp=sliders["lp"]->getValue();};
    sliders["lp"]->onDragStart=sliders["hp"]->onDragStart;
    sliders["hp"]->onValueChange=[this]{if(sliders["hp"]->isMouseButtonDown())filterMoved(true);};
    sliders["lp"]->onValueChange=[this]{if(sliders["lp"]->isMouseButtonDown())filterMoved(false);};
    setSize(960,824);startTimerHz(30);
}
EhkoEditor::~EhkoEditor(){stopTimer();setLookAndFeel(nullptr);}
void EhkoEditor::addKnob(const char* id,const char* suffix,int decimals){
    auto s=std::make_unique<Slider>();s->setName(id);s->setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    s->setTextBoxStyle(Slider::NoTextBox,false,0,0);
    s->setRotaryParameters(3.85f,8.72f,true);
    s->setTooltip(String(proc.parameters.getParameter(id)->getName(80))+" - drag to adjust");
    addAndMakeVisible(*s);sa.push_back(std::make_unique<State::SliderAttachment>(proc.parameters,id,*s));
    s->setTextValueSuffix(suffix);s->setNumDecimalPlacesToDisplay(decimals);sliders[id]=std::move(s);
}
void EhkoEditor::addChoice(const char* id,const StringArray& names){
    auto c=std::make_unique<ComboBox>();c->addItemList(names,1);addAndMakeVisible(*c);
    ca.push_back(std::make_unique<State::ComboBoxAttachment>(proc.parameters,id,*c));combos[id]=std::move(c);
}
void EhkoEditor::addToggle(const char* id,const char* name){
    auto b=std::make_unique<ToggleButton>(name);addAndMakeVisible(*b);ba.push_back(std::make_unique<State::ButtonAttachment>(proc.parameters,id,*b));toggles[id]=std::move(b);
}
void EhkoEditor::filterMoved(bool hpChanged){
    if(adjusting||!toggles["link"]->getToggleState())return;
    ScopedValueSetter<bool> guard(adjusting,true);
    const auto hp=std::max(20.,linkedHp),lp=std::max(20.,linkedLp);
    const auto ratio=std::clamp(hpChanged?sliders["hp"]->getValue()/hp:sliders["lp"]->getValue()/lp,20./std::min(hp,lp),20000./std::max(hp,lp));
    sliders["hp"]->setValue(hp*ratio,sendNotificationSync);sliders["lp"]->setValue(lp*ratio,sendNotificationSync);
    linkedHp=sliders["hp"]->getValue();linkedLp=sliders["lp"]->getValue();
}
void EhkoEditor::tapTempo(){
    const auto now=Time::getMillisecondCounterHiRes();
    if(lastTap>0){
        const double dt=now-lastTap;
        if(dt>=150&&dt<=3000){
            tapIntervals.push_back(dt);if(tapIntervals.size()>4)tapIntervals.erase(tapIntervals.begin());
            double sum=0;for(auto interval:tapIntervals)sum+=interval;
            sliders["bpm"]->setValue(60000.*tapIntervals.size()/sum,sendNotificationSync);
            combos["mode"]->setSelectedId(3,sendNotificationSync);
        }else tapIntervals.clear();
    } lastTap=now;
}
void EhkoEditor::timerCallback(){
    const auto i=proc.getFactoryPresetIndex();
    if(!presetBox.isPopupActive()){
        const auto id=drift::presetMatches(proc.getSettings(),drift::factorySettings(i))?i+1:0;
        if(presetBox.getSelectedId()!=id)presetBox.setSelectedId(id,dontSendNotification);
    }
    const auto mode=combos["mode"]->getSelectedId();
    sliders["delay"]->setEnabled(mode==1);combos["division"]->setEnabled(mode!=1);
    sliders["bpm"]->setEnabled(mode!=2);
    const bool sync=toggles["modSync"]->getToggleState();
    sliders["rate"]->setEnabled(!sync);combos["modDivision"]->setEnabled(sync);
    repaint();
}
void EhkoEditor::resized(){
    auto k=[&](const char* id,int x,int y,int w,int h){sliders[id]->setBounds(x,y,w,h);};
    auto c=[&](const char* id,int x,int y,int w,int h){combos[id]->setBounds(x,y,w,h);};
    auto b=[&](const char* id,int x,int y,int w,int h){toggles[id]->setBounds(x,y,w,h);};
    presetBox.setBounds(560,43,278,31);
    k("delay",32,113,180,183);c("mode",38,324,79,30);c("division",128,324,79,30);
    k("bpm",38,382,100,101);tap.setBounds(147,405,60,31);
    k("feedback",34,505,88,102);k("mix",125,505,88,102);
    k("hp",750,139,88,107);k("lp",840,139,88,107);
    b("hpOn",754,247,78,29);b("lpOn",845,247,78,29);b("link",754,284,169,30);
    k("input",750,400,88,110);k("output",840,400,88,110);
    b("muteInput",390,608,180,33);
    k("rate",40,686,108,99);k("depth",160,686,108,99);c("modDivision",293,680,163,29);
    b("modSync",293,714,163,28);b("wide",293,748,163,29);
    b("pingpong",507,680,197,31);b("lofi",716,680,205,31);
    b("invertL",507,718,197,30);b("invertR",716,718,205,30);
    c("analog",595,756,326,30);
}
void EhkoEditor::drawCircularScope(Graphics& g,Rectangle<float> r){
    const auto snap=proc.getScopeSnapshot();
    const float cx=r.getCentreX(),cy=r.getCentreY();
    const float radius=std::min(r.getWidth(),r.getHeight())*.5f;
    const auto outer=radius*.77f, inner=radius*.50f;
    auto circle=[&](float rad,float opacity,float thickness){
        g.setColour(graphite.withAlpha(opacity));
        g.drawEllipse(cx-rad,cy-rad,rad*2.f,rad*2.f,thickness);
    };
    circle(radius*.98f,.35f,.9f);circle(outer,.30f,.8f);circle(inner,.35f,.8f);
    g.setColour(graphite.withAlpha(.3f));
    for(int i=0;i<24;++i){
        const auto a=static_cast<float>(drift::pi*2.*i/24.);
        const auto d=i%6==0?9.f:4.f;
        const auto ax=std::sin(a),ay=std::cos(a);
        g.drawLine(cx+ax*radius*.98f,cy-ay*radius*.98f,cx+ax*(radius*.98f-d),cy-ay*(radius*.98f-d),.8f);
    }
    // Oldest to newest, clockwise. A narrow seam keeps the display from
    // joining unrelated samples. Signed peak buckets retain short transients.
    auto trace=[&](const auto& samples,float rad,float excursion,Colour c){
        Path wave;
        for(std::size_t i=0;i<samples.size();++i){
            const float a=static_cast<float>(.025+((2.*drift::pi-.05)*i)/(samples.size()-1));
            const float v=std::clamp(samples[i],-1.f,1.f);
            const float amp=std::copysign(std::sqrt(std::abs(v)),v);
            const float rr=rad+amp*excursion;
            const float x=cx+std::sin(a)*rr,y=cy-std::cos(a)*rr;
            if(i==0)wave.startNewSubPath(x,y);else wave.lineTo(x,y);
        }
        g.setColour(c.withAlpha(.17f));g.strokePath(wave,PathStrokeType(7.5f,PathStrokeType::curved,PathStrokeType::rounded));
        g.setColour(c);g.strokePath(wave,PathStrokeType(2.0f,PathStrokeType::curved,PathStrokeType::rounded));
    };
    trace(snap.feed,outer,radius*.19f,ink);
    trace(snap.echo,inner,radius*.19f,accent);
    words(g,"LIVE SIGNAL",{cx-69,cy-45,138,23},16,true,Justification::centred);
    g.setColour(ink);g.drawLine(cx-50,cy-8,cx-29,cy-8,2.3f);
    words(g,"DELAY IN",{cx-20,cy-19,87,22},14,true);
    g.setColour(accent);g.drawLine(cx-50,cy+17,cx-29,cy+17,2.3f);
    words(g,"ECHO",{cx-20,cy+6,87,22},14,true);
    words(g,"~256 MS",{cx-58,cy+33,116,22},12,false,Justification::centred,graphite);
}
void EhkoEditor::paint(Graphics& g){
    g.fillAll(paper);
    // faint paper grain made from deterministic, subtle strokes
    Random random(2718);
    g.setColour(graphite.withAlpha(.055f));
    for(int i=0;i<1250;++i){float x=random.nextFloat()*960,y=random.nextFloat()*824;g.drawLine(x,y,x+random.nextFloat()*4,y+.35f,.45f);}
    PencilLook::frame(g,{10,10,940,804},15);PencilLook::frame(g,{14,14,932,796},13);
    words(g,"EHKO",{32,23,205,59},59,true);
    words(g,"STEREO TAPE DELAY",{224,35,300,32},21,true);
    static const auto amuzeLogo=ImageFileFormat::loadFrom(EhkoAssets::AmuzeAudioWhite_png,EhkoAssets::AmuzeAudioWhite_pngSize);
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    if(amuzeLogo.isValid()) g.drawImageWithin(amuzeLogo,850,12,76,70,RectanglePlacement(RectanglePlacement::centred));
    else words(g,"Amuze Audio",{695,20,230,31},19,true,Justification::centredRight,ink);
    words(g,"FACTORY PRESETS",{560,20,278,20},13,true,Justification::centredLeft,accent);
    g.setColour(graphite);g.drawLine(31,82,929,82,.8f);
    // Rebalanced around the main live scope: roughly five times the
    // visual area of the v0.4 circular display, with all controls retained.
    panel(g,{24,92,195,552});panel(g,{231,92,498,552});panel(g,{741,92,195,552});
    heading(g,"TIME",38,96,166);
    words(g,"TIMING",{38,302,80,18},13,true);words(g,"DIVISION",{128,302,80,18},13,true);
    heading(g,"BPM",45,360,82);
    words(g,"FEEDBACK",{34,486,91,19},13,true,Justification::centred);
    words(g,"MIX",{125,486,88,19},13,true,Justification::centred);
    const auto effective=proc.displayDelay.load();
    words(g,String(effective,1)+" ms  "+glyph(0x2022)+"  "+String(proc.displayBpm.load(),1)+" BPM",{30,610,183,25},12,true,Justification::centred,accent);
    heading(g,"LO / HI CUT",755,96,168);
    words(g,"HIGH PASS",{750,121,88,20},12,true,Justification::centred);
    words(g,"LOW PASS",{840,121,88,20},12,true,Justification::centred);
    words(g,"SWEEP BOTH CUTOFFS",{749,316,179,22},11,false,Justification::centred,graphite);
    g.setColour(graphite.withAlpha(.35f));g.drawLine(754,349,923,349,.8f);
    heading(g,"LEVEL",755,359,160);
    words(g,"INPUT",{750,380,88,20},13,true,Justification::centred);
    words(g,"OUTPUT",{840,380,88,20},13,true,Justification::centred);
    // Peak meters are placed with their corresponding trim controls.
    auto meter=[&](float y,float value,const String& label){
        words(g,label,{754,y,30,17},11,true);
        g.setColour(light);g.fillRect(Rectangle<float>{786.f,y+6.f,136.f,5.f});
        const auto v=std::clamp((20.f*std::log10(std::max(value,.0001f))+60.f)/60.f,0.f,1.f);
        g.setColour(value>1.f?accent:ink);g.fillRect(Rectangle<float>{786.f,y+6.f,136.f*v,5.f});
    };
    heading(g,"PEAK",754,528,167);
    meter(555,proc.inputPeak.load(),"IN");meter(584,proc.outputPeak.load(),"OUT");
    words(g,"CIRCULAR WAVEFORM",{242,96,476,22},17,true,Justification::centred);
    drawCircularScope(g,{232,112,496,496});
    const bool muted=toggles["muteInput"]->getToggleState();
    words(g,muted?"INPUT MUTED":"INPUT OPEN",{244,608,141,33},14,true,Justification::centred,muted?accent:ink);
    words(g,"DRY + TAIL STAY ON",{575,608,141,33},11,false,Justification::centred,graphite);
    panel(g,{24,654,449,142});panel(g,{485,654,451,142});
    heading(g,"MODULATION",40,659,290);heading(g,"CHARACTER / ROUTING",507,659,400);
    words(g,"RATE",{40,779,108,15},12,true,Justification::centred);words(g,"DEPTH",{160,779,108,15},12,true,Justification::centred);
    words(g,"ANALOG",{507,756,85,30},13,true);
    words(g,"EHKO / V0.6",{30,797,200,12},11,false,Justification::centredLeft,graphite);
    auto halo=[&](const Rectangle<int>& bounds){
        const auto r=bounds.toFloat().reduced(2);
        for(int i=6;i>=1;--i){
            g.setColour(hotOrange.withAlpha(.025f+(.02f*(6-i))));
            g.drawRoundedRectangle(r.expanded((float)i),6.f+i*.5f,2.f);
        }
    };
    for(const auto& [id,b]:toggles)if(b->getToggleState()||b->isDown())halo(b->getBounds());
    if(tap.isDown())halo(tap.getBounds());
    for(const auto& [id,c]:combos)if(c->isMouseButtonDown())halo(c->getBounds());
}
