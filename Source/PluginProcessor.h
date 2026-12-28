/*
  ==============================================================================

    PluginProcessor.h/.cpp contain the audio processing code for the plugin.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Delay.h"

//==============================================================================
/**
*/
class RobbieGatesCw3AudioProcessor  : public AudioProcessor
{
public:
    //==============================================================================
    RobbieGatesCw3AudioProcessor();
    ~RobbieGatesCw3AudioProcessor();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (AudioBuffer<float>&, MidiBuffer&) override;

    //==============================================================================
    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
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

    //==============================================================================
   
    // Function to access the parameter tree from the editor
    
    AudioProcessorValueTreeState& getParameters() { return parameters; }
    
    // Pointers to paramter tree parameters;
    
    std::atomic<float>*  dryWetParameter = nullptr;
    std::atomic<float>*  delayTime1Parameter = nullptr;
    std::atomic<float>*  delayTime2Parameter = nullptr;
    std::atomic<float>*  feedbackLevelParameter = nullptr;
    std::atomic<float>*  delayMixParameter = nullptr;

private:
    
    RobbieGatesCw3Delay delayProcessor;  // Object of class RobbieGatesCw3Delay (see Delay.h file)
    
    int sampleRateLocal {44100};         // Sample rate
    
    int delayReadPosition1 {0}, delayReadPosition2 {0};      // Delay line read positions
    
    LinearSmoothedValue<float> delayTimeSmoothed1, delayTimeSmoothed2, dryWetSmoothed, delayMixSmoothed;  // Smoothed values
    
    float a1 {0.0}, a2 {0.0}, a3 {0.0};                      // Points of plugin delay architecture
    
    AudioProcessorValueTreeState parameters;         // Parameter tree of type AudioProcessorValueTreeState
    
    dsp::FIR::Filter<float> Philter1;                // FIR Filters using dsp module
    dsp::FIR::Filter<float> Philter2;
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RobbieGatesCw3AudioProcessor)
};
