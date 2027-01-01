#include "TonalZones.h"
#include "PluginEditor.h"
#include "BinaryData.h"
#include <cmath>
#include <algorithm>

namespace CalibrePalette
{
    static const juce::Colour bgCanvas    { 0xff0B0D10 };
    static const juce::Colour bgPanel     { 0xff12151B };
    static const juce::Colour bgDeep      { 0xff0D1015 };
    static const juce::Colour bgControl   { 0xff181C24 };
    static const juce::Colour bgActive    { 0xff232A38 };
    static const juce::Colour border      { 0xff283142 };
    static const juce::Colour divider     { 0xff1E2430 };
    static const juce::Colour accent      { 0xffE59A3C };
    static const juce::Colour accentLight { 0xffF6C47B };
    static const juce::Colour textPrimary { 0xffE8ECF2 };
    static const juce::Colour textMuted   { 0xff8C96A8 };
    static const juce::Colour textDim     { 0xff606A7E };
    static const juce::Colour emerald     { 0xff22C55E };
    static const juce::Colour crimson     { 0xffEF4444 };
}

static juce::Typeface::Ptr getBundledMonoTypeface()
{
    static const juce::Typeface::Ptr tf = juce::Typeface::createSystemTypefaceFor(
        BinaryData::jetbrains_mono_ttf, BinaryData::jetbrains_mono_ttfSize);
    return tf;
}

static juce::Typeface::Ptr getBundledUiTypeface()
{
    static const juce::Typeface::Ptr tf = juce::Typeface::createSystemTypefaceFor(
        BinaryData::inter_ttf, BinaryData::inter_ttfSize);
    return tf;
}

static juce::Font monoFont(float size, bool bold = false)
{
    auto opts = juce::FontOptions(size, bold ? juce::Font::bold : juce::Font::plain);
    if (auto tf = getBundledMonoTypeface())
        opts = opts.withTypeface(tf);
    return juce::Font(opts);
}

static juce::Font uiFont(float size, bool bold = false)
{
    auto opts = juce::FontOptions(size, bold ? juce::Font::bold : juce::Font::plain);
    if (auto tf = getBundledUiTypeface())
        opts = opts.withTypeface(tf);
    return juce::Font(opts);
}

namespace CaliberNameplate
{
    static inline void draw(juce::Graphics& g, juce::Rectangle<float> plate,
                            const juce::Font& titleFont, const juce::Font& subFont, const juce::Font& brandFont)
    {
        g.setColour(juce::Colour(0xAA000000));
        g.fillRoundedRectangle(plate.translated(1.0f, 1.8f), 4.0f);

        juce::ColourGradient badgeGrad(juce::Colour(0xffC6CCD6), plate.getX(), plate.getY(),
                                       juce::Colour(0xff8D95A2), plate.getRight(), plate.getBottom(), false);
        badgeGrad.addColour(0.45, juce::Colour(0xffAEB5C0));
        g.setGradientFill(badgeGrad);
        g.fillRoundedRectangle(plate, 3.8f);

        g.setColour(juce::Colour(0x18FFFFFF));
        for (float y = plate.getY() + 2.0f; y < plate.getBottom() - 2.0f; y += 2.0f)
            g.drawHorizontalLine(static_cast<int>(y), plate.getX() + 3.0f, plate.getRight() - 3.0f);

        g.setColour(juce::Colour(0x88FFFFFF));
        g.drawRoundedRectangle(plate.reduced(0.6f), 3.6f, 1.0f);
        g.setColour(juce::Colour(0xff20252E));
        g.drawRoundedRectangle(plate, 3.8f, 1.1f);

        const float rv = 1.9f;
        for (auto pt : { juce::Point<float>(plate.getX() + 5.0f, plate.getY() + 5.0f),
                         juce::Point<float>(plate.getRight() - 5.0f, plate.getY() + 5.0f),
                         juce::Point<float>(plate.getX() + 5.0f, plate.getBottom() - 5.0f),
                         juce::Point<float>(plate.getRight() - 5.0f, plate.getBottom() - 5.0f) })
        {
            g.setColour(juce::Colour(0x77FFFFFF));
            g.fillEllipse(pt.x - rv, pt.y - rv + 0.5f, rv * 2.0f, rv * 2.0f);
            g.setColour(juce::Colour(0xff3A404B));
            g.fillEllipse(pt.x - rv, pt.y - rv, rv * 2.0f, rv * 2.0f);
        }

        auto inner = plate.reduced(8.0f, 1.0f);
        const float h = inner.getHeight();
        auto row1 = inner.removeFromTop(h * 0.44f);
        auto row2 = inner.removeFromTop(h * 0.26f);
        auto row3 = inner;

        g.setFont(titleFont);
        g.setColour(juce::Colour(0x55FFFFFF));
        g.drawText("CALIBER V2", row1.translated(0.0f, 0.6f), juce::Justification::centred, false);
        g.setColour(juce::Colour(0xff181C22));
        g.drawText("CALIBER V2", row1, juce::Justification::centred, false);

        g.setFont(subFont);
        g.setColour(juce::Colour(0xff2B313B));
        g.drawText("PROFESSIONAL MASTERING SUITE", row2, juce::Justification::centred, false);

        g.setFont(brandFont);
        g.setColour(juce::Colour(0x55FFFFFF));
        g.drawText("P.Rigney Audio", row3.translated(0.0f, 0.5f), juce::Justification::centred, false);
        g.setColour(juce::Colour(0xff14181F));
        g.drawText("P.Rigney Audio", row3, juce::Justification::centred, false);
    }
}

namespace Caliber3DAssets
{
    static const juce::Image& getGunmetalTile()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::brushed_gunmetal_tile_png, BinaryData::brushed_gunmetal_tile_pngSize);
        return img;
    }

    static const juce::Image& getHexScrew()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::hex_screw_png, BinaryData::hex_screw_pngSize);
        return img;
    }

    static const juce::Image& getKnobAmberStrip()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::knob_amber_64_png, BinaryData::knob_amber_64_pngSize);
        return img;
    }

    
    
    static const juce::Image& getBtnOff()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::btn_off_png, BinaryData::btn_off_pngSize);
        return img;
    }

    static const juce::Image& getBtnHover()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::btn_hover_png, BinaryData::btn_hover_pngSize);
        return img;
    }

    static const juce::Image& getBtnOnCyan()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::btn_on_cyan_png, BinaryData::btn_on_cyan_pngSize);
        return img;
    }

    static const juce::Image& getBtnOnAmber()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::btn_on_amber_png, BinaryData::btn_on_amber_pngSize);
        return img;
    }

    static inline void drawNineSliceButton(juce::Graphics& g, const juce::Image& img, juce::Rectangle<float> dst)
    {
        if (!img.isValid() || dst.getWidth() < 4.0f || dst.getHeight() < 4.0f)
            return;

        const int sw = img.getWidth();
        const int sh = img.getHeight();
        const int sc = 24; // source corner slice in px
        const float dc = std::min({ 8.0f, dst.getWidth() * 0.30f, dst.getHeight() * 0.35f });

        const float x0 = dst.getX(), x1 = x0 + dc, x2 = dst.getRight() - dc, x3 = dst.getRight();
        const float y0 = dst.getY(), y1 = y0 + dc, y2 = dst.getBottom() - dc, y3 = dst.getBottom();

        auto blit = [&](float dx, float dy, float dw, float dh, int sx, int sy, int swp, int shp)
        {
            if (dw > 0.5f && dh > 0.5f && swp > 0 && shp > 0)
                g.drawImage(img,
                            static_cast<int>(std::round(dx)), static_cast<int>(std::round(dy)),
                            static_cast<int>(std::round(dw)), static_cast<int>(std::round(dh)),
                            sx, sy, swp, shp);
        };

        // Top row
        blit(x0, y0, x1 - x0, y1 - y0, 0,       0,       sc,          sc);
        blit(x1, y0, x2 - x1, y1 - y0, sc,      0,       sw - 2 * sc, sc);
        blit(x2, y0, x3 - x2, y1 - y0, sw - sc, 0,       sc,          sc);
        // Mid row
        blit(x0, y1, x1 - x0, y2 - y1, 0,       sc,      sc,          sh - 2 * sc);
        blit(x1, y1, x2 - x1, y2 - y1, sc,      sc,      sw - 2 * sc, sh - 2 * sc);
        blit(x2, y1, x3 - x2, y2 - y1, sw - sc, sc,      sc,          sh - 2 * sc);
        // Bot row
        blit(x0, y2, x1 - x0, y3 - y2, 0,       sh - sc, sc,          sc);
        blit(x1, y2, x2 - x1, y3 - y2, sc,      sh - sc, sw - 2 * sc, sc);
        blit(x2, y2, x3 - x2, y3 - y2, sw - sc, sh - sc, sc,          sc);
    }
    
    static const juce::Image& getToggleOff()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::toggle_off_png, BinaryData::toggle_off_pngSize);
        return img;
    }

    static const juce::Image& getToggleOn()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::toggle_on_png, BinaryData::toggle_on_pngSize);
        return img;
    }
    
    
    static inline void drawRackFrameNineSlice(juce::Graphics& g, const juce::Image& img, juce::Rectangle<float> dst,
                                              int srcCornerPx = 68, float dstCornerPx = 22.0f)
    {
        if (!img.isValid() || dst.getWidth() < 8.0f || dst.getHeight() < 8.0f)
            return;

        const int sw = img.getWidth();
        const int sh = img.getHeight();
        const int sc = std::min({ srcCornerPx, sw / 3, sh / 3 });
        const float dc = std::min({ dstCornerPx, dst.getWidth() * 0.28f, dst.getHeight() * 0.28f });

        const float x0 = dst.getX(), x1 = x0 + dc, x2 = dst.getRight() - dc, x3 = dst.getRight();
        const float y0 = dst.getY(), y1 = y0 + dc, y2 = dst.getBottom() - dc, y3 = dst.getBottom();

        auto blit = [&](float dx, float dy, float dw, float dh, int sx, int sy, int swp, int shp)
        {
            if (dw > 0.5f && dh > 0.5f && swp > 0 && shp > 0)
                g.drawImage(img,
                            static_cast<int>(std::round(dx)), static_cast<int>(std::round(dy)),
                            static_cast<int>(std::round(dw)), static_cast<int>(std::round(dh)),
                            sx, sy, swp, shp);
        };

        // Top row
        blit(x0, y0, x1 - x0, y1 - y0, 0,       0,       sc,          sc);
        blit(x1, y0, x2 - x1, y1 - y0, sc,      0,       sw - 2 * sc, sc);
        blit(x2, y0, x3 - x2, y1 - y0, sw - sc, 0,       sc,          sc);
        // Mid row
        blit(x0, y1, x1 - x0, y2 - y1, 0,       sc,      sc,          sh - 2 * sc);
        blit(x1, y1, x2 - x1, y2 - y1, sc,      sc,      sw - 2 * sc, sh - 2 * sc);
        blit(x2, y1, x3 - x2, y2 - y1, sw - sc, sc,      sc,          sh - 2 * sc);
        // Bot row
        blit(x0, y2, x1 - x0, y3 - y2, 0,       sh - sc, sc,          sc);
        blit(x1, y2, x2 - x1, y3 - y2, sc,      sh - sc, sw - 2 * sc, sc);
        blit(x2, y2, x3 - x2, y3 - y2, sw - sc, sh - sc, sc,          sc);
    }
    static const juce::Image& getRackBayFrame()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::rack_bay_frame_9slice_png, BinaryData::rack_bay_frame_9slice_pngSize);
        return img;
    }

    static const juce::Image& getScopeGlassBezel()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::scope_glass_bezel_9slice_png, BinaryData::scope_glass_bezel_9slice_pngSize);
        return img;
    }

    static const juce::Image& getCompliancePlate()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::compliance_plate_9slice_png, BinaryData::compliance_plate_9slice_pngSize);
        return img;
    }
    
    static const juce::Image& getChassisPage(int viewIdx)
    {
        static const juce::Image p0 = juce::ImageCache::getFromMemory(
            BinaryData::chassis_page1_eq_png, BinaryData::chassis_page1_eq_pngSize);
        static const juce::Image p1 = juce::ImageCache::getFromMemory(
            BinaryData::chassis_page2_scope_png, BinaryData::chassis_page2_scope_pngSize);
        static const juce::Image p2 = juce::ImageCache::getFromMemory(
            BinaryData::chassis_page3_dynamics_png, BinaryData::chassis_page3_dynamics_pngSize);
        if (viewIdx == 1) return p1;
        if (viewIdx == 2) return p2;
        return p0;
    }

    static inline void drawOpticalGlassSheen(juce::Graphics& g, juce::Rectangle<int> r)
    {
        if (r.getWidth() < 24 || r.getHeight() < 24)
            return;
        auto rf = r.toFloat();
        juce::Graphics::ScopedSaveState ss(g);
        g.reduceClipRegion(r);

        // Top & left recessed overhang cast shadow onto the live CRT/OLED glass
        juce::ColourGradient topSh(juce::Colour(0x70000000), rf.getX(), rf.getY(),
                                   juce::Colour(0x00000000), rf.getX(), rf.getY() + 16.0f, false);
        g.setGradientFill(topSh);
        g.fillRect(rf.withHeight(16.0f));

        juce::ColourGradient leftSh(juce::Colour(0x44000000), rf.getX(), rf.getY(),
                                    juce::Colour(0x00000000), rf.getX() + 12.0f, rf.getY(), false);
        g.setGradientFill(leftSh);
        g.fillRect(rf.withWidth(12.0f));

        // Angled diagonal studio softbox optical glass glare (curves live behind physical glass!)
        juce::Path glare;
        glare.startNewSubPath(rf.getX() - rf.getHeight() * 0.15f, rf.getY());
        glare.lineTo(rf.getX() + rf.getWidth() * 0.42f, rf.getY());
        glare.lineTo(rf.getX() + rf.getWidth() * 0.14f, rf.getBottom());
        glare.lineTo(rf.getX() - rf.getHeight() * 0.35f, rf.getBottom());
        glare.closeSubPath();

        juce::ColourGradient glareGrad(juce::Colour(0x14FFFFFF), rf.getX(), rf.getY(),
                                       juce::Colour(0x02FFFFFF), rf.getX() + rf.getWidth() * 0.40f, rf.getBottom(), false);
        g.setGradientFill(glareGrad);
        g.fillPath(glare);
    }
    
    static juce::Image getTintedChassisPage(int viewIdx, int finishId)
    {
        const auto& base = getChassisPage(viewIdx);
        if (!base.isValid() || finishId == 0)
            return base;

        struct CacheKey { int view = -1; int finish = -1; juce::Image img; };
        static std::array<CacheKey, 3> cache;
        auto& slot = cache[static_cast<size_t>(juce::jlimit(0, 2, viewIdx))];
        if (slot.view == viewIdx && slot.finish == finishId && slot.img.isValid())
            return slot.img;

        juce::Image graded = base.createCopy();
        const int w = graded.getWidth();
        const int h = graded.getHeight();
        juce::Image::BitmapData bd(graded, juce::Image::BitmapData::readWrite);

        float mr = 1.0f, mg = 1.0f, mb = 1.0f, gain = 1.0f;
        if      (finishId == 1) { mr = 0.78f; mg = 0.96f; mb = 1.24f; gain = 1.05f; } // Neve RAF Blue-Grey
        else if (finishId == 2) { mr = 0.68f; mg = 0.88f; mb = 1.42f; gain = 1.02f; } // API Midnight Cobalt
        else if (finishId == 3) { mr = 1.38f; mg = 1.40f; mb = 1.46f; gain = 1.25f; } // Brushed Silver Titanium
        else if (finishId == 4) { mr = 1.36f; mg = 1.04f; mb = 0.76f; gain = 1.08f; } // Warm Tube Bronze
        else if (finishId == 5) { mr = 0.55f; mg = 0.58f; mb = 0.65f; gain = 0.78f; } // Obsidian Blackout

        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                const auto c = bd.getPixelColour(x, y);
                const float lum = c.getPerceivedBrightness();
                if (lum < 0.075f) continue; // Keep CRT/meter wells deep obsidian

                const float blend = (lum > 0.78f) ? 0.35f : 1.0f; // Protect specular highlights
                const float r = juce::jlimit(0.0f, 1.0f, juce::jmap(blend, c.getFloatRed(),   c.getFloatRed()   * mr * gain));
                const float g = juce::jlimit(0.0f, 1.0f, juce::jmap(blend, c.getFloatGreen(), c.getFloatGreen() * mg * gain));
                const float b = juce::jlimit(0.0f, 1.0f, juce::jmap(blend, c.getFloatBlue(),  c.getFloatBlue()  * mb * gain));
                bd.setPixelColour(x, y, juce::Colour::fromFloatRGBA(r, g, b, c.getFloatAlpha()));
            }
        }

        slot.view = viewIdx;
        slot.finish = finishId;
        slot.img = graded;
        return slot.img;
    }
    static const juce::Image& getVuFaceplate()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::vu_gr_faceplate_png, BinaryData::vu_gr_faceplate_pngSize);
        return img;
    }

    static inline void drawAnalogVuMeter(juce::Graphics& g, juce::Rectangle<int> bounds, float grDb)
    {
        if (bounds.getWidth() < 40 || bounds.getHeight() < 24)
            return;

        auto r = bounds.toFloat();

        // Outer drop shadow
        g.setColour(juce::Colour(0x99000000));
        g.fillRoundedRectangle(r.translated(1.0f, 2.0f), 6.0f);

        // Blit warm backlit VU faceplate PNG
        const auto& face = getVuFaceplate();
        if (face.isValid())
        {
            g.drawImage(face, r, juce::RectanglePlacement::stretchToFit);
        }
        else
        {
            g.setColour(juce::Colour(0xff2A2016));
            g.fillRoundedRectangle(r, 6.0f);
        }

        // Smooth needle deflection: 0 dB GR at +42 deg (right), 20 dB GR at -42 deg (left)
        const float absGr = juce::jlimit(0.0f, 20.0f, std::abs(grDb));
        const float norm  = absGr / 20.0f;
        const float deg   = 42.0f - norm * 84.0f;
        const float rad   = juce::degreesToRadians(deg - 90.0f);

        const float pivotX = r.getCentreX();
        const float pivotY = r.getY() + r.getHeight() * 1.24f;
        const float len    = r.getHeight() * 0.96f;
        const float tipX   = pivotX + std::cos(rad) * len;
        const float tipY   = pivotY + std::sin(rad) * len;

        // Clip needle strictly inside glass window
        juce::Graphics::ScopedSaveState ss(g);
        g.reduceClipRegion(bounds.reduced(8, 8));

        // Soft needle shadow on dial
        g.setColour(juce::Colour(0x66000000));
        g.drawLine(pivotX + 2.0f, pivotY + 2.0f, tipX + 2.0f, tipY + 2.0f, 2.4f);

        // Crisp dark-red/black analog needle
        g.setColour(juce::Colour(0xff1A1410));
        g.drawLine(pivotX, pivotY, tipX, tipY, 1.8f);
        g.setColour(juce::Colour(0xffD93829));
        g.drawLine(pivotX + std::cos(rad) * (len * 0.65f),
                   pivotY + std::sin(rad) * (len * 0.65f),
                   tipX, tipY, 1.4f);
    }
    static const juce::Image& getKnobCyanStrip()
    {
        static const juce::Image img = juce::ImageCache::getFromMemory(
            BinaryData::knob_cyan_64_png, BinaryData::knob_cyan_64_pngSize);
        return img;
    }

    static inline void drawTexturedRackCard(juce::Graphics& g, juce::Rectangle<int> rect, bool withScrews = true)
    {
        if (rect.getWidth() < 16 || rect.getHeight() < 16)
            return;

        auto r = rect.toFloat();
        g.setColour(juce::Colour(0x99000000));
        g.fillRoundedRectangle(r.translated(1.5f, 2.5f), 6.0f);

        juce::Graphics::ScopedSaveState ss(g);
        juce::Path clip;
        clip.addRoundedRectangle(r, 5.5f);
        g.reduceClipRegion(clip);

        const auto& tile = getGunmetalTile();
        if (tile.isValid())
        {
            g.setTiledImageFill(tile, rect.getX(), rect.getY(), 1.0f);
            g.fillRect(rect);
        }
        else
        {
            g.setColour(juce::Colour(0xff1E222A));
            g.fillRect(rect);
        }

        // Subtle vertical depth vignette
        juce::ColourGradient vig(juce::Colour(0x22FFFFFF), r.getX(), r.getY(),
                                 juce::Colour(0x44000000), r.getX(), r.getBottom(), false);
        g.setGradientFill(vig);
        g.fillRect(rect);

        // Top specular bevel + dark outer seam
        g.setColour(juce::Colour(0x38FFFFFF));
        g.drawHorizontalLine(rect.getY() + 1, r.getX() + 4.0f, r.getRight() - 4.0f);
        g.setColour(juce::Colour(0xff090B0E));
        g.drawRoundedRectangle(r.reduced(0.5f), 5.5f, 1.3f);

        if (withScrews && rect.getWidth() >= 90 && rect.getHeight() >= 60)
        {
            const auto& screw = getHexScrew();
            if (screw.isValid())
            {
                const float s = 10.0f;
                const float pad = 4.0f;
                g.drawImage(screw, juce::Rectangle<float>(r.getX() + pad, r.getY() + pad, s, s));
                g.drawImage(screw, juce::Rectangle<float>(r.getRight() - pad - s, r.getY() + pad, s, s));
                g.drawImage(screw, juce::Rectangle<float>(r.getX() + pad, r.getBottom() - pad - s, s, s));
                g.drawImage(screw, juce::Rectangle<float>(r.getRight() - pad - s, r.getBottom() - pad - s, s, s));
            }
        }
    }
}

