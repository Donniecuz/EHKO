"""Regenerate the checked-in C++ preset bank from the JSON manifest."""
import json
from pathlib import Path
root=Path(__file__).resolve().parents[1]
pack=root/'presets/h-delay-inspired'
manifest=json.loads((pack/'manifest.json').read_text(encoding='utf-8'))
divs={'1/16':3,'1/8':6,'1/8T':5,'1/8D':7,'1/4':9}
def c(v):
    if isinstance(v,bool):return str(v).lower()
    if isinstance(v,int):return str(v)
    return str(float(v))+'f'
h=['#pragma once','#include "DelayEngine.h"','#include <array>','namespace drift {','struct FactoryPreset { const char* name; Settings settings; float sendMix; };','// Generated from presets/h-delay-inspired/manifest.json and its 12 JSON files.','inline const std::array<FactoryPreset,12> factoryPresets{{']
assert len(manifest['presets'])==12
for item in manifest['presets']:
    p=json.loads((pack/item['file']).read_text(encoding='utf-8'))
    f=p['filters'];l=p['feedback_limiter'];ch=p['character'];m=p['modulation'];st=p['stereo'];mx=p['mix'];offset=st['dual_offset_ms'] or {'l':0.,'r':0.}
    d={'timeMode':1 if p['sync_mode']=='host' else 0,'division':divs.get(p['time_division'],6),'delayMs':p['delay_ms'],'feedback':p['feedback_pct']/100.,'mix':mx['insert_pct']/100.,'hp':f['hp_hz'],'lp':f['lp_hz'],'hpOn':f['hp_hz']>20,'lpOn':f['lp_hz']<20000,'link':f['linked'],'analog':ch['analog_mode'],'lofi':ch['lofi'],'lofiRate':ch['lofi_sample_rate_hz'] or 11025.0,'rate':m['rate_hz'],'depth':m['depth_pct'] if m['enabled'] else 0.,'pingpong':st['ping_pong'],'offsetL':offset['l'],'offsetR':offset['r'],'invertL':st['phase_reverse_l'],'invertR':st['phase_reverse_r'],'presetLimiter':l['enabled'],'limiterDriveDb':l['drive_db'],'limiterCeilingDb':l['ceiling_db'],'muteInput':False}
    assignments=' '.join('s.'+k+'='+c(v)+';' for k,v in d.items())
    h.append('    { '+json.dumps(p['name'])+', [] { Settings s; '+assignments+' return s; }(), '+c(mx['send_pct']/100.)+' },')
h += ['}};','inline constexpr int factoryProgramCount=25; // Original Init, 12 insert, 12 send variants.','inline Settings factorySettings(int i) {','    if(i<=0 || i>=factoryProgramCount) { Settings s; s.analog=0; return s; }','    const auto& p=factoryPresets[static_cast<std::size_t>((i-1)%12)];','    auto s=p.settings; if(i>12)s.mix=p.sendMix; return s;','}','inline bool presetMatches(const Settings& a,const Settings& b){','    auto eq=[](float x,float y,float tol){return std::abs(x-y)<=tol;};','    return eq(a.delayMs,b.delayMs,.051f)&&eq(a.bpm,b.bpm,.051f)&&eq(a.feedback,b.feedback,.00051f)&&eq(a.mix,b.mix,.00051f)','        && eq(a.hp,b.hp,.51f)&&eq(a.lp,b.lp,.51f)&&eq(a.rate,b.rate,.0051f)&&eq(a.depth,b.depth,.051f)','        && eq(a.inputDb,b.inputDb,.051f)&&eq(a.outputDb,b.outputDb,.051f)&&a.timeMode==b.timeMode&&a.division==b.division','        && a.modDivision==b.modDivision&&a.analog==b.analog&&a.hpOn==b.hpOn&&a.lpOn==b.lpOn&&a.link==b.link&&a.lofi==b.lofi','        && a.pingpong==b.pingpong&&a.invertL==b.invertL&&a.invertR==b.invertR&&a.modSync==b.modSync&&a.wide==b.wide&&a.muteInput==b.muteInput','        && a.presetLimiter==b.presetLimiter&&eq(a.limiterDriveDb,b.limiterDriveDb,.051f)&&eq(a.limiterCeilingDb,b.limiterCeilingDb,.051f)','        && eq(a.lofiRate,b.lofiRate,.51f)&&eq(a.offsetL,b.offsetL,.051f)&&eq(a.offsetR,b.offsetR,.051f);','}','}']
(root/'Source/FactoryPresets.h').write_text('\n'.join(h)+'\n',encoding='utf-8')
