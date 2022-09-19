# -*- coding: utf-8 -*-
"""
Created on Fri Jun 19 15:15:07 2020

@author: Qlala
"""
from posixpath import expandvars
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
parser = argparse.ArgumentParser()
parser.add_argument("-f","--force", help="force things (behaviour change regarding the other option)",
                    action="store_true")
parser.add_argument("--full_test", help="full test (multiple call for different CPU configutaion",
                    action="store_true")
parser.add_argument("--only_draw", help="only drawn from output.txt",
                    action="store_true")
parser.add_argument("--cpu", help="cpu number or max cpu",
                    type=int,default=2)
parser.add_argument("-n","--N", help="N default 100",
                    type=int,default=10)
parser.add_argument("-r","--re_use_pw", help="extract pws from output.txt (over ride N)",
                    action="store_true")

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
#parser.add_argument("--no_traces_overide",help="prevent the graph from overwriting",
#                     action="store_true")


parser.add_argument("--l2_size",help="l2 size",
                     type=str,default="1MB")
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


#pytorch
#conv1d?



#parameters for to_land_peak algo
PEAK_TH=1#max number of following-high that will register as peak
LAND_TH=1#number of low to register a land
PRE_PEAK=False
ZERO_V=0
def to_land_peak(t):
    land_counter=LAND_TH
    peak_counter=0
    out=[]
    if(t[0]>t[1]):
        if(PRE_PEAK):
            out.append("P")
        land_counter=0
        peak_counter+=1
    else:
        land_counter+1
        peak_counter=0
    for i in range(1,len(t)-2):
        if(t[i-1]<t[i] and t[i]>=t[i+1]):#peak
            out.append("P")
            land_counter=0
            peak_counter+=1
        elif t[i]!=0 and land_counter<LAND_TH and peak_counter>0:#plateau
            if peak_counter<PEAK_TH:
                out.append("P")
            land_counter=0
            peak_counter+=1
        elif t[i-1]==0 and t[i-1]<t[i] and not(t[i+1]>=t[i+2])  and peak_counter==0:
            out.append("P")
            land_counter=0
            peak_counter+=1
        else:
            if peak_counter==0 and t[i]!=ZERO_V:
                out.append("P")
            peak_counter=0
            if land_counter>=LAND_TH:
                if len(out)==0:
                    out.append("L")
                elif out[-1] !="L":  
                    out.append("L")

            else:
                land_counter+=1
    return out
def extract_pass(one,zero,com):
    z_tab=to_land_peak(zero)
    o_tab=to_land_peak(one)
    
    z,o=0,0
    passw=[]
    while(z<len(z_tab) or o<len(o_tab)):
        i=0
        while(o<len(o_tab) and o_tab[o]!="L"):
            passw.append(1)
            i+=1
            o+=1
            if(o>=len(o_tab) or (o_tab[o]=="L" and z<len(z_tab) and z_tab[z]=="L")):
                z+=1
        if i>0:
            print(str(i)+"Po", end=', ')
            #print("L@o["+str(o)+"]", end=', ')
        i=0
        while(z<len(z_tab)and z_tab[z]!="L"):
            passw.append(0)
            i+=1
            z+=1
            if(z>= len(z_tab) or( z_tab[z]=="L" and o<len(o_tab) and o_tab[o]=="L")):
                o+=1
        if i>0:
            print(str(i)+"Pz", end=', ')
            #print("L@z["+str(o)+"]", end=', ')
        if((z>=len(z_tab) or z_tab[z]=="L") and ( o>=len(o_tab)or o_tab[o]=="L")):
            z+=1
            o+=1
    if len(passw)<32:
        passw=[passw[0]]*(32-len(passw)) +passw
    print("")
    return passw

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

def save_trace(i):
    file=open(terminal_output_file)
    lines=file.readlines()
    common=np.zeros(100)
    one=np.zeros(100)
    zero=np.zeros(100)
    data=np.zeros([3,100],int)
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
    data[0]=zero
    data[1]=one
    data[2]=common

    np.savetxt('./res/'+str(i)+'.txt', np.transpose(data),fmt='%s')