//==============================================================================
// CalibreLookAndFeel
//==============================================================================
CalibreLookAndFeel::CalibreLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, CalibrePalette::textPrimary);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::ComboBox::backgroundColourId, CalibrePalette::bgDeep);
    setColour(juce::ComboBox::outlineColourId, CalibrePalette::border);
    setColour(juce::ComboBox::textColourId, CalibrePalette::textPrimary);
    setColour(juce::ComboBox::arrowColourId, CalibrePalette::textMuted);
    setColour(juce::PopupMenu::backgroundColourId, CalibrePalette::bgPanel);
    setColour(juce::PopupMenu::textColourId, CalibrePalette::textPrimary);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, CalibrePalette::bgActive);
    setColour(juce::PopupMenu::highlightedTextColourId, CalibrePalette::accentLight);
    setColour(juce::ToggleButton::textColourId, CalibrePalette::textPrimary);
    setColour(juce::ToggleButton::tickColourId, CalibrePalette::accent);
    setColour(juce::ToggleButton::tickDisabledColourId, CalibrePalette::textDim);
    setColour(juce::TextButton::buttonColourId, CalibrePalette::bgControl);
    setColour(juce::TextButton::buttonOnColourId, CalibrePalette::bgActive);
    setColour(juce::TextButton::textColourOffId, juce::Colour(0xffD4DCE8));
    setColour(juce::TextButton::textColourOnId, juce::Colour(0xff0A0E14));
}

void CalibreLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle,
                                          float rotaryEndAngle, juce::Slider& slider)
{
    const float side = static_cast<float>(juce::jmin(width, height));
    const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    const bool enabled = slider.isEnabled();
    const bool bipolar = static_cast<bool>(slider.getProperties().getWithDefault("bipolar", false));

    // Outer calibrated LED arc
    const float arcR = side * 0.45f;
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, arcR, arcR, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff10141C));
    g.strokePath(bgArc, juce::PathStrokeType(2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    float arcStart = rotaryStartAngle;
    float arcEnd = angle;
    if (bipolar)
    {
        const double zeroNorm = slider.valueToProportionOfLength(0.0);
        const float zeroAngle = rotaryStartAngle + static_cast<float>(zeroNorm) * (rotaryEndAngle - rotaryStartAngle);
        arcStart = std::min(zeroAngle, angle);
        arcEnd   = std::max(zeroAngle, angle);
    }

    if (std::abs(arcEnd - arcStart) > 0.02f)
    {
        juce::Path valArc;
        valArc.addCentredArc(cx, cy, arcR, arcR, 0.0f, arcStart, arcEnd, true);
        const auto ledCol = bipolar ? juce::Colour(0xff38BDF8) : CalibrePalette::accent;
        if (enabled)
        {
            g.setColour(ledCol.withAlpha(0.28f));
            g.strokePath(valArc, juce::PathStrokeType(4.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        g.setColour(enabled ? ledCol : juce::Colour(0xff4B5563));
        g.strokePath(valArc, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Blit exact frame (0..63) from 64-frame photorealistic 3D PNG filmstrip
    const auto& strip = bipolar ? Caliber3DAssets::getKnobCyanStrip() : Caliber3DAssets::getKnobAmberStrip();
    if (strip.isValid())
    {
        constexpr int numFrames = 64;
        const int frameH = strip.getHeight() / numFrames;
        const int frameIdx = juce::jlimit(0, numFrames - 1, static_cast<int>(std::round(sliderPos * (numFrames - 1))));
        const float drawSize = side * 0.94f;
        g.setOpacity(enabled ? 1.0f : 0.45f);
        g.drawImage(strip,
                    static_cast<int>(cx - drawSize * 0.5f),
                    static_cast<int>(cy - drawSize * 0.5f),
                    static_cast<int>(drawSize),
                    static_cast<int>(drawSize),
                    0, frameIdx * frameH, strip.getWidth(), frameH);
        g.setOpacity(1.0f);
    }
}

void CalibreLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                              const juce::Colour&, bool isHighlighted, bool isDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();
    const auto txt = button.getButtonText().toUpperCase();

    const bool useCyan = txt.contains("PAGE 1") || txt.contains("PAGE 2")
                      || txt.contains("BAND")   || txt.contains("EQ")
                      || txt.contains("SCOPE")  || txt.contains("CLEAN");

    const juce::Image& img = (on || isDown)
        ? (useCyan ? Caliber3DAssets::getBtnOnCyan() : Caliber3DAssets::getBtnOnAmber())
        : (isHighlighted ? Caliber3DAssets::getBtnHover() : Caliber3DAssets::getBtnOff());

    g.setOpacity(button.isEnabled() ? 1.0f : 0.45f);
    Caliber3DAssets::drawNineSliceButton(g, img, bounds);
    g.setOpacity(1.0f);
}

void CalibreLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                          bool shouldDrawButtonAsHighlighted, bool /*shouldDrawButtonAsDown*/)
{
    auto bounds = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();

    const float swSize = std::min(bounds.getHeight() + 4.0f, 28.0f);
    auto swRect = juce::Rectangle<float>(bounds.getX(), bounds.getCentreY() - swSize * 0.5f, swSize, swSize);

    const juce::Image& img = on ? Caliber3DAssets::getToggleOn() : Caliber3DAssets::getToggleOff();
    g.setOpacity(button.isEnabled() ? 1.0f : 0.45f);
    if (img.isValid())
        g.drawImageWithin(img,
                          static_cast<int>(std::round(swRect.getX())),
                          static_cast<int>(std::round(swRect.getY())),
                          static_cast<int>(std::round(swRect.getWidth())),
                          static_cast<int>(std::round(swRect.getHeight())),
                          juce::RectanglePlacement::centred);
    g.setOpacity(1.0f);

    const float textX = swRect.getRight() + 4.0f;
    auto textArea = bounds.withLeft(textX);
    g.setFont(uiFont(12.0f, on));
    g.setColour(on ? juce::Colour(0xffF2E8D5)
                   : (shouldDrawButtonAsHighlighted ? juce::Colour(0xffD8DFE8) : juce::Colour(0xff9AA6B8)));
    g.drawFittedText(button.getButtonText(), textArea.toNearestInt(), juce::Justification::centredLeft, 1);
}

void CalibreLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                      int, int, int, int, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<float>(0.5f, 0.5f, static_cast<float>(width) - 1.0f, static_cast<float>(height) - 1.0f);
    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    juce::Path arrow;
    const float ax = static_cast<float>(width) - 12.0f;
    const float ay = static_cast<float>(height) * 0.5f - 2.0f;
    arrow.startNewSubPath(ax - 3.5f, ay);
    arrow.lineTo(ax, ay + 4.0f);
    arrow.lineTo(ax + 3.5f, ay);
    g.setColour(CalibrePalette::textMuted);
    g.strokePath(arrow, juce::PathStrokeType(1.4f));
}

//==============================================================================
// SpectrumEqComponent (7-Band Multi-Band EQ + HPF)
//==============================================================================
SpectrumEqComponent::SpectrumEqComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
    smoothPreDb.fill(-96.0f);
    smoothPostDb.fill(-96.0f);
    peakHoldDb.fill(-96.0f);
    sixBandDb.fill(-84.0f);
    setMouseCursor(juce::MouseCursor::CrosshairCursor);
}

float SpectrumEqComponent::freqToX(float freq) const
{
    const float usable = std::max(1.0f, static_cast<float>(getWidth()) - padLeft - padRight);
    const float clamped = juce::jlimit(20.0f, 20000.0f, freq);
    const float norm = (std::log10(clamped) - std::log10(20.0f)) / (std::log10(20000.0f) - std::log10(20.0f));
    return padLeft + norm * usable;
}

float SpectrumEqComponent::xToFreq(float x) const
{
    const float usable = std::max(1.0f, static_cast<float>(getWidth()) - padLeft - padRight);
    const float norm = juce::jlimit(0.0f, 1.0f, (x - padLeft) / usable);
    return std::pow(10.0f, std::log10(20.0f) + norm * (std::log10(20000.0f) - std::log10(20.0f)));
}

float SpectrumEqComponent::dbToY(float db) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float norm = (12.0f - db) / 24.0f;
    return padTop + norm * usable;
}

float SpectrumEqComponent::yToDb(float y) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float norm = (y - padTop) / usable;
    return juce::jlimit(-12.0f, 12.0f, 12.0f - norm * 24.0f);
}

float SpectrumEqComponent::specDbToY(float db) const
{
    const float usable = std::max(1.0f, static_cast<float>(getHeight()) - padTop - padBottom);
    const float clamped = juce::jlimit(-84.0f, -4.0f, db);
    const float norm = (-4.0f - clamped) / 80.0f;
    return padTop + norm * usable;
}

void SpectrumEqComponent::setParamPlain(const juce::String& id, float plainVal)
{
    if (auto* param = processor.apvts.getParameter(id))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainVal));
        param->endChangeGesture();
    }
}

void SpectrumEqComponent::updateFromAudio()
{
    constexpr int N = CaliberV2AudioProcessor::kFftSize;
    processor.copyLatestScopeSamples(preTime.data(), postTime.data(), nullptr, nullptr, N);

    std::fill(preFft.begin(), preFft.end(), 0.0f);
    std::fill(postFft.begin(), postFft.end(), 0.0f);
    std::copy(preTime.begin(), preTime.end(), preFft.begin());
    std::copy(postTime.begin(), postTime.end(), postFft.begin());

    window.multiplyWithWindowingTable(preFft.data(), N);
    window.multiplyWithWindowingTable(postFft.data(), N);

    fft.performFrequencyOnlyForwardTransform(preFft.data());
    fft.performFrequencyOnlyForwardTransform(postFft.data());

    const double sr = processor.getLastSampleRate();
    const double nyquist = sr * 0.5;
    const int bins = N / 2;
    const float scale = 2.0f / static_cast<float>(N);

    for (int i = 0; i < kSpecPoints; ++i)
    {
        const float norm = static_cast<float>(i) / static_cast<float>(kSpecPoints - 1);
        const float f = std::pow(10.0f, std::log10(20.0f) + norm * (std::log10(20000.0f) - std::log10(20.0f)));
        const float binF = static_cast<float>((f / nyquist) * bins);
        const int b0 = juce::jlimit(1, bins - 1, static_cast<int>(binF));
        const int b1 = juce::jlimit(1, bins - 1, b0 + 1);
        const float frac = binF - static_cast<float>(b0);

        const float preMag  = (preFft[static_cast<size_t>(b0)] * (1.0f - frac) + preFft[static_cast<size_t>(b1)] * frac) * scale;
        const float postMag = (postFft[static_cast<size_t>(b0)] * (1.0f - frac) + postFft[static_cast<size_t>(b1)] * frac) * scale;

        const float preDb  = juce::Decibels::gainToDecibels(preMag, -96.0f);
        const float postDb = juce::Decibels::gainToDecibels(postMag, -96.0f);

        smoothPreDb[static_cast<size_t>(i)]  = smoothPreDb[static_cast<size_t>(i)] * 0.72f + preDb * 0.28f;
        smoothPostDb[static_cast<size_t>(i)] = smoothPostDb[static_cast<size_t>(i)] * 0.72f + postDb * 0.28f;

        auto& hold = peakHoldDb[static_cast<size_t>(i)];
        hold = (smoothPostDb[static_cast<size_t>(i)] > hold)
            ? smoothPostDb[static_cast<size_t>(i)]
            : std::max(-96.0f, hold - 0.28f);
    }

    // 6-Band Spectral Energy for Loudness & Scope panel
    static constexpr std::array<std::pair<float, float>, 6> ranges {{
        { 20.0f, 60.0f }, { 60.0f, 250.0f }, { 250.0f, 800.0f },
        { 800.0f, 2500.0f }, { 2500.0f, 8000.0f }, { 8000.0f, 20000.0f }
    }};
    for (size_t b = 0; b < 6; ++b)
    {
        const int b0 = juce::jlimit(1, bins - 1, static_cast<int>((ranges[b].first / nyquist) * bins));
        const int b1 = juce::jlimit(b0, bins - 1, static_cast<int>((ranges[b].second / nyquist) * bins));
        float sumDb = 0.0f;
        int cnt = 0;
        for (int k = b0; k <= b1; ++k)
        {
            sumDb += juce::Decibels::gainToDecibels(postFft[static_cast<size_t>(k)] * scale, -96.0f);
            ++cnt;
        }
        const float avg = cnt > 0 ? (sumDb / static_cast<float>(cnt)) : -84.0f;
        sixBandDb[b] = sixBandDb[b] * 0.75f + avg * 0.25f;
    }

    repaint();
}

