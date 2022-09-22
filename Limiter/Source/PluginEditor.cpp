/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "CustomSlider.h"

//==============================================================================
LimiterAudioProcessorEditor::LimiterAudioProcessorEditor (LimiterAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
    
    InputLabelL.setText ("Input L", juce::dontSendNotification);
    InputLabelL.attachToComponent (&InputSliderL, false);
    InputLabelL.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(InputLabelL);
    
    InputSliderL.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    InputSliderL.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    InputSliderL.setRange(-20.0f, 0.0f, 0.01);
    InputSliderL.setValue(-0.0f);
    InputSliderL.addListener(this);
    addAndMakeVisible(InputSliderL);
    
    InputLabelR.setText ("Input R", juce::dontSendNotification);
    InputLabelR.attachToComponent (&InputSliderR, false);
    InputLabelR.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(InputLabelR);
    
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
    ReleaseSlider.setRange(0.01f, 1000.0f);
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
    int boarder = 10;
    int frameX = getWidth()-2*boarder;
    int frameY = getHeight()-2*boarder;
    InputSliderL.setBounds   (frameX/5*0 +boarder, frameY * 0.2 + boarder, frameX/5, frameY * 0.8);
    InputSliderR.setBounds   (frameX/5*1 +boarder, frameY * 0.2 + boarder, frameX/5, frameY * 0.8);
    ThresholdSlider.setBounds(frameX/5*2 +boarder, frameY * 0.2 + boarder, frameX/5, frameY * 0.8);
    CeilingSlider.setBounds  (frameX/5*3 +boarder, frameY * 0.2 + boarder, frameX/5, frameY * 0.8);
    ReleaseSlider.setBounds  (frameX/5*4 +boarder, frameY * 0.2 + boarder, frameX/5, frameY * 0.8);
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
