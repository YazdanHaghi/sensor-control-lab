# Learning log

## 2026-12-05 · C fan controller

Starting OFF with valid samples and thresholds of 20 and 25, I predicted these states before implementation.

| Temperature | Predicted state | Reason |
| --- | --- | --- |
| 24 | OFF | Between the thresholds, so it holds OFF. |
| 26 | ON | At or above the upper threshold, so it switches ON. |
| 23 | ON | Between the thresholds, so it holds ON. |
| 19 | OFF | At or below the lower threshold, so it switches OFF. |

The gap between the two thresholds keeps small temperature changes from repeatedly switching the fan.

### Implementation and baseline

The untouched starter passed 6 of 12 behavior checks. Its unconditional `return current` failed all six checks that expected a state change, including the exact lower and upper thresholds. The new implementation handles invalid samples and `low >= high` first, then uses inclusive comparisons at both thresholds. Between them it holds the current state.

### C verification

The `gcc` found first on PATH failed to launch with `{Illegal System DLL Relocation}`. The run below used MSYS2 UCRT64 GCC 16.1.0 and Ninja 1.13.2.

Reproduction from the repository root in PowerShell

```powershell
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
$env:CC = 'C:/msys64/ucrt64/bin/gcc.exe'
$env:CMAKE_GENERATOR = 'Ninja'
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
.\build\test_fan_control.exe
```

Actual CTest and test executable output

```text
Test project C:/Users/Yazdan/.codex/visualizations/2026/11/13/01a1d758-fea2-7c53-a9c1-2dc03c775c1f/portfolio/sensor-control-lab/build
    Start 1: fan_control_behavior
1/1 Test #1: fan_control_behavior .............   Passed    0.01 sec

100% tests passed, 0 tests failed out of 1

Total Test time (real) =   0.01 sec
12/12 behavior checks passed
```

An additional local probe checked the four-sample sequence and every integer from 20 through 25 from both starting states.

```text
Sequence 24, 26, 23, 19 from OFF: OFF -> ON -> ON -> OFF
12/12 boundary and hold checks passed (20-25, both starting states)
```

## 2026-12-17 · Fan controller synthesis

The Vivado 2026.1 project targeted the Zynq-7020 (`xc7z020clg400-1`) with [fan_controller](rtl/fan_controller.vhd) as the top entity. The default thresholds were 20 and 25. Synthesis and implementation completed, and Vivado routed all 16 routable nets with zero routing errors.

### Resource use

| Resource | Synthesized | Implemented | Available |
| --- | ---: | ---: | ---: |
| Slice LUTs | 4 | 4 | 53,200 |
| Flip-flops | 1 | 1 | 106,400 |
| Block RAM tiles | 0 | 0 | 140 |
| DSPs | 0 | 0 | 220 |

The schematic confirmed the one-bit state prediction. The controller compares the eight temperature bits without storing the sample. The four LUTs implement the decision logic. Two of them drive the data and clock-enable inputs of `state_reg`, the single FDRE flip-flop. Its output drives `fan_on` through an output buffer. The other cells are 11 input buffers and one global clock buffer.

### Timing observation

The [clock constraint](fpga/fan_controller_constraints.xdc) sets `sys_clk` to 10 ns (100 MHz). Vivado reported 4.500 ns of worst pulse-width slack. Setup and hold slack both displayed `inf`.

**Check Timing** flagged 10 inputs without input delays (`temperature[7:0]`, `sample_valid` and `reset`) and one output without an output delay (`fan_on`). With no external timing requirements, zero failing endpoints cannot establish that the interface works at 100 MHz.

The routed design also flagged missing pin locations and I/O standards for all 12 ports, including the clock. A board build needs those assignments and timing constraints based on the actual interface. No bitstream was generated.
