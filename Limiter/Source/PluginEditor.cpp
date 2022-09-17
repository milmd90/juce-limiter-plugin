/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
LimiterAudioProcessorEditor::LimiterAudioProcessorEditor (LimiterAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    CeilingSlider.setSliderStyle (juce::Slider::SliderStyle::LinearVertical);
    CeilingSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    CeilingSlider.setRange (-60.0f, 0.0f, 0.01);
    CeilingSlider.setValue(-0.1f);
    CeilingSlider.addListener(this);
    addAndMakeVisible(CeilingSlider);
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
}

LimiterAudioProcessorEditor::~LimiterAudioProcessorEditor()
{
}

//==============================================================================
void LimiterAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
}

void LimiterAudioProcessorEditor::resized()
{
    
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    CeilingSlider.setBounds (getWidth() / 2 - 50, getHeight() / 2 - 50, 100, 150);
}

void LimiterAudioProcessorEditor::sliderValueChanged(juce::Slider *slider)
{
    if (slider == &CeilingSlider) {
        audioProcessor.ceiling = CeilingSlider.getValue();
    }
}
