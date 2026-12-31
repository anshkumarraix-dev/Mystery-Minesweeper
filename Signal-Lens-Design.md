# Mystery Minesweeper · Signal Lens

## Project report addendum

### Objective

A player investigates two questions on the same board. Which covered cells are safe? Which spatial pattern explains the extra readings? Classic Minesweeper provides a stable reference. A second, hidden counting rule creates a small experiment the player can repeat by selecting open cells. The contribution is the combination of active measurement, rule inference and ordinary mine deduction in this implementation. No claim of worldwide novelty or measured enjoyment is made.

### Using two clues together

Suppose the ordinary number is 3, the Cross pattern has been confirmed, and its reading is 2. Two mines lie directly above, below, left or right. The remaining mine must be diagonal. If three diagonal cells are already open, the fourth must contain that mine.

A different experiment uses an open blank. Its eight neighbours are safe. A positive reading there can only come from Ring. Two zero readings on blank tiles cannot distinguish the patterns.

### Measurement model

Choose one lens per Mystery or Expedition round. Keep that choice for the entire board. Let dx and dy be the absolute differences in column and row between the probe and a cell. Count actual mines only within the board. Player flags are hypotheses and never enter this calculation.

| Pattern | Test | Maximum cells |
| --- | --- | ---: |
| Cross | dx + dy = 1 | 4 |
| Diagonal | dx = 1 and dy = 1 | 4 |
| Ring | max(dx, dy) = 2 | 16 |

A normal clue always equals Cross plus Diagonal. Gold identifies the newest probe. Violet identifies its predecessor. Sampling an already open cell refreshes its clue without consuming a reveal. Readings update from the live layout after any relocation.

Two distinct samples unlock a prediction if at least one ordinary number or lens reading is positive. This is an evidence threshold, not a guarantee that the answer is unique. More samples are free. One prediction is accepted. A correct prediction adds 300 points and a miss deducts 150. With three equally likely choices, blind selection has expected reward (300 − 150 − 150) / 3 = 0. Afterwards the real shape is disclosed and can guide subsequent moves. The board can be completed without submitting a prediction.

### Changes to the original design

| Topic | Revised implementation |
| --- | --- |
| Hidden rule | Random lens on every Mystery and Expedition board. The three original behaviours are separate Expedition events. |
| Five choices and three guesses | Three implemented shapes, one scored prediction and an evidence gate. |
| Fading | Optional via Expedition. Field 01 stays permanent. Levels 02–06 fade after 20, 20, 15, 12 and 10 seconds. Tap an expired dot to recall it. |
| Moving mine | Every third new reveal may relocate the tagged mine. A protected or flagged destination is rejected. An exposed clue must change and the solver must certify the resulting position. Notifications occur only on success. |
| Propagation | A newly revealed number briefly pulses and refreshes adjacent open numbers. Numeric counts remain truthful. |
| Chain reaction | A distance-two diamond previews the blast. Detonation exposes nearby safe cells for review and ends play. No extra points are awarded. |
| Assistance | One emergency safe reveal after opening, costing 100 points. Web records separate assisted and solo wins by mode and field. Desktop sessions stay in memory. |
| Final score | 10 per safe tile opened during play, 500 for a win, minus whole elapsed seconds, plus prediction and scan adjustments. |
| Review | After loss, inspect mines and misplaced flags. The final pattern is disclosed. |

### Solver and implementation

The engine protects the first tile and its clipped 3 × 3 neighbourhood. It samples layouts without replacement within each board and accepts only layouts solved from the opening by two deduction rules. If all mines touching a known safe clue are accounted for, the remaining neighbours are safe. If every unknown neighbour is needed to satisfy the clue, they are all mines. The solver uses a private marking array and reads clues only at proven safe cells. It disregards user flags. A valid board requiring a more advanced technique may be rejected. After 256 failed candidates the player can retry. An uncertified layout is never silently substituted.

For V cells, breadth-first reveal takes O(V) time and space. A solver pass takes O(V) time with at most V productive passes. Generation tries up to 256 candidates. A relocation tests at most eight destinations. Sampling currently scans the board in O(V) time. The desktop uses C++17, SFML 2.6.2, nlohmann/json and CMake. The offline HTML edition uses a separate JavaScript implementation. Random seeds and layouts are independent.

### Verification and evaluation

The C++ test executable covers all 1,145 opening locations across the six configured fields using one seed per location. It checks sample geometry, prediction gating, solver acceptance, scan limits and 180 scripted completions. The Node harness simulates controls and runs 90 paired loss and win scenarios across all three modes. Scripts have access to mine locations when exercising end states. These tests measure functional behaviour, not human success rates.

For a human pilot, alternate the order of Classic and Mystery for participants of comparable experience. Use the same field size, log scan use and voluntary replays, and ask participants to explain one prediction before disclosing the result. Record perceived fairness, enjoyment and whether a player understood a loss. Report actual outcomes separately from automated results. Validate both graphical interfaces and time generation on the demonstration laptop before making performance claims.
