#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

inline juce::String u (const char* s) { return juce::String::fromUTF8 (s); }

namespace vs
{
struct Def { const char* id; const char* name; float min, max, def; const char* unit; };

// Parámetros continuos globales (todos automatizables)
inline const Def globals[] = {
    {"volume","Volumen General",0,200,100,"%"}, {"intensity","Intensidad Subliminal",0,100,60,"%"},
    {"depth","Profundidad",0,100,50,"%"}, {"space","Espacialidad",0,100,50,"%"},
    {"texture","Textura Etérea",0,100,40,"%"}, {"clarity","Claridad Vocal",0,100,80,"%"},
    {"reverb","Reverb",0,100,35,"%"}, {"delay","Delay",0,100,20,"%"}, {"echo","Eco",0,100,15,"%"},
    {"chorus","Chorus",0,100,20,"%"}, {"flanger","Flanger",0,100,0,"%"}, {"balance","Balance",-100,100,0,""},
    {"rvTime","Reverb Tiempo",0.2f,10,2.5f," s"}, {"rvSize","Reverb Tamaño",0,100,60,"%"},
    {"rvPre","Reverb Predelay",0,200,25," ms"}, {"rvDiff","Reverb Difusión",0,100,70,"%"},
    {"rvDamp","Reverb Damping",0,100,50,"%"},
    {"dlTime","Delay Tiempo",1,2000,320," ms"}, {"dlFb","Delay Feedback",0,90,30,"%"}, {"dlSpread","Delay Estéreo",0,100,50,"%"},
    {"ecReps","Eco Repeticiones",1,8,4,""}, {"ecTime","Eco Tiempo",40,800,180," ms"}, {"ecFb","Eco Feedback",0,90,50,"%"},
    {"ecFilter","Eco Filtro",500,12000,4000," Hz"}, {"ecSpace","Eco Espacialidad",0,100,60,"%"},
    {"chRate","Chorus Rate",0.05f,5,0.6f," Hz"}, {"chDepth","Chorus Depth",0,100,40,"%"}, {"chWidth","Chorus Anchura",0,100,70,"%"},
    {"flRate","Flanger Rate",0.02f,3,0.2f," Hz"}, {"flDepth","Flanger Depth",0,100,50,"%"}, {"flFb","Flanger Feedback",-90,90,30,"%"},
    {"density","Densidad",0,100,60,"%"}, {"integration","Integración",0,100,60,"%"}, {"presence","Presencia",0,100,40,"%"},
    {"comp","Compresión",0,100,35,"%"}, {"revLen","Inversión temporal: fragmento",100,1500,500," ms"},
    {"outGain","Salida",-60,12,0," dB"}, {"mix","Mezcla Final",0,100,100,"%"}
};
inline constexpr int numBands = 7, numLayers = 4;
inline const char* bandNames[numBands] = {"Subgraves","Graves","Medios bajos","Medios","Medios altos","Presencia","Agudos"};
inline const float bandFreq[numBands] = {45, 120, 300, 900, 2500, 5000, 11000};
inline const char* modeNames[] = {"Voz Flotante","Profundidad Total","Textura Etérea","Espacio Infinito",
    "Subliminal Avanzado","Multicapa IA","Voz Densa","Voz Cristalina","Ambiente Astral"};
inline constexpr int numModes = 9;
inline const char* layerNames[numLayers] = {"Original","Procesada","Fase invertida","Ambiental"};
//                        on vol delay pan filter reverb mod inv
inline const float layerDef[numLayers][8] = {
    {1,100, 0,  0,20000, 0, 0,0}, {1,45,18,-35,9000,20,25,0}, {1,30,31,35,6000,25,35,1}, {1,30,55,0,3500,80,50,0}};
inline const char* layerKeys[8] = {"On","Vol","Delay","Pan","Filt","Rev","Mod","Inv"};
inline juce::String bandId (int b, const char* k) { return "eq" + juce::String (b) + k; }
inline juce::String layerId (int l, int k) { return "ly" + juce::String (l) + layerKeys[k]; }

inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;
    auto addF = [&] (const String& id, const String& name, float lo, float hi, float def, const String& unit, float centre = 0)
    {
        NormalisableRange<float> r (lo, hi);
        if (centre > 0) r.setSkewForCentre (centre);
        layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, r, def,
            AudioParameterFloatAttributes().withLabel (unit.trim())
              .withStringFromValueFunction ([unit, hi] (float v, int) { return String (v, hi <= 12 ? 2 : 0) + unit; })
              .withValueFromStringFunction ([] (const String& s) { return s.getFloatValue(); })));
    };
    auto addB = [&] (const String& id, const String& name, bool def)
    { layout.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def)); };

    for (auto& d : globals)
    {
        const String id (d.id);
        const float centre = id == "dlTime" ? 350.f : id == "ecFilter" ? 3000.f : id == "rvTime" ? 2.5f : 0.f;
        addF (id, u (d.name), d.min, d.max, d.def, u (d.unit), centre);
    }
    addB ("dlSync", "Delay Sync BPM", false);
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "dlDiv", 1 }, "Delay Division",
        StringArray { "1/4", "1/8", "1/8 punteada", "1/8 tresillo", "1/16", "1/2" }, 1));
    addB ("reverse", u ("Inversión temporal (capas 2-4)"), false);
    addB ("bypass", "Bypass", false);
    addB ("mono", "Comprobar mono", false);
    StringArray modes; for (auto* m : modeNames) modes.add (u (m));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "mode", 1 }, "Modo", modes, 2));

    for (int b = 0; b < numBands; ++b)
    {
        const String n (u (bandNames[b]));
        addB (bandId (b, "On"), n + " activa", true);
        addF (bandId (b, "Freq"), n + " frecuencia", 20, 20000, bandFreq[b], " Hz", 632);
        addF (bandId (b, "Gain"), n + " ganancia", -18, 18, 0, " dB");
        addF (bandId (b, "Q"), n + " Q", 0.2f, 8, 0.8f, "", 1.2f);
    }
    const float lo[8] = {0,0,0,-100,500,0,0,0}, hi[8] = {1,100,250,100,20000,100,100,1};
    for (int l = 0; l < numLayers; ++l)
        for (int k = 0; k < 8; ++k)
        {
            const String name = "Capa " + String (l + 1) + " " + layerKeys[k];
            if (k == 0 || k == 7) addB (layerId (l, k), name, layerDef[l][k] > 0.5f);
            else addF (layerId (l, k), name, lo[k], hi[k], layerDef[l][k], k == 2 ? " ms" : k == 4 ? " Hz" : "", k == 4 ? 4000.f : 0.f);
        }
    return layout;
}
}
