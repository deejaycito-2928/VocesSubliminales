#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "Params.h"

namespace ui
{
using juce::Colour; using R = juce::Rectangle<float>;
inline const Colour bg { 0xff07061a }, panel { 0xff0e0b2b }, violet { 0xff8a3cff }, pink { 0xffc77dff },
                    blue { 0xff2f7bff }, cyan { 0xff35d6ff }, gold { 0xffffd23f }, text { 0xffeef0ff };

inline juce::Font font (float h, bool bold = false)
{ return juce::Font (juce::FontOptions (h, bold ? juce::Font::bold : juce::Font::plain)).withHorizontalScale (0.92f); }

inline void glow (juce::Graphics& g, const juce::Path& p, Colour c, float w)
{
    for (int i = 3; i > 0; --i)
    { g.setColour (c.withAlpha (0.09f)); g.strokePath (p, juce::PathStrokeType (w + (float) i * 4.f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded)); }
    g.setColour (c); g.strokePath (p, juce::PathStrokeType (w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}
inline void box (juce::Graphics& g, R r, float radius = 10.f, Colour edge = violet)
{
    g.setGradientFill (juce::ColourGradient (Colour (0xff17113d), r.getX(), r.getY(), bg, r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, radius);
    juce::Path p; p.addRoundedRectangle (r, radius);
    g.setColour (edge.withAlpha (0.13f)); g.strokePath (p, juce::PathStrokeType (6.f));
    g.setColour (edge.withAlpha (0.65f)); g.strokePath (p, juce::PathStrokeType (1.4f));
}
inline void label (juce::Graphics& g, const juce::String& s, R r, float h, Colour c = text,
                   juce::Justification j = juce::Justification::centred, bool bold = false)
{ g.setColour (c); g.setFont (font (h, bold)); g.drawFittedText (s, r.toNearestInt(), j, 4, 0.8f); }

struct Look : juce::LookAndFeel_V4
{
    Look()
    {
        setColour (juce::TextButton::buttonColourId, Colour (0xff19123f));
        setColour (juce::TextButton::textColourOffId, text);
        setColour (juce::ComboBox::backgroundColourId, Colour (0xff120d33));
        setColour (juce::ComboBox::outlineColourId, violet);
        setColour (juce::ComboBox::textColourId, text);
        setColour (juce::PopupMenu::backgroundColourId, panel);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, violet);
        setColour (juce::TextEditor::backgroundColourId, Colour (0xff0a0822));
        setColour (juce::TextEditor::outlineColourId, violet);
        setColour (juce::TextEditor::textColourId, text);
        setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        setColour (juce::ToggleButton::tickColourId, cyan);
        setColour (juce::AlertWindow::backgroundColourId, panel);
        setColour (juce::AlertWindow::outlineColourId, violet);
        setColour (juce::ScrollBar::thumbColourId, violet.withAlpha (0.7f));
    }
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s) override
    {
        const auto style = s.getProperties()["style"].toString();
        const Colour col = (bool) s.getProperties()["blue"] ? blue : violet;
        const auto area = R ((float) x, (float) y, (float) w, (float) h);
        const auto c = area.getCentre();
        const float rad = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f - 7.f, ang = a0 + pos * (a1 - a0);
        const bool big = style == "big";

        g.setColour (col.withAlpha (0.12f)); g.fillEllipse (R (rad * 2.3f, rad * 2.3f).withCentre (c));
        juce::Path track; track.addCentredArc (c.x, c.y, rad, rad, 0, a0, a1, true);
        g.setColour (Colour (0xff1c1850)); g.strokePath (track, juce::PathStrokeType (big ? 10.f : 6.f));
        const bool centred = s.getMinimum() < 0 && s.getMaximum() > 0 && style == "small";
        const float from = centred ? (a0 + a1) * 0.5f : a0;
        juce::Path arc; arc.addCentredArc (c.x, c.y, rad, rad, 0, juce::jmin (from, ang), juce::jmax (from, ang), true);
        glow (g, arc, col.brighter (0.25f), big ? 8.f : 4.5f);

        const float in = rad * (big ? 0.72f : 0.68f);
        g.setGradientFill (juce::ColourGradient (Colour (0xff2a2a55), c.x, c.y - in, Colour (0xff05040f), c.x, c.y + in, false));
        g.fillEllipse (R (in * 2, in * 2).withCentre (c));
        g.setColour (col.withAlpha (0.6f)); g.drawEllipse (R (in * 2, in * 2).withCentre (c), 1.5f);
        if (big)
            label (g, juce::String (juce::roundToInt (s.getValue())) + "%", R (in * 2, 30).withCentre (c), 27.f, text, juce::Justification::centred, true);
        else
        {
            g.setColour (text);
            g.drawLine ({ c.getPointOnCircumference (in * 0.2f, ang), c.getPointOnCircumference (in * 0.85f, ang) }, 2.5f);
        }
    }
    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const Colour&, bool over, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced (1.5f);
        g.setColour (b.getToggleState() || down ? violet : over ? Colour (0xff2b1d6b) : Colour (0xff19123f));
        g.fillRoundedRectangle (r, 6);
        g.setColour (violet.withAlpha (0.8f)); g.drawRoundedRectangle (r, 6, 1.2f);
    }
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return font (16); }
};
}
