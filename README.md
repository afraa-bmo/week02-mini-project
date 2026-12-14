# Week 02 Mini Project: Temperature Conversion App

A C++ terminal program that converts temperatures between Celsius and Fahrenheit.
EECE 2140, Mini Project 01, Part B.

## Setup
Requires `g++` with C++17 support and `git`. On Ubuntu:

```bash
sudo apt update
sudo apt install build-essential git gdb
git clone https://github.com/afraa-bmo/week02-mini-project.git
cd week02-mini-project
```

## Input/output contract
The program reads **one line** from standard input: a direction code and a temperature,
separated by whitespace.

```
<DIRECTION> <TEMPERATURE>
```

| Direction | Meaning | Formula |
|-----------|---------|---------|
| `C2F` | Celsius → Fahrenheit | `F = C * 9 / 5 + 32` |
| `F2C` | Fahrenheit → Celsius | `C = (F - 32) * 5 / 9` |

Exactly one line is printed:

| Situation | Output |
|-----------|--------|
| Valid `C2F` conversion | `Result: <value> F` |
| Valid `F2C` conversion | `Result: <value> C` |
| Direction is not `C2F` or `F2C` (temperature is numeric) | `Unsupported direction` |
| Temperature missing or not a number, or extra values after the temperature | `Invalid input` |

Rules:
- Direction codes are case-sensitive (`c2f` is unsupported).
- Values are printed with the default `std::cout` format (up to 6 significant digits, no trailing zeros), so `32.0` prints as `32`.
- Input validity is checked first: `K2C abc` prints `Invalid input`, not `Unsupported direction`.
- The program always exits with status 0; the result is communicated by the printed text.

## Acceptance tests
| # | Input | Expected output | Why |
|---|-------|-----------------|-----|
| 1 | `C2F 0` | `Result: 32 F` | Required: 0 C → 32 F |
| 2 | `F2C 32` | `Result: 0 C` | Required: 32 F → 0 C |
| 3 | `K2C 100` | `Unsupported direction` | Required: unsupported direction |
| 4 | `C2F abc` | `Invalid input` | Edge case: non-numeric temperature |
| 5 | `C2F -40` | `Result: -40 F` | Edge case: negative temperature (−40 is the same on both scales) |
| 6 | `F2C 212` | `Result: 100 C` | Boiling point of water |
| 7 | `C2F 10 20` | `Invalid input` | Edge case: extra input after the temperature |

Each test is a pair `tests/inputN.txt` / `tests/expectedN.txt`. `test.sh` runs every pair it
finds, so adding a test only needs two new files.

## Build and test

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/app
echo "C2F 100" | ./build/app        # Result: 212 F
bash test.sh                        # compile + run all tests
```

Expected output of `bash test.sh`:

```
Test 1 passed
...
Test 7 passed
All acceptance tests passed (7 tests)
```

`test.sh` uses `set -eu`, so it stops with a nonzero exit code at the first failing test and
prints the `diff -u` of expected vs. actual output.

## Continuous integration
`.github/workflows/cpp.yml` runs `bash test.sh` on Ubuntu for every push and pull request.
As required, the workflow was deliberately broken once (by editing an expected-output file)
to confirm it turns red, then fixed so it is green again.

## Design decisions
- **Direction codes `C2F` / `F2C`** instead of single letters make the direction explicit and unambiguous.
- **Validate before computing**: both values must be read and no extra tokens may follow, mirroring the Part A pattern `if (!(std::cin >> a >> b) || ...)`.
- **Separate error messages** for malformed input and for an unknown direction, so the user knows what to fix.
- **Data-driven test runner**: `test.sh` loops over `tests/input*.txt` instead of listing each test, and fails if no tests are found.

## Limitations
- Only Celsius and Fahrenheit are supported (no Kelvin).
- Temperatures below absolute zero (−273.15 °C / −459.67 °F) are not rejected.
- Output precision is fixed at the `std::cout` default; very large or very precise values may be shown in scientific notation or rounded.
- Partly numeric input such as `C2F 12abc` is read as `12` followed by the extra token `abc`, and is rejected as `Invalid input`.
- Only the first line of input matters in practice; the program reads tokens, not lines.

## AI-use disclosure
This project was written with the help of Claude (Anthropic) running in Claude Code. The AI
drafted `src/main.cpp`, the test fixtures, `test.sh`, the workflow, and this README from the
assignment handout. I reviewed every file, ran `bash test.sh` locally, confirmed the deliberate
CI failure and fix, and am responsible for the submitted work.
