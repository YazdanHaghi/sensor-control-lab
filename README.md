# Sensor control lab

**Status.** The C implementation passes its behavior checks. The VHDL exercise is pending. See the [learning log](LEARNING_LOG.md) for the C results.

Build a small controller that switches a fan on when a temperature reaches an upper threshold and switches it off when the temperature reaches a lower threshold. Using two thresholds prevents rapid switching near a single threshold.

## Specification

- Temperatures and thresholds are unsigned 8-bit values, 0-255. They are abstract sample units for this exercise.
- The default lower threshold is 20; the upper threshold is 25.
- At or above the upper threshold, the next state is ON.
- At or below the lower threshold, the next state is OFF.
- Between the two thresholds, retain the current state.
- An invalid sample retains the current state.
- The C function retains the current state for an invalid configuration (`low >= high`).
- VHDL thresholds are generics. An invalid configuration must fail its elaboration/simulation assertion.
- The VHDL module updates on each rising clock edge. Its active-high synchronous reset sets the state to OFF and takes priority over the sample.

## Your first task

Open `c/src/fan_control.c` and implement `fan_next_state` from the rules above.

Before coding, predict the fan states for temperatures **24, 26, 23, 19**, starting OFF, with all samples valid and thresholds 20/25. Write your predictions in `LEARNING_LOG.md`.

Then run the C tests. For a failure, explain which rule it checks before changing your code. The untouched starter is expected to fail the behavior checks.

## Milestones

1. Predict the four states and explain why two thresholds are useful.
2. Implement the C function and pass all 12 cases.
3. Implement the VHDL clocked process in `rtl/fan_controller.vhd`.
4. Run the VHDL testbench and inspect a waveform. Explain when the output changes relative to the clock edge.
5. Add one new test yourself and document one debugging lesson.

## C build and test

Requirements: a working C17 compiler, CMake and a compatible build tool.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

For a Visual Studio multi-configuration build, add `--config Debug` to the build command and `-C Debug` to CTest.

## VHDL simulation

From this repository root, with GHDL installed:

```sh
ghdl -a --std=08 rtl/fan_controller.vhd tb/tb_fan_controller.vhd
ghdl -e --std=08 tb_fan_controller
ghdl -r --std=08 tb_fan_controller --assert-level=error --wave=fan_controller.ghw
```

The untouched VHDL starter is expected to fail when the testbench first expects the fan to switch ON. A successful simulation is evidence of the specified behavior, not of physical-board operation or timing closure.

## Verification status at preparation

- Specification, C test cases and VHDL testbench prepared.
- No passing C or VHDL test run is claimed.
- The installed local GCC failed to launch; GHDL was not available in PATH. Toolchain setup is a separate first-session task.
- No board validation has been performed.
- No GitHub publication has been performed. Repository access needs to be restored first.

## References

- [GHDL simulation quick start](https://ghdl.github.io/ghdl/quick_start/simulation/index.html)
- [CMake CTest documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
