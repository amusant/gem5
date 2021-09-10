# -*- coding: utf-8 -*-
"""
Created on Fri Jun 19 15:15:07 2020

@author: Qlala
"""
import numpy as np
import matplotlib.pyplot as plt
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker

import re
import matplotlib
import os
import shutil
import random
import subprocess
from telnetlib import Telnet

import argparse
from Extracters import ClassicalExtracter
from pytorch_extracter import NN_Extracter
from drawing_saving import *

parser = argparse.ArgumentParser()
parser.add_argument("-f","--force", help="force things (behaviour change regarding the other option)",
                    action="store_true")
parser.add_argument("--full_test", help="full test (multiple call for different CPU configutaion",
                    action="store_true")
parser.add_argument("--only_draw", help="only drawn from output.txt",
                    action="store_true")
parser.add_argument("-cpu","--cpu", help="cpu number or max cpu",
                    type=int,default=2)
parser.add_argument("-n","--N", help="N default 100",
                    type=int,default=10)
parser.add_argument("-r","--re_use_pw", help="extract pws from output.txt (over ride N)",
                    action="store_true")
parser.add_argument("--nn_extracter",nargs='?',help="specify a file to use as a neural network extracter",
                    const="",type=str,default=None)

parser.add_argument("-atc","--average_trace_count", help="average trace count defaut=10",
                    type=int,default=10)

parser.add_argument("--log_cpu_count",nargs='?',help="cpu increase logarithmicly",
                     const=2,type=float,default=None)

parser.add_argument("-pw","--password",nargs='?',help="generate for only one PW",
                     const=random.randint(0,0xffffffff),type=lambda x: int(x,0),default=None)

      

parser.add_argument("-cr","--clear_res",help="delete all result",
                     action="store_true")
parser.add_argument("-ct","--clean_traces",help="delete all traces",
                     action="store_true")
parser.add_argument("-cruns","--clean_runs",help="delete all runs",
                     action="store_true")
#parser.add_argument("--no_traces_overide",help="prevent the graph from overwriting",
#                     action="store_true")


parser.add_argument("--l2_size",help="l2 size",
                     type=str,default="8MB")
parser.add_argument("--l2_assoc",help="l2 associativity",
                     type=int,default=8)

#
terminal_output_file="m5out/system.terminal"
args=parser.parse_args()
random.seed(None)

plt.switch_backend('agg')
if not os.path.exists("res"):
    os.mkdir("res")
if not os.path.exists("res/traces"):
 os.mkdir("res/traces")
if not os.path.exists("logs"):
 os.mkdir("logs")

if args.clear_res:
    shutil.rmtree("res")
    os.mkdir("res")
    print("res cleaned")
    exit(0)

if args.clean_traces:
    shutil.rmtree("res/traces")
    os.mkdir("res/traces")
    print("traces cleaned")
    exit(0)

if args.clean_runs:
    shutil.rmtree("runs")
    os.mkdir("runs")
    print("runs cleaned")
    exit(0)

#pytorch
#conv1d?


#matplotlib.use('Agg')
def count_peak(c):
    count=0
    for i in range(0,len(c)-1):
        if(c[i]=="P" and c[i+1]=="L"):
            count += 1
    return count
def decompress_passw(passw,n):
    pw=[]
    for i in range(n):
        pw.append((passw>>i)&1)
    return pw


Extractor=None

if args.nn_extracter:
    nn_file=args.nn_extracter
    class Extractor(NN_Extracter):
        def __init__(self,*args, **kwargs):
            super(Extractor, self).__init__(nn_file,*args,**kwargs)
else:
    class Extractor(ClassicalExtracter):
        def __init__(self,*args, **kwargs):
            super(Extractor, self).__init__(*args,**kwargs)




