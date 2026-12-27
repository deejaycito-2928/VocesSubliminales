#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <map>
#include "Dsp.h"
#include "Presets.h"

// Cola sin bloqueos audio -> interfaz para los visualizadores
struct Scope
{
    static constexpr int size = 16384;
    juce::AbstractFifo fifo { size }; float data[size] {};
    void push (const float* x, int n)
    {
        const auto w = fifo.write (juce::jmin (n, fifo.getFreeSpace()));
        for (int i = 0; i < w.blockSize1; ++i) data[w.startIndex1 + i] = x[i];
        for (int i = 0; i < w.blockSize2; ++i) data[w.startIndex2 + i] = x[w.blockSize1 + i];
    }
    int pull (float* out, int n)
    {
        const auto r = fifo.read (juce::jmin (n, fifo.getNumReady()));
        for (int i = 0; i < r.blockSize1; ++i) out[i] = data[r.startIndex1 + i];
        for (int i = 0; i < r.blockSize2; ++i) out[r.blockSize1 + i] = data[r.startIndex2 + i];
        return r.blockSize1 + r.blockSize2;
    }
};

class VocesProcessor : public juce::AudioProcessor
{
public:
    VocesProcessor();
    void prepareToPlay (double, int) override;
    void releaseResources() override {}
    void reset() override { engine.reset(); }
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Voces Subliminales"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 20.0; }
    juce::AudioProcessorParameter* getBypassParameter() const override { return state.getParameter ("bypass"); }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState state;
    vs::PresetManager presets;
    std::atomic<float> inL { 0 }, inR { 0 }, outL { 0 }, outR { 0 };
    std::atomic<int> clipCount { 0 };
    std::atomic<double> sampleRateUi { 44100 };
    Scope inScope, outScope;

private:
    struct Get
    {
        const std::map<std::string, std::atomic<float>*, std::less<>>& m;
        float operator() (const char* id) const { auto it = m.find (std::string_view (id)); jassert (it != m.end()); return it->second->load(); }
        float operator() (const juce::String& id) const { return (*this) (id.toRawUTF8()); }
    };
    std::map<std::string, std::atomic<float>*, std::less<>> raw;
    vs::Engine engine;
    juce::AudioBuffer<float> scratch;
};
