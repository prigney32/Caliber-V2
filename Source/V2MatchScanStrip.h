#pragma once

#include "V2ApvtsParams.h"
#include "V2DSPContracts.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <memory>

namespace calibre::v2 {

/**
 * Compact header/strip for Caliber V2 Source Scan, Reference Scan,
 * Spectral Match mode/blend, and one-shot Apply trigger.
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
        : onStartScan_(std::move(onStartScan)),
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
        blendSlider_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 20);

        modeBox_.addItemList({ "Off", "Dynamic Bias", "Static Target" }, 1);

        blendAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            apvts, params::kMatchBlendId, blendSlider_);
        blendSlider_.onValueChange = [this] {
            if (inBlendCallback_) return;
            inBlendCallback_ = true;
            if (onApply_) onApply_(false);
            inBlendCallback_ = false;
        };
        modeAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, params::kMatchModeId, modeBox_);

        applyBtn_.onClick = [this] {
            if (onApply_) onApply_(true);
        };
        modeBox_.onChange = [this] {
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
        if (scanningSrc)
            statusLabel_.setText("Src " + juce::String(pct) + "%", juce::dontSendNotification);
        else if (scanningRef)
            statusLabel_.setText("Ref " + juce::String(pct) + "%", juce::dontSendNotification);
        else
            statusLabel_.setText("v" + juce::String(snap.version), juce::dontSendNotification);
    }

    void resized() override {
        auto area = getLocalBounds().reduced(1);
        if (area.getWidth() <= 0 || area.getHeight() <= 0)
            return;

        const int width = area.getWidth();
        const int gap = width < 520 ? 2 : 4;
        const bool showReset = width >= 960;
        const bool showStatus = width >= 460;
        const bool showBlend = width >= 340;

        resetBtn_.setVisible(showReset);
        statusLabel_.setVisible(showStatus);
        blendSlider_.setVisible(showBlend);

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

        takeComp(scanSourceBtn_, 72, 46);
        takeComp(scanRefBtn_,    66, 44);
        takeComp(resetBtn_,      48, 38);
        takeComp(modeBox_,       94, 64);
        takeComp(applyBtn_,      54, 40);

        if (showStatus && area.getWidth() > 54) {
            const int statusW = juce::jmin(56, area.getWidth() / 4);
            statusLabel_.setBounds(area.removeFromRight(statusW));
            if (area.getWidth() > gap)
                area.removeFromRight(gap);
        } else {
            statusLabel_.setBounds(0, 0, 0, 0);
        }

        if (showBlend && area.getWidth() >= 44)
            blendSlider_.setBounds(area);
        else
            blendSlider_.setBounds(0, 0, 0, 0);
    }

private:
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
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> applyAttachment_;

    bool inBlendCallback_ = false;
    uint32_t lastVersion_ = 0;
    ScanMode lastMode_ = ScanMode::Idle;
};

} // namespace calibre::v2