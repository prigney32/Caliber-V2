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

    MatchScanStrip(juce::AudioProcessorValueTreeState& apvts,
                   ScanCallback onStartScan,
                   ScanCallback onStopScan,
                   ResetCallback onResetProfiles)
        : onStartScan_(std::move(onStartScan)),
          onStopScan_(std::move(onStopScan)),
          onResetProfiles_(std::move(onResetProfiles)) {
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
        modeAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, params::kMatchModeId, modeBox_);
        applyAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, params::kMatchApplyId, applyBtn_);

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
        auto area = getLocalBounds().reduced(4);
        const int gap = 6;
        scanSourceBtn_.setBounds(area.removeFromLeft(96));
        area.removeFromLeft(gap);
        scanRefBtn_.setBounds(area.removeFromLeft(92));
        area.removeFromLeft(gap);
        resetBtn_.setBounds(area.removeFromLeft(64));
        area.removeFromLeft(gap);
        modeBox_.setBounds(area.removeFromLeft(126));
        area.removeFromLeft(gap);
        applyBtn_.setBounds(area.removeFromLeft(72));
        area.removeFromLeft(gap);
        statusLabel_.setBounds(area.removeFromRight(76));
        area.removeFromRight(gap);
        blendSlider_.setBounds(area);
    }

private:
    ScanCallback onStartScan_;
    ScanCallback onStopScan_;
    ResetCallback onResetProfiles_;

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

    uint32_t lastVersion_ = 0;
    ScanMode lastMode_ = ScanMode::Idle;
};

} // namespace calibre::v2