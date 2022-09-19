import os
import numpy as np
import threading
import random
import subprocess
import re 
import shutil
from Runs import *
from AutoBuildingRun import * 
class ExampleRunner(AutoBuildingRun):
    directory="."
    output_file="m5out/system.realview.uart1.device"
    run_data=None
    gem5_line=os.path.expandvars("../../../../build/ARM/gem5.opt")
    script=os.path.expandvars("../../../common/configs/arm_BM.py")
    original_bin=os.path.expandvars("bin/basic_kernel_example.elf")
    bin=os.path.expandvars("basic_kernel_example.elf")
    ready=False
    run_size=5000
    def resolve_path(self):
        self.gem5_line=os.path.realpath(self.gem5_line)
        self.script=os.path.realpath(self.script)
        self.original_bin=os.path.realpath(self.original_bin)
        self.bin=os.path.realpath(self.directory+"/"+self.bin)
        self.origin=os.path.realpath(".")
        self.pythonpath=os.path.realpath("./../../../common/configs/")+":"+os.path.realpath("../../../../configs")
        self.env["PYTHONPATH"]=self.pythonpath

    #subprocess.run(['make','password','pw='+str(pw),'CPU_COUNT='+str(cpu)],stdout=make_out,stderr=make_err)
    def prepare(self,dont_build=False,use_symlinks=False):
        self.create_dir()
        self.resolve_path()
        self.build_bin(dont_build,use_symlinks)#from AutoBuildingRuns
        try: 
            self.L2Size
            self.L2Assoc
            self.cpu
            self.cpu_type
            self.pw
            self.save_pw()
            self.ready =True
        except:
            print("the example is not ready : parameters for the runs are not set correctly")
    def run(self):
        #args extraction
        #RUN GEM5
        cpu_out=open(self.directory+"/cpu_out.log","w+")
        cpu_err=open(self.directory+"/cpu_err.log","w+")
        error_code=-1
        print("running simulation for cpu=",self.cpu," pw=",hex(self.pw)," L2Size=",self.L2Size," L2Assoc=",self.L2Assoc," cpu_type=",self.cpu_type)
        print("Attack output in :",self.directory+"/"+self.output_file)
        while error_code!=0:
            print("starting compute for "+self.directory)
            return_state=subprocess.run(args=[self.gem5_line,self.script,"--bin="+self.bin,"--auto_exit","--full_system", "--caches","--cpu_type=" +str(self.cpu_type),
            "--cpu="+str(self.cpu),"--boot_args= -password "+str(hex(self.pw)), "--auto","--L2_size="+str(self.L2Size),"--L2_assoc="+str(self.L2Assoc)],
            stdout=cpu_out,stderr=cpu_err,cwd=self.directory,env=self.env) 
            error_code=return_state.returncode
            print("end of compute for "+self.directory,"=>",error_code)
        cpu_out.close()
        cpu_err.close()
    def clean(self):
        os.remove(self.directory+"/cpu_out.log")
        os.remove(self.directory+"/cpu_err.log")
        os.remove(self.directory+"/make_out.log")
        os.remove(self.directory+"/make_err.log")
        os.remove(self.bin)
        os.remove(self.directory+"m5out/config.dot")
        os.remove(self.directory+"m5out/config.dot.svg")
        os.remove(self.directory+"m5out/system.dtb")

    def generate_name(self):
        return "example"+hex(random.randint(0,0xffffffff))
    
    def __init__(self,directory=None):
        if directory==None:
            super(ExampleRunner, self).__init__("./runs/"+self.generate_name())
        else:
            super(ExampleRunner, self).__init__(directory)
        self.L2Size="8MB"
        self.L2Assoc=8
        self.cpu=2
        self.env=os.environ.copy()
        self.cpu_type="TimingSimpleCPU"
        self.pw=0xff00f0ca

if __name__ == "__main__":
    e=ExampleRunner()
    e.prepare()
    e.run()
    pass

