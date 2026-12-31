# Mystery Minesweeper — The Last Escape

<img src="assets/0.png" width="32%" alt="First steps"> <img src="assets/3.png" width="32%" alt="Echo chamber"> <img src="assets/5.png" width="32%" alt="Wildcard">

## The Last Escape

[Download Play.html](https://github.com/anshkumarraix-dev/Mystery-Minesweeper/raw/refs/heads/main/Play.html) and open it in a browser. Collect two crystals to power the lift, or risk a third for double points. Climb four shafts and dodge the Warden’s red attack row in the final shaft.

Move with WASD, arrow keys or taps. Space activates sonar, P pauses and R restarts the shaft. Walk over a snowflake to freeze the lava for four seconds, a shield pickup to absorb an extra hit or a detector to reveal nearby tiles for eight seconds.

The escape campaign is browser-only. Choose **Puzzle modes** to play the original games, which are also available on the C++ desktop build.

**Can you work out what the second number is counting?** Solve six minefields while using open tiles as sensors.

## Choose a mode

- **Classic** keeps ordinary clues visible throughout the round.
- **Mystery** adds a secret Signal Lens to every board. This is the default puzzle mode.
- **Expedition** adds the report’s fading clues and dynamic events to Mystery.

## Try the Signal Lens

1. Select Mystery and open First steps. Click a revealed number, then a different revealed tile. Gold and violet mark the two samples.
2. Compare each sample with the normal clue. The lens counts only the four sides, the four diagonals, or the outer border of a 5 × 5 square. A blank with a positive reading proves Ring.
3. Include a number or positive reading. Hover the shapes to preview their reach. Take more samples if needed. Predict once using 1–3 for +300 or −150 points.
4. The mint marks reveal the true pattern. Keep probing to find safe moves. Your goal is still to uncover all safe tiles.

See [Signal Lens design and testing](Signal-Lens-Design.md) for the mathematical model, report changes and verification scope.

## Play immediately

Download [Play.html](https://github.com/anshkumarraix-dev/Mystery-Minesweeper/raw/refs/heads/main/Play.html) and open the saved file in a modern browser. It includes the pixel artwork and runs offline. The browser edition supports touch, pause, keyboard controls, and personal bests saved locally when browser storage is available.

The desktop edition uses C++17 and SFML. Its game engine lives in [game.hpp](src/game.hpp). The browser game uses a separate JavaScript implementation with embedded level settings. Editing levels.json changes only the desktop build.

| Field | Board | Mines | Expedition lifetime |
| --- | --- | --- | --- |
| First steps | 9 × 9 | 10 | Permanent |
| Afterimage | 12 × 12 | 20 | 20 s |
| Fault line | 12 × 12 | 22 | 20 s |
| Echo chamber | 14 × 14 | 30 | 15 s |
| Blast zone | 16 × 16 | 38 | 12 s |
| Wildcard | 18 × 18 | 50 | 10 s |

## Windows desktop

1. Clone the repository or extract the project ZIP to a writable folder such as Documents. Install Visual Studio 2022 Build Tools with Desktop development with C++, the Windows SDK, and CMake 3.24 or newer on PATH.
2. Double-click Run-Windows.bat. First configuration needs internet to fetch SFML 2.6.2 and nlohmann/json 3.11.3 from GitHub. The script compiles the application and tests, runs CTest, then starts the game.
3. For later launches open build/Release/mystery.exe beside levels.json and the assets folder. Launch from its own directory. If a font is missing, copy a licensed TrueType font there as font.ttf. Rebuild after source changes. If you change only levels.json, also copy it to the executable directory.
4. If CMake cannot find Visual Studio, verify the 2022 C++ workload. If downloads fail, check GitHub access and retry. There is no prebuilt EXE in this package.

## Tests without SFML

From the extracted folder with GCC installed, run these commands in a terminal.

    g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/tests.cpp -o checks
    ./checks

Or use CMake with -DDESKTOP=OFF. To test the demo script with Node.js, run the following command.

    node test-demo.cjs

## Puzzle controls

Choose a mode with the mouse or M, then start a field with 1–6. Use the arrow keys and Space or left-click to reveal. Select an open tile to sample or restore it. Right-click or F toggles a flag. Touch users can toggle Flag mode. H uses the single emergency scan after the first move. R retries, Esc returns to the menu and N advances after a win. P pauses. Resume with P on desktop or the Resume button in the browser. F12 saves a desktop screenshot.

## Expedition events

Fields 01 and 02 teach stable and fading clues. Field 03 can move a mine on every third reveal if a visible and solver-approved move exists. Field 04 refreshes clues near new numbers. Field 05 previews a diamond-shaped blast. Field 06 picks an event each round. Every puzzle mode checks the opening for a logical solution before starting.
