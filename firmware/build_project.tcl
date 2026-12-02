variable script_location [file normalize [info script]]

set jobs 4

proc get_script_dir {} {
    variable script_location
    return [file dirname ${script_location}]
}

set cwd [ get_script_dir ]
set project_tcl "${cwd}/create_project.tcl"

source "${project_tcl}"

# run synthesis
launch_runs synth_1 -jobs ${jobs}
wait_on_run synth_1

# run implementation

launch_runs impl_1 -to_step write_bitstream -jobs ${jobs}
wait_on_run impl_1

write_hw_platform -fixed -force -include_bit -file ./riscv_mb_fw.xsa

set_property needs_refresh false [ get_runs synth_1 ]
set_property needs_refresh false [ get_runs impl_1]

puts "INFO: Project implemented"