def test_flush_reload(pw,cpu):
    data=np.zeros([100,3])
    for i in range(args.average_trace_count):
        a=np.loadtxt('./res/'+str(i)+'.txt')
        data[:,0]=data[:,0]+a[:,0]
        data[:,1]=data[:,1]+a[:,1]
        data[:,2]=data[:,2]+a[:,2]
    data=data
    zero=data[:,0]
    one=data[:,1]
    common=data[:,2]
    PW_file=open("res/pw","r")
    password=PW_file.read()
    PW_file.close()

    pw_str=hex(pw)
    file_str=pw_str+"_"+str(cpu)

    bit_form="{0:b}".format(pw)[::-1]

    fig0,ax=plt.subplots(3,1)
    ax[0].plot(one,'r')
    ax[0].legend(["ones"])
    ax[0].set_xlabel("time")
    ax[0].set_ylabel("cache timings")

    ax[1].plot(zero,"b")
    ax[1].legend(["zeros"])
    ax[1].set_xlabel("time")
    ax[1].set_ylabel("cache timings")

    ax[2].plot(common,"g")
    ax[2].legend(["common"])
    ax[2].set_xlabel("time")
    ax[2].set_ylabel("cache timings")
    fig0.suptitle(pw_str+" "+str(cpu)+' raw_data')

    fig0.savefig("res/traces/"+file_str+"_raw_data.png")
    fig0.savefig("res/traces/last_raw_data.png")
    plt.close(fig0)

    log_one=-np.log(one)
    log_zero=-np.log(zero)
    #log_one[0]=min(log_one)
    #log_zero[0]=min(log_zero)

    fig1,ax=plt.subplots(3,1)
    ax[0].plot(log_one,'r')
    ax[0].legend(["ones"])
    ax[0].set_xlabel("sample")
    ax[0].set_ylabel("log(cache timings)")
    ax[1].plot(log_zero,"b")
    ax[1].legend(["zeros"])
    ax[1].set_xlabel("sample")
    ax[1].set_ylabel("log(cache timings)")
    ax[2].plot(-np.log(common),"g")
    ax[2].legend(["common"])
    ax[2].set_xlabel("sample")
    ax[2].set_ylabel("log(cache timings)")
    fig1.suptitle(pw_str+" "+str(cpu)+' log\n'+bit_form)

    fig1.savefig("res/traces/"+file_str+'_log.png')
    fig1.savefig("res/traces/last_log.png")
    plt.close(fig1)

    #plt.figure()
    #fig2,ax=plt.subplots(3,1)
    #ax[0].plot(np.log(one[0:25])<9.8,'r')
    #ax[0].legend(["ones"])
    #ax[1].plot(np.log(zero[0:25])<9.8)
    #ax[1].legend(["zeros"])
    #ax[2].plot(np.arange(0,50/2,1/2),np.log(common[0:50])<10.5,"g")
    #plt.show()
    print(password)
    print("genuine pasword(python):")


    one_dyn= max(0.0001,abs(max(log_one)-min( log_one)))
    zero_dyn= max(0.0001,abs(max(log_zero)-min( log_zero)))
    print(one_dyn)
    print(zero_dyn)
    th_one=one_dyn*0.4+min( log_one)
    th_zero=zero_dyn*0.4+min( log_zero)

    one_tr=[a -th_one if a>th_one else 0 for a in log_one]
    zero_tr=[a -th_zero if a>th_zero else 0 for a in log_zero]

    fig2,ax=plt.subplots(2,1)
    ax[0].plot(one_tr,'r')
    ax[0].legend(["ones"])
    ax[0].set_xlabel("time")
    ax[1].plot(zero_tr,"b")
    ax[1].legend(["zeros"])
    ax[1].set_xlabel("time")
    fig2.suptitle(pw_str+" "+str(cpu)+' tr\n'+bit_form)

    fig2.savefig("res/traces/"+file_str+"_tr.png")
    fig2.savefig("res/traces/last_tr.png")
    plt.close(fig2)


    print(one_tr)
    print(zero_tr)
    print("ones="+str(to_land_peak(one_tr)))
    print("zeros="+str(to_land_peak(zero_tr)))
    c=to_land_peak(common)
    print(c)
    print(count_peak(c))

    rebuilt_passw=extract_pass(one_tr,zero_tr,common)
    genuine_pw=decompress_passw(pw,32)
    print("rebuilt pasword:")
    print(rebuilt_passw)
    print("genuine pasword(python):")
    print(genuine_pw)
    print("genuine pasword(log):")
    print(password)

    

    
    if(genuine_pw==rebuilt_passw):
        print("PASS")
        return True
    else:
        print("FAIL")
        return False


