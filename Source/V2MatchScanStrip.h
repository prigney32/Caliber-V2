#pragma once

#include "V2ApvtsParams.h"
#include "V2DSPContracts.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <memory>

namespace calibre::v2 {

/**
 * Reference A/B Spectral Matcher Strip (Row 2 Right):
 *   1. [Scan Source] captures your unmastered input mix spectrum (pre-chain).
 *   2. [Scan Ref]    captures a commercial reference track (or uses active Tonal Zone if unscanned).
 *   3. [Mode]        Off | Dynamic Bias (60% dynamic + 40% static EQ) | Static Target (100% static EQ).
 *   4. [Apply]       Applies/toggles the spectral match curve & arms live Blend slider control.
 *   5. [Blend %]     Continuously scales the 7-band spectral match curve from 0% to 100% in real time!
 */
class MatchScanStrip : public juce::Component {
public:
    using ScanCallback  = std::function<void(ScanMode)>;
    using ResetCallback = std::function<void()>;
    using ApplyCallback = std::function<void(bool)>;

    MatchScanStrip(juce::AudioProcessorValueTreeState& apvts,
                   ScanCallback onStartScan,
                   ScanCallback onStopScan,
                   ResetCallback onResetProfiles,
                   ApplyCallback onApply = nullptr)
        : apvts_(apvts),
          onStartScan_(std::move(onStartScan)),
          onStopScan_(std::move(onStopScan)),
          onResetProfiles_(std::move(onResetProfiles)),
          onApply_(std::move(onApply)) {
        addAndMakeVisible(scanSourceBtn_);
        addAndMakeVisible(scanRefBtn_);
        addAndMakeVisible(resetBtn_);
        addAndMakeVisible(applyBtn_);
        addAndMakeVisible(modeBox_);
        addAndMakeVisible(blendSlider_);
        addAndMakeVisible(statusLabel_);

        scanSourceBtn_.setClickingTogglesState(true);
        scanRefBtn_.setClickingTogglesState(true);

        scanSourceBtn_.setTooltip("Scan your input mix (Pre-EQ) for ~3 seconds to capture its spectral fingerprint.");
        scanRefBtn_.setTooltip("Scan your loaded Ref Source audio file (or live reference track) to capture the target spectrum.");
        modeBox_.setTooltip("Match Mode: Off (bypass match), Dynamic Bias (reactive dynamic EQ + gentle static EQ), or Static Target (full 7-band EQ curve).");
        applyBtn_.setTooltip("Capture/apply the Reference vs. Source match curve onto the 7-band EQ.");
        blendSlider_.setTooltip("Match Blend (0% - 100%): Drag to continuously scale the matched 7-band EQ curve in real time.");

        scanSourceBtn_.onClick = [this] {
            if (scanSourceBtn_.getToggleState()) {
                scanRefBtn_.setToggleState(false, juce::dontSendNotification);
                if (onStartScan_) onStartScan_(ScanMode::Source);
            } else if (onStopScan_) {
                onStopScan_(ScanMode::Source);
            }
        };

        scanRefBtn_.onClick = [this] {
            if (scanRefBtn_.getToggleState()) {
                scanSourceBtn_.setToggleState(false, juce::dontSendNotification);
                if (onStartScan_) onStartScan_(ScanMode::Reference);
            } else if (onStopScan_) {
                onStopScan_(ScanMode::Reference);
            }
        };

        resetBtn_.onClick = [this] {
            scanSourceBtn_.setToggleState(false, juce::dontSendNotification);
            scanRefBtn_.setToggleState(false, juce::dontSendNotification);
            if (onResetProfiles_) onResetProfiles_();
        };

        blendSlider_.setSliderStyle(juce::Slider::LinearHorizontal);
        blendSlider_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 20);
        blendSlider_.setTextValueSuffix("%");

        modeBox_.addItemList({ "Match: Off", "Dynamic Bias", "Static Target" }, 1);

        blendAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            apvts_, params::kMatchBlendId, blendSlider_);
        modeAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts_, params::kMatchModeId, modeBox_);

        // Dragging the Blend slider live-updates the 7-band EQ immediately!
        blendSlider_.onValueChange = [this] {
            if (inBlendCallback_) return;
            if (!blendSlider_.isMouseButtonDown() && !isDraggingBlend_) return;
            inBlendCallback_ = true;
            if (onApply_) onApply_(false);
            inBlendCallback_ = false;
        };
        blendSlider_.onDragStart = [this] {
            isDraggingBlend_ = true;
            if (onApply_) onApply_(true);
        };
        blendSlider_.onDragEnd = [this] {
            isDraggingBlend_ = false;
            if (onApply_) onApply_(false);
        };

        applyBtn_.onClick = [this] {
            if (onApply_) onApply_(true);
        };
        modeBox_.onChange = [this] {
            if (modeBox_.isPopupActive() || modeBox_.getSelectedId() > 0)
                if (onApply_) onApply_(false);
        };

        statusLabel_.setText("Idle", juce::dontSendNotification);
        statusLabel_.setJustificationType(juce::Justification::centredRight);
    }

    void updateFromSnapshot(const SpectralMatchSnapshot& snap) {
        if (snap.version == lastVersion_ && snap.activeScan == lastMode_)
            return;

        lastVersion_ = snap.version;
        lastMode_ = snap.activeScan;

        const bool scanningSrc = (snap.activeScan == ScanMode::Source);
        const bool scanningRef = (snap.activeScan == ScanMode::Reference);
        scanSourceBtn_.setToggleState(scanningSrc, juce::dontSendNotification);
        scanRefBtn_.setToggleState(scanningRef, juce::dontSendNotification);

        const int pct = juce::jlimit(0, 100, static_cast<int>(snap.scanProgress * 100.0f));
        scanSourceBtn_.setButtonText(scanningSrc ? ("Src " + juce::String(pct) + "%") : "Scan Source");
        scanRefBtn_.setButtonText(scanningRef ? ("Ref " + juce::String(pct) + "%") : "Scan Ref");
    }

    void resized() override {
        auto area = getLocalBounds().reduced(1);
        if (area.getWidth() <= 0 || area.getHeight() <= 0)
            return;

        const int width = area.getWidth();
        const int gap = width < 520 ? 3 : 4;
        const bool showReset = width >= 960;

        resetBtn_.setVisible(showReset);
        statusLabel_.setVisible(false);
        blendSlider_.setVisible(true);

        auto takeComp = [&](juce::Component& comp, int desiredWidth, int minWidth) {
            if (!comp.isVisible() || area.getWidth() < minWidth) {
                comp.setBounds(0, 0, 0, 0);
                return;
            }
            const int w = juce::jmin(desiredWidth, area.getWidth());
            comp.setBounds(area.removeFromLeft(w));
            if (area.getWidth() > gap)
                area.removeFromLeft(gap);
            else
                area.setWidth(0);
        };

        takeComp(scanSourceBtn_, 74, 48);
        takeComp(scanRefBtn_,    64, 44);
        if (showReset) takeComp(resetBtn_, 46, 38);
        takeComp(modeBox_,       96, 64);
        takeComp(applyBtn_,      48, 38);

        if (area.getWidth() >= 48)
            blendSlider_.setBounds(area);
        else
            blendSlider_.setBounds(0, 0, 0, 0);
    }

private:
    juce::AudioProcessorValueTreeState& apvts_;
    ScanCallback onStartScan_;
    ScanCallback onStopScan_;
    ResetCallback onResetProfiles_;
    ApplyCallback onApply_;

    juce::TextButton scanSourceBtn_ { "Scan Source" };
    juce::TextButton scanRefBtn_    { "Scan Ref" };
    juce::TextButton resetBtn_      { "Reset" };
    juce::TextButton applyBtn_      { "Apply" };
    juce::ComboBox modeBox_;
    juce::Slider blendSlider_;
    juce::Label statusLabel_;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> blendAttachment_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment_;

    bool inBlendCallback_ = false;
    bool isDraggingBlend_ = false;
    uint32_t lastVersion_ = 0;
    ScanMode lastMode_ = ScanMode::Idle;
};

} // namespace calibre::v2