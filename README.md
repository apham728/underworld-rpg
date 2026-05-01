# Underworld RPG

A text-based RPG built in C++ where you play as a soul navigating the afterlife — fighting enemies across three mythological realms, leveling up, and managing your wealth in Underworld Coppers.

This was a 5-week project built during high school to practice object-oriented programming, data structures, and game logic design.

---

## Gameplay Overview

You begin by choosing a name and a class, then are dropped into a shop before your first encounter. Each run is randomized — enemy types, their levels, and their stats are all generated at runtime.

The game loops until you either die or choose to quit.

### Classes

| Class       | Weapon                  | ATK | DEF | EVA | LCK |
|-------------|-------------------------|-----|-----|-----|-----|
| Reaper      | Thanatos' Scythe        | 10  | 7   | 4   | 5   |
| Assassin    | Corrupted Short Blade   | 9   | 4   | 10  | 4   |
| Necromancer | Hades' Sceptre          | 7   | 2   | 4   | 8   |

Each stat influences combat differently:
- **ATK** — determines base damage output
- **DEF** — reduces incoming damage on guard and enemy attacks
- **EVA** — not yet implemented in combat (planned)
- **LCK** — increases guard success rate and escape success rate

### Realms and Enemies

There are three realms, each with five enemy types at increasing difficulty tiers. Enemies in higher tiers have a chance to spawn one or two levels above the player.

**Underworld Realm**
| Enemy    | Tier | Behavior |
|----------|------|----------|
| Skeleton | 1    | Matches player level |
| Zombie   | 2    | 33% chance to be level+1 |
| Ghoul    | 3    | Usually level+1 |
| Devil    | 3    | Level+0, +1, or +2 |
| Ogre     | 4    | Usually level+2, rarely level+3 |

**Human Realm** — Soldier, Sorcerer, Goblin, Exorcist, Dragon (same tier structure)

**Heaven Realm** — Angel, Seraph, Fallen Angel, Cherubim, Archangel (Fallen Angel drops bonus XP and wealth)

### Combat

Each turn you choose one of three actions:

- **Attack** — Deal damage based on your ATK stat with random variance
- **Guard** — Roll against your LCK stat; a success reduces incoming damage by your full DEF, a failure takes full damage
- **Escape** — Roll against your LCK stat; a success ends the battle without XP or gold, a failure keeps you in combat and takes a hit

Damage formulas:
- Player damage: `round((ATK * 2) * 0.90) ± variance`
- Enemy damage: `round((ATK * 2) / 1.5) ± variance`
- Guard reduction: `enemy_damage - DEF` (floored at 0)
- Enemy retaliation reduction: `enemy_damage - (DEF / 2)`

### Leveling

Defeating an enemy awards XP and Underworld Coppers (UC). Leveling up triggers automatically when `currentXP >= neededXP`:

| Stat    | Gain per level |
|---------|---------------|
| ATK     | +5            |
| DEF     | +3            |
| EVA     | +3            |
| LCK     | +2            |
| Max HP  | +10           |

XP threshold scales by `neededXP *= 1.2` each level.

### Shop

Before the first battle, you visit **Lucifer's Deals**. You can purchase one item type (in any quantity, if you have the funds):

| Item          | Effect                          | Cost     |
|---------------|---------------------------------|----------|
| Exit Shop     | Skip purchasing                 | Free     |
| Life Essence  | Restores 1/3 of max HP          | 500 UC   |
| Hellfire Stew | Increases ATK by 1.5 (1 battle) | 1000 UC  |

You start with 2500 UC.

---

## Project Structure

```
/
├── User.hpp      # Class declaration, public interface, private helpers
├── User.cpp      # All method implementations
└── main.cpp      # Game entry point, game loop
```

---

## Building and Running

Requires a C++17 or later compiler.

```bash
# Compile
g++ -std=c++17 -o rpg main.cpp User.cpp

# Run
./rpg
```

---

## What I Learned

- Designing a class (`User`) that serves dual purpose — representing both the player and enemies — and the tradeoffs that come with that decision
- Using vectors to manage dynamic data like inventory and enemy pools
- Implementing randomized stat scaling so that enemies feel progressively harder without being hardcoded
- Structuring a game loop with multiple states (setup, shop, battle, continue/quit)
- Writing helper functions to eliminate repeated logic (enemy stat application, level-offset rolling)
- Balancing gameplay through formula-based damage and probability-driven outcomes

---

## Potential Improvements

- Add EVA to dodge calculations in combat
- Implement boss encounters (Cerberus, The High Priest, Archangel Michael) — stubs are present in the code
- Add item usage during combat (inventory system is in place but not yet connected to battle)
- Support multiple realms in a single run with realm transitions
- Separate player and enemy into distinct classes to improve encapsulation
