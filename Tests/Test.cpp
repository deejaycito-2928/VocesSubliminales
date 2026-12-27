#include "Editor.h"
#include <cstdio>

static int failures = 0;
static void check (bool ok, const juce::String& what)
{ if (! ok) ++failures; std::printf ("%s  %s\n", ok ? "OK  " : "FAIL", what.toRawUTF8()); }

static juce::AudioBuffer<float> voice (double sr, int n, int ch, float amp = 0.5f)
{
    juce::AudioBuffer<float> b (ch, n); juce::Random rnd (1);
    for (int i = 0; i < n; ++i)
    {
        const float t = (float) i / (float) sr;
        const float env = std::fmod (t, 0.6f) < 0.4f ? 1.f : 0.f;
        float x = 0; for (int h = 1; h < 20; ++h) x += std::sin (juce::MathConstants<float>::twoPi * 140.f * (float) h * t) / (float) h;
        x = amp * env * (0.5f * x + 0.05f * (rnd.nextFloat() - 0.5f));
        for (int c = 0; c < ch; ++c) b.setSample (c, i, x);
    }
    return b;
}
static juce::AudioBuffer<float> run (VocesProcessor& p, const juce::AudioBuffer<float>& in, int block)
{
    juce::AudioBuffer<float> out (in); juce::MidiBuffer m;
    for (int s = 0; s < out.getNumSamples(); s += block)
    {
        juce::AudioBuffer<float> view (out.getArrayOfWritePointers(), out.getNumChannels(), s, juce::jmin (block, out.getNumSamples() - s));
        p.processBlock (view, m);
    }
    return out;
}
static bool finite (const juce::AudioBuffer<float>& b)
{ for (int c = 0; c < b.getNumChannels(); ++c) for (int i = 0; i < b.getNumSamples(); ++i) if (! std::isfinite (b.getSample (c, i))) return false; return true; }
static float diff (const juce::AudioBuffer<float>& a, const juce::AudioBuffer<float>& b)
{
    double d = 0;
    for (int c = 0; c < a.getNumChannels(); ++c) for (int i = 0; i < a.getNumSamples(); ++i) d += std::pow (a.getSample (c, i) - b.getSample (c, i), 2);
    return (float) std::sqrt (d / (a.getNumSamples() * a.getNumChannels()));
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    for (double sr : { 44100.0, 48000.0, 96000.0 })
        for (int ch : { 1, 2 })
        {
            VocesProcessor p;
            const auto set = ch == 1 ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo();
            juce::AudioProcessor::BusesLayout l; l.inputBuses.add (set); l.outputBuses.add (set);
            check (p.setBusesLayout (l), "bus " + juce::String (ch));
            p.setRateAndBufferSizeDetails (sr, 512); p.prepareToPlay (sr, 512);
            float worst = 0; bool ok = true;
            for (auto& f : vs::factoryPresets())
            {
                p.presets.load (u (f.name));
                const auto o = run (p, voice (sr, (int) sr / 2, ch, 1.0f), 480);
                ok = ok && finite (o); worst = juce::jmax (worst, o.getMagnitude (0, o.getNumSamples()));
            }
            check (ok && worst <= 0.9661f, juce::String (sr) + " Hz, " + juce::String (ch) + " can: 39 presets, pico max " + juce::String (worst, 4));
        }

    const double sr = 48000; const auto in = voice (sr, 96000, 2, 0.3f);
    auto render = [&] (std::function<void (VocesProcessor&)> setup, int block = 512)
    { VocesProcessor p; p.setRateAndBufferSizeDetails (sr, 512); setup (p); p.prepareToPlay (sr, 512); return run (p, in, block); };
    auto none = [] (VocesProcessor&) {};
    const auto base = render (none);
    check ((int) vs::factoryPresets().size() == 39, "39 presets de fábrica");
    check (diff (base, render (none, 1)) < 1.0e-3f, "mismo resultado con bloques de 1 muestra");
    check (diff (in, render ([] (auto& p) { vs::setParam (p.state, "bypass", 1); })) < 1.0e-6f, "bypass idéntico a la entrada");

    // cada parámetro continuo y booleano relevante debe cambiar el audio
    juce::StringArray dead;
    { VocesProcessor probe;
      for (auto* ap : probe.getParameters())
      {
          auto* rp = dynamic_cast<juce::RangedAudioParameter*> (ap); const auto id = rp->paramID;
          auto context = [id] (VocesProcessor& p)
          {
              vs::setParam (p.state, "flanger", 40);
              if (id == "dlDiv") vs::setParam (p.state, "dlSync", 1);
              if (id == "revLen") vs::setParam (p.state, "reverse", 1);
              if (id.startsWith ("eq")) vs::setParam (p.state, id.substring (0, 3) + "Gain", 9);
          };
          const auto a = render (context);
          const auto b = render ([&] (auto& p) { context (p); auto* q = p.state.getParameter (id);
                                                 q->setValueNotifyingHost (q->getValue() > 0.5f ? 0.0f : 1.0f); });
          if (diff (a, b) < 1.0e-5f) dead.add (id);
      } }
    check (dead.isEmpty(), "todos los parámetros alteran el audio: " + dead.joinIntoString (", "));

    std::vector<juce::AudioBuffer<float>> modes;
    for (int m = 0; m < 9; ++m) modes.push_back (render ([m] (auto& p) { vs::setParam (p.state, "mode", (float) m); }));
    float closest = 1; for (int a = 0; a < 9; ++a) for (int b = a + 1; b < 9; ++b) closest = juce::jmin (closest, diff (modes[(size_t) a], modes[(size_t) b]));
    check (closest > 1.0e-3f, "9 modos con cadenas distintas (diferencia mínima " + juce::String (closest, 4) + ")");

    { VocesProcessor a, b;
      a.presets.load ("Voz Oscura"); vs::setParam (a.state, "depth", 33);
      juce::MemoryBlock mem; a.getStateInformation (mem); b.setStateInformation (mem.getData(), (int) mem.getSize());
      check (std::abs (b.state.getRawParameterValue ("depth")->load() - 33) < 0.01f && b.presets.current() == "Voz Oscura", "guardar/restaurar estado");
      check (a.presets.save ("__prueba") && a.presets.rename ("__prueba", "__prueba2") && a.presets.load ("__prueba2") && a.presets.remove ("__prueba2"),
             "guardar, renombrar, cargar y eliminar preset de usuario");
      check (! a.presets.remove ("Voz Oscura"), "los presets de fábrica no se borran"); }

    { VocesProcessor p; p.setRateAndBufferSizeDetails (48000, 512); p.prepareToPlay (48000, 512);
      const auto t0 = juce::Time::getMillisecondCounterHiRes();
      run (p, voice (48000, 48000 * 10, 2), 512);
      std::printf ("CPU: %.1f %% de un nucleo a 48 kHz\n", (juce::Time::getMillisecondCounterHiRes() - t0) / 100.0); }

    if (argc > 1)
    {
        VocesProcessor p; p.setRateAndBufferSizeDetails (48000, 512); p.prepareToPlay (48000, 512);
        std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());
        ed->setSize (1536, 1024);
        auto* e = static_cast<VocesEditor*> (ed.get());
        for (int i = 0; i < 20; ++i) { run (p, voice (48000, 1600, 2), 512); e->view.tick(); }
        auto shot = [&] (const juce::String& n)
        {
            auto img = ed->createComponentSnapshot (ed->getLocalBounds());
            juce::File f (juce::String (argv[1]) + "/" + n); f.deleteFile();
            juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (img, os);
        };
        shot ("interfaz.png"); e->view.showTab (5); shot ("capas.png");
    }
    std::printf ("%d fallos\n", failures);
    return failures == 0 ? 0 : 1;
}
