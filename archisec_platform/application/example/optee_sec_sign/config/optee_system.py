import os
import m5
from m5.util import addToPath
from m5.objects import *
from m5.options import *
import argparse
import sys
m5.util.addToPath('../..')

from common import SysPaths
from common import MemConfig
from common import ObjectList
from common.cores.arm import HPI
from m5.util.fdthelper import *
import m5.debug
import workloads
from common.Caches import *
from common import ObjectList
from optee_misc import *
from optee_cluster import *
from contextlib import redirect_stderr
have_kvm = "ArmV8KvmCPU" in ObjectList.cpu_list.get_names()
have_fastmodel = "FastModelCortexA76" in ObjectList.cpu_list.get_names()





class OpteeSystem(ArmSystem):
        cache_line_size = 64
            
        def set_caches(self,want_caches):
            self._caches = want_caches
            if self._caches:
                self.iocache = IOCache(addr_ranges=[self.mem_ranges[0]])
            else:
                self.dmabridge = Bridge(delay='50ns',
                                        ranges=[self.mem_ranges[0]])
        def attach_pci(self, dev):
            self.realview.attachPciDevice(dev, self.iobus)

        def connect(self):
            self.iobridge.mem_side_port = self.iobus.cpu_side_ports
            self.iobridge.cpu_side_port = self.membus.mem_side_ports
    
            if self._caches:
                self.iocache.mem_side = self.membus.cpu_side_ports
                self.iocache.cpu_side = self.iobus.mem_side_ports
            else:
                self.dmabridge.mem_side_port = self.membus.cpu_side_ports
                self.dmabridge.cpu_side_port = self.iobus.mem_side_ports
    
            if hasattr(self.realview.gic, 'cpu_addr'):
                self.gic_cpu_addr = self.realview.gic.cpu_addr
            self.realview.attachOnChipIO(self.membus, self.iobridge)
            self.realview.attachIO(self.iobus)
            self.system_port = self.membus.cpu_side_ports

        def numCpuClusters(self):
            return len(self._clusters)

        def addCpuCluster(self, cpu_cluster, num_cpus):
            assert cpu_cluster not in self._clusters
            assert num_cpus > 0
            self._clusters.append(cpu_cluster)
            self._num_cpus += num_cpus

        def numCpus(self):
            return self._num_cpus

        def addCaches(self, need_caches, last_cache_level):
            if not need_caches:
                # connect each cluster to the memory hierarchy
                for cluster in self._clusters:
                    cluster.connectMemSide(self.membus)
                return

            cluster_mem_bus = self.membus
            assert last_cache_level >= 1 and last_cache_level <= 3
            for cluster in self._clusters:
                cluster.addL1()
            if last_cache_level > 1:
                for cluster in self._clusters:
                    cluster.addL2(cluster.clk_domain)
            if last_cache_level > 2:
                max_clock_cluster = max(self._clusters,
                                        key=lambda c: c.clk_domain.clock[0])
                self.l3 = L3(clk_domain=max_clock_cluster.clk_domain)
                self.toL3Bus = L2XBar(width=64)
                self.toL3Bus.mem_side_ports = self.l3.cpu_side
                self.l3.mem_side = self.membus.cpu_side_ports
                cluster_mem_bus = self.toL3Bus

            # connect each cluster to the memory hierarchy
            for cluster in self._clusters:
                cluster.connectMemSide(cluster_mem_bus)
            
        def swicth_cpu(self,fast=False):
            m5.swicth_cpus(self._clusters[0]._cpus_set)
        ###*****************************************************
        ##INIT HERE
        ###*****************************************************
        def __init__(self, args, **kwargs):
            object_file = args.kernel if args.kernel else ""
            cpu_class = cpu_types[args.cpu][0]
            mem_mode = cpu_class.memory_mode()
            mem_size=args.mem_size
            # Only simulate caches when using a timing CPU (e.g., the HPI model)
            want_caches = True if mem_mode == "timing" else False
            if args.readfile and not os.path.isfile(args.readfile):
                    print("Error: Bootscript %s does not exist" % args.readfile)
                    sys.exit(1)
            super(OpteeSystem, self).__init__(**kwargs,readfile=args.readfile,mem_mode=mem_mode)
            

            

            platform = ObjectList.platform_list.get(args.machine_type)

            self.voltage_domain = VoltageDomain(voltage="1.0V")
            self.clk_domain = SrcClockDomain(
                clock="1GHz",
                voltage_domain=Parent.voltage_domain)

            if platform is None:
                self.realview = VExpress_GEM5_V1()
            else:
                self.realview = platform()

            if hasattr(self.realview.gic, 'cpu_addr'):
                self.gic_cpu_addr = self.realview.gic.cpu_addr

            self.membus = MemBus()

            self.terminal = Terminal()
            self.vncserver = VncServer()
            self.optee=OPTEE_firmware()
            # CPUs->PIO
            self.iobus = IOXBar()
            # Device DMA -> MEM
            self.iobridge = Bridge(delay='50ns')
            #handling MEMory regions 
            self.mem_ranges = []
            remaining_size=int(Addr(mem_size))
            for region in self.realview._mem_regions:
                if region.size()>=remaining_size:
                    self.mem_ranges.append(
                        AddrRange(start= region.start,size=remaining_size)
                        )
                else:
                    self.mem_ranges.append(region)
                    remaining_size-=region.size()
            self.set_caches(want_caches)
            
            self._clusters = []
            self._num_cpus = 0
            ''' Create and configure the system object. '''

            #system = SimpleSystem(want_caches,platform=platform(),mem_mode=mem_mode,r)
            args.num_cpus=args.num_cores
            MemConfig.config_mem(args, self)
            if args.mem_type=="Ramulator":
                self.realview.trusted_dram=Ramulator(
                ramulatorConfigFile=args.ramulator_config,
                num_cpus=args.num_cores,
                secure=True,
                range=AddrRange(0x6000000, size='32MB')
                )
    
            if args.semi_enable:
                self.semihosting = ArmSemihosting(
                stdin=args.semi_stdin,
                stdout=args.semi_stdout,
                stderr=args.semi_stderr,
                files_root_dir=args.semi_path,
                cmd_line = " ".join([ object_file ] + args.args)
            )
    
            if args.disk_image:
                # Create a VirtIO block device for the system's boot
                # disk. Attach the disk image using gem5's Copy-on-Write
                # functionality to avoid writing changes to the stored copy of
                # the disk image.
                self.realview.vio[0].vio = VirtIOBlock(
                    image=create_cow_image(args.disk_image))
            if not args.dtb_gen:
                if args.secondary_disk:
                    self.realview.vio[1].vio = VirtIOBlock(
                        image=RawDiskImage(image_file=args.secondary_disk))
            # Wire up the system's memory system
            self.connect()
                    # Add CPU clusters to the system
            self.cpu_cluster = [
                CpuCluster(self,
                               args.num_cores,
                               args.cpu_freq, "1.0V",
                               *cpu_types[args.cpu],
                               ),
            ]
            self.cpu_cluster[0].addPMUs([i for i in range(92,92+args.num_cores)])
            # Create a cache hierarchy for the cluster. We are assuming that
            # clusters have core-private L1 caches and an L2 that's shared
            # within the cluster.
            for cluster in self.cpu_cluster:
                self.addCaches(want_caches, last_cache_level=2)
    
            # Setup gem5's minimal Linux boot loader.
            self.auto_reset_addr = True

            # Using GICv3
            self.realview.gic.gicv4 = False

            self.highest_el_is_64 = True
            self.release.add(ArmExtension('SECURITY'))
            self.release.add(ArmExtension('VIRTUALIZATION'))

            workload_class = workloads.workload_list.get(args.workload)
            self.workload = workload_class(
                object_file, self)
    