void SpectrumEqComponent::paint(juce::Graphics& g)
{
    const float w = static_cast<float>(getWidth());
    const float h = static_cast<float>(getHeight());

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(0.0f, 0.0f, w, h, 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(0.5f, 0.5f, w - 1.0f, h - 1.0f, 5.0f, 1.0f);

    // Frequency gridlines
    static constexpr std::array<float, 10> gridFreqs { 30, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 16000 };
    g.setFont(monoFont(9.5f));
    for (float f : gridFreqs)
    {
        const float x = std::round(freqToX(f)) + 0.5f;
        const bool major = (f == 100.0f || f == 1000.0f || f == 10000.0f);
        g.setColour(major ? juce::Colour(0xff202634) : juce::Colour(0xff161B24));
        g.drawVerticalLine(static_cast<int>(x), padTop, h - padBottom);

        g.setColour(CalibrePalette::textDim);
        const juce::String lbl = f >= 1000.0f ? (juce::String(static_cast<int>(f / 1000.0f)) + "k")
                                              : juce::String(static_cast<int>(f));
        g.drawText(lbl, static_cast<int>(x) - 18, static_cast<int>(h - padBottom) + 4, 36, 14, juce::Justification::centred);
    }

    // dB horizontal gridlines
    static constexpr std::array<float, 5> gridDbs { 12.0f, 6.0f, 0.0f, -6.0f, -12.0f };
    for (float db : gridDbs)
    {
        const float y = std::round(dbToY(db)) + 0.5f;
        g.setColour(db == 0.0f ? juce::Colour(0xff2C3444) : juce::Colour(0xff161B24));
        g.drawHorizontalLine(static_cast<int>(y), padLeft, w - padRight);

        g.setColour(db == 0.0f ? CalibrePalette::textMuted : CalibrePalette::textDim);
        const juce::String lbl = (db > 0.0f ? "+" : "") + juce::String(static_cast<int>(db));
        g.drawText(lbl, 2, static_cast<int>(y) - 7, static_cast<int>(padLeft) - 8, 14, juce::Justification::centredRight);
    }

    // Pre-EQ Ghost Spectrum
    const float usableW = w - padLeft - padRight;
    if (showPreSpectrum)
    {
        juce::Path prePath;
        for (int i = 0; i < kSpecPoints; ++i)
        {
            const float x = padLeft + (static_cast<float>(i) / static_cast<float>(kSpecPoints - 1)) * usableW;
            const float y = specDbToY(smoothPreDb[static_cast<size_t>(i)]);
            if (i == 0) prePath.startNewSubPath(x, y);
            else        prePath.lineTo(x, y);
        }
        g.setColour(juce::Colour::fromFloatRGBA(0.51f, 0.58f, 0.70f, 0.36f));
        g.strokePath(prePath, juce::PathStrokeType(1.1f));
    }

    // Post-EQ Spectrum Fill + Trace + Peak Hold
    {
        juce::Path postStroke, postFill, holdPath;
        postFill.startNewSubPath(padLeft, h - padBottom);
        for (int i = 0; i < kSpecPoints; ++i)
        {
            const float x = padLeft + (static_cast<float>(i) / static_cast<float>(kSpecPoints - 1)) * usableW;
            const float y = specDbToY(smoothPostDb[static_cast<size_t>(i)]);
            const float hy = specDbToY(peakHoldDb[static_cast<size_t>(i)]);
            if (i == 0)
            {
                postStroke.startNewSubPath(x, y);
                holdPath.startNewSubPath(x, hy);
            }
            else
            {
                postStroke.lineTo(x, y);
                holdPath.lineTo(x, hy);
            }
            postFill.lineTo(x, y);
        }
        postFill.lineTo(w - padRight, h - padBottom);
        postFill.closeSubPath();

        juce::ColourGradient grad(CalibrePalette::accent.withAlpha(0.24f), 0.0f, padTop,
                                  CalibrePalette::accent.withAlpha(0.0f), 0.0f, h - padBottom, false);
        g.setGradientFill(grad);
        g.fillPath(postFill);

        g.setColour(CalibrePalette::accent.withAlpha(0.72f));
        g.strokePath(postStroke, juce::PathStrokeType(1.25f));

        g.setColour(CalibrePalette::accentLight.withAlpha(0.26f));
        g.strokePath(holdPath, juce::PathStrokeType(1.0f));
    }

    // Exact Mathematical 7-Band + HPF EQ Frequency Response Curve
    const double sr = processor.getLastSampleRate();
    const float nyquistLimit = static_cast<float>(sr * 0.47);
    const bool globalBypass = processor.apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    const bool eqActive = (processor.apvts.getRawParameterValue("eqEnabled")->load() > 0.5f) && !globalBypass;

    const bool hpOn = processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const float hpF = juce::jlimit(10.0f, nyquistLimit, processor.apvts.getRawParameterValue("hpFreq")->load());
    auto cHp = juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, hpOn ? hpF : 10.0f, 0.707f);

    struct BandSnapshot
    {
        bool enabled;
        int type;
        float freq, gain, q;
        juce::dsp::IIR::Coefficients<float>::Ptr coeff;
    };
    std::array<BandSnapshot, CaliberV2AudioProcessor::kNumEqBands> snap {};

    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        auto& b = snap[static_cast<size_t>(i)];
        b.enabled = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "On"))->load() > 0.5f;
        b.type    = static_cast<int>(processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Type"))->load());
        b.freq    = juce::jlimit(20.0f, nyquistLimit, processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Freq"))->load());
        b.gain    = processor.getEffectiveEqBandGainDb(i);
        b.q       = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Q"))->load();

        const float gainLin = juce::Decibels::decibelsToGain(b.enabled ? b.gain : 0.0f);
        if (b.type == 0)
            b.coeff = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, b.freq, 0.707f, gainLin);
        else if (b.type == 2)
            b.coeff = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, b.freq, 0.707f, gainLin);
        else
            b.coeff = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, b.freq, b.q, gainLin);
    }

    const int zoneIdx = processor.tonalZoneIndex.load();
    if (zoneIdx >= 1 && zoneIdx <= kNumTonalZones)
    {
        const auto& zoneFreqs = kTonalZoneFreqs;
        const auto& targetDb  = kTonalZones[static_cast<size_t>(zoneIdx - 1)].db;
        constexpr int zoneSteps = 220;
        const double logMin = std::log10(20.0);
        const double logMax = std::log10(20000.0);

        auto sampleZoneDb = [&](double freq) -> float
        {
            const double lf = std::log10(juce::jlimit(20.0, 20000.0, freq));
            const double f0 = std::log10(static_cast<double>(zoneFreqs[0]));
            const double f7 = std::log10(static_cast<double>(zoneFreqs[7]));
            if (lf <= f0) return targetDb[0];
            if (lf >= f7) return targetDb[7];

            for (size_t b = 0; b < 7; ++b)
            {
                const double la = std::log10(static_cast<double>(zoneFreqs[b]));
                const double lb = std::log10(static_cast<double>(zoneFreqs[b + 1]));
                if (lf >= la && lf <= lb)
                {
                    const float t = static_cast<float>((lf - la) / (lb - la));
                    // Smoothstep interpolation in log-frequency space to avoid blocky shelves
                    const float s = t * t * (3.0f - 2.0f * t);
                    return targetDb[b] + (targetDb[b + 1] - targetDb[b]) * s;
                }
            }
            return targetDb[0];
        };

        juce::Path zoneBand;
        for (int i = 0; i < zoneSteps; ++i)
        {
            const float norm = static_cast<float>(i) / static_cast<float>(zoneSteps - 1);
            const double freq = std::pow(10.0, logMin + norm * (logMax - logMin));
            const float x = padLeft + norm * usableW;
            const float yTop = specDbToY(sampleZoneDb(freq) + 3.5f);
            if (i == 0) zoneBand.startNewSubPath(x, yTop);
            else        zoneBand.lineTo(x, yTop);
        }
        for (int i = zoneSteps - 1; i >= 0; --i)
        {
            const float norm = static_cast<float>(i) / static_cast<float>(zoneSteps - 1);
            const double freq = std::pow(10.0, logMin + norm * (logMax - logMin));
            const float x = padLeft + norm * usableW;
            const float yBot = specDbToY(sampleZoneDb(freq) - 3.5f);
            zoneBand.lineTo(x, yBot);
        }
        zoneBand.closeSubPath();
        g.setColour(CalibrePalette::emerald.withAlpha(0.11f));
        g.fillPath(zoneBand);
    }

    juce::Path eqStroke, eqFill;
    const float zeroY = dbToY(0.0f);
    eqFill.startNewSubPath(padLeft, zeroY);

    constexpr int curveSteps = 220;
    for (int i = 0; i < curveSteps; ++i)
    {
        const float norm = static_cast<float>(i) / static_cast<float>(curveSteps - 1);
        const double freq = std::pow(10.0, std::log10(20.0) + norm * (std::log10(20000.0) - std::log10(20.0)));
        double mag = 1.0;
        if (eqActive)
        {
            mag *= cHp->getMagnitudeForFrequency(freq, sr);
            for (const auto& b : snap)
                mag *= b.coeff->getMagnitudeForFrequency(freq, sr);
        }
        const float db = eqActive ? juce::jlimit(-14.0f, 13.5f, juce::Decibels::gainToDecibels(static_cast<float>(mag), -48.0f)) : 0.0f;
        const float x = padLeft + norm * usableW;
        const float y = dbToY(db);

        if (i == 0) eqStroke.startNewSubPath(x, y);
        else        eqStroke.lineTo(x, y);
        eqFill.lineTo(x, y);
    }
    eqFill.lineTo(w - padRight, zeroY);
    eqFill.closeSubPath();

    g.setColour(eqActive ? CalibrePalette::accent.withAlpha(0.11f) : CalibrePalette::textMuted.withAlpha(0.04f));
    g.fillPath(eqFill);
    g.setColour(eqActive ? juce::Colour(0xffF5B55F) : juce::Colour(0xff586274));
    g.strokePath(eqStroke, juce::PathStrokeType(2.0f));

    // Draggable EQ Band Nodes (HP + 1..7)
    auto drawNode = [&](int idx, float freq, float gainDb, bool bandEnabled, const juce::String& lbl) {
        const float nx = freqToX(freq);
        const float ny = dbToY(bandEnabled ? gainDb : 0.0f);
        const bool isSel = (selectedBand == idx);
        const bool active = eqActive && bandEnabled;

        if (isSel)
        {
            g.setColour(CalibrePalette::accent.withAlpha(0.18f));
            g.fillEllipse(nx - 13.0f, ny - 13.0f, 26.0f, 26.0f);
        }

        const float r = isSel ? 8.0f : 6.5f;
        g.setColour(active ? (isSel ? CalibrePalette::accent : juce::Colour(0xff181E29)) : juce::Colour(0xff12161E));
        g.fillEllipse(nx - r, ny - r, r * 2.0f, r * 2.0f);
        g.setColour(active ? CalibrePalette::accentLight : juce::Colour(0xff4E586B));
        g.drawEllipse(nx - r, ny - r, r * 2.0f, r * 2.0f, isSel ? 1.8f : 1.3f);

        g.setFont(monoFont(9.0f, true));
        g.setColour(isSel && active ? CalibrePalette::bgCanvas : (active ? CalibrePalette::accentLight : CalibrePalette::textDim));
        g.drawText(lbl, static_cast<int>(nx) - 10, static_cast<int>(ny) - 6, 20, 12, juce::Justification::centred);
    };

    if (hpOn) drawNode(0, hpF, -3.0f, true, "HP");
    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        const auto& b = snap[static_cast<size_t>(i)];
        drawNode(i + 1, b.freq, b.gain, b.enabled, juce::String(i + 1));
    }

    // Hover Coordinate HUD
    if (hasHover)
    {
        const juce::String fStr = hoverFreq >= 1000.0f
            ? (juce::String(hoverFreq / 1000.0f, hoverFreq >= 10000.0f ? 1 : 2) + " kHz")
            : (juce::String(static_cast<int>(std::round(hoverFreq))) + " Hz");
        const juce::String dStr = (hoverDb >= 0.0f ? "+" : "") + juce::String(hoverDb, 1) + " dB";
        const juce::String hudText = fStr + "  |  " + dStr;

        auto hudRect = juce::Rectangle<float>(w - 322.0f, 8.0f, 152.0f, 22.0f);
        g.setColour(CalibrePalette::bgCanvas.withAlpha(0.92f));
        g.fillRoundedRectangle(hudRect, 4.0f);
        g.setColour(CalibrePalette::border);
        g.drawRoundedRectangle(hudRect, 4.0f, 1.0f);
        g.setFont(monoFont(11.5f, true));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(hudText, hudRect.toNearestInt(), juce::Justification::centred);
    }

    // Bottom-left interaction hint
    g.setFont(uiFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    // Track Print V1: 8-band adaptive mastering curve overlay
    const bool showLiveCurve = processor.liveAutoEnabled.load();
    const bool showScanCurve = !showLiveCurve && processor.trackPrintValid.load() && processor.scanActiveEnabled.load();
    if (showLiveCurve || showScanCurve)
    {
        const auto curveCol = showLiveCurve ? juce::Colour(0xFF00C8A8) : juce::Colour(0xFF00E5FF);
        juce::Path tpPath;
        const float midY = h * 0.5f;
        const float pxPerDb = (h * 0.35f) / 6.0f; // +/-6 dB visual span
        std::array<float, 8> raw;
        for (size_t b = 0; b < 8; ++b)
            raw[b] = processor.liveSmoothOffsetDb[b];
        std::array<float, 8> smoothed;
        smoothed[0] = (raw[0] + raw[0] + raw[1]) / 3.0f;
        for (size_t b = 1; b < 7; ++b)
            smoothed[b] = (raw[b - 1] + raw[b] + raw[b + 1]) / 3.0f;
        smoothed[7] = (raw[6] + raw[7] + raw[7]) / 3.0f;

        for (size_t b = 0; b < 8; ++b)
        {
            const float x = freqToX(kTonalZoneFreqs[b]);
            const float db = juce::jlimit(-4.5f, 4.5f, smoothed[b]);
            const float y = midY - db * pxPerDb;
            if (b == 0) tpPath.startNewSubPath(x, y);
            else        tpPath.lineTo(x, y);
        }
        g.setColour(curveCol.withAlpha(0.75f));
        g.strokePath(tpPath, juce::PathStrokeType(1.6f));
        for (size_t b = 0; b < 8; ++b)
        {
            const float x = freqToX(kTonalZoneFreqs[b]);
            const float db = juce::jlimit(-4.5f, 4.5f, smoothed[b]);
            const float y = midY - db * pxPerDb;
            g.setColour(curveCol.withAlpha(0.95f));
            g.fillEllipse(x - 2.5f, y - 2.5f, 5.0f, 5.0f);
        }
        auto tpBadge = juce::Rectangle<float>(w - 158.0f, 7.0f, 148.0f, 20.0f);
        g.setColour(juce::Colour(0xDD0D131F));
        g.fillRoundedRectangle(tpBadge, 4.0f);
        g.setColour(curveCol.withAlpha(0.55f));
        g.drawRoundedRectangle(tpBadge, 4.0f, 1.0f);
        g.setFont(monoFont(12.5f, true));
        g.setColour(curveCol);
        g.drawText(showLiveCurve ? "LIVE AUTO" : "READ SCAN", tpBadge.toNearestInt(), juce::Justification::centred);
    }

    g.setFont(uiFont(11.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("Drag any of 7 EQ nodes  |  Scroll on Bell nodes for Q  |  Double-click node to flatten",
               static_cast<int>(padLeft) + 4, static_cast<int>(h - padBottom) - 17, 520, 16,
               juce::Justification::centredLeft);

    // V2 8-Band Dynamic EQ frequency ticks, live offset pills & bottom activity strip
    {
        const auto& scanSnap = processor.scanWorker.getLatestSnapshot();
        const bool hasSnap = (scanSnap.version > 0);
        const float stripY = h - padBottom + 3.0f;
        const float maxStripH = 6.0f;
        g.setFont(monoFont(11.5f, true));

        for (int b = 0; b < calibre::v2::kNumDynBands; ++b)
        {
            const float fHz = kTonalZoneFreqs[static_cast<size_t>(b)];
            if (fHz <= 0.0f) continue;
            const float x = freqToX(fHz);
            if (x < padLeft || x > w - padRight) continue;

            const float offsetDb = hasSnap
                ? juce::jlimit(-9.0f, 9.0f, scanSnap.suggestedOffsetDb[static_cast<size_t>(b)])
                : 0.0f;
            const float normMag = juce::jlimit(0.0f, 1.0f, std::abs(offsetDb) / 9.0f);

            g.setColour(juce::Colour(0x38FFB347));
            g.drawVerticalLine(static_cast<int>(std::round(x)), padTop, h - padBottom);

            const float barH = 2.0f + normMag * (maxStripH - 2.0f);
            const juce::Colour bandCol = offsetDb >= 0.0f
                ? juce::Colour(0xFF4ADE80)
                : juce::Colour(0xFFFFB347);
            g.setColour(bandCol.withAlpha(hasSnap ? (0.45f + 0.50f * normMag) : 0.35f));
            g.fillRoundedRectangle(x - 10.0f, stripY + (maxStripH - barH), 20.0f, barH, 2.0f);

            if (hasSnap && std::abs(offsetDb) >= 0.25f)
            {
                const juce::String pill = (offsetDb > 0.0f ? "+" : "") + juce::String(offsetDb, 1);
                const float pillY = padTop + 5.0f;
                g.setColour(juce::Colour(0xE6111622));
                g.fillRoundedRectangle(x - 22.0f, pillY, 44.0f, 18.0f, 4.0f);
                g.setColour(bandCol.withAlpha(0.65f));
                g.drawRoundedRectangle(x - 22.0f, pillY, 44.0f, 18.0f, 4.0f, 1.0f);
                g.setColour(bandCol);
                g.drawText(pill, static_cast<int>(x) - 22, static_cast<int>(pillY), 44, 18,
                           juce::Justification::centred);
            }
        }

        const juce::String tag = hasSnap
            ? ("V2 DYN-8  v" + juce::String(scanSnap.version))
            : juce::String("V2 DYN-8");
        auto dynBadge = juce::Rectangle<float>(w - 158.0f, 30.0f, 148.0f, 20.0f);
        g.setColour(juce::Colour(0xDD0D131F));
        g.fillRoundedRectangle(dynBadge, 4.0f);
        g.setColour(juce::Colour(0xFFFFB347).withAlpha(0.55f));
        g.drawRoundedRectangle(dynBadge, 4.0f, 1.0f);
        g.setFont(monoFont(12.5f, true));
        g.setColour(juce::Colour(0xFFFFB347));
        g.drawText(tag, dynBadge.toNearestInt(), juce::Justification::centred);
    }
}

int SpectrumEqComponent::hitTestNode(juce::Point<float> pos) const
{
    int bestIdx = -1;
    float bestDist = 16.0f;

    auto test = [&](int idx, float freq, float gainDb, bool enabled) {
        const float nx = freqToX(freq);
        const float ny = dbToY(enabled ? gainDb : 0.0f);
        const float d = pos.getDistanceFrom({ nx, ny });
        if (d < bestDist)
        {
            bestDist = d;
            bestIdx = idx;
        }
    };

    for (int i = 0; i < CaliberV2AudioProcessor::kNumEqBands; ++i)
    {
        const bool on = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "On"))->load() > 0.5f;
        const float f = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Freq"))->load();
        const float g = processor.apvts.getRawParameterValue(CaliberV2AudioProcessor::eqParamId(i, "Gain"))->load();
        test(i + 1, f, g, on);
    }

    if (processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f)
        test(0, processor.apvts.getRawParameterValue("hpFreq")->load(), -3.0f, true);

    return bestIdx;
}

void SpectrumEqComponent::mouseDown(const juce::MouseEvent& e)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 0)
    {
        draggingBand = hit;
        selectedBand = hit;
        if (onBandSelected) onBandSelected(hit);
        repaint();
    }
}

void SpectrumEqComponent::mouseDrag(const juce::MouseEvent& e)
{
    hoverFreq = xToFreq(e.position.x);
    hoverDb   = yToDb(e.position.y);
    hasHover  = true;

    if (draggingBand < 0) return;

    if (draggingBand == 0)
    {
        setParamPlain("hpFreq", juce::jlimit(20.0f, 160.0f, std::round(hoverFreq)));
        setParamPlain("hpEnabled", 1.0f);
    }
    else if (draggingBand >= 1 && draggingBand <= CaliberV2AudioProcessor::kNumEqBands)
    {
        const int bIdx = draggingBand - 1;
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "Freq"), juce::jlimit(25.0f, 18000.0f, std::round(hoverFreq)));
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "Gain"), juce::jlimit(-12.0f, 12.0f, hoverDb));
        setParamPlain(CaliberV2AudioProcessor::eqParamId(bIdx, "On"), 1.0f);
    }
    repaint();
}

void SpectrumEqComponent::mouseUp(const juce::MouseEvent&)
{
    draggingBand = -1;
}

void SpectrumEqComponent::mouseMove(const juce::MouseEvent& e)
{
    hoverFreq = xToFreq(e.position.x);
    hoverDb   = yToDb(e.position.y);
    hasHover  = true;
    repaint();
}

void SpectrumEqComponent::mouseExit(const juce::MouseEvent&)
{
    hasHover = false;
    repaint();
}

void SpectrumEqComponent::mouseDoubleClick(const juce::MouseEvent& e)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 1 && hit <= CaliberV2AudioProcessor::kNumEqBands)
    {
        setParamPlain(CaliberV2AudioProcessor::eqParamId(hit - 1, "Gain"), 0.0f);
        repaint();
    }
}

void SpectrumEqComponent::mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    const int hit = hitTestNode(e.position);
    if (hit >= 1 && hit <= CaliberV2AudioProcessor::kNumEqBands)
    {
        const int bIdx = hit - 1;
        const int type = static_cast<int>(processor.apvts.getRawParameterValue(
            CaliberV2AudioProcessor::eqParamId(bIdx, "Type"))->load());
        if (type == 1)
        {
            const juce::String qId = CaliberV2AudioProcessor::eqParamId(bIdx, "Q");
            const float cur = processor.apvts.getRawParameterValue(qId)->load();
            const float next = juce::jlimit(0.4f, 8.0f, cur + (wheel.deltaY > 0.0f ? 0.2f : -0.2f));
            setParamPlain(qId, next);
            repaint();
        }
    }
}

//==============================================================================
// VectorscopeComponent
//==============================================================================
VectorscopeComponent::VectorscopeComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
}

void VectorscopeComponent::resized()
{
    const int scopeH = std::max(64, getHeight() - 46);
    const int w = std::max(64, getWidth());
    phosphorImage = juce::Image(juce::Image::ARGB, w, scopeH, true);
    juce::Graphics ig(phosphorImage);
    ig.fillAll(CalibrePalette::bgDeep);
}

