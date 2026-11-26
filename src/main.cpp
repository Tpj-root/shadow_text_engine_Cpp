#include "TextEngine.hpp"

#include <iostream>
#include <string>

int main()
{
    // 1. Configure the permanent parts of the screen.
    TextEngine::Config config;
    config.title = "SHADOW | TERMINAL TEXT ENGINE";
    config.version = "1.0.0";
    config.footer = "Text engine created by Shadow";
    config.characterDelayMs = 12; // milliseconds between streamed characters
    config.useColor = true;

    // 2. Create the engine and draw its empty layout.
    TextEngine ui(config);
    ui.draw();

    // 3. Stream a welcome message character by character.
    ui.stream(
        "Welcome to Shadow Text Engine.\n"
        "This is a small terminal UI framework written in C++.\n"
        "The title and version stay in the header.\n"
        "The footer stays at the bottom.\n"
        "Only the text viewport scrolls.\n\n"
        "The engine automatically wraps long lines to fit the box.\n"
        "When the viewport is full, the oldest lines are removed.\n\n"
    );

    // 4. Demonstrate continuous output and automatic scrolling.
    for (int i = 1; i <= 12; ++i) {
        ui.stream("Streaming message " + std::to_string(i) +
                  ": this line is printed one character at a time.\n");
    }

    // 5. Change the footer dynamically.
    ui.setFooter("Shadow Text Engine | Press ENTER to exit");

    // 6. Wait so the user can inspect the final screen.
    std::string input;
    std::getline(std::cin, input);

    // 7. Restore terminal colors before exiting.
    std::cout << "\033[0m\n";
    return 0;
}
