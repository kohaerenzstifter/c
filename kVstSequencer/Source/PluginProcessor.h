/* Copyright 2017 Martin Knappe (martin.knappe at gmail dot com) */

#ifndef PLUGINPROCESSOR_H_INCLUDED
#define PLUGINPROCESSOR_H_INCLUDED

#include <JuceHeader.h>

#include "kVstSequencer.h"

//==============================================================================
/**
*/
class KVstSequencerAudioProcessor  : public AudioProcessor
{
public:
    float noteOnVel;
    //==============================================================================
    KVstSequencerAudioProcessor();
    ~KVstSequencerAudioProcessor();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (AudioSampleBuffer&, MidiBuffer&) override;

    //==============================================================================
    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const String getProgramName (int index) override;
    void changeProgramName (int index, const String& newName) override;

    //==============================================================================
    void getStateInformation (MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    kVstState_t *getSequencerState() { return &sequencerState; }

private:
    kVstState_t sequencerState;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KVstSequencerAudioProcessor)
};

class KSequencerStateScope
{
public:
    explicit KSequencerStateScope(kVstState_t *state) noexcept
      : previous(kVstActiveState)
    {
        kVstActiveState = state;
    }

    ~KSequencerStateScope() noexcept
    {
        kVstActiveState = previous;
    }

    KSequencerStateScope(const KSequencerStateScope&) = delete;
    KSequencerStateScope& operator=(const KSequencerStateScope&) = delete;

private:
    kVstState_t *previous;
};

#endif  // PLUGINPROCESSOR_H_INCLUDED