# Pre-defined CPU configurations. Each tuple must be ordered as : (cpu_class,
# l1_icache_class, l1_dcache_class, walk_cache_class, l2_Cache_class). Any of
# the cache class may be 'None' if the particular cache is not present.
cpu_types = {

    "atomic" : ( AtomicSimpleCPU, AtomicSimpleCPU, None, None, None, None),
    "minor" : (MinorCPU,AtomicSimpleCPU,
               L1I, L1D,
               WalkCache,
               L2),
    "timing" : (TimingSimpleCPU,AtomicSimpleCPU,
               HPI.HPI_ICache, HPI.HPI_DCache,
              HPI.HPI_WalkCache,
              HPI.HPI_L2),
    "hpi" : ( HPI.HPI,AtomicSimpleCPU,
              HPI.HPI_ICache, HPI.HPI_DCache,
              HPI.HPI_WalkCache,
              HPI.HPI_L2),
    "O3" : ( DerivO3CPU,AtomicSimpleCPU,
              HPI.HPI_ICache, HPI.HPI_DCache,
              HPI.HPI_WalkCache,
              HPI.HPI_L2)
}

def create_cow_image(name):
    """Helper function to create a Copy-on-Write disk image"""
    image = CowDiskImage()
    image.child.image_file = name
    return image;

def system_accelerate(system):
    cpu_class = cpu_types["atomic"][0]
    mem_mode = cpu_class.memory_mode()
    system.cpu_cluster=FastCpuCluster()
