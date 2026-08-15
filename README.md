# 🃏 C Memory Card Game

A CLI-based, multi-player Memory Card Game implemented in C[cite: 3]. This project demonstrates array manipulation, multidimensional matrix tracking, dynamic argument parsing, formatted terminal UI rendering, and multi-player state management[cite: 3].

---

## 🛠️ Key Technical Features

* **Multi-Dimensional Matrix Manipulation:** Implements 2D and 3D arrays to manage and synchronize board dimensions, card placements, and hidden/revealed game states[cite: 3].
* **String Tokenization & Parsing:** Utilizes `strtok`, `strcpy`, and `strcmp` to parse variable-length player names, tokenize command-line inputs, and compare flipped card values[cite: 3].
* **Input Validation & Error Handling:** Comprehensive validation of command-line arguments, board boundaries (n × n), non-duplicate positions, and illegal move detection[cite: 4].
* **Turn-Based Multi-Player Engine:** Robust game-loop architecture supporting up to 10 players, managing turns, real-time score calculation, and automated winner/tie determination[cite: 3].
* **Formatted Dynamic CLI UI:** Custom functions (`hintBoard`, `currentBoard`, `printfLines`, `printfSpaces`) to render aligned ASCII grids with centered text dynamically[cite: 3].

---

## 📂 Core Data Flow & Program Logic

```c
// Grid dimensions & capacity limits
#define BOARD_SIZE 30
#define USERS_AMOUNT 10
#define USER_NAME_SIZE 21
#define OBJECT_NAME_SIZE 8

// Board representations
char objectBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE]; // Hidden object placement
char firstBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE];  // Current visible board state
char checkBoard[BOARD_SIZE][BOARD_SIZE];                    // Solved pairs tracking matrix
char playerNames[USERS_AMOUNT][USER_NAME_SIZE];             // Parsed player roster
int score[USERS_AMOUNT];                                     // Real-time scores
```[cite: 3]

---

## 💻 Tech Stack

* **Language:** C (C99)[cite: 3]
* **Concepts:** Multidimensional Arrays, String Parsing (`string.h`), CLI Formatting & ASCII Art, Command-Line Arguments (`argc`, `argv`), Game Loop Logic, State Tracking[cite: 3].

---

## 🚀 Getting Started

### Compilation
Compile the source code using `gcc`[cite: 3]:
```bash
gcc -Wall -Wextra -std=c99 main.c -o memory_game
```[cite: 3]

### Execution
Run the executable with the required command-line arguments[cite: 3]:
```bash
./memory_game <n> <m> <player1#player2> <obj1> <obj2>... <pos1_a> <pos1_b>...
```[cite: 3]

#### Arguments Description:
* `n`: Board dimension ($n \times n$)[cite: 3].
* `m`: Number of players (up to 10)[cite: 3].
* `player1#player2#...`: Player names separated by `#`[cite: 3].
* `<obj1> <obj2>...`: List of object names (must equal $(n \times n) / 2$)[cite: 3].
* `<pos1_a> <pos1_b>...`: Grid positions for each pair of objects ($0$ to $n^2-1$)[cite: 3].
