# ARCHI-SEC Installation Guidelines

1. Clone loacally [gem5](https://github.com/gem5/gem5), [ramulator](https://github.com/CMU-SAFARI/ramulator) (main memory simulator), and [simpoint](https://cseweb.ucsd.edu/~calder/simpoint/index.htm) (a methodology to pick representative samples to guide simulation)
```console
foo@bar:~$ git clone --recursive https://gite.lirmm.fr/archi-sec/gem5.git
```

2. Before compilation, make sure the following requirements are met:
- gcc 5 or superior
- g++ 5 or superior
- SCons
- Python 2.7.1 or superior

3. Compile gem5 + ramulator. Example using 16 threads:
```console
foo@bar:~$ scons ./build/ARM/gem5.opt -j16
 ```
>scons: Reading SConscript files ...  
>...  
>scons: **done building targets**.

4. Test the installation by simulating *Hello World* binary onto a 64-bit High-Performance In-order (HPI) arm-based CPU with :
```console
foo@bar:~$ build/ARM/gem5.opt configs/example/se.py --cpu-type=HPI --caches --mem-type=Ramulator --ramulator-config=ext/ramulator/Ramulator/configs/DDR4-config.cfg --cmd=tests/test-progs/hello/bin/arm64/hello
 ```

>gem5 Simulator System.  http://gem5.org  
>gem5 is copyrighted software; use the --copyright option for details.  
>
>gem5 compiled Jun 21 2020 12:09:12  
>gem5 started Jun 21 2020 12:42:48  
>gem5 executing on muse029.cluster, pid 123571  
>command line: build/ARM/gem5.opt configs/example/se.py --cpu-type=HPI --caches --mem-type=Ramulator --ramulator-config=ext/ramulator/Ramulator/configs/DDR4-config.cfg --cmd=tests/test-progs/hello/bin/arm64/hello  
>
>Global frequency set at 1000000000000 ticks per second  
>warn: failed to generate dot output from m5out/config.dot  
>warn: No functional unit for OpClass SimdDiv  
>warn: No functional unit for OpClass SimdReduceAdd  
>warn: No functional unit for OpClass SimdReduceAlu  
>warn: No functional unit for OpClass SimdReduceCmp  
>warn: No functional unit for OpClass SimdFloatReduceAdd  
>warn: No functional unit for OpClass SimdFloatReduceCmp  
>warn: No functional unit for OpClass SimdAes  
>warn: No functional unit for OpClass SimdAesMix  
>warn: No functional unit for OpClass SimdSha1Hash  
>warn: No functional unit for OpClass SimdSha1Hash2  
>warn: No functional unit for OpClass SimdSha256Hash  
>warn: No functional unit for OpClass SimdSha256Hash2  
>warn: No functional unit for OpClass SimdShaSigma2  
>warn: No functional unit for OpClass SimdShaSigma3  
>warn: No functional unit for OpClass SimdPredAlu  
>0: system.remote_gdb: listening for remote gdb on port 7000  
>**** REAL SIMULATION ****  
>info: Entering event queue @ 0.  Starting simulation...  
>**Hello world!**  
>Exiting @ tick 17850000 because exiting with last active thread context  

![Alt text](https://g.gravizo.com/source/custom_mark10?https%3A%2F%2Fgite.lirmm.fr%2Farchi-sec%2Fgem5%2Farchi-sec%2FREADME.md)
<details> 
<summary></summary>
custom_mark10
  digraph G {
ranksep="1.3";
subgraph cluster_root {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\full_system&#61;false&#10;\sim_quantum&#61;0&#10;\time_sync_enable&#61;false&#10;\time_sync_period&#61;100000000000&#10;\time_sync_spin_threshold&#61;100000000";
label="root \n: Root";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
subgraph cluster_system {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="boot_osflags&#61;a&#10;\cache_line_size&#61;64&#10;\eventq_index&#61;0&#10;\exit_on_work_items&#61;false&#10;\init_param&#61;0&#10;\kernel&#61;&#10;\kernel_addr_check&#61;true&#10;\kernel_extras&#61;&#10;\kernel_extras_addrs&#61;&#10;\load_addr_mask&#61;18446744073709551615&#10;\load_offset&#61;0&#10;\m5ops_base&#61;0&#10;\mem_mode&#61;timing&#10;\mem_ranges&#61;0:536870912&#10;\memories&#61;system.mem_ctrls&#10;\mmap_using_noreserve&#61;false&#10;\multi_thread&#61;false&#10;\num_work_ids&#61;16&#10;\readfile&#61;&#10;\redirect_paths&#61;system.redirect_paths0 system.redirect_paths1 system.redirect_paths2&#10;\symbolfile&#61;&#10;\thermal_components&#61;&#10;\thermal_model&#61;Null&#10;\work_begin_ckpt_count&#61;0&#10;\work_begin_cpu_id_exit&#61;-1&#10;\work_begin_exit_count&#61;0&#10;\work_cpus_ckpt_count&#61;0&#10;\work_end_ckpt_count&#61;0&#10;\work_end_exit_count&#61;0&#10;\work_item_id&#61;-1";
label="system \n: System";
shape=Mrecord;
fontsize=14;
fillcolor="#e4e7eb";
fontcolor="#000000";
system_system_port [fontname=Arial, color="#000000", style="rounded, filled", label=system_port, shape=Mrecord, fontsize=14, fillcolor="#b6b8bc", fontcolor="#000000"];
subgraph cluster_system_membus {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\eventq_index&#61;0&#10;\forward_latency&#61;4&#10;\frontend_latency&#61;3&#10;\max_outstanding_snoops&#61;512&#10;\max_routing_table_size&#61;512&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\point_of_coherency&#61;true&#10;\point_of_unification&#61;true&#10;\power_model&#61;&#10;\response_latency&#61;2&#10;\snoop_filter&#61;system.membus.snoop_filter&#10;\snoop_response_latency&#61;4&#10;\system&#61;system&#10;\use_default_range&#61;false&#10;\width&#61;16";
label="membus \n: SystemXBar";
shape=Mrecord;
fontsize=14;
fillcolor="#6f798c";
fontcolor="#000000";
system_membus_master [fontname=Arial, color="#000000", style="rounded, filled", label=master, shape=Mrecord, fontsize=14, fillcolor="#586070", fontcolor="#000000"];
system_membus_slave [fontname=Arial, color="#000000", style="rounded, filled", label=slave, shape=Mrecord, fontsize=14, fillcolor="#586070", fontcolor="#000000"];
subgraph cluster_system_membus_snoop_filter {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\lookup_latency&#61;1&#10;\max_capacity&#61;8388608&#10;\system&#61;system";
label="snoop_filter \n: SnoopFilter";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

}

subgraph cluster_system_redirect_paths0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="app_path&#61;/proc&#10;\eventq_index&#61;0&#10;\host_paths&#61;m5out/fs/proc";
label="redirect_paths0 \n: RedirectPath";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_redirect_paths1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="app_path&#61;/sys&#10;\eventq_index&#61;0&#10;\host_paths&#61;m5out/fs/sys";
label="redirect_paths1 \n: RedirectPath";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_redirect_paths2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="app_path&#61;/tmp&#10;\eventq_index&#61;0&#10;\host_paths&#61;m5out/fs/tmp";
label="redirect_paths2 \n: RedirectPath";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_voltage_domain {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\voltage&#61;1.0";
label="voltage_domain \n: VoltageDomain";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_clk_domain {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clock&#61;1000&#10;\domain_id&#61;-1&#10;\eventq_index&#61;0&#10;\init_perf_level&#61;0&#10;\voltage_domain&#61;system.voltage_domain";
label="clk_domain \n: SrcClockDomain";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu_voltage_domain {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\voltage&#61;1.0";
label="cpu_voltage_domain \n: VoltageDomain";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_mem_ctrls {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.clk_domain&#10;\conf_table_reported&#61;true&#10;\default_p_state&#61;UNDEFINED&#10;\enableDebug&#61;false&#10;\eventq_index&#61;0&#10;\filePath&#61;ext/ramulator/Ramulator/&#10;\in_addr_map&#61;true&#10;\kvm_map&#61;true&#10;\null&#61;false&#10;\num_cpus&#61;1&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\ramulatorConfigFile&#61;ext/ramulator/Ramulator/configs/DDR4-config.cfg&#10;\range&#61;0:536870912&#10;\traceFile&#61;";
label="mem_ctrls \n: Ramulator";
shape=Mrecord;
fontsize=14;
fillcolor="#5e5958";
fontcolor="#000000";
system_mem_ctrls_port [fontname=Arial, color="#000000", style="rounded, filled", label=port, shape=Mrecord, fontsize=14, fillcolor="#4b4746", fontcolor="#000000"];
}

subgraph cluster_system_dvfs_handler {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="domains&#61;&#10;\enable&#61;false&#10;\eventq_index&#61;0&#10;\sys_clk_domain&#61;system.clk_domain&#10;\transition_latency&#61;100000000";
label="dvfs_handler \n: DVFSHandler";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu_clk_domain {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clock&#61;500&#10;\domain_id&#61;-1&#10;\eventq_index&#61;0&#10;\init_perf_level&#61;0&#10;\voltage_domain&#61;system.cpu_voltage_domain";
label="cpu_clk_domain \n: SrcClockDomain";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="branchPred&#61;system.cpu.branchPred&#10;\checker&#61;Null&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\cpu_id&#61;0&#10;\decodeCycleInput&#61;true&#10;\decodeInputBufferSize&#61;3&#10;\decodeInputWidth&#61;2&#10;\decodeToExecuteForwardDelay&#61;1&#10;\default_p_state&#61;UNDEFINED&#10;\do_checkpoint_insts&#61;true&#10;\do_quiesce&#61;true&#10;\do_statistics_insts&#61;true&#10;\dtb&#61;system.cpu.dtb&#10;\enableIdling&#61;true&#10;\eventq_index&#61;0&#10;\executeAllowEarlyMemoryIssue&#61;true&#10;\executeBranchDelay&#61;1&#10;\executeCommitLimit&#61;2&#10;\executeCycleInput&#61;true&#10;\executeFuncUnits&#61;system.cpu.executeFuncUnits&#10;\executeInputBufferSize&#61;7&#10;\executeInputWidth&#61;2&#10;\executeIssueLimit&#61;2&#10;\executeLSQMaxStoreBufferStoresPerCycle&#61;2&#10;\executeLSQRequestsQueueSize&#61;1&#10;\executeLSQStoreBufferSize&#61;5&#10;\executeLSQTransfersQueueSize&#61;2&#10;\executeMaxAccessesInMemory&#61;2&#10;\executeMemoryCommitLimit&#61;1&#10;\executeMemoryIssueLimit&#61;1&#10;\executeMemoryWidth&#61;0&#10;\executeSetTraceTimeOnCommit&#61;true&#10;\executeSetTraceTimeOnIssue&#61;false&#10;\fetch1FetchLimit&#61;1&#10;\fetch1LineSnapWidth&#61;0&#10;\fetch1LineWidth&#61;0&#10;\fetch1ToFetch2BackwardDelay&#61;1&#10;\fetch1ToFetch2ForwardDelay&#61;1&#10;\fetch2CycleInput&#61;true&#10;\fetch2InputBufferSize&#61;2&#10;\fetch2ToDecodeForwardDelay&#61;1&#10;\function_trace&#61;false&#10;\function_trace_start&#61;0&#10;\interrupts&#61;system.cpu.interrupts&#10;\isa&#61;system.cpu.isa&#10;\itb&#61;system.cpu.itb&#10;\max_insts_all_threads&#61;0&#10;\max_insts_any_thread&#61;0&#10;\numThreads&#61;1&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_gating_on_idle&#61;false&#10;\power_model&#61;&#10;\profile&#61;0&#10;\progress_interval&#61;0&#10;\pwr_gating_latency&#61;300&#10;\simpoint_start_insts&#61;&#10;\socket_id&#61;0&#10;\switched_out&#61;false&#10;\syscallRetryLatency&#61;10000&#10;\system&#61;system&#10;\threadPolicy&#61;RoundRobin&#10;\tracer&#61;system.cpu.tracer&#10;\wait_for_remote_gdb&#61;false&#10;\workload&#61;system.cpu.workload";
label="cpu \n: HPI";
shape=Mrecord;
fontsize=14;
fillcolor="#bbc6d9";
fontcolor="#000000";
system_cpu_icache_port [fontname=Arial, color="#000000", style="rounded, filled", label=icache_port, shape=Mrecord, fontsize=14, fillcolor="#959ead", fontcolor="#000000"];
system_cpu_dcache_port [fontname=Arial, color="#000000", style="rounded, filled", label=dcache_port, shape=Mrecord, fontsize=14, fillcolor="#959ead", fontcolor="#000000"];
subgraph cluster_system_cpu_workload {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cmd&#61;tests/test-progs/hello/bin/arm64/hello&#10;\cwd&#61;/nfs/work/ehmh/gem5&#10;\drivers&#61;&#10;\egid&#61;100&#10;\env&#61;&#10;\errout&#61;cerr&#10;\euid&#61;100&#10;\eventq_index&#61;0&#10;\executable&#61;tests/test-progs/hello/bin/arm64/hello&#10;\gid&#61;100&#10;\input&#61;cin&#10;\kvmInSE&#61;false&#10;\maxStackSize&#61;67108864&#10;\output&#61;cout&#10;\pgid&#61;100&#10;\pid&#61;100&#10;\ppid&#61;0&#10;\release&#61;5.1.0&#10;\simpoint&#61;0&#10;\system&#61;system&#10;\uid&#61;100&#10;\useArchPT&#61;false";
label="workload \n: Process";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu_dtb {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\is_stage2&#61;false&#10;\size&#61;256&#10;\sys&#61;system&#10;\walker&#61;system.cpu.dtb.walker";
label="dtb \n: HPI_DTB";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
subgraph cluster_system_cpu_dtb_walker {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\eventq_index&#61;0&#10;\is_stage2&#61;false&#10;\num_squash_per_cycle&#61;2&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\sys&#61;system";
label="walker \n: ArmTableWalker";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
system_cpu_dtb_walker_port [fontname=Arial, color="#000000", style="rounded, filled", label=port, shape=Mrecord, fontsize=14, fillcolor="#7f7c77", fontcolor="#000000"];
}

subgraph cluster_system_cpu_dtb_stage2_mmu {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\stage2_tlb&#61;system.cpu.dtb.stage2_mmu.stage2_tlb&#10;\sys&#61;system&#10;\tlb&#61;system.cpu.dtb";
label="stage2_mmu \n: ArmStage2DMMU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_dtb_stage2_mmu_stage2_tlb {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\is_stage2&#61;true&#10;\size&#61;32&#10;\sys&#61;system&#10;\walker&#61;system.cpu.dtb.stage2_mmu.stage2_tlb.walker";
label="stage2_tlb \n: ArmStage2TLB";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_dtb_stage2_mmu_stage2_tlb_walker {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\eventq_index&#61;0&#10;\is_stage2&#61;true&#10;\num_squash_per_cycle&#61;2&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\sys&#61;system";
label="walker \n: ArmStage2TableWalker";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_interrupts {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="interrupts \n: ArmInterrupts";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu_itb_walker_cache {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="addr_ranges&#61;0:18446744073709551615&#10;\assoc&#61;8&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\clusivity&#61;mostly_incl&#10;\compressor&#61;Null&#10;\data_latency&#61;4&#10;\default_p_state&#61;UNDEFINED&#10;\demand_mshr_reserve&#61;1&#10;\eventq_index&#61;0&#10;\is_read_only&#61;false&#10;\max_miss_count&#61;0&#10;\mshrs&#61;6&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\prefetch_on_access&#61;false&#10;\prefetcher&#61;Null&#10;\replacement_policy&#61;system.cpu.itb_walker_cache.replacement_policy&#10;\response_latency&#61;4&#10;\sequential_access&#61;false&#10;\size&#61;1024&#10;\system&#61;system&#10;\tag_latency&#61;4&#10;\tags&#61;system.cpu.itb_walker_cache.tags&#10;\tgts_per_mshr&#61;8&#10;\warmup_percentage&#61;0&#10;\write_allocator&#61;Null&#10;\write_buffers&#61;16&#10;\writeback_clean&#61;false";
label="itb_walker_cache \n: HPI_WalkCache";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
system_cpu_itb_walker_cache_mem_side [fontname=Arial, color="#000000", style="rounded, filled", label=mem_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
system_cpu_itb_walker_cache_cpu_side [fontname=Arial, color="#000000", style="rounded, filled", label=cpu_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
subgraph cluster_system_cpu_itb_walker_cache_replacement_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="replacement_policy \n: LRURP";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
}

subgraph cluster_system_cpu_itb_walker_cache_tags {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;8&#10;\block_size&#61;64&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\indexing_policy&#61;system.cpu.itb_walker_cache.tags.indexing_policy&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\replacement_policy&#61;system.cpu.itb_walker_cache.replacement_policy&#10;\sequential_access&#61;false&#10;\size&#61;1024&#10;\system&#61;system&#10;\tag_latency&#61;4&#10;\warmup_percentage&#61;0";
label="tags \n: BaseSetAssoc";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_itb_walker_cache_tags_indexing_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;8&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\size&#61;1024";
label="indexing_policy \n: SetAssociative";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_itb {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\is_stage2&#61;false&#10;\size&#61;256&#10;\sys&#61;system&#10;\walker&#61;system.cpu.itb.walker";
label="itb \n: HPI_ITB";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
subgraph cluster_system_cpu_itb_walker {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\eventq_index&#61;0&#10;\is_stage2&#61;false&#10;\num_squash_per_cycle&#61;2&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\sys&#61;system";
label="walker \n: ArmTableWalker";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
system_cpu_itb_walker_port [fontname=Arial, color="#000000", style="rounded, filled", label=port, shape=Mrecord, fontsize=14, fillcolor="#7f7c77", fontcolor="#000000"];
}

subgraph cluster_system_cpu_itb_stage2_mmu {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\stage2_tlb&#61;system.cpu.itb.stage2_mmu.stage2_tlb&#10;\sys&#61;system&#10;\tlb&#61;system.cpu.itb";
label="stage2_mmu \n: ArmStage2IMMU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_itb_stage2_mmu_stage2_tlb {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\is_stage2&#61;true&#10;\size&#61;32&#10;\sys&#61;system&#10;\walker&#61;system.cpu.itb.stage2_mmu.stage2_tlb.walker";
label="stage2_tlb \n: ArmStage2TLB";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_itb_stage2_mmu_stage2_tlb_walker {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\eventq_index&#61;0&#10;\is_stage2&#61;true&#10;\num_squash_per_cycle&#61;2&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\sys&#61;system";
label="walker \n: ArmStage2TableWalker";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_dtb_walker_cache {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="addr_ranges&#61;0:18446744073709551615&#10;\assoc&#61;8&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\clusivity&#61;mostly_incl&#10;\compressor&#61;Null&#10;\data_latency&#61;4&#10;\default_p_state&#61;UNDEFINED&#10;\demand_mshr_reserve&#61;1&#10;\eventq_index&#61;0&#10;\is_read_only&#61;false&#10;\max_miss_count&#61;0&#10;\mshrs&#61;6&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\prefetch_on_access&#61;false&#10;\prefetcher&#61;Null&#10;\replacement_policy&#61;system.cpu.dtb_walker_cache.replacement_policy&#10;\response_latency&#61;4&#10;\sequential_access&#61;false&#10;\size&#61;1024&#10;\system&#61;system&#10;\tag_latency&#61;4&#10;\tags&#61;system.cpu.dtb_walker_cache.tags&#10;\tgts_per_mshr&#61;8&#10;\warmup_percentage&#61;0&#10;\write_allocator&#61;Null&#10;\write_buffers&#61;16&#10;\writeback_clean&#61;false";
label="dtb_walker_cache \n: HPI_WalkCache";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
system_cpu_dtb_walker_cache_mem_side [fontname=Arial, color="#000000", style="rounded, filled", label=mem_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
system_cpu_dtb_walker_cache_cpu_side [fontname=Arial, color="#000000", style="rounded, filled", label=cpu_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
subgraph cluster_system_cpu_dtb_walker_cache_replacement_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="replacement_policy \n: LRURP";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
}

subgraph cluster_system_cpu_dtb_walker_cache_tags {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;8&#10;\block_size&#61;64&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\indexing_policy&#61;system.cpu.dtb_walker_cache.tags.indexing_policy&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\replacement_policy&#61;system.cpu.dtb_walker_cache.replacement_policy&#10;\sequential_access&#61;false&#10;\size&#61;1024&#10;\system&#61;system&#10;\tag_latency&#61;4&#10;\warmup_percentage&#61;0";
label="tags \n: BaseSetAssoc";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_dtb_walker_cache_tags_indexing_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;8&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\size&#61;1024";
label="indexing_policy \n: SetAssociative";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_icache {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="addr_ranges&#61;0:18446744073709551615&#10;\assoc&#61;2&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\clusivity&#61;mostly_incl&#10;\compressor&#61;Null&#10;\data_latency&#61;1&#10;\default_p_state&#61;UNDEFINED&#10;\demand_mshr_reserve&#61;1&#10;\eventq_index&#61;0&#10;\is_read_only&#61;false&#10;\max_miss_count&#61;0&#10;\mshrs&#61;2&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\prefetch_on_access&#61;false&#10;\prefetcher&#61;Null&#10;\replacement_policy&#61;system.cpu.icache.replacement_policy&#10;\response_latency&#61;1&#10;\sequential_access&#61;false&#10;\size&#61;32768&#10;\system&#61;system&#10;\tag_latency&#61;1&#10;\tags&#61;system.cpu.icache.tags&#10;\tgts_per_mshr&#61;8&#10;\warmup_percentage&#61;0&#10;\write_allocator&#61;Null&#10;\write_buffers&#61;8&#10;\writeback_clean&#61;false";
label="icache \n: HPI_ICache";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
system_cpu_icache_mem_side [fontname=Arial, color="#000000", style="rounded, filled", label=mem_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
system_cpu_icache_cpu_side [fontname=Arial, color="#000000", style="rounded, filled", label=cpu_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
subgraph cluster_system_cpu_icache_replacement_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="replacement_policy \n: LRURP";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
}

subgraph cluster_system_cpu_icache_tags {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;2&#10;\block_size&#61;64&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\indexing_policy&#61;system.cpu.icache.tags.indexing_policy&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\replacement_policy&#61;system.cpu.icache.replacement_policy&#10;\sequential_access&#61;false&#10;\size&#61;32768&#10;\system&#61;system&#10;\tag_latency&#61;1&#10;\warmup_percentage&#61;0";
label="tags \n: BaseSetAssoc";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_icache_tags_indexing_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;2&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\size&#61;32768";
label="indexing_policy \n: SetAssociative";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_dcache {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="addr_ranges&#61;0:18446744073709551615&#10;\assoc&#61;2&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\clusivity&#61;mostly_incl&#10;\compressor&#61;Null&#10;\data_latency&#61;1&#10;\default_p_state&#61;UNDEFINED&#10;\demand_mshr_reserve&#61;1&#10;\eventq_index&#61;0&#10;\is_read_only&#61;false&#10;\max_miss_count&#61;0&#10;\mshrs&#61;4&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\prefetch_on_access&#61;false&#10;\prefetcher&#61;system.cpu.dcache.prefetcher&#10;\replacement_policy&#61;system.cpu.dcache.replacement_policy&#10;\response_latency&#61;1&#10;\sequential_access&#61;false&#10;\size&#61;65536&#10;\system&#61;system&#10;\tag_latency&#61;1&#10;\tags&#61;system.cpu.dcache.tags&#10;\tgts_per_mshr&#61;8&#10;\warmup_percentage&#61;0&#10;\write_allocator&#61;Null&#10;\write_buffers&#61;4&#10;\writeback_clean&#61;false";
label="dcache \n: HPI_DCache";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
system_cpu_dcache_mem_side [fontname=Arial, color="#000000", style="rounded, filled", label=mem_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
system_cpu_dcache_cpu_side [fontname=Arial, color="#000000", style="rounded, filled", label=cpu_side, shape=Mrecord, fontsize=14, fillcolor="#94918b", fontcolor="#000000"];
subgraph cluster_system_cpu_dcache_replacement_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="replacement_policy \n: LRURP";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
}

subgraph cluster_system_cpu_dcache_prefetcher {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="block_size&#61;64&#10;\cache_snoop&#61;false&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\degree&#61;4&#10;\eventq_index&#61;0&#10;\latency&#61;1&#10;\max_conf&#61;7&#10;\max_prefetch_requests_with_pending_translation&#61;32&#10;\min_conf&#61;0&#10;\on_data&#61;true&#10;\on_inst&#61;false&#10;\on_miss&#61;false&#10;\on_read&#61;true&#10;\on_write&#61;true&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\prefetch_on_access&#61;false&#10;\queue_filter&#61;true&#10;\queue_size&#61;4&#10;\queue_squash&#61;true&#10;\replacement_policy&#61;system.cpu.dcache.prefetcher.replacement_policy&#10;\start_conf&#61;4&#10;\sys&#61;system&#10;\table_assoc&#61;4&#10;\table_sets&#61;16&#10;\tag_prefetch&#61;true&#10;\thresh_conf&#61;4&#10;\throttle_control_percentage&#61;0&#10;\use_master_id&#61;true&#10;\use_virtual_addresses&#61;false";
label="prefetcher \n: StridePrefetcher";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_dcache_prefetcher_replacement_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="replacement_policy \n: RandomRP";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_dcache_tags {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;2&#10;\block_size&#61;64&#10;\clk_domain&#61;system.cpu_clk_domain&#10;\default_p_state&#61;UNDEFINED&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\indexing_policy&#61;system.cpu.dcache.tags.indexing_policy&#10;\p_state_clk_gate_bins&#61;20&#10;\p_state_clk_gate_max&#61;1000000000000&#10;\p_state_clk_gate_min&#61;1000&#10;\power_model&#61;&#10;\replacement_policy&#61;system.cpu.dcache.replacement_policy&#10;\sequential_access&#61;false&#10;\size&#61;65536&#10;\system&#61;system&#10;\tag_latency&#61;1&#10;\warmup_percentage&#61;0";
label="tags \n: BaseSetAssoc";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_dcache_tags_indexing_policy {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="assoc&#61;2&#10;\entry_size&#61;64&#10;\eventq_index&#61;0&#10;\size&#61;65536";
label="indexing_policy \n: SetAssociative";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_branchPred {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="BTBEntries&#61;128&#10;\BTBTagSize&#61;18&#10;\RASSize&#61;8&#10;\choiceCtrBits&#61;2&#10;\choicePredictorSize&#61;1024&#10;\eventq_index&#61;0&#10;\globalCtrBits&#61;2&#10;\globalPredictorSize&#61;1024&#10;\indirectBranchPred&#61;system.cpu.branchPred.indirectBranchPred&#10;\instShiftAmt&#61;2&#10;\localCtrBits&#61;2&#10;\localHistoryTableSize&#61;64&#10;\localPredictorSize&#61;64&#10;\numThreads&#61;1";
label="branchPred \n: HPI_BP";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
subgraph cluster_system_cpu_branchPred_indirectBranchPred {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\indirectGHRBits&#61;13&#10;\indirectHashGHR&#61;true&#10;\indirectHashTargets&#61;true&#10;\indirectPathLength&#61;3&#10;\indirectSets&#61;256&#10;\indirectTagSize&#61;16&#10;\indirectWays&#61;2&#10;\instShiftAmt&#61;2&#10;\numThreads&#61;1";
label="indirectBranchPred \n: SimpleIndirectPredictor";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\funcUnits&#61;system.cpu.executeFuncUnits.funcUnits0 system.cpu.executeFuncUnits.funcUnits1 system.cpu.executeFuncUnits.funcUnits2 system.cpu.executeFuncUnits.funcUnits3 system.cpu.executeFuncUnits.funcUnits4 system.cpu.executeFuncUnits.funcUnits5 system.cpu.executeFuncUnits.funcUnits6";
label="executeFuncUnits \n: HPI_FUPool";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.opClasses&#10;\opLat&#61;3&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits0.timings00 system.cpu.executeFuncUnits.funcUnits0.timings01 system.cpu.executeFuncUnits.funcUnits0.timings02 system.cpu.executeFuncUnits.funcUnits0.timings03 system.cpu.executeFuncUnits.funcUnits0.timings04 system.cpu.executeFuncUnits.funcUnits0.timings05 system.cpu.executeFuncUnits.funcUnits0.timings06 system.cpu.executeFuncUnits.funcUnits0.timings07 system.cpu.executeFuncUnits.funcUnits0.timings08 system.cpu.executeFuncUnits.funcUnits0.timings09 system.cpu.executeFuncUnits.funcUnits0.timings10 system.cpu.executeFuncUnits.funcUnits0.timings11 system.cpu.executeFuncUnits.funcUnits0.timings12 system.cpu.executeFuncUnits.funcUnits0.timings13 system.cpu.executeFuncUnits.funcUnits0.timings14 system.cpu.executeFuncUnits.funcUnits0.timings15 system.cpu.executeFuncUnits.funcUnits0.timings16 system.cpu.executeFuncUnits.funcUnits0.timings17 system.cpu.executeFuncUnits.funcUnits0.timings18 system.cpu.executeFuncUnits.funcUnits0.timings19 system.cpu.executeFuncUnits.funcUnits0.timings20 system.cpu.executeFuncUnits.funcUnits0.timings21 system.cpu.executeFuncUnits.funcUnits0.timings22 system.cpu.executeFuncUnits.funcUnits0.timings23 system.cpu.executeFuncUnits.funcUnits0.timings24 system.cpu.executeFuncUnits.funcUnits0.timings25 system.cpu.executeFuncUnits.funcUnits0.timings26 system.cpu.executeFuncUnits.funcUnits0.timings27 system.cpu.executeFuncUnits.funcUnits0.timings28 system.cpu.executeFuncUnits.funcUnits0.timings29 system.cpu.executeFuncUnits.funcUnits0.timings30 system.cpu.executeFuncUnits.funcUnits0.timings31 system.cpu.executeFuncUnits.funcUnits0.timings32 system.cpu.executeFuncUnits.funcUnits0.timings33 system.cpu.executeFuncUnits.funcUnits0.timings34 system.cpu.executeFuncUnits.funcUnits0.timings35 system.cpu.executeFuncUnits.funcUnits0.timings36 system.cpu.executeFuncUnits.funcUnits0.timings37 system.cpu.executeFuncUnits.funcUnits0.timings38 system.cpu.executeFuncUnits.funcUnits0.timings39 system.cpu.executeFuncUnits.funcUnits0.timings40 system.cpu.executeFuncUnits.funcUnits0.timings41 system.cpu.executeFuncUnits.funcUnits0.timings42";
label="funcUnits0 \n: HPI_IntFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.opClasses.opClasses";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_opClasses_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;IntAlu";
label="opClasses \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings00 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT_USAT_no_shift_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521232368&#10;\match&#61;111149072&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings00.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings00 \n: HPI_SSAT_USAT_no_shift_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings00_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings01 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT_USAT_shift_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521228336&#10;\match&#61;111149072&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings01.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings01 \n: HPI_SSAT_USAT_shift_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings01_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings02 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT16_USAT16_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522277104&#10;\match&#61;111149104&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings02.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings02 \n: HPI_SSAT16_USAT16_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings02_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings03 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_QSUB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120524374256&#10;\match&#61;16777296&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings03.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings03 \n: HPI_QADD_QSUB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings03_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings04 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_QSUB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064656&#10;\match&#61;107281969280&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings04.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings04 \n: HPI_QADD_QSUB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings04_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings05 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522276880&#10;\match&#61;102760464&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings05.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings05 \n: HPI_QADD_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings05_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings06 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QASX_QSAX_UQASX_UQSAX_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548870320&#10;\match&#61;107284066320&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings06.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings06 \n: HPI_QASX_QSAX_UQASX_UQSAX_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings06_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings07 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_ETC_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547821744&#10;\match&#61;107281969168&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings07.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings07 \n: HPI_QADD_ETC_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings07_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings08 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_USUB_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179824&#10;\match&#61;101711984&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings08.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings08 \n: HPI_USUB_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings08_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings09 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179824&#10;\match&#61;101711888&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings09.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings09 \n: HPI_ADD_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings09_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings10 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124552016016&#10;\match&#61;107281969152&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings10.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings10 \n: HPI_ADD_ETC_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings10_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings11 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QDADD_QSUB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120524374256&#10;\match&#61;20971600&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings11.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 1 0&#10;\suppress&#61;false";
label="timings11 \n: HPI_QDADD_QDSUB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings11_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings12 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QDADD_QDSUB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064656&#10;\match&#61;107281969296&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings12.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 1 0&#10;\suppress&#61;false";
label="timings12 \n: HPI_QDADD_QDSUB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings12_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings13 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SASX_SHASX_UASX_UHASX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179952&#10;\match&#61;101711920&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings13.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings13 \n: HPI_SASX_SHASX_UASX_UHASX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings13_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings14 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SHSAX_SSAX_UHSAX_USAX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179952&#10;\match&#61;101711952&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings14.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings14 \n: HPI_SHSAX_SSAX_UHSAX_USAX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings14_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings15 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB_SXTB16_SXTH_UXTB_UXTB16_UXTH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520114416&#10;\match&#61;110035056&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings15.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings15 \n: HPI_SXTB_SXTB16_SXTH_UXTB_UXTB16_UXTH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings15_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings16 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB_SXTAB16_SXTAH_UXTAB_UXTAB16_UXTAH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120519131376&#10;\match&#61;109052016&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings16.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings16 \n: HPI_SXTAB_SXTAB16_SXTAH_UXTAB_UXTAB16_UXTAH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings16_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings17 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107277774976&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings17.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings17 \n: HPI_SXTAB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings17_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings18 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB16_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107275677824&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings18.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings18 \n: HPI_SXTAB16_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings18_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings19 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAH_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107273580672&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings19.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings19 \n: HPI_SXTAH_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings19_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings20 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB_T2&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107278758016&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings20.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings20 \n: HPI_SXTB_T2";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings20_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings21 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB16_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107276660864&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings21.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings21 \n: HPI_SXTB16_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings21_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings22 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTH_T2&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107274563712&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings22.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings22 \n: HPI_SXTH_T2";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings22_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings23 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_PKH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471216&#10;\match&#61;109051920&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings23.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 1 0&#10;\suppress&#61;false";
label="timings23 \n: HPI_PKH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings23_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings24 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_PKH_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124551954432&#10;\match&#61;107017666560&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings24.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 1 0&#10;\suppress&#61;false";
label="timings24 \n: HPI_PKH_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings24_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings25 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SBFX_UBFX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521228400&#10;\match&#61;127926352&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings25.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings25 \n: HPI_SBFX_UBFX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings25_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings26 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SEL_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;109052080&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings26.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings26 \n: HPI_SEL_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings26_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings27 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_RBIT_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;116391984&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings27.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings27 \n: HPI_RBIT_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings27_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings28 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_REV_REV16_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471280&#10;\match&#61;112197680&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings28.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings28 \n: HPI_REV_REV16_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings28_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings29 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_REVSH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;116392112&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings29.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings29 \n: HPI_REVSH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings29_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings30 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_USAD8_USADA8_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;125829136&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings30.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings30 \n: HPI_USAD8_USADA8_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings30_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings31 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_BFI_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120525422704&#10;\match&#61;130023440&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings31.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings31 \n: HPI_BFI_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings31_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings32 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_BFI_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124485926912&#10;\match&#61;107162370048&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings32.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings32 \n: HPI_BFI_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings32_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings33 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMN_register_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471184&#10;\match&#61;24117248&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings33.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings33 \n: HPI_CMN_register_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings33_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings34 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMN_immediate_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471168&#10;\match&#61;57671680&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings34.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings34 \n: HPI_CMN_immediate_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings34_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings35 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMP_register_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471184&#10;\match&#61;22020096&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings35.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings35 \n: HPI_CMP_register_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings35_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings36 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMP_immediate_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471168&#10;\match&#61;55574528&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings36.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings36 \n: HPI_CMP_immediate_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings36_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings37 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingNoShift&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120493969296&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings37.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings37 \n: HPI_DataProcessingNoShift";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings37_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings38 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingMovShiftr&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120525422608&#10;\match&#61;27262992&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings38.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings38 \n: HPI_DataProcessingMovShiftr";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings38_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings39 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingMayShift&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120493965312&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings39.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 1 1 0&#10;\suppress&#61;false";
label="timings39 \n: HPI_DataProcessingMayShift";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings39_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings40 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_Cxxx_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;121330731008&#10;\match&#61;17624465408&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings40.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2&#10;\suppress&#61;false";
label="timings40 \n: HPI_Cxxx_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings40_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings41 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultA64Int&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;17179869184&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings41.opClasses&#10;\srcRegsRelativeLats&#61;2 2 2 0&#10;\suppress&#61;false";
label="timings41 \n: HPI_DefaultA64Int";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings41_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings42 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultInt&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits0.timings42.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings42 \n: HPI_DefaultInt";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits0_timings42_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.opClasses&#10;\opLat&#61;3&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits1.timings00 system.cpu.executeFuncUnits.funcUnits1.timings01 system.cpu.executeFuncUnits.funcUnits1.timings02 system.cpu.executeFuncUnits.funcUnits1.timings03 system.cpu.executeFuncUnits.funcUnits1.timings04 system.cpu.executeFuncUnits.funcUnits1.timings05 system.cpu.executeFuncUnits.funcUnits1.timings06 system.cpu.executeFuncUnits.funcUnits1.timings07 system.cpu.executeFuncUnits.funcUnits1.timings08 system.cpu.executeFuncUnits.funcUnits1.timings09 system.cpu.executeFuncUnits.funcUnits1.timings10 system.cpu.executeFuncUnits.funcUnits1.timings11 system.cpu.executeFuncUnits.funcUnits1.timings12 system.cpu.executeFuncUnits.funcUnits1.timings13 system.cpu.executeFuncUnits.funcUnits1.timings14 system.cpu.executeFuncUnits.funcUnits1.timings15 system.cpu.executeFuncUnits.funcUnits1.timings16 system.cpu.executeFuncUnits.funcUnits1.timings17 system.cpu.executeFuncUnits.funcUnits1.timings18 system.cpu.executeFuncUnits.funcUnits1.timings19 system.cpu.executeFuncUnits.funcUnits1.timings20 system.cpu.executeFuncUnits.funcUnits1.timings21 system.cpu.executeFuncUnits.funcUnits1.timings22 system.cpu.executeFuncUnits.funcUnits1.timings23 system.cpu.executeFuncUnits.funcUnits1.timings24 system.cpu.executeFuncUnits.funcUnits1.timings25 system.cpu.executeFuncUnits.funcUnits1.timings26 system.cpu.executeFuncUnits.funcUnits1.timings27 system.cpu.executeFuncUnits.funcUnits1.timings28 system.cpu.executeFuncUnits.funcUnits1.timings29 system.cpu.executeFuncUnits.funcUnits1.timings30 system.cpu.executeFuncUnits.funcUnits1.timings31 system.cpu.executeFuncUnits.funcUnits1.timings32 system.cpu.executeFuncUnits.funcUnits1.timings33 system.cpu.executeFuncUnits.funcUnits1.timings34 system.cpu.executeFuncUnits.funcUnits1.timings35 system.cpu.executeFuncUnits.funcUnits1.timings36 system.cpu.executeFuncUnits.funcUnits1.timings37 system.cpu.executeFuncUnits.funcUnits1.timings38 system.cpu.executeFuncUnits.funcUnits1.timings39 system.cpu.executeFuncUnits.funcUnits1.timings40 system.cpu.executeFuncUnits.funcUnits1.timings41 system.cpu.executeFuncUnits.funcUnits1.timings42 system.cpu.executeFuncUnits.funcUnits1.timings43 system.cpu.executeFuncUnits.funcUnits1.timings44";
label="funcUnits1 \n: HPI_Int2FU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.opClasses.opClasses";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_opClasses_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;IntAlu";
label="opClasses \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings00 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT_USAT_no_shift_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521232368&#10;\match&#61;111149072&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings00.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings00 \n: HPI_SSAT_USAT_no_shift_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings00_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings01 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT_USAT_shift_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521228336&#10;\match&#61;111149072&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings01.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings01 \n: HPI_SSAT_USAT_shift_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings01_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings02 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SSAT16_USAT16_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522277104&#10;\match&#61;111149104&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings02.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings02 \n: HPI_SSAT16_USAT16_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings02_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings03 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_QSUB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120524374256&#10;\match&#61;16777296&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings03.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings03 \n: HPI_QADD_QSUB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings03_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings04 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_QSUB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064656&#10;\match&#61;107281969280&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings04.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings04 \n: HPI_QADD_QSUB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings04_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings05 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522276880&#10;\match&#61;102760464&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings05.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings05 \n: HPI_QADD_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings05_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings06 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QASX_QSAX_UQASX_UQSAX_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548870320&#10;\match&#61;107284066320&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings06.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings06 \n: HPI_QASX_QSAX_UQASX_UQSAX_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings06_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings07 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QADD_ETC_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547821744&#10;\match&#61;107281969168&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings07.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings07 \n: HPI_QADD_ETC_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings07_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings08 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_USUB_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179824&#10;\match&#61;101711984&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings08.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings08 \n: HPI_USUB_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings08_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings09 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179824&#10;\match&#61;101711888&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings09.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings09 \n: HPI_ADD_ETC_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings09_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings10 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_ETC_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124552016016&#10;\match&#61;107281969152&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings10.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 2 0&#10;\suppress&#61;false";
label="timings10 \n: HPI_ADD_ETC_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings10_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings11 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QDADD_QSUB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120524374256&#10;\match&#61;20971600&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings11.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 1 0&#10;\suppress&#61;false";
label="timings11 \n: HPI_QDADD_QDSUB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings11_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings12 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_QDADD_QDSUB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064656&#10;\match&#61;107281969296&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings12.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 1 0&#10;\suppress&#61;false";
label="timings12 \n: HPI_QDADD_QDSUB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings12_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings13 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SASX_SHASX_UASX_UHASX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179952&#10;\match&#61;101711920&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings13.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings13 \n: HPI_SASX_SHASX_UASX_UHASX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings13_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings14 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SHSAX_SSAX_UHSAX_USAX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520179952&#10;\match&#61;101711952&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings14.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings14 \n: HPI_SHSAX_SSAX_UHSAX_USAX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings14_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings15 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB_SXTB16_SXTH_UXTB_UXTB16_UXTH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120520114416&#10;\match&#61;110035056&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings15.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0&#10;\suppress&#61;false";
label="timings15 \n: HPI_SXTB_SXTB16_SXTH_UXTB_UXTB16_UXTH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings15_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings16 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB_SXTAB16_SXTAH_UXTAB_UXTAB16_UXTAH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120519131376&#10;\match&#61;109052016&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings16.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings16 \n: HPI_SXTAB_SXTAB16_SXTAH_UXTAB_UXTAB16_UXTAH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings16_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings17 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107277774976&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings17.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings17 \n: HPI_SXTAB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings17_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings18 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAB16_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107275677824&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings18.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings18 \n: HPI_SXTAB16_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings18_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings19 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTAH_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064576&#10;\match&#61;107273580672&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings19.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings19 \n: HPI_SXTAH_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings19_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings20 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB_T2&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107278758016&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings20.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings20 \n: HPI_SXTB_T2";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings20_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings21 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTB16_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107276660864&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings21.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings21 \n: HPI_SXTB16_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings21_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings22 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SXTH_T2&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124554047616&#10;\match&#61;107274563712&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings22.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 2 0&#10;\suppress&#61;false";
label="timings22 \n: HPI_SXTH_T2";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings22_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings23 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_PKH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471216&#10;\match&#61;109051920&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings23.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 1 0&#10;\suppress&#61;false";
label="timings23 \n: HPI_PKH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings23_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings24 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_PKH_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124551954432&#10;\match&#61;107017666560&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings24.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 1 0&#10;\suppress&#61;false";
label="timings24 \n: HPI_PKH_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings24_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings25 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SBFX_UBFX_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120521228400&#10;\match&#61;127926352&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings25.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings25 \n: HPI_SBFX_UBFX_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings25_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings26 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SEL_A1_Suppress&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;109052080&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings26.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;true";
label="timings26 \n: HPI_SEL_A1_Suppress";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings26_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings27 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_RBIT_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;116391984&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings27.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings27 \n: HPI_RBIT_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings27_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings28 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_REV_REV16_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471280&#10;\match&#61;112197680&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings28.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings28 \n: HPI_REV_REV16_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings28_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings29 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_REVSH_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;116392112&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings29.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 0&#10;\suppress&#61;false";
label="timings29 \n: HPI_REVSH_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings29_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings30 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_USAD8_USADA8_A1_Suppress&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;125829136&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings30.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;true";
label="timings30 \n: HPI_USAD8_USADA8_A1_Suppress";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings30_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings31 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_BFI_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120525422704&#10;\match&#61;130023440&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings31.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings31 \n: HPI_BFI_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings31_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings32 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_BFI_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124485926912&#10;\match&#61;107162370048&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings32.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 1 1 0&#10;\suppress&#61;false";
label="timings32 \n: HPI_BFI_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings32_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings33 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMN_register_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471184&#10;\match&#61;24117248&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings33.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings33 \n: HPI_CMN_register_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings33_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings34 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMN_immediate_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471168&#10;\match&#61;57671680&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings34.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings34 \n: HPI_CMN_immediate_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings34_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings35 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMP_register_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471184&#10;\match&#61;22020096&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings35.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings35 \n: HPI_CMP_register_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings35_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings36 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CMP_immediate_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471168&#10;\match&#61;55574528&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings36.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2 3 3 3 0&#10;\suppress&#61;false";
label="timings36 \n: HPI_CMP_immediate_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings36_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings37 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingNoShift&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120493969296&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings37.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings37 \n: HPI_DataProcessingNoShift";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings37_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings38 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingAllowShifti&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120493965328&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings38.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 1 1 0&#10;\suppress&#61;false";
label="timings38 \n: HPI_DataProcessingAllowShifti";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings38_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings39 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CLZ_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;23068688&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings39.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings39 \n: HPI_CLZ_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings39_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings40 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_CLZ_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064688&#10;\match&#61;107285115008&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings40.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings40 \n: HPI_CLZ_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings40_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings41 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DataProcessingSuppressShift&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120493965312&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings41.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;true";
label="timings41 \n: HPI_DataProcessingSuppressShift";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings41_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings42 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_Cxxx_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;121330731008&#10;\match&#61;17624465408&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings42.opClasses&#10;\srcRegsRelativeLats&#61;3 3 3 2 2&#10;\suppress&#61;false";
label="timings42 \n: HPI_Cxxx_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings42_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings43 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultA64Int&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;17179869184&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings43.opClasses&#10;\srcRegsRelativeLats&#61;2 2 2 0&#10;\suppress&#61;false";
label="timings43 \n: HPI_DefaultA64Int";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings43_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings44 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultInt&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits1.timings44.opClasses&#10;\srcRegsRelativeLats&#61;3 3 2 2 2 1 0&#10;\suppress&#61;false";
label="timings44 \n: HPI_DefaultInt";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits1_timings44_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;0 1 5&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.opClasses&#10;\opLat&#61;3&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits2.timings00 system.cpu.executeFuncUnits.funcUnits2.timings01 system.cpu.executeFuncUnits.funcUnits2.timings02 system.cpu.executeFuncUnits.funcUnits2.timings03 system.cpu.executeFuncUnits.funcUnits2.timings04 system.cpu.executeFuncUnits.funcUnits2.timings05 system.cpu.executeFuncUnits.funcUnits2.timings06 system.cpu.executeFuncUnits.funcUnits2.timings07 system.cpu.executeFuncUnits.funcUnits2.timings08 system.cpu.executeFuncUnits.funcUnits2.timings09 system.cpu.executeFuncUnits.funcUnits2.timings10 system.cpu.executeFuncUnits.funcUnits2.timings11 system.cpu.executeFuncUnits.funcUnits2.timings12 system.cpu.executeFuncUnits.funcUnits2.timings13 system.cpu.executeFuncUnits.funcUnits2.timings14 system.cpu.executeFuncUnits.funcUnits2.timings15 system.cpu.executeFuncUnits.funcUnits2.timings16 system.cpu.executeFuncUnits.funcUnits2.timings17 system.cpu.executeFuncUnits.funcUnits2.timings18 system.cpu.executeFuncUnits.funcUnits2.timings19 system.cpu.executeFuncUnits.funcUnits2.timings20";
label="funcUnits2 \n: HPI_IntMulFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.opClasses.opClasses";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_opClasses_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;IntMult";
label="opClasses \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings00 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_MLA_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120525422832&#10;\match&#61;2097296&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings00.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings00 \n: HPI_MLA_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings00_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings01 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_MLA_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003248&#10;\match&#61;107290296320&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings01.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings01 \n: HPI_MLA_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings01_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings02 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_MLS_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;6291600&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings02.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings02 \n: HPI_MLS_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings02_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings03 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_MLS_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003248&#10;\match&#61;107290296336&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings03.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings03 \n: HPI_MLS_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings03_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings04 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLABB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471312&#10;\match&#61;16777344&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings04.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings04 \n: HPI_SMLABB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings04_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings05 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLABB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003200&#10;\match&#61;107291344896&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings05.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings05 \n: HPI_SMLABB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings05_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings06 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLAWB_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471344&#10;\match&#61;18874496&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings06.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings06 \n: HPI_SMLAWB_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings06_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings07 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLAWB_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003232&#10;\match&#61;107293442048&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings07.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings07 \n: HPI_SMLAWB_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings07_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings08 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLAD_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471376&#10;\match&#61;117440528&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings08.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings08 \n: HPI_SMLAD_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings08_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings09 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMLAD_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003232&#10;\match&#61;107292393472&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings09.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 2 0&#10;\suppress&#61;false";
label="timings09 \n: HPI_SMLAD_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings09_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings10 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMUL_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526532816&#10;\match&#61;122744848&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings10.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0&#10;\suppress&#61;false";
label="timings10 \n: HPI_SMMUL_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings10_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings11 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMUL_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553064672&#10;\match&#61;107295600640&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings11.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0&#10;\suppress&#61;false";
label="timings11 \n: HPI_SMMUL_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings11_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings12 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMLA_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471376&#10;\match&#61;122683408&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings12.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings12 \n: HPI_SMMLA_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings12_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings13 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMLA_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003232&#10;\match&#61;107295539200&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings13.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings13 \n: HPI_SMMLA_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings13_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings14 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMLS_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471376&#10;\match&#61;122683600&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings14.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings14 \n: HPI_SMMLS_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings14_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings15 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SMMLS_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003232&#10;\match&#61;107296587776&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings15.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 2 0 0 0&#10;\suppress&#61;false";
label="timings15 \n: HPI_SMMLS_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings15_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings16 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_UMAAL_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;1&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120526471408&#10;\match&#61;4194448&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings16.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 0 0&#10;\suppress&#61;false";
label="timings16 \n: HPI_UMAAL_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings16_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings17 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_UMAAL_T1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;1&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124553003248&#10;\match&#61;107304976480&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings17.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 0 0&#10;\suppress&#61;false";
label="timings17 \n: HPI_UMAAL_T1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings17_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings18 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_MADD_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;1&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;122404503552&#10;\match&#61;17632854016&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings18.opClasses&#10;\srcRegsRelativeLats&#61;1 1 1 0&#10;\suppress&#61;false";
label="timings18 \n: HPI_MADD_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings18_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings19 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultA64Mul&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;17179869184&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings19.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0&#10;\suppress&#61;false";
label="timings19 \n: HPI_DefaultA64Mul";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings19_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings20 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultMul&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits2.timings20.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 0&#10;\suppress&#61;false";
label="timings20 \n: HPI_DefaultMul";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits2_timings20_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;&#10;\eventq_index&#61;0&#10;\issueLat&#61;3&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits3.opClasses&#10;\opLat&#61;3&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits3.timings0 system.cpu.executeFuncUnits.funcUnits3.timings1 system.cpu.executeFuncUnits.funcUnits3.timings2";
label="funcUnits3 \n: HPI_IntDivFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits3.opClasses.opClasses";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_opClasses_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;IntDiv";
label="opClasses \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SDIV_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr&#10;\mask&#61;120526471408&#10;\match&#61;118489104&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;false";
label="timings0 \n: HPI_SDIV_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="defns&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns0 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns1 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns3 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns4 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5 system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6&#10;\eventq_index&#61;0&#10;\expr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr";
label="extraCommitLatExpr \n: TimingExprLet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.left&#10;\op&#61;timingExprAdd&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right";
label="expr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.trueExpr";
label="right \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.falseExpr.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;4";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;6";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.cond.left&#10;\op&#61;timingExprEqual&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.expr.right.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_right_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_expr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;4";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns0.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSignExtend32To64";
label="defns0 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns0_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns0.arg.reg";
label="arg \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns0_arg_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;4";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns1.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSignExtend32To64";
label="defns1 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns1_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns1.arg.reg";
label="arg \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns1_arg_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.left&#10;\op&#61;timingExprOr&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.right";
label="defns2 \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.right.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.right.right";
label="right \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_right_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_right_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.left.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns2.left.right";
label="left \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_left_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns2_left_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns3 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns3.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns3 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns3_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns3.arg.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprAbs";
label="arg \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns3_arg_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="arg \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns4 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns4.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns4.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns4.trueExpr";
label="defns4 \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns4_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="falseExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns4_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="cond \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns4_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;1";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns5 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.right";
label="arg \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.right.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.right.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.right.trueExpr";
label="right \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_right_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;2";
label="falseExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_right_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="cond \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_right_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;4";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns5.arg.left.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprAbs";
label="left \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns5_arg_left_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="arg \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.trueExpr";
label="defns6 \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.falseExpr.left&#10;\op&#61;timingExprSub&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;5";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.cond.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings0.extraCommitLatExpr.defns6.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;5";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings0_extraCommitLatExpr_defns6_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_UDIV_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr&#10;\mask&#61;120526471408&#10;\match&#61;120586256&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;false";
label="timings1 \n: HPI_UDIV_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="defns&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns0 system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns1 system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns2 system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns3 system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4&#10;\eventq_index&#61;0&#10;\expr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr";
label="extraCommitLatExpr \n: TimingExprLet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.trueExpr";
label="expr \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.falseExpr.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;4";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;4";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.cond.left&#10;\op&#61;timingExprEqual&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.expr.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_expr_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns0.reg";
label="defns0 \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns0_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;4";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns1.reg";
label="defns1 \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns1_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns2.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns2 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns2_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="arg \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns3 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns3.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns3 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns3_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns3.arg.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns3.arg.right";
label="arg \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns3_arg_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;2";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns3_arg_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.trueExpr";
label="defns4 \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.falseExpr.left&#10;\op&#61;timingExprSub&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.cond.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings1.extraCommitLatExpr.defns4.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings1_extraCommitLatExpr_defns4_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_SDIV_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr&#10;\mask&#61;122404535296&#10;\match&#61;17628662784&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;false";
label="timings2 \n: HPI_SDIV_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="defns&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns0 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns1 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns3 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns4 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5 system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6&#10;\eventq_index&#61;0&#10;\expr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr";
label="extraCommitLatExpr \n: TimingExprLet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.left&#10;\op&#61;timingExprAdd&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right";
label="expr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.trueExpr";
label="right \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.falseExpr.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;4";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;6";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.cond.left&#10;\op&#61;timingExprEqual&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.expr.right.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_right_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_expr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;4";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns0.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSignExtend32To64";
label="defns0 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns0_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns0.arg.reg";
label="arg \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns0_arg_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns1.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSignExtend32To64";
label="defns1 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns1_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\reg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns1.arg.reg";
label="arg \n: TimingExprReadIntReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns1_arg_reg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="reg \n: TimingExprSrcReg";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.left&#10;\op&#61;timingExprOr&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.right";
label="defns2 \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.right.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.right.right";
label="right \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_right_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_right_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.left.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns2.left.right";
label="left \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_left_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="right \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns2_left_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns3 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns3.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns3 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns3_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns3.arg.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprAbs";
label="arg \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns3_arg_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;0";
label="arg \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns4 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns4.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns4.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns4.trueExpr";
label="defns4 \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns4_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="falseExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns4_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="cond \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns4_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;1";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprSizeInBits";
label="defns5 \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.left&#10;\op&#61;timingExprUDiv&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.right";
label="arg \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.right.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.right.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.right.trueExpr";
label="right \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_right_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;2";
label="falseExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_right_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;2";
label="cond \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_right_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;4";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="arg&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns5.arg.left.arg&#10;\eventq_index&#61;0&#10;\op&#61;timingExprAbs";
label="left \n: TimingExprUn";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns5_arg_left_arg {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;1";
label="arg \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cond&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.cond&#10;\eventq_index&#61;0&#10;\falseExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.falseExpr&#10;\trueExpr&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.trueExpr";
label="defns6 \n: TimingExprIf";
shape=Mrecord;
fontsize=14;
fillcolor="#4f4e4a";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_falseExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.falseExpr.left&#10;\op&#61;timingExprSub&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.falseExpr.right";
label="falseExpr \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_falseExpr_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;5";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_falseExpr_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_cond {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\left&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.cond.left&#10;\op&#61;timingExprSLessThan&#10;\right&#61;system.cpu.executeFuncUnits.funcUnits3.timings2.extraCommitLatExpr.defns6.cond.right";
label="cond \n: TimingExprBin";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_cond_right {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;5";
label="right \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_cond_left {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\index&#61;3";
label="left \n: TimingExprRef";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits3_timings2_extraCommitLatExpr_defns6_trueExpr {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\value&#61;0";
label="trueExpr \n: TimingExprLiteral";
shape=Mrecord;
fontsize=14;
fillcolor="#373634";
fontcolor="#000000";
}

}

}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.opClasses&#10;\opLat&#61;6&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits4.timings00 system.cpu.executeFuncUnits.funcUnits4.timings01 system.cpu.executeFuncUnits.funcUnits4.timings02 system.cpu.executeFuncUnits.funcUnits4.timings03 system.cpu.executeFuncUnits.funcUnits4.timings04 system.cpu.executeFuncUnits.funcUnits4.timings05 system.cpu.executeFuncUnits.funcUnits4.timings06 system.cpu.executeFuncUnits.funcUnits4.timings07 system.cpu.executeFuncUnits.funcUnits4.timings08 system.cpu.executeFuncUnits.funcUnits4.timings09 system.cpu.executeFuncUnits.funcUnits4.timings10 system.cpu.executeFuncUnits.funcUnits4.timings11 system.cpu.executeFuncUnits.funcUnits4.timings12 system.cpu.executeFuncUnits.funcUnits4.timings13 system.cpu.executeFuncUnits.funcUnits4.timings14 system.cpu.executeFuncUnits.funcUnits4.timings15 system.cpu.executeFuncUnits.funcUnits4.timings16 system.cpu.executeFuncUnits.funcUnits4.timings17 system.cpu.executeFuncUnits.funcUnits4.timings18 system.cpu.executeFuncUnits.funcUnits4.timings19 system.cpu.executeFuncUnits.funcUnits4.timings20 system.cpu.executeFuncUnits.funcUnits4.timings21 system.cpu.executeFuncUnits.funcUnits4.timings22 system.cpu.executeFuncUnits.funcUnits4.timings23 system.cpu.executeFuncUnits.funcUnits4.timings24 system.cpu.executeFuncUnits.funcUnits4.timings25 system.cpu.executeFuncUnits.funcUnits4.timings26 system.cpu.executeFuncUnits.funcUnits4.timings27 system.cpu.executeFuncUnits.funcUnits4.timings28 system.cpu.executeFuncUnits.funcUnits4.timings29 system.cpu.executeFuncUnits.funcUnits4.timings30 system.cpu.executeFuncUnits.funcUnits4.timings31 system.cpu.executeFuncUnits.funcUnits4.timings32 system.cpu.executeFuncUnits.funcUnits4.timings33 system.cpu.executeFuncUnits.funcUnits4.timings34 system.cpu.executeFuncUnits.funcUnits4.timings35 system.cpu.executeFuncUnits.funcUnits4.timings36 system.cpu.executeFuncUnits.funcUnits4.timings37 system.cpu.executeFuncUnits.funcUnits4.timings38 system.cpu.executeFuncUnits.funcUnits4.timings39 system.cpu.executeFuncUnits.funcUnits4.timings40 system.cpu.executeFuncUnits.funcUnits4.timings41 system.cpu.executeFuncUnits.funcUnits4.timings42 system.cpu.executeFuncUnits.funcUnits4.timings43 system.cpu.executeFuncUnits.funcUnits4.timings44 system.cpu.executeFuncUnits.funcUnits4.timings45 system.cpu.executeFuncUnits.funcUnits4.timings46 system.cpu.executeFuncUnits.funcUnits4.timings47 system.cpu.executeFuncUnits.funcUnits4.timings48 system.cpu.executeFuncUnits.funcUnits4.timings49 system.cpu.executeFuncUnits.funcUnits4.timings50 system.cpu.executeFuncUnits.funcUnits4.timings51 system.cpu.executeFuncUnits.funcUnits4.timings52 system.cpu.executeFuncUnits.funcUnits4.timings53 system.cpu.executeFuncUnits.funcUnits4.timings54";
label="funcUnits4 \n: HPI_FloatSimdFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses00 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses01 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses02 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses03 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses04 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses05 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses06 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses07 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses08 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses09 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses10 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses11 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses12 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses13 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses14 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses15 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses16 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses17 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses18 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses19 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses20 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses21 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses22 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses23 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses24 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses25 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses26 system.cpu.executeFuncUnits.funcUnits4.opClasses.opClasses27";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses00 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatAdd";
label="opClasses00 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses01 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatCmp";
label="opClasses01 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses02 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatCvt";
label="opClasses02 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses03 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatMult";
label="opClasses03 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses04 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatDiv";
label="opClasses04 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses05 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatSqrt";
label="opClasses05 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses06 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatMisc";
label="opClasses06 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses07 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatMultAcc";
label="opClasses07 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses08 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdAdd";
label="opClasses08 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses09 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdAddAcc";
label="opClasses09 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses10 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdAlu";
label="opClasses10 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses11 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdCmp";
label="opClasses11 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses12 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdCvt";
label="opClasses12 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses13 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdMisc";
label="opClasses13 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses14 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdMult";
label="opClasses14 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses15 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdMultAcc";
label="opClasses15 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses16 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdShift";
label="opClasses16 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses17 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdShiftAcc";
label="opClasses17 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses18 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdSqrt";
label="opClasses18 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses19 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatAdd";
label="opClasses19 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses20 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatAlu";
label="opClasses20 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses21 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatCmp";
label="opClasses21 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses22 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatCvt";
label="opClasses22 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses23 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatDiv";
label="opClasses23 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses24 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatMisc";
label="opClasses24 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses25 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatMult";
label="opClasses25 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses26 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatMultAcc";
label="opClasses26 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_opClasses_opClasses27 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;SimdFloatSqrt";
label="opClasses27 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings00 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VUZP_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009360&#10;\match&#61;4088529152&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings00.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings00 \n: HPI_VUZP_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings00_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings01 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VZIP_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088529280&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings01.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings01 \n: HPI_VZIP_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings01_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings02 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;Vadd2hALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4060088320&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings02.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings02 \n: HPI_VADD2H_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings02_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings03 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VaddhnALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666896&#10;\match&#61;4068475904&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings03.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings03 \n: HPI_VADDHN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings03_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings04 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VaddlALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889680&#10;\match&#61;4068474880&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings04.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings04 \n: HPI_VADDL_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings04_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings05 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VADDW_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889680&#10;\match&#61;4068475136&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings05.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 3 3 0&#10;\suppress&#61;false";
label="timings05 \n: HPI_VADDW_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings05_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings06 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VHADD_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889104&#10;\match&#61;4060086272&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings06.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings06 \n: HPI_VHADD_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings06_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings07 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VpadalALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009168&#10;\match&#61;4088399360&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings07.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings07 \n: HPI_VPADAL_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings07_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings08 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VpaddhALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4060089104&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings08.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings08 \n: HPI_VPADDH_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings08_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings09 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VpaddsALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547763984&#10;\match&#61;4076866816&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings09.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings09 \n: HPI_VPADDS_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings09_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings10 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VpaddlALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009168&#10;\match&#61;4088398336&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings10.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings10 \n: HPI_VPADDL_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings10_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings11 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VRADDHN_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666896&#10;\match&#61;4085253120&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings11.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings11 \n: HPI_VRADDHN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings11_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings12 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VrhaddALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889616&#10;\match&#61;4060086528&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings12.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings12 \n: HPI_VRHADD_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings12_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings13 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VqaddALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889616&#10;\match&#61;4060086288&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings13.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings13 \n: HPI_VQADD_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings13_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings14 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VandqALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548812560&#10;\match&#61;4060086544&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings14.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 5 5 5 5 5 5 5 5 0&#10;\suppress&#61;false";
label="timings14 \n: HPI_VANDQ_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings14_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings15 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VbicALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548812560&#10;\match&#61;4061135120&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings15.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 5 5 5 5 5 5 5 5 0&#10;\suppress&#61;false";
label="timings15 \n: HPI_VBIC_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings15_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings16 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VbifALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4076863760&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings16.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 5 5 5 5 5 5 5 5 5 5 5 5 0&#10;\suppress&#61;false";
label="timings16 \n: HPI_VBIF_ETC_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings16_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings17 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VacgeALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4076867088&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings17.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings17 \n: HPI_VACGE_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings17_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings18 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VceqALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547763984&#10;\match&#61;4060089856&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings18.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings18 \n: HPI_VCEQ_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings18_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings19 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VceqiALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4076865552&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings19.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings19 \n: HPI_VCEQI_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings19_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings20 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VCEQII_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549008272&#10;\match&#61;4088463616&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings20.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings20 \n: HPI_VCEQII_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings20_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings21 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VTST_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4060088336&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings21.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings21 \n: HPI_VTST_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings21_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings22 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VCLZ_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088398976&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings22.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings22 \n: HPI_VCLZ_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings22_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings23 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VCNT_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088399104&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings23.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings23 \n: HPI_VCNT_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings23_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings24 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VCNT_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548808720&#10;\match&#61;4071620608&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings24.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings24 \n: HPI_VEXT_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings24_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings25 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMAXI_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889600&#10;\match&#61;4060087808&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings25.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings25 \n: HPI_VMAXI_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings25_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings26 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMAXS_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4060090112&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings26.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings26 \n: HPI_VMAXS_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings26_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings27 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VNEGI_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549008272&#10;\match&#61;4088464256&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings27.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings27 \n: HPI_VNEGI_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings27_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings28 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VNEGF_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120523263696&#10;\match&#61;246483520&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings28.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings28 \n: HPI_VNEGF_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings28_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings29 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VREVN_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549008912&#10;\match&#61;4088397824&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings29.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings29 \n: HPI_VREVN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings29_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings30 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VQNEG_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088399744&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings30.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 3 3 3 3 3 3 3 3 3 0&#10;\suppress&#61;false";
label="timings30 \n: HPI_VQNEG_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings30_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings31 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VSWP_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088528896&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings31.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings31 \n: HPI_VSWP_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings31_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings32 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VTRN_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009296&#10;\match&#61;4088529024&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings32.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings32 \n: HPI_VTRN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings32_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings33 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VPMAX_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889600&#10;\match&#61;4060088832&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings33.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings33 \n: HPI_VPMAX_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings33_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings34 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VPMAXF_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124545666832&#10;\match&#61;4076867328&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings34.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 0&#10;\suppress&#61;false";
label="timings34 \n: HPI_VPMAXF_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings34_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings35 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMOVN_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009360&#10;\match&#61;4088529408&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings35.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 0&#10;\suppress&#61;false";
label="timings35 \n: HPI_VMOVN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings35_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings36 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMRS_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120527458064&#10;\match&#61;250677776&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings36.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 5 5 5 5 5 5 0&#10;\suppress&#61;false";
label="timings36 \n: HPI_VMRS_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings36_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings37 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMOV_register_A1&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124548812560&#10;\match&#61;4062183696&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings37.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 5 5 5 5 5 5 0&#10;\suppress&#61;false";
label="timings37 \n: HPI_VMOV_immediate_A1";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings37_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings38 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMOV_register_A2&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120523263696&#10;\match&#61;246417984&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings38.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 5 5 5 5 5 5 4 4 4 4 4 4 4 4 0&#10;\suppress&#61;false";
label="timings38 \n: HPI_VMOV_register_A2";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings38_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings39 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VQMOVN_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549009168&#10;\match&#61;4088529408&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings39.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings39 \n: HPI_VQMOVN_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings39_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings40 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VMOVL_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124529348560&#10;\match&#61;4068477456&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings40.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 4 4 4 4 0&#10;\suppress&#61;false";
label="timings40 \n: HPI_VMOVL_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings40_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings41 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VDIV32_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;9&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522280784&#10;\match&#61;243272192&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings41.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 20 4 4 0&#10;\suppress&#61;false";
label="timings41 \n: HPI_VDIV32_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings41_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings42 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VDIV64_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;18&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120522280784&#10;\match&#61;243272448&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings42.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 20 4 4 0&#10;\suppress&#61;false";
label="timings42 \n: HPI_VDIV64_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings42_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings43 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VSQRT32_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;9&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120523263952&#10;\match&#61;246483648&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings43.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;false";
label="timings43 \n: HPI_VSQRT32_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings43_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings44 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_VSQRT64_A32&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;18&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;120523263952&#10;\match&#61;246483904&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings44.opClasses&#10;\srcRegsRelativeLats&#61;&#10;\suppress&#61;false";
label="timings44 \n: HPI_VSQRT64_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings44_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings45 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;VmuliALU&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124528889616&#10;\match&#61;4060088592&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings45.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 0 0 0 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings45 \n: HPI_VMULI_A32";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings45_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings46 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_FMADD_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547792896&#10;\match&#61;17699962880&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings46.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 0 0 0 0 1 1 0 0 0 0 0&#10;\suppress&#61;false";
label="timings46 \n: HPI_FMADD_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings46_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings47 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_FMSUB_D_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124547792896&#10;\match&#61;17699995648&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings47.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 0 0 0 0 1 1 0 0 0 0 0&#10;\suppress&#61;false";
label="timings47 \n: HPI_FMSUB_D_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings47_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings48 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_FMOV_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124549856256&#10;\match&#61;17685299200&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings48.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 0&#10;\suppress&#61;false";
label="timings48 \n: HPI_FMOV_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings48_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings49 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_SUB_vector_scalar_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124002565120&#10;\match&#61;18759058432&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings49.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 4&#10;\suppress&#61;false";
label="timings49 \n: HPI_ADD_SUB_vector_scalar_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings49_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings50 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_ADD_SUB_vector_vector_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;122928823296&#10;\match&#61;17416881152&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings50.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 4&#10;\suppress&#61;false";
label="timings50 \n: HPI_ADD_SUB_vector_vector_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings50_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings51 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_FDIV_scalar_32_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;6&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124552018944&#10;\match&#61;17685288960&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings51.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 20 4&#10;\suppress&#61;false";
label="timings51 \n: HPI_FDIV_scalar_32_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings51_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings52 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_FDIV_scalar_64_A64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;15&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;124552018944&#10;\match&#61;17689483264&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings52.opClasses&#10;\srcRegsRelativeLats&#61;0 0 0 20 4&#10;\suppress&#61;false";
label="timings52 \n: HPI_FDIV_scalar_64_A64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings52_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings53 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultA64Vfp&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;17179869184&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings53.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 2&#10;\suppress&#61;false";
label="timings53 \n: HPI_DefaultA64Vfp";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings53_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings54 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultVfp&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;0&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits4.timings54.opClasses&#10;\srcRegsRelativeLats&#61;5 5 5 5 5 5 2 2 2 2 2 2 2 2 0&#10;\suppress&#61;false";
label="timings54 \n: HPI_DefaultVfp";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits4_timings54_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;5&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits5.opClasses&#10;\opLat&#61;1&#10;\timings&#61;system.cpu.executeFuncUnits.funcUnits5.timings0 system.cpu.executeFuncUnits.funcUnits5.timings1";
label="funcUnits5 \n: HPI_MemFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits5.opClasses.opClasses0 system.cpu.executeFuncUnits.funcUnits5.opClasses.opClasses1 system.cpu.executeFuncUnits.funcUnits5.opClasses.opClasses2 system.cpu.executeFuncUnits.funcUnits5.opClasses.opClasses3";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_opClasses_opClasses0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;MemRead";
label="opClasses0 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_opClasses_opClasses1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;MemWrite";
label="opClasses1 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_opClasses_opClasses2 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatMemRead";
label="opClasses2 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_opClasses_opClasses3 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;FloatMemWrite";
label="opClasses3 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_timings0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultMem&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;2&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits5.timings0.opClasses&#10;\srcRegsRelativeLats&#61;1 1 1 1 1 2&#10;\suppress&#61;false";
label="timings0 \n: HPI_DefaultMem";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_timings0_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_timings1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="description&#61;HPI_DefaultMem64&#10;\eventq_index&#61;0&#10;\extraAssumedLat&#61;3&#10;\extraCommitLat&#61;0&#10;\extraCommitLatExpr&#61;Null&#10;\mask&#61;17179869184&#10;\match&#61;17179869184&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits5.timings1.opClasses&#10;\srcRegsRelativeLats&#61;2&#10;\suppress&#61;false";
label="timings1 \n: HPI_DefaultMem64";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits5_timings1_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits6 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="cantForwardFromFUIndices&#61;&#10;\eventq_index&#61;0&#10;\issueLat&#61;1&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits6.opClasses&#10;\opLat&#61;1&#10;\timings&#61;";
label="funcUnits6 \n: HPI_MiscFU";
shape=Mrecord;
fontsize=14;
fillcolor="#9f9c95";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits6_opClasses {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClasses&#61;system.cpu.executeFuncUnits.funcUnits6.opClasses.opClasses0 system.cpu.executeFuncUnits.funcUnits6.opClasses.opClasses1";
label="opClasses \n: MinorOpClassSet";
shape=Mrecord;
fontsize=14;
fillcolor="#84827c";
fontcolor="#000000";
subgraph cluster_system_cpu_executeFuncUnits_funcUnits6_opClasses_opClasses0 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;IprAccess";
label="opClasses0 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

subgraph cluster_system_cpu_executeFuncUnits_funcUnits6_opClasses_opClasses1 {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0&#10;\opClass&#61;InstPrefetch";
label="opClasses1 \n: MinorOpClass";
shape=Mrecord;
fontsize=14;
fillcolor="#6a6863";
fontcolor="#000000";
}

}

}

}

subgraph cluster_system_cpu_isa {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="decoderFlavour&#61;Generic&#10;\eventq_index&#61;0&#10;\fpsid&#61;1090793632&#10;\id_aa64afr0_el1&#61;0&#10;\id_aa64afr1_el1&#61;0&#10;\id_aa64dfr0_el1&#61;1052678&#10;\id_aa64dfr1_el1&#61;0&#10;\id_aa64isar0_el1&#61;0&#10;\id_aa64isar1_el1&#61;16777232&#10;\id_aa64mmfr0_el1&#61;15728642&#10;\id_aa64mmfr1_el1&#61;1052672&#10;\id_aa64mmfr2_el1&#61;0&#10;\id_isar0&#61;34607377&#10;\id_isar1&#61;34677009&#10;\id_isar2&#61;555950401&#10;\id_isar3&#61;17899825&#10;\id_isar4&#61;268501314&#10;\id_isar5&#61;0&#10;\id_mmfr0&#61;270536963&#10;\id_mmfr1&#61;0&#10;\id_mmfr2&#61;19070976&#10;\id_mmfr3&#61;34611729&#10;\impdef_nop&#61;false&#10;\midr&#61;0&#10;\pmu&#61;Null&#10;\sve_vl_se&#61;1&#10;\system&#61;system";
label="isa \n: ArmISA";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

subgraph cluster_system_cpu_tracer {
fontname=Arial;
color="#000000";
style="rounded, filled";
tooltip="eventq_index&#61;0";
label="tracer \n: ExeTracer";
shape=Mrecord;
fontsize=14;
fillcolor="#bab6ae";
fontcolor="#000000";
}

}

}

}

system_system_port -> system_membus_slave  [dir=forward];
system_membus_master -> system_mem_ctrls_port  [dir=forward];
system_membus_slave -> system_cpu_icache_mem_side  [dir=back];
system_membus_slave -> system_cpu_dcache_mem_side  [dir=back];
system_membus_slave -> system_cpu_itb_walker_cache_mem_side  [dir=back];
system_membus_slave -> system_cpu_dtb_walker_cache_mem_side  [dir=back];
system_cpu_icache_port -> system_cpu_icache_cpu_side  [dir=forward];
system_cpu_dcache_port -> system_cpu_dcache_cpu_side  [dir=forward];
system_cpu_dtb_walker_port -> system_cpu_dtb_walker_cache_cpu_side  [dir=forward];
system_cpu_itb_walker_port -> system_cpu_itb_walker_cache_cpu_side  [dir=forward];
}
custom_mark10
</details>

# gem5 README

The main website can be found at http://www.gem5.org

A good starting point is http://www.gem5.org/about, and for
more information about building the simulator and getting started
please see http://www.gem5.org/documentation and
http://www.gem5.org/documentation/learning_gem5/introduction.

To build gem5, you will need the following software: g++ or clang,
Python (gem5 links in the Python interpreter), SCons, SWIG, zlib, m4,
and lastly protobuf if you want trace capture and playback
support. Please see http://www.gem5.org/documentation/general_docs/building
for more details concerning the minimum versions of the aforementioned tools.

Once you have all dependencies resolved, type 'scons
build/<ARCH>/gem5.opt' where ARCH is one of ALPHA, ARM, NULL, MIPS,
POWER, SPARC, or X86. This will build an optimized version of the gem5
binary (gem5.opt) for the the specified architecture. See
http://www.gem5.org/documentation/general_docs/building for more details and
options.

The basic source release includes these subdirectories:
   - configs: example simulation configuration scripts
   - ext: less-common external packages needed to build gem5
   - src: source code of the gem5 simulator
   - system: source for some optional system software for simulated systems
   - tests: regression tests
   - util: useful utility programs and files

To run full-system simulations, you will need compiled system firmware
(console and PALcode for Alpha), kernel binaries and one or more disk
images.

If you have questions, please send mail to gem5-users@gem5.org

Enjoy using gem5 and please share your modifications and extensions.
