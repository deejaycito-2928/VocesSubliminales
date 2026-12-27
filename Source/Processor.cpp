#include "Processor.h"
#include "Editor.h"

VocesProcessor::VocesProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "VocesSubliminales", vs::createLayout()), presets (state)
{
    for (auto* p : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            raw[rp->paramID.toStdString()] = state.getRawParameterValue (rp->paramID);
    presets.load ("Deejaycito Supreme");
}

void VocesProcessor::prepareToPlay (double sr, int blockSize)
{
    engine.prepare (sr);
    scratch.setSize (2, juce::jmax (blockSize, 512));
    sampleRateUi = sr;
}

bool VocesProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto in = l.getMainInputChannelSet(), out = l.getMainOutputChannelSet();
    const auto m = juce::AudioChannelSet::mono(), s = juce::AudioChannelSet::stereo();
    return (in == m && (out == m || out == s)) || (in == s && out == s);
}

void VocesProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int total = buffer.getNumSamples(), ins = getTotalNumInputChannels(), outs = getTotalNumOutputChannels();
    if (total == 0 || scratch.getNumSamples() == 0) return;
    double bpm = 120.0;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            if (auto b = pos->getBpm()) bpm = *b;

    float peak[4] {};
    for (int start = 0; start < total; start += scratch.getNumSamples())
    {
        const int n = juce::jmin (scratch.getNumSamples(), total - start);
        auto* L = scratch.getWritePointer (0);
        auto* R = scratch.getWritePointer (1);
        juce::FloatVectorOperations::copy (L, buffer.getReadPointer (0, start), n);
        juce::FloatVectorOperations::copy (R, buffer.getReadPointer (ins > 1 ? 1 : 0, start), n);
        // Protege las colas frente a NaN/Inf de plugins anteriores
        for (int i = 0; i < n; ++i)
        {
            if (! std::isfinite (L[i])) L[i] = 0; if (! std::isfinite (R[i])) R[i] = 0;
            peak[0] = juce::jmax (peak[0], std::abs (L[i])); peak[1] = juce::jmax (peak[1], std::abs (R[i]));
        }
        inScope.push (L, n);
        if (engine.process (L, R, n, Get { raw }, bpm)) ++clipCount;
        for (int i = 0; i < n; ++i) { peak[2] = juce::jmax (peak[2], std::abs (L[i])); peak[3] = juce::jmax (peak[3], std::abs (R[i])); }
        outScope.push (L, n);
        if (outs > 1)
        {
            buffer.copyFrom (0, start, L, n); buffer.copyFrom (1, start, R, n);
        }
        else
        {
            auto* o = buffer.getWritePointer (0, start);
            for (int i = 0; i < n; ++i) o[i] = 0.5f * (L[i] + R[i]);
        }
    }
    std::atomic<float>* m[4] = { &inL, &inR, &outL, &outR };
    for (int i = 0; i < 4; ++i) m[i]->store (juce::jmax (peak[i], m[i]->load() * 0.85f));
}

void VocesProcessor::getStateInformation (juce::MemoryBlock& d)
{
    if (auto xml = state.copyState().createXml()) copyXmlToBinary (*xml, d);
}
void VocesProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (state.state.getType())) state.replaceState (juce::ValueTree::fromXml (*xml));
}
juce::AudioProcessorEditor* VocesProcessor::createEditor() { return new VocesEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VocesProcessor(); }
