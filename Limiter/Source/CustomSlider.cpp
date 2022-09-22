/*
  ==============================================================================

    CustomSlider.cpp
    Created: 22 Sep 2022 5:42:47pm
    Author:  Matthew Miller

  ==============================================================================
*/

#include <JuceHeader.h>
#include "CustomSlider.h"

//==============================================================================
CustomSlider::CustomSlider()
{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.

}

CustomSlider::~CustomSlider()
{
}

juce::String CustomSlider::getTextFromValue(double value) {
    value = round( value * 100.0 ) / 100.0;
    return juce::String(value);
}
