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

from datapoint import *
import glbs
OUTPUT_FILE="res/output24.log"
GDB_FILE="res/gdb24.txt"





def extract():
    #global glbs.sw_list,glbs.sw_list_info,glbs.sw_list,glbs.sw_list_info
    #global glbs.special_point_x,glbs.special_point_y
    #global window_start_x,window_start_y
    #global window_end_x,window_end_y

    #global glbs.after_iw_point_x
    #global glbs.after_iw_point_y
    #global glbs.quit_iw_point_x
    #global glbs.after_ow_point_x
    #global glbs.after_ow_point_y
    #global glbs.quit_ow_point_x
    #global glbs.pending_after_point_ref
    #global last_window_mark
    #global glbs.pending_after_point_x
    #global glbs.pending_after_point_y

    plt.switch_backend('agg')
    matplotlib.rcParams['agg.path.chunksize'] = 10000
    glbs.result={}
    glbs.all_t=[]
    glbs.all_y=[]
    glbs.all_i=[]
    glbs.all_p=[]
    glbs.special_list=[]

    r_i=re.compile("i=>.* = (\d+)")
    r_sw=re.compile("start window=>.+ = (\d+)")
    r_ew=re.compile("end window=>.+ = (\d+)")
    r_wbit=re.compile("wbits=.+ = (\d+)")
    r_special=[
        re.compile("end exp_mod :"),
        re.compile("start loop :"),
        re.compile("start mbedtls_mpi_exp_mod :"),
        re.compile("end loop :")
    ]
    glbs.sw_list=[]
    glbs.sw_list_info=[]
    glbs.ew_list=[]
    glbs.ew_list_info=[]
    next_list_for_i=None
    first_i=None
    last_i=None
    with open(GDB_FILE) as f:
        for l in f.readlines():
            m=r_i.match(l)
            if(m):
                print("i>",m.group(1))
                if first_i==None:
                        first_i=int(m.group(1))
                last_i=int(m.group(1))
                if type(next_list_for_i)==type([]):
                    next_list_for_i.append(int(m.group(1)))
                    next_list_for_i=None
            #match with the message at the start of the window
            m=r_sw.match(l)
            if(m):
                print("sw>",m.group(1))
                glbs.sw_list_info.append(int(m.group(1)))
                next_list_for_i=glbs.sw_list
            
            #match with info displayed at the end of the window
            m=r_ew.match(l)
            if(m):
                print("ew>",m.group(1))
                next_list_for_i=glbs.ew_list
                glbs.ew_list_info.append([int(m.group(1))])
            m=r_wbit.match(l)
            if(m):
                print("wbits>",m.group(1))
                glbs.ew_list_info[-1].append(int(m.group(1)))

            for r in r_special:
                m=r.match(l)
                if(m):
                    print("special=",l)
                    next_list_for_i=glbs.special_list



    glbs.special_point_x=[]
    glbs.special_point_y=[]
    glbs.window_start_x=[]
    glbs.window_start_y=[]
    glbs.window_end_x=[]
    glbs.window_end_y=[]
    glbs.after_iw_point_x={}
    glbs.after_iw_point_y={}
    glbs.quit_iw_point_x=[]
    glbs.after_ow_point_x={}
    glbs.after_ow_point_y={}
    glbs.quit_ow_point_x=[]

    #local variables
    pending_after_point_ref=None
    last_window_mark="end"
    pending_after_point_x={}
    pending_after_point_y={}
    with open(OUTPUT_FILE) as f:
        for l in f.readlines():
            m=DataPoint.regex.match(l)
            if m:
                p=DataPoint(match=m)
                p.y=p.av
                if p.addr=="60625c0":
                    p.y=p.sec
                if p.i in glbs.special_list:
                    print("find",p.i)
                    glbs.special_point_x.append(p.t)
                    glbs.special_point_y.append(p.y)
                #end List
                if p.i in glbs.ew_list:
                    print("window end find",p.i)
                    glbs.window_end_x.append(p.t)
                    glbs.window_end_y.append(p.y)
                    #adding pending point to after start window
                    if type(pending_after_point_ref)!=type(None)and last_window_mark=="start":
                        glbs.quit_iw_point_x.append(p.t-pending_after_point_ref)
                        for k in pending_after_point_x.keys():
                            if k not in glbs.after_iw_point_x.keys():
                                glbs.after_iw_point_x[k]=[]
                                glbs.after_iw_point_y[k]=[]
                            glbs.after_iw_point_x[k]+=pending_after_point_x[k]
                            glbs.after_iw_point_y[k]+=pending_after_point_y[k]
                    #reseting after point window
                    if last_window_mark=='end':
                        print("incorrect window")
                    pending_after_point_x={}
                    pending_after_point_y={}
                    pending_after_point_ref=p.t
                    last_window_mark='end'
                #Start List
                if p.i in glbs.sw_list:
                    print("window start find",p.i)
                    glbs.window_start_x.append(p.t)
                    glbs.window_start_y.append(p.y)
                    #adding pending point to after end window
                    if type(pending_after_point_ref)!=type(None) and last_window_mark=="end":
                        glbs.quit_ow_point_x.append(p.t-pending_after_point_ref)
                        for k in pending_after_point_x.keys():
                            if k not in glbs.after_ow_point_x.keys():
                                glbs.after_ow_point_x[k]=[]
                                glbs.after_ow_point_y[k]=[]
                            glbs.after_ow_point_x[k]+=pending_after_point_x[k]
                            glbs.after_ow_point_y[k]+=pending_after_point_y[k]
                    #reseting after point window
                    if last_window_mark=='start':
                        print("incorrect window")
                    pending_after_point_x={}
                    pending_after_point_y={}
                    pending_after_point_ref=p.t
                    last_window_mark='start'
                if p.av<300:
                    if p.addr not in glbs.result.keys():
                        glbs.result[p.addr]=[]
                    glbs.result[p.addr].append(p)
                    glbs.all_t.append(p.t)
                    glbs.all_i.append(p.i)
                    glbs.all_y.append(p.y)
                    glbs.all_p.append(p)
                    if type(pending_after_point_ref)!=type(None):
                        if p.addr not in pending_after_point_x.keys():
                            pending_after_point_x[p.addr]=[]
                            pending_after_point_y[p.addr]=[]
                        pending_after_point_x[p.addr].append(p.t-pending_after_point_ref)
                        pending_after_point_y[p.addr].append(p.y)

