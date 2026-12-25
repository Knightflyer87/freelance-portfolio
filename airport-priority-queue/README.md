# Airport Priority Queue Simulator

An academic C++20 data structures project: a console simulator for prioritizing airport landing and takeoff requests. It is not a real-world air traffic control or safety system.

## Features
- Custom dynamically resized binary max-heap with insertion, extraction and priority updates.
- Register, inspect, edit and cancel landing/takeoff requests; prioritize emergency and low-fuel cases using illustrative scoring.
- Track 15 simulated runways, suggest an alternate, flag equal-time runway conflicts, and apply schedule delays.
- Save and reload pending flights in a text file; maintain a completion history.

## Build and run
```sh
cmake -S . -B build
cmake --build build
./build/airport_queue
```
Or compile directly: `g++ -std=c++20 main.cpp Flight.cpp PriorityQueue.cpp Filehandling.cpp RunwayManager.cpp Staff.cpp -o airport_queue`.

Use dummy staff details and sample flights. Files are created in the working directory. The staff prompt is a simulation, not authentication.

## Implementation notes
Heap insertion and top extraction are O(log n) (resizing occasionally costs O(n)); selection by operation type is O(n), and pairwise schedule checks are O(n²).

The portfolio revision preserves the original academic design with targeted fixes for startup persistence, emergency flag storage, time formatting and validation. The new text format is incompatible with the old generated data format. Do not reuse the original runtime files.

Smoke-tested with a C++20 compiler: registering two flights, prioritizing an emergency, applying a 25-minute delay, saving/reloading, processing a landing, and viewing operation history.

Limitations: simplified scoring, single-token airline/staff names, basic input handling, and runway occupancy is session-only with no automatic release workflow. No real-world airport operations should rely on this software.
