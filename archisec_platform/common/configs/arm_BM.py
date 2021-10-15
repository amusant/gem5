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

class Cache_Config:
    #WalkCache=
    WalkCache=Cache#Cache#ex5_big.WalkCache
    L1I=L1_ICache#L1_ICache#ex5_big.L1I
    L1D=L1_DCache#L1_DCache#ex5_big.L1D
    L2=L2Cache#L2Cache#ex5_big.L2
#DerivO3CPU(),TimingSimpleCPU(),MinorCPU()]
CPU_Config=DerivO3CPU()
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

#ruby caches




"""
def create_system( system, dma_ports, bootmem,full_system,ruby_system,l1i_size,l1i_assoc,l1d_size,l1d_assoc,send_evicts=True):
    system.ruby = RubySystem()
    ruby = system.ruby

    # Generate pseudo filesystem
    FileSystemConfig.config_filesystem(system, options)

    # Create the network object
    (network, IntLinkClass, ExtLinkClass, RouterClass, InterfaceClass) = \
        Network.create_network(options, ruby)
    ruby.network = network

    if buildEnv['PROTOCOL'] != 'MESI_Two_Level':
        fatal("This script requires the MESI_Two_Level protocol to be built.")

    cpu_sequencers = []

    #
    # The ruby network creation expects the list of nodes in the system to be
    # consistent with the NetDest list.  Therefore the l1 controller nodes must be
    # listed before the directory nodes and directory nodes before dma nodes, etc.
    #
    l1_cntrl_nodes = []
    l2_cntrl_nodes = []
    dma_cntrl_nodes = []

    #
    # Must create the individual controllers before the network to ensure the
    # controller constructors are called before the network constructor
    #
    l2_bits = int(math.log(1, 2)) #1= num l2 cache 
    block_size_bits = int(math.log(64, 2))#64=cache line size

    for i in range(system.cpus):
        #
        # First create the Ruby objects associated with this cpu
        #
        l1i_cache = L1Cache(size = l1i_size,
                            assoc = l1i_assoc,
                            start_index_bit = block_size_bits,
                            is_icache = True)
        l1d_cache = L1Cache(size = l1d_size,
                            assoc = l1d_assoc,
                            start_index_bit = block_size_bits,
                            is_icache = False)

        prefetcher = RubyPrefetcher.Prefetcher()

        # the ruby random tester reuses num_cpus to specify the
        # number of cpu ports connected to the tester object, which
        # is stored in system.cpu. because there is only ever one
        # tester object, num_cpus is not necessarily equal to the
        # size of system.cpu; therefore if len(system.cpu) == 1
        # we use system.cpu[0] to set the clk_domain, thereby ensuring
        # we don't index off the end of the cpu list.
        if len(system.cpus) == 1:
            clk_domain = system.cpus[0].clk_domain
        else:
            clk_domain = system.cpus[i].clk_domain

        l1_cntrl = L1Cache_Controller(version = i, L1Icache = l1i_cache,
                                      L1Dcache = l1d_cache,
                                      l2_select_num_bits = l2_bits,
                                      send_evictions = send_evicts,
                                      prefetcher = prefetcher,
                                      ruby_system = ruby_system,
                                      clk_domain = clk_domain,
                                      transitions_per_cycle = options.ports,
                                      enable_prefetch = False)

        cpu_seq = RubySequencer(version = i, icache = l1i_cache,
                                dcache = l1d_cache, clk_domain = clk_domain,
                                ruby_system = ruby_system)


        l1_cntrl.sequencer = cpu_seq
        exec("ruby_system.l1_cntrl%d = l1_cntrl" % i)

        # Add controllers and sequencers to the appropriate lists
        cpu_sequencers.append(cpu_seq)
        l1_cntrl_nodes.append(l1_cntrl)

        # Connect the L1 controllers and the network
        l1_cntrl.mandatoryQueue = MessageBuffer()
        l1_cntrl.requestFromL1Cache = MessageBuffer()
        l1_cntrl.requestFromL1Cache.master = ruby_system.network.slave
        l1_cntrl.responseFromL1Cache = MessageBuffer()
        l1_cntrl.responseFromL1Cache.master = ruby_system.network.slave
        l1_cntrl.unblockFromL1Cache = MessageBuffer()
        l1_cntrl.unblockFromL1Cache.master = ruby_system.network.slave

        l1_cntrl.optionalQueue = MessageBuffer()

        l1_cntrl.requestToL1Cache = MessageBuffer()
        l1_cntrl.requestToL1Cache.slave = ruby_system.network.master
        l1_cntrl.responseToL1Cache = MessageBuffer()
        l1_cntrl.responseToL1Cache.slave = ruby_system.network.master


    l2_index_start = block_size_bits + l2_bits

    for i in range(options.num_l2caches):
        #
        # First create the Ruby objects associated with this cpu
        #
        l2_cache = L2Cache(size = options.l2_size,
                           assoc = options.l2_assoc,
                           start_index_bit = l2_index_start)

        l2_cntrl = L2Cache_Controller(version = i,
                                      L2cache = l2_cache,
                                      transitions_per_cycle = options.ports,
                                      ruby_system = ruby_system)

        exec("ruby_system.l2_cntrl%d = l2_cntrl" % i)
        l2_cntrl_nodes.append(l2_cntrl)

        # Connect the L2 controllers and the network
        l2_cntrl.DirRequestFromL2Cache = MessageBuffer()
        l2_cntrl.DirRequestFromL2Cache.master = ruby_system.network.slave
        l2_cntrl.L1RequestFromL2Cache = MessageBuffer()
        l2_cntrl.L1RequestFromL2Cache.master = ruby_system.network.slave
        l2_cntrl.responseFromL2Cache = MessageBuffer()
        l2_cntrl.responseFromL2Cache.master = ruby_system.network.slave

        l2_cntrl.unblockToL2Cache = MessageBuffer()
        l2_cntrl.unblockToL2Cache.slave = ruby_system.network.master
        l2_cntrl.L1RequestToL2Cache = MessageBuffer()
        l2_cntrl.L1RequestToL2Cache.slave = ruby_system.network.master
        l2_cntrl.responseToL2Cache = MessageBuffer()
        l2_cntrl.responseToL2Cache.slave = ruby_system.network.master


    # Run each of the ruby memory controllers at a ratio of the frequency of
    # the ruby system
    # clk_divider value is a fix to pass regression.
    ruby_system.memctrl_clk_domain = DerivedClockDomain(
                                          clk_domain = ruby_system.clk_domain,
                                          clk_divider = 3)

    mem_dir_cntrl_nodes, rom_dir_cntrl_node = create_directories(
        options, bootmem, ruby_system, system)
    dir_cntrl_nodes = mem_dir_cntrl_nodes[:]
    if rom_dir_cntrl_node is not None:
        dir_cntrl_nodes.append(rom_dir_cntrl_node)
    for dir_cntrl in dir_cntrl_nodes:
        # Connect the directory controllers and the network
        dir_cntrl.requestToDir = MessageBuffer()
        dir_cntrl.requestToDir.slave = ruby_system.network.master
        dir_cntrl.responseToDir = MessageBuffer()
        dir_cntrl.responseToDir.slave = ruby_system.network.master
        dir_cntrl.responseFromDir = MessageBuffer()
        dir_cntrl.responseFromDir.master = ruby_system.network.slave
        dir_cntrl.responseFromMemory = MessageBuffer()


    for i, dma_port in enumerate(dma_ports):
        # Create the Ruby objects associated with the dma controller
        dma_seq = DMASequencer(version = i, ruby_system = ruby_system,
                               slave = dma_port)

        dma_cntrl = DMA_Controller(version = i, dma_sequencer = dma_seq,
                                   transitions_per_cycle = options.ports,
                                   ruby_system = ruby_system)

        exec("ruby_system.dma_cntrl%d = dma_cntrl" % i)
        dma_cntrl_nodes.append(dma_cntrl)

        # Connect the dma controller to the network
        dma_cntrl.mandatoryQueue = MessageBuffer()
        dma_cntrl.responseFromDir = MessageBuffer(ordered = True)
        dma_cntrl.responseFromDir.slave = ruby_system.network.master
        dma_cntrl.requestToDir = MessageBuffer()
        dma_cntrl.requestToDir.master = ruby_system.network.slave

    all_cntrls = l1_cntrl_nodes + \
                 l2_cntrl_nodes + \
                 dir_cntrl_nodes + \
                 dma_cntrl_nodes

    # Create the io controller and the sequencer
    if full_system:
        io_seq = DMASequencer(version = len(dma_ports),
                              ruby_system = ruby_system)
        ruby_system._io_port = io_seq
        io_controller = DMA_Controller(version = len(dma_ports),
                                       dma_sequencer = io_seq,
                                       ruby_system = ruby_system)
        ruby_system.io_controller = io_controller

        # Connect the dma controller to the network
        io_controller.mandatoryQueue = MessageBuffer()
        io_controller.responseFromDir = MessageBuffer(ordered = True)
        io_controller.responseFromDir.slave = ruby_system.network.master
        io_controller.requestToDir = MessageBuffer()
        io_controller.requestToDir.master = ruby_system.network.slave

        all_cntrls = all_cntrls + [io_controller]

    ruby_system.network.number_of_virtual_networks = 3
    topology = create_topology(all_cntrls, options)
"""




