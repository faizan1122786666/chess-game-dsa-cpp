# ♟️ Chess Game using Data Structures (C++)

A console-based Chess Game developed in C++ as a Data Structures & Algorithms (DSA) project. The project demonstrates the implementation of Object-Oriented Programming concepts along with fundamental data structures to simulate a playable chess game.

## Features

- 8×8 Chess Board
- Valid piece movement
- Castling
- Pawn promotion
- Check detection
- Checkmate detection
- Stalemate detection
- Previous move history
- Captured pieces tracking
- Colored console board display

## Data Structures Used

- **Stack**
  - Stores previous moves.

- **Queue**
  - Manages alternating player turns.

- **Binary Search Tree (BST)**
  - Stores captured pieces.

## OOP Concepts

- Classes & Objects
- Inheritance
- Polymorphism
- Encapsulation
- Dynamic Memory Allocation

## Technologies

- C++
- Object-Oriented Programming
- Data Structures
- Windows Console

## Project Structure

```
.
├── main.cpp
└── README.md
```

## How to Run

1. Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/chess-game-dsa-cpp.git
```

2. Compile the source file

```bash
g++ main.cpp -o chess
```

3. Run the executable

```bash
./chess
```

> **Note:** This project uses `windows.h`, so it is intended to run on Windows.

## Learning Objectives

This project was developed to practice:

- Data Structures & Algorithms
- Object-Oriented Programming
- Game logic implementation
- Dynamic memory management in C++

## Future Improvements

- Graphical User Interface (GUI)
- Save/Load game functionality
- Undo/Redo moves
- AI opponent
- Move validation according to official chess rules
- Multiplayer over network
