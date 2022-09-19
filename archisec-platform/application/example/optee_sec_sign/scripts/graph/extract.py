import numpy as np
import math
import re
import scipy
import scipy.fft
import matplotlib.pyplot as plt
import matplotlib
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker
import multiprocessing as mp
import os

from datapoint import *
OUTPUT_FILE="res/output41.log"
GDB_FILE="res/gdb41.log"



#mont mul
#window end
#window start
#special
#addr 
def select_files(n):
    global OUTPUT_FILE,GDB_FILE
    output_file="res/output"+str(n)+".log"
    gdb_file="res/gdb"+str(n)+".log"
    if(os.path.exists(output_file) and os.path.exists(gdb_file)):
        OUTPUT_FILE=output_file
        GDB_FILE=gdb_file

def print_files():
    global OUTPUT_FILE,GDB_FILE
    print("OUTPUT_FILE=",OUTPUT_FILE)
    print("GDB_FILE=",GDB_FILE)
def extract():
    global OUTPUT_FILE,GDB_FILE
    do(OUTPUT_FILE,GDB_FILE)

def do_n(n):
    select_files(str(n))
    global OUTPUT_FILE,GDB_FILE
    do(OUTPUT_FILE,GDB_FILE)

def do(outfile,gdbfile):
    global quit_ow_point_x,quit_iw_point_x
    global after_iw_point_x,after_iw_point_y,after_ow_point_x,after_ow_point_y
    global all_t,all_y,all_i,special_list,result
    global all_p # type: list[DataPoint]
    global sw_list,sw_list_info,ew_list,ew_list_info
    global special_point_x,special_point_y
    global window_start_x,window_start_y
    global window_end_x,window_end_y
    global after_iw_point_x
    global after_iw_point_y
    global quit_iw_point_x
    global after_ow_point_x
    global after_ow_point_y
    global quit_ow_point_x
    global last_window_mark
    
    plt.switch_backend('agg')
    matplotlib.rcParams['agg.path.chunksize'] = 10000
    result={}
    all_t=[]
    all_y=[]
    all_i=[]
    all_p=[]# type: list[DataPoint]
    special_list=[]

    r_i=re.compile("i=>.* = (\d+)")
    r_sw=re.compile("start window=>.+ = (\d+)")
    r_ew=re.compile("end window=>.+ = (\d+)")
    r_wbit=re.compile("wbits=.+ = (\d+)")
    r_mm=re.compile("montmul =>")
    r_special=[
        re.compile("end exp_mod :"),
        re.compile("start loop :"),
        re.compile("start mbedtls_mpi_exp_mod :"),
        re.compile("end loop :")
    ]
    sw_list=[]
    sw_list_info=[]
    ew_list=[]
    ew_list_info=[]
    mm_list=[]
    next_lists_for_i=[]
    first_i=None
    last_i=None
    with open(gdbfile) as f:
        for l in f.readlines():
            m=r_i.match(l)
            if(m):
                print("i>",m.group(1))
                if first_i==None:
                        first_i=int(m.group(1))
                last_i=int(m.group(1))
                for li in next_lists_for_i:
                    if type(li)==type([]):
                        li.append(int(m.group(1)))
                next_lists_for_i=[]
            #match with the message at the start of the window
            m=r_sw.match(l)
            if(m):
                print("sw>",m.group(1))
                sw_list_info.append(int(m.group(1)))
                next_lists_for_i.append(sw_list)
            
            #match with info displayed at the end of the window
            m=r_ew.match(l)
            if(m):
                print("ew>",m.group(1))
                next_lists_for_i.append(ew_list)
                ew_list_info.append([int(m.group(1))])
            m=r_wbit.match(l)
            if(m):
                print("wbits>",m.group(1))
                ew_list_info[-1].append(int(m.group(1)))
            m=r_mm.match(l)
            if(m):
                print("mont mul")
                next_lists_for_i.append(mm_list)
            for r in r_special:
                m=r.match(l)
                if(m):
                    print("special=",l)
                    next_lists_for_i.append(special_list)



    special_point_x=[]
    special_point_y=[]
    window_start_x=[]
    window_start_y=[]
    window_end_x=[]
    window_end_y=[]

    #local variables
    pending_after_point_ref=None
    last_window_mark="end"
    pending_after_point_x={}
    pending_after_point_y={}
    with open(outfile) as f:
        for l in f.readlines():
            m=DataPoint.regex.match(l)
            if m:
                p=DataPoint(match=m)
                p.y=p.av
                if p.addr=="60625c0":
                    p.y=p.sec
                if p.i in special_list:
                    new_p=p.copy()
                    new_p.y=220
                    new_p.av=220
                    new_p.addr="special"
                    new_p.setSpecial()
                    print("find",p.i)
                    special_point_x.append(p.t)
                    special_point_y.append(p.y)
                    all_p.append(new_p)
                #end List
                if p.i in ew_list:
                    ind=ew_list.index(p.i)
                    info=ew_list_info[ind]
                    print("window end find",p.i)
                    window_end_x.append(p.t)
                    window_end_y.append(p.y)
                    #reseting after point window
                    if last_window_mark=='end':
                        print("incorrect window")
                    last_window_mark='end'
                    #adding to all_p list
                    new_p=p.copy()
                    new_p.y=220
                    new_p.av=220
                    new_p.addr="window end"
                    new_p.info=info
                    all_p.append(new_p)
                #Start List
                if p.i in sw_list:
                    ind=sw_list.index(p.i)
                    info=sw_list_info[ind]
                    print("window start find",p.i)
                    window_start_x.append(p.t)
                    window_start_y.append(p.y)
                    #reseting after point window
                    if last_window_mark=='start':
                        print("incorrect window")
                    last_window_mark='start'
                    #adding to all_p list
                    new_p=p.copy()
                    new_p.y=220
                    new_p.av=220
                    new_p.info=info
                    new_p.addr="window start"
                    all_p.append(new_p)
                if p.i in mm_list:
                    print("mont mul :",p.i)
                    new_p=p.copy()
                    new_p.y=220
                    new_p.av=220
                    new_p.addr="mont mul"
                    all_p.append(new_p)
                if p.av<300:
                    if p.addr not in result.keys():
                        result[p.addr]=[]
                    result[p.addr].append(p)
                    all_t.append(p.t)
                    all_i.append(p.i)
                    all_y.append(p.y)
                    all_p.append(p)

