# Project - Yukon Solitaire in C

## Project Origin and Context
- Project retrieved from my GitHub account created with my student email, due to loss of access.
- Originally completed as part of the course during the 2nd semester in 2022.
- Re-uploaded to this GitHub repository for reference and portfolio purposes.

---

## Assignments
Implement Yukon Solitaire in C based on the project description.

## Introduction
Yukon Solitaire resembles Klondike, but groups of cards can be moved even if not in order, as long as color and descending sequence rules are followed. All cards are dealt at game start.

## Time Tracking
| Member | Week 1 | Week 2 | Week 3 |
|--------|--------|--------|--------|
| Azmi   | 9      | 9      | 12     |
| Sammy  | 9      | 9      | 12     |

## Requirements
- Use Linked Lists for cards; no arrays.  
- Card representation: `<rank><suit>` (e.g., `AC` for Ace of Clubs).  
- Commands supported: `LD`, `SW`, `SR`, `SD`, `P`, `Q`, `QQ`, etc.  

## Analysis
The program handles game commands to play, shuffle, save, and move cards until all four foundations are completed.

## Design
- 52-card deck, 28 cards dealt to 7 tableau columns.  
- Cards can be moved in groups following color and sequence rules.  
- Aces are moved to foundations.  

## Implementation
- **Technical stack:** Terminal-based C.  
- **Architecture:** Define card structs → implement interactions → game structure → actions → display → input parsing.  
- **Card struct:**
```c
struct card {
    char suit;
    char rank;
    int visibility;
};
