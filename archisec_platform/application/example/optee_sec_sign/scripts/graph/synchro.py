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
from datapoint import *
import fft
import clean

"""
need extract.result_cleaned and fft.maxima
"""
def synchro():
    global result_synchro
    pseudo_F=fft.maxima[0][0]
    pseudo_T=abs(1/pseudo_F)
    duty=0.1
    def w(t,off):
        p_t=(t+off)%pseudo_T
        if p_t>(pseudo_T*duty/2) and p_t<(pseudo_T*(1.0-(duty/2))):
            return 0.0
        else :
            return 1.0
    
    offset_set=np.linspace(0,pseudo_T,1000)
    mul_set=clean.result_cleaned["6061b40"]
    correl=np.array([sum([w(p.t,off) for p in mul_set]) for off in offset_set])
    correl_id=(-correl).argsort()[:3]
    correl_max=np.array([[offset_set[id],correl[id]] for id in correl_id])
    fig1,axes=plt.subplots(2,1)
    ax=axes[0]
    ax.set_title("correl")
    
    ax.plot(offset_set,correl,"-",label="correl")
    ax.plot(correl_max[:,0],correl_max[:,1],"o",label="maxima")
    ax.legend()
    ax.margins(0)
    ax.set_xticks(np.linspace(0, pseudo_T, 200))

    good_offset=correl_max[0][0]
    result_synchro={}
    for k in clean.result_cleaned.keys():
        result_synchro[k]=[]
        for p in clean.result_cleaned[k]:
            if w(p.t,good_offset)>0.5:
                result_synchro[k].append(p.copy())

    ax=axes[1]
    for k in clean.result_cleaned.keys():
        if k in extract.result.keys():
            ax.scatter([r_k.t for r_k in clean.result_cleaned[k]],[r_k.av for r_k in clean.result_cleaned[k]],[1],label=k)
    for k in result_synchro.keys():
        print("key:",k)
        if k in extract.result.keys():
            ax.plot([r_k.t for r_k in result_synchro[k]],[r_k.av for r_k in result_synchro[k]],'o',label=k)
    ax.margins(0)
    ax.legend()
    #ax.set_xticks(np.linspace(min(extract.all_t), max(extract.all_t)+1, 200))

    
    fig1.set_size_inches(250, 10.5, forward=False)
    fig1.savefig("res/synchro.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)