def main():
    global system,args
    parser = argparse.ArgumentParser(epilog=__doc__)

    parser.add_argument("--bin", type=str,
                        default=None,
                        help="Binary to run")
    parser.add_argument("--bootmem", type=str,
                        default=None,
                        help="enable bootmem mode and specify the bootmem to use")
    parser.add_argument("--DTB_addr", type=int,
                        default=0x880000000,
                        help="DTB address")
    parser.add_argument("--mount_addr", type=int,
                        default=0x800000000,
                        help="mount address")
    parser.add_argument("--cpu", type=int,
                       default=1,
                       help="number of cpu")
    parser.add_argument("--cpu_type",
                       default=None,
                       help="CPU Type")                   
    parser.add_argument("--caches",action="store_true",
                            help="Enable caches")
    parser.add_argument("--no_l2",action="store_true",
                            help="Enable caches")
    parser.add_argument("--auto_exit",action="store_true",
                            help="Auto exit")
    parser.add_argument("--full_system",action="store_true",
                            help="Full system and normal use of ARM sim objects")
    parser.add_argument("--auto",action="store_true",
                            help="Everything is auto")
    parser.add_argument("--boot_args",type=str,default="default_boot_args",help="Boot arguments (added to DTB)")
    parser.add_argument("--L2_size",default='1MB',help="size of L2 defaut=1MB")
    parser.add_argument("--L2_assoc",default=8,type=int,help="assoc of L2 default =8")
    parser.add_argument("--wait_for_gdb",action="store_true",help="wait for gdb before starting execution")
    parser.add_argument("--ruby",action="store_true",
                            help="activate ruby caches")


    """
        parser.add_argument("--disk-image", type=str,
                            default=None,
                            help="Disk to instantiate")
        parser.add_argument("--readfile", type=str, default="",
                            help = "File to return with the m5 readfile command")
        parser.add_argument("--cpu", type=str, choices=cpu_types.keys(),
                            default="atomic",
                            help="CPU model to use")
        parser.add_argument("--cpu-freq", type=str, default="4GHz")
        parser.add_argument("--num-cores", type=int, default=1,
                            help="Number of CPU cores")
        parser.add_argument("--mem-type", default="DDR3_1600_8x8",
                            choices=ObjectList.mem_list.get_names(),
                            help = "type of memory to use")
        parser.add_argument("--mem-channels", type=int, default=1,
                            help = "number of memory channels")
        parser.add_argument("--mem-ranks", type=int, default=None,
                            help = "number of memory ranks per channel")
        parser.add_argument("--mem-size", action="store", type=str,
                            default="2GB",
                            help="Specify the physical memory size")
        parser.add_argument("--checkpoint", action="store_true")
        parser.add_argument("--restore", type=str, default=None)
        parser.add_argument("--dtb-gen", action="store_true",
                            help="Doesn't run simulation, it generates a DTB only")
                parser.add_argument("--disk-image", type=str,
                            default=None,
                            help="Disk to instantiate")

    """
    

    args = parser.parse_args()
    print("bin ="+str(args.bin))
    print("boot ="+str(args.bootmem))
    print("boot_args ="+args.boot_args)
    #system = ArmSystem()
    try:#gem5<20.0
        system = LinuxArmSystem(boot_osflags=args.boot_args,atags_addr=0x88000000)
    except :#gem5 20.0
        system = ArmSystem()
    #system = System()

    system.clk_domain = SrcClockDomain()
    system.voltage_domain = VoltageDomain(voltage="1.0V")
    system.realview = VExpress_GEM5_V2()

    system.vncserver = VncServer()
    
    system.iobus = IOXBar()
    system.bridge = Bridge(delay='50ns')
    system.terminal = Terminal()

    system.clk_domain.clock = '1.4GHz'#raspberry pi 3 b+
  
    system.clk_domain.voltage_domain =  system.voltage_domain 

    
    if hasattr(system.realview.gic, 'cpu_addr'):
            system.gic_cpu_addr = system.realview.gic.cpu_addr
            system.flags_addr = system.realview.realview_io.pio_addr + 0x30



    system.mem_mode = 'timing'
    mem_size = '1GB'
    mem_range = system.realview._mem_regions[0]
    system.mem_ranges = [ AddrRange(start=mem_range.start, size=mem_size) ]
    
    #system.mem_ranges = [AddrRange('512MB')]    valid que pour x86

