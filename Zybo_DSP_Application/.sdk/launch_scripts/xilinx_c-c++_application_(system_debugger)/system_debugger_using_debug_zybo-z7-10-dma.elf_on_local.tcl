connect -url tcp:127.0.0.1:3121
source /users/elo/vmaomy/repoPTS/2a_sysnum_dsp_project_autotune/Zybo_DSP_Application/system_wrapper_hw_platform_0/ps7_init.tcl
targets -set -nocase -filter {name =~"APU*" && jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A"} -index 0
rst -system
after 3000
targets -set -filter {jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A" && level==0} -index 1
fpga -file /users/elo/vmaomy/repoPTS/2a_sysnum_dsp_project_autotune/Zybo_DSP_Application/system_wrapper_hw_platform_0/system_wrapper.bit
targets -set -nocase -filter {name =~"APU*" && jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A"} -index 0
loadhw -hw /users/elo/vmaomy/repoPTS/2a_sysnum_dsp_project_autotune/Zybo_DSP_Application/system_wrapper_hw_platform_0/system.hdf -mem-ranges [list {0x40000000 0xbfffffff}]
configparams force-mem-access 1
targets -set -nocase -filter {name =~"APU*" && jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A"} -index 0
ps7_init
ps7_post_config
targets -set -nocase -filter {name =~ "ARM*#0" && jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A"} -index 0
dow /users/elo/vmaomy/repoPTS/2a_sysnum_dsp_project_autotune/Zybo_DSP_Application/Zybo-Z7-10-DMA/Debug/Zybo-Z7-10-DMA.elf
configparams force-mem-access 0
targets -set -nocase -filter {name =~ "ARM*#0" && jtag_cable_name =~ "Digilent Zybo Z7 210351AB74D0A"} -index 0
con
