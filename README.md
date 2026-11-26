# Shadow Terminal Text Engine

A beginner-friendly C++17 terminal UI project.

## Features

- Fixed header containing title and version
- Fixed footer
- Rectangular bordered text viewport
- Character-by-character typewriter streaming
- Automatic wrapping at the viewport width
- Bounded scrolling: old lines leave the viewport
- Linux terminal-size detection
- ANSI colors; no third-party dependency required

## Build on Linux

```bash
cmake -S . -B build
cmake --build build --verbose
```

## Run

```bash
./build/shadow_text_engine
```

Use a modern ANSI-compatible terminal. The program uses Linux `ioctl(TIOCGWINSZ)` to detect terminal dimensions.

## Public functions

```cpp
TextEngine ui(config);
ui.draw();                         // Draw the screen
ui.stream("Hello, world!");        // Typewriter effect
ui.writeLine("Complete line");     // Add a line immediately
ui.clearContent();                 // Clear scrolling text only
ui.setFooter("New footer text");   // Change footer at runtime
```

## Project layout

- `include/TextEngine.hpp`: public class declaration
- `src/TextEngine.cpp`: layout, wrapping, scrolling, rendering and timing
- `src/main.cpp`: example application