def path_set():
    os.environ["PATH"]= os.environ["PATH"]+":/comelec/softs/opt/gnu_tools_for_arm/gcc-arm-9.2-2019.12-x86_64-aarch64-none-elf/bin:gcc-arm-9.2-2019.12-x86_64-aarch64-none-linux-gnu/bin"
    print(os.environ["PATH"])

def build_and_run(pw=0,cpu=2,dest_dir="."):
    #make
    make_out=open("logs/make_out.log", 'w+')
    make_err=open("logs/make_err.log", 'w+')
    #subprocess.run(['make','password','pw='+str(pw),'CPU_COUNT='+str(cpu)],stdout=make_out,stderr=make_err)
    subprocess.run(['make',"default"],stdout=make_out,stderr=make_err)
    make_out.close()
    make_err.close()
    L2Size=args.l2_size
    L2Assoc=args.l2_assoc
    #RUN GEM5
    PW_file=open("res/pw","w+")
    PW_file.write(str(pw))
    PW_file.close()
    line=os.path.expandvars("../../../../build/ARM/gem5.opt")
    script=os.path.expandvars("../../../common/configs/arm_BM.py")
    bin=os.path.expandvars("--bin=bin/basic_kernel_example.elf")
    print("\n running simulation for cpu=",cpu," pw=",pw," L2Size=",L2Size," L2Assoc=",L2Assoc,"\r",end='\033[1A')
    #subprocess.run(args=[line,script,bin,"--auto_exit","--full_system", "--caches", "--cpu=2", "--auto"],stdout=open(os.devnull, 'wb'),stderr=open(os.devnull, 'wb'))
    subprocess.run(args=[line,script,bin,"--auto_exit","--full_system", "--caches", "--cpu="+str(cpu),"--boot_args= -password "+str(hex(pw)), "--auto","--L2_size="+str(L2Size),"--L2_assoc="+str(L2Assoc)],stdout=open("logs/cpu_out.log","w+"),stderr=open("logs/cpu_err.log", 'w+')) 
    #os.system("$GEM5_PATH/build/ARM/gem5.opt -i $PYTHONPATH/arm_BM.py --bin=$GEM5_TEST_BIN/aarch64/tbm_mmu_test.bin --auto_exit --full_system --caches --cpu=2 --auto ")



def demo_flash_reload(cpu=2,test_pw=random.randint(0,0xffffffff)):
    print("cmp_password="+str(test_pw))
    average_trace(test_pw,cpu)
    res=test_flush_reload(test_pw,cpu)
    return res
    
def average_trace(test_pw,cpu):
    print("average trace(",cpu,")=",0,"/",args.average_trace_count,end='\r')
    for j in range(args.average_trace_count):
            build_and_run(pw=test_pw,cpu=cpu)
            print("average trace(",cpu,")=",j+1,"/",args.average_trace_count,end='\r')
            save_trace(j)
    print("average trace(",cpu,")=",args.average_trace_count,"/",args.average_trace_count,end='\n')



def demo_flash_reload_n(cpu=2,pws=[random.randint(0,0xffffffff) for a in range(args.N)]):
    success=0
    for i in range(0,len(pws)):
        test_pw=pws[i]
        demo_flash_reload(cpu,test_pw)
        if(not res):
            print(i)
        else:
            success+=1
        os.remove("res/pw")
    return success/len(pws)


