/*
  ==============================================================================

    PluginEditor.h/.cpp contains the code for the GUI of the plugin, including
    the sliders, labels, and background image.
 
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
RobbieGatesCw3AudioProcessorEditor::RobbieGatesCw3AudioProcessorEditor (RobbieGatesCw3AudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (600, 400); // size of GUI window
    
    // Set properties of title and labels
    
    dryWetLabel.setText("Dry/Wet", dontSendNotification);                // Set text
    dryWetLabel.setFont(Font (15.0f, Font::bold));                       // Set font
    dryWetLabel.setColour (Label::textColourId, Colours::white);         // Set colour
    dryWetLabel.setJustificationType(Justification::centred);            // Set justification
    dryWetLabel.attachToComponent(&dryWetSlider, false);                 // Attach to slider
    addAndMakeVisible (dryWetLabel);                                     // Add to GUI
    
    delayTime1Label.setText("Delay Time 1", dontSendNotification);
    delayTime1Label.setFont(Font (15.0f, Font::bold));
    delayTime1Label.setColour (Label::textColourId, Colours::white);
    delayTime1Label.setJustificationType(Justification::centred);
    delayTime1Label.attachToComponent(&delayTime1Slider, false);
    addAndMakeVisible (delayTime1Label);
    
    delayTime2Label.setText("Delay Time 2", dontSendNotification);
    delayTime2Label.setFont(Font (15.0f, Font::bold));
    delayTime2Label.setColour (Label::textColourId, Colours::white);
    delayTime2Label.setJustificationType(Justification::centred);
    delayTime2Label.attachToComponent(&delayTime2Slider, false);
    addAndMakeVisible (delayTime2Label);
    
    feedbackLevelLabel.setText("Feedback Level", dontSendNotification);
    feedbackLevelLabel.setFont(Font (15.0f, Font::bold));
    feedbackLevelLabel.setColour (Label::textColourId, Colours::white);
    feedbackLevelLabel.setJustificationType(Justification::centred);
    feedbackLevelLabel.attachToComponent(&feedbackLevelSlider, false);
    addAndMakeVisible (feedbackLevelLabel);
    
    delayMixLabel.setText("Delay Mix", dontSendNotification);
    delayMixLabel.setFont(Font (15.0f, Font::bold));
    delayMixLabel.setColour (Label::textColourId, Colours::white);
    delayMixLabel.setJustificationType(Justification::centred);
    delayMixLabel.attachToComponent(&delayMixSlider, false);
    addAndMakeVisible (delayMixLabel);
    
    // Set properties of controls
    
    dryWetSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);                              // Set slider style
    dryWetSlider.setTextBoxStyle (Slider::TextBoxBelow, false, 50, 20);                                // Set text box style
    dryWetSlider.setColour(Slider::textBoxTextColourId, Colours::white);                               // Set text box to black
    dryWetSlider.setTextValueSuffix("%");                                                              // Add units
    addAndMakeVisible(dryWetSlider);                                                                   // Add to GUI
    dryWetAttachment.reset (new SliderAttachment (processor.getParameters(), "dryWet", dryWetSlider)); // Attach to parameter
    
    delayTime1Slider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    delayTime1Slider.setTextBoxStyle (Slider::TextBoxBelow, false, 50, 20);
    delayTime1Slider.setColour(Slider::textBoxTextColourId, Colours::white);
    delayTime1Slider.setTextValueSuffix("s");
    addAndMakeVisible(delayTime1Slider);
    delayTime1Attachment.reset (new SliderAttachment (processor.getParameters(), "delayTime1", delayTime1Slider));

    delayTime2Slider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    delayTime2Slider.setTextBoxStyle (Slider::TextBoxBelow, false, 50, 20);
    delayTime2Slider.setColour(Slider::textBoxTextColourId, Colours::white);
    delayTime2Slider.setTextValueSuffix("s");
    addAndMakeVisible(delayTime2Slider);
    delayTime2Attachment.reset (new SliderAttachment (processor.getParameters(), "delayTime2", delayTime2Slider));

    feedbackLevelSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    feedbackLevelSlider.setTextBoxStyle (Slider::TextBoxBelow, false, 50, 20);
    feedbackLevelSlider.setColour(Slider::textBoxTextColourId, Colours::white);
    feedbackLevelSlider.setTextValueSuffix("%");
    addAndMakeVisible(feedbackLevelSlider);
    feedbackLevelAttachment.reset (new SliderAttachment (processor.getParameters(), "feedbackLevel", feedbackLevelSlider));

    delayMixSlider.setSliderStyle(Slider::SliderStyle::LinearHorizontal);
    addAndMakeVisible(delayMixSlider);
    delayMixSlider.setTextBoxStyle(Slider::TextEntryBoxPosition::NoTextBox, true, 0, 0);
    delayMixAttachment.reset (new SliderAttachment (processor.getParameters(), "delayMix", delayMixSlider));

    // Get background image from memory
    
    backgroundImage = ImageCache::getFromMemory (BinaryData::Background_png, BinaryData::Background_pngSize);
}

RobbieGatesCw3AudioProcessorEditor::~RobbieGatesCw3AudioProcessorEditor()
{
}

//==============================================================================
void RobbieGatesCw3AudioProcessorEditor::paint (Graphics& g)
{
    // Add background image to GUI
    
    if (backgroundImage.isValid())
        g.drawImageAt (backgroundImage, 0, 0);
}

void RobbieGatesCw3AudioProcessorEditor::resized()
{
    // Set positions and size of knobs and labels
    
    knobSize = 100;
    
    dryWetSlider.setBounds((getWidth()/4) - (knobSize/2), (getHeight()/3) - (knobSize/2), knobSize, knobSize);
    
    feedbackLevelSlider.setBounds((getWidth()/4*3) - (knobSize/2), (getHeight()/3) - (knobSize/2), knobSize, knobSize);
    
    delayTime1Slider.setBounds((getWidth()/4) - (knobSize/2), (getHeight()/3*2), knobSize, knobSize);
    
    delayTime2Slider.setBounds((getWidth()/4*3) - (knobSize/2), (getHeight()/3*2), knobSize, knobSize);
    
    delayMixSlider.setBounds((getWidth()/2) - (150/2), (getHeight()/3*2), 150, 100);
}

