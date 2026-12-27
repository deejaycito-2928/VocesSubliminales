#pragma once
#include "Params.h"

namespace vs
{
struct Factory
{
    const char* name; const char* category; const char* desc;
    int mode, eq;
    float vol, inten, depth, space, texture, clarity, reverb, delay, echo, chorus, flanger, rvTime, rvSize, dlTime, density, integ;
};
const std::vector<Factory>& factoryPresets();
inline const char* eqPresetNames[] = {"Plana", "Voz clara", "Cálida", "Aire", "Oscura", "Teléfono suave", "Supreme"};
inline constexpr int numEqPresets = 7;

void setParam (juce::AudioProcessorValueTreeState&, const juce::String& id, float value);
void applyEqPreset (juce::AudioProcessorValueTreeState&, int);
void applyModeDefaults (juce::AudioProcessorValueTreeState&, int);

class PresetManager
{
public:
    explicit PresetManager (juce::AudioProcessorValueTreeState&);
    static juce::File folder();
    juce::StringArray names() const;                 // fábrica + usuario
    bool isFactory (const juce::String&) const;
    const Factory* factory (const juce::String&) const;
    juce::String current() const;
    bool load (const juce::String& name);
    bool save (const juce::String& name);            // no sobrescribe presets de fábrica
    bool rename (const juce::String& from, const juce::String& to);
    bool remove (const juce::String& name);
    bool exportTo (const juce::File&) const;
    bool importFrom (const juce::File&);
    bool isFavourite (const juce::String&) const;
    void toggleFavourite (const juce::String&);
private:
    juce::File fileFor (const juce::String&) const;
    void resetAll();
    juce::AudioProcessorValueTreeState& state;
};
}
