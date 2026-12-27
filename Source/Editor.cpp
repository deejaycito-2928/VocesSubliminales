#include "Editor.h"
#include <BinaryData.h>

using namespace ui;
namespace
{
const R eqArea (1246, 488, 263, 130);
const char* mainIds[6] = {"volume", "intensity", "depth", "space", "texture", "clarity"};
const char* mainNames[6] = {"Volumen\nGeneral", "Intensidad\nSubliminal", "Profundidad", "Espacialidad", "Textura\nEtérea", "Claridad\nVocal"};
const R mainBox[6] = {{298,443,157,216}, {462,443,152,216}, {621,443,151,216}, {779,443,147,216}, {933,443,143,216}, {1083,443,139,216}};
const char* fxIds[6] = {"reverb", "delay", "echo", "chorus", "flanger", "balance"};
const char* fxNames[6] = {"Reverb", "Delay", "Eco", "Chorus", "Flanger", "Balance"};
// orden visual de los modos (columna izquierda, columna derecha)
const int modeSlot[9] = {0, 1, 2, 3, 8, 4, 5, 6, 7};
juce::Point<float> modePos (int slot)
{ return slot == 8 ? juce::Point<float> (1257, 821) : juce::Point<float> (slot < 4 ? 1257.f : 1409.f, 714.f + 29.3f * (float) (slot % 4)); }
}

// ---------------- Panel de ajustes avanzados ----------------
class MainView::Advanced : public juce::Component
{
public:
    Advanced (juce::AudioProcessorValueTreeState& s) : state (s)
    {
        const char* titles[] = {"Reverb", "Delay", "Eco", "Chorus", "Flanger", "Capas", "Integración", "Ecualizador"};
        for (int i = 0; i < 8; ++i)
        {
            auto* b = tabs.add (new juce::TextButton (u (titles[i])));
            b->onClick = [this, i] { show (i); };
            addAndMakeVisible (b);
        }
        close.setButtonText ("Cerrar");
        close.onClick = [this] { setVisible (false); };
        addAndMakeVisible (close);
    }
    void show (int t)
    {
        tab = t;
        sAtt.clear(); bAtt.clear(); cAtt.clear(); items.clear(); names.clear();
        for (int i = 0; i < tabs.size(); ++i) tabs[i]->setToggleState (i == t, juce::dontSendNotification);
        juce::StringArray ids; int cols = 6;
        switch (t)
        {
            case 0: ids = {"reverb","rvTime","rvSize","rvPre","rvDiff","rvDamp"}; break;
            case 1: ids = {"delay","dlTime","dlFb","dlSpread","dlSync","dlDiv"}; break;
            case 2: ids = {"echo","ecReps","ecTime","ecFb","ecFilter","ecSpace"}; break;
            case 3: ids = {"chorus","chRate","chDepth","chWidth"}; break;
            case 4: ids = {"flanger","flRate","flDepth","flFb"}; break;
            case 5: cols = 8; for (int l = 0; l < 4; ++l) for (int k = 0; k < 8; ++k) ids.add (vs::layerId (l, k)); break;
            case 6: ids = {"density","integration","presence","comp","reverse","revLen"}; break;
            default: cols = 7;
                for (auto* k : {"On", "Freq", "Gain", "Q"}) for (int b = 0; b < 7; ++b) ids.add (vs::bandId (b, k));
                break;
        }
        const int rows = (ids.size() + cols - 1) / cols;
        const int cw = (getWidth() - 20) / cols, ch = juce::jmin (150, (getHeight() - 60) / rows);
        for (int i = 0; i < ids.size(); ++i)
        {
            auto* p = state.getParameter (ids[i]);
            const juce::Rectangle<int> cell (10 + cw * (i % cols), 52 + ch * (i / cols), cw, ch);
            const auto name = p->getName (64);
            if (dynamic_cast<juce::AudioParameterBool*> (p) != nullptr)
            {
                auto* b = new juce::ToggleButton (name); items.add (b); addAndMakeVisible (b);
                b->setBounds (cell.withSizeKeepingCentre (cw - 8, 40));
                bAtt.add (new juce::AudioProcessorValueTreeState::ButtonAttachment (state, ids[i], *b));
            }
            else if (auto* choice = dynamic_cast<juce::AudioParameterChoice*> (p))
            {
                auto* c = new juce::ComboBox(); c->addItemList (choice->choices, 1); items.add (c); addAndMakeVisible (c);
                c->setBounds (cell.withSizeKeepingCentre (cw - 20, 32));
                cAtt.add (new juce::AudioProcessorValueTreeState::ComboBoxAttachment (state, ids[i], *c));
            }
            else
            {
                auto* sl = new juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow);
                sl->getProperties().set ("style", "small"); sl->getProperties().set ("blue", (i % 2) == 1);
                sl->setTextBoxStyle (juce::Slider::TextBoxBelow, false, juce::jmin (100, cw - 8), 16);
                sl->setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
                items.add (sl); addAndMakeVisible (sl);
                sl->setBounds (cell.withTrimmedTop (16).reduced (2, 0));
                sl->setTooltip (name);
                sAtt.add (new juce::AudioProcessorValueTreeState::SliderAttachment (state, ids[i], *sl));
                sl->setDoubleClickReturnValue (true, p->getNormalisableRange().convertFrom0to1 (p->getDefaultValue()));
                names.push_back ({ name, cell.withHeight (16) });
            }
        }
        setVisible (true); toFront (false); repaint();
    }
    void paint (juce::Graphics& g) override
    {
        box (g, getLocalBounds().toFloat().reduced (2), 12, cyan);
        for (auto& n : names) label (g, n.first, n.second.toFloat(), tab == 5 ? 13.f : 14.f);
    }
    void resized() override
    {
        for (int i = 0; i < tabs.size(); ++i) tabs[i]->setBounds (12 + i * 128, 10, 124, 32);
        close.setBounds (getWidth() - 112, 10, 100, 32);
    }
