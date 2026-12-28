/*
  ==============================================================================

    PluginEditor.h/.cpp contains the code for the GUI of the plugin, including
    the sliders, labels, and background image.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class RobbieGatesCw3AudioProcessorEditor  : public AudioProcessorEditor
                                            
{
public:
    RobbieGatesCw3AudioProcessorEditor (RobbieGatesCw3AudioProcessor&);
    ~RobbieGatesCw3AudioProcessorEditor();

    //==============================================================================
    void paint (Graphics&) override;
    void resized() override;
    
    typedef AudioProcessorValueTreeState::SliderAttachment SliderAttachment;
    
private:
    
    // Slider objects for GUI
    
    Slider dryWetSlider;
    Slider delayTime1Slider;
    Slider delayTime2Slider;
    Slider feedbackLevelSlider;
    Slider delayMixSlider;
    
    // Text objects for GUI
    
    Label dryWetLabel;
    Label delayTime1Label;
    Label delayTime2Label;
    Label feedbackLevelLabel;
    Label delayMixLabel;
    
    Image backgroundImage;
    
    // Attachement objects for sliders/parameters
    
    std::unique_ptr<SliderAttachment> dryWetAttachment;
    std::unique_ptr<SliderAttachment> delayTime1Attachment;
    std::unique_ptr<SliderAttachment> delayTime2Attachment;
    std::unique_ptr<SliderAttachment> feedbackLevelAttachment;
    std::unique_ptr<SliderAttachment> delayMixAttachment;
    
    int knobSize {100}; // the size of the knobs
    
    RobbieGatesCw3AudioProcessor& processor; // Reference to Processor
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RobbieGatesCw3AudioProcessorEditor)
};
