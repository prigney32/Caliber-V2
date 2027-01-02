#pragma once
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <type_traits>
#include <thread>
#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>

#if JUCE_WINDOWS
 #ifndef NOMINMAX
  #define NOMINMAX 1
 #endif
 #include <windows.h>
#endif

namespace PRigneyAudio::SuiteHub
{
template <typename T, typename = void>
struct HasOptionalValue : std::false_type {};
template <typename T>
struct HasOptionalValue<T, std::void_t<decltype(std::declval<const T&>().has_value())>> : std::true_type {};

template <typename T>
inline juce::String unwrapTrackNameField(const T& field)
{
    if constexpr (HasOptionalValue<T>::value)
        return field.has_value() ? *field : juce::String();
    else
        return field;
}

template <typename T>
inline uint32_t unwrapTrackColourField(const T& field) noexcept
{
    if constexpr (HasOptionalValue<T>::value)
        return (field.has_value() && !field->isTransparent()) ? field->getARGB() : 0u;
    else
        return field.isTransparent() ? 0u : field.getARGB();
}

enum class ProductId : int32_t
{
    Unknown     = 0,
    MaxDrum     = 1,
    KestrelBass = 2,
    KestrelNAM  = 3,
    VoxMax      = 4,
    CaliberV2   = 5,
    SuiteHub    = 6
};

enum class DawCommand : int32_t
{
    None         = 0,
    PlayStop     = 1,
    Record       = 2,
    ReturnToZero = 3,
    ToggleLoop   = 4,
    ToggleMixer  = 5,
    SaveSong     = 6
};

inline const char* getProductName(int32_t id) noexcept
{
    switch (static_cast<ProductId>(id))
    {
        case ProductId::MaxDrum:     return "MAXDRUM";
        case ProductId::KestrelBass: return "KESTREL BASS";
        case ProductId::KestrelNAM:  return "KESTREL NAM";
        case ProductId::VoxMax:      return "VOXMAX";
        case ProductId::CaliberV2:   return "CALIBER V2";
        case ProductId::SuiteHub:    return "SUITEHUB";
        default:                     return "P.RIGNEY NODE";
    }
}

inline const char* getMacroLabelForProduct(int32_t id) noexcept
{
    switch (static_cast<ProductId>(id))
    {
        case ProductId::MaxDrum:     return "CRUSH %";
        case ProductId::KestrelBass: return "SUB DI %";
        case ProductId::KestrelNAM:  return "AMP GAIN";
        case ProductId::VoxMax:      return "DE-NASAL";
        case ProductId::CaliberV2:   return "MATCH %";
        default:                     return "MACRO %";
    }
}

class SuiteSharedBus
{
public:
    static constexpr int      kMaxSlots  = 64;
    static constexpr uint32_t kMagic     = 0x50525334; // 'PRS4' ABI v4 (Full Console + Macro + DAW Control)
    static constexpr float    kNoFloatCmd = -9999.0f;

    struct NodeSlot
    {
        std::atomic<uint32_t> occupied     { 0 };
        std::atomic<int32_t>  productId    { 0 };
        std::atomic<int32_t>  linkGroup    { 0 }; // 0=Off, 1=Grp A, 2=Grp B, 3=Grp C, 4=Grp D
        std::atomic<int32_t>  isMaster     { 0 }; // 0=Member, 1=Master
        std::atomic<int32_t>  roleTag      { 0 }; // MaxDrum role 0..6, etc.
        std::atomic<int32_t>  abSlot       { 0 }; // 0=A, 1=B
        std::atomic<int32_t>  ditherMode   { 0 }; // 0=Off, 1=24-Bit, 2=16-Bit
        std::atomic<int32_t>  autoGainOn   { 0 };
        std::atomic<int32_t>  bypassed     { 0 };
        std::atomic<int32_t>  muted        { 0 };
        std::atomic<int32_t>  soloed       { 0 };
        std::atomic<uint32_t> trackColorArgb { 0 }; // DAW Track Colour from updateTrackProperties

        std::atomic<float>    inGainDb     { 0.0f };   // Input Trim / Drive (-18..+18 dB)
        std::atomic<float>    macroPct     { 50.0f };  // Signature Macro (0..100%)
        std::atomic<float>    outTrimDb    { 0.0f };   // Output Fader (-24..+12 dB)
        std::atomic<float>    inPeakDb     { -96.0f };
        std::atomic<float>    outPeakDb    { -96.0f };
        std::atomic<float>    grDb         { 0.0f };
        std::atomic<float>    unmaskCutDb  { 0.0f };
        std::atomic<float>    envLin       { 0.0f };
        std::atomic<float>    focusHz      { 56.0f };
        std::atomic<int64_t>  lastBeatMs   { 0 };