private:
    juce::AudioProcessorValueTreeState& state;
    juce::OwnedArray<juce::TextButton> tabs; juce::TextButton close;
    juce::OwnedArray<juce::Component> items;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sAtt;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> bAtt;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ComboBoxAttachment> cAtt;
    std::vector<std::pair<juce::String, juce::Rectangle<int>>> names;
    int tab = 0;
};

// ---------------- Vista principal ----------------
MainView::MainView (VocesProcessor& p) : proc (p)
{
    setSize (1536, 1024);
    hero = juce::ImageCache::getFromMemory (BinaryData::hero_png, BinaryData::hero_pngSize);
    logo = juce::ImageCache::getFromMemory (BinaryData::logo_png, BinaryData::logo_pngSize);

    search.setTextToShowWhenEmpty (u ("\xf0\x9f\x94\x8d  Buscar preset..."), juce::Colours::grey);
    search.setFont (font (18)); search.setJustification (juce::Justification::centredLeft);
    search.onTextChange = [this] { refreshList(); };
    search.setBounds (27, 106, 244, 42); addAndMakeVisible (search);
    list.setModel (this); list.setRowHeight (30); list.setBounds (22, 156, 254, 610); addAndMakeVisible (list);

    auto button = [this] (juce::TextButton& b, juce::Rectangle<int> r, const char* tip, std::function<void()> f)
    { b.setBounds (r); b.setTooltip (u (tip)); b.onClick = std::move (f); addAndMakeVisible (b); };
    combo.setBounds (390, 9, 340, 34); addAndMakeVisible (combo);
    combo.onChange = [this] { if (combo.getSelectedId() > 0) loadPreset (combo.getText()); };
    button (bSave,  {740, 9, 100, 34}, "Guardar preset de usuario", [this] { savePreset(); });
    button (bLoad,  {846, 9, 100, 34}, "Importar un archivo .vspreset", [this] { loadFile(); });
    button (bReset, {952, 9, 100, 34}, "Recargar el preset actual", [this] { loadPreset (proc.presets.current()); });
    button (bSave2, {26, 781, 121, 36}, "Guardar preset de usuario", [this] { savePreset(); });
    button (bDelete, {160, 781, 106, 36}, "Eliminar preset de usuario", [this]
    { if (proc.presets.remove (proc.presets.current())) refreshList(); });
    bSmall.setButtonText (u ("\xe2\x80\x94")); bBig.setButtonText (u ("\xe2\x96\xa1"));
    button (bSmall, {1356, 9, 46, 34}, "Ventana compacta", [this] { if (onResizeRequest) onResizeRequest (0.6f); });
    button (bBig,   {1422, 9, 46, 34}, "Ventana grande", [this] { if (onResizeRequest) onResizeRequest (0.9f); });

    const char* foot[] = {"Capas de voz", "Efectos avanzados", "Integración vocal", "Ecualizador", "Exportar preset"};
    for (int i = 0; i < 5; ++i)
    {
        auto* b = footer.add (new juce::TextButton (u (foot[i])));
        b->setBounds (298 + i * 190, 984, 180, 32); addAndMakeVisible (b);
        b->onClick = [this, i] { const int tabs[4] = {5, 0, 6, 7}; if (i < 4) showTab (tabs[i]); else exportFile(); };
    }

    for (int i = 0; i < 12; ++i)
    {
        const bool big = i < 6; const int j = i % 6;
        const char* id = big ? mainIds[j] : fxIds[j];
        auto* s = knobs.add (new juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox));
        s->getProperties().set ("style", big ? "big" : "small");
        s->getProperties().set ("blue", big ? j % 2 == 1 : (j >= 1 && j <= 4 && j != 2));
        const float cx = mainBox[j].getCentreX();
        s->setBounds (big ? juce::Rectangle<int> ((int) cx - 70, 513, 140, 140) : juce::Rectangle<int> ((int) cx - 48, 710, 96, 96));
        addAndMakeVisible (s);
        knobAtt.add (new juce::AudioProcessorValueTreeState::SliderAttachment (proc.state, id, *s));
        auto* par = proc.state.getParameter (id);
        s->setDoubleClickReturnValue (true, par->getNormalisableRange().convertFrom0to1 (par->getDefaultValue()));
    }

    auto linear = [this] (juce::Slider& s, juce::Rectangle<int> r, const char* id, auto& att)
    {
        s.setSliderStyle (juce::Slider::LinearHorizontal); s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        s.setColour (juce::Slider::trackColourId, violet); s.setColour (juce::Slider::thumbColourId, pink);
        s.setBounds (r); addAndMakeVisible (s);
        att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.state, id, s);
    };
    linear (outSlider, {1102, 912, 172, 26}, "outGain", outAtt);
    linear (mixSlider, {1102, 942, 172, 22}, "mix", mixAtt);
    outSlider.setTooltip ("Nivel de salida (dB)"); mixSlider.setTooltip (u ("Mezcla original / procesada"));
    outSlider.setDoubleClickReturnValue (true, 0.0); mixSlider.setDoubleClickReturnValue (true, 100.0);

    advanced = std::make_unique<Advanced> (proc.state);
    addChildComponent (*advanced);
    advanced->setBounds (291, 432, 1238, 408);

    refreshList();
    startTimerHz (30);
}
MainView::~MainView() { list.setModel (nullptr); }

