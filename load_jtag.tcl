variable script_location [file normalize [info script]]

proc get_script_dir {} {
    variable script_location
    return [file dirname ${script_location}]
}

proc print { status colour msg } {
    set reset_colour "\033\[38;5;51m"
    puts "${colour}\[[clock format [clock seconds] -format %H:%M:%S]\]\[${status}${reset_colour}\]: ${msg}"
}

proc print_info { msg } {
    set cyan "\033\[38;5;51m"
    print "INFO" ${cyan} ${msg}
}

proc print_err { msg } {
    set red "\033\[38;5;196m"
    print "INFO" ${red} ${msg}
}

set host            localhost
set port            3121
set cwd             [ get_script_dir ]
set firmware_path   "${cwd}/firmware"
set bitstream_file  "${firmware_path}/vitis_ws/platform/export/platform/hw/sdt/riscv_mb_fw.bit"
set psu_init_file   "${firmware_path}/vitis_ws/platform/export/platform/hw/sdt/ps7_init.tcl"
set app_file        "/tmp/build/riscv-release/app/riscv_mb_app"

try {
    print_info "connect -host ${host} -port ${port}"
    connect -host ${host} -port ${port}
    bpremove -all

    targets -set -nocase -filter {name =~ "APU*"}
    print_info "Resetting system."
    rst -system
    after 3000
    targets -set -nocase -filter {name =~ "xc7z020"}
    print_info "Loading FPGA image ${bitstream_file}"
    fpga ${bitstream_file}

    targets -set -nocase -filter {name =~ "APU*"}
    configparams force-mem-access 1
    source ${psu_init_file}
    print_info "Initializing PSU."
    ps7_init
    after 1000
    ps7_post_config
    after 1000
    targets -set -nocase -filter {name =~ "*HART**#0" && parent =~ "**USER2"}
    rst -processor
    print_info "Downloading ${app_file}"
    dow ${app_file}
    con
    configparams force-mem-access 0

} on error { result dict } {
    print_err ${result}
    exit
}

exit 0