        // Lock-free remote command mailbox (SuiteHub -> Plugin Instance)
        std::atomic<uint32_t> cmdSeq        { 0 };
        std::atomic<int32_t>  cmdSetGroup   { -1 };
        std::atomic<int32_t>  cmdSetMaster  { -1 };
        std::atomic<int32_t>  cmdSetAb      { -1 };
        std::atomic<int32_t>  cmdSetDither  { -1 };
        std::atomic<int32_t>  cmdSetBypass  { -1 };
        std::atomic<int32_t>  cmdSetMute    { -1 };
        std::atomic<int32_t>  cmdSetSolo    { -1 };
        std::atomic<int32_t>  cmdSetAgc     { -1 };
        std::atomic<int32_t>  cmdStepPreset { 0 };     // -1=prev, +1=next
        std::atomic<int32_t>  cmdSnapSync   { 0 };     // 1=snap Member to Master
        std::atomic<float>    cmdSetInGain  { kNoFloatCmd };
        std::atomic<float>    cmdSetMacro   { kNoFloatCmd };
        std::atomic<float>    cmdSetOutTrim { kNoFloatCmd };

        // Lock-free seqlock strings (DAW track name + active preset name)
        std::atomic<uint32_t> labelSeq     { 0 };
        char                  trackLabel[48] {};
        char                  presetName[48] {};
    };

    struct PendingCommands
    {
        int   newGroup   = -1;
        int   newMaster  = -1;
        int   newAb      = -1;
        int   newDither  = -1;
        int   newBypass  = -1;
        int   newMute    = -1;
        int   newSolo    = -1;
        int   newAgc     = -1;
        int   stepPreset = 0;
        int   snapSync   = 0;
        float newInGain  = kNoFloatCmd;
        float newMacro   = kNoFloatCmd;
        float newOutTrim = kNoFloatCmd;

        bool hasAny() const noexcept
        {
            return newGroup >= 0 || newMaster >= 0 || newAb >= 0 || newDither >= 0
                || newBypass >= 0 || newMute >= 0 || newSolo >= 0 || newAgc >= 0
                || stepPreset != 0 || snapSync != 0
                || newInGain > -500.0f || newMacro > -500.0f || newOutTrim > -500.0f;
        }
    };

    struct SharedMemoryBlock
    {
        std::atomic<uint32_t> magic              { 0 };
        std::atomic<uint32_t> matrixRev          { 1 };

        // Cross-Instrument Unmasking Matrix Controls
        std::atomic<bool>     kickToBassOn       { true };
        std::atomic<float>    kickToBassDepthDb  { 6.0f };
        std::atomic<bool>     voxToGuitarOn      { true };
        std::atomic<float>    voxToGuitarDepthDb { 5.0f };
        std::atomic<bool>     kickToDrumBusOn    { true };
        std::atomic<float>    kickToDrumBusDb    { 5.0f };

        // Global Suite Master Controls
        std::atomic<uint32_t> globalCmdSeq       { 0 };
        std::atomic<int32_t>  globalAbState      { 0 };
        std::atomic<int32_t>  globalDitherMode   { -1 };
        std::atomic<bool>     globalBypassAll    { false };
        std::atomic<bool>     anySoloActive      { false };
        std::atomic<bool>     demoModeActive     { false };

        // Live DAW Host Transport Telemetry (Published by VST3s inside Studio Pro!)
        std::atomic<float>    hostBpm            { 120.0f };
        std::atomic<int32_t>  hostBar            { 1 };
        std::atomic<int32_t>  hostBeat           { 1 };
        std::atomic<float>    hostTimeSec        { 0.0f };
        std::atomic<bool>     hostIsPlaying      { false };
        std::atomic<bool>     hostIsRecording    { false };
        std::atomic<bool>     hostIsLooping      { false };
        std::atomic<int64_t>  hostLastBeatMs     { 0 };

        // DAW Transport Command Queue (SuiteHub.exe -> Studio Pro HWND + SuiteHub.vst3 MMC/MCU MIDI)
        std::atomic<uint32_t> dawCmdSeq          { 0 };
        std::atomic<int32_t>  dawPendingCmd      { 0 };

        std::array<NodeSlot, kMaxSlots> slots {};
    };

    struct CrossUnmaskState
    {
        float kickEnvLin   = 0.0f;
        float kickF0Hz     = 55.0f;
        float snareEnvLin  = 0.0f;
        float voxEnvLin    = 0.0f;
        float voxFocusHz   = 1750.0f;
        int   activeNodes  = 0;
        bool  anySoloed    = false;
    };

    static SuiteSharedBus& instance() noexcept
    {
        static SuiteSharedBus bus;
        return bus;
    }

    SharedMemoryBlock& block() noexcept             { return *sharedPtr; }
    const SharedMemoryBlock& block() const noexcept { return *sharedPtr; }
    bool wasExistingBusAttached() const noexcept    { return attachedToExisting; }

