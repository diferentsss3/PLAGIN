#include "PluginEditor.h"

FLOWSTATEAudioProcessorEditor::FLOWSTATEAudioProcessorEditor(FLOWSTATEAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(820, 590);

    brand.setText("FLOWSTATE", juce::dontSendNotification);
    brand.setFont(juce::Font(juce::FontOptions(30.0f)));
    brand.setColour(juce::Label::textColourId, juce::Colour(0xffff334f));
    addAndMakeVisible(brand);

    subtitle.setText("AI LYRIC ASSISTANT  /  WRITE IN YOUR FLOW", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xffaaa4ad));
    addAndMakeVisible(subtitle);

    inputLabel.setText("YOUR LINE", juce::dontSendNotification);
    inputLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(inputLabel);

    lyricInput.setMultiLine(true);
    lyricInput.setReturnKeyStartsNewLine(true);
    lyricInput.setTextToShowWhenEmpty("Drop a line here…", juce::Colour(0xff77717b));
    lyricInput.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff171316));
    lyricInput.setColour(juce::TextEditor::outlineColourId, juce::Colour(0xff493039));
    lyricInput.setColour(juce::TextEditor::textColourId, juce::Colours::white);
    addAndMakeVisible(lyricInput);

    style.addItem("TRAP", 1); style.addItem("DRILL", 2);
    style.addItem("CLOUD RAP", 3); style.addItem("BOOM BAP", 4);
    style.setSelectedId(1); addAndMakeVisible(style);

    language.addItem("RU + EN + MIXED SLANG", 1);
    language.addItem("RUSSIAN", 2); language.addItem("ENGLISH", 3);
    language.setSelectedId(1); addAndMakeVisible(language);

    mode.addItem("HYBRID", 1); mode.addItem("LOCAL", 2);
    mode.setSelectedId(1); addAndMakeVisible(mode);

    generateButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffe51e3a));
    generateButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    generateButton.onClick = [this] { generate(); };
    addAndMakeVisible(generateButton);

    resultsLabel.setText("WRITING SUGGESTIONS", juce::dontSendNotification);
    resultsLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(resultsLabel);

    results.setMultiLine(true);
    results.setReadOnly(true);
    results.setScrollbarsShown(true);
    results.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff171316));
    results.setColour(juce::TextEditor::outlineColourId, juce::Colour(0xff493039));
    results.setColour(juce::TextEditor::textColourId, juce::Colour(0xffeee8ed));
    results.setText("Your suggestions will appear here.");
    addAndMakeVisible(results);

    copyButton.onClick = [this] { juce::SystemClipboard::copyTextToClipboard(results.getText()); };
    addAndMakeVisible(copyButton);

    status.setText("LOCAL FALLBACK READY  •  CLOUD BACKEND NOT CONNECTED YET", juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, juce::Colour(0xffa49aa2));
    addAndMakeVisible(status);
}

void FLOWSTATEAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0d0b0d));
    g.setColour(juce::Colour(0xff24151a));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 14.0f);
    g.setColour(juce::Colour(0xff8f172b));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 14.0f, 1.5f);
    g.setColour(juce::Colour(0xffe51e3a));
    g.fillRect(22, 104, getWidth() - 44, 2);
}

void FLOWSTATEAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(24);
    brand.setBounds(area.removeFromTop(42));
    subtitle.setBounds(area.removeFromTop(28));
    area.removeFromTop(18);
    inputLabel.setBounds(area.removeFromTop(24));
    lyricInput.setBounds(area.removeFromTop(88));
    area.removeFromTop(12);

    auto controls = area.removeFromTop(38);
    style.setBounds(controls.removeFromLeft(150));
    controls.removeFromLeft(10);
    language.setBounds(controls.removeFromLeft(245));
    controls.removeFromLeft(10);
    mode.setBounds(controls.removeFromLeft(130));
    controls.removeFromLeft(10);
    generateButton.setBounds(controls);

    area.removeFromTop(20);
    resultsLabel.setBounds(area.removeFromTop(26));
    copyButton.setBounds(area.removeFromTop(34).removeFromRight(110));
    area.removeFromTop(6);
    results.setBounds(area.removeFromTop(205));
    status.setBounds(area.removeFromTop(30));
}

void FLOWSTATEAudioProcessorEditor::generate()
{
    const auto selectedMode = mode.getSelectedId() == 2
        ? LyricEngine::Mode::Local : LyricEngine::Mode::Hybrid;
    audioProcessor.getLyricEngine().setMode(selectedMode);

    const juce::String styleName = style.getText();
    const juce::String languageName = language.getText();
    const auto suggestions = audioProcessor.getLyricEngine().generate(
        lyricInput.getText(), styleName, languageName);

    juce::String output;
    for (int i = 0; i < suggestions.size(); ++i)
        output << juce::String(i + 1) << ". " << suggestions.getReference(i).text
               << "   [" << suggestions.getReference(i).tag << "]\n\n";

    results.setText(output, juce::dontSendNotification);
    status.setText(selectedMode == LyricEngine::Mode::Hybrid
        ? "HYBRID MODE SELECTED  •  LOCAL FALLBACK ACTIVE"
        : "LOCAL MODE ACTIVE", juce::dontSendNotification);
}