def draw_pw_success_matrix(pws=None,s_matr=None,cpus=None,result=None):
    if(pws is None or s_matr is None or cpus is None or result is None):
        s_matr=[]
        result=[]
        pws=[]
        with open("res/full_result.txt","r") as result_f:
            lines=result_f.readlines()
            t=lines[0].rstrip().split(";")[1:-1]
            cpus=[int(a) for a in t]
            for l in lines[1:]:
                t=l.rstrip().split(";")
                pws.append(int(t[0]))
                s_matr.append([int(a)==1 for a in t[1:-1]])
        s_matr=np.array(s_matr)
        for c in s_matr.T:
            result.append(sum(c)/len(c))
    
    print(s_matr)
    print(pws)
    print(result)
    t_matr=0
    if(s_matr.shape[0]==len(pws)):
        t_matr=s_matr
    else:
        t_matr=s_matr.transpose()
    fig_pw,ax=plt.subplots(1,1)
    top = cm.get_cmap('Oranges_r', 128)
    bottom = cm.get_cmap('Blues', 128)  
    newcolors = np.vstack((top(np.linspace(0, 1, 128)),
                        bottom(np.linspace(0, 1, 128))))
    newcmp = ListedColormap(newcolors, name='OrangeBlue')
    plt.imshow(t_matr,interpolation='none',vmin=0, vmax=1, aspect='equal',cmap=newcmp)
    ax.set_xticklabels(cpus)
    ax.set_xticks([i for i in range(len(cpus))])
    ax.set_yticklabels([hex(p)for p in pws])
    ax.set_yticks([i for i in range(len(pws))])
    plt.xlabel("number of cpu")
    plt.ylabel("passwords")
    plt.title("atc="+str(args.average_trace_count))
    plt.tight_layout()  
    fig_pw.savefig("res/"+str(args.average_trace_count)+"_pw_succes_mattrix.png")
    plt.close(fig_pw)

    print("cpus=",cpus)
    print("result=",result)

    fig=plt.figure(2)
    plt.plot(cpus,result)
    plt.xlabel("number of cpu")
    plt.ylabel("success rate")
    plt.title("atc="+str(args.average_trace_count))
    plt.tight_layout()
    fig.savefig("res/"+str(args.average_trace_count)+"_success_rate.png")
    plt.close(fig)

    

cpus=[]
result=[]

if __name__ == "__main__":
    N=args.N
    pw_set=[]
    if args.re_use_pw:
        with open("res/output.txt","r") as output_f:
            for l in output_f.readlines():
                m=re.search(r"^PWS=([\d;]+)",l)
                if(m):
                    pw_set=[int(a) for a in m.group(1).rstrip().split(";")[:-1]]
        N=len(pw_set)
        print("PWs set reused")
    if args.password is not None:
        cpu=args.cpu
        demo_flash_reload(cpu,args.password)
        exit()
    else:
        pw_set=[random.randint(0,0xffffffff)  for a in range(N)]
        output=open("res/output.txt","w")
        output.write("PWS=")
        for pw in pw_set:
            output.write(str(pw)+";")
        output.write("\n")
        output.close()
  
        
        
    
    
    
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
                for pw in pws:
                    res=demo_flash_reload(cpu,pw)
                    if(res):
                        success+=1
                    pw_result[-1].append(res)
                cpus.append(cpu)
                result.append(success/N)
                output.write(""+str(cpu)+";"+str(res)+"\n")
                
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
        draw_pw_success_matrix(pws,matr)
    
    if args.full_test or args.only_draw:
            draw_pw_success_matrix()
    else:
        res=True
        do_all=True
        print("CPU=",args.cpu)
        path_set()
        if(os.path.exists("res/pw") and not args.force):
            PW_file=open("res/pw")
            pw=int(PW_file.read())
            PW_file.close()
            res=test_flush_reload(pw,args.cpu)
            if(not res):
                exit()
            os.remove("res/pw")
        

        success=0   
        for i in range(0,len(pw_set)):
            test_pw=pw_set[i]
            print("cmp_password["+str(i)+"]="+str(test_pw))
            average_trace(test_pw,args.cpu)
            res=test_flush_reload(test_pw,args.cpu)
            if(not res):
                print(i)
                if not do_all:
                    break
            else:
                success+=1
            os.remove("res/pw")
    
        if do_all:
            print("result:")
            print("\t"+str(success)+"/"+str(len(pw_set)))
            print("\t",success/len(pw_set))
