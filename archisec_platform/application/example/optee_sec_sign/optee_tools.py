
import os
import m5
import re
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
from contextlib import redirect_stderr

in_roi=False
root=None
def reset_root():
    global root
    del root


def change_debug_flags(flags,turn_off=False):
    on_flags = []
    off_flags = []
    for flag in flags:
        off = False
        if flag.startswith('-'):
            flag = flag[1:]
            off = True
        if flag not in m5.debug.flags:
            print("invalid debug flag '%s'" % flag, file=sys.stderr)
            continue
        if turn_off or off:
            m5.debug.flags[flag].disable()
        else:
            m5.debug.flags[flag].enable()
roi_started_once=False
def enter_roi(args):
    if args.ignore_roi:
        print("ROI signal ignored")
        return
    global in_roi
    in_roi=True
    global roi_started_once
    if not args.start_in_roi and not roi_started_once:
        print("Entering ROI checkpoint at tick %d" % m5.curTick()) 
        cpt_dir = os.path.join(m5.options.outdir, "roi_cpt")
        m5.checkpoint(os.path.join(cpt_dir))
        print("ROI Checkpoint done.")     
    if(args.roi_debug_flags):
        change_debug_flags(args.roi_debug_flags)
    print("entering ROI => piping everything to ", args.roi_stdout)
    m5._redir_fd = os.open(args.roi_stdout,os.O_RDWR| os.O_APPEND | os.O_CREAT )
    os.dup2(m5._redir_fd, sys.stdout.fileno())
    os.dup2(m5._redir_fd, sys.stderr.fileno())
    print("Entering ROI @ ",m5.curTick())
    roi_started_once=True

def leave_roi(args):
    global in_roi
    in_roi=False
    print("Leaving ROI @ ",m5.curTick())
    
    os.dup2(0, sys.stdout.fileno())
    os.dup2(0, sys.stderr.fileno())
    os.close(m5._redir_fd)
    change_debug_flags(args.roi_debug_flags,True)
    change_debug_flags(m5.options.debug_flags)
    print("leaving ROI")


#return True tp quit
def handle_GBD_MONITOR(message,args):
    cmds=message.split(";")
    for c in cmds:
        m=re.search("^debug_flag:(\w+):(on|off)",c)
        if m:
            f=m.group(1)
            on_off=m.group(2)
            if f in m5.debug.flags:
                if on_off=="off":
                    m5.debug.flags[f].disable()
                    print("debug flag",f,"switched off")
                elif on_off =="on":
                    m5.debug.flags[f].enable()
                    print("debug flag",f,"switched on")
            else:
                print("debug flag",f,"don't exist")
            continue
        print("unknow monitor cmd:",c)

    return False

def handle_m5fail(code,args):
    global in_roi
    if(code==3):
        if(not in_roi):
            enter_roi(args) 
        else:
            leave_roi(args)
            
    else:
        print("unknown m5fail code=",code)
