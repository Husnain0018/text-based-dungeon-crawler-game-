# Dungeon Crawler Game

**Project Name:** Dungeon Crawler Game  
**Author:** Ali Husnain  
**Course:** BSCS 2nd Semester  
**Description:**  
A **text-based dungeon crawler** written in C++. Explore a randomly generated dungeon, fight enemies, collect items, and level up your player in a fun and interactive adventure. This project demonstrates object-oriented programming in C++, including linked lists, structs, classes, and dynamic memory management.

---

## Features

- Randomly generated dungeon map (`20x15` grid)  
- Player movement with exploration radius  
- Inventory system with weapons and potions  
- Multiple enemy types with health, attack, and movement AI (Goblin, Orc, Skeleton, Spider, Dragon)  
- Combat system with attack, defense, and damage calculations  
- Experience points and leveling system  
- Simple text-based interface for easy gameplay  
- Enemy AI moves toward the player  
- Use potions to restore health and survive battles  

---

## Gameplay

### Controls

| Key | Action |
|-----|--------|
| `w` | Move Up |
| `s` | Move Down |
| `a` | Move Left |
| `d` | Move Right |
| `i` | Display Inventory |
| `p` | Use Health Potion |
| `m` | Display Full Map |
| `e` | Display Enemies |
| `x` | Attack nearest enemy (range 2 cells) |
| `q` | Quit game |

---

### Map Symbols

| Symbol | Meaning |
|--------|---------|
| `.`    | Empty floor (walkable) |
| `D`    | Door |
| `C`    | Chest |
| `E`    | Enemy spawn |
| `@`    | Player's position |
| ` `    | Unexplored area |

---

### Combat

- Player and enemies deal damage based on attack and defense.
- Player can attack enemies directly or use `x` to attack nearby enemies.
- Defeated enemies grant **experience points**.
- Leveling up increases **HP, attack, and defense**.

---

### Inventory

- Player starts with:
  - `Rusty Sword` (Weapon)
  - `Health Potion` (Restores HP)
- Inventory capacity: 5 items (default, can be changed in `Player` class)
- Items can be added, removed, or used (potions).

---
## How to Run

1. **Clone the repository** (or copy the code file):  
   ```bash
   git clone <your-repo-link>


g++ dungeon_crawler.cpp -o dungeon_crawler
./dungeon_crawler
