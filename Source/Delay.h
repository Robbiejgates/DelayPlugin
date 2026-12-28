/*
  ==============================================================================

    Delay.h
    Created: 4 May 2020 5:40:43pm
    Author:  Robbie Gates
 
    This class is for initialising, writing to, and reading from a 1 channel
    delay line of type AudioBuffer. It needs to be given a read position
    value, however this can be calculated using the getReadPosition method based
    on the desired delay time and the sample rate.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class RobbieGatesCw3Delay
{
public:
    
    RobbieGatesCw3Delay();

//==============================================================================
//    Initialises the delay line and write pointer. This must be called before
//    anything else!
//
//    maxDelayTime: The maximum delay time required in seconds
//    sampleRate:   The audio sample rate
//
//    Returns void
    
    void initialiseDelayLine (float maxDelayTime, int sampleRate);

//==============================================================================
//    Calculates the read position based on a given delay time and sample rate. Wraps
//    the read pointer around the delay line length given in the initialiser.
//
//    delayTime: The desired delay time
//    sampleRate: The sample rate
//
//    Returns the read poisition (int)
    
    int getReadPosition (float delayTime, int sampleRate);
 
//==============================================================================
//    Writes a value to the delay line based on the current write position.
//
//    value: The value to write to the delay line
//
//    Returns void.
    
    void writeToDelayLine (float value);
    
//==============================================================================
//    Reads a value from the delay line based on a given read position.
//
//    index: The position to read from the delay line
//
//    Returns the value at that position (float)
    
    float readFromDelayLine (int index);

//==============================================================================
//    Increments the write position by 1.
//
//    Returns void
    
    void incrementWritePosition ();
    
//==============================================================================
//    Sets the write position to the value given. This method is not used in this
//    implementation but I thought it would make sense to include it anyway. This
//    function does NOT wrap around, so care must be taken not to set a write
//    position higher than the size of the delay line.
//
//    writePosition: The new delay line write position
//
//    Returns void

    void setWritePosition (int writePosition);

//==============================================================================

private:
    
    AudioBuffer<float> delayLine;  // The delay line of type AudioBuffer
    
    float* delayData;              // Pointer to contents of delay line

    int delayLineLength {1};       // Delay Line Length
    int delayWritePosition {0};    // Delay line write position

};
