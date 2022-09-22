/*
  ==============================================================================

    CustomSlider.h
    Created: 22 Sep 2022 5:42:47pm
    Author:  Matthew Miller

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class CustomSlider  : public juce::Slider
{
public:
    CustomSlider();
    ~CustomSlider() override;
    
    juce::String getTextFromValue(double value) override;
    
private:

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomSlider)

};
