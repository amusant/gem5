 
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
from optee_system import *
from contextlib import redirect_stderr

def main_args():
    parser = argparse.ArgumentParser(epilog=__doc__) 
    parser.add_argument("--interactive", action="store_true",
                        help="interactive")
    parser.add_argument("--kernel", type=str,
                        default=None,
                        help="Binary to run")
    parser.add_argument("--workload", type=str,
                        default="ArmBaremetal",
                        choices=workloads.workload_list.get_names(),
                        help="Workload type")
    parser.add_argument("--disk-image", type=str,
                        default=None,
                        help="Disk to instantiate")
    parser.add_argument("--secondary-disk", type=str,
                        default=None,
                        help="secondary Disk to instantiate")
                        
    parser.add_argument("--readfile", type=str, default="",
                        help = "File to return with the m5 readfile command")
    parser.add_argument("--cpu", type=str, choices=list(cpu_types.keys()),
                        default="atomic",
                        help="CPU model to use")
    parser.add_argument("--cpu-freq", type=str, default="4GHz")
    parser.add_argument("--num-cores", type=int, default=1,
                        help="Number of CPU cores")
    parser.add_argument("--machine-type", type=str,
                        choices=ObjectList.platform_list.get_names(),
                        default="VExpress_GEM5_V2",
                        help="Hardware platform class")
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
    parser.add_argument("--ramulator-config", type=str,
                      dest="ramulator_config",
                      help="Specify the Ramulator configuration file")
    parser.add_argument("--build-bootpoint", action="store_true",
                      help="boot mode : use a specialized m5out directory to generate a boot point as fast as possible"
    )
    parser.add_argument("--from-bootpoint", action="store_true",
                      help="boot mode : restore the checkpooint from the bootpoint"
    )
    parser.add_argument("--checkpoint", action="store_true")
    parser.add_argument("--restore", type=str, default=None)
    parser.add_argument("--dtb-gen", action="store_true",
                        help="Doesn't run simulation, it generates a DTB only")
    parser.add_argument("--semi-enable", action="store_true",
                        help="Enable semihosting support")
    parser.add_argument("--semi-stdin", type=str, default="stdin",
                        help="Standard input for semihosting " \
                        "(default: gem5's stdin)")
    parser.add_argument("--semi-stdout", type=str, default="stdout",
                        help="Standard output for semihosting " \
                        "(default: gem5's stdout)")
    parser.add_argument("--semi-stderr", type=str, default="stderr",
                        help="Standard error for semihosting " \
                        "(default: gem5's stderr)")
    parser.add_argument('--semi-path', type=str,
                        default="",
                        help=('Search path for files to be loaded through '
                              'Arm Semihosting'))
    parser.add_argument("args", default=[], nargs="*",
                        help="Semihosting arguments to pass to benchmark")

    parser.add_argument("--start-in-roi", action="store_true", default=False,
                        help="Start in the Region of Interest")                  
    parser.add_argument("--ignore_roi", action="store_true",
                        help="ignore m5 fail 3 roi signifying roi entering")
    parser.add_argument("--roi-stdout", default=None,  type=str,
                        help="stdout overide for roi")
    parser.add_argument("--roi-debug-flags", metavar="FLAG[,FLAG]", type=str,
                        help="flags for the roi sections")      
    
    parser.add_argument("-P", "--param", action="append", default=[],
        help="Set a SimObject parameter relative to the root node. "
             "An extended Python multi range slicing syntax can be used "
             "for arrays. For example: "
             "'system.cpu[0,1,3:8:2].max_insts_all_threads = 42' "
             "sets max_insts_all_threads for cpus 0, 1, 3, 5 and 7 "
             "Direct parameters of the root object are not accessible, "
             "only parameters of its children.")

    return parser.parse_args()