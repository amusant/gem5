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
#plt.switch_backend('agg')
import fft
import clean
import extract
from datapoint import DataPoint

"""
@all_p is a list of point containing:
    -normal point coresponding to timings of address
    -special point (p.addr=="special") which will be ignored
    -window start and window end point("window start" "window end") that will be used to determine windows
"""
def compute_from_clean():
    all_p=clean.all_p_cleaned
    recompute_window(all_p,"clean_window")
def compute_from_raw():
    all_p=extract.all_p
    recompute_window(all_p,"raw_window")

def recompute_window(all_p,name):
    global in_window,out_window
    all_p.sort()
    in_window=[]
    out_window=[]
    temp_list=None
    ref_t=0
    for p in all_p:
        k=p.addr
        new_p=p.copy()
        if k=="window start":
            new_p.t-=ref_t
            ref_t=p.t
            
            
            if temp_list is not None:
                out_window.append(new_p)
                out_window+=temp_list
            temp_list=[]
        elif k=="window end":
            new_p.t-=ref_t
            ref_t=p.t
            in_window.append(new_p)
            
            if temp_list is not None:
                in_window+=temp_list
            else:
                print("error leaving window withou entering it")
            temp_list=[]
        elif k != "special":
            if temp_list is not None:
                new_p.t-=ref_t
                temp_list.append(new_p)
        else:
            pass

    in_window_t={}
    out_window_t={}
    in_window_y={}
    out_window_y={}
    for p in in_window:
        k=p.addr
        if k not in in_window_t.keys():
            in_window_t[k]=[]
            in_window_y[k]=[]
            
        in_window_t[k].append(p.t)
        in_window_y[k].append(p.av)

    for p in out_window:
        k=p.addr
        if k not in out_window_t.keys():
            out_window_t[k]=[]
            out_window_y[k]=[]
        out_window_t[k].append(p.t)
        out_window_y[k].append(p.av)
    
    fig2,ax=plt.subplots(2,1)

    
    
    
    #WINDOW classification
    fig2,ax=plt.subplots(2,1)
    max_t=0
    for k in out_window_t.keys():
        if k in in_window_t.keys():
            max_t=max(max_t,max(in_window_t[k]))
        max_t=max(max_t,max(out_window_t[k]))

    #pseudo_F=fft.maxima[0][0]
    #pseudo_T=abs(1/pseudo_F)
    #duty=0.05
    #curr_t=0
    #print("Pseudo_T",pseudo_T)
    #Pseudo Window (trying to guess window aspect)
    #pseudo_window_x=[curr_t,curr_t]
    #pseudo_window_y=[180,260]
    #curr_t+=pseudo_T*(duty/2)
    #while curr_t<max_t:
    #    pseudo_window_x+=[curr_t,curr_t]
    #    pseudo_window_y+=[260,180]
    #    curr_t+=pseudo_T*(1.0-duty)
    #    pseudo_window_x+=[curr_t,curr_t]
    #    pseudo_window_y+=[180,260]
    #    curr_t+=pseudo_T*duty
    #ax[0].plot(pseudo_window_x,pseudo_window_y,"-",label="pseudo window")
    #ax[1].plot(pseudo_window_x,pseudo_window_y,"-",label="pseudo window")


    #WINDOW classification
    
    for k in in_window_t.keys():
        if k in in_window_t.keys() and k in out_window_t.keys():
            if DataPoint.IS_ADDR(k):
                ax[0].scatter(in_window_t[k],in_window_y[k],[1],label=str(k))
                ax[1].scatter(out_window_t[k],out_window_y[k],[1],label=str(k))
            else:
                ax[0].plot(in_window_t[k],in_window_y[k],'o',label=str(k))
                ax[1].plot(out_window_t[k],out_window_y[k],'o',label=str(k))
            
        ax[0].margins(0.001)
        ax[1].margins(0.001)
    ax[0].plot(in_window_t["window end"],[180]*len(in_window_t["window end"]),"x",label="quit in window")
    ax[1].plot(out_window_t["window start"],[180]*len(out_window_t["window start"]),"x",label="quit out window")
    ax[0].legend()
    ax[1].legend()
    ax[0].set_xticks(np.linspace(0, max_t, 100))
    ax[1].set_xticks(np.linspace(0, max_t, 100))
    ax[0].set_title("in window")
    ax[1].set_title("out window")
    print("saving figure","res/"+name+".png")
    fig2.set_size_inches(100, 8.5, forward=False)
    fig2.savefig("res/"+name+".png",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig2)


"""
    global extract.quit_ow_point_x,extract.quit_iw_point_x
    global extract.after_iw_point_x,extract.after_iw_point_y,extract.after_ow_point_x,extract.after_ow_point_y
    fft.maxima
"""
#def window():
#    fig2,ax=plt.subplots(2,1)
#    max_t=0
#    for k in extract.after_iw_point_x.keys():
#            max_t=max(max_t,max(extract.after_iw_point_x[k]))
#            max_t=max(max_t,max(extract.after_ow_point_x[k]))
#    try :
#        pseudo_F=fft.maxima[0][0]
#        pseudo_T=abs(1/pseudo_F)
#        duty=0.05
#        curr_t=0
#        print("Pseudo_T",pseudo_T)
#        #WINDOW classification
#        fig2,ax=plt.subplots(2,1)
#        
#        #Pseudo Window (trying to guess window aspect)
#        pseudo_window_x=[curr_t,curr_t]
#        pseudo_window_y=[180,260]
#        curr_t+=pseudo_T*(duty/2)
#        while curr_t<max_t:
#            pseudo_window_x+=[curr_t,curr_t]
#            pseudo_window_y+=[260,180]
#            curr_t+=pseudo_T*(1.0-duty)
#            pseudo_window_x+=[curr_t,curr_t]
#            pseudo_window_y+=[180,260]
#            curr_t+=pseudo_T*duty
#        ax[0].plot(pseudo_window_x,pseudo_window_y,"-",label="pseudo window")
#        ax[1].plot(pseudo_window_x,pseudo_window_y,"-",label="pseudo window")
#    except:
#        pass
#
#    #WINDOW classification
#    
#    for k in extract.after_iw_point_x.keys():
#        ax[0].scatter(extract.after_iw_point_x[k],extract.after_iw_point_y[k],[1],label=str(k))
#        ax[1].scatter(extract.after_ow_point_x[k],extract.after_ow_point_y[k],[1],label=str(k))
#        ax[0].margins(0.001)
#        ax[1].margins(0.001)
#    ax[0].plot(extract.quit_iw_point_x,[180]*len(extract.quit_iw_point_x),"x",label="quit in window")
#    ax[1].plot(extract.quit_ow_point_x,[180]*len(extract.quit_ow_point_x),"x",label="quit out window")
#    ax[0].legend()
#    ax[1].legend()
#    ax[0].set_xticks(np.linspace(0, max_t, 100))
#    ax[1].set_xticks(np.linspace(0, max_t, 100))
#    ax[0].set_title("in window")
#    ax[1].set_title("out window")
#    print("saving figure")
#    fig2.set_size_inches(100, 8.5, forward=False)
#    fig2.savefig("res/cmp_window.png",dpi=250,bbox_inches='tight',pad_inches=0)
#    plt.close(fig2)