void VectorscopeComponent::updateFromAudio()
{
    processor.copyLatestScopeSamples(nullptr, nullptr, leftBuf.data(), rightBuf.data(),
                                     static_cast<int>(leftBuf.size()));
    phaseCorrelation = processor.meterPhaseCorr.load();

    if (phosphorImage.isValid())
    {
        juce::Graphics ig(phosphorImage);
        ig.setColour(CalibrePalette::bgDeep.withAlpha(0.32f));
        ig.fillRect(phosphorImage.getBounds());

        const float cx = static_cast<float>(phosphorImage.getWidth()) * 0.5f;
        const float cy = static_cast<float>(phosphorImage.getHeight()) * 0.5f;
        const float radius = std::min(cx, cy) * 0.84f;

        // Slightly faster decay so wide stereo doesn't build a solid box
        ig.setColour(CalibrePalette::bgDeep.withAlpha(0.22f));
        ig.fillRect(phosphorImage.getBounds());

        juce::Path trace;
        bool hasPoint = false;
        float prevX = 0.0f, prevY = 0.0f;

        for (size_t i = 0; i < leftBuf.size(); i += 2)
        {
            const float l = leftBuf[i];
            const float r = rightBuf[i];
            if (!std::isfinite(l) || !std::isfinite(r))
                continue;

            const float side = (l - r) * 0.70710678f;
            const float mid  = (l + r) * 0.70710678f;

            // Keep coordinates within the circular graticule instead of clipping to a square
            float dx = side * radius;
            float dy = -mid * radius;
            const float dist = std::sqrt(dx * dx + dy * dy);
            if (dist > radius && dist > 1e-6f)
            {
                const float s = radius / dist;
                dx *= s;
                dy *= s;
            }

            const float px = cx + dx;
            const float py = cy + dy;

            if (!hasPoint)
            {
                trace.startNewSubPath(px, py);
                hasPoint = true;
            }
            else if (std::abs(px - prevX) < radius * 0.45f && std::abs(py - prevY) < radius * 0.45f)
            {
                trace.lineTo(px, py);
            }
            else
            {
                trace.startNewSubPath(px, py);
            }
            prevX = px;
            prevY = py;
        }

        ig.setColour(CalibrePalette::accent.withAlpha(0.55f));
        ig.strokePath(trace, juce::PathStrokeType(1.15f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    repaint();
}

void VectorscopeComponent::paint(juce::Graphics& g)
{
    const int w = getWidth();
    const int scopeH = std::max(64, getHeight() - 46);
    auto scopeRect = juce::Rectangle<int>(0, 0, w, scopeH);

    if (phosphorImage.isValid())
        g.drawImageAt(phosphorImage, 0, 0);
    else
    {
        g.setColour(CalibrePalette::bgDeep);
        g.fillRect(scopeRect);
    }

    const float cx = static_cast<float>(w) * 0.5f;
    const float cy = static_cast<float>(scopeH) * 0.5f;
    const float radius = std::min(cx, cy) * 0.82f;
    const float diag = radius * 0.7071f;

    g.setColour(juce::Colour(0xff1C222E));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);
    g.drawEllipse(cx - radius * 0.5f, cy - radius * 0.5f, radius, radius, 1.0f);
    g.drawLine(cx, cy - radius, cx, cy + radius, 1.0f);
    g.drawLine(cx - radius, cy, cx + radius, cy, 1.0f);

    g.setColour(juce::Colour(0xff171C26));
    g.drawLine(cx - diag, cy - diag, cx + diag, cy + diag, 1.0f);
    g.drawLine(cx + diag, cy - diag, cx - diag, cy + diag, 1.0f);

    g.setFont(monoFont(9.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("M", static_cast<int>(cx) - 8, static_cast<int>(cy - radius) - 13, 16, 12, juce::Justification::centred);
    g.drawText("L", static_cast<int>(cx - diag) - 14, static_cast<int>(cy - diag) - 11, 14, 12, juce::Justification::centred);
    g.drawText("R", static_cast<int>(cx + diag) + 2,  static_cast<int>(cy - diag) - 11, 14, 12, juce::Justification::centred);

    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(scopeRect.toFloat().reduced(0.5f), 4.0f, 1.0f);

    const int barTop = scopeH + 6;
    const bool good = phaseCorrelation >= 0.35f;
    const bool wide = phaseCorrelation >= 0.0f && !good;
    const juce::Colour statusCol = good ? CalibrePalette::emerald : (wide ? CalibrePalette::accent : CalibrePalette::crimson);
    const juce::String statusTxt = (phaseCorrelation >= 0.0f ? "+" : "") + juce::String(phaseCorrelation, 2)
        + (good ? "  In Phase" : (wide ? "  Wide Stereo" : "  Phase Warning"));

    g.setFont(uiFont(10.5f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("Phase Correlation", 0, barTop, 110, 14, juce::Justification::centredLeft);

    g.setFont(monoFont(10.5f, true));
    g.setColour(statusCol);
    g.drawText(statusTxt, 100, barTop, w - 100, 14, juce::Justification::centredRight);

    auto trackRect = juce::Rectangle<float>(0.0f, static_cast<float>(barTop + 18), static_cast<float>(w), 8.0f);
    g.setColour(juce::Colour(0xff161B24));
    g.fillRoundedRectangle(trackRect, 2.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(trackRect, 2.0f, 1.0f);
    g.setColour(juce::Colour(0xff364054));
    g.drawVerticalLine(w / 2, trackRect.getY(), trackRect.getBottom());

    const float norm = (phaseCorrelation + 1.0f) * 0.5f;
    const float markerX = juce::jlimit(4.0f, static_cast<float>(w) - 4.0f, norm * static_cast<float>(w));
    g.setColour(statusCol);
    g.fillRoundedRectangle(markerX - 3.5f, trackRect.getY() + 1.0f, 7.0f, 6.0f, 1.5f);

    g.setFont(monoFont(9.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("-1", 0, barTop + 27, 20, 11, juce::Justification::centredLeft);
    g.drawText("0",  w / 2 - 10, barTop + 27, 20, 11, juce::Justification::centred);
    g.drawText("+1", w - 20, barTop + 27, 20, 11, juce::Justification::centredRight);
}

//==============================================================================
// StereoMetersComponent
//==============================================================================
StereoMetersComponent::StereoMetersComponent(CaliberV2AudioProcessor& proc)
    : processor(proc)
{
    resetButton.onClick = [this]() { processor.resetMeters(); };
    addAndMakeVisible(resetButton);
}

void StereoMetersComponent::resized()
{
    resetButton.setBounds(getWidth() - 122, getHeight() - 26, 116, 22);
}

void StereoMetersComponent::updateFromAudio()
{
    peakL          = processor.meterPeakL.load();
    peakR          = processor.meterPeakR.load();
    rmsL           = processor.meterRmsL.load();
    rmsR           = processor.meterRmsR.load();
    truePeakMax    = processor.meterTruePeakMax.load();
    momentaryLufs  = processor.meterMomentaryLufs.load();
    shortTermLufs  = processor.meterShortTermLufs.load();
    integratedLufs = processor.meterIntegratedLufs.load();
    dynamicRange   = processor.meterDynamicRange.load();
    lraLu          = processor.meterLraLu.load();
    autoGainDb     = processor.meterAutoGainDb.load();
    compGr         = processor.meterCompGr.load();
    limGr          = processor.meterLimGr.load();
    repaint();
}

void StereoMetersComponent::paint(juce::Graphics& g)
{
    const int w = getWidth();
    const int meterBoxH = std::max(140, getHeight() - 196);
    auto meterBox = juce::Rectangle<int>(0, 0, w, meterBoxH);

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(meterBox.toFloat(), 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(meterBox.toFloat().reduced(0.5f), 5.0f, 1.0f);

    const int barTop = 12;
    const int barH = meterBoxH - 32;
    auto dbToNorm = [](float db) { return juce::jlimit(0.0f, 1.0f, (db + 54.0f) / 54.0f); };

    g.setFont(monoFont(9.0f));
    g.setColour(CalibrePalette::textDim);
    static constexpr std::array<int, 7> ticks { 0, -6, -12, -18, -24, -36, -48 };
    for (int t : ticks)
    {
        const float y = static_cast<float>(barTop) + (1.0f - dbToNorm(static_cast<float>(t))) * static_cast<float>(barH);
        g.drawText(juce::String(t), 4, static_cast<int>(y) - 6, 24, 12, juce::Justification::centredRight);
    }

    auto drawStereoBar = [&](int x, int bw, float peakDb, float rmsDb, const juce::String& lbl) {
        auto r = juce::Rectangle<int>(x, barTop, bw, barH);
        g.setColour(juce::Colour(0xff151A23));
        g.fillRect(r);
        g.setColour(juce::Colour(0xff202634));
        g.drawRect(r);

        juce::ColourGradient grad(CalibrePalette::emerald, 0.0f, static_cast<float>(barTop + barH),
                                  CalibrePalette::crimson, 0.0f, static_cast<float>(barTop), false);
        grad.addColour(0.70, CalibrePalette::emerald);
        grad.addColour(0.86, CalibrePalette::accent);

        const int rmsPx = static_cast<int>(dbToNorm(rmsDb) * static_cast<float>(barH));
        const int pkPx  = static_cast<int>(dbToNorm(peakDb) * static_cast<float>(barH));

        if (rmsPx > 0)
        {
            g.setGradientFill(grad);
            g.fillRect(x + 1, barTop + barH - rmsPx, bw - 2, rmsPx);
        }
        if (pkPx > rmsPx)
        {
            g.setGradientFill(grad);
            g.setOpacity(0.45f);
            g.fillRect(x + 1, barTop + barH - pkPx, bw - 2, pkPx - rmsPx);
            g.setOpacity(1.0f);
        }
        if (pkPx > 2)
        {
            g.setColour(peakDb > -1.0f ? CalibrePalette::crimson : CalibrePalette::accentLight);
            g.fillRect(x + 1, barTop + barH - pkPx, bw - 2, 2);
        }

        g.setFont(monoFont(9.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(lbl, x - 2, barTop + barH + 3, bw + 4, 14, juce::Justification::centred);
    };

    auto drawGrBar = [&](int x, int bw, float grDb, juce::Colour col, const juce::String& lbl) {
        auto r = juce::Rectangle<int>(x, barTop, bw, barH);
        g.setColour(juce::Colour(0xff151A23));
        g.fillRect(r);
        g.setColour(juce::Colour(0xff202634));
        g.drawRect(r);

        const float norm = juce::jlimit(0.0f, 1.0f, std::abs(grDb) / 16.0f);
        const int px = static_cast<int>(norm * static_cast<float>(barH));
        if (px > 0)
        {
            g.setColour(col);
            g.fillRect(x + 1, barTop + 1, bw - 2, std::min(barH - 2, px));
        }

        g.setFont(monoFont(8.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(lbl, x - 4, barTop + barH + 3, bw + 8, 14, juce::Justification::centred);
    };

    const int stereoW = std::max(18, (w - 114) / 2);
    const int xL = 36;
    const int xR = xL + stereoW + 8;
    drawStereoBar(xL, stereoW, peakL, rmsL, "L");
    drawStereoBar(xR, stereoW, peakR, rmsR, "R");

    const int divX = xR + stereoW + 10;
    g.setColour(CalibrePalette::divider);
    g.drawVerticalLine(divX, static_cast<float>(barTop), static_cast<float>(barTop + barH));

    drawGrBar(divX + 10, 18, compGr, CalibrePalette::accent, "CMP");
    drawGrBar(divX + 34, 18, limGr,  CalibrePalette::crimson, "LIM");

    const int cardY = meterBoxH + 10;
    const int cardH = getHeight() - cardY;
    auto card = juce::Rectangle<int>(0, cardY, w, cardH);

    g.setColour(CalibrePalette::bgDeep.withAlpha(0.92f));
    g.fillRoundedRectangle(card.toFloat(), 5.0f);
    g.setColour(CalibrePalette::border);
    g.drawRoundedRectangle(card.toFloat().reduced(0.5f), 5.0f, 1.0f);

    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    const int tIdx = juce::jlimit(0, static_cast<int>(targets.size()) - 1, processor.activeTargetIndex.load());
    const auto& spec = targets[static_cast<size_t>(tIdx)];

    const bool hasInt = integratedLufs > -65.0f;
    const float delta = integratedLufs - spec.targetLufs;
    juce::String statusLabel = "Awaiting Audio";
    juce::Colour statusCol = CalibrePalette::textDim;
    if (hasInt)
    {
        if (std::abs(delta) <= spec.toleranceLufs)
        {
            statusLabel = "On Target";
            statusCol = CalibrePalette::emerald;
        }
        else if (delta > spec.toleranceLufs)
        {
            statusLabel = "Hot (+" + juce::String(delta, 1) + " LU)";
            statusCol = CalibrePalette::accent;
        }
        else
        {
            statusLabel = "Quiet (" + juce::String(delta, 1) + " LU)";
            statusCol = juce::Colour(0xff8FA2C2);
        }
    }

    g.setFont(uiFont(10.5f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("Integrated Loudness", 10, cardY + 7, 130, 14, juce::Justification::centredLeft);

    g.setFont(monoFont(18.0f, true));
    g.setColour(CalibrePalette::textPrimary);
    const juce::String intStr = hasInt ? juce::String(integratedLufs, 1) : "--.-";
    g.drawText(intStr, 10, cardY + 21, 68, 22, juce::Justification::centredLeft);
    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("LUFS", 72, cardY + 26, 40, 14, juce::Justification::centredLeft);

    g.setFont(uiFont(10.5f, true));
    g.setColour(statusCol);
    g.drawText(statusLabel, w - 126, cardY + 10, 116, 14, juce::Justification::centredRight);
    g.setFont(monoFont(9.5f));
    g.setColour(CalibrePalette::textDim);
    g.drawText("Target " + juce::String(spec.targetLufs, 1) + " LUFS", w - 126, cardY + 26, 116, 14, juce::Justification::centredRight);

    const int r2Y = cardY + 50;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r2Y, 1.0f, static_cast<float>(w - 1));
    g.drawVerticalLine(w / 2, static_cast<float>(r2Y), static_cast<float>(r2Y + 92));

    auto drawCell = [&](int cx, int cy, int cw, const juce::String& title, const juce::String& val,
                        const juce::String& unit, juce::Colour valCol) {
        g.setFont(uiFont(10.0f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(title, cx + 10, cy + 5, cw - 14, 13, juce::Justification::centredLeft);
        g.setFont(monoFont(13.0f, true));
        g.setColour(valCol);
        g.drawText(val + " " + unit, cx + 10, cy + 20, cw - 14, 18, juce::Justification::centredLeft);
    };

    drawCell(0, r2Y, w / 2, "Short-Term (3s)",
             shortTermLufs > -65.0f ? juce::String(shortTermLufs, 1) : "--.-", "LUFS", CalibrePalette::textPrimary);
    drawCell(w / 2, r2Y, w / 2, "Momentary",
             momentaryLufs > -65.0f ? juce::String(momentaryLufs, 1) : "--.-", "LUFS", CalibrePalette::textPrimary);

    const int r3Y = r2Y + 46;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r3Y, 1.0f, static_cast<float>(w - 1));

    const bool tpOver = truePeakMax > spec.maxTruePeak + 0.05f;
    drawCell(0, r3Y, w / 2, "True Peak Max",
             truePeakMax > -90.0f ? juce::String(truePeakMax, 2) : "-inf", "dBTP",
             tpOver ? CalibrePalette::crimson : CalibrePalette::textPrimary);
    const juce::String dynTxt = (dynamicRange > 0.1f ? juce::String(dynamicRange, 1) : "--.-")
        + " / " + (lraLu > 0.1f ? juce::String(lraLu, 1) : "--.-");
    drawCell(w / 2, r3Y, w / 2, "PLR / LRA (R128)",
             dynTxt, "LU", CalibrePalette::textPrimary);

    const int r4Y = r3Y + 46;
    g.setColour(CalibrePalette::divider);
    g.drawHorizontalLine(r4Y, 1.0f, static_cast<float>(w - 1));
    g.setFont(monoFont(10.0f));
    g.setColour(CalibrePalette::textMuted);
    g.drawText("GR: " + juce::String(compGr, 1) + " / " + juce::String(limGr, 1) + " dB",
               10, r4Y + 8, w - 134, 16, juce::Justification::centredLeft);
}

//==============================================================================
// LoudnessScopePanel (Expanded Loudness & Scope View)
//==============================================================================
LoudnessScopePanel::LoudnessScopePanel(CaliberV2AudioProcessor& proc, SpectrumEqComponent& specSource)
    : processor(proc),
      spectrumSource(specSource),
      bigVectorscope(proc),
      sideMeters(proc)
{
    addAndMakeVisible(bigVectorscope);
    addAndMakeVisible(sideMeters);
}

void LoudnessScopePanel::updateFromAudio()
{
    bigVectorscope.updateFromAudio();
    sideMeters.updateFromAudio();
    repaint();
}

void LoudnessScopePanel::resized()
{
    // Local bounds correspond to canonical (0, 122, 1280, 678) -> globalY = 122 + localY
    const float sx = getWidth()  / 1280.0f;
    const float sy = getHeight() / 678.0f;
    auto R = [sx, sy](float x, float gy, float rw, float rh) {
        const float ly = gy - 122.0f;
        const int x0 = juce::roundToInt(x * sx);
        const int y0 = juce::roundToInt(ly * sy);
        const int x1 = juce::roundToInt((x + rw) * sx);
        const int y1 = juce::roundToInt((ly + rh) * sy);
        return juce::Rectangle<int>(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
    };

    bigVectorscope.setBounds(R(54.0f, 170.0f, 414.0f, 274.0f));
    complianceCardBounds = R(490.0f, 128.0f, 452.0f, 664.0f);
    sideMeters.setBounds(R(962.0f, 170.0f, 266.0f, 610.0f));
}

void LoudnessScopePanel::mouseDown(const juce::MouseEvent& e)
{
    if (!complianceCardBounds.contains(e.getPosition()))
        return;

    const float sy = getHeight() / 678.0f;
    const int listTop = complianceCardBounds.getY() + juce::roundToInt(48.0f * sy);
    const int rowH    = std::max(1, (complianceCardBounds.getHeight() - juce::roundToInt(60.0f * sy)) / 5);
    const int idx     = (e.getPosition().y - listTop) / rowH;
    if (idx >= 0 && idx < 5)
    {
        processor.activeTargetIndex.store(idx);
        if (onTargetSelected) onTargetSelected(idx);
        repaint();
    }
}

void LoudnessScopePanel::paint(juce::Graphics& g)
{
    // Transparent overlay: full 3D raytraced chassis_page2_scope.png is rendered underneath by the parent editor!
    const float sx = getWidth()  / 1280.0f;
    const float sy = getHeight() / 678.0f;
    auto R = [sx, sy](float x, float gy, float rw, float rh) {
        const float ly = gy - 122.0f;
        const int x0 = juce::roundToInt(x * sx);
        const int y0 = juce::roundToInt(ly * sy);
        const int x1 = juce::roundToInt((x + rw) * sx);
        const int y1 = juce::roundToInt((ly + rh) * sy);
        return juce::Rectangle<int>(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
    };

    auto topScopeCard = R(40.0f,  128.0f, 442.0f, 328.0f);
    auto leftCol      = R(40.0f,  464.0f, 442.0f, 328.0f);
    auto midCol       = R(490.0f, 128.0f, 452.0f, 664.0f);
    auto rightCol     = R(950.0f, 128.0f, 290.0f, 664.0f);

    auto drawCard = [&](juce::Rectangle<int> r, const juce::String& title, const juce::String& sub) {
        const int padX = juce::roundToInt(20.0f * sx);
        const int hdrH = juce::roundToInt(34.0f * sy);
        g.setFont(uiFont(12.2f * std::sqrt(sx), true));
        g.setColour(juce::Colour(0xffEAE3D5));
        g.drawText(title.toUpperCase(), r.getX() + padX, r.getY() + 2, r.getWidth() - juce::roundToInt(148.0f * sx), hdrH,
                   juce::Justification::centredLeft);
        g.setFont(monoFont(9.5f * std::sqrt(sx)));
        g.setColour(juce::Colour(0xff929FB3));
        g.drawText(sub.toUpperCase(), r.getRight() - juce::roundToInt(156.0f * sx), r.getY() + 2,
                   juce::roundToInt(136.0f * sx), hdrH, juce::Justification::centredRight);
    };

    drawCard(topScopeCard, "Stereo Vectorscope", "Lissajous M/S Field");
    drawCard(leftCol,      "Spectral Energy Balance", "Post-Chain dBFS");
    drawCard(midCol,       "Platform Delivery Compliance", "Click to set target");
    drawCard(rightCol,     "Master Output & LUFS", "ITU-R BS.1770");

    static constexpr std::array<const char*, 6> bandNames  { "Sub", "Bass", "Low-Mid", "Midrange", "Presence", "Air" };
    static constexpr std::array<const char*, 6> bandRanges { "20-60 Hz", "60-250 Hz", "250-800 Hz", "800-2.5k", "2.5k-8k", "8k-20k Hz" };
    const auto& energies = spectrumSource.getSixBandEnergyDb();

    const int bandAreaY = leftCol.getY() + juce::roundToInt(48.0f * sy);
    const int rowStep = std::max(18, juce::roundToInt(44.0f * sy));
    for (int i = 0; i < 6; ++i)
    {
        const int y = bandAreaY + i * rowStep;
        const float db = energies[static_cast<size_t>(i)];
        const float pct = juce::jlimit(0.0f, 1.0f, (db + 84.0f) / 76.0f);

        g.setFont(uiFont(11.5f, true));
        g.setColour(CalibrePalette::textPrimary);
        g.drawText(bandNames[static_cast<size_t>(i)], leftCol.getX() + 16, y, 80, 14, juce::Justification::centredLeft);
        g.setFont(monoFont(9.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(bandRanges[static_cast<size_t>(i)], leftCol.getX() + 16, y + 13, 84, 12, juce::Justification::centredLeft);

        const int barX = leftCol.getX() + juce::roundToInt(106.0f * sx);
        const int barW = std::max(60, juce::roundToInt(264.0f * sx));
        auto barRect = juce::Rectangle<float>(static_cast<float>(barX), static_cast<float>(y + juce::roundToInt(8.0f * sy)), static_cast<float>(barW), std::max(6.0f, 8.0f * sy));
        g.setColour(CalibrePalette::bgDeep);
        g.fillRoundedRectangle(barRect, 2.0f);
        g.setColour(CalibrePalette::border);
        g.drawRoundedRectangle(barRect, 2.0f, 1.0f);
        g.setColour(CalibrePalette::accent);
        g.fillRoundedRectangle(barRect.withWidth(barRect.getWidth() * pct), 2.0f);

        g.setFont(monoFont(10.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(db > -79.0f ? (juce::String(static_cast<int>(std::round(db))) + " dB") : "--",
                   leftCol.getRight() - 64, y + 5, 48, 14, juce::Justification::centredRight);
    }

    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    const int activeT = processor.activeTargetIndex.load();
    const float curLufs = processor.meterIntegratedLufs.load();
    const float curTp   = processor.meterTruePeakMax.load();
    const bool hasLufs  = curLufs > -60.0f;

    const int listTop = midCol.getY() + 48;
    const int rowH = (midCol.getHeight() - 60) / 5;
    for (int i = 0; i < 5; ++i)
    {
        const auto& spec = targets[static_cast<size_t>(i)];
        auto row = juce::Rectangle<int>(midCol.getX() + 10, listTop + i * rowH, midCol.getWidth() - 20, rowH - 6);
        const bool selected = (i == activeT);

        if (selected)
        {
            g.setColour(juce::Colour(0xff191E28).withAlpha(0.92f));
            g.fillRoundedRectangle(row.toFloat(), 4.0f);
            g.setColour(CalibrePalette::accent.withAlpha(0.45f));
            g.drawRoundedRectangle(row.toFloat(), 4.0f, 1.0f);
        }

        g.setFont(uiFont(12.0f, true));
        g.setColour(selected ? CalibrePalette::accentLight : CalibrePalette::textPrimary);
        g.drawText(spec.name, row.getX() + 10, row.getY() + 6, row.getWidth() - 140, 16, juce::Justification::centredLeft);

        g.setFont(monoFont(10.5f));
        g.setColour(CalibrePalette::textMuted);
        g.drawText(juce::String(static_cast<int>(spec.targetLufs)) + " LUFS  |  " + juce::String(spec.maxTruePeak, 1) + " dBTP",
                   row.getRight() - 150, row.getY() + 7, 140, 15, juce::Justification::centredRight);

        g.setFont(uiFont(10.5f));
        g.setColour(CalibrePalette::textDim);
        g.drawText(spec.notes, row.getX() + 10, row.getY() + 24, row.getWidth() - 20, 15, juce::Justification::centredLeft);

        const float delta = curLufs - spec.targetLufs;
        const bool lufsPass = hasLufs && std::abs(delta) <= spec.toleranceLufs;
        const bool tpSafe   = curTp <= spec.maxTruePeak + 0.05f;

        g.setFont(monoFont(10.0f));
        g.setColour(!hasLufs ? CalibrePalette::textDim : (lufsPass ? CalibrePalette::emerald : CalibrePalette::accent));
        const juce::String lTxt = !hasLufs ? "Loudness: Waiting"
            : (lufsPass ? ("Loudness: Pass (" + juce::String(delta >= 0 ? "+" : "") + juce::String(delta, 1) + " LU)")
                        : ("Loudness: " + juce::String(delta >= 0 ? "+" : "") + juce::String(delta, 1) + " LU offset"));
        g.drawText(lTxt, row.getX() + 10, row.getY() + 43, 210, 14, juce::Justification::centredLeft);

        g.setColour(tpSafe ? CalibrePalette::emerald : CalibrePalette::crimson);
        g.drawText(tpSafe ? "True Peak: Safe" : "True Peak: Over Ceiling",
                   row.getRight() - 155, row.getY() + 43, 145, 14, juce::Justification::centredRight);
    }

}

//==============================================================================
// Main CaliberV2AudioProcessorEditor
//==============================================================================
CaliberV2AudioProcessorEditor::CaliberV2AudioProcessorEditor(CaliberV2AudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      spectrumEq(p),
      rackMeters(p),
      rackVectorscope(p),
      loudnessScopePanel(p, spectrumEq)
{
    v2MatchScanStrip = std::make_unique<calibre::v2::MatchScanStrip>(
        processor.apvts,
        [this](calibre::v2::ScanMode mode) { processor.startV2Scan(mode, false); },
        [this](calibre::v2::ScanMode mode) { processor.stopV2Scan(mode); },
        [this]() { processor.resetV2Profiles(); },
        [this](bool autoArm) { processor.applyV2MatchToEq(autoArm); });
    addAndMakeVisible(*v2MatchScanStrip);
    setLookAndFeel(&calibreLnf);
    const int savedBgMode = processor.uiBgMode.load();
    if (savedBgMode == 6 && processor.uiBgImagePath.isNotEmpty())
    {
        juce::File bgFile(processor.uiBgImagePath);
        auto loaded = bgFile.existsAsFile() ? juce::ImageFileFormat::loadFrom(bgFile) : juce::Image();
        bgImage = loaded.isValid() ? loaded : juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
    }
    else
    {
        bgImage = juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
    }

    setResizable(true, true);
    setResizeLimits(1024, 640, 1920, 1200);
    if (auto* c = getConstrainer())
        c->setFixedAspectRatio(1280.0 / 800.0);
    {
        const int savedW = processor.uiEditorWidth.load();
        const int initW  = juce::jlimit(1024, 1920, savedW >= 1024 ? savedW : 1280);
        const int initH  = juce::roundToInt(initW * (800.0 / 1280.0));
        setSize(initW, initH);
    }

    // Top Navigation Tabs & Live Background Switcher
    tabRackBtn.onClick  = [this]() { switchView(0); };
    tabScopeBtn.onClick = [this]() { switchView(1); };
    tabDynBtn.setClickingTogglesState(true);
    tabDynBtn.onClick = [this]() { switchView(2); };
    addAndMakeVisible(tabDynBtn);
    bgPickerBtn.setButtonText("Studio");
    bgPickerBtn.onClick = [this]() {
        juce::PopupMenu menu;

        juce::PopupMenu finishMenu;
        const int curBg = processor.uiBgMode.load();
        finishMenu.addItem(101, "Stealth Gunmetal",        true, curBg == 0);
        finishMenu.addItem(102, "Neve RAF Blue-Grey",      true, curBg == 1);
        finishMenu.addItem(103, "API Midnight Cobalt",     true, curBg == 2);
        finishMenu.addItem(104, "Brushed Silver Titanium", true, curBg == 3);
        finishMenu.addItem(105, "Warm Tube Bronze",        true, curBg == 4);
        finishMenu.addItem(106, "Obsidian Blackout",       true, curBg == 5);
        finishMenu.addSeparator();
        finishMenu.addItem(108, "Studio Artwork Overlay (Default)", true, curBg == 7);
        finishMenu.addItem(107, "Custom Texture Overlay...", true, curBg == 6);
        menu.addSubMenu("Chassis Finish", finishMenu);

        juce::PopupMenu scaleMenu;
        scaleMenu.addItem(201, "80%  (1024 x 640)");
        scaleMenu.addItem(202, "100% (1280 x 800)");
        scaleMenu.addItem(203, "120% (1536 x 960)");
        scaleMenu.addItem(204, "150% (1920 x 1200)");
        scaleMenu.addSeparator();
        scaleMenu.addItem(205, "Fit to Monitor");
        menu.addSubMenu("Window Scale", scaleMenu);

        juce::PopupMenu monMenu;
        const int curMon = processor.uiMonitorMode.load();
        monMenu.addItem(301, "Stereo Normal", true, curMon == 0);
        monMenu.addItem(302, "Mid Only (M)",  true, curMon == 1);
        monMenu.addItem(303, "Side Only (S)", true, curMon == 2);
        menu.addSubMenu("Monitor Mode", monMenu);

        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&bgPickerBtn), [this](int choice) {
            if (choice == 108)
            {
                bgImage = juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
                processor.uiBgMode.store(7);
                repaint();
            }
            else if (choice >= 101 && choice <= 106)
            {
                processor.uiBgMode.store(choice - 101);
                repaint();
            }
            else if (choice == 107)
            {
                bgFileChooser = std::make_unique<juce::FileChooser>(
                    "Select Chassis Texture Overlay",
                    juce::File::getSpecialLocation(juce::File::userPicturesDirectory),
                    "*.jpg;*.jpeg;*.png");
                bgFileChooser->launchAsync(
                    juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                    [this](const juce::FileChooser& fc) {
                        auto file = fc.getResult();
                        if (file.existsAsFile())
                        {
                            auto loaded = juce::ImageFileFormat::loadFrom(file);
                            if (loaded.isValid())
                            {
                                bgImage = loaded;
                                processor.uiBgMode.store(6);
                                processor.uiBgImagePath = file.getFullPathName();
                                repaint();
                            }
                        }
                    });
            }
            else if (choice >= 201 && choice <= 205)
            {
                auto workArea = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
                const int maxFitH = std::max(550, workArea.getHeight() - 48);
                const int maxFitW = std::min(1920, std::min(workArea.getWidth() - 32,
                                                            juce::roundToInt(maxFitH * (1280.0 / 800.0))));
                int targetW = 1280;
                if      (choice == 201) targetW = 1024;
                else if (choice == 202) targetW = 1280;
                else if (choice == 203) targetW = 1536;
                else if (choice == 204) targetW = 1920;
                else                    targetW = maxFitW;

                targetW = juce::jlimit(880, maxFitW, targetW);
                const int targetH = juce::roundToInt(targetW * (800.0 / 1280.0));
                setSize(targetW, targetH);
                processor.uiEditorWidth.store(targetW);
                processor.uiEditorHeight.store(targetH);
            }
            else if (choice >= 301 && choice <= 303)
            {
                processor.uiMonitorMode.store(choice - 301);
            }
        });
    };
    auditionBtn.onClick = [this]() {
        processor.setAuditionPlaying(!processor.isAuditionPlaying());
        refreshButtonStates();
        repaint();
    };
    liveInBtn.onClick = [this]() {
        processor.setLiveInputEnabled(!processor.isLiveInputEnabled());
        refreshButtonStates();
        repaint();
    };
    refSourceBtn.onClick = [this]() {
        juce::PopupMenu menu;
        menu.addItem(1, "Load Reference Audio File (WAV/FLAC/MP3)...");
        menu.addSeparator();
        menu.addItem(2, "Built-In Stereo Reference Mix");
        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&refSourceBtn), [this](int choice) {
            if (choice == 1)
            {
                refFileChooser = std::make_unique<juce::FileChooser>(
                    "Select Reference Audio Track",
                    juce::File::getSpecialLocation(juce::File::userMusicDirectory),
                    "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");
                refFileChooser->launchAsync(
                    juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                    [this](const juce::FileChooser& fc) {
                        auto file = fc.getResult();
                        if (file.existsAsFile() && processor.loadReferenceAudioFile(file))
                        {
                            refreshButtonStates();
                            repaint();
                        }
                    });
            }
            else if (choice == 2)
            {
                processor.useBuiltInReferenceMix();
                processor.setAuditionPlaying(true);
                refreshButtonStates();
                repaint();
            }
        });
    };

    addAndMakeVisible(tabRackBtn);
    addAndMakeVisible(tabScopeBtn);
    addAndMakeVisible(bgPickerBtn);
    auditionScrubSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    auditionScrubSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    auditionScrubSlider.setRange(0.0, 1.0, 0.0005);
    auditionScrubSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff1C222D));
    auditionScrubSlider.setColour(juce::Slider::trackColourId, CalibrePalette::emerald);
    auditionScrubSlider.setColour(juce::Slider::thumbColourId, CalibrePalette::accentLight);
    auditionScrubSlider.onDragStart = [this]() { isScrubbingAudition = true; };
    auditionScrubSlider.onDragEnd   = [this]() {
        processor.setAuditionNormalizedPosition(static_cast<float>(auditionScrubSlider.getValue()));
        isScrubbingAudition = false;
    };
    auditionScrubSlider.onValueChange = [this]() {
        if (isScrubbingAudition)
            processor.setAuditionNormalizedPosition(static_cast<float>(auditionScrubSlider.getValue()));
    };

    addAndMakeVisible(auditionBtn);
    addAndMakeVisible(liveInBtn);
    addAndMakeVisible(refSourceBtn);
        scanMixBtn.setTooltip("Left-click: Start/Stop Track Print scan | Right-click: Choose scan length (6s / 12s / Max)");
    scanMixBtn.onClick = [this]() { processor.startOrStopTrackPrintScan(); };

    struct RightClickScanListener : juce::MouseListener
    {
        CaliberV2AudioProcessor& proc;
        juce::TextButton& btn;
        RightClickScanListener(CaliberV2AudioProcessor& p, juce::TextButton& b) : proc(p), btn(b) {}
        void mouseDown(const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu())
            {
                juce::PopupMenu modeMenu;
                const int mode = proc.trackPrintScanMode.load();
                modeMenu.addItem(1, "Standard (6s)",    true, mode == 0);
                modeMenu.addItem(2, "2X (12s)",         true, mode == 1);
                modeMenu.addItem(3, "Max (Full Track)", true, mode == 2);
                modeMenu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&btn),
                    [this](int res) {
                        if (res >= 1 && res <= 3)
                            proc.trackPrintScanMode.store(res - 1);
                    });
            }
        }
    };
    // Member-owned scanModeMouseListener (multi-instance safe)
    scanModeMouseListener = std::make_unique<RightClickScanListener>(processor, scanMixBtn);
    scanMixBtn.addMouseListener(scanModeMouseListener.get(), false);
        addAndMakeVisible(scanMixBtn);

    liveAutoBtn.setClickingTogglesState(true);
    liveAutoBtn.setTooltip("Continuously adapts Module 01 7-Band EQ in real time (~250ms window, silence freeze, smooth glide)");
    liveAutoBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00c8a8));
    liveAutoBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xff0d1117));
    liveAutoBtn.onClick = [this]() {
        const bool on = liveAutoBtn.getToggleState();
        if (on)
        {
            processor.trackPrintScanning.store(false);
            processor.scanActiveEnabled.store(false);
            scanToggleBtn.setToggleState(false, juce::dontSendNotification);
            processor.liveSmoothOffsetDb.fill(0.0f);
            processor.captureBaseEqGains();
            processor.liveAutoEnabled.store(true);
        }
        else
        {
            processor.liveAutoEnabled.store(false);
            processor.liveSmoothOffsetDb.fill(0.0f);
            for (int i = 0; i < 7; ++i)
                if (auto* p = processor.apvts.getParameter("eqB" + juce::String(i + 1) + "Gain"))
                    p->setValueNotifyingHost(p->convertTo0to1(processor.basePresetEqGainDb[static_cast<size_t>(i)]));
        }
        spectrumEq.repaint();
    };
    scanToggleBtn.setClickingTogglesState(true);
    scanToggleBtn.setToggleState(processor.scanActiveEnabled.load(), juce::dontSendNotification);
    scanToggleBtn.setTooltip("Toggle loaded Track Print scan curve & EQ match ON/OFF");
    scanToggleBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff38bdf8));
    scanToggleBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xff0d1117));
    scanToggleBtn.onClick = [this]() {
        const bool on = scanToggleBtn.getToggleState();
        if (on)
        {
            if (!processor.trackPrintValid.load())
            {
                scanToggleBtn.setToggleState(false, juce::dontSendNotification);
                processor.scanActiveEnabled.store(false);
                return;
            }
            processor.liveAutoEnabled.store(false);
            liveAutoBtn.setToggleState(false, juce::dontSendNotification);
            processor.liveSmoothOffsetDb = processor.trackPrintOffsetDb;
            processor.scanActiveEnabled.store(true);
            processor.applyTrackPrintToEq();
        }
        else
        {
            processor.scanActiveEnabled.store(false);
            processor.liveSmoothOffsetDb.fill(0.0f);
            const int pIdx = processor.activePresetIndex.load();
            if (pIdx >= 0)
                processor.applyFactoryPreset(pIdx);
            else
            {
                for (int i = 0; i < 7; ++i)
                    if (auto* p = processor.apvts.getParameter("eqB" + juce::String(i + 1) + "Gain"))
                        p->setValueNotifyingHost(p->convertTo0to1(processor.basePresetEqGainDb[static_cast<size_t>(i)]));
            }
        }
        spectrumEq.repaint();
    };
    addAndMakeVisible(scanToggleBtn);
    addAndMakeVisible(liveAutoBtn);

    exportWavBtn.setTooltip("Export processed 24-bit WAV of the loaded audition track (includes Modules 01-05 & LIVE AUTO)");
    exportWavBtn.onClick = [this]() {
        exportChooser = std::make_unique<juce::FileChooser>(
            "Export Mastered WAV (24-bit)",
            juce::File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile("CaliberV2_Export.wav"),
            "*.wav");
        const auto flags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting;
        exportChooser->launchAsync(flags, [this](const juce::FileChooser& fc) {
            auto dest = fc.getResult();
            if (dest == juce::File()) return;
            if (!dest.hasFileExtension(".wav"))
                dest = dest.withFileExtension(".wav");

            juce::String err;
            const bool ok = processor.exportProcessedWav(dest, err);
            if (!ok)
                juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon, "Export Failed", err);
            else
                juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::InfoIcon, "Export Complete",
                    "Saved 24-bit mastered WAV to:\n" + dest.getFullPathName());
        });
    };
    addAndMakeVisible(exportWavBtn);
    matchAmtSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    matchAmtSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 36, 18);
    matchAmtSlider.setRange(0.0, 100.0, 1.0);
    matchAmtSlider.setValue(juce::jlimit(0.0, 100.0, processor.trackPrintMatchAmt.load() * 100.0), juce::dontSendNotification);
    matchAmtSlider.setTextValueSuffix("%");
    matchAmtSlider.setTooltip("Track Print Match Amount (0-100%)");
    matchAmtSlider.onValueChange = [this]() {
        processor.trackPrintMatchAmt.store(static_cast<float>(matchAmtSlider.getValue() * 0.01));
        if (processor.liveAutoEnabled.load() || (processor.trackPrintValid.load() && processor.scanActiveEnabled.load()))
            processor.applyTrackPrintToEq();
    };
    addAndMakeVisible(matchAmtSlider);

    savePrintBtn.onClick = [this]() {
        if (!processor.trackPrintValid.load()) return;
        auto dir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                       .getChildFile("CaliberV2").getChildFile("RefPrints");
        dir.createDirectory();
        printFileChooser = std::make_unique<juce::FileChooser>(
            "Save Reference Track Print", dir.getChildFile("Reference.mp"), "*.mp");
        printFileChooser->launchAsync(
            juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
            [this](const juce::FileChooser& fc) {
                auto f = fc.getResult();
                if (f != juce::File{})
                    processor.saveTrackPrintToFile(f.withFileExtension(".mp"));
            });
    };
    addAndMakeVisible(savePrintBtn);

    loadPrintBtn.onClick = [this]() {
        auto dir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                       .getChildFile("CaliberV2").getChildFile("RefPrints");
        dir.createDirectory();
        printFileChooser = std::make_unique<juce::FileChooser>(
            "Load Reference Track Print", dir, "*.mp");
        printFileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                auto f = fc.getResult();
                if (f.existsAsFile())
                    processor.loadTrackPrintFromFile(f);
            });
    };
    addAndMakeVisible(loadPrintBtn);

    matchPrintBtn.setTooltip("Re-apply the current Track Print to the 7-band EQ");
    matchPrintBtn.onClick = [this]() {
        if (processor.trackPrintValid.load())
        {
            processor.scanActiveEnabled.store(true);
            scanToggleBtn.setToggleState(true, juce::dontSendNotification);
            processor.applyTrackPrintToEq();
        }
    };
    addAndMakeVisible(matchPrintBtn);
    auditionTimeLabel.setText("0:00 / 0:08", juce::dontSendNotification);
    auditionTimeLabel.setFont(monoFont(11.0f, true));
    auditionTimeLabel.setColour(juce::Label::textColourId, CalibrePalette::textMuted);
    auditionTimeLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(auditionScrubSlider);
    addAndMakeVisible(auditionTimeLabel);

    // Global Factory Presets Dropdown (Nested Folders: Mastering, Vocals, Guitar, Keys, Bass, Drums)
    const auto& presets = CaliberV2AudioProcessor::getFactoryPresets();
    presetBox.clear(juce::dontSendNotification);
    if (auto* root = presetBox.getRootMenu())
    {
        // 1. Genre & Mastering folders (top level)
        static constexpr std::array<const char*, 7> masterCats {
            "Mastering", "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock"
        };
        for (const char* cat : masterCats)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < static_cast<int>(presets.size()); ++i)
            {
                const auto& pr = presets[static_cast<size_t>(i)];
                if (std::strcmp(pr.category, cat) == 0)
                    sub.addItem(i + 1, juce::String(pr.name) + " (" + juce::String(pr.targetLufs, 0) + " LUFS)");
            }
            if (sub.getNumItems() > 0)
                root->addSubMenu(cat, sub);
        }

        // 2. Instruments folder (nested submenus)
        juce::PopupMenu instrumentsMenu;
        static constexpr std::array<const char*, 5> instCats {
            "Vocals", "Guitar", "Bass", "Keys", "Drums"
        };
        for (const char* cat : instCats)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < static_cast<int>(presets.size()); ++i)
            {
                const auto& pr = presets[static_cast<size_t>(i)];
                if (std::strcmp(pr.category, cat) == 0)
                    sub.addItem(i + 1, juce::String(pr.name) + " (" + juce::String(pr.targetLufs, 0) + " LUFS)");
            }
            if (sub.getNumItems() > 0) root->addSubMenu(cat, sub);
        }
        // Flattened Instruments to 1-level submenus so ComboBox selects all 120 items reliably
    }
    presetBox.setSelectedId(processor.activePresetIndex.load() + 1, juce::dontSendNotification);
    presetBox.onChange = [this]() {
        const int idx = presetBox.getSelectedId() - 1;
        if (idx >= 0) {
            processor.applyFactoryPreset(idx);
            liveAutoBtn.setToggleState(false, juce::dontSendNotification);
            scanToggleBtn.setToggleState(false, juce::dontSendNotification);
            const int pickerId = idx + 1;
            eqPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            compPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            satPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            imgPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            limPresetBox.setSelectedId(pickerId, juce::dontSendNotification);
            refreshButtonStates();
            spectrumEq.repaint();
        }
    };
    addAndMakeVisible(presetBox);
    addAndMakeVisible(savePresetBtn);
    addAndMakeVisible(loadPresetBtn);
    addAndMakeVisible(userPresetBox);

    userPresetBox.setTextWhenNothingSelected("User Presets...");
        userPresetBox.onChange = [this]
    {
        const int idx = userPresetBox.getSelectedItemIndex();
        if (idx >= 0 && idx < userPresetFiles.size())
        {
            if (processor.loadPresetFromFile(userPresetFiles[idx]))
            {
                refreshButtonStates();
                spectrumEq.repaint();
                repaint();
            }
        }
    };

    savePresetBtn.onClick = [this]
    {
        auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                       .getChildFile("Caliber V2").getChildFile("Presets");
        if (!dir.exists()) dir.createDirectory();

        presetFileChooser = std::make_unique<juce::FileChooser>(
            "Save Caliber V2 Preset",
            dir.getChildFile("MyPreset.xml"),
            "*.xml");

        auto flags = juce::FileBrowserComponent::saveMode
                   | juce::FileBrowserComponent::canSelectFiles
                   | juce::FileBrowserComponent::warnAboutOverwriting;

        presetFileChooser->launchAsync(flags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                auto saved = file.withFileExtension(".xml");
                if (processor.savePresetToFile(saved))
                    refreshUserPresets();
            }
        });
    };

    loadPresetBtn.onClick = [this]
    {
        auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                       .getChildFile("Caliber V2").getChildFile("Presets");
        if (!dir.exists()) dir.createDirectory();

        presetFileChooser = std::make_unique<juce::FileChooser>(
            "Load Caliber V2 Preset",
            dir,
            "*.xml");

        auto flags = juce::FileBrowserComponent::openMode
                   | juce::FileBrowserComponent::canSelectFiles;

                presetFileChooser->launchAsync(flags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file.existsAsFile() && processor.loadPresetFromFile(file))
            {
                refreshUserPresets();
                refreshButtonStates();
                spectrumEq.repaint();
                repaint();
            }
        });
    };

    refreshUserPresets();

    // Loudness Target Spec Dropdown
    const auto& targets = CaliberV2AudioProcessor::getLoudnessTargets();
    for (int i = 0; i < static_cast<int>(targets.size()); ++i)
        targetBox.addItem(juce::String(targets[static_cast<size_t>(i)].shortName)
                          + " LUFS | " + juce::String(targets[static_cast<size_t>(i)].maxTruePeak, 1) + " dBTP", i + 1);
    targetBox.setSelectedId(processor.activeTargetIndex.load() + 1, juce::dontSendNotification);
        // Sync module preset boxes on slot switch
        eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
        compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
        satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
        imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
        limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);
    targetBox.onChange = [this]() {
        const int idx = targetBox.getSelectedId() - 1;
        if (idx >= 0) processor.activeTargetIndex.store(idx);
    };
    addAndMakeVisible(targetBox);

    // Per-Module Preset Pickers (Modules 1-5: Mastering + Vocals, Guitar, Piano, Drums, Bass)
    auto setupModulePresetBox = [this](juce::ComboBox& box, const auto& presets, auto applyFn) {
        box.clear(juce::dontSendNotification);
        if (auto* root = box.getRootMenu())
        {
            auto addCatMenu = [&](juce::PopupMenu& parent, const char* cat)
            {
                juce::PopupMenu sub;
                for (int i = 0; i < static_cast<int>(presets.size()); ++i)
                {
                    if (std::strcmp(presets[static_cast<size_t>(i)].category, cat) == 0)
                        sub.addItem(i + 1, presets[static_cast<size_t>(i)].name);
                }
                if (sub.getNumItems() > 0)
                    parent.addSubMenu(cat, sub);
            };

            addCatMenu(*root, "Mastering");

            juce::PopupMenu instrumentsMenu;
            for (const char* cat : { "Vocals", "Guitar", "Bass", "Keys", "Drums" })
                addCatMenu(*root, cat);
            // Flattened Instruments to 1-level submenus so ComboBox selects all 120 items reliably

            for (const char* cat : { "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock" })
                addCatMenu(*root, cat);
        }
        box.setTextWhenNothingSelected("Presets...");
        box.onChange = [&box, applyFn]() {
            const int idx = box.getSelectedId() - 1;
            if (idx >= 0) applyFn(idx);
        };
        addAndMakeVisible(box);
    };

    setupModulePresetBox(eqPresetBox,   CaliberV2AudioProcessor::getEqPresets(),   [this](int i) { processor.liveAutoEnabled.store(false); processor.scanActiveEnabled.store(false); liveAutoBtn.setToggleState(false, juce::dontSendNotification); scanToggleBtn.setToggleState(false, juce::dontSendNotification); processor.uiEqPresetId.store(i + 1); processor.applyEqPreset(i); spectrumEq.repaint(); });
    setupModulePresetBox(compPresetBox, CaliberV2AudioProcessor::getCompPresets(), [this](int i) { processor.uiCompPresetId.store(i + 1); processor.applyCompPreset(i); });
    setupModulePresetBox(satPresetBox,  CaliberV2AudioProcessor::getSatPresets(),  [this](int i) { processor.uiSatPresetId.store(i + 1);  processor.applySatPreset(i); });
    setupModulePresetBox(imgPresetBox,  CaliberV2AudioProcessor::getImgPresets(),  [this](int i) { processor.uiImgPresetId.store(i + 1);  processor.applyImgPreset(i); });
    setupModulePresetBox(limPresetBox,  CaliberV2AudioProcessor::getLimPresets(),  [this](int i) { processor.uiLimPresetId.store(i + 1);  processor.applyLimPreset(i); });
    if (processor.uiEqPresetId.load() > 0)   eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
    if (processor.uiCompPresetId.load() > 0) compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
    if (processor.uiSatPresetId.load() > 0)  satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
    if (processor.uiImgPresetId.load() > 0)  imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
    if (processor.uiLimPresetId.load() > 0)  limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);

    // A / B Comparison Controls
    auto syncAfterSlotSwitch = [this]() {
        matchAmtSlider.setValue(juce::jlimit(0.0, 100.0, processor.trackPrintMatchAmt.load() * 100.0), juce::dontSendNotification);
        presetBox.setSelectedId(processor.activePresetIndex.load() + 1, juce::dontSendNotification);
        targetBox.setSelectedId(processor.activeTargetIndex.load() + 1, juce::dontSendNotification);
        // Sync module preset boxes on slot switch
        eqPresetBox.setSelectedId(processor.uiEqPresetId.load(), juce::dontSendNotification);
        compPresetBox.setSelectedId(processor.uiCompPresetId.load(), juce::dontSendNotification);
        satPresetBox.setSelectedId(processor.uiSatPresetId.load(), juce::dontSendNotification);
        imgPresetBox.setSelectedId(processor.uiImgPresetId.load(), juce::dontSendNotification);
        limPresetBox.setSelectedId(processor.uiLimPresetId.load(), juce::dontSendNotification);
        const int z = processor.tonalZoneIndex.load();
        if (z >= 1 && z <= kNumTonalZones)
        {
            tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(z - 1)].name);
            tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
        }
        else
        {
            tonalZoneBtn.setButtonText("Zone: Off");
            tonalZoneBtn.setToggleState(false, juce::dontSendNotification);
        }
        selectEqInspectorBand(selectedEqBand);
        refreshButtonStates();
        spectrumEq.repaint();
    };
    slotABtn.onClick = [this, syncAfterSlotSwitch]() { processor.selectSlot(0); syncAfterSlotSwitch(); };
    slotBBtn.onClick = [this, syncAfterSlotSwitch]() { processor.selectSlot(1); syncAfterSlotSwitch(); };
    copySlotBtn.onClick = [this]() { processor.copyActiveSlotToOther(); };
    addAndMakeVisible(slotABtn);
    addAndMakeVisible(slotBBtn);
    addAndMakeVisible(copySlotBtn);

    for (auto* b : { &monoBtn, &dimBtn, &autoGainBtn, &deltaSoloBtn, &bypassBtn,
                     &eqPowerBtn, &compPowerBtn, &satPowerBtn, &imgPowerBtn, &limPowerBtn,
                     &phaseInvertBtn, &swapLrBtn, &monoMakerBtn, &hpEngageBtn, &eqBandEngageBtn,
                     &limLookaheadBtn })
        addAndMakeVisible(*b);

    monoAtt         = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "monoCheck", monoBtn);
    dimAtt          = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "dimEnabled", dimBtn);
    autoGainAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "autoGainMatch", autoGainBtn);
    deltaSoloAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "deltaSolo", deltaSoloBtn);
    bypassAtt       = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "globalBypass", bypassBtn);
    eqPowerAtt      = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "eqEnabled", eqPowerBtn);
    compPowerAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "compEnabled", compPowerBtn);
    satPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "satEnabled", satPowerBtn);
    imgPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "imgEnabled", imgPowerBtn);
    limPowerAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "limEnabled", limPowerBtn);
    phaseAtt        = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "phaseInvert", phaseInvertBtn);
    swapAtt         = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "swapLR", swapLrBtn);
    monoMakerAtt    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "monoMakerOn", monoMakerBtn);
    hpEngageAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "hpEnabled", hpEngageBtn);
    limLookaheadAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "limLookahead", limLookaheadBtn);
    compAutoRelAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, "compAutoRel", compAutoRelBtn);
    addAndMakeVisible(compAutoRelBtn);

    ditherBox.addItem("Dither Off",    1);
    ditherBox.addItem("24-Bit TPDF",   2);
    ditherBox.addItem("16-Bit Shaped", 3);
    addAndMakeVisible(ditherBox);
    ditherAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.apvts, "ditherMode", ditherBox);

    eqBandTypeBox.addItem("Low Shelf",  1);
    eqBandTypeBox.addItem("Bell",       2);
    eqBandTypeBox.addItem("High Shelf", 3);
    addAndMakeVisible(eqBandTypeBox);

    eqBandMsBox.addItem("Stereo",    1);
    eqBandMsBox.addItem("Mid Only",  2);
    eqBandMsBox.addItem("Side Only", 3);
    addAndMakeVisible(eqBandMsBox);

    tonalZoneBtn.onClick = [this]() {
        juce::PopupMenu menu;
        const int current = processor.tonalZoneIndex.load();
        menu.addItem(1000, "Zone: Off", true, current == 0);
        menu.addSeparator();

                auto addZoneCat = [&](juce::PopupMenu& parent, const char* cat)
        {
            juce::PopupMenu sub;
            for (int i = 0; i < kNumTonalZones; ++i)
            {
                if (std::strcmp(kTonalZones[static_cast<size_t>(i)].category, cat) == 0)
                    sub.addItem(i + 1, kTonalZones[static_cast<size_t>(i)].name, true, current == (i + 1));
            }
            if (sub.getNumItems() > 0)
                parent.addSubMenu(cat, sub);
        };

        addZoneCat(menu, "Mastering");

        juce::PopupMenu instrumentsMenu;
        for (const char* cat : { "Vocals", "Guitar", "Bass", "Keys", "Drums" })
            addZoneCat(instrumentsMenu, cat);
        if (instrumentsMenu.getNumItems() > 0)
            menu.addSubMenu("Instruments", instrumentsMenu);

        for (const char* cat : { "Arena Rock", "Rock", "Alt Rock", "Modern Country", "Indie Rock", "Grunge Rock" })
            addZoneCat(menu, cat);

        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&tonalZoneBtn),
            [this](int result) {
                if (result == 1000)
                {
                    processor.tonalZoneIndex.store(0);
                    processor.recomputeTrackPrintForZone(-1);
                    tonalZoneBtn.setButtonText("Zone: Off");
                    tonalZoneBtn.setToggleState(false, juce::dontSendNotification);
                    spectrumEq.repaint();
                }
                else if (result >= 1 && result <= kNumTonalZones)
                {
                    processor.tonalZoneIndex.store(result);
        if (result > 0)
            processor.recomputeTrackPrintForZone(result - 1);
        else
            processor.recomputeTrackPrintForZone(-1);
                    tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(result - 1)].name);
                    tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
                    spectrumEq.repaint();
                }
            });
    };
    preTraceBtn.onClick = [this]() {
        const bool next = !spectrumEq.getShowPreSpectrum();
        spectrumEq.setShowPreSpectrum(next);
        processor.uiShowPreSpectrum.store(next);
        preTraceBtn.setButtonText(next ? "Pre-EQ: On" : "Pre-EQ: Off");
        preTraceBtn.setToggleState(next, juce::dontSendNotification);
    };
    {
        const bool initPre = processor.uiShowPreSpectrum.load();
        spectrumEq.setShowPreSpectrum(initPre);
        preTraceBtn.setButtonText(initPre ? "Pre-EQ: On" : "Pre-EQ: Off");
        preTraceBtn.setToggleState(initPre, juce::dontSendNotification);
    }
    {
        const int z = processor.tonalZoneIndex.load();
        if (z >= 1 && z <= kNumTonalZones)
        {
            tonalZoneBtn.setButtonText(kTonalZones[static_cast<size_t>(z - 1)].name);
            tonalZoneBtn.setToggleState(true, juce::dontSendNotification);
        }
    }
    flattenEqBtn.onClick = [this]() { processor.flattenEqBands(); };
    eqBandSoloBtn.onClick = [this]() {
        const int curSolo = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
        const int targetSolo = (curSolo == selectedEqBand + 1) ? 0 : (selectedEqBand + 1);
        setPlainParam("eqSoloBand", static_cast<float>(targetSolo));
        refreshButtonStates();
    };
    addAndMakeVisible(tonalZoneBtn);
    addAndMakeVisible(preTraceBtn);
    addAndMakeVisible(flattenEqBtn);
    addAndMakeVisible(eqBandSoloBtn);

    spectrumEq.onBandSelected = [this](int bandIdx) { selectEqInspectorBand(bandIdx); };
    addAndMakeVisible(spectrumEq);
    addAndMakeVisible(rackMeters);
    addAndMakeVisible(rackVectorscope);

    expandScopeBtn.onClick = [this]() { switchView(1); };
    addAndMakeVisible(expandScopeBtn);

    loudnessScopePanel.onTargetSelected = [this](int idx) {
        targetBox.setSelectedId(idx + 1, juce::dontSendNotification);
    };
    addChildComponent(loudnessScopePanel);

    // 8 Multi-Band EQ Inspector Tabs (HPF + 7 Parametric Bands)
    static constexpr std::array<const char*, 8> eqTabLabels {
        "HPF", "1. Sub", "2. Bass", "3. L-Mid", "4. Mid", "5. U-Mid", "6. Pres", "7. Air"
    };
    for (int i = 0; i < 8; ++i)
    {
        eqBandTabs[static_cast<size_t>(i)].setButtonText(eqTabLabels[static_cast<size_t>(i)]);
        eqBandTabs[static_cast<size_t>(i)].onClick = [this, i]() { selectEqInspectorBand(i); };
        addAndMakeVisible(eqBandTabs[static_cast<size_t>(i)]);
    }

    // Exciter Mode Segmented Buttons
    static constexpr std::array<const char*, 4> satLabels { "Clean", "Tweed", "Tape 15", "Iron" };
    for (int i = 0; i < 4; ++i)
    {
        satModeBtns[static_cast<size_t>(i)].setButtonText(satLabels[static_cast<size_t>(i)]);
        satModeBtns[static_cast<size_t>(i)].onClick = [this, i]() {
            setPlainParam("satMode", static_cast<float>(i));
            refreshButtonStates();
        };
        addAndMakeVisible(satModeBtns[static_cast<size_t>(i)]);
    }

    // Limiter Quick Ceiling Presets
    ceilStreamBtn.onClick = [this]() { setPlainParam("limCeiling", -1.0f); refreshButtonStates(); };
    ceilClubBtn.onClick   = [this]() { setPlainParam("limCeiling", -0.5f); refreshButtonStates(); };
    ceilCdBtn.onClick     = [this]() { setPlainParam("limCeiling", -0.3f); refreshButtonStates(); };
    addAndMakeVisible(ceilStreamBtn);
    addAndMakeVisible(ceilClubBtn);
    addAndMakeVisible(ceilCdBtn);

    // Setup All Rotary Knobs
    setupKnob(inGainK,  "inGain",  "Input Gain",  " dB", true, 0.0);
    setupKnob(outGainK, "outGain", "Output Trim", " dB", true, 0.0);

    setupKnob(hpFreqK,  "hpFreq",  "HPF Cutoff",  " Hz", false, 28.0);
    initKnobVisuals(eqBandFreqK, "Frequency", " Hz", false, 1000.0);
    initKnobVisuals(eqBandGainK, "Gain",      " dB", true,  0.0);
    initKnobVisuals(eqBandQK,    "Q Width",   "",    false, 1.0);
    initKnobVisuals(eqBandDynK,  "Dynamic",   " dB", true,  0.0);

    setupKnob(compThreshK,  "compThresh",  "Threshold", " dB", false, -16.0);
    setupKnob(compRatioK,   "compRatio",   "Ratio",     ":1",  false, 2.0);
    setupKnob(compAttackK,  "compAttack",  "Attack",    " ms", false, 18.0);
    setupKnob(compReleaseK, "compRelease", "Release",   " ms", false, 180.0);
    setupKnob(compKneeK,    "compKnee",    "Knee",      " dB", false, 8.0);
    setupKnob(compMakeupK,  "compMakeup",  "Makeup",    " dB", false, 1.5);
    setupKnob(compMixK,     "compMix",     "Mix",       "%",   false, 75.0);
    setupKnob(compScFreqK,  "compScFreq",  "SC HPF",    " Hz", false, 60.0);

    setupKnob(satDriveK, "satDrive", "Drive",   "%",   false, 18.0);
    setupKnob(satToneK,  "satTone",  "Tone",    " dB", true,  0.0);
    setupKnob(satMixK,   "satMix",   "Wet Mix", "%",   false, 35.0);

    setupKnob(imgWidthK,      "imgWidth",      "Width",      "%",   false, 100.0);
    setupKnob(monoMakerFreqK, "monoMakerFreq", "Mono Maker", " Hz", false, 110.0);
    setupKnob(sideTiltK,      "sideTilt",      "Side Air",   " dB", true,  0.0);

    setupKnob(limDriveK,   "limDrive",   "Maximizer", " dB", false, 3.5);
    setupKnob(limCeilingK, "limCeiling", "Ceiling",   " dB", false, -1.0);
    setupKnob(limReleaseK, "limRelease", "Release",   " ms", false, 85.0);

    selectEqInspectorBand(juce::jlimit(0, 7, processor.uiSelectedEqBand.load()));
    refreshButtonStates();
    startTimerHz(30);
    switchView(juce::jlimit(0, 2, processor.uiActiveView.load()));
}

