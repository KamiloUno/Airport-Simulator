# Airport Simulator

**Airport Simulator** is a turn-based, console C++ program that simulates how an airport handles **landings and takeoffs** on multiple runways with limited capacity. The simulation can run with **random events** and **dynamic weather**, and it visualizes runway load with a simple text progress bar.

---

## Features

- **Multiple runways** (user-defined count and size).
- **Runway capacity system**:
  - each plane has a size,
  - runways fill up as planes land and free up when planes take off,
  - occupancy is shown as a **percentage + bar** (`====----`).
- **Events**
  - **Landing**: tries to place a plane on the first available, non-blocked runway with enough free space.
  - **Takeoff**: removes (typically) the last landed plane from occupied runways and frees capacity.
  - **Technical blockade**: randomly blocks a runway for a few turns (landing/takeoff on that runway is skipped).
- **Weather effects**
  - **Clear**: no effect
  - **Rain**: increases runway usage (delays / higher load)
  - **Storm**: reduces runway capacity
- **Interactive simulation loop**
  - continue/stop after each turn
  - optional **log saving** to `symulacja_log.txt`
- Two configuration modes:
  - manual input
  - load from file

<img width="1173" height="425" alt="image" src="https://github.com/user-attachments/assets/fce68cc3-6aef-41a0-964f-e50e3d1774c2" />

## Configuration

When you start the program you choose:
1. **Manual setup** (you enter values in the console), or  
2. **Load from file** (you provide a filename).

Required values:
- number of runways
- runway size (100–500)
- random events on/off (1/0)
- number of turns

## Project Files

- `SymulatorLotniska.cpp` — program entry (`main()`), starts the simulator
- `lotnisko.h` — class declarations
- `lotnisko.cpp` — implementation (runways, planes, events, weather, simulation loop)

---

## Notes

- The simulation prints current turn, current weather, and the status of each runway.
- The project includes a custom template linked-list (`List<T>`) used internally to store runways, events, and aircraft.