    int registerNode(ProductId prod, const char* initialLabel, int group = 0, bool master = false) noexcept
    {
        const int64_t now = juce::Time::currentTimeMillis();
        for (int i = 0; i < kMaxSlots; ++i)
        {
            auto& sl = sharedPtr->slots[static_cast<size_t>(i)];
            const uint32_t occ = sl.occupied.load(std::memory_order_acquire);
            if (occ != 0 && (now - sl.lastBeatMs.load(std::memory_order_relaxed)) > 3500)
                sl.occupied.store(0u, std::memory_order_release);

            uint32_t expected = 0u;
            if (sl.occupied.compare_exchange_strong(expected, 1u, std::memory_order_acq_rel))
            {
                sl.productId.store(static_cast<int32_t>(prod), std::memory_order_relaxed);
                sl.linkGroup.store(group, std::memory_order_relaxed);
                sl.isMaster.store(master ? 1 : 0, std::memory_order_relaxed);
                sl.roleTag.store(0, std::memory_order_relaxed);
                sl.abSlot.store(0, std::memory_order_relaxed);
                sl.ditherMode.store(0, std::memory_order_relaxed);
                sl.autoGainOn.store(0, std::memory_order_relaxed);
                sl.bypassed.store(0, std::memory_order_relaxed);
                sl.muted.store(0, std::memory_order_relaxed);
                sl.soloed.store(0, std::memory_order_relaxed);
                sl.trackColorArgb.store(0u, std::memory_order_relaxed);
                sl.inGainDb.store(0.0f, std::memory_order_relaxed);
                sl.macroPct.store(50.0f, std::memory_order_relaxed);
                sl.outTrimDb.store(0.0f, std::memory_order_relaxed);
                sl.inPeakDb.store(-96.0f, std::memory_order_relaxed);
                sl.outPeakDb.store(-96.0f, std::memory_order_relaxed);
                sl.grDb.store(0.0f, std::memory_order_relaxed);
                sl.unmaskCutDb.store(0.0f, std::memory_order_relaxed);
                sl.envLin.store(0.0f, std::memory_order_relaxed);
                sl.focusHz.store(prod == ProductId::VoxMax ? 1750.0f : 55.0f, std::memory_order_relaxed);
                sl.cmdSeq.store(0u, std::memory_order_relaxed);
                sl.cmdSetGroup.store(-1, std::memory_order_relaxed);
                sl.cmdSetMaster.store(-1, std::memory_order_relaxed);
                sl.cmdSetAb.store(-1, std::memory_order_relaxed);
                sl.cmdSetDither.store(-1, std::memory_order_relaxed);
                sl.cmdSetBypass.store(-1, std::memory_order_relaxed);
                sl.cmdSetMute.store(-1, std::memory_order_relaxed);
                sl.cmdSetSolo.store(-1, std::memory_order_relaxed);
                sl.cmdSetAgc.store(-1, std::memory_order_relaxed);
                sl.cmdStepPreset.store(0, std::memory_order_relaxed);
                sl.cmdSnapSync.store(0, std::memory_order_relaxed);
                sl.cmdSetInGain.store(kNoFloatCmd, std::memory_order_relaxed);
                sl.cmdSetMacro.store(kNoFloatCmd, std::memory_order_relaxed);
                sl.cmdSetOutTrim.store(kNoFloatCmd, std::memory_order_relaxed);
                sl.labelSeq.store(0u, std::memory_order_relaxed);
                setSlotLabels(i, initialLabel, "Default");
                sl.lastBeatMs.store(now, std::memory_order_release);
                refreshAnySoloFlag();
                return i;
            }
        }
        return -1;
    }

    void unregisterNode(int slotIdx) noexcept
    {
        if (slotIdx >= 0 && slotIdx < kMaxSlots)
        {
            auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
            sl.envLin.store(0.0f, std::memory_order_relaxed);
            sl.soloed.store(0, std::memory_order_relaxed);
            sl.occupied.store(0u, std::memory_order_release);
            refreshAnySoloFlag();
        }
    }

    void setSlotLabels(int slotIdx, const char* trackLbl, const char* presetLbl = nullptr) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.labelSeq.fetch_add(1u, std::memory_order_acq_rel);
        if (trackLbl != nullptr)
        {
            size_t k = 0;
            while (k + 1 < sizeof(sl.trackLabel) && trackLbl[k] != '\0') { sl.trackLabel[k] = trackLbl[k]; ++k; }
            while (k < sizeof(sl.trackLabel)) { sl.trackLabel[k] = '\0'; ++k; }
        }
        if (presetLbl != nullptr)
        {
            size_t k = 0;
            while (k + 1 < sizeof(sl.presetName) && presetLbl[k] != '\0') { sl.presetName[k] = presetLbl[k]; ++k; }
            while (k < sizeof(sl.presetName)) { sl.presetName[k] = '\0'; ++k; }
        }
        sl.labelSeq.fetch_add(1u, std::memory_order_release);
    }

    void setSlotLabel(int slotIdx, const char* lbl) noexcept { setSlotLabels(slotIdx, lbl, nullptr); }

