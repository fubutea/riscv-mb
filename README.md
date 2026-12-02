# Building the project
Requires Xilinx Vitis & Vivado 2025.2 to be installed at /opt/Xilinx/2025.2/Vitis/

## Building the firmware
Source the toolchain with
```bash
source settings.sh
```
The firmware can then be built with
```bash
./setup.sh
```
This will synthesize the firmware and create a vitis platform project to get access to
the register definitions of the firmware design and the bit-stream.

## Building the software

After the firmware has been built, the software can be compiled with
```bash
cmake --workflow --preset riscv-debug
```
or
```bash
cmake --workflow --preset riscv-release
```