def path_set():
    os.environ["PATH"]= os.environ["PATH"]+":/comelec/softs/opt/gnu_tools_for_arm/gcc-arm-9.2-2019.12-x86_64-aarch64-none-elf/bin:gcc-arm-9.2-2019.12-x86_64-aarch64-none-linux-gnu/bin"
    print(os.environ["PATH"])

    #os.system("$GEM5_PATH/build/ARM/gem5.opt -i $PYTHONPATH/arm_BM.py --bin=$GEM5_TEST_BIN/aarch64/tbm_mmu_test.bin --auto_exit --full_system --caches --cpu=2 --auto ")



def demo_flash_reload(cpu=2,test_pw=random.randint(0,0xffffffff)):
    print("cmp_password="+str(test_pw))
    e=Extractor(test_pw,cpu,args)
    e()
    return e.isSuccessful()



def demo_flash_reload_n(cpu=2,pws=[random.randint(0,0xffffffff) for a in range(args.N)]):
    success=0
    e=[]
    for i in range(0,len(pws)):
        test_pw=pws[i]
        e.append(Extractor(test_pw,cpu,args))
        e.parallel()
    for i in range(0,len(pws)):
        print(e.report())
        e.wait_for_thread()
        if(e.isSuccessful()):
            print(i)
        else:
            success+=1
    return success/len(pws)



    

cpus=[]
result=[]

if __name__ == "__main__":
    N=args.N
    pw_set=[]
    if args.re_use_pw:
        print("PWs set reused")
        pw_set=restore_password()
        N=len(pw_set)
    if args.password is not None:
        cpu=args.cpu
        demo_flash_reload(cpu,args.password)
        exit()
    else:
        pw_set=[random.randint(0,0xffffffff)  for a in range(N)]
        save_passwords(pw_set)
  
    
    if args.full_test:
        cpus=[]
        result=[]
        pw_result=[]
        cpu=2
        pws=pw_set
        output=open("res/output.txt","w")
        output.write("PWS=")
        for pw in pws:
            output.write(str(pw)+";")
        output.write("\n")
        while cpu<=args.cpu:
            pw_result.append([])
            try:
                print("cpu=",cpu)
                success=0
                e=[]
                for i in range(0,len(pws)):
                    test_pw=pws[i]
                    e.append(Extractor(test_pw,cpu,args))
                    e[-1].prepare()
                    e[-1]()
                    e[-1].extract()
                    print(e[-1].report())
                    if(e[-1].isSuccessful()):
                        print(i)
                    else:
                        success+=1
                    pw_result[-1].append(e[-1].isSuccessful())
                cpus.append(cpu)
                result.append(success/N)
                output.write(""+str(cpu)+";"+str(success/N)+"\n")
                
                if args.log_cpu_count is not None:
                    cpu_b=int(cpu*args.log_cpu_count)
                    cpu=cpu_b+1 if cpu_b==cpu else cpu_b
                else:
                    cpu+=1
            except :
               print("fail at cpu=",cpu)
               break
        output.close()
        print(pw_result)
        with open("res/full_result.txt","w") as full_res_file:
            full_res_file.write(";")
            for c in cpus:
                full_res_file.write(str(c))
                full_res_file.write(";")
            full_res_file.write("\n")
            for i in range(len(pws)):
                full_res_file.write(str(pws[i]))
                full_res_file.write(";")
                for j in range(len(cpus)):
                    full_res_file.write(str(int(pw_result[j][i])))
                    full_res_file.write(";")
                full_res_file.write("\n")
        
        matr=np.array(pw_result)
        matr=matr.transpose()
        draw_pw_success_matrix(args,pws,matr,cpus,result)
    
    if args.full_test or args.only_draw:
            draw_pw_success_matrix(args)
    else:
        res=True
        do_all=True
        print("CPU=",args.cpu)

        success=0   
        e_set=[Extractor(pw,args.cpu,args) for pw in pw_set]
        for e in e_set:
            e.prepare()
            e.run()
            print(e.report())
            if(not e.isSuccessful()):
                if not do_all:
                    break
            else:
                success+=1
    
        if do_all:
            print("result:")
            print("\t"+str(success)+"/"+str(len(pw_set)))
            print("\t",success/len(pw_set))
