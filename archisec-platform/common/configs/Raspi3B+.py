import m5
import math


from m5.defines import buildEnv
from m5.objects import *
from m5.util import addToPath, fatal, warn
from m5.util.fdthelper import *


from m5.objects import *

addToPath('$GEM5_PATH/configs')
from common.Caches import *
from common.cores.arm import HPI
from common.cores.arm import ex5_big
from ruby import Ruby
#from ruby import create_topology, create_directories
#from ruby import send_evicts

import argparse

global system,root
root = None
class MemBus(SystemXBar):
    badaddr_responder = BadAddr(warn_access="warn")
    default = Self.badaddr_responder.pio
class ArmBaremetal(ArmFsWorkload):
    """ Baremetal workload """
    dtb_addr = 0

    def __init__(self, obj, system, **kwargs):
        super(ArmBaremetal, self).__init__(**kwargs)

        self.object_file = obj

class Cache_Config:
    #WalkCache=
    WalkCache=Cache#Cache#ex5_big.WalkCache
    L1I=L1_ICache#L1_ICache#ex5_big.L1I
    L1D=L1_DCache#L1_DCache#ex5_big.L1D
    L2=L2Cache#L2Cache#ex5_big.L2
#DerivO3CPU(),TimingSimpleCPU(),MinorCPU()]
CPU_Config=MinorCPU
class WalkCache(Cache_Config.WalkCache):
    tag_latency = 4
    data_latency = 4
    response_latency = 4
    mshrs = 6
    tgts_per_mshr = 8
    size = '2kB'
    assoc = 8
    write_buffers = 16
    # the x86 table walker actually writes to the table-walker cache
    if buildEnv['TARGET_ISA'] == 'x86':
        is_read_only = False
    else:
        is_read_only = True
        # Writeback clean lines as well
        writeback_clean = True

class IOCache(Cache):
    assoc = 8
    tag_latency = 50
    data_latency = 50
    response_latency = 50
    mshrs = 20
    size = '1kB'
    tgts_per_mshr = 12


class L1ICache(Cache_Config.L1I):
    """Simple L1 instruction cache with default values"""

    # Set the default size
    size = '16kB'
    assoc = 2
    tag_latency = 2
    data_latency = 2
    response_latency = 2
    mshrs = 4
    tgts_per_mshr = 20

    #SimpleOpts.add_option('--l1i_size',
    #                      help="L1 instruction cache size. Default: %s" % size)

class L1DCache(Cache_Config.L1D):
    """Simple L1 data cache with default values"""
    #write_buffers = 16
    # Set the default size
    size = '64kB'
    assoc = 2
    tag_latency = 2
    data_latency = 2
    response_latency = 2
    mshrs = 4
    tgts_per_mshr = 20

    #SimpleOpts.add_option('--l1d_size',
    #                    help="L1 data cache size. Default: %s" % size)


class L2(Cache_Config.L2):
    """Simple L2 Cache with default values"""

    # Default parameters
    size = '1MB'
    assoc = 8
    tag_latency = 2
    data_latency = 2
    response_latency = 40
    mshrs = 10
    tgts_per_mshr = 12
    #clusivity='mostly_excl'

    #SimpleOpts.add_option('--l2_size', help="L2 cache size. Default: %s" % size)









