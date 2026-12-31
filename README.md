# Mystery Minesweeper

<img src="assets/0.png" width="32%" alt="First steps"> <img src="assets/3.png" width="32%" alt="Echo chamber"> <img src="assets/5.png" width="32%" alt="Wildcard">

Clear six minefields, remember disappearing clues, and identify the hidden rule before it costs you the round.

## Play immediately

Download [Play.html](https://github.com/anshkumarraix-dev/Mystery-Minesweeper/raw/refs/heads/main/Play.html) and open the saved file in a modern browser. It includes the pixel artwork and runs offline. The browser edition supports touch, pause, keyboard controls, and personal bests saved locally when browser storage is available.

The desktop edition uses C++17 and SFML. Its game engine lives in [game.hpp](src/game.hpp). The browser game uses a separate JavaScript implementation with embedded level settings. Editing levels.json changes only the desktop build.

| Field | Board | Mines | Clue lifetime |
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

## Controls

Choose 1–6 on the menu. Click or press Space to reveal. Move with arrows. Right-click or press F to toggle a flag. In the browser, Flag mode supports touch. Click a faded dot to recall the number for free. Press H after the first reveal for a safe scan costing 100 points. Unflag incorrect flags if no safe tile is available. Guess with 1–5 on fields 3–6. P pauses or resumes on desktop. In the browser press P to pause, then Resume or Esc. R restarts and Esc returns to the menu. Choose Next after a win, or use N on desktop. Scores reset each round.

## Two-minute walkthrough with spoilers

1. Open First steps and select a corner. Point out the empty region and the boundary of numbers. Right-click a covered tile twice. Explain that only opening all safe tiles wins.
2. Switch to Echo chamber. Open the centre. Watch the amber marks on adjacent numbers. Choose Propagation with 2. After nine seconds, numbers start fading. At fifteen seconds click a dot to restore it.
3. In Fault line, reveal once and use H twice. A tremor marks the third turn. A mine moves only if an eligible destination passes the solver. A tremor alone does not prove that a mine moved.
4. In Blast zone, show the diamond-shaped preview. In Wildcard, the rule is chosen again each time. Explain why a player can identify a chain reaction before losing.
5. On desktop press F12 to save a screenshot. The game saves numbered PNGs in the working directory. Capture the menu, a flagged board, a visible rule effect, a partially faded board and the guess panel. Label them accurately.

## How it works

**How does the grid work?** Cell (row, column) maps to row × width + column. The clipped neighbourhood contains at most eight other cells. Random placement happens after the first reveal so the surrounding 3 × 3 region can be excluded.

**Why use BFS?** The queue reveals connected empty cells and their numbered boundary without recursive calls. Marking a tile as open before enqueueing avoids duplicate work. For V tiles, worst-case time and auxiliary memory are O(V).

**Where is OOP used?** Game owns the board and session. BehaviorRegistry returns a strategy through HiddenBehavior. Each rule implements its own events. Rendering and input stay in main.cpp. A new rule requires registration, menu and configuration updates, and tests.

**How does the solver reason?** If a 2 touches two proven mines, every other neighbour is safe. If a 2 touches one proven mine and one unknown, the unknown is a mine. Repeat until no new deductions occur. A complete deduction certifies the candidate layout. Failure can mean that stronger reasoning is needed. The solver ignores player flags. One pass takes O(V), with O(V) passes in the worst case and at most eight destinations.

**How is a score calculated?** Each safe tile earns 10, a win adds 500, each elapsed whole second costs 1, each wrong guess costs 50, and each scan costs 100. A correct guess adds 300 plus 50 for each unused attempt. A first-try success earns 400. Blast aftermath earns no points. Negative scores are possible.

**What would you improve?** Measure latency on the presentation machine, test whether players recognise each rule, and compare assisted and unassisted outcomes.
