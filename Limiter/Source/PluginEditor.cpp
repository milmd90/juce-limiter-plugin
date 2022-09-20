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
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
    
    InputLabel.setText ("Input", juce::dontSendNotification);
    InputLabel.attachToComponent (&InputSliderL, false);
    InputLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(InputLabel);
    
    InputSliderL.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    InputSliderL.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    InputSliderL.setRange(-20.0f, 0.0f, 0.01);
    InputSliderL.setValue(-0.0f);
    InputSliderL.addListener(this);
    addAndMakeVisible(InputSliderL);
    
    InputSliderR.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    InputSliderR.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    InputSliderR.setRange(-20.0f, 0.0f, 0.01);
    InputSliderR.setValue(-0.0f);
    InputSliderR.addListener(this);
    addAndMakeVisible(InputSliderR);
    
    ThresholdLabel.setText ("Threshold", juce::dontSendNotification);
    ThresholdLabel.attachToComponent (&ThresholdSlider, false);
    ThresholdLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(ThresholdLabel);
    
    ThresholdSlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    ThresholdSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    ThresholdSlider.setRange(-30.0f, 0.0f, 0.01);
    ThresholdSlider.setValue(-0.0f);
    ThresholdSlider.addListener(this);
    addAndMakeVisible(ThresholdSlider);
    
    CeilingLabel.setText ("Ceiling", juce::dontSendNotification);
    CeilingLabel.attachToComponent (&CeilingSlider, false);
    CeilingLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(CeilingLabel);
    
    CeilingSlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    CeilingSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    CeilingSlider.setRange(-30.0f, 0.0f, 0.01);
    CeilingSlider.setValue(-0.0f);
    CeilingSlider.addListener(this);
    addAndMakeVisible(CeilingSlider);
    
    ReleaseLabel.setText ("Release", juce::dontSendNotification);
    ReleaseLabel.attachToComponent (&ReleaseSlider, false);
    ReleaseLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(ReleaseLabel);
    
    ReleaseSlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    ReleaseSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    ReleaseSlider.setRange(0.01f, 1000.0f, 0.01);
    ReleaseSlider.setSkewFactorFromMidPoint(1.0);
    ReleaseSlider.setValue(1.0f);
    ReleaseSlider.addListener(this);
    addAndMakeVisible(ReleaseSlider);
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
    int boarder = getWidth()/40;
    int frame = getWidth()-2*boarder;
    int levelAlign = getHeight() - 150 - boarder;
    InputSliderL.setBounds (frame/5*0 +boarder, levelAlign, 100, 150);
    InputSliderR.setBounds (frame/5*1 +boarder, levelAlign, 100, 150);
    ThresholdSlider.setBounds (frame/5*2 +boarder, levelAlign, 100, 150);
    CeilingSlider.setBounds (frame/5*3 +boarder, levelAlign, 100, 150);
    ReleaseSlider.setBounds (frame/5*4 +boarder, levelAlign, 100, 150);
}

void LimiterAudioProcessorEditor::sliderValueChanged(juce::Slider *slider)
{
    if (slider == &InputSliderL) {
        audioProcessor.inputLDBs = InputSliderL.getValue();
    } else if (slider == &InputSliderR) {
        audioProcessor.inputRDBs = InputSliderR.getValue();
    } else if (slider == &ThresholdSlider) {
        audioProcessor.thresholdDBs = ThresholdSlider.getValue();
    } else if (slider == &CeilingSlider) {
        audioProcessor.ceilingDBs = CeilingSlider.getValue();
    } else if (slider == &ReleaseSlider) {
        audioProcessor.release = ReleaseSlider.getValue();
    }
}