CaliberV2AudioProcessorEditor::~CaliberV2AudioProcessorEditor()
{
    processor.uiEditorWidth.store(getWidth());
    processor.uiEditorHeight.store(getHeight());
    processor.uiActiveView.store(activeView);
    processor.uiSelectedEqBand.store(selectedEqBand);
    stopTimer();
    if (scanModeMouseListener != nullptr) scanMixBtn.removeMouseListener(scanModeMouseListener.get());
    setLookAndFeel(nullptr);
}

void CaliberV2AudioProcessorEditor::setPlainParam(const juce::String& id, float plainVal)
{
    if (auto* param = processor.apvts.getParameter(id))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost(param->convertTo0to1(plainVal));
        param->endChangeGesture();
    }
}

void CaliberV2AudioProcessorEditor::initKnobVisuals(KnobControl& k, const juce::String& title,
                                                        const juce::String& suffix, bool bipolar, double resetVal)
{
    k.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 15);
    k.slider.setTextValueSuffix(suffix);
    k.slider.setDoubleClickReturnValue(true, resetVal);
    k.slider.setMouseDragSensitivity(145);
    k.slider.getProperties().set("bipolar", bipolar);
    addAndMakeVisible(k.slider);

    k.label.setText(title, juce::dontSendNotification);
    k.label.setJustificationType(juce::Justification::centred);
    k.label.setFont(uiFont(10.5f));
    k.label.setColour(juce::Label::textColourId, CalibrePalette::textMuted);
    addAndMakeVisible(k.label);
}

