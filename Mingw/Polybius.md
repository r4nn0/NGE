# POLYBIUS — Game Design Document (Early Draft)

## 1. Project Overview

This is a first-person psychological mystery game built in a custom OpenGL engine. The experience begins as a simple retro-style arcade game and gradually evolves into a reality-breaking narrative set inside a haunted arcade environment.

The game blends:
- Retro arcade aesthetics
- First-person exploration
- Environmental storytelling
- Puzzle-based progression
- Time-loop structure
- Meta-narrative elements that interact with the player indirectly

The core goal is not mechanical complexity, but **psychological immersion and discovery**.

---

## 2. Core Design Philosophy

The game is built around three pillars:

### 2.1 Mystery over Explanation
The game avoids explicit exposition. Players are expected to interpret meaning from patterns, environment changes, and subtle narrative cues.

### 2.2 Understanding over Difficulty
Puzzles are not designed to be mechanically hard. Instead, they are structured around insight, observation, and reinterpretation of familiar elements.

The intended player experience is:
> “I can’t believe I figured that out.”

not:
> “That was difficult.”

### 2.3 The Arcade as a Living System
The arcade environment behaves like an evolving system that reacts subtly across loops. It is the primary “character” of the game.

---

## 3. Core Gameplay Structure

### Phase 1 — The Arcade Game Layer
- Player begins inside a retro-style 2D arcade experience
- Presentation resembles early console or arcade aesthetics
- Gameplay appears self-contained and simple

### Transition Event
- Camera pulls back to reveal the player is inside a physical arcade cabinet
- Perspective shifts into first-person exploration
- The world expands beyond the initial “game”

### Phase 2 — The Arcade Reality
- Player explores a surreal arcade environment
- NPC presence gradually diminishes or changes across loops
- A central figure (the arcade manager) provides guidance and puzzle structure

### Phase 3 — The Loop System
- Events reset after completion or failure
- Each loop introduces subtle environmental changes
- Information accumulates across loops rather than resetting entirely

---

## 4. Puzzle Structure

### Total Puzzles: 8

The number of puzzles is intentionally tied to an underlying hidden structure that players may or may not discover.

The puzzles are designed as a single interconnected system rather than isolated challenges. Each puzzle reveals a small truth about the world.

### Puzzle Design Principles
- No reliance on obscure item hunting
- Solutions are based on observation and reinterpretation
- Each puzzle introduces a new rule about the arcade system
- Earlier environments contain relevant information for later puzzles

### Suggested Progression Themes
Each puzzle reveals a conceptual layer:

1. Perception of reality
2. Observation and change
3. Hidden inconsistencies
4. Identity and memory
5. System behavior of the arcade
6. The nature of the loop
7. The role of the manager
8. The final contradiction and escape condition

---

## 5. Hidden Structure: “POLYBIUS”

Across the eight puzzles, a hidden pattern forms:

- Each puzzle corresponds to one letter in a larger underlying structure
- The game never explicitly informs the player of this connection
- Players may discover it only through careful observation or post-game analysis

The structure is:

P O L Y B I U S

This is not required for progression, but acts as an embedded thematic layer that reinforces the mystery of the arcade.

---

## 6. Narrative Structure

### The Arcade Manager
- Acts as guide, puzzle distributor, and narrative anchor
- Provides clues but not full truths
- Maintains consistency in rules, but omits critical context

The manager is intentionally ambiguous:
- May appear helpful
- May appear manipulative depending on interpretation
- Serves as a reflection of the system itself rather than a purely antagonistic figure

---

## 7. Loop Evolution System

Each loop introduces controlled variations:

Examples:
- Objects shift positions subtly
- Certain machines appear or disappear
- Environmental details change without explanation
- Player-facing information may contradict previous loops

The goal is to create uncertainty about what is stable in the world.

---

## 8. Psychological Horror Design

The horror in the game is not based on jump scares, but on:

- Inconsistency of memory
- Environmental contradiction
- Player uncertainty
- Repeated familiarity with subtle changes
- System awareness (game reacting to player progression)

The arcade itself functions as an observing entity.

---

## 9. Player Knowledge Progression

The player’s understanding evolves in layers:

1. Initial belief: simple arcade game
2. Recognition: physical arcade environment exists
3. Discovery: loop structure exists
4. Suspicion: environment is adaptive
5. Understanding: arcade is a controlled system
6. Final interpretation: escape requires reinterpretation of rules

---

## 10. Endings Design

The game avoids explicit moral labeling of outcomes.

Instead, endings are based on interpretation and choice:

- One ending focuses on factual discovery
- One ending focuses on escape
- One hidden interpretation emerges from replay awareness

Endings are designed to encourage discussion rather than provide definitive conclusions.

---

## 11. Interaction Design

Core systems required:

### Player Interaction
- First-person movement
- Simple object interaction via raycasting
- Context-based triggers

### World Collision
- Simplified AABB collision system
- Trigger volumes for scripted events
- No full physics simulation required

### System Behavior
- Save/load state tied to loop progression
- Environment state tracking across iterations

---

## 12. Technical Direction

Engine is built in OpenGL with focus on:

- Lightweight rendering pipeline
- Dynamic lighting for atmosphere
- Subtle post-processing (CRT-like distortion, flicker effects)
- Modular entity system for arcade objects

Priority systems:
1. Camera system
2. Collision system (AABB)
3. Raycasting interaction
4. Trigger volumes
5. Basic lighting system
6. Loop state manager

---

## 13. Visual Direction

Art direction prioritizes atmosphere over realism:

- Low-poly geometry
- Strong lighting contrast
- CRT-inspired visual distortion
- Minimal but deliberate textures
- Emphasis on silhouette readability

The arcade environment is the main visual focus and should be highly detailed compared to characters.

---

## 14. Audio Direction

Audio plays a critical role in immersion:

- Ambient arcade hum
- Subtle audio distortion during loops
- Sparse music usage
- Reactive sound cues tied to environmental changes
- Silence used as a tension tool

---

## 15. Development Strategy

### Recommended Approach

- Build core engine systems first
- Implement movement, collision, and interaction early
- Create one fully playable arcade environment before expanding content
- Add loop system after baseline gameplay is stable
- Design puzzles iteratively rather than all at once

### Asset Strategy

- Use placeholder models during early development
- Focus on gameplay and systems first
- Replace or refine visuals later

---

## 16. Core Principle Summary

The success of the game depends on:

- Environmental storytelling
- Subtle systemic changes across loops
- Player-driven interpretation
- Discovery of hidden structure (POLYBIUS)
- Strong atmosphere over complexity

The arcade is not just a setting — it is the main entity the player is interacting with.