import os
import numpy as np
import threading
import random
import subprocess
import re 
import shutil
from ExampleRunner import *
from AutoBuildingRun import * 
class MultipleRunner(AutoBuildingRun):
    directory="."
    run_data=None
    original_bin=os.path.expandvars("bin/basic_kernel_example.elf")
    bin=os.path.expandvars("basic_kernel_example.elf")
    sub_runs_dir=os.path.expandvars("sub_runs/")
    ready=False
    run_size=5000
    
    def resolve_path(self):
        self.original_bin=os.path.realpath(self.original_bin)
        self.bin=os.path.realpath(self.directory+"/"+self.bin)
        self.sub_runs_dir=os.path.realpath(self.directory+"/"+self.sub_runs_dir)
        self.origin=os.path.realpath(".")
        self.pythonpath=os.path.realpath("./../../../common/configs/")+":"+os.path.realpath("../../../../configs")
        self.env["PYTHONPATH"]=self.pythonpath
    def prepare_runners(self):
        os.mkdir(self.sub_runs_dir)
        self.sub_runs=[ExampleRunner(self.sub_runs_dir+"/p"+hex(self.pw)+"_a"+str(i)) 
                                    for i in range(self.run_count)]
        for e in self.sub_runs:
            e.original_bin=self.bin#swaping original bin for the one created by the MultipleRunner
    def prepare_runs(self):
        for e in self.sub_runs:
            e.pw=self.pw
            e.L2Size=self.L2Size
            e.L2Assoc=self.L2Assoc
            e.cpu=self.cpu
            e.pw=self.pw
            e.cpu_type=self.cpu_type
            e.prepare(dont_build=True,use_symlinks=True)
    #subprocess.run(['make','password','pw='+str(pw),'CPU_COUNT='+str(cpu)],stdout=make_out,stderr=make_err)
    def prepare(self,dont_build=False):
        self.create_dir()#create this run dir
        self.resolve_path()
        self.prepare_runners()
        self.build_bin(dont_build=dont_build,use_symlinks=False)#from AutoBuildingRuns
        shutil.copyfile(self.original_bin,self.bin)
        try: 
            self.L2Size
            self.L2Assoc
            self.cpu
            self.pw
            self.cpu_type
            self.save_pw()
            self.prepare_runs()
            self.ready =True
        except:
            print("the example is not ready : parameters for the runs are not set correctly")
    def run(self):
        if self.isReady:
            for er in self.sub_runs:
                er.parallel()
            for er in self.sub_runs:
                er.wait_for_thread()
                if hasattr(self,"run_data") and type(self.run_data)!=type(None):
                    self.run_data+=er.run_data
                else :
                    self.run_data=er.run_data
        
    def clean(self):
        if os.path.exists(self.sub_runs_dir):
            shutil.rmtree(self.sub_runs_dir)

    def generate_name(self):
        return "example"+hex(random.randint(0,0xffffffff))
    #overriding extact
    def extract(self):
        if hasattr(self,"run_data") and type(self.run_data)!=type(None):
            #run_data are already extracted
            self.compress_run()#compressing runs/ cleaning subruns


    def __init__(self,run_count=1,directory=None):
        if directory==None:
            super(MultipleRunner, self).__init__("./runs/"+self.generate_name())
        else:
            super(MultipleRunner, self).__init__(directory)
        self.L2Size="8MB"
        self.L2Assoc=8
        self.cpu=2
        self.env=os.environ.copy()
        self.run_count=run_count
        self.pw=0xff00f0ca
        self.cpu_type="TimingSimpleCPU"
    def __del__(self):
        self.clean()
        if hasattr(self,"sub_runs"):
            del self.sub_runs
if __name__ == "__main__":
    e=MultipleRunner(run_count=10)
    e.prepare()
    e.run()
    pass