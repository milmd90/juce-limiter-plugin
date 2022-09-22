/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "CustomSlider.h"

//==============================================================================
/**
*/
class LimiterAudioProcessorEditor  : public juce::AudioProcessorEditor,
public juce::Slider::Listener
{
public:
    LimiterAudioProcessorEditor (LimiterAudioProcessor&);
    ~LimiterAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    void sliderValueChanged(juce::Slider* slider) override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    LimiterAudioProcessor& audioProcessor;
    
    juce::Label InputLabelL;
    juce::Slider InputSliderL;
    juce::Label InputLabelR;
    juce::Slider InputSliderR;
    juce::Label ThresholdLabel;
    juce::Slider ThresholdSlider;
    juce::Label CeilingLabel;
    juce::Slider CeilingSlider;
    juce::Label ReleaseLabel;
    CustomSlider ReleaseSlider;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LimiterAudioProcessorEditor)
};