    void setSlotTrackColor(int slotIdx, uint32_t argb) noexcept
    {
        if (slotIdx >= 0 && slotIdx < kMaxSlots)
            sharedPtr->slots[static_cast<size_t>(slotIdx)].trackColorArgb.store(argb, std::memory_order_relaxed);
    }

    void readSlotLabels(int slotIdx, char (&outTrack)[48], char (&outPreset)[48]) const noexcept
    {
        outTrack[0] = '\0';
        outPreset[0] = '\0';
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        const auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        for (int attempt = 0; attempt < 4; ++attempt)
        {
            const uint32_t s1 = sl.labelSeq.load(std::memory_order_acquire);
            if ((s1 & 1u) != 0u) continue;
            std::memcpy(outTrack,  sl.trackLabel, sizeof(outTrack));
            std::memcpy(outPreset, sl.presetName, sizeof(outPreset));
            outTrack[47]  = '\0';
            outPreset[47] = '\0';
            const uint32_t s2 = sl.labelSeq.load(std::memory_order_acquire);
            if (s1 == s2) return;
        }
        const char* fb = getProductName(sl.productId.load(std::memory_order_relaxed));
        size_t k = 0;
        while (k + 1 < sizeof(outTrack) && fb[k] != '\0') { outTrack[k] = fb[k]; ++k; }
        outTrack[k] = '\0';
    }

    void publishHostPlayHead(juce::AudioPlayHead* playHead) noexcept
    {
        if (playHead == nullptr) return;
        if (const auto pos = playHead->getPosition())
        {
            if (const auto bpm = pos->getBpm())
                sharedPtr->hostBpm.store(static_cast<float>(*bpm), std::memory_order_relaxed);
            if (const auto sec = pos->getTimeInSeconds())
                sharedPtr->hostTimeSec.store(static_cast<float>(*sec), std::memory_order_relaxed);
            if (const auto barCount = pos->getBarCount())
                sharedPtr->hostBar.store(static_cast<int32_t>(*barCount) + 1, std::memory_order_relaxed);
            if (const auto ppq = pos->getPpqPosition())
            {
                const double ppqBar = pos->getPpqPositionOfLastBarStart().orFallback(0.0);
                const int beat = std::max(1, static_cast<int>(std::floor(*ppq - ppqBar)) + 1);
                sharedPtr->hostBeat.store(beat, std::memory_order_relaxed);
            }
            sharedPtr->hostIsPlaying.store(pos->getIsPlaying(), std::memory_order_relaxed);
            sharedPtr->hostIsRecording.store(pos->getIsRecording(), std::memory_order_relaxed);
            sharedPtr->hostIsLooping.store(pos->getIsLooping(), std::memory_order_relaxed);
            sharedPtr->hostLastBeatMs.store(juce::Time::currentTimeMillis(), std::memory_order_release);
        }
    }

