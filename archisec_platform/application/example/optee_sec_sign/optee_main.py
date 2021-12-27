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
from optee_args import *
from optee_system import *
from optee_tools import *
from contextlib import redirect_stderr

have_kvm = "ArmV8KvmCPU" in ObjectList.cpu_list.get_names()
have_fastmodel = "FastModelCortexA76" in ObjectList.cpu_list.get_names()

def run(args):
    cptdir = m5.options.outdir
    if args.checkpoint:
        print("Checkpoint directory: %s" % cptdir)
    if args.start_in_roi:
        enter_roi(args)
    while True:   
            event = m5.simulate()
            exit_msg = event.getCause()
            if exit_msg == "checkpoint":
                print("Dropping checkpoint at tick %d" % m5.curTick())
                cpt_dir = os.path.join(m5.options.outdir, "cpt.%d" % m5.curTick())
                m5.checkpoint(os.path.join(cpt_dir))
                print("Checkpoint done.")
            elif exit_msg == "m5_fail instruction encountered":
                handle_m5fail(event.getCode(),args)
            elif "GDB_MONITOR:" in exit_msg:
                msg=exit_msg.split(":",1)[1]
                if handle_GBD_MONITOR(msg,args):
                    sys.exit(event.getCode())
            else:
                print(exit_msg, "@", m5.curTick() ,"with",event.getCode())
                sys.exit(event.getCode())

root=None

def main():

    args = main_args()
    if args.roi_debug_flags:
        print(args.roi_debug_flags)
        args.roi_debug_flags = args.roi_debug_flags.split(",")
    root = Root(full_system=True)
    root.system = OpteeSystem(args)
    root.apply_config(args.param)
    if args.start_in_roi:
        cpt_dir = os.path.join(m5.options.outdir, "roi_cpt")
        m5.instantiate(cpt_dir)
    elif args.restore is not None:
        m5.instantiate(args.restore)
    else:
        m5.instantiate()

    if args.dtb_gen:
        # No run, autogenerate DTB and exit
        root.system.generateDtb(os.path.join(m5.options.outdir, 'system.dtb'))
    else:
        if(not args.interactive):
            run(args)

if __name__ == "__m5_main__":
    main()