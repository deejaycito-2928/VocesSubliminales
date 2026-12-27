#include "Presets.h"

namespace vs
{
const std::vector<Factory>& factoryPresets()
{
    // Las descripciones hablan del SONIDO; el plugin no produce efectos médicos ni psicológicos garantizados.
    static const std::vector<Factory> list = {
    //  nombre, categoría, descripción, modo, eq,  vol int dep spa tex cla  rv dl ec ch fl  rvT size dlT  dens integ
    {"Arquetipo Riddick","Arquetipo","Voz grave, seca y cercana con sombra oscura.",6,4, 100,75,65,35,30,75, 30,15,20,10,15, 1.8f,45,240, 70,75},
    {"Colapsar la Realidad","Multidimensional","Capas móviles, flanger y colas largas.",8,3, 100,90,85,95,85,70, 65,45,40,45,45, 6,85,520, 75,65},
    {"Atraer Abundancia","Afirmación","Textura cálida y abierta con eco suave.",0,2, 100,70,55,70,55,85, 45,30,30,30,0, 3,65,375, 55,65},
    {"Carisma Total","Afirmación","Voz presente y brillante con anchura moderada.",7,1, 100,55,35,55,30,95, 25,15,10,25,0, 1.4f,40,180, 45,55},
    {"Confianza Absoluta","Afirmación","Voz firme, densa y centrada.",6,2, 100,65,40,30,20,92, 22,10,15,10,0, 1.2f,35,160, 70,80},
    {"Éxito Inquebrantable","Afirmación","Presencia alta con capas apretadas.",4,1, 100,75,50,50,35,90, 30,20,20,15,0, 1.8f,50,250, 70,75},
    {"Poder Interior","Afirmación","Cuerpo en graves y profundidad contenida.",1,2, 100,70,75,45,40,82, 45,20,25,15,0, 2.8f,60,300, 60,70},
    {"Mente Maestra","Enfoque","Claridad con un halo discreto.",4,1, 100,60,40,55,35,93, 25,25,10,20,0, 1.6f,45,333, 50,60},
    {"Salud Perfecta","Ambiente","Sonido suave y luminoso.",0,3, 100,55,50,65,60,86, 45,20,15,30,0, 3.2f,65,410, 45,70},
    {"Amor Propio","Ambiente","Cálido, íntimo y envolvente.",2,2, 100,55,45,55,55,90, 40,15,15,35,0, 2.4f,55,290, 45,75},
    {"Atracción Magnética","Ambiente","Movimiento estéreo ondulante.",0,0, 100,70,55,80,65,82, 45,35,20,50,20, 3,65,450, 55,60},
    {"Dinero Infinito","Afirmación","Ecos repetidos y amplios.",3,3, 100,70,60,80,55,82, 50,45,50,25,0, 4,70,375, 55,60},
    {"Sueño Profundo","Relajación","Agudos atenuados y colas lentas.",1,4, 80,50,90,65,70,60, 70,25,20,25,0, 6.5f,80,600, 40,85},
    {"Enfoque Extremo","Enfoque","Casi seco, definido y centrado.",7,1, 100,40,15,20,10,100, 10,8,5,8,0, 0.8f,25,125, 35,45},
    {"Memoria Perfecta","Enfoque","Repeticiones rítmicas claras.",4,1, 100,65,30,45,20,95, 18,30,35,10,0, 1.2f,35,500, 50,55},
    {"Juventud Eterna","Ambiente","Brillo aireado y chorus ligero.",7,3, 100,55,45,75,55,88, 40,20,15,55,0, 2.6f,55,280, 45,55},
    {"Energía Vital","Energía","Brillante, ancho y con pulso.",5,1, 100,80,35,70,35,88, 28,35,30,35,20, 1.5f,40,214, 70,55},
    {"Fuerza Interior","Energía","Capas densas y graves firmes.",6,2, 100,85,55,45,30,85, 30,15,20,10,0, 1.8f,50,200, 85,85},
    {"Vida Plena","Ambiente","Equilibrado y espacioso.",2,0, 100,65,55,65,55,85, 45,25,25,30,0, 3,65,350, 55,65},
    {"Deejaycito Supreme","Multidimensional","Voces subliminales con alta integración, diseño avanzado y máxima calidad.",2,6, 100,85,90,75,80,85, 70,60,50,40,30, 3.5f,70,420, 70,80},
    {"Voz Flotante","Textura","Voz suspendida con modulación lenta.",0,3, 100,65,55,70,75,82, 50,25,15,40,0, 3.5f,70,390, 50,65},
    {"Voz Densa","Textura","Capas compactas y cercanas.",6,2, 100,90,30,35,25,85, 20,10,10,15,0, 1,30,150, 95,90},
    {"Voz Cristalina","Textura","Máxima definición y brillo.",7,3, 100,45,25,60,20,98, 20,12,8,20,0, 1.2f,35,200, 35,45},
    {"Textura Etérea","Textura","Microvariaciones de tono y halo suave.",2,3, 100,65,55,70,95,80, 55,20,15,45,0, 3.8f,70,410, 50,70},
    {"Profundidad Total","Espacio","Voz lejana con reflexiones.",1,4, 100,70,100,55,50,75, 70,30,25,15,0, 4.5f,80,480, 55,75},
    {"Espacio Infinito","Espacio","Colas muy largas y delay a reverb.",3,0, 100,60,80,90,65,78, 75,45,30,25,0, 8,95,650, 45,60},
    {"Inmersión Total","Espacio","Envolvente amplio y profundo.",8,0, 100,80,80,100,75,76, 65,35,35,40,10, 5,80,460, 70,75},
    {"Multicapa Integrada","Multicapa","Cuatro capas fundidas en una textura.",5,0, 100,90,45,65,40,86, 35,15,15,20,0, 2,55,230, 80,95},
    {"Voz Ambiental","Ambiente","Fondo atmosférico.",8,2, 100,60,70,80,80,65, 65,30,20,30,0, 5.5f,75,540, 45,75},
    {"Voz Oscura","Carácter","Filtrada y sombría.",1,4, 100,75,70,45,45,72, 45,25,25,20,20, 3,60,330, 65,75},
    {"Voz Suave","Carácter","Delicada y sin aristas.",2,2, 90,45,35,45,45,90, 30,10,8,25,0, 2,50,260, 35,75},
    {"Voz Envolvente","Carácter","Ancha y cercana.",0,0, 100,75,55,95,55,84, 45,25,20,50,0, 2.8f,65,340, 60,70},
    {"Voz Hiperespacial","Carácter","Flanger amplio y rastros largos.",8,3, 100,80,75,100,70,72, 60,55,40,45,70, 6,90,700, 65,55},
    {"Voz de Alta Claridad","Claridad","La voz original manda.",7,1, 100,30,15,35,10,100, 12,8,5,10,0, 1,30,150, 25,40},
    {"Voz de Baja Presencia","Claridad","Mezcla atenuada y discreta para fondos.",4,4, 45,50,60,50,50,45, 45,20,15,20,0, 3,60,350, 50,80},
    {"Voz Subliminal Experimental","Subliminal","Modulación y capas poco convencionales.",8,5, 100,95,65,85,80,60, 50,50,45,50,65, 4,70,610, 85,60},
    {"Voz Subliminal Multicapa","Subliminal","Capas secundarias abundantes.",5,0, 100,100,50,70,45,80, 35,20,20,25,0, 2.2f,55,270, 90,75},
    {"Voz Subliminal Ultra Integrada","Subliminal","Máxima cohesión entre capas.",4,2, 100,90,55,55,50,82, 40,15,15,20,0, 2.4f,55,250, 80,100},
    {"Voz Subliminal Profesional","Subliminal","Equilibrio entre textura e inteligibilidad.",4,1, 100,70,45,60,40,90, 32,18,15,20,0, 2,50,300, 65,75}
    };
    return list;
}

void setParam (juce::AudioProcessorValueTreeState& s, const juce::String& id, float value)
{
    if (auto* p = s.getParameter (id))
    {
        p->beginChangeGesture();
        p->setValueNotifyingHost (p->convertTo0to1 (value));
        p->endChangeGesture();
    }
}

void applyEqPreset (juce::AudioProcessorValueTreeState& s, int i)
{
    static const float g[numEqPresets][numBands] = {
        {0,0,0,0,0,0,0}, {-4,-2,-2,0,2,3,1.5f}, {1,3,1.5f,0,-1,-1.5f,-2}, {-3,-1,0,0,1,2,5},
        {2,3,1,-1,-3,-5,-8}, {-14,-9,-1,3,3,-2,-10}, {0,1,4,1.5f,2,0.5f,-2}};
    for (int b = 0; b < numBands; ++b)
    {
        setParam (s, bandId (b, "On"), 1);
        setParam (s, bandId (b, "Freq"), bandFreq[b]);
        setParam (s, bandId (b, "Gain"), g[juce::jlimit (0, numEqPresets - 1, i)][b]);
        setParam (s, bandId (b, "Q"), 0.8f);
    }
}

// Al pulsar un modo también se ajusta su configuración de capas.
void applyModeDefaults (juce::AudioProcessorValueTreeState& s, int mode)
{
    //                        delay2 delay3 delay4 filt2  filt4  mod  rev4
    static const float t[numModes][7] = {
        {22,37,70,9000,4500,40,80}, {35,60,110,5000,2500,25,90}, {18,31,55,9000,3500,50,80},
        {45,80,160,10000,6000,30,100}, {14,27,48,6500,3000,20,60}, {19,41,73,9000,5000,35,65},
        {9,15,28,6000,3000,15,35}, {12,24,40,16000,9000,10,45}, {28,57,135,7000,4000,70,95}};
    const auto* v = t[juce::jlimit (0, numModes - 1, mode)];
    setParam (s, "mode", (float) mode);
    for (int l = 1; l < numLayers; ++l)
    {
        setParam (s, layerId (l, 2), v[l - 1]);
        setParam (s, layerId (l, 6), v[5] * (0.5f + 0.25f * (float) (l - 1)));
    }
    setParam (s, layerId (1, 4), v[3]);
    setParam (s, layerId (3, 4), v[4]);
    setParam (s, layerId (3, 5), v[6]);
}

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s) : state (s) {}