void CaliberV2AudioProcessorEditor::setupKnob(KnobControl& k, const juce::String& paramId,
                                                  const juce::String& title, const juce::String& suffix,
                                                  bool bipolar, double resetVal)
{
    initKnobVisuals(k, title, suffix, bipolar, resetVal);
    k.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, paramId, k.slider);
}

void CaliberV2AudioProcessorEditor::selectEqInspectorBand(int bandIdx)
{
    selectedEqBand = juce::jlimit(0, CaliberV2AudioProcessor::kNumEqBands, bandIdx);
    spectrumEq.setSelectedBand(selectedEqBand);

    const int curSolo = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
    if (curSolo > 0)
        setPlainParam("eqSoloBand", static_cast<float>(selectedEqBand + 1));

    if (selectedEqBand >= 1)
    {
        const int bIdx = selectedEqBand - 1;
        // Release old attachments before binding to the newly selected band
        eqBandEngageAtt.reset();
        eqBandTypeAtt.reset();
        eqBandMsAtt.reset();
        eqBandFreqK.attachment.reset();
        eqBandGainK.attachment.reset();
        eqBandQK.attachment.reset();
        eqBandDynK.attachment.reset();

        eqBandEngageAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "On"), eqBandEngageBtn);
        eqBandTypeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Type"), eqBandTypeBox);
        eqBandMsAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Ms"), eqBandMsBox);
        eqBandFreqK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Freq"), eqBandFreqK.slider);
        eqBandGainK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Gain"), eqBandGainK.slider);
        eqBandQK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Q"), eqBandQK.slider);
        eqBandDynK.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.apvts, CaliberV2AudioProcessor::eqParamId(bIdx, "Dyn"), eqBandDynK.slider);
    }

    updateActiveEqInspectorVisibility();
    refreshButtonStates();
}

