#include "TextEngine.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#include <utility>

#ifdef __linux__
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace {
constexpr const char* RESET  = "\033[0m";
constexpr const char* CYAN   = "\033[36m";
constexpr const char* YELLOW = "\033[33m";
}

// Default constructor delegates to the configurable constructor.
TextEngine::TextEngine()
    : TextEngine(Config{})
{
}

TextEngine::TextEngine(const Config& config)
    : config_(config), lines_{""}
{
}

// Ask the terminal for its current width. Use 80 columns if unavailable.
int TextEngine::terminalWidth() const
{
#ifdef __linux__
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0)
        return static_cast<int>(size.ws_col);
#endif
    return 80;
}

// Ask the terminal for its current height. Use 24 rows if unavailable.
int TextEngine::terminalHeight() const
{
#ifdef __linux__
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_row > 0)
        return static_cast<int>(size.ws_row);
#endif
    return 24;
}

// Reserve two columns for the left and right border characters.
int TextEngine::contentWidth() const
{
    return std::max(20, terminalWidth() - 2);
}

// Header = 4 rows, footer = 3 rows; remaining rows are the text viewport.
int TextEngine::contentHeight() const
{
    return std::max(1, terminalHeight() - 7);
}

// Pad short strings or truncate long strings to exactly the requested width.
std::string TextEngine::fitText(const std::string& text, int width)
{
    if (static_cast<int>(text.size()) >= width)
        return text.substr(0, static_cast<std::size_t>(width));

    return text + std::string(static_cast<std::size_t>(width) - text.size(), ' ');
}

void TextEngine::sleepMilliseconds(unsigned int milliseconds) const
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

// Keep only the newest lines that fit inside the visible viewport.
void TextEngine::trimToViewport()
{
    while (static_cast<int>(lines_.size()) > contentHeight())
        lines_.pop_front();

    if (lines_.empty())
        lines_.push_back("");
}

// Add one character; newline starts a new row and full rows wrap automatically.
void TextEngine::appendCharacter(char ch)
{
    if (ch == '\n') {
        lines_.push_back("");
        trimToViewport();
        return;
    }

    if (ch == '\r')
        return;

    if (lines_.empty())
        lines_.push_back("");

    if (static_cast<int>(lines_.back().size()) >= contentWidth()) {
        lines_.push_back("");
        trimToViewport();
    }

    lines_.back().push_back(ch);
}

// Render all UI regions. Header and footer are rebuilt at fixed positions;
// only the deque of content lines changes as new text arrives.
void TextEngine::renderFrame() const
{
    const int width = contentWidth();
    const int height = contentHeight();
    const std::string border(static_cast<std::size_t>(width), '-');

    // Clear terminal and move cursor to top-left for an in-place redraw.
    std::cout << "\033[2J\033[H";

    // Fixed header: title and version.
    const char* cyan = config_.useColor ? CYAN : "";
    const char* yellow = config_.useColor ? YELLOW : "";
    const char* reset = config_.useColor ? RESET : "";

    std::cout << cyan << "+" << border << "+\n";
    std::cout << "|" << fitText(" " + config_.title, width) << "|\n";
    std::cout << "|" << fitText(" Version: " + config_.version, width) << "|\n";
    std::cout << "+" << border << "+" << reset << "\n";

    // Blank rows keep the text viewport a constant height.
    const int blankRows = std::max(0, height - static_cast<int>(lines_.size()));
    for (int i = 0; i < blankRows; ++i)
        std::cout << "|" << std::string(static_cast<std::size_t>(width), ' ') << "|\n";

    // Content is clipped/padded to the exact inner width.
    for (const std::string& line : lines_)
        std::cout << "|" << fitText(line, width) << "|\n";

    // Fixed footer.
    std::cout << yellow << "+" << border << "+\n";
    std::cout << "|" << fitText(" " + config_.footer, width) << "|\n";
    std::cout << "+" << border << "+" << reset << std::flush;
}

void TextEngine::draw() const
{
    renderFrame();
}

// Typewriter effect: append one character, redraw, then wait.
void TextEngine::stream(const std::string& text)
{
    for (char ch : text) {
        appendCharacter(ch);
        renderFrame();
        sleepMilliseconds(config_.characterDelayMs);
    }
}

// Add a whole line immediately (no typewriter delay).
void TextEngine::writeLine(const std::string& line)
{
    for (char ch : line)
        appendCharacter(ch);

    appendCharacter('\n');
    renderFrame();
}

// Remove all scrolling content without changing the fixed UI.
void TextEngine::clearContent()
{
    lines_.clear();
    lines_.push_back("");
    renderFrame();
}

// Update the footer while the application is running.
void TextEngine::setFooter(const std::string& footer)
{
    config_.footer = footer;
    renderFrame();
}
