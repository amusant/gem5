import os
import numpy as np
import threading
import random
import subprocess
import re 
import shutil
from Runs import *
class AutoBuildingRun(ExampleRun):
    directory="."
    original_bin=os.path.expandvars("bin/basic_kernel_example.elf")
    bin=os.path.expandvars("basic_kernel_example.elf")
    #minimum resolve_path for AutoBuilding
    def resolve_path(self):
        self.original_bin=os.path.realpath(self.original_bin)
        self.bin=os.path.realpath(self.directory+"/"+self.bin)
        self.origin=os.path.realpath(".")
    def build_bin(self,dont_build=False,use_symlinks=False):
        if not dont_build:
            with open(self.directory+"/make_out.log", 'w') as make_out:
                with open(self.directory+"/make_err.log", 'w') as make_err:
                    #subprocess.run(['make','password','pw='+str(pw),'CPU_COUNT='+str(cpu)],stdout=make_out,stderr=make_err)
                    comp_process=subprocess.run(['make',"clean"],stdout=make_out,stderr=make_err,env=self.env)
                    print("cleaned with return code=",comp_process.returncode)
                    comp_process=subprocess.run(['make',"default"],stdout=make_out,stderr=make_err,env=self.env)
                    print("Rebuilt with return code=",comp_process.returncode)
        if use_symlinks:
            os.symlink(self.original_bin,self.bin)
        else:
            shutil.copyfile(self.original_bin,self.bin)

    def prepare(self,dont_build=False,use_symlinks=False):
        self.create_dir()
        self.resolve_path()
        self.build_bin(dont_build,use_symlinks)
        self.ready=True
        print("AUTO_BUILD basic prepare")
    def run(self):
        print("no runs function for "+self.directory)
    def clean(self):
        os.remove(self.bin)

    def generate_name(self):
        return "example"+hex(random.randint(0,0xffffffff))
    
    def __init__(self,directory=None):
        if directory==None:
            super(AutoBuildingRun, self).__init__("./runs/"+self.generate_name())
        else:
            super(AutoBuildingRun, self).__init__(directory)
        self.env=os.environ.copy()