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
OUTPUT_FILE="res/output24.log"
GDB_FILE="res/gdb24.txt"



class DataPoint:
    regex=re.compile("^\[(\d+)\]([\da-f]+):\[(\d+),(\d+)\]>m=(\d+),av=(\d+),sec=(\d+);")
    addr=""
    i=0
    t=0
    ma=0
    av=0
    sec=0
    def __init__(self,average=None,match=None,addr=None,i=None,t=None,ma=None,av=None,sec=None):
            if match!=None:
                self.addr=match.group(2)
                self.i=int(match.group(1))
                self.t=int(match.group(3))
                self.ma=int(match.group(5))
                self.av=int(match.group(6))
                self.sec=int(match.group(7))
            elif average!=None:
                self.i=average[0].i
                self.addr=average[0].addr
                self.t=sum([p.t for p in average])/len(average)
                self.ma=sum([p.ma for p in average])/len(average)
                self.av=sum([p.av for p in average])/len(average)
                self.sec=sum([p.sec for p in average])/len(average)
                self.y=sum([p.y for p in average])/len(average)
            else:
                self.addr=addr
                self.i=i
                self.t=t
                self.ma=ma
                self.av=av
                self.sec=sec

    COMPARISON_MEMBER='t'
    def comparee(self):
        return getattr(self,DataPoint.COMPARISON_MEMBER)
    def __lt__(self, other):
            return self.comparee()<other.comparee()
    def __gt__(self, other):
            return self.comparee()>other.comparee()
    def __eq__(self, other):
            return False
    def __le__(self, other):
            return False
    def __ge__(self, other):
            return False
    def __ne__(self, other):
            return True


plt.switch_backend('agg')
matplotlib.rcParams['agg.path.chunksize'] = 10000
result={}
all_t=[]
all_y=[]
all_i=[]
all_p=[]
special_list=[]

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
sw_list=[]
sw_list_info=[]
ew_list=[]
ew_list_info=[]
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
        m=r_sw.match(l)
        if(m):
            print("sw>",m.group(1))
            sw_list_info.append(int(m.group(1)))
            next_list_for_i=sw_list
        m=r_ew.match(l)
        if(m):
            print("ew>",m.group(1))
            next_list_for_i=ew_list
            ew_list_info.append([int(m.group(1))])

        m=r_wbit.match(l)
        if(m):
            print("wbits>",m.group(1))
            ew_list_info[-1].append(int(m.group(1)))
        for r in r_special:
            m=r.match(l)
            if(m):
                print("special=",l)
                next_list_for_i=special_list



special_point_x=[]
special_point_y=[]
window_start_x=[]
window_start_y=[]
window_end_x=[]
window_end_y=[]
after_iw_point_x={}
after_iw_point_y={}
quit_iw_point_x=[]
after_ow_point_x={}
after_ow_point_y={}
quit_ow_point_x=[]
pending_after_point_ref=None
last_window_mark=""
pending_after_point_x=[]
pending_after_point_y=[]
try:
    with open(OUTPUT_FILE) as f:
        for l in f.readlines():
            m=DataPoint.regex.match(l)
            if m:
                p=DataPoint(match=m)
                p.y=p.av
                if p.addr=="60625c0":
                    p.y=sec
                if p.i in special_list:
                    print("find",p.i)
                    special_point_x.append(p.t)
                    special_point_y.append(p.y)
                #end List
                if p.i in ew_list:
                    
                    window_end_x.append(p.t)
                    window_end_y.append(p.y)
                    #adding pending point to after start window
                    if type(pending_after_point_ref)!=type(None)and last_window_mark=="start":
                        quit_iw_point_x.append(p.t-pending_after_point_ref)
                        for k in pending_after_point_x.keys():
                            if k not in after_iw_point_x.keys():
                                after_iw_point_x[k]=[]
                                after_iw_point_y[k]=[]
                            after_iw_point_x[k]+=pending_after_point_x[k]
                            after_iw_point_y[k]+=pending_after_point_y[k]
                    #reseting after point window
                    if last_window_mark=='end':
                        print("incorrect window")
                    pending_after_point_x={}
                    pending_after_point_y={}
                    pending_after_point_ref=p.t
                    last_window_mark='end'
                #Start List
                if p.i in sw_list:
                    window_start_x.append(p.t)
                    window_start_y.append(p.y)
                    #adding pending point to after end window
                    if type(pending_after_point_ref)!=type(None) and last_window_mark=="end":
                        quit_ow_point_x.append(p.t-pending_after_point_ref)
                        for k in pending_after_point_x.keys():
                            if k not in after_ow_point_x.keys():
                                after_ow_point_x[k]=[]
                                after_ow_point_y[k]=[]
                            after_ow_point_x[k]+=pending_after_point_x[k]
                            after_ow_point_y[k]+=pending_after_point_y[k]
                    #reseting after point window
                    if last_window_mark=='start':
                        print("incorrect window")
                    pending_after_point_x={}
                    pending_after_point_y={}
                    pending_after_point_ref=p.t
                    last_window_mark='start'
                if p.av<300:
                    if p.addr not in result.keys():
                        result[p.addr]=[]
                    result[p.addr].append(p)
                    all_t.append(p.t)
                    all_i.append(p.i)
                    all_y.append(p.y)
                    all_p.append(p)
                    if type(pending_after_point_ref)!=type(None):
                        if p.addr not in pending_after_point_x.keys():
                            pending_after_point_x[p.addr]=[]
                            pending_after_point_y[p.addr]=[]
                        pending_after_point_x[p.addr].append(p.t-pending_after_point_ref)
                        pending_after_point_y[p.addr].append(p.y)
except:
    pass
