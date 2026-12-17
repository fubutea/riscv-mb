#!/bin/bash

if [ ! -v XILINX_VITIS ]; then
    echo "XILINX toolchain is not sourced!"
    exit
fi

set -e

vivado -mode batch -nojournal -log build.log -source build_project.tcl
vitis -s create_platform.py