juce::File PresetManager::folder()
{
    auto f = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
               .getChildFile ("Deejaycito").getChildFile ("VocesSubliminales");
    f.createDirectory();
    return f;
}
juce::File PresetManager::fileFor (const juce::String& n) const
{ return folder().getChildFile (juce::File::createLegalFileName (n) + ".vspreset"); }

const Factory* PresetManager::factory (const juce::String& n) const
{
    for (auto& f : factoryPresets()) if (u (f.name) == n) return &f;
    return nullptr;
}
bool PresetManager::isFactory (const juce::String& n) const { return factory (n) != nullptr; }

juce::StringArray PresetManager::names() const
{
    juce::StringArray out, user;
    for (auto& f : factoryPresets()) out.add (u (f.name));
    for (auto& f : folder().findChildFiles (juce::File::findFiles, false, "*.vspreset"))
        user.add (f.getFileNameWithoutExtension());
    user.sortNatural();
    out.addArray (user);
    return out;
}

juce::String PresetManager::current() const { return state.state.getProperty ("preset", "Deejaycito Supreme").toString(); }

void PresetManager::resetAll()
{
    for (auto* p : state.processor.getParameters())
    {
        auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p);
        if (rp != nullptr && rp->paramID != "bypass" && rp->paramID != "mono")
            p->setValueNotifyingHost (p->getDefaultValue());
    }
}

