#/bin/zsh

if [ ! -v XILINX_VITIS ]; then
source /opt/Xilinx/2025.2/Vitis/settings64.sh
    echo "XILINX toolchain is not sourced!"
    echo Sourced ${XILINX_VITIS}.
    return
else
    echo "Already sourced toolchain${XILINX_VITIS}."
fi
