#!/bin/bash

if [ ! -v XILINX_VITIS ]; then
    echo "XILINX toolchain is not sourced!"
    exit
fi

cd firmware
sh create_project.sh