bool PresetManager::load (const juce::String& n)
{
    if (auto* f = factory (n))
    {
        resetAll();
        applyModeDefaults (state, f->mode);
        applyEqPreset (state, f->eq);
        const std::pair<const char*, float> values[] = {
            {"volume", f->vol}, {"intensity", f->inten}, {"depth", f->depth}, {"space", f->space}, {"texture", f->texture},
            {"clarity", f->clarity}, {"reverb", f->reverb}, {"delay", f->delay}, {"echo", f->echo}, {"chorus", f->chorus},
            {"flanger", f->flanger}, {"rvTime", f->rvTime}, {"rvSize", f->rvSize}, {"dlTime", f->dlTime},
            {"density", f->density}, {"integration", f->integ}};
        for (auto& v : values) setParam (state, v.first, v.second);
    }
    else
    {
        auto xml = juce::parseXML (fileFor (n));
        if (xml == nullptr || ! xml->hasTagName (state.state.getType())) return false;
        state.replaceState (juce::ValueTree::fromXml (*xml));
    }
    state.state.setProperty ("preset", n, nullptr);
    return true;
}

bool PresetManager::save (const juce::String& raw)
{
    const auto n = juce::File::createLegalFileName (raw.trim());
    if (n.isEmpty() || isFactory (n)) return false;
    state.state.setProperty ("preset", n, nullptr);
    auto xml = state.copyState().createXml();
    return xml != nullptr && xml->writeTo (fileFor (n));
}
bool PresetManager::rename (const juce::String& from, const juce::String& raw)
{
    const auto to = juce::File::createLegalFileName (raw.trim());
    if (to.isEmpty() || isFactory (from) || isFactory (to) || fileFor (to).existsAsFile()) return false;
    if (! fileFor (from).moveFileTo (fileFor (to))) return false;
    if (current() == from) state.state.setProperty ("preset", to, nullptr);
    return true;
}
bool PresetManager::remove (const juce::String& n)
{
    if (isFactory (n) || ! fileFor (n).deleteFile()) return false;
    if (current() == n) load ("Deejaycito Supreme");
    return true;
}
bool PresetManager::exportTo (const juce::File& file) const
{
    auto xml = state.copyState().createXml();
    return xml != nullptr && xml->writeTo (file);
}
bool PresetManager::importFrom (const juce::File& file)
{
    auto xml = juce::parseXML (file);
    if (xml == nullptr || ! xml->hasTagName (state.state.getType())) return false;
    auto n = file.getFileNameWithoutExtension();
    if (isFactory (n)) n << " (importado)";
    state.replaceState (juce::ValueTree::fromXml (*xml));
    return save (n);
}
bool PresetManager::isFavourite (const juce::String& n) const
{ return juce::StringArray::fromLines (folder().getChildFile ("favoritos.txt").loadFileAsString()).contains (n); }
void PresetManager::toggleFavourite (const juce::String& n)
{
    auto file = folder().getChildFile ("favoritos.txt");
    auto a = juce::StringArray::fromLines (file.loadFileAsString());
    a.removeEmptyStrings();
    if (a.contains (n)) a.removeString (n); else a.add (n);
    file.replaceWithText (a.joinIntoString ("\n"));
}
}