void MainView::showTab (int t) { advanced->show (t); }

void MainView::refreshList()
{
    const auto q = search.getText().trim();
    visibleNames.clear();
    combo.clear (juce::dontSendNotification);
    const auto all = proc.presets.names();
    for (int i = 0; i < all.size(); ++i)
    {
        auto* f = proc.presets.factory (all[i]);
        const auto cat = f != nullptr ? u (f->category) : juce::String ("Usuario");
        if (q.isEmpty() || all[i].containsIgnoreCase (q) || cat.containsIgnoreCase (q)) visibleNames.add (all[i]);
        combo.addItem (all[i], i + 1);
    }
    combo.setText (proc.presets.current(), juce::dontSendNotification);
    list.updateContent(); list.repaint();
}
void MainView::paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool)
{
    if (! juce::isPositiveAndBelow (row, visibleNames.size())) return;
    const auto n = visibleNames[row];
    if (n == proc.presets.current())
    {
        g.setGradientFill (juce::ColourGradient (Colour (0xff6b22e8), 0, 0, Colour (0xff3a1b9e), (float) w, 0, false));
        g.fillRoundedRectangle (1, 1, (float) w - 8, (float) h - 2, 5);
    }
    juce::Path star; star.addStar ({ 18, h * 0.5f }, 5, 4.f, 9.f);
    g.setColour (gold);
    if (proc.presets.isFavourite (n)) g.fillPath (star); else g.strokePath (star, juce::PathStrokeType (1.3f));
    label (g, n, R (38, 0, (float) w - 46, (float) h), 18.f, text, juce::Justification::centredLeft);
}
void MainView::listBoxItemClicked (int row, const juce::MouseEvent& e)
{
    if (! juce::isPositiveAndBelow (row, visibleNames.size())) return;
    const auto n = visibleNames[row];
    if (e.mods.isPopupMenu())
    {
        juce::PopupMenu m;
        const bool user = ! proc.presets.isFactory (n);
        m.addItem (1, "Renombrar", user); m.addItem (2, "Eliminar", user); m.addItem (3, "Cargar y exportar...");
        juce::Component::SafePointer<MainView> safe (this);
        m.showMenuAsync ({}, [safe, n] (int r)
        {
            if (safe == nullptr) return;
            if (r == 1) safe->askName ("Renombrar preset", n, [safe, n] (juce::String to)
                        { if (safe != nullptr && safe->proc.presets.rename (n, to)) safe->refreshList(); });
            if (r == 2 && safe->proc.presets.remove (n)) safe->refreshList();
            if (r == 3) { safe->loadPreset (n); safe->exportFile(); }
        });
    }
    else if (e.x < 32) { proc.presets.toggleFavourite (n); list.repaint(); }
    else loadPreset (n);
}
void MainView::loadPreset (const juce::String& n)
{
    if (proc.presets.load (n)) { combo.setText (n, juce::dontSendNotification); list.repaint(); repaint(); }
}
void MainView::askName (const juce::String& title, const juce::String& initial, std::function<void (juce::String)> done)
{
    auto* w = new juce::AlertWindow (title, "Nombre del preset:", juce::MessageBoxIconType::NoIcon, this);
    w->addTextEditor ("n", initial);
    w->addButton ("Aceptar", 1, juce::KeyPress (juce::KeyPress::returnKey));
    w->addButton ("Cancelar", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    w->enterModalState (true, juce::ModalCallbackFunction::create ([w, done] (int r)
    { if (r == 1) done (w->getTextEditorContents ("n")); }), true);
}
void MainView::savePreset()
{
    auto n = proc.presets.current();
    if (proc.presets.isFactory (n)) n << " (mio)";
    juce::Component::SafePointer<MainView> safe (this);
    askName ("Guardar preset", n, [safe] (juce::String name)
    { if (safe != nullptr && safe->proc.presets.save (name)) safe->refreshList(); });
}
void MainView::loadFile()
{
    chooser = std::make_unique<juce::FileChooser> ("Cargar preset", vs::PresetManager::folder(), "*.vspreset");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& c)
        { const auto f = c.getResult(); if (f.existsAsFile() && proc.presets.importFrom (f)) refreshList(); });
}
void MainView::exportFile()
{
    chooser = std::make_unique<juce::FileChooser> ("Exportar preset",
        juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile (proc.presets.current() + ".vspreset"), "*.vspreset");
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting,
        [this] (const juce::FileChooser& c)
        { const auto f = c.getResult(); if (f != juce::File()) proc.presets.exportTo (f.withFileExtension ("vspreset")); });
}

