#pragma once
#include <juce_dsp/juce_dsp.h>
#include "Processor.h"
#include "Ui.h"

// Lienzo de diseño fijo (1536x1024) escalado al tamaño de la ventana.
class MainView : public juce::Component, private juce::ListBoxModel, private juce::Timer
{
public:
    explicit MainView (VocesProcessor&);
    ~MainView() override;
    std::function<void (float)> onResizeRequest;
    void showTab (int);
    void tick();

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    int getNumRows() override { return visibleNames.size(); }
    void paintListBoxItem (int, juce::Graphics&, int, int, bool) override;
    void listBoxItemClicked (int, const juce::MouseEvent&) override;
    void timerCallback() override { tick(); }

    float get (const juce::String& id) const { return proc.state.getRawParameterValue (id)->load(); }
    void refreshList();
    void loadPreset (const juce::String&);
    void askName (const juce::String& title, const juce::String& initial, std::function<void (juce::String)>);
    void savePreset();
    void loadFile();
    void exportFile();
    void eqMenu();
    int eqPointAt (juce::Point<float>) const;
    float eqX (float freq) const;
    float eqY (float db) const;

    VocesProcessor& proc;
    juce::Image hero, logo;
    juce::TextEditor search;
    juce::ListBox list;
    juce::StringArray visibleNames;
    juce::ComboBox combo;
    juce::TextButton bSave { "Guardar" }, bLoad { "Cargar" }, bReset { "Reset" }, bSave2 { "Guardar Preset" },
                     bDelete { "Eliminar" }, bSmall, bBig;
    juce::OwnedArray<juce::TextButton> footer;

    juce::OwnedArray<juce::Slider> knobs;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> knobAtt;
    juce::Slider outSlider, mixSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAtt, mixAtt;

    class Advanced;
    std::unique_ptr<Advanced> advanced;
    std::unique_ptr<juce::FileChooser> chooser;

    juce::dsp::FFT fft { 11 };
    juce::dsp::WindowingFunction<float> window { 2048, juce::dsp::WindowingFunction<float>::hann };
    float inHist[2048] {}, outHist[2048] {}, fftData[4096] {}, spec[36] {}, meter[4] {}, pull[2048] {};
    float phase = 0, level = 0;
    int lastClip = 0, clipHold = 0, dragBand = -1;
    juce::String shownPreset;
    juce::TooltipWindow tooltips { this };
};

class VocesEditor : public juce::AudioProcessorEditor
{
public:
    explicit VocesEditor (VocesProcessor&);
    ~VocesEditor() override { setLookAndFeel (nullptr); }
    void resized() override;
    MainView view;
private:
    ui::Look look;
};
