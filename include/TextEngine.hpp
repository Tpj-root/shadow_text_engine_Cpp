#pragma once

#include <deque>
#include <string>

// A small terminal UI: fixed header/footer + bounded scrolling text viewport.
class TextEngine {
public:
    struct Config {
        std::string title = "SHADOW TEXT ENGINE";
        std::string version = "v1.0.0";
        std::string footer = "Text engine created by Shadow";
        unsigned int characterDelayMs = 18;
        bool useColor = true;
    };

    TextEngine();
    explicit TextEngine(const Config& config);

    void draw() const;
    void stream(const std::string& text);
    void writeLine(const std::string& line);
    void clearContent();
    void setFooter(const std::string& footer);

private:
    Config config_;
    std::deque<std::string> lines_;

    int terminalWidth() const;
    int terminalHeight() const;
    int contentWidth() const;
    int contentHeight() const;

    void appendCharacter(char ch);
    void trimToViewport();
    void renderFrame() const;
    void sleepMilliseconds(unsigned int milliseconds) const;

    static std::string fitText(const std::string& text, int width);
};
