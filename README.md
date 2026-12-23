# Sensor control lab

**Status.** The C implementation passed 18 behavior checks and a 24-sample sequence. The VHDL testbench passed all nine scenarios. See the [learning log](LEARNING_LOG.md) for the C exercise and FPGA results.

The controller switches a fan ON when a temperature reaches an upper threshold and switches it OFF when the temperature reaches a lower threshold. The gap between the thresholds prevents rapid switching when readings fluctuate.

## Specification

- Temperatures and thresholds are unsigned 8-bit values from 0 to 255. They are abstract sample units.
- The default lower threshold is 20 and the upper threshold is 25.
- At or above the upper threshold, the next state is ON.
- At or below the lower threshold, the next state is OFF.
- Between the thresholds, the controller retains the current state.
- An invalid sample retains the current state.
- In C, an invalid configuration (`low >= high`) retains the current state.
- In VHDL, thresholds are generics. An assertion requires the lower threshold to be less than the upper threshold.
- The VHDL controller updates on each rising clock edge. An active-high synchronous reset sets the state to OFF and takes priority over the sample.

## Practice exercise

Starting OFF, predict the fan state after each valid reading in this sequence: **24, 26, 23, 19**. Use thresholds of 20 and 25. Record your prediction in `LEARNING_LOG.md`, then trace the same sequence through `fan_next_state` in `c/src/fan_control.c`.

For the VHDL version, use the testbench and waveform to explain when the state changes relative to the rising clock edge.

## C build and test

A working C17 compiler, CMake, and a compatible build tool are required. Run these commands from the repository root.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

For a Visual Studio multi-configuration build, add `--config Debug` to the build command and `-C Debug` to CTest.

`fan_control_behavior` checks individual transitions, including readings just inside the deadband and invalid readings at both thresholds. `fan_control_sequence` feeds each actual fan state into the next sample and checks it against the saved expectation.

### Reusable sample vectors

[The sample sequence](vectors/fan_sequence.txt) starts with the fan OFF and uses thresholds of 20 and 25. Each line contains three space-separated decimal values in order: temperature, sample validity (`0` for invalid, `1` for valid), and expected fan state after the sample (`0` for OFF, `1` for ON). The first four rows match the practice exercise.

To replay the sequence in a VHDL testbench, reset the controller to OFF before the first row, release reset, and apply one row per rising edge. The existing VHDL testbench checks reset priority separately.

## VHDL simulation

Run this block in PowerShell from the repository root. If GHDL is installed outside `PATH`, set `$ghdl` to the full path to `ghdl.exe`.

```powershell
$ghdl = 'ghdl'
New-Item -ItemType Directory -Force -Path 'build/vhdl' | Out-Null

& $ghdl -a --std=08 --workdir=build/vhdl rtl/fan_controller.vhd tb/tb_fan_controller.vhd
if ($LASTEXITCODE -ne 0) { throw 'VHDL analysis failed.' }

& $ghdl -e --std=08 --workdir=build/vhdl tb_fan_controller
if ($LASTEXITCODE -ne 0) { throw 'Testbench elaboration failed.' }

& $ghdl -r --std=08 --workdir=build/vhdl tb_fan_controller --assert-level=error --wave=build/vhdl/fan_controller.ghw
```

GHDL reported `All VHDL behavior checks passed` and stopped at 86 ns. The waveform is saved in `build/vhdl/fan_controller.ghw`.

- The valid reading reached 25 at 16 ns. The fan turned ON at the next rising edge, at 25 ns.
- Reset went high at 66 ns with a valid reading of 30. The fan turned OFF at the next rising edge, at 75 ns.

## FPGA build

Vivado 2026.1 synthesized and routed the controller for the Zynq-7020 (`xc7z020clg400-1`). The implementation used **4 LUTs, 1 flip-flop, 0 block RAMs and 0 DSPs**. The clock target was 100 MHz. The external interface still needs timing constraints. See the [learning log](LEARNING_LOG.md#2026-12-17--fan-controller-synthesis) for the results.

To reproduce the Vivado project from source, follow these steps.

1. Create an RTL project targeting `xc7z020clg400-1`. Choose VHDL as the target language.
2. Add [fan_controller.vhd](rtl/fan_controller.vhd) as a design source and set `fan_controller` as the top entity. Keep the testbench in the simulation sources if you add it.
3. Add [fan_controller_constraints.xdc](fpga/fan_controller_constraints.xdc) as a constraint file. It defines a 10 ns clock on `clk`.
4. Run synthesis and implementation. Open the implemented design and inspect **Report Utilization**, **Report Timing Summary** and **Check Timing**.

The project stops at implementation. Assign board pins and I/O standards and check the external interface timing before generating a bitstream.

## References

- [GHDL simulation quick start](https://ghdl.github.io/ghdl/quick_start/simulation/index.html)
- [CMake CTest documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
