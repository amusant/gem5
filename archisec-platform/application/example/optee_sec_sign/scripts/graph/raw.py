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
import extract

def draw():
    print("drawing big figure")
    #first figure
    print(max(extract.all_i))
    max_t=max(extract.all_t)
    min_t=min(extract.all_t)
    fig1,axes=plt.subplots(1,1)
    ax=axes
    mm=[p for p in extract.all_p if p.addr=="mont mul"]
    ax.plot(extract.special_point_x,[180]*len(extract.special_point_x),'o',label='special')
    ax.plot([p.t for p in mm],[p.y for p in mm],'|',label='mont mul')
    ax.plot(extract.window_end_x,[180]*len(extract.window_end_x),'<',label='window_end')
    ax.plot(extract.window_start_x,[180]*len(extract.window_start_x),'>',label='window_start')
    for k in extract.result.keys():
        print("key:",k)
        ax.scatter([r_k.t for r_k in extract.result[k]],[r_k.av for r_k in extract.result[k]],[1],label=k)
        ax.margins(0)
    ax.legend(loc='upper left')
    size_inch=80
    ax.set_xticks(np.linspace(min(extract.all_t), max(extract.all_t)+1, size_inch))

    print("saving figure")
    fig1.set_size_inches(size_inch, 4, forward=False)

    #fig1.set_tight_layout(True)
    fig1.savefig("res/raw.jpg",dpi=800,bbox_inches='tight',pad_inches=0)