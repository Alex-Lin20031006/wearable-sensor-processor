# Wearable Sensor Data Processor

**C17 · Embedded data structures · Host simulation · Automated testing**

A small firmware-oriented project that processes simulated heart-rate readings and calculates a ten-sample moving average. It models the bounded memory and constant-time update behavior useful in wearable-device firmware, without requiring hardware.

**Status:** Working host simulation with tests. No physical sensor, microcontroller, medical validation, interrupt-driven acquisition or real-time scheduling is implemented.

## What I built

- A fixed-capacity ring buffer that retains the latest 10 readings, overwriting the oldest when full.
- A running sum: adding a sample and calculating the rolling mean are both **O(1)** in the number of samples; buffer storage is fixed at ten integer readings.
- Modular C code separating the simulation, ring buffer and validation/average utilities.
- An assertion-based test executable registered with CTest.

## Design

```mermaid
flowchart LR
    A[Predefined BPM samples] --> B[Validate requested count]
    B --> C[Push into fixed-size ring buffer]
    C --> D[Update running sum and count]
    D --> E[Compute mean for nonempty buffer]
    E --> F[Console output]
```

`RingBuffer` stores a ten-element array, a write index, a count, and a running sum. When full, the implementation subtracts the sample being overwritten, adds the replacement, and advances the index modulo 10. When not full, the count grows. The mean uses floating-point division. The API documents that the caller must ensure `count > 0` before calling `calculate_average`; the demo calculates the mean only after a valid insertion.

## Build and run

Requires a C17-compatible compiler and CMake 3.25 or newer (macOS/Linux shown).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/sensor_processor
ctest --test-dir build --output-on-failure
```

Open the repository in CLion to run the `sensor_processor` and `sensor_tests` targets. A direct-compiler alternative on macOS/Linux:

```bash
cc -std=c17 -Wall -Wextra -Wpedantic -Werror main.c ring_buffer.c sensor_utils.c -o /tmp/sensor_processor
/tmp/sensor_processor
cc -std=c17 -Wall -Wextra -Wpedantic -Werror test_sensor.c ring_buffer.c sensor_utils.c -o /tmp/sensor_tests
/tmp/sensor_tests
```

## Example output and validation

The simulation processes 12 samples (72–83 bpm); only the most recent ten (74–83) remain.

```text
Sample 10: 81 bpm | Moving average: 76.5 bpm
Sample 11: 82 bpm | Moving average: 77.5 bpm
Sample 12: 83 bpm | Moving average: 78.5 bpm
Stored Samples: 10

Stored Total: 785
Stored Average: 78.5 bpm
```

Both executables were independently compiled with strict C17 warnings and run against the checked-in source. The demo produced the output above; the test executable printed `All tests passed!`. CTest also registers one test command, `sensor_tests` (CMake was not available in the independent recheck environment).

| Test area | Covered |
| --- | --- |
| Sample-count validation | Negative, zero, valid, capacity, above capacity |
| Mean | Single sample, integer result, fractional result |
| Utility accumulator | Sum and count updates |
| Ring buffer | Empty initialization, first insert, full buffer, index wrap and two consecutive overwrites |

## Source layout

| File | Purpose |
| --- | --- |
| [main.c](main.c) | Fixed-input sensor simulation and console output |
| [ring_buffer.h](ring_buffer.h), [ring_buffer.c](ring_buffer.c) | Bounded buffer structure and O(1) update |
| [sensor_utils.h](sensor_utils.h), [sensor_utils.c](sensor_utils.c) | Sample count, average, accumulator utilities |
| [test_sensor.c](test_sensor.c) | Self-checking assertions |
| [CMakeLists.txt](CMakeLists.txt) | Two build targets and CTest registration |

## Next steps

- Accept and validate streamed input rather than hard-coded samples.
- Define valid measurement ranges and handle arithmetic overflow, empty-buffer queries, and invalid pointers explicitly.
- Add multi-wrap and randomized reference-model checks.
- Integrate actual sensor hardware only after host behavior is independently validated; measure timing and power on the target device.