#pas de ruby


    #DerivO3CPU(),TimingSimpleCPU(),MinorCPU()]
    if args.ruby:
        system.cpus = [ DerivO3CPU(cpu_id=i,clk_domain=system.clk_domain) for i in range(args.cpu)] 
    else :
        try:
            system.cpus = [ args.cpu_type(cpu_id=i,clk_domain=system.clk_domain) for i in range(args.cpu)] 
        except:
            system.cpus = [ CPU_Config(cpu_id=i,clk_domain=system.clk_domain) for i in range(args.cpu)] 
    
    system.membus = MemBus()
    system.membus.badaddr_responder.warn_access = "warn"
    system.bridge.master = system.iobus.slave
    system.bridge.slave = system.membus.master  

    
    system._mem_ctrl=DDR3_1600_8x8()
    system.mem_ctrl = system._mem_ctrl.controller()
    #system.mem_ctrl =DriveMemClass(system.mem_ranges[0])
    system._mem_ctrl.range = system.mem_ranges[0]
    print("DDR range =" +hex((system._mem_ctrl.range.start)) +":"+hex((system._mem_ctrl.range.end)))
    if not args.ruby:
        system.membus.master =system.mem_ctrl.port
        system.system_port = system.membus.slave  
        
    if args.caches:
        if args.ruby:
            system.caches_system=MyCacheSystem()
            system.caches_system.setup( system, system.cpus, [system.mem_ctrl])

        else:
            
            if not args.no_l2:
                system.l2bus = L2XBar(width=64, clk_domain=system.clk_domain)
            print("caches enabled\n")
            for cpu in system.cpus:
                cpu.icache = L1ICache(clk_domain=system.clk_domain)
                cpu.dcache = L1DCache(clk_domain=system.clk_domain)
                cpu.walk_cache_i=WalkCache(clk_domain=system.clk_domain)
                cpu.walk_cache_d=WalkCache(clk_domain=system.clk_domain)
            # Connect the instruction and data caches to the CPU
                cpu.icache_port=cpu.icache.cpu_side
                cpu.dcache_port=cpu.dcache.cpu_side
                cpu.mmu._walker_d_xbar=L2XBar()
                cpu.mmu._walker_i_xbar=L2XBar()
                cpu.walk_cache_i=cpu.mmu._walker_i_xbar
                cpu.walk_cache_d=cpu.mmu._walker_d_xbar
                cpu.mmu._walker_d_xbar=cpu.mmu.itb_walker
                cpu.mmu._walker_i_xbar=cpu.mmu.dtb_walker
                cpu.mmu.stage2_dtb_walker=cpu.mmu._walker_d_xbar
                cpu.mmu.stage2_itb_walker=cpu.mmu._walker_i_xbar
            # Hook the CPU ports up to the l2bus
                if not args.no_l2:
                    cpu.icache=system.l2bus
                    cpu.dcache=system.l2bus
                    cpu.walk_cache_i=system.l2bus
                    cpu.walk_cache_d=system.l2bus
                else:
                    cpu.icache.mem_side=system.membus
                    cpu.dcache.mem_side=system.membus
                    cpu.walk_cache.mem_side.master=system.membus
            if not args.no_l2:
                system.l2cache = L2(clk_domain=system.clk_domain)
                system.l2cache.size=args.L2_size
                system.l2cache.assoc=args.L2_assoc
                system.l2cache.cpu_side=system.l2bus.master
                system.l2cache.mem_side=system.membus.slave 
    else:
        print("no caches enabled\n")
        for cpu in system.cpus:
           cpu.icache_port = system.membus.slave
           cpu.dcache_port = system.membus.slave  
           cpu.itb.walker.port=system.membus.slave
           cpu.dtb.walker.port=system.membus.slave
    

    for cpu in system.cpus:
        if(args.wait_for_gdb):
            cpu.wait_for_remote_gdb = 'True'
        
        cpu.createInterruptController()

    #marche pas sur ARM 
        if m5.defines.buildEnv['TARGET_ISA'] == "x86":
            cpu.interrupts[0].pio = system.membus.master
            cpu.interrupts[0].int_master = system.membus.slave
            cpu.interrupts[0].int_slave = system.membus.master


    # Resolve the real platform name, the original machine_type
    # variable might have been an alias.
    

    # Attach any PCI devices this platform supports

    # EOT character on UART will end the simulation
    system.realview.uart[0].end_on_eot = True

    system.realview.attachPciDevices()
    system.realview.attachOnChipIO(system.membus, system.bridge)
    # Attach off-chip devices
    system.realview.attachIO(system.iobus)
    system.auto_reset_addr = True

    # Using GICv3
    system.realview.gic.gicv4 = True

    system.highest_el_is_64 = True
    #system.auto_reset_addr_64=True
    system.have_virtualization = True
    system.have_security = True
    if(args.caches):
        system.iocache = IOCache(addr_ranges=[system.mem_ranges[0]])
        system.iocache.mem_side = system.membus.slave
        system.iocache.cpu_side = system.iobus.master
    else:
        system.dmabridge = Bridge(delay='50ns', ranges=[system.mem_ranges[0]])
        system.dmabridge.master = system.membus.slave
        system.dmabridge.slave = system.iobus.master
    
    

    if(args.full_system):
        
        try:
            system.generateDtb(m5.options.outdir, 'system.dtb')
        except: 
            system.generateDtb(m5.options.outdir+'/system.dtb')

        try:
            system.workload=ArmFsLinux(atags_addr=0x88000000,
            command_line=args.boot_args,object_file=args.bin,
            load_addr_offset=0,dtb_filename=m5.options.outdir+'/system.dtb',
            boot_loader="system/arm/binaries/"+str(args.bootmem))
        except:
            system.reset_addr=0
            system.kernel=args.bin
            if(args.bootmem!=None):
                system.highest_el_is_64=True
                system.load_offset=0x80000000
                system.atags_addr=0x8000000
                system.boot_loader="system/arm/binaries/"+str(args.bootmem)
                if not hasattr(system.realview.gic, 'cpu_addr'):
                    system.flags_addr = 0x30

        print(m5.options.outdir+'/system.dtb')
 
        for cpu in system.cpus:
            cpu.createThreads()  
            cpu.isa[0].pmu = ArmPMU(interrupt=ArmPPI(num=0))
            cpu.isa[0].pmu.addArchEvents(cpu=cpu, itb=cpu.itb, dtb=cpu.dtb,
                                      icache=getattr(cpu, 'icache', None),
                                      dcache=getattr(cpu, 'dcache', None),
                                      l2cache=getattr(system, 'l2', None))

    else:
        #process = Process()  #LiveProcess() ????    
        #process.cmd = []
        process=Process()
        process.cmd = [args.bin]
        #system.workload=ArmFsWorkload(atags_addr=0,object_file=args.bin)
        print("top")
        for cpu in system.cpus:
            cpu.workload = process
            cpu.createThreads()  
            cpu.isa[0].pmu = ArmPMU(interrupt=ArmPPI(num=0))
            cpu.isa[0].pmu.addArchEvents(cpu=cpu, itb=cpu.itb, dtb=cpu.dtb,
                                     icache=getattr(cpu, 'icache', None),
                                     dcache=getattr(cpu, 'dcache', None),
                                     l2cache=getattr(system, 'l2', None))

    if(args.auto):
        go()


def instantiate():
    global system,root
    root = Root(full_system = args.full_system , system = system)
    m5.instantiate()

def go():
    global args
    if(root==None):
         instantiate()
    print("Beginning simulation!")
    exit_event = m5.simulate()
    print( "Exiting @ tick "+str(m5.curTick())+" because "+ str(exit_event.getCause()))
    if(args.auto_exit or args.auto):
        post()
        exit()


def post():
    print("ranges des périphérique mémoire")
    i=0
    for a in system.membus.master:
     print("system.membus.master["+str(i)+"]")
     if(a.peer):
         print(a.peer.simobj)
         if(hasattr(a.peer.simobj,"ranges")):
            for r in a.peer.simobj.ranges:
                print(hex(long(r.start)) +":"+hex(long(r.end)))
         elif(hasattr(a.peer.simobj,"range")):
            print(hex(long(a.peer.simobj.range.start)) +":"+hex(long(a.peer.simobj.range.end)))
         else:
            print(a.peer.simobj.__dict__)
     else:
         break
     i+=1


if __name__ == "__m5_main__":
    main()