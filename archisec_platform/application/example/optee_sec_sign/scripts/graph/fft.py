import numpy as np
import math
import re
import scipy
import scipy.fft
import scipy.signal
import matplotlib.pyplot as plt
import matplotlib
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker
import multiprocessing as mp
import clean
from datapoint import *
delta_t=1000

def test():
    global mmmm
    mmmm=32

"""
rely on result_cleaned
"""
def ressample():
    global ressample_time,result_cont
    t_set=[p.t for p in clean.result_cleaned["6061b40"]]
    max_t=max(t_set)
    min_t=min(t_set)
    print("delta_t",delta_t, "max_t" ,max_t)

    max_i=max([p.i for p in extract.all_p])
    ressample_time=np.arange(0,max_t,delta_t)
    tmp_i=max_i
    #filling missing value:

    mul_set_i=0
    win_set_i=0
    result_cont={}
    mul_set=[p.t for p in extract.result_cleaned["6061b40"]]
    k="6061b40"#mul
    result_cont["mul cleaned"]=[]
    last_t=0
    for t in ressample_time:
        ref_t=0 if mul_set_i==len(mul_set) else  mul_set[mul_set_i]
        if t<ref_t or mul_set_i==len(mul_set):
            tmp_i+=1
            tmp_t=t
            tmp_sec=0
            tmp_max=0
            tmp_av=0
            tmp_addr=k
            new_p=DataPoint(
                i=tmp_i,t=tmp_t,addr=tmp_addr,
                sec=tmp_sec,av=tmp_av,ma=tmp_max
            )
            result_cont["mul cleaned"].append(new_p)
        else:
            mul_set_i+=1
            tmp_i+=1
            tmp_t=t
            tmp_sec=250
            tmp_max=250
            tmp_av=250
            tmp_addr=k
            new_p=DataPoint(
                i=tmp_i,t=tmp_t,addr=tmp_addr,
                sec=tmp_sec,av=tmp_av,ma=tmp_max
            )
            result_cont["mul cleaned"].append(new_p)
            print("found mul@",ref_t,"/",max_t,"=>",int(100*ref_t/max_t),",d=",tmp_t-ref_t,"/",ref_t-last_t)
            last_t=ref_t
    

    print("drawing cont figure")
    fig1,ax=plt.subplots(1,1)
    ax.scatter([r_k.t for r_k in result_cont["mul cleaned"]],[r_k.av for r_k in result_cont["mul cleaned"]],[1],label="mul cleaned")
    ax.margins(x=0,y=0.2)
    ax.set_xticks(np.linspace(min_t, max_t+1, 200))
    ax.legend()
    fig1.set_size_inches(250, 8.5, forward=False)
    print("saving figure")
    fig1.savefig("res/cont.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)

def fft():
    global ressample_time,result_cont,maxima

    print("fft compute and figure")
    fig1,ax=plt.subplots(1,1)
    window=scipy.signal.windows.hamming(len(ressample_time))
    mul_fft_input=np.array([r_k.av for r_k in result_cont["mul cleaned"]],dtype=np.float64)

    mul_fft_input-=(sum(mul_fft_input)/len(mul_fft_input))

    result_cont["mul cleaned fft"]=[
        scipy.fft.fftfreq(len(mul_fft_input))/delta_t,
        np.abs(scipy.fft.fft(window*mul_fft_input))
        ]

    ax.plot(result_cont["mul cleaned fft"][0],result_cont["mul cleaned fft"][1],"-",label="mul fft")
    def f(i):
        return  abs(result_cont["mul cleaned fft"][0][i])>(0.0000/delta_t) and abs(result_cont["mul cleaned fft"][0][i])<(0.001/delta_t)

    maxima_set_y=np.array([result_cont["mul cleaned fft"][1][i] for i in range(len(result_cont["mul cleaned fft"][0])) if f(i)])
    maxima_set_x=np.array([result_cont["mul cleaned fft"][0][i] for i in range(len(result_cont["mul cleaned fft"][0])) if f(i)])
    maxima_id=(-maxima_set_y).argsort()[:3]
    maxima=np.array([[maxima_set_x[id],maxima_set_y[id]] for id in maxima_id])
    print([[(1/m[0]),m[1]] for m in maxima])
    ax.plot(maxima[:,0],maxima[:,1],"o",label="maxima")
    ax.margins(x=0,y=0.2)
    ax.legend()
    fig1.set_size_inches(150, 8.5, forward=False)
    #fig1.set_tight_layout(True)
    print("saving figure")
    fig1.savefig("res/fft_cont.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)

def clean_up():
    global ressample_time,result_cont
    del result_cont
    del ressample_time