class MySystem(ArmSystem):
    #system = System()
    def __init__(self,args,**kwargs):
        super(MySystem, self).__init__(**kwargs)
        self.clk_domain = SrcClockDomain()
        self.voltage_domain = VoltageDomain(voltage="1.0V")
        self.realview = VExpress_GEM5_V2()

        self.vncserver = VncServer()

        self.iobus = IOXBar()
        self.bridge = Bridge(delay='50ns')
        self.terminal = Terminal()

        self.clk_domain.clock = '1.4GHz'#raspberry pi 3 b+
    
        self.clk_domain.voltage_domain =  self.voltage_domain 


        if hasattr(self.realview.gic, 'cpu_addr'):
                self.gic_cpu_addr = self.realview.gic.cpu_addr
                self.flags_addr = self.realview.realview_io.pio_addr + 0x30



        self.mem_mode = 'timing'
        mem_size = '1GB'
        mem_range = self.realview._mem_regions[0]
        self.mem_ranges = [ AddrRange(start=mem_range.start, size=mem_size) ]

        #self.mem_ranges = [AddrRange('512MB')]    valid que pour x86

        #DerivO3CPU(),TimingSimpleCPU(),MinorCPU()]
        if args.ruby:
            self.cpus = [ DerivO3CPU(cpu_id=i,clk_domain=self.clk_domain) for i in range(args.cpu)] 
        else :
            try:
                self.cpus = [ args.cpu_type(cpu_id=i,clk_domain=self.clk_domain) for i in range(args.cpu)] 
            except:
                self.cpus = [ CPU_Config(cpu_id=i,clk_domain=self.clk_domain) for i in range(args.cpu)] 

        self.membus = MemBus()
        self.membus.badaddr_responder.warn_access = "warn"
        self.bridge.master = self.iobus.slave
        self.bridge.slave = self.membus.master  

        self._mem_ctrl=DDR3_1600_8x8()
        self.mem_ctrl = self._mem_ctrl.controller()
        #self.mem_ctrl =DriveMemClass(self.mem_ranges[0])
        self._mem_ctrl.range = self.mem_ranges[0]
        print("DDR range =" +hex((self._mem_ctrl.range.start)) +":"+hex((self._mem_ctrl.range.end)))
        if not args.ruby:
            self.membus.master =self.mem_ctrl.port
            self.system_port = self.membus.slave  

        if args.caches:
            if args.ruby:
                self.caches_system=MyCacheSystem()
                self.caches_system.setup( self, self.cpus, [self.mem_ctrl])

            else:

                if not args.no_l2:
                    self.toL2Bus = L2XBar(width=64, clk_domain=self.clk_domain)
                print("caches enabled\n")
                for cpu in self.cpus:
                    cpu.icache = L1ICache(clk_domain=self.clk_domain)
                    cpu.dcache = L1DCache(clk_domain=self.clk_domain)
                    cpu.walk_cache_i=WalkCache(clk_domain=self.clk_domain)
                    cpu.walk_cache_d=WalkCache(clk_domain=self.clk_domain)
                # Connect the instruction and data caches to the CPU
                    cpu.icache_port=cpu.icache.cpu_side
                    cpu.dcache_port=cpu.dcache.cpu_side
                    cpu.mmu.walker_d_xbar=L2XBar(width=64)
                    cpu.mmu.walker_i_xbar=L2XBar(width=64)
                    cpu.mmu.walker_i_xbar.mem_side_ports=cpu.walk_cache_i.cpu_side
                    cpu.mmu.walker_d_xbar.mem_side_ports=cpu.walk_cache_d.cpu_side
                    cpu.mmu.walker_d_xbar.cpu_side_ports=cpu.mmu.itb_walker.port
                    cpu.mmu.walker_i_xbar.cpu_side_ports=cpu.mmu.dtb_walker.port
                    cpu.mmu.walker_d_xbar.cpu_side_ports=cpu.mmu.stage2_dtb_walker.port
                    cpu.mmu.walker_i_xbar.cpu_side_ports=cpu.mmu.stage2_itb_walker.port
                # Hook the CPU ports up to the l2bus
                    if not args.no_l2:
                        self.toL2Bus.cpu_side_ports=cpu.icache.mem_side
                        self.toL2Bus.cpu_side_ports=cpu.dcache.mem_side
                        self.toL2Bus.cpu_side_ports=cpu.walk_cache_i.mem_side
                        self.toL2Bus.cpu_side_ports=cpu.walk_cache_d.mem_side
                    else:
                        cpu.icache.mem_side=self.membus
                        cpu.dcache.mem_side=self.membus
                        cpu.walk_cache.mem_side.master=self.membus
                if not args.no_l2:
                    self.l2cache = L2(clk_domain=self.clk_domain)
                    self.l2cache.size=args.L2_size
                    self.l2cache.assoc=args.L2_assoc
                    self.toL2Bus.mem_side_ports=self.l2cache.cpu_side
                    self.membus.cpu_side_ports=self.l2cache.mem_side
        else:
            print("no caches enabled\n")
            for cpu in self.cpus:
               cpu.icache_port = self.membus.slave
               cpu.dcache_port = self.membus.slave  
               cpu.mmu.itb_walker.port=self.membus.cpu_side_ports
               cpu.mmu.dtb_walker.port=self.membus.cpu_side_ports
               cpu.mmu.stage2_itb_walker.port=self.membus.cpu_side_ports
               cpu.mmu.stage2_dtb_walker.port=self.membus.cpu_side_ports


        for cpu in self.cpus:
            if(args.wait_for_gdb):
                cpu.wait_for_remote_gdb = 'True'

            cpu.createInterruptController()

        #marche pas sur ARM 
            if m5.defines.buildEnv['TARGET_ISA'] == "x86":
                cpu.interrupts[0].pio = self.membus.master
                cpu.interrupts[0].int_master = self.membus.slave
                cpu.interrupts[0].int_slave = self.membus.master


        # Resolve the real platform name, the original machine_type
        # variable might have been an alias.


        # Attach any PCI devices this platform supports

        # EOT character on UART will end the simulation
        self.realview.uart[0].end_on_eot = True

        self.realview.attachPciDevices()
        self.realview.attachOnChipIO(self.membus, self.bridge)
        # Attach off-chip devices
        self.realview.attachIO(self.iobus)
        self.auto_reset_addr = True
        self.reset_addr = 0
        # Using GICv3
        self.realview.gic.gicv4 = False

        self.highest_el_is_64 = True
        self.release.add(ArmExtension('SECURITY'))
        self.release.add(ArmExtension('VIRTUALIZATION'))

        if(args.caches):
            self.iocache = IOCache(addr_ranges=[self.mem_ranges[0]])
            self.iocache.mem_side = self.membus.slave
            self.iocache.cpu_side = self.iobus.master
        else:
            self.dmabridge = Bridge(delay='50ns', ranges=[self.mem_ranges[0]])
            self.dmabridge.master = self.membus.slave
            self.dmabridge.slave = self.iobus.master



        if(args.full_system):


            #try:
            self.workload=ArmFsLinux(
            #atags_addr=0x88000000,
            command_line=args.boot_args,object_file=args.bin,
            load_addr_offset=0x80000000,dtb_filename=m5.options.outdir+'/system.dtb',
            #boot_loader="system/arm/binaries/"+str(args.bootmem),
            cpu_release_addr=0x88000000,)
            #except:
            #    self.reset_addr=0
            #    self.kernel=args.bin
            #    if(args.bootmem!=None):
            #        self.highest_el_is_64=True
            #        self.load_offset=0x80000000
            #        self.atags_addr=0x8000000
            #        self.boot_loader="self/arm/binaries/"+str(args.bootmem)
            #        if not hasattr(self.realview.gic, 'cpu_addr'):
            #            self.flags_addr = 0x30
            try:
                self.generateDtb(m5.options.outdir, 'system.dtb')
            except: 
                self.generateDtb(m5.options.outdir+'/system.dtb')

            print(m5.options.outdir+'/system.dtb')
    
            for cpu in self.cpus:
                cpu.createThreads()  
                cpu.isa[0].pmu = ArmPMU(interrupt=ArmPPI(num=0))
                cpu.isa[0].pmu.addArchEvents(cpu=cpu,  itb=cpu.mmu.itb, dtb=cpu.mmu.dtb,
                                          icache=getattr(cpu, 'icache', None),
                                          dcache=getattr(cpu, 'dcache', None),
                                          l2cache=getattr(self, 'l2', None))

        else:
            #process = Process()  #LiveProcess() ????    
            #process.cmd = []
            process=Process()
            process.cmd = [args.bin]
            #self.workload=ArmFsWorkload(atags_addr=0,object_file=args.bin)
            print("top")
            for cpu in self.cpus:
                cpu.workload = process
                cpu.createThreads()  
                cpu.isa[0].pmu = ArmPMU(interrupt=ArmPPI(num=0))
                cpu.isa[0].pmu.addArchEvents(cpu=cpu, itb=cpu.mmu.itb,dtb=cpu.mmu.dtb,
                                         icache=getattr(cpu, 'icache', None),
                                         dcache=getattr(cpu, 'dcache', None),
                                         l2cache=getattr(self, 'l2', None))