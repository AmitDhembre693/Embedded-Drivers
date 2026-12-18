# TLE75620 Output Driver — Host-Testable Demo

> **Demonstration scaffold only.** This project demonstrates a portable C driver structure and x86 unit testing. The transport callback is mocked. It does not implement or verify the TLE75620 datasheet SPI frame protocol and must not be connected to real hardware as-is.

## Features
- C99 driver API
- Output-channel bit masks
- Enable/disable one channel while preserving other channel states
- Hardware-independent transport callback
- Mock transport and host-side unit test
- CMake build and GitHub Actions workflow

## Output bit mapping used by this demo
The mapping below follows the provisional mapping used in this example and must be verified against the exact device datasheet before hardware use.

| Channel | Mask |
|---|---:|
| TSL_FR | `0x80` |
| TSL_FL | `0x40` |
| TSL_RR | `0x20` |
| TSL_RL | `0x10` |
| LICENSE | `0x08` |
| TAIL | `0x04` |
| STOP | `0x02` |

Bit 0 is unused in this demo.

## Build and test on x86
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With GCC directly:
```bash
gcc -std=c99 -Wall -Wextra -Werror -pedantic \
  -I Inc Src/DrvTLE75620.c Test/mock_transport.c Test/test_tle75620.c \
  -o test_tle75620
./test_tle75620
```

## Porting to a real MCU
Implement `write_output_register()` using the project's SPI abstraction and the verified TLE75620 datasheet command/response sequence. Confirm register address, frame encoding, response pipeline, startup sequence, diagnosis, timing and output mapping from the datasheet. Do not copy the mock transport into production hardware code.

## Repository contents
- `Inc/DrvTLE75620.h` — public API and channel masks
- `Src/DrvTLE75620.c` — portable output-state logic
- `Test/mock_transport.c` — simulated register transport
- `Test/mock_transport.h` — mock transport interface
- `Test/test_tle75620.c` — host unit test
- `.github/workflows/host-build.yml` — automatic x86 build/test
- `CMakeLists.txt` — host build configuration
