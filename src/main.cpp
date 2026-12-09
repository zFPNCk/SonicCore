
#include <JuceHeader.h>
#include "MainComponent.h"

class SonicCoreApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override
    {
        return "SonicCore";
    }

    const juce::String getApplicationVersion() override
    {
        return "0.1.0";
    }

    void initialise(const juce::String&) override
    {
        mainWindow = std::make_unique<MainWindow>(getApplicationName());
    }

    void shutdown() override
    {
        mainWindow.reset();
    }

private:
    class MainWindow : public juce::DocumentWindow
    {
    public:
        MainWindow(juce::String name)
            : DocumentWindow(
                name,
                juce::Colour(18, 20, 25),
                DocumentWindow::allButtons
            )
        {
            setUsingNativeTitleBar(true);

            setContentOwned(new MainComponent(), true);

            setResizable(true, true);
            setResizeLimits(800, 600, 1600, 1200);

            centreWithSize(1000, 700);

            setVisible(true);
        }

        void closeButtonPressed() override
        {
            juce::JUCEApplication::getInstance()->systemRequestedQuit();
        }
    };

    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(SonicCoreApplication)