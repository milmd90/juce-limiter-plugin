/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    GainSlider.setSliderStyle (juce::Slider::SliderStyle::LinearVertical);
    GainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    GainSlider.setRange (-60.0f, 0.0f, 0.01);
    GainSlider.setValue(-0.1f);
    GainSlider.addListener(this);
    addAndMakeVisible(GainSlider);
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
}

void AudioPluginAudioProcessorEditor::resized()
{
    
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    GainSlider.setBounds (getWidth() / 2 - 50, getHeight() / 2 - 50, 100, 150);
}

void AudioPluginAudioProcessorEditor::sliderValueChanged(juce::Slider *slider)
{
    if (slider == &GainSlider) {
        audioProcessor.gain = GainSlider.getValue();
    }
}