// ---------------- Ecualizador ----------------
float MainView::eqX (float f) const { return eqArea.getX() + eqArea.getWidth() * std::log10 (f / 20.f) / 3.f; }
float MainView::eqY (float db) const { return eqArea.getCentreY() - db / 18.f * eqArea.getHeight() * 0.45f; }
int MainView::eqPointAt (juce::Point<float> p) const
{
    int best = -1; float dist = 14.f;
    for (int b = 0; b < 7; ++b)
    {
        const float d = p.getDistanceFrom ({ eqX (get (vs::bandId (b, "Freq"))), eqY (get (vs::bandId (b, "Gain"))) });
        if (d < dist) { dist = d; best = b; }
    }
    return best;
}
void MainView::eqMenu()
{
    juce::PopupMenu m;
    for (int i = 0; i < vs::numEqPresets; ++i) m.addItem (i + 1, u (vs::eqPresetNames[i]));
    juce::Component::SafePointer<MainView> safe (this);
    m.showMenuAsync ({}, [safe] (int r) { if (safe != nullptr && r > 0) vs::applyEqPreset (safe->proc.state, r - 1); });
}

void MainView::mouseDown (const juce::MouseEvent& e)
{
    const auto p = e.position;
    if (eqArea.expanded (8).contains (p))
    {
        if (e.mods.isPopupMenu()) { eqMenu(); return; }
        dragBand = eqPointAt (p);
        if (dragBand >= 0)
            for (auto* k : {"Freq", "Gain"}) proc.state.getParameter (vs::bandId (dragBand, k))->beginChangeGesture();
        return;
    }
    if (R (1240, 450, 280, 34).contains (p)) { showTab (7); return; }
    for (int i = 0; i < 9; ++i)
        if (R (138, 26).withPosition (modePos (modeSlot[i]).translated (-13, -13)).contains (p))
        { vs::applyModeDefaults (proc.state, i); return; }
    for (int i = 0; i < 5; ++i)
        if (R (mainBox[i].getX(), 672, mainBox[i].getWidth(), 36).contains (p)) { showTab (i); return; }
    if (R (245, 66, 36, 34).contains (p)) { search.setText ({}); return; }                 // X: limpiar búsqueda
    if (p.getDistanceFrom ({ 59, 915 }) < 42) { vs::setParam (proc.state, "bypass", 0); return; }  // Play: procesar
    if (R (119, 883, 58, 68).contains (p))    { vs::setParam (proc.state, "bypass", 1); return; }  // Stop: bypass
    if (R (1366, 875, 48, 82).contains (p))   { vs::setParam (proc.state, "mono", get ("mono") > .5f ? 0.f : 1.f); return; }
}
void MainView::mouseDrag (const juce::MouseEvent& e)
{
    if (dragBand < 0) return;
    const float f = 20.f * std::pow (1000.f, juce::jlimit (0.f, 1.f, (e.position.x - eqArea.getX()) / eqArea.getWidth()));
    const float db = juce::jlimit (-18.f, 18.f, (eqArea.getCentreY() - e.position.y) / (eqArea.getHeight() * 0.45f) * 18.f);
    for (auto v : { std::make_pair ("Freq", f), std::make_pair ("Gain", db) })
    {
        auto* par = proc.state.getParameter (vs::bandId (dragBand, v.first));
        par->setValueNotifyingHost (par->convertTo0to1 (v.second));
    }
}
void MainView::mouseUp (const juce::MouseEvent&)
{
    if (dragBand >= 0)
        for (auto* k : {"Freq", "Gain"}) proc.state.getParameter (vs::bandId (dragBand, k))->endChangeGesture();
    dragBand = -1;
}
void MainView::mouseDoubleClick (const juce::MouseEvent& e)
{
    const int b = eqPointAt (e.position);
    if (b >= 0) vs::setParam (proc.state, vs::bandId (b, "On"), get (vs::bandId (b, "On")) > .5f ? 0.f : 1.f);
}
void MainView::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    const int b = eqPointAt (e.position);
    if (b >= 0) vs::setParam (proc.state, vs::bandId (b, "Q"), juce::jlimit (0.2f, 8.f, get (vs::bandId (b, "Q")) * (w.deltaY > 0 ? 1.15f : 0.87f)));
}

