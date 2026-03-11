# 🚦 Smart Traffic Control Simulator (C++20)

A multithreaded console simulation of urban intersections with adaptive traffic lights and emergency vehicle priority.

## Build & Run
```bash
mkdir build && cd build
cmake ..
make
./simulator
```

## Key Features
- **OOP Design** – classes for `Vehicle`, `TrafficLight`, `Intersection`, `SimulationEngine`.
- **Concurrency** – each intersection runs in its own thread.
- **Adaptive Logic** – traffic lights switch based on elapsed time; easy to extend to queue‑length heuristics.
- **Emergency Priority** – emergency vehicles bypass queues.

## Extend Ideas
- Add GUI with SFML / Qt to visualize traffic.
- Plug in a Genetic Algorithm or RL agent for light timing.
- Log statistics (avg wait time, throughput) to CSV.