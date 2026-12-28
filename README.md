# Wearable Sensor Data Processor

A C-based simulation of a wearable heart-rate sensor that calculates a moving average as each sample is processed.

## Features

- Fixed-size ring buffer retaining the 10 most recent samples
- Automatic replacement of the oldest sample when the buffer is full
- Constant-time (O(1)) running-sum updates
- Sample-count validation and protection against division by zero
- Automated tests using assertions and CTest

## Project Structure

| File | Purpose |
| --- | --- |
| main.c | Sensor simulation and output |
| ring_buffer.h / .c | Ring buffer data structure and implementation |
| sensor_utils.h / .c | Validation and calculation utilities |
| test_sensor.c | Automated tests |
| CMakeLists.txt | Build and test configuration |

## Build and Run

Requires a C17-compatible compiler and CMake.

```bash
cmake -S . -B cmake-build-cli -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-cli
./cmake-build-cli/sensor_processor
```

## Run Tests

```bash
ctest --test-dir cmake-build-cli --output-on-failure
```

## Example Output

```text
Sample 12: 83 bpm | Moving average: 78.5 bpm
Stored Samples: 10
Stored Total: 785
Stored Average: 78.5 bpm
```

## Limitations and Future Work

The current version uses predefined, simulated heart-rate data rather than a physical sensor. Future improvements include real sensor interfaces, broader input validation, and additional boundary tests.