// ---------------- Animación ----------------
void MainView::tick()
{
    auto feed = [this] (Scope& s, float* hist)
    {
        for (;;)
        {
            const int n = s.pull (pull, 2048);
            if (n == 0) break;
            std::memmove (hist, hist + n, sizeof (float) * (size_t) (2048 - n));
            std::memcpy (hist + 2048 - n, pull, sizeof (float) * (size_t) n);
        }
    };
    feed (proc.inScope, inHist); feed (proc.outScope, outHist);
    const float v[4] = { proc.inL, proc.inR, proc.outL, proc.outR };
    for (int i = 0; i < 4; ++i) meter[i] = juce::jmax (v[i], meter[i] * 0.88f);
    // si el host deja de llamar al audio, los niveles caen solos
    for (auto* a : { &proc.inL, &proc.inR, &proc.outL, &proc.outR }) a->store (a->load() * 0.8f);
    level += 0.25f * (juce::jmin (1.f, meter[0] + meter[1]) - level);
    for (auto& x : inHist) if (level < 0.001f) x *= 0.8f;

    std::fill (std::begin (fftData), std::end (fftData), 0.f);
    std::copy (std::begin (outHist), std::end (outHist), fftData);
    window.multiplyWithWindowingTable (fftData, 2048);
    fft.performFrequencyOnlyForwardTransform (fftData);
    const double sr = proc.sampleRateUi;
    for (int i = 0; i < 36; ++i)
    {
        const double f0 = 40.0 * std::pow (400.0, i / 36.0), f1 = 40.0 * std::pow (400.0, (i + 1) / 36.0);
        const int a = juce::jlimit (1, 1023, (int) (f0 * 2048 / sr)), b = juce::jlimit (a + 1, 1024, (int) (f1 * 2048 / sr) + 1);
        float m = 0; for (int k = a; k < b; ++k) m = juce::jmax (m, fftData[k]);
        const float val = juce::jlimit (0.f, 1.f, (juce::Decibels::gainToDecibels (m / 512.f) + 70.f) / 70.f);
        spec[i] = juce::jmax (val, spec[i] * 0.85f);
        outHist[0] *= 0.999f;
    }
    if (proc.clipCount != lastClip) { lastClip = proc.clipCount; clipHold = 45; } else if (clipHold > 0) --clipHold;
    phase += 0.04f + level * 0.12f;
    if (shownPreset != proc.presets.current())
    { shownPreset = proc.presets.current(); combo.setText (shownPreset, juce::dontSendNotification); list.repaint(); }
    repaint();
}

