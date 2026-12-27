#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstddef>

namespace drift {
// One audio-thread writer, any UI reader. Per-point atomics avoid data races
// even if a reader overlaps a ring wrap; no locks, allocation, or GUI calls.
class ScopeHistory {
public:
    static constexpr std::size_t length = 256;
    struct Snapshot { std::array<float,length> feed{}, echo{}; };
    ScopeHistory() noexcept { prepare(48000.0); }
    void prepare(double sampleRate) noexcept {
        bucketSamples=std::max(1,static_cast<int>(std::round(sampleRate/1000.)));
        counter=0; feedPeak=echoPeak=0;
        published.store(0,std::memory_order_release);
        for(auto& x:feed)x.store(0,std::memory_order_relaxed);
        for(auto& x:echo)x.store(0,std::memory_order_relaxed);
    }
    void push(float input,float wet) noexcept {
        if(std::abs(input)>std::abs(feedPeak)) feedPeak=input;
        if(std::abs(wet)>std::abs(echoPeak)) echoPeak=wet;
        if(++counter<bucketSamples)return;
        const auto head=published.load(std::memory_order_relaxed);
        feed[head%length].store(feedPeak,std::memory_order_relaxed);
        echo[head%length].store(echoPeak,std::memory_order_relaxed);
        published.store(head+1,std::memory_order_release);
        feedPeak=echoPeak=0;counter=0;
    }
    Snapshot snapshot() const noexcept {
        Snapshot s;
        const auto end=published.load(std::memory_order_acquire);
        // Unwritten initial points are zero. Unsigned wrap is intentional.
        for(std::size_t i=0;i<length;++i){
            const auto idx=(end-static_cast<uint32_t>(length)+static_cast<uint32_t>(i))%length;
            s.feed[i]=feed[idx].load(std::memory_order_relaxed);
            s.echo[i]=echo[idx].load(std::memory_order_relaxed);
        }
        return s;
    }
private:
    std::array<std::atomic<float>,length> feed{},echo{};
    std::atomic<uint32_t> published{0};
    int bucketSamples=48,counter=0;
    float feedPeak=0,echoPeak=0;
};
}
