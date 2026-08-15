# 🃏 C Memory Card Game

A CLI-based, multi-player Memory Card Game implemented in C. This project demonstrates array manipulation, multidimensional matrix tracking, dynamic argument parsing, formatted terminal UI rendering, and multi-player state management.

---

## 🛠️ Key Technical Features

* **Multi-Dimensional Matrix Manipulation:** Implements 2D and 3D arrays to manage and synchronize board dimensions, card placements, and hidden/revealed game states.
* **String Tokenization & Parsing:** Utilizes `strtok`, `strcpy`, and `strcmp` to parse variable-length player names, tokenize command-line inputs, and compare flipped card values.
* **Input Validation & Error Handling:** Comprehensive validation of command-line arguments, board boundaries (n × n), non-duplicate positions, and illegal move detection.
* **Turn-Based Multi-Player Engine:** Robust game-loop architecture supporting up to 10 players, managing turns, real-time score calculation, and automated winner/tie determination.
* **Formatted Dynamic CLI UI:** Custom functions (`hintBoard`, `currentBoard`, `printfLines`, `printfSpaces`) to render aligned ASCII grids with centered text dynamically.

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

---

##💻 Tech Stack
Language: C (C99)

Concepts: Multidimensional Arrays, String Parsing (string.h), CLI Formatting & ASCII Art, Command-Line Arguments (argc, argv), Game Loop Logic, State Tracking.

---

##🚀 Getting Started
Compilation
Compile the source code using gcc:
gcc -Wall -Wextra -std=c99 main.c -o memory_game
Execution
Run the executable with the required command-line arguments:
./memory_game <n> <m> <player1#player2> <obj1> <obj2>... <pos1_a> <pos1_b>...

---

##Arguments Description:
n: Board dimension (n × n).

m: Number of players (up to 10).

player1#player2#...: Player names separated by #.

<obj1> <obj2>...: List of object names (must equal (n × n) / 2).

<pos1_a> <pos1_b>...: Grid positions for each pair of objects (0 to n^2-1).