// ---------------- Dibujo ----------------
void MainView::paint (juce::Graphics& g)
{
    g.fillAll (bg);
    box (g, {3, 3, 1530, 44}, 8);
    box (g, {12, 13, 56, 28}, 6, pink); label (g, "VST3", {12, 13, 56, 28}, 18, text, juce::Justification::centred, true);
    label (g, "Voces Subliminales", {86, 10, 220, 34}, 21, text, juce::Justification::centredLeft);
    label (g, "Preset", {315, 10, 68, 34}, 15, cyan, juce::Justification::centredRight);
    label (g, u ("\xe2\x97\x8f ") + proc.presets.current(), {1062, 10, 284, 34}, 16, gold, juce::Justification::centredLeft);

    box (g, {14, 60, 274, 770}, 12);
    label (g, "Presets", {31, 66, 150, 34}, 23, text, juce::Justification::centredLeft, true);
    label (g, u ("\xe2\x9c\x95"), {240, 66, 32, 34}, 24, text, juce::Justification::centred, true);

    // ---- panel central reactivo ----
    const R art (291, 48, 960, 379);
    g.setOpacity (1.0f); g.drawImage (hero, art);
    {
        juce::Graphics::ScopedSaveState ss (g);
        g.reduceClipRegion (art.toNearestInt());
        const juce::Point<float> orb (505, 318);
        g.setGradientFill (juce::ColourGradient (pink.withAlpha (juce::jlimit (0.f, 0.7f, level * 0.8f)), orb, pink.withAlpha (0.f), orb.translated (120, 0), true));
        g.fillEllipse (R (240, 240).withCentre (orb));
        for (int w = 0; w < 2; ++w)
        {
            juce::Path wave;
            for (int i = 0; i <= 240; ++i)
            {
                const float x = 291.f + 4.f * (float) i;
                const float y = 372.f + (float) w * 6.f + inHist[i * 8] * 30.f * (w ? -1.f : 1.f) + std::sin ((float) i * 0.09f + phase * (w ? -1.f : 1.f)) * (3.f + level * 14.f);
                if (i == 0) wave.startNewSubPath (x, y); else wave.lineTo (x, y);
            }
            g.setColour ((w ? cyan : pink).withAlpha (0.3f + 0.5f * level)); g.strokePath (wave, juce::PathStrokeType (1.6f));
        }
        for (int i = 0; i < 45; ++i)
        {
            const float s = std::fmod ((float) i * 0.6180339f, 1.f);
            const float x = 291 + std::fmod (s * 960 + phase * (6.f + s * 14.f), 960.f);
            const float y = 48 + std::fmod ((float) i * 83.f, 370.f) + std::sin (phase + (float) i) * 8.f;
            g.setColour ((i % 2 ? cyan : pink).withAlpha (0.15f + level * 0.75f));
            g.fillEllipse (x, y, 2.f + level * 3.f, 2.f + level * 3.f);
        }
    }
    g.setColour (violet.withAlpha (0.7f)); g.drawRoundedRectangle (art, 10, 1.4f);

    // ---- información ----
    box (g, {1256, 64, 267, 355}, 12);
    label (g, u ("Información"), {1274, 70, 220, 32}, 22, text, juce::Justification::centredLeft, true);
    box (g, {1264, 106, 251, 306}, 8);
    const auto name = proc.presets.current();
    const auto* f = proc.presets.factory (name);
    auto line = [&] (const juce::String& s, float y, float h, Colour c, float size, bool bold = false)
    { label (g, s, {1274, y, 234, h}, size, c, juce::Justification::topLeft, bold); };
    line ("Preset Actual:", 110, 18, text, 15); line (name, 128, 20, gold, 17, true);
    line (u ("Categoría: ") + (f ? u (f->category) : juce::String ("Usuario")), 151, 18, text, 15);
    line (f ? u (f->desc) : u ("Preset personalizado."), 172, 52, text.withAlpha (0.85f), 14);
    const char* bars[5] = {"Intensidad", "Profundidad", "Espacialidad", "Textura", "Claridad"};
    const char* barIds[5] = {"intensity", "depth", "space", "texture", "clarity"};
    for (int i = 0; i < 5; ++i)
    {
        const float y = 230.f + 21.f * (float) i, val = get (barIds[i]) * 0.01f;
        label (g, bars[i], {1274, y, 90, 18}, 13.5f, text, juce::Justification::centredLeft);
        g.setColour (Colour (0xff1c1850)); g.fillRoundedRectangle (1366, y + 6, 100, 6, 3);
        g.setColour (i % 2 ? cyan : pink); g.fillRoundedRectangle (1366, y + 6, 100 * val, 6, 3);
        label (g, juce::String (juce::roundToInt (val * 100)) + "%", {1470, y, 40, 18}, 13, text, juce::Justification::centredRight);
    }
    const bool bypass = get ("bypass") > .5f;
    line (bypass ? "Estado: bypass" : level > 0.002f ? u ("Estado: procesando") : u ("Estado: sin señal"), 338, 18, bypass ? gold : cyan, 14);
    line (clipHold > 0 ? "Limitador actuando (pico)" : "Sin clipping", 357, 18, clipHold > 0 ? Colour (0xffff5263) : Colour (0xff5dffa0), 14);
    auto db = [] (float x) { return x < 0.001f ? u ("\xe2\x88\x92\xe2\x88\x9e") : juce::String (juce::Decibels::gainToDecibels (x), 1); };
    line ("Entrada " + db (juce::jmax (meter[0], meter[1])) + " dB", 376, 18, text, 13.5f);
    line ("Salida " + db (juce::jmax (meter[2], meter[3])) + " dB", 393, 18, text, 13.5f);
    {
        juce::Path inf; inf.startNewSubPath (1463, 385);
        inf.cubicTo (1478, 366, 1500, 372, 1500, 385); inf.cubicTo (1500, 398, 1478, 404, 1463, 385);
        inf.cubicTo (1448, 366, 1426, 372, 1426, 385); inf.cubicTo (1426, 398, 1448, 404, 1463, 385);
        glow (g, inf, violet, 3.5f);
    }

    // ---- knobs ----
    box (g, {292, 434, 936, 397}, 12);
    for (int i = 0; i < 6; ++i)
    {
        box (g, mainBox[i], 9);
        label (g, u (mainNames[i]), mainBox[i].withHeight (66).translated (0, 8), 20, text, juce::Justification::centred, true);
        const R lower (mainBox[i].getX(), 668, mainBox[i].getWidth(), 159);
        box (g, lower, 9);
        label (g, fxNames[i], lower.withHeight (36).translated (0, 6), 20, text, juce::Justification::centred, true);
        const float val = get (fxIds[i]);
        const R vr = lower.withTop (792).withHeight (30);
        if (i < 5) label (g, juce::String (juce::roundToInt (val)) + "%", vr, 20, text, juce::Justification::centred, true);
        else
        {
            label (g, "L", vr.withWidth (60), 20); label (g, "R", vr.withTrimmedLeft (vr.getWidth() - 60), 20);
            const int b = juce::roundToInt (val);
            label (g, b == 0 ? juce::String ("C") : (b < 0 ? "L " : "R ") + juce::String (std::abs (b)), vr, 14, pink);
        }
    }

    // ---- ecualizador ----
    box (g, {1233, 447, 292, 206}, 10);
    label (g, "Equalizador Inteligente", {1246, 454, 270, 26}, 18, text, juce::Justification::centredLeft, true);
    g.setColour (Colour (0xff0b1248)); g.fillRect (eqArea);
    g.setColour (violet.withAlpha (0.25f));
    for (float fq : {50.f, 100.f, 200.f, 500.f, 1000.f, 2000.f, 5000.f, 10000.f}) g.drawVerticalLine ((int) eqX (fq), eqArea.getY(), eqArea.getBottom());
    for (float d : {-12.f, -6.f, 0.f, 6.f, 12.f}) g.drawHorizontalLine ((int) eqY (d), eqArea.getX(), eqArea.getRight());
    {
        const double sr = proc.sampleRateUi;
        juce::dsp::IIR::Coefficients<float>::Ptr c[7];
        for (int b = 0; b < 7; ++b)
        {
            if (get (vs::bandId (b, "On")) < .5f) continue;
            const float fq = juce::jmin ((float) sr * 0.45f, get (vs::bandId (b, "Freq"))), q = get (vs::bandId (b, "Q")),
                        gn = juce::Decibels::decibelsToGain (get (vs::bandId (b, "Gain")));
            using C = juce::dsp::IIR::Coefficients<float>;
            c[b] = b == 0 ? C::makeLowShelf (sr, fq, q, gn) : b == 6 ? C::makeHighShelf (sr, fq, q, gn) : C::makePeakFilter (sr, fq, q, gn);
        }
        juce::Path curve;
        for (int i = 0; i <= 130; ++i)
        {
            const double fq = 20.0 * std::pow (1000.0, i / 130.0);
            double mag = 1.0;
            for (auto& x : c) if (x != nullptr) mag *= x->getMagnitudeForFrequency (juce::jmin (fq, sr * 0.49), sr);
            const float y = juce::jlimit (eqArea.getY(), eqArea.getBottom(), eqY ((float) juce::Decibels::gainToDecibels (mag)));
            if (i == 0) curve.startNewSubPath (eqX ((float) fq), y); else curve.lineTo (eqX ((float) fq), y);
        }
        auto fill = curve; fill.lineTo (eqArea.getBottomRight()); fill.lineTo (eqArea.getBottomLeft()); fill.closeSubPath();
        g.setColour (violet.withAlpha (0.4f)); g.fillPath (fill);
        glow (g, curve, pink, 2.f);
        for (int b = 0; b < 7; ++b)
        {
            const R dot = R (10, 10).withCentre ({ eqX (get (vs::bandId (b, "Freq"))), eqY (get (vs::bandId (b, "Gain"))) });
            g.setColour (get (vs::bandId (b, "On")) > .5f ? text : juce::Colours::grey.withAlpha (0.5f)); g.fillEllipse (dot);
            g.setColour (violet); g.drawEllipse (dot, 2);
        }
    }
    const char* fl[5] = {"20", "100", "1k", "10k", "20k"};
    const float fx[5] = {1255, 1311, 1374, 1437, 1497};
    for (int i = 0; i < 5; ++i) label (g, fl[i], {fx[i] - 25, 622, 50, 22}, 15);

    // ---- modos ----
    box (g, {1233, 663, 292, 172}, 10);
    label (g, "Modo de Procesamiento", {1246, 670, 270, 26}, 18, text, juce::Justification::centredLeft, true);
    const int mode = (int) get ("mode");
    for (int i = 0; i < 9; ++i)
    {
        const auto pos = modePos (modeSlot[i]);
        const R dot = R (17, 17).withCentre (pos);
        g.setColour (violet); g.drawEllipse (dot, 1.5f);
        if (i == mode) { g.setColour (pink.withAlpha (0.3f)); g.fillEllipse (dot.expanded (5)); g.setColour (pink); g.fillEllipse (dot.reduced (2)); }
        label (g, u (vs::modeNames[i]), {pos.x + 14, pos.y - 11, 126, 22}, 14.5f, i == mode ? text : text.withAlpha (0.8f), juce::Justification::centredLeft, i == mode);
    }

    // ---- barra inferior ----
    box (g, {5, 851, 1526, 124}, 14);
    {
        juce::Path ring; ring.addEllipse (R (78, 78).withCentre ({59, 915})); glow (g, ring, bypass ? violet.darker() : violet, 3);
        juce::Path tri; tri.addTriangle (49, 898, 49, 932, 76, 915); g.setColour (bypass ? juce::Colours::grey : text); g.fillPath (tri);
        box (g, {119, 883, 58, 68}, 9, bypass ? gold : violet);
        g.setColour (bypass ? gold : pink); g.fillRoundedRectangle (137, 906, 22, 22, 3);
    }
    box (g, {196, 861, 252, 108}, 8);
    for (int i = 0; i < 36; ++i)
    {
        const float h = 3.f + spec[i] * 82.f;
        g.setColour (violet.interpolatedWith (cyan, (float) i / 35.f));
        g.fillRect (207.f + 6.4f * (float) i, 952.f - h, 4.2f, h);
    }
    box (g, {464, 861, 615, 107}, 10);
    g.setOpacity (1.0f); g.drawImage (logo, {608, 862, 328, 106});
    for (int side = 0; side < 2; ++side)
    {
        juce::Path w;
        const float x0 = side ? 944.f : 476.f;
        for (int i = 0; i < 62; ++i)
        {
            const float env = std::sin (juce::MathConstants<float>::pi * (float) i / 61.f);
            const float y = 912.f + outHist[1500 + i * 8] * 60.f * env + std::sin ((float) i * 1.7f + phase * 2) * env * (3.f + level * 8.f);
            if (i == 0) w.startNewSubPath (x0, y); else w.lineTo (x0 + 2.0f * (float) i, y);
        }
        glow (g, w, violet, 1.5f);
    }
    box (g, {1093, 861, 267, 111}, 8);
    label (g, "Mezcla Final", {1108, 868, 140, 24}, 17, text, juce::Justification::centredLeft, true);
    label (g, juce::String (juce::roundToInt (get ("mix"))) + "%", {1280, 942, 70, 22}, 15);
    label (g, juce::String (get ("outGain"), 1) + " dB", {1275, 914, 80, 24}, 19);
    {
        const bool mono = get ("mono") > .5f;
        box (g, {1366, 875, 48, 82}, 8, mono ? gold : violet);
        juce::Path hp; hp.addCentredArc (1390, 916, 13, 15, 0, -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        g.setColour (mono ? gold : pink); g.strokePath (hp, juce::PathStrokeType (3));
        g.fillRoundedRectangle (1374, 913, 8, 17, 3); g.fillRoundedRectangle (1398, 913, 8, 17, 3);
        if (mono) label (g, "MONO", {1366, 933, 48, 18}, 12, gold);
    }
    box (g, {1433, 861, 92, 111}, 8, clipHold > 0 ? Colour (0xffff5263) : violet);
    for (int i = 0; i < 4; ++i)
    {
        const float x = 1442.f + (float) i * 17.f + (i > 1 ? 8.f : 0.f);
        const float n = juce::jlimit (0.f, 1.f, (juce::Decibels::gainToDecibels (meter[i]) + 48.f) / 48.f);
        for (int s = 0; s < 18; ++s)
        {
            const Colour c = s > 15 ? Colour (0xffff5263) : s > 10 ? gold : Colour (0xff35e06a);
            g.setColour ((float) s < n * 18.f ? c : c.withAlpha (0.12f));
            g.fillRect (x, 958.f - (float) s * 5.f, 11.f, 3.5f);
        }
    }
    label (g, u ("Entrada   \xc2\xb7   Salida"), {1425, 975, 110, 16}, 12, text.withAlpha (0.7f));
    label (g, "Deejaycito", {20, 984, 200, 32}, 18, gold, juce::Justification::centredLeft, true);
}

void MainView::paintOverChildren (juce::Graphics& g)
{
    // etiqueta bajo los knobs secundarios: indica que el nombre abre sus ajustes
    if (! advanced->isVisible())
        for (int i = 0; i < 5; ++i)
        {
            g.setColour (cyan.withAlpha (0.7f));
            g.fillEllipse (mainBox[i].getRight() - 14, 680, 5, 5);
        }
}

VocesEditor::VocesEditor (VocesProcessor& p) : AudioProcessorEditor (p), view (p)
{
    setLookAndFeel (&look);
    addAndMakeVisible (view);
    view.sendLookAndFeelChange();
    view.onResizeRequest = [this] (float s) { setSize (juce::roundToInt (1536 * s), juce::roundToInt (1024 * s)); };
    setResizable (true, true);
    setResizeLimits (768, 512, 2304, 1536);
    getConstrainer()->setFixedAspectRatio (1.5);
    setSize (1152, 768);
}
void VocesEditor::resized()
{
    view.setTransform (juce::AffineTransform::scale ((float) getWidth() / 1536.f));
}
