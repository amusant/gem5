import os
import numpy as np
import threading
import random
import subprocess
import re 
import shutil
class ExampleRunner:
    directory="."
    output_file="m5out/system.terminal"
    run_data=None
    gem5_line=os.path.expandvars("../../../../build/ARM/gem5.opt")
    script=os.path.expandvars("../../../common/configs/arm_BM.py")
    original_bin=os.path.expandvars("bin/basic_kernel_example.bin")
    bin=os.path.expandvars("basic_kernel_example.bin")
    dedicated_thread=None
    ready=False
    
    def resolve_path(self):
        self.gem5_line=os.path.realpath(self.gem5_line)
        self.script=os.path.realpath(self.script)
        self.original_bin=os.path.realpath(self.original_bin)
        self.bin=os.path.realpath(self.directory+"/"+self.bin)
        self.origin=os.path.realpath(".")

    #subprocess.run(['make','password','pw='+str(pw),'CPU_COUNT='+str(cpu)],stdout=make_out,stderr=make_err)
    def prepare(self):
        self.create_dir()
        self.resolve_path()
        with open(self.directory+"/make_out.log", 'w') as make_out:
            with open(self.directory+"/make_err.log", 'w') as make_err:
                    subprocess.run(['make',"default"],stdout=make_out,stderr=make_err)
        shutil.copyfile(self.original_bin,self.bin)
        try: 
            self.L2Size
            self.L2Assoc
            self.cpu
            self.pw
            self.ready =True
        except:
            print("the example is not ready : parameters for the runs are not set correctly")
        

    def run(self):
        #args extraction
        #RUN GEM5
        PW_file=open(self.directory+"/pw","w+")
        PW_file.write(str(self.pw))
        PW_file.close()
  
        cpu_out=open(self.directory+"/cpu_out.log","w+")
        cpu_err=open(self.directory+"/cpu_err.log","w+")

        print("running simulation for cpu=",self.cpu," pw=",hex(self.pw)," L2Size=",self.L2Size," L2Assoc=",self.L2Assoc,"\r",end='\n')
        subprocess.run(args=[self.gem5_line,self.script,"--bin="+self.bin,"--auto_exit","--full_system", "--caches", "--cpu="+str(self.cpu),"--boot_args= -password "+str(hex(self.pw)), "--auto","--L2_size="+str(self.L2Size),"--L2_assoc="+str(self.L2Assoc)],stdout=cpu_out,stderr=cpu_err,cwd=self.directory) 
        cpu_out.close()
        cpu_err.close()
        print("end of compute for "+self.directory)
        
    def __call__(self,*args, **kwargs):
        return self.run()
    def create_dir(self):
        if not os.path.exists(self.directory):
            os.mkdir(self.directory)
            print("runs created :",self.directory,"(",os.path.exists(self.directory),")")
    def extract(self):
        with open(self.directory+"/"+self.output_file) as file:
            lines=file.readlines()
            common=np.zeros(100)
            one=np.zeros(100)
            zero=np.zeros(100)
            self.run_data=np.zeros([3,100],int)
            password=[0]*32
            for l in lines:
                m=re.search(r"o\[(\d+)\]=(\d+)",l)
                if(m):
                    one[int(m.group(1))]=int(m.group(2))
                m=re.search(r"C\[(\d+)\]=(\d+)",l)
                if(m):
                    common[int(m.group(1))]=int(m.group(2))
                m=re.search(r"^z\[(\d+)\]=(\d+)",l)
                if(m):
                    zero[int(m.group(1))]=int(m.group(2))
                m=re.search(r"^password\[(\d+)\]=(\d+)",l)
                if(m): 
                       password[int(m.group(1))]=int(m.group(2))
            self.run_data[0]=zero
            self.run_data[1]=one
            self.run_data[2]=common

    def save_to_file(self,output_file):
        if run_data!=None:
            np.savetxt(output_file, np.transpose(self.run_data),fmt='%s')

    def parallel(self):
        if(not self.ready):
            self.prepare()
        self.dedicated_thread=threading.Thread(target=self)
        self.dedicated_thread.start()
        

    def wait_for_theard(self):
        if self.dedicated_thread!=None:
            self.dedicated_thread.join()
            self.extract()
            self.dedicated_thread=None
    def isFinished(self):
        self.wait_for_theard()
    def generate_name(self):
        return "example"+hex(random.randint(0,0xffffffff))
    def remove_dir(self):
        if os.path.exists(self.directory):
            shutil.rmtree(self.directory)
            print("removing dir ",self.directory,"(",os.path.exists(self.directory),")")
    def __init__(self,directory=None):
        if directory==None:
            self.directory="./runs/"+self.generate_name()
        else:
            self.directory=directory
        self.L2Size="8MB"
        self.L2Assoc=8
        self.cpu=2
        self.pw=0xff00f0ca
if __name__ == "__main__":
    e=ExampleRunner()
    e.prepare()
    e.run()
    pass

