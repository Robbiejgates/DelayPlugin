/*
  ==============================================================================

    Delay.cpp
    Created: 4 May 2020 5:40:43pm
    Author:  Robbie Gates

  ==============================================================================
*/

#include "Delay.h"

RobbieGatesCw3Delay::RobbieGatesCw3Delay()
{
}

void RobbieGatesCw3Delay::initialiseDelayLine (float maxDelayTime, int sampleRate)
{
    delayLineLength = sampleRate * maxDelayTime;
    
    delayLine.setSize(1, delayLineLength);
    delayLine.clear();
    
    delayWritePosition = 0;
    
    delayData = delayLine.getWritePointer(0);
}

int RobbieGatesCw3Delay::getReadPosition (float delayTime, int sampleRate)
{
    
    int readPosition = (int)(delayWritePosition - (delayTime * sampleRate) + delayLineLength) % delayLineLength;
    
    return readPosition;
}

void RobbieGatesCw3Delay::writeToDelayLine (float value)
{
    delayData[delayWritePosition] = value;
}

float RobbieGatesCw3Delay::readFromDelayLine (int index)
{
    return delayData[index];
}

void RobbieGatesCw3Delay::incrementWritePosition ()
{
    if (++delayWritePosition > delayLineLength)
        delayWritePosition = 0;
}

void RobbieGatesCw3Delay::setWritePosition (int writePosition)
{
    delayWritePosition = writePosition;
}





