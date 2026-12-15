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
