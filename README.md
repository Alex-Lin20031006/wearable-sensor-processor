# Wearable Sensor Data Processor

**C17 · Embedded data structures · Interactive host simulation · Automated testing**

A firmware-oriented C project that continuously accepts simulated heart-rate readings from the console and calculates a rolling average over the latest 10 valid samples. It models bounded storage, input validation, and constant-time data processing without requiring physical hardware.

## What I implemented

- Fixed-capacity ring buffer with automatic replacement of the oldest sample.
- O(1) insertion and moving-average calculation using a running sum.
- Continuous console input with a validated integer range of 1–250 bpm (a project-defined range, not a clinical standard).
- Rejection of malformed, out-of-range, overflowing and overlong text input.
- A quit command (`q`) and final statistics for stored samples.
- Modular implementation and assertion-based unit tests registered with CTest.

## Data flow

```mermaid
flowchart TD
    A[Read input line] --> B{Complete line?}
    B -->|No| C[Discard remainder and reject]
    C --> A
    B -->|Yes| D{Quit command?}
    D -->|Yes| H[Final statistics]
    D -->|No| E{Valid heart rate?}
    E -->|No| F[Reject input]
    F --> A
    E -->|Yes| G[Update ring buffer and moving average]
    G --> A
```

The buffer maintains a write index, sample count, and running sum. When full, it subtracts the oldest sample before adding its replacement. Invalid inputs do not modify the buffer.

## Build and run

Requires a C17-compatible compiler and CMake 3.25 or newer.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/sensor_processor
ctest --test-dir build --output-on-failure
```

Alternatively, open the project in CLion. Run `sensor_processor` for the interactive simulation or `All CTest` for registered tests.

## Example

```text
Sensor system started!
Enter heart rate (or q to quit): 78
Sample: 78 bpm | Moving average: 78.0 bpm
Enter heart rate (or q to quit): abc
Invalid heart rate.
Enter heart rate (or q to quit): 90
Sample: 90 bpm | Moving average: 84.0 bpm
Enter heart rate (or q to quit): q
Stored Samples: 2

Stored Total: 168
Stored Average: 84.0 bpm
```

## Verification

| Test | Expected result |
| --- | --- |
| 78, abc, 90, q | 2 stored samples, sum 168, mean 84.0 |
| Samples 72 through 83, then q | Latest 10 retained, sum 785, mean 78.5 |
| Overlong numeric prefix followed by invalid text | Entire line rejected; no partial sample stored |
| No valid samples | No division by zero |
| Parser unit tests | Valid and invalid inputs, boundaries, overflow and null pointers |
| Ring buffer unit tests | Initialization, insertion, capacity and wraparound |

Interactive cases were exercised in CLion during development. The registered CTest test executable also passed.

## Source layout

| File | Purpose |
| --- | --- |
| `main.c` | Interactive acquisition, validation workflow and reporting |
| `ring_buffer.h`, `ring_buffer.c` | Fixed-capacity buffer and running sum |
| `sensor_utils.h`, `sensor_utils.c` | Parsing and numerical utilities |
| `test_sensor.c` | Assertion-based unit tests |
| `CMakeLists.txt` | Build targets and CTest registration |

## Limitations and next steps

This is a host-side simulation using text input, not a physical wearable or a medical device. No physiological measurement, real-time scheduling, hardware integration or medical validation has been performed.

Next: automate interactive regression tests, add randomized reference-model checks, and integrate a real sensor with documented timing, communication and power measurements.