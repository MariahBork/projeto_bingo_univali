# Bingo

Terminal-based bingo in C++ for up to five simultaneous cards, written for an Algorithms
and Programming assignment. The assignment was about sorting and searching: the game
needed unique numbers, sorted columns and a way to check wins without repeats.

## The game

Five cards are generated, each named after a player. Numbers are drawn one per turn and
the cards are redrawn with the drawn numbers highlighted in yellow. The first card to
fill completely wins.

Each card follows the standard bingo layout: five columns of five numbers, where column 1
holds 1–15, column 2 holds 16–30, and so on up to column 5 with 61–75.

## Algorithms used

| Concern | Approach | Where |
|---|---|---|
| No repeated number in a column | Draw randomly, compare against what is already there, redraw until unique | `evitarRepeticao` |
| Sorted cards | Bubble sort | `ordenarCrescente` |
| No repeated drawn number | Linear search through the draw history | `naoRepetirListaSorteio` |
| Sorted draw history | Bubble sort after every draw | `ordernarSorteioBubbleSort` |
| Distinct cards | Full card comparison, regenerate if identical | `compararCartelas` |

The bubble sort is deliberate: it was the algorithm taught at that point in the course,
and applying it in a real game was the exercise. In production this would be
`std::sort`.

## How to build and run

Needs a C++ compiler and **Windows** — the colour output uses `windows.h` and
`SetConsoleTextAttribute`.

```bash
g++ -std=c++17 main.cpp -o bingo
bingo
```

On Linux or macOS the code compiles after replacing `textcolor()` with ANSI escape
sequences; the game logic itself is portable.

## What it looks like

```
+-------------------+
|5 |16 |31 |46 |61 |
|3 |20 |33 |48 |63 |
|...                |
+-------------------+

O numero sorteado e: 42
Numeros sorteados: 3 12 27 42
```

Drawn numbers appear in yellow inside the card; the rest stay in the default colour.

## Structure

```
projeto_bingo_univali/
└── main.cpp     cards, draw, marking, win detection
```

## What I would do differently

- **Replace `windows.h` with ANSI colours** so the program runs anywhere, which is the
  main thing blocking it today.
- **Use `std::shuffle` with a proper random engine** instead of `rand() % 75`, which has
  modulo bias.
- **Separate the card generation from the interface** to allow testing the win detection
  without drawing to the terminal.
- **Split the file.** Everything is in `main.cpp`; the card, the draw and the game each
  deserve their own class.

---

**Author:** Mariah Bork · Computer Science, Univali

*Group assignment — developed with Miguel Pezzini Kuhr, Eduarda Mendes and Rafael
Barbosa.*

## Fixes applied

The game had seven defects that showed up once it was compiled and played. They are listed
here because each one changes what the program does, not only how it runs.

| # | Problem | Effect |
|---|---|---|
| 1 | `#include <windows.h>` unconditionally | Did not compile outside Windows |
| 2 | `rand() % 75` in `sortearNumero` | Returned 0–74: the 0 never exists in bingo and the 75 never came out |
| 3 | Number range applied per **row** | Cards were not valid bingo cards; the range belongs to the **column** (B 1–15, I 16–30, N 31–45, G 46–60, O 61–75) |
| 4 | `compararCartelas` result overwritten four times | Only the last pair was checked; two identical cards could be dealt. Now all ten pairs are compared |
| 5 | No EOF check on `cin` | With the input closed the game looped forever printing draws |
| 6 | `naoRepetirListaSorteio` with all 75 balls drawn | Searched forever for a free number; the round never ended |
| 7 | Full draw list not reported | The player had no way of knowing the balls had run out |

The sorting and searching algorithms were kept as they were: they are the point of the
assignment and they work. In production this would be `std::sort` and a `std::set`.

## Run the simulator

> **Live:** https://mariahbork.github.io/projeto_bingo_univali/

The terminal program needs a C++ compiler. To see the rules working without one,
`index.html` reproduces the same logic in the browser: five cards, the 1–75 panel, the
draw, the marking and the win check, following the same column ranges the fixed program uses.
