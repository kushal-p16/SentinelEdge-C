# SentinelEdge-C — Embedded Sensor Monitoring & Fault Detection in C

A small embedded-style C project that monitors a sensor stream (simulated
temperature readings), smooths noise with a moving average over a circular
(ring) buffer, and raises WARNING / FAULT states when thresholds are crossed.

## Why this project (embedded concepts covered)
- **C programming**: structs, enums, header/source separation, `const` correctness
- **Pointers & memory management**: dynamic allocation with `malloc`/`free`,
  null checks, no memory leaks (every init has a matching free)
- **Arrays & data structures**: fixed-capacity ring buffer — O(1) insert,
  oldest sample overwritten, no shifting (standard in firmware)
- **Embedded fundamentals**: threshold-based fault detection, moving-average
  filtering, status state handling; readings are simulated so the same logic
  can later take ADC / I2C / UART input on a microcontroller
- **Debugging & testing**: compiler warnings enabled (`-Wall -Wextra`),
  assert-based unit tests for buffer wrap-around and fault logic

## Build & run
```bash
make            # builds ./sentinel and ./test_runner
./sentinel      # run the simulated temperature monitor
./test_runner   # run unit tests
```

## Structure
- `src/ring_buffer.h/.c` — circular buffer (data structure core)
- `src/sensor_monitor.h/.c` — moving average + WARNING/FAULT logic
- `src/main.c` — simulated sensor stream demo
- `tests/test_main.c` — unit tests

## Interview talking points
1. Why a ring buffer? Constant memory, O(1) push, ideal for continuous
   sensor data on memory-limited microcontrollers.
2. Why moving average? Single noisy readings should not trigger false faults.
3. Memory safety: every `malloc` is checked and freed; buffer owns its storage.
4. Next steps on hardware: replace simulated readings with ADC sampling on
   ESP32/Arduino, add UART logging and a watchdog timer.
