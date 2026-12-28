/*
  ==============================================================================

    PluginProcessor.h/.cpp contain the audio processing code for the plugin.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Delay.h"

//==============================================================================
RobbieGatesCw3AudioProcessor::RobbieGatesCw3AudioProcessor()
        :

    // Create parameters

          parameters (*this, nullptr, Identifier ("DelayPlugunParameters"),
                     {
                         std::make_unique<AudioParameterFloat> ("dryWet", "Dry/Wet", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 50.0f),
                         std::make_unique<AudioParameterFloat> ("delayTime1", "Delay Time 1", NormalisableRange<float> (0.0f, 5.0f, 0.01f, 0.5f, false), 0.33f),
                         std::make_unique<AudioParameterFloat> ("delayTime2", "Delay Time 2", NormalisableRange<float> (0.0f, 5.0f, 0.01f, 0.5f, false), 1.0f),
                         std::make_unique<AudioParameterFloat> ("feedbackLevel", "Feedback Level", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 50.0f),
                         std::make_unique<AudioParameterFloat> ("delayMix", "Delay Mix", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 50.0f),
                     }),

            Philter1 (dsp::FilterDesign<float>::designFIRLowpassWindowMethod(2000.0f, 44100, 21, dsp::WindowingFunction<float>::blackman)),

            Philter2 (dsp::FilterDesign<float>::designFIRLowpassWindowMethod(2000.0f, 44100, 21, dsp::WindowingFunction<float>::blackman))


#ifndef JucePlugin_PreferredChannelConfigurations
            AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                        .withInput  ("Input",  AudioChannelSet::mono(), true)
#endif
                        .withOutput ("Output", AudioChannelSet::mono(), true)
#endif
                        )
#endif

{
    // Assign pointers to parameter values
    
    dryWetParameter = parameters.getRawParameterValue("dryWet");
    delayTime1Parameter = parameters.getRawParameterValue("delayTime1");
    delayTime2Parameter = parameters.getRawParameterValue("delayTime2");
    feedbackLevelParameter = parameters.getRawParameterValue("feedbackLevel");
    delayMixParameter = parameters.getRawParameterValue("delayMix");
    
    // Set initial value for the smoothed variables
    
    delayTimeSmoothed1.setTargetValue(*delayTime1Parameter);
    delayTimeSmoothed2.setTargetValue(*delayTime2Parameter);
    
    dryWetSmoothed.setTargetValue(*dryWetParameter);
    
    delayMixSmoothed.setTargetValue(*delayMixParameter);
}

RobbieGatesCw3AudioProcessor::~RobbieGatesCw3AudioProcessor()
{
}

//==============================================================================
const String RobbieGatesCw3AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool RobbieGatesCw3AudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool RobbieGatesCw3AudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool RobbieGatesCw3AudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double RobbieGatesCw3AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int RobbieGatesCw3AudioProcessor::getNumPrograms()
{
    return 1;
}

int RobbieGatesCw3AudioProcessor::getCurrentProgram()
{
    return 0;
}

void RobbieGatesCw3AudioProcessor::setCurrentProgram (int index)
{
}

const String RobbieGatesCw3AudioProcessor::getProgramName (int index)
{
    return {};
}

void RobbieGatesCw3AudioProcessor::changeProgramName (int index, const String& newName)
{
}

//==============================================================================
void RobbieGatesCw3AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sampleRateLocal = sampleRate;
    
    // Initialise the delay line
    
    delayProcessor.initialiseDelayLine(5.0f, sampleRate);
    
    // Set delay line read positions based on the parameter settings
    
    delayReadPosition1 = delayProcessor.getReadPosition(*delayTime1Parameter, sampleRate);
    delayReadPosition2 = delayProcessor.getReadPosition(*delayTime2Parameter, sampleRate);
    
    // Set up dsp module for FIR filters
    
    dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = 1;
    
    Philter1.prepare(spec);
    Philter1.reset();
    
    Philter2.prepare(spec);
    Philter2.reset();
    
    // Set ramp length for smoothed parameter values
    
    delayTimeSmoothed1.reset(sampleRate, 0.5);
    delayTimeSmoothed2.reset(sampleRate, 0.5);
    
    dryWetSmoothed.reset(sampleRate, 0.05);
    
    delayMixSmoothed.reset(sampleRate, 0.05);
}

void RobbieGatesCw3AudioProcessor::releaseResources()
{
    
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool RobbieGatesCw3AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    ignoreUnused (layouts);
    return true;
  #else
    
    // This checks if the bus layout is supported
    
    if (layouts.getMainOutputChannelSet() != AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
    
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void RobbieGatesCw3AudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
    ScopedNoDenormals noDenormals;
    
    // Create variable for number of samples in the buffer
    
    int numSamples = buffer.getNumSamples();
    
    // Assign pointer to data in the audio buffer
    
    float* channelData = buffer.getWritePointer(0);
    
    // Process samples!
    
    for (int i = 0; i < numSamples; ++i){
        
        // Calculate values for positions in the architecture a1, a2 and a3:
        //
        // a1: The end of the first delay tap, post filter and gain
        // a2: The end of the second delay tap, post filter and gain
        // a3: The summation of a1 and a2
        //
        // A local version of the smoothed value is created, so the
        // getNextValue method is only required once.
        
        float delayMixSmoothedLocal = delayMixSmoothed.getNextValue();
        
        a1 = (1 - delayMixSmoothedLocal * 0.01) * Philter1.processSample(delayProcessor.readFromDelayLine(delayReadPosition1));
        
        a2 = delayMixSmoothedLocal * 0.01 * Philter2.processSample(delayProcessor.readFromDelayLine(delayReadPosition2));
        
        a3 = a2 + a1;
        
        // Write the current sample + feedback to the delay line
        
        delayProcessor.writeToDelayLine (channelData[i] + *feedbackLevelParameter * 0.01 * a3);
        
        // Calculate the output based on dry/wet value
        
        float dryWetSmoothedLocal = dryWetSmoothed.getNextValue();
        
        channelData[i] = (dryWetSmoothedLocal * 0.01 * a3) + ((1 - dryWetSmoothedLocal * 0.01) * channelData[i]);
        
        // Calculate new read positions and increment the write pointer
        
        float delayTimeSmoothed1Local = delayTimeSmoothed1.getNextValue();
        float delayTimeSmoothed2Local = delayTimeSmoothed2.getNextValue();
        
        delayReadPosition1 = delayProcessor.getReadPosition(delayTimeSmoothed1Local, sampleRateLocal);
        delayReadPosition2 = delayProcessor.getReadPosition(delayTimeSmoothed2Local, sampleRateLocal);
        
        delayProcessor.incrementWritePosition();

        // ensure the target smoothed values match their repsective parameters
        
        if (delayTimeSmoothed1Local != *delayTime1Parameter)
            delayTimeSmoothed1.setTargetValue(*delayTime1Parameter);
        
        if (delayTimeSmoothed2Local != *delayTime2Parameter)
            delayTimeSmoothed2.setTargetValue(*delayTime2Parameter);
        
        if (dryWetSmoothedLocal != *dryWetParameter)
            dryWetSmoothed.setTargetValue(*dryWetParameter);
        
        if (delayMixSmoothedLocal != *delayMixParameter)
            delayMixSmoothed.setTargetValue(*delayMixParameter);
    }

}

//==============================================================================
bool RobbieGatesCw3AudioProcessor::hasEditor() const
{
    return true;
}

AudioProcessorEditor* RobbieGatesCw3AudioProcessor::createEditor()
{
    return new RobbieGatesCw3AudioProcessorEditor (*this);
}

//==============================================================================

// These two methods make it possible to store and retrieve the parameter information in xml format

void RobbieGatesCw3AudioProcessor::getStateInformation (MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void RobbieGatesCw3AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (parameters.state.getType()))
            parameters.replaceState (ValueTree::fromXml (*xmlState));}

//==============================================================================
// This creates new instances of the plugin

AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RobbieGatesCw3AudioProcessor();
}