void CaliberV2AudioProcessorEditor::updateActiveEqInspectorVisibility()
{
    const bool rackVisible = (activeView == 0);
    const bool isHp = (selectedEqBand == 0);
    const bool isBand = (selectedEqBand >= 1);

    auto setK = [rackVisible](KnobControl& k, bool vis) {
        k.slider.setVisible(rackVisible && vis);
        k.label.setVisible(rackVisible && vis);
    };

    hpEngageBtn.setVisible(rackVisible && isHp);
    setK(hpFreqK, isHp);

    eqBandEngageBtn.setVisible(rackVisible && isBand);
    eqBandTypeBox.setVisible(rackVisible && isBand);
    eqBandMsBox.setVisible(rackVisible && isBand);
    setK(eqBandFreqK, isBand);
    setK(eqBandGainK, isBand);
    setK(eqBandQK, isBand);
    setK(eqBandDynK, isBand);
}

void CaliberV2AudioProcessorEditor::switchView(int viewIdx)
{
    activeView = juce::jlimit(0, 2, viewIdx);
    processor.uiActiveView.store(activeView);
    const bool isEq    = (activeView == 0);
    const bool isScope = (activeView == 1);
    const bool isDyn   = (activeView == 2);
    const bool isSide  = isEq || isDyn;

    loudnessScopePanel.setVisible(isScope);

    // Shared right-rail meters & vectorscope (visible on Pages 1 & 3)
    for (auto* c : std::initializer_list<juce::Component*> {
        &rackMeters, &rackVectorscope, &expandScopeBtn })
        c->setVisible(isSide);

    // Page 1: EQ (Module 01) + Input/Output Trim
    for (auto* c : std::initializer_list<juce::Component*> {
        &tonalZoneBtn, &preTraceBtn, &flattenEqBtn, &eqBandSoloBtn, &spectrumEq,
        &eqPowerBtn, &eqPresetBox, &phaseInvertBtn, &swapLrBtn })
        c->setVisible(isEq);

    for (auto& b : eqBandTabs) b.setVisible(isEq);

    for (auto* k : std::initializer_list<KnobControl*> { &inGainK, &outGainK })
    {
        k->slider.setVisible(isEq);
        k->label.setVisible(isEq);
    }

    // Page 3: Dynamics (Modules 02-05)
    for (auto* c : std::initializer_list<juce::Component*> {
        &compPowerBtn, &satPowerBtn, &imgPowerBtn, &limPowerBtn,
        &compPresetBox, &satPresetBox, &imgPresetBox, &limPresetBox,
        &monoMakerBtn, &limLookaheadBtn, &ceilStreamBtn, &ceilClubBtn, &ceilCdBtn,
        &compAutoRelBtn })
        c->setVisible(isDyn);
    ditherBox.setVisible(isEq || isDyn);

    for (auto& b : satModeBtns) b.setVisible(isDyn);

    for (auto* k : std::initializer_list<KnobControl*> {
        &compThreshK, &compRatioK, &compAttackK, &compReleaseK, &compKneeK, &compMakeupK, &compMixK, &compScFreqK,
        &satDriveK, &satToneK, &satMixK,
        &imgWidthK, &monoMakerFreqK, &sideTiltK,
        &limDriveK, &limCeilingK, &limReleaseK })
    {
        k->slider.setVisible(isDyn);
        k->label.setVisible(isDyn);
    }

    updateActiveEqInspectorVisibility();
    resized();
    refreshButtonStates();
    repaint();
}

void CaliberV2AudioProcessorEditor::refreshButtonStates()
{
    tabRackBtn.setToggleState(activeView == 0, juce::dontSendNotification);
    tabScopeBtn.setToggleState(activeView == 1, juce::dontSendNotification);
    tabDynBtn.setToggleState(activeView == 2, juce::dontSendNotification);

    const int slot = processor.getActiveSlot();
    slotABtn.setToggleState(slot == 0, juce::dontSendNotification);
    slotBBtn.setToggleState(slot == 1, juce::dontSendNotification);
    copySlotBtn.setButtonText(slot == 0 ? "A->B" : "B->A");

    for (int i = 0; i < 8; ++i)
        eqBandTabs[static_cast<size_t>(i)].setToggleState(i == selectedEqBand, juce::dontSendNotification);

    if (selectedEqBand >= 1)
    {
        const int bIdx = selectedEqBand - 1;
        const int type = static_cast<int>(processor.apvts.getRawParameterValue(
            CaliberV2AudioProcessor::eqParamId(bIdx, "Type"))->load());
        eqBandQK.slider.setEnabled(type == 1);
    }

    const int satMode = static_cast<int>(processor.apvts.getRawParameterValue("satMode")->load());
    for (int i = 0; i < 4; ++i)
        satModeBtns[static_cast<size_t>(i)].setToggleState(i == satMode, juce::dontSendNotification);

    const float ceilVal = processor.apvts.getRawParameterValue("limCeiling")->load();
    ceilStreamBtn.setToggleState(std::abs(ceilVal - (-1.0f)) < 0.05f, juce::dontSendNotification);
    ceilClubBtn.setToggleState(std::abs(ceilVal - (-0.5f)) < 0.05f, juce::dontSendNotification);
    ceilCdBtn.setToggleState(std::abs(ceilVal - (-0.3f)) < 0.05f, juce::dontSendNotification);

    const int soloBand = static_cast<int>(processor.apvts.getRawParameterValue("eqSoloBand")->load());
    const bool isSoloed = (soloBand == selectedEqBand + 1);
    eqBandSoloBtn.setToggleState(isSoloed, juce::dontSendNotification);
    eqBandSoloBtn.setButtonText(isSoloed ? "Soloing Band" : "Solo Band");

    const bool bypassed = processor.apvts.getRawParameterValue("globalBypass")->load() > 0.5f;
    bypassBtn.setButtonText(bypassed ? "Bypassed" : "Chain Active");

    const bool playing = processor.isAuditionPlaying();
    auditionBtn.setToggleState(playing, juce::dontSendNotification);
    auditionBtn.setButtonText(playing ? "Live Audition" : "Audition");

    const bool liveMonitoring = processor.isLiveInputEnabled();
    liveInBtn.setToggleState(liveMonitoring, juce::dontSendNotification);
}

void CaliberV2AudioProcessorEditor::timerCallback()
{
    if (activeView == 2 && compCardRect.getWidth() > 0) repaint(compCardRect);
    const auto& v2MatchSnap = processor.scanWorker.getLatestSnapshot();
    if (v2MatchScanStrip != nullptr) v2MatchScanStrip->updateFromSnapshot(v2MatchSnap);
    juce::ignoreUnused(v2MatchSnap);
    liveAutoBtn.setToggleState(processor.liveAutoEnabled.load(), juce::dontSendNotification);
    scanToggleBtn.setToggleState(processor.scanActiveEnabled.load(), juce::dontSendNotification);

    if (processor.trackPrintScanning.load())
    {
        if (processor.trackPrintScanMode.load() == 2)
        {
            const int secs = static_cast<int>(processor.trackPrintProgress.load());
            scanMixBtn.setButtonText("STOP " + juce::String(secs) + "s");
        }
        else
        {
            const int pct = static_cast<int>(std::round(processor.trackPrintProgress.load() * 100.0f));
            scanMixBtn.setButtonText("SCAN " + juce::String(pct) + "%");
        }
    }
    else if (processor.trackPrintValid.load())
    {
        const int mode = processor.trackPrintScanMode.load();
        scanMixBtn.setButtonText(mode == 2 ? "RESCAN MAX" : (mode == 1 ? "RESCAN 12s" : "RESCAN 6s"));
    }
    else
    {
        const int mode = processor.trackPrintScanMode.load();
        scanMixBtn.setButtonText(mode == 2 ? "SCAN MAX" : (mode == 1 ? "SCAN 12s" : "SCAN 6s"));
    }
    if (!isScrubbingAudition)
        auditionScrubSlider.setValue(processor.getAuditionNormalizedPosition(), juce::dontSendNotification);

    auto fmtTime = [](double sec) {
        const int s = std::max(0, static_cast<int>(std::floor(sec)));
        return juce::String(s / 60) + ":" + juce::String(s % 60).paddedLeft('0', 2);
    };
    const juce::String tStr = fmtTime(processor.getAuditionCurrentSeconds())
        + " / " + fmtTime(processor.getAuditionTotalSeconds());
    if (auditionTimeLabel.getText() != tStr)
        auditionTimeLabel.setText(tStr, juce::dontSendNotification);
    auditionTimeLabel.setColour(juce::Label::textColourId,
        processor.isAuditionPlaying() ? CalibrePalette::emerald : CalibrePalette::textMuted);

    if (processor.pendingTrackPrintApply.exchange(false))
        processor.applyTrackPrintToEq();
    spectrumEq.updateFromAudio();
    if (activeView == 0 || activeView == 2)
    {
        rackMeters.updateFromAudio();
        rackVectorscope.updateFromAudio();
        repaint(eqCardRect.withHeight(34));
        repaint(compCardRect.withHeight(34));
        repaint(imgCardRect.withHeight(34));
        repaint(limCardRect.withHeight(34));
    }
    else
    {
        loudnessScopePanel.updateFromAudio();
    }
    refreshButtonStates();
}