    void publishNodeTelemetry(int slotIdx, int linkGrp, bool master, int roleTag, int abSlot, int ditherMode,
                              bool bypassed, bool autoGainOn, float inGainDb, float macroPct, float outTrimDb,
                              float inDb, float outDb, float grDb, float unmaskCutDb, float envLin, float focusHz) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.occupied.store(1u, std::memory_order_relaxed);
        sl.linkGroup.store(linkGrp, std::memory_order_relaxed);
        sl.isMaster.store(master ? 1 : 0, std::memory_order_relaxed);
        sl.roleTag.store(roleTag, std::memory_order_relaxed);
        sl.abSlot.store(abSlot, std::memory_order_relaxed);
        sl.ditherMode.store(ditherMode, std::memory_order_relaxed);
        sl.bypassed.store(bypassed ? 1 : 0, std::memory_order_relaxed);
        sl.autoGainOn.store(autoGainOn ? 1 : 0, std::memory_order_relaxed);
        sl.inGainDb.store(std::isfinite(inGainDb) ? juce::jlimit(-24.0f, 24.0f, inGainDb) : 0.0f, std::memory_order_relaxed);
        sl.macroPct.store(std::isfinite(macroPct) ? juce::jlimit(0.0f, 100.0f, macroPct) : 50.0f, std::memory_order_relaxed);
        sl.outTrimDb.store(std::isfinite(outTrimDb) ? juce::jlimit(-24.0f, 24.0f, outTrimDb) : 0.0f, std::memory_order_relaxed);
        sl.inPeakDb.store(std::isfinite(inDb) ? juce::jlimit(-96.0f, 12.0f, inDb) : -96.0f, std::memory_order_relaxed);
        sl.outPeakDb.store(std::isfinite(outDb) ? juce::jlimit(-96.0f, 12.0f, outDb) : -96.0f, std::memory_order_relaxed);
        sl.grDb.store(std::isfinite(grDb) ? juce::jlimit(0.0f, 36.0f, grDb) : 0.0f, std::memory_order_relaxed);
        sl.unmaskCutDb.store(std::isfinite(unmaskCutDb) ? juce::jlimit(0.0f, 24.0f, unmaskCutDb) : 0.0f, std::memory_order_relaxed);
        sl.envLin.store(std::isfinite(envLin) ? juce::jlimit(0.0f, 2.5f, envLin) : 0.0f, std::memory_order_relaxed);
        sl.focusHz.store(std::isfinite(focusHz) ? juce::jlimit(20.0f, 16000.0f, focusHz) : 55.0f, std::memory_order_relaxed);
        sl.lastBeatMs.store(juce::Time::currentTimeMillis(), std::memory_order_release);
    }

    bool isSlotMutedBySuite(int slotIdx) const noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return false;
        const auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        if (sl.muted.load(std::memory_order_relaxed) != 0)
            return true;
        const auto prod = static_cast<ProductId>(sl.productId.load(std::memory_order_relaxed));
        if (prod == ProductId::CaliberV2 || prod == ProductId::SuiteHub)
            return false;
        if (sharedPtr->anySoloActive.load(std::memory_order_relaxed) && sl.soloed.load(std::memory_order_relaxed) == 0)
            return true;
        return false;
    }

    bool isGlobalSuiteBypassed() const noexcept
    {
        return sharedPtr->globalBypassAll.load(std::memory_order_relaxed);
    }

    PendingCommands pollSlotCommands(int slotIdx) noexcept
    {
        PendingCommands cmd;
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return cmd;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        cmd.newGroup   = sl.cmdSetGroup.exchange(-1,  std::memory_order_acq_rel);
        cmd.newMaster  = sl.cmdSetMaster.exchange(-1, std::memory_order_acq_rel);
        cmd.newAb      = sl.cmdSetAb.exchange(-1,     std::memory_order_acq_rel);
        cmd.newDither  = sl.cmdSetDither.exchange(-1, std::memory_order_acq_rel);
        cmd.newBypass  = sl.cmdSetBypass.exchange(-1, std::memory_order_acq_rel);
        cmd.newMute    = sl.cmdSetMute.exchange(-1,   std::memory_order_acq_rel);
        cmd.newSolo    = sl.cmdSetSolo.exchange(-1,   std::memory_order_acq_rel);
        cmd.newAgc     = sl.cmdSetAgc.exchange(-1,    std::memory_order_acq_rel);
        cmd.stepPreset = sl.cmdStepPreset.exchange(0, std::memory_order_acq_rel);
        cmd.snapSync   = sl.cmdSnapSync.exchange(0,   std::memory_order_acq_rel);
        cmd.newInGain  = sl.cmdSetInGain.exchange(kNoFloatCmd,  std::memory_order_acq_rel);
        cmd.newMacro   = sl.cmdSetMacro.exchange(kNoFloatCmd,   std::memory_order_acq_rel);
        cmd.newOutTrim = sl.cmdSetOutTrim.exchange(kNoFloatCmd, std::memory_order_acq_rel);
        if (cmd.newMute >= 0) sl.muted.store(cmd.newMute, std::memory_order_relaxed);
        if (cmd.newSolo >= 0) { sl.soloed.store(cmd.newSolo, std::memory_order_relaxed); refreshAnySoloFlag(); }
        return cmd;
    }

    void sendSlotCommand(int slotIdx, int newGroup, int newMaster, int newAb, int newDither) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        if (newGroup  >= 0) { sl.cmdSetGroup.store(newGroup,   std::memory_order_relaxed); sl.linkGroup.store(newGroup, std::memory_order_relaxed); }
        if (newMaster >= 0) { sl.cmdSetMaster.store(newMaster, std::memory_order_relaxed); sl.isMaster.store(newMaster, std::memory_order_relaxed); }
        if (newAb     >= 0) { sl.cmdSetAb.store(newAb,         std::memory_order_relaxed); sl.abSlot.store(newAb,       std::memory_order_relaxed); }
        if (newDither >= 0) { sl.cmdSetDither.store(newDither, std::memory_order_relaxed); sl.ditherMode.store(newDither, std::memory_order_relaxed); }
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripBypass(int slotIdx, bool byp) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.bypassed.store(byp ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSetBypass.store(byp ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripMute(int slotIdx, bool muteOn) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.muted.store(muteOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSetMute.store(muteOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripSolo(int slotIdx, bool soloOn, bool exclusive = false) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        if (exclusive && soloOn)
        {
            for (int i = 0; i < kMaxSlots; ++i)
            {
                if (i == slotIdx) continue;
                auto& o = sharedPtr->slots[static_cast<size_t>(i)];
                if (o.occupied.load(std::memory_order_acquire) != 0u)
                {
                    o.soloed.store(0, std::memory_order_relaxed);
                    o.cmdSetSolo.store(0, std::memory_order_relaxed);
                }
            }
        }
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.soloed.store(soloOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSetSolo.store(soloOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
        refreshAnySoloFlag();
    }

    void clearAllSolosAndMutes() noexcept
    {
        for (int i = 0; i < kMaxSlots; ++i)
        {
            auto& sl = sharedPtr->slots[static_cast<size_t>(i)];
            if (sl.occupied.load(std::memory_order_acquire) == 0u) continue;
            sl.soloed.store(0, std::memory_order_relaxed);
            sl.muted.store(0, std::memory_order_relaxed);
            sl.cmdSetSolo.store(0, std::memory_order_relaxed);
            sl.cmdSetMute.store(0, std::memory_order_relaxed);
            sl.cmdSeq.fetch_add(1u, std::memory_order_release);
        }
        sharedPtr->anySoloActive.store(false, std::memory_order_release);
    }

    void sendStripAgc(int slotIdx, bool agcOn) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.autoGainOn.store(agcOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSetAgc.store(agcOn ? 1 : 0, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripInGain(int slotIdx, float inDb) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        const float clamped = juce::jlimit(-18.0f, 18.0f, inDb);
        sl.inGainDb.store(clamped, std::memory_order_relaxed);
        sl.cmdSetInGain.store(clamped, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripMacro(int slotIdx, float pct) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        const float clamped = juce::jlimit(0.0f, 100.0f, pct);
        sl.macroPct.store(clamped, std::memory_order_relaxed);
        sl.cmdSetMacro.store(clamped, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripOutTrim(int slotIdx, float trimDb) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        const float clamped = juce::jlimit(-24.0f, 12.0f, trimDb);
        sl.outTrimDb.store(clamped, std::memory_order_relaxed);
        sl.cmdSetOutTrim.store(clamped, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripPresetStep(int slotIdx, int delta) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots || delta == 0) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.cmdStepPreset.store(delta > 0 ? 1 : -1, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void sendStripSnapSync(int slotIdx) noexcept
    {
        if (slotIdx < 0 || slotIdx >= kMaxSlots) return;
        auto& sl = sharedPtr->slots[static_cast<size_t>(slotIdx)];
        sl.cmdSnapSync.store(1, std::memory_order_relaxed);
        sl.cmdSeq.fetch_add(1u, std::memory_order_release);
    }

    void refreshAnySoloFlag() noexcept
    {
        const int64_t now = juce::Time::currentTimeMillis();
        bool anyS = false;
        for (int i = 0; i < kMaxSlots; ++i)
        {
            const auto& sl = sharedPtr->slots[static_cast<size_t>(i)];
            if (sl.occupied.load(std::memory_order_acquire) == 0u) continue;
            if ((now - sl.lastBeatMs.load(std::memory_order_relaxed)) > 3500) continue;
            if (sl.soloed.load(std::memory_order_relaxed) != 0) { anyS = true; break; }
        }
        sharedPtr->anySoloActive.store(anyS, std::memory_order_release);
    }

    // Dual-Engine Studio Pro 8 Transport Actuation:
    //   1) Zero-config Windows HWND shortcut injection directly to `Studio Pro.exe` (works out of the box!)
    //   2) Enqueues MMC SysEx + Mackie Control Universal (MCU) MIDI messages emitted out of SuiteHub MIDI Out!
    bool dispatchDawCommand(DawCommand cmd) noexcept
    {
        sharedPtr->dawPendingCmd.store(static_cast<int32_t>(cmd), std::memory_order_relaxed);
        sharedPtr->dawCmdSeq.fetch_add(1u, std::memory_order_release);

       #if JUCE_WINDOWS
        struct EnumCtx { HWND best = nullptr; } ctx;
        EnumWindows([](HWND h, LPARAM lp) -> BOOL {
            if (!IsWindowVisible(h)) return TRUE;
            char title[256] {};
            if (GetWindowTextA(h, title, 255) <= 0) return TRUE;
            if ((std::strstr(title, "Studio Pro") != nullptr || std::strstr(title, "Studio One") != nullptr)
                && std::strstr(title, "SuiteHub") == nullptr)
            {
                reinterpret_cast<EnumCtx*>(lp)->best = h;
                return FALSE;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&ctx));

        if (ctx.best != nullptr)
        {
            const HWND targetWnd = ctx.best;
            const HWND prevFg    = GetForegroundWindow();
            std::thread([targetWnd, prevFg, cmd]() {
                if (!IsWindow(targetWnd)) return;
                const bool needFocusHop = (prevFg != targetWnd);
                if (needFocusHop)
                {
                    SetForegroundWindow(targetWnd);
                    Sleep(15);
                }

                auto tapKey = [](WORD vk, bool ctrl = false) {
                    INPUT in[4] {};
                    int cnt = 0;
                    if (ctrl) { in[cnt].type = INPUT_KEYBOARD; in[cnt].ki.wVk = VK_CONTROL; ++cnt; }
                    in[cnt].type = INPUT_KEYBOARD; in[cnt].ki.wVk = vk; ++cnt;
                    in[cnt].type = INPUT_KEYBOARD; in[cnt].ki.wVk = vk; in[cnt].ki.dwFlags = KEYEVENTF_KEYUP; ++cnt;
                    if (ctrl) { in[cnt].type = INPUT_KEYBOARD; in[cnt].ki.wVk = VK_CONTROL; in[cnt].ki.dwFlags = KEYEVENTF_KEYUP; ++cnt; }
                    SendInput(static_cast<UINT>(cnt), in, sizeof(INPUT));
                };

                switch (cmd)
                {
                    case DawCommand::PlayStop:     tapKey(VK_SPACE);     break;
                    case DawCommand::Record:       tapKey(VK_MULTIPLY);  break;
                    case DawCommand::ReturnToZero: tapKey(VK_OEM_COMMA); break;
                    case DawCommand::ToggleLoop:   tapKey(VK_DIVIDE);    break;
                    case DawCommand::ToggleMixer:  tapKey(VK_F3);        break;
                    case DawCommand::SaveSong:     tapKey('S', true);    break;
                    default: break;
                }

                if (needFocusHop && prevFg != nullptr && IsWindow(prevFg))
                {
                    Sleep(15);
                    SetForegroundWindow(prevFg);
                }
            }).detach();
            return true;
        }
       #endif
        return false;
    }

    static void emitDawMidiMessages(DawCommand cmd, bool currentlyPlaying, juce::MidiBuffer& midiOut) noexcept
    {
        auto sendMmc = [&](uint8_t mmcCode) {
            const uint8_t sysex[6] = { 0xF0, 0x7F, 0x7F, 0x06, mmcCode, 0xF7 };
            midiOut.addEvent(juce::MidiMessage::createSysExMessage(sysex, 6), 0);
        };
        auto sendMcuNote = [&](int noteNum) {
            midiOut.addEvent(juce::MidiMessage::noteOn(1, noteNum, static_cast<uint8_t>(127)), 0);
            midiOut.addEvent(juce::MidiMessage::noteOff(1, noteNum), 1);
        };

        switch (cmd)
        {
            case DawCommand::PlayStop:
                sendMmc(currentlyPlaying ? 0x01 : 0x02);
                sendMcuNote(currentlyPlaying ? 93 : 94);
                break;
            case DawCommand::Record:
                sendMmc(0x06);
                sendMcuNote(95);
                break;
            case DawCommand::ReturnToZero:
            {
                const uint8_t locZero[13] = { 0xF0, 0x7F, 0x7F, 0x06, 0x44, 0x06, 0x01, 0, 0, 0, 0, 0, 0xF7 };
                midiOut.addEvent(juce::MidiMessage::createSysExMessage(locZero, 13), 0);
                sendMcuNote(91);
                break;
            }
            case DawCommand::ToggleLoop:
                sendMcuNote(86);
                break;
            default:
                break;
        }
    }

    CrossUnmaskState readCrossUnmaskState(int excludeSlot = -1) const noexcept
    {
        CrossUnmaskState st;
        st.anySoloed = sharedPtr->anySoloActive.load(std::memory_order_relaxed);
        const int64_t now = juce::Time::currentTimeMillis();
        for (int i = 0; i < kMaxSlots; ++i)
        {
            if (i == excludeSlot) continue;
            const auto& sl = sharedPtr->slots[static_cast<size_t>(i)];
            if (sl.occupied.load(std::memory_order_acquire) == 0u) continue;
            if ((now - sl.lastBeatMs.load(std::memory_order_relaxed)) > 3000) continue;

            const auto prod = static_cast<ProductId>(sl.productId.load(std::memory_order_relaxed));
            if (prod == ProductId::SuiteHub) continue;
            ++st.activeNodes;

            if (sl.muted.load(std::memory_order_relaxed) != 0 || sl.bypassed.load(std::memory_order_relaxed) != 0)
                continue;
            if (st.anySoloed && sl.soloed.load(std::memory_order_relaxed) == 0)
                continue;

            const float e  = sl.envLin.load(std::memory_order_relaxed);
            const float hz = sl.focusHz.load(std::memory_order_relaxed);
            const int role = sl.roleTag.load(std::memory_order_relaxed);

            if (prod == ProductId::MaxDrum)
            {
                if (role == 1 && e >= st.kickEnvLin) { st.kickEnvLin = e; st.kickF0Hz = juce::jlimit(32.0f, 120.0f, hz); }
                else if (role == 2 && e >= st.snareEnvLin) { st.snareEnvLin = e; }
            }
            else if (prod == ProductId::VoxMax)
            {
                const bool isMst = (sl.isMaster.load(std::memory_order_relaxed) != 0);
                const float weighted = isMst ? (e * 1.15f) : e;
                if (weighted >= st.voxEnvLin)
                {
                    st.voxEnvLin  = std::min(2.0f, e);
                    st.voxFocusHz = juce::jlimit(500.0f, 3600.0f, hz);
                }
            }
        }
        return st;
    }

private:
    SharedMemoryBlock  localFallback;
    void*              mapHandle = nullptr;
    bool               attachedToExisting = false;
    SharedMemoryBlock* sharedPtr = nullptr;

    static void initBlockAtomics(SharedMemoryBlock* blk) noexcept
    {
        blk->matrixRev.store(1u, std::memory_order_relaxed);
        blk->kickToBassOn.store(true, std::memory_order_relaxed);
        blk->kickToBassDepthDb.store(6.0f, std::memory_order_relaxed);
        blk->voxToGuitarOn.store(true, std::memory_order_relaxed);
        blk->voxToGuitarDepthDb.store(5.0f, std::memory_order_relaxed);
        blk->kickToDrumBusOn.store(true, std::memory_order_relaxed);
        blk->kickToDrumBusDb.store(5.0f, std::memory_order_relaxed);
        blk->globalCmdSeq.store(0u, std::memory_order_relaxed);
        blk->globalAbState.store(0, std::memory_order_relaxed);
        blk->globalDitherMode.store(-1, std::memory_order_relaxed);
        blk->globalBypassAll.store(false, std::memory_order_relaxed);
        blk->anySoloActive.store(false, std::memory_order_relaxed);
        blk->demoModeActive.store(false, std::memory_order_relaxed);
        blk->hostBpm.store(120.0f, std::memory_order_relaxed);
        blk->hostBar.store(1, std::memory_order_relaxed);
        blk->hostBeat.store(1, std::memory_order_relaxed);
        blk->hostTimeSec.store(0.0f, std::memory_order_relaxed);
        blk->hostIsPlaying.store(false, std::memory_order_relaxed);
        blk->hostIsRecording.store(false, std::memory_order_relaxed);
        blk->hostIsLooping.store(false, std::memory_order_relaxed);
        blk->hostLastBeatMs.store(0, std::memory_order_relaxed);
        blk->dawCmdSeq.store(0u, std::memory_order_relaxed);
        blk->dawPendingCmd.store(0, std::memory_order_relaxed);

        for (auto& sl : blk->slots)
        {
            sl.occupied.store(0u, std::memory_order_relaxed);
            sl.envLin.store(0.0f, std::memory_order_relaxed);
            sl.lastBeatMs.store(0, std::memory_order_relaxed);
            sl.cmdSetGroup.store(-1, std::memory_order_relaxed);
            sl.cmdSetMaster.store(-1, std::memory_order_relaxed);
            sl.cmdSetAb.store(-1, std::memory_order_relaxed);
            sl.cmdSetDither.store(-1, std::memory_order_relaxed);
            sl.cmdSetBypass.store(-1, std::memory_order_relaxed);
            sl.cmdSetMute.store(-1, std::memory_order_relaxed);
            sl.cmdSetSolo.store(-1, std::memory_order_relaxed);
            sl.cmdSetAgc.store(-1, std::memory_order_relaxed);
            sl.cmdStepPreset.store(0, std::memory_order_relaxed);
            sl.cmdSnapSync.store(0, std::memory_order_relaxed);
            sl.cmdSetInGain.store(kNoFloatCmd, std::memory_order_relaxed);
            sl.cmdSetMacro.store(kNoFloatCmd, std::memory_order_relaxed);
            sl.cmdSetOutTrim.store(kNoFloatCmd, std::memory_order_relaxed);
            sl.labelSeq.store(0u, std::memory_order_relaxed);
            std::memset(sl.trackLabel, 0, sizeof(sl.trackLabel));
            std::memset(sl.presetName, 0, sizeof(sl.presetName));
        }
        blk->magic.store(kMagic, std::memory_order_release);
    }

    static SharedMemoryBlock* openOrCreateShared(SharedMemoryBlock& fallback, void*& outHandle, bool& outExisted) noexcept
    {
        outHandle  = nullptr;
        outExisted = false;
       #if JUCE_WINDOWS
        HANDLE hMap = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                         static_cast<DWORD>(sizeof(SharedMemoryBlock)),
                                         "Local\\PRigneyAudio_SuiteHub_v4");
        if (hMap != nullptr)
        {
            const bool firstCreator = (GetLastError() != ERROR_ALREADY_EXISTS);
            void* view = MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedMemoryBlock));
            if (view != nullptr)
            {
                outHandle = hMap;
                auto* blk = static_cast<SharedMemoryBlock*>(view);
                if (firstCreator || blk->magic.load(std::memory_order_acquire) != kMagic)
                    initBlockAtomics(blk);
                else
                    outExisted = true;
                return blk;
            }
            CloseHandle(hMap);
        }
       #endif
        initBlockAtomics(&fallback);
        return &fallback;
    }

    SuiteSharedBus() noexcept : sharedPtr(openOrCreateShared(localFallback, mapHandle, attachedToExisting)) {}

    ~SuiteSharedBus() noexcept
    {
       #if JUCE_WINDOWS
        if (sharedPtr != nullptr && sharedPtr != &localFallback)
            UnmapViewOfFile(sharedPtr);
        if (mapHandle != nullptr)
            CloseHandle(static_cast<HANDLE>(mapHandle));
       #endif
    }
};
} // namespace PRigneyAudio::SuiteHub
