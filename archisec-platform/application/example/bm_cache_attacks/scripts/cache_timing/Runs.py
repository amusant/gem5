import os
import numpy as np
import threading
import random
import subprocess
import re 
import shutil
class ExampleRun:
    directory="."
    output_file="m5out/system.realview.uart1.device"
    run_data=None
    ready=False
    dedicated_thread=None
    run_size=5000
    #pw
    #directory
    #run_data
    def __init__(self,directory):
        self.ready=False
        self.run_data=None
        self.directory=directory
    def prepare(self):#prepare from the run directory
        self.restore_pw()
        self.ready=True  
    #PASSWORD
    def restore_pw(self):
        pw_file=open(self.directory+"/pw")
        self.pw=int(pw_file.read())
    def save_pw(self):
        PW_file=open(self.directory+"/pw","w+")
        PW_file.write(str(self.pw))
        PW_file.close()
    #EXTRACT
    def extract_from_uart(self):
        with open(self.directory+"/"+self.output_file) as file:
            lines=file.readlines()
            max_v=0
            for l in lines:
                m=re.search(r"C\[(\d+)\]=(\d+)",l)
                if(m):
                    max_v=max(max_v,int(m.group(1)))
            self.run_size=max_v+1
            common=np.zeros(self.run_size)
            one=np.zeros(self.run_size)
            zero=np.zeros(self.run_size)
            self.run_data=np.zeros([3,self.run_size],int)
            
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
            print("runs data extracted :",self.directory,"(",type(self.run_data),")")
    def extract_from_run_data(self):
        self.run_data=np.loadtxt(self.directory+"/run_data")
        self.run_data=np.transpose(self.run_data)
    def extract(self):
        if os.path.exists(self.directory+"/"+self.output_file):
            self.extract_from_uart()
    #function  call to generate data (here there is nothing to generate)
    def isReady(self):
        return self.ready
    def run(self):
        pass
    #PARALLELISM SUPPORT
    def __call__(self,*args, **kwargs):
        return self.run(*args, **kwargs)
    def parallel(self):
        if(not self.ready):
            self.prepare()
        self.dedicated_thread=threading.Thread(target=self)
        self.dedicated_thread.start()
    def wait_for_thread(self):
        if self.dedicated_thread!=None:
            self.dedicated_thread.join()
            self.extract()
            self.dedicated_thread=None
    def isFinished(self):
        self.wait_for_thread()
    #DIR
    def create_dir(self):
        if not os.path.exists(self.directory):
            os.mkdir(self.directory)
            print("runs created :",self.directory,"(",os.path.exists(self.directory),")")
    def remove_dir(self):
        if os.path.exists(self.directory):
            shutil.rmtree(self.directory)
            print("removing dir ",self.directory,"(",os.path.exists(self.directory),")")
    #SAVE SUPPORT
    def save_to_file(self,output_file):
        if self.isFilled():
            print("saving data :",output_file)
            np.savetxt(output_file, np.transpose(self.run_data),fmt='%s')
    def isFilled(self):
        return type(self.run_data)!=type(None)
    def compress_run(self):
        if self.isFilled():
            self.remove_dir()
            self.create_dir()
            #compressing
            self.save_pw()
            self.save_to_file(self.directory+"/run_data")
    def __del__(self):
        pass
        