void CaliberV2AudioProcessorEditor::paint(juce::Graphics& g)
{
    const float sx = getWidth()  / 1280.0f;
    const float sy = getHeight() / 800.0f;

    // 1. Full-Page Raytraced 3D Mastering Rack Chassis (Page 1 EQ / Page 2 Scope / Page 3 Dynamics)
    {
        juce::Graphics::ScopedSaveState ss(g);
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        const int finishId = processor.uiBgMode.load();
        const auto& chassisImg = (finishId >= 1 && finishId <= 5)
            ? Caliber3DAssets::getTintedChassisPage(activeView, finishId)
            : Caliber3DAssets::getChassisPage(activeView);
        if (chassisImg.isValid())
        {
            g.drawImage(chassisImg, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);
            if ((finishId == 6 || finishId == 7) && bgImage.isValid())
            {
                g.setOpacity(0.30f);
                g.drawImage(bgImage, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
                g.setOpacity(1.0f);
            }
        }
        else if (bgImage.isValid())
        {
            g.drawImage(bgImage, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
            g.fillAll(CalibrePalette::bgCanvas.withAlpha(0.30f));
        }
        else
        {
            g.fillAll(CalibrePalette::bgDeep);
        }
    }

    // 2. Riveted Brushed-Aluminum CALIBER V2 Nameplate in its 3D recessed top-left pocket on ALL 3 pages!
    {
        auto plateRect = juce::Rectangle<float>(52.0f * sx, 11.0f * sy, 158.0f * sx, 30.0f * sy);
        const float fs = std::sqrt(sx);
        CaliberNameplate::draw(g, plateRect, uiFont(11.8f * fs, true), monoFont(5.9f * fs, true), uiFont(8.1f * fs, true).italicised());
    }

    if (activeView == 1)
        return;

    const float fs = std::sqrt(sx);
    auto drawHeaderTelemetry = [&](juce::Rectangle<int> r, const juce::String& badge) {
        if (badge.isEmpty() || r.isEmpty()) return;
        g.setFont(monoFont(9.5f * fs));
        g.setColour(juce::Colour(0xff96A3B8));
        g.drawText(badge, r.getRight() - juce::roundToInt(94.0f * sx), r.getY() + juce::roundToInt(7.0f * sy),
                   juce::roundToInt(76.0f * sx), juce::roundToInt(20.0f * sy), juce::Justification::centredRight);
    };

    const bool hpOn = processor.apvts.getRawParameterValue("hpEnabled")->load() > 0.5f;
    const int hpHz = static_cast<int>(std::round(processor.apvts.getRawParameterValue("hpFreq")->load()));
    const int widthPct = static_cast<int>(std::round(processor.apvts.getRawParameterValue("imgWidth")->load()));

    if (activeView == 0)
    {
        drawHeaderTelemetry(eqCardRect, hpOn ? ("HPF " + juce::String(hpHz) + " Hz") : "HPF OFF");
    }
    else if (activeView == 2)
    {
        drawHeaderTelemetry(compCardRect, "GR " + juce::String(processor.meterCompGr.load(), 1) + " dB");
        drawHeaderTelemetry(satCardRect,  "4x OS");
        drawHeaderTelemetry(imgCardRect,  "W " + juce::String(widthPct) + "%");
        drawHeaderTelemetry(limCardRect,  "GR " + juce::String(processor.meterLimGr.load(), 1) + " dB");
    }
    drawHeaderTelemetry(metersCardRect, "BS.1770");

    // Silkscreened Hardware Module Titles (for panels without power ToggleButtons)
    g.setFont(uiFont(12.2f * fs, true));
    g.setColour(juce::Colour(0xffEAE3D5));
    const int padX = juce::roundToInt(20.0f * sx);
    const int hdrY = juce::roundToInt(7.0f * sy);
    const int hdrH = juce::roundToInt(22.0f * sy);

    if (activeView == 0)
    {
        g.drawText("01. DYNAMIC SPECTRUM EQ", specCardRect.getX() + padX, specCardRect.getY() + hdrY,
                   juce::roundToInt(260.0f * sx), hdrH, juce::Justification::centredLeft);
        g.drawText("INPUT & OUTPUT TRIM", trimCardRect.getX() + padX, trimCardRect.getY() + hdrY,
                   juce::roundToInt(160.0f * sx), hdrH, juce::Justification::centredLeft);

        g.setFont(monoFont(9.5f * fs));
        g.setColour(juce::Colour(0xff8D99AE));
        g.drawText("20 HZ - 20 KHZ  |  SLOT " + juce::String(processor.getActiveSlot() == 0 ? "A" : "B"),
                   specCardRect.getX() + juce::roundToInt(250.0f * sx), specCardRect.getY() + hdrY + 1,
                   juce::roundToInt(180.0f * sx), hdrH, juce::Justification::centredLeft);
    }

    g.setFont(uiFont(12.2f * fs, true));
    g.setColour(juce::Colour(0xffEAE3D5));
    g.drawText("MASTER OUTPUT & LUFS", metersCardRect.getX() + padX, metersCardRect.getY() + hdrY,
               juce::roundToInt(185.0f * sx), hdrH, juce::Justification::centredLeft);
    g.drawText("STEREO VECTORSCOPE", scopeCardRect.getX() + padX, scopeCardRect.getY() + hdrY,
               juce::roundToInt(185.0f * sx), hdrH, juce::Justification::centredLeft);

    // 02. Glue Comp Analog VU Meter locked directly inside its 3D raytraced recessed window (135, 174, 256, 128)!
    if (activeView == 2)
    {
        // Per-instance smoothVuGr member
        const float rawGr = std::abs(static_cast<float>(processor.meterCompGr.load()));
        const float coeff = (rawGr > smoothVuGr) ? 0.42f : 0.14f;
        smoothVuGr += (rawGr - smoothVuGr) * coeff;

        auto vuRect = juce::Rectangle<int>(
            juce::roundToInt(137.0f * sx), juce::roundToInt(176.0f * sy),
            juce::roundToInt(252.0f * sx), juce::roundToInt(124.0f * sy));
        Caliber3DAssets::drawAnalogVuMeter(g, vuRect, smoothVuGr);
    }
}
void CaliberV2AudioProcessorEditor::paintOverChildren(juce::Graphics& g)
{
    const float sx = getWidth()  / 1280.0f;
    const float sy = getHeight() / 800.0f;
    auto R = [sx, sy](float x, float y, float rw, float rh) {
        const int x0 = juce::roundToInt(x * sx);
        const int y0 = juce::roundToInt(y * sy);
        const int x1 = juce::roundToInt((x + rw) * sx);
        const int y1 = juce::roundToInt((y + rh) * sy);
        return juce::Rectangle<int>(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
    };

    if (activeView == 0)
    {
        Caliber3DAssets::drawOpticalGlassSheen(g, R(52.0f,  170.0f, 878.0f, 420.0f));
        Caliber3DAssets::drawOpticalGlassSheen(g, R(962.0f, 170.0f, 266.0f, 354.0f));
        Caliber3DAssets::drawOpticalGlassSheen(g, R(962.0f, 584.0f, 266.0f, 198.0f));
    }
    else if (activeView == 1)
    {
        Caliber3DAssets::drawOpticalGlassSheen(g, R(54.0f,  170.0f, 414.0f, 274.0f));
        Caliber3DAssets::drawOpticalGlassSheen(g, R(962.0f, 170.0f, 266.0f, 610.0f));

        // 3D Neon Jewel Dome target status lamps inside the 5 recessed Compliance pockets
        const int activeTarget = processor.activeTargetIndex.load();
        const int jewelSz = std::max(14, juce::roundToInt(18.0f * sy));
        for (int i = 0; i < 5; ++i)
        {
            const bool isSel = (i == activeTarget);
            const auto& lampImg = isSel ? Caliber3DAssets::getToggleOn() : Caliber3DAssets::getToggleOff();
            if (lampImg.isValid())
            {
                auto bay = R(502.0f, 176.0f + i * 120.0f, 428.0f, 112.0f);
                g.setOpacity(isSel ? 0.96f : 0.38f);
                g.drawImageWithin(lampImg, bay.getRight() - juce::roundToInt(148.0f * sx),
                                  bay.getY() + juce::roundToInt(10.0f * sy), jewelSz, jewelSz,
                                  juce::RectanglePlacement::centred);
            }
        }
        g.setOpacity(1.0f);
    }
    else if (activeView == 2)
    {
        Caliber3DAssets::drawOpticalGlassSheen(g, R(137.0f, 176.0f, 252.0f, 124.0f));
        Caliber3DAssets::drawOpticalGlassSheen(g, R(962.0f, 170.0f, 266.0f, 354.0f));
        Caliber3DAssets::drawOpticalGlassSheen(g, R(962.0f, 584.0f, 266.0f, 198.0f));
    }
}

void CaliberV2AudioProcessorEditor::resized()
{
    const int w = getWidth();
    const int h = getHeight();
    const float sx = w / 1280.0f;
    const float sy = h / 800.0f;

    auto S  = [sx](float px) { return juce::roundToInt(px * sx); };
    auto SY = [sy](float py) { return juce::roundToInt(py * sy); };
    auto R  = [sx, sy](float x, float y, float rw, float rh) {
        const int x0 = juce::roundToInt(x * sx);
        const int y0 = juce::roundToInt(y * sy);
        const int x1 = juce::roundToInt((x + rw) * sx);
        const int y1 = juce::roundToInt((y + rh) * sy);
        return juce::Rectangle<int>(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
    };

    struct FlexItem { juce::Component* comp; float weight; int vInset = 0; };
    auto placeFlexRow = [](juce::Rectangle<int> row, int gap, std::initializer_list<FlexItem> items)
    {
        float totalW = 0.0f;
        int count = 0;
        for (const auto& it : items)
            if (it.comp != nullptr) { totalW += it.weight; ++count; }
        if (count == 0 || totalW <= 0.0f) return;

        const int availW = std::max(0, row.getWidth() - gap * (count - 1));
        float acc = 0.0f;
        int idx = 0;
        for (const auto& it : items)
        {
            if (it.comp == nullptr) continue;
            const int x0 = row.getX() + static_cast<int>(std::round(availW * (acc / totalW))) + idx * gap;
            acc += it.weight;
            const int x1 = row.getX() + static_cast<int>(std::round(availW * (acc / totalW))) + idx * gap;
            it.comp->setBounds(x0, row.getY() + it.vInset, std::max(1, x1 - x0), std::max(1, row.getHeight() - it.vInset * 2));
            ++idx;
        }
    };

    const int gap = std::max(3, S(4.0f));

    // --- Top Master Console Deck (inside 3D milled control troughs at x = 40..1240, y = 6..120) ---
    placeFlexRow(R(222.0f, 13.0f, 998.0f, 26.0f), gap, {
        { &tabRackBtn,   1.35f },
        { &tabScopeBtn,  1.35f },
        { &tabDynBtn,    1.35f },
        { &bgPickerBtn,  1.15f },
        { &slotABtn,     0.42f },
        { &slotBBtn,     0.42f },
        { &copySlotBtn,  0.65f },
        { &monoBtn,      0.78f },
        { &dimBtn,       0.88f },
        { &autoGainBtn,  1.08f },
        { &deltaSoloBtn, 0.78f },
        { &bypassBtn,    1.30f }
    });

    const bool showV2Strip = (v2MatchScanStrip != nullptr && w >= 960);
    if (v2MatchScanStrip != nullptr)
        v2MatchScanStrip->setVisible(showV2Strip);

    placeFlexRow(R(56.0f, 49.0f, 1166.0f, 26.0f), gap, {
        { &refSourceBtn,   1.30f },
        { &scanMixBtn,     1.10f },
        { &matchAmtSlider, 1.35f, SY(4.0f) },
        { &savePrintBtn,   0.72f },
        { &loadPrintBtn,   0.72f },
        { &matchPrintBtn,  0.85f },
        { &scanToggleBtn,  1.10f },
        { &liveAutoBtn,    0.85f },
        { &exportWavBtn,   0.92f },
        { showV2Strip ? v2MatchScanStrip.get() : nullptr, 3.65f }
    });

    placeFlexRow(R(56.0f, 85.0f, 1166.0f, 26.0f), gap, {
        { &presetBox,           2.40f },
        { &targetBox,           1.90f },
        { &savePresetBtn,       0.62f },
        { &loadPresetBtn,       0.62f },
        { &userPresetBox,       1.50f },
        { &auditionBtn,         1.10f },
        { &liveInBtn,           0.82f },
        { &auditionScrubSlider, 2.20f, SY(4.0f) },
        { &auditionTimeLabel,   0.95f }
    });

    // --- Page 2 Container (canonical 0, 122, 1280, 678) ---
    loudnessScopePanel.setBounds(R(0.0f, 122.0f, 1280.0f, 678.0f));

    // --- Exact 1:1 Canonical Module Plate Rects (matching Blender 3D CNC faceplates!) ---
    metersCardRect = R(950.0f, 128.0f, 290.0f, 408.0f);
    scopeCardRect  = R(950.0f, 544.0f, 290.0f, 248.0f);

    specCardRect   = R(40.0f,  128.0f, 902.0f, 474.0f);
    eqCardRect     = R(40.0f,  610.0f, 622.0f, 182.0f);
    trimCardRect   = R(670.0f, 610.0f, 272.0f, 182.0f);

    compCardRect   = R(40.0f,  128.0f, 447.0f, 328.0f);
    satCardRect    = R(495.0f, 128.0f, 447.0f, 328.0f);
    imgCardRect    = R(40.0f,  464.0f, 447.0f, 328.0f);
    limCardRect    = R(495.0f, 464.0f, 447.0f, 328.0f);

    // --- Right Column Recessed CRT/Meter Pockets ---
    rackMeters.setBounds(R(962.0f, 170.0f, 266.0f, 354.0f));
    expandScopeBtn.setBounds(scopeCardRect.getRight() - S(82.0f), scopeCardRect.getY() + SY(7.0f), S(58.0f), SY(22.0f));
    rackVectorscope.setBounds(R(962.0f, 584.0f, 266.0f, 198.0f));

    // --- Page 1: 01. Dynamic Spectrum EQ Pocket ---
    flattenEqBtn.setBounds(specCardRect.getRight() - S(118.0f), specCardRect.getY() + SY(4.5f), S(96.0f),  SY(27.0f));
    preTraceBtn.setBounds(specCardRect.getRight()  - S(236.0f), specCardRect.getY() + SY(4.5f), S(112.0f), SY(27.0f));
    tonalZoneBtn.setBounds(specCardRect.getRight() - S(458.0f), specCardRect.getY() + SY(4.5f), S(216.0f), SY(27.0f));
    spectrumEq.setBounds(R(52.0f, 170.0f, 878.0f, 420.0f));

    auto placeKnobRow = [SY](std::initializer_list<KnobControl*> knobs, juce::Rectangle<int> area) {
        const int count = static_cast<int>(knobs.size());
        if (count == 0) return;
        const int slotW = area.getWidth() / count;
        int idx = 0;
        for (auto* k : knobs)
        {
            auto slot = juce::Rectangle<int>(area.getX() + idx * slotW, area.getY(), slotW, area.getHeight());
            k->label.setBounds(slot.removeFromTop(SY(14.0f)));
            k->slider.setBounds(slot.reduced(2, 0));
            ++idx;
        }
    };

    // --- Page 1: Multi-Band EQ Inspector ---
    eqPowerBtn.setBounds(eqCardRect.getX() + S(16.0f), eqCardRect.getY() + SY(5.0f), S(164.0f), SY(24.0f));
    eqBandSoloBtn.setBounds(eqCardRect.getRight() - S(330.0f), eqCardRect.getY() + SY(6.0f), S(92.0f), SY(22.0f));
    eqPresetBox.setBounds(eqCardRect.getRight()   - S(232.0f), eqCardRect.getY() + SY(6.0f), S(128.0f), SY(22.0f));

    auto tabRow = R(52.0f, 650.0f, 598.0f, 26.0f);
    for (int i = 0; i < 8; ++i)
    {
        const int x0 = tabRow.getX() + (tabRow.getWidth() * i) / 8;
        const int x1 = tabRow.getX() + (tabRow.getWidth() * (i + 1)) / 8;
        eqBandTabs[static_cast<size_t>(i)].setBounds(x0 + 1, tabRow.getY(), std::max(1, (x1 - x0) - 2), tabRow.getHeight());
    }

    auto eqInner = R(52.0f, 682.0f, 598.0f, 102.0f);
    const int leftCtrlW = S(124.0f);
    auto eqLeftCtrl = eqInner.removeFromLeft(leftCtrlW);
    const int ctrlW = leftCtrlW - S(6.0f);
    const int ctrlH = juce::jlimit(18, SY(26.0f), (eqLeftCtrl.getHeight() - SY(10.0f)) / 3);
    const int ctrlGap = std::max(2, (eqLeftCtrl.getHeight() - ctrlH * 3) / 4);
    hpEngageBtn.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getCentreY() - ctrlH / 2, ctrlW, ctrlH);
    eqBandEngageBtn.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + ctrlGap, ctrlW, ctrlH);
    eqBandTypeBox.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + ctrlGap * 2 + ctrlH, ctrlW, ctrlH);
    eqBandMsBox.setBounds(eqLeftCtrl.getX(), eqLeftCtrl.getY() + ctrlGap * 3 + ctrlH * 2, ctrlW, ctrlH);

    placeKnobRow({ &hpFreqK }, eqInner);
    placeKnobRow({ &eqBandFreqK, &eqBandGainK, &eqBandQK, &eqBandDynK }, eqInner);

    // --- Page 1: Input & Output Trim ---
    swapLrBtn.setBounds(trimCardRect.getRight()      - S(70.0f),  trimCardRect.getY() + SY(6.0f), S(54.0f), SY(22.0f));
    phaseInvertBtn.setBounds(trimCardRect.getRight() - S(138.0f), trimCardRect.getY() + SY(6.0f), S(64.0f), SY(22.0f));
    auto trimInner = R(682.0f, 648.0f, 248.0f, 136.0f);
    auto ditherRow = trimInner.removeFromBottom(SY(22.0f));
    ditherBox.setBounds(ditherRow.getCentreX() - S(62.0f), ditherRow.getY(), S(124.0f), SY(22.0f));
    placeKnobRow({ &inGainK, &outGainK }, trimInner);

    // --- Page 3: 02. Glue Bus Compressor (3D VU Window at 135,174,256,128 + 8-knob lower deck at 50,314,427,132) ---
    compPowerBtn.setBounds(compCardRect.getX() + S(16.0f), compCardRect.getY() + SY(5.0f), S(138.0f), SY(24.0f));
    compAutoRelBtn.setBounds(compCardRect.getRight() - S(260.0f), compCardRect.getY() + SY(6.0f), S(72.0f), SY(22.0f));
    compPresetBox.setBounds(compCardRect.getRight()  - S(184.0f), compCardRect.getY() + SY(6.0f), S(156.0f), SY(22.0f));

    auto glueKnobTray = R(50.0f, 316.0f, 427.0f, 130.0f);
    {
        std::initializer_list<KnobControl*> glueKnobs = {
            &compThreshK, &compRatioK, &compAttackK, &compReleaseK, &compKneeK, &compMakeupK, &compMixK, &compScFreqK
        };
        const int slotW = glueKnobTray.getWidth() / 8;
        int idx = 0;
        for (auto* k : glueKnobs)
        {
            auto slot = juce::Rectangle<int>(glueKnobTray.getX() + idx * slotW, glueKnobTray.getY(), slotW, glueKnobTray.getHeight());
            const int lblH = SY(15.0f);
            k->label.setBounds(slot.removeFromBottom(lblH));
            slot.removeFromBottom(2);
            k->slider.setBounds(slot.reduced(1, 0));
            ++idx;
        }
    }

    // --- Page 3: 03. Harmonic Exciter (milled 4-mode switch trough at 505,170,427,30) ---
    satPowerBtn.setBounds(satCardRect.getX() + S(16.0f), satCardRect.getY() + SY(5.0f), S(176.0f), SY(24.0f));
    satPresetBox.setBounds(satCardRect.getRight() - S(190.0f), satCardRect.getY() + SY(6.0f), S(120.0f), SY(22.0f));
    auto modeRow = R(508.0f, 173.0f, 421.0f, 24.0f);
    for (int i = 0; i < 4; ++i)
    {
        const int x0 = modeRow.getX() + (modeRow.getWidth() * i) / 4;
        const int x1 = modeRow.getX() + (modeRow.getWidth() * (i + 1)) / 4;
        satModeBtns[static_cast<size_t>(i)].setBounds(x0 + 1, modeRow.getY(), std::max(1, (x1 - x0) - 2), modeRow.getHeight());
    }
    placeKnobRow({ &satDriveK, &satToneK, &satMixK }, R(508.0f, 206.0f, 421.0f, 238.0f));

    // --- Page 3: 04. M/S Stereo Imager ---
    imgPowerBtn.setBounds(imgCardRect.getX() + S(16.0f), imgCardRect.getY() + SY(5.0f), S(164.0f), SY(24.0f));
    imgPresetBox.setBounds(imgCardRect.getRight() - S(198.0f), imgCardRect.getY() + SY(6.0f), S(120.0f), SY(22.0f));
    auto imgInner = R(52.0f, 508.0f, 423.0f, 274.0f);
    auto imgBot   = imgInner.removeFromBottom(SY(24.0f));
    monoMakerBtn.setBounds(imgBot.getCentreX() - S(48.0f), imgBot.getY(), S(96.0f), SY(22.0f));
    placeKnobRow({ &imgWidthK, &monoMakerFreqK, &sideTiltK }, imgInner);

    // --- Page 3: 05. True-Peak Limiter (milled bottom-right ceiling trough at 676,754,256,28) ---
    limPowerBtn.setBounds(limCardRect.getX() + S(16.0f), limCardRect.getY() + SY(5.0f), S(182.0f), SY(24.0f));
    limPresetBox.setBounds(limCardRect.getRight() - S(212.0f), limCardRect.getY() + SY(6.0f), S(116.0f), SY(22.0f));
    auto limInner = R(508.0f, 508.0f, 421.0f, 240.0f);
    placeKnobRow({ &limDriveK, &limCeilingK, &limReleaseK }, limInner);

    if (activeView == 2)
    {
        limLookaheadBtn.setBounds(R(506.0f, 756.0f, 108.0f, 24.0f));
        ditherBox.setBounds(R(618.0f, 757.0f, 104.0f, 22.0f));
        auto ceilTray = R(726.0f, 757.0f, 204.0f, 22.0f);
        const int cw = (ceilTray.getWidth() - 6) / 3;
        ceilStreamBtn.setBounds(ceilTray.getX(),              ceilTray.getY(), cw, ceilTray.getHeight());
        ceilClubBtn.setBounds(ceilTray.getX() + cw + 3,       ceilTray.getY(), cw, ceilTray.getHeight());
        ceilCdBtn.setBounds(ceilTray.getX() + (cw + 3) * 2,   ceilTray.getY(), cw, ceilTray.getHeight());
        ditherBox.toFront(false);
    }
    else
    {
        limLookaheadBtn.setBounds(R(508.0f, 756.0f, 126.0f, 24.0f));
        auto ceilTray = R(679.0f, 757.0f, 250.0f, 22.0f);
        const int cw = (ceilTray.getWidth() - 6) / 3;
        ceilStreamBtn.setBounds(ceilTray.getX(),              ceilTray.getY(), cw, ceilTray.getHeight());
        ceilClubBtn.setBounds(ceilTray.getX() + cw + 3,       ceilTray.getY(), cw, ceilTray.getHeight());
        ceilCdBtn.setBounds(ceilTray.getX() + (cw + 3) * 2,   ceilTray.getY(), cw, ceilTray.getHeight());
    }
}

void CaliberV2AudioProcessorEditor::refreshUserPresets()
{
    auto dir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                   .getChildFile("Caliber V2").getChildFile("Presets");
    if (!dir.exists())
        dir.createDirectory();

    userPresetFiles = dir.findChildFiles(juce::File::findFiles, false, "*.xml");
    userPresetFiles.sort();

    userPresetBox.clear(juce::dontSendNotification);
    for (int i = 0; i < userPresetFiles.size(); ++i)
        userPresetBox.addItem(userPresetFiles[i].getFileNameWithoutExtension(), i + 1);
}


