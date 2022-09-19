from operator import ne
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
import extract
from datapoint import *


"""
all_p_filled contains every point including "window start" "window end" and "special"
"""

def remove_hole():
    global result_filled,all_p_filled,others_filled
    compute_delta=[]
    last_t=0
    for p in extract.all_p:
        compute_delta.append(p.t-last_t)
        last_t=p.t
    N_categories=150
    categories_th=np.linspace(min(compute_delta),30000,N_categories)
    categories=(["d<"+str(int(categories_th[0]))]+
        [str(int(categories_th[i-1]))+"<d<"+str(int(categories_th[i])) for i in range(1,len(categories_th))]+
        [str(int(categories_th[-1]))+"<d"])
    bar_delta=[sum([1 for d in compute_delta if d <categories_th[0]])]
    for i in range(1,len(categories_th)):
        bar_delta+=[sum([1 for d in compute_delta if d <categories_th[i] and d>categories_th[i-1]])]
    bar_delta+=[sum([1 for d in compute_delta if d>categories_th[-1]])]
    fig = plt.figure()
    ax = fig.add_axes([0,0,1,1])
    ind=np.arange(len(bar_delta))
    ax.bar(ind, bar_delta, 0.20, color='r',label="compute_delta")
    ax.set_title('compute delta')
    ax.set_xticks(ind, categories)
    ax.legend()
    ax.margins(0.001)
    fig.set_size_inches(250, 8.5, forward=False)
    fig.savefig("res/bar.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig)

    all_p_filled=[]
    #trying to remove holes 
    correction_value=0
    others_filled={"window start":[],"window end":[],"special":[]}
    hole_t=[]
    all_p_input=extract.all_p
    for x in extract.window_start_x:
        all_p_input.append(DataPoint(
            addr="window start",
            t=x,
            av=260,
            sec=260,
            ma=260,
            i=-1,
        ))
    for x in extract.window_end_x:
        all_p_input.append(DataPoint(
            addr="window end",
            t=x,
            av=260,
            sec=260,
            ma=260,
            i=-1,
        ))
    for x in extract.special_point_x:
        all_p_input.append(DataPoint(
            addr="special",
            t=x,
            av=260,
            sec=260,
            ma=260,
            i=-1,
        ))
    all_p_input.sort()
    for p in all_p_input:
        d=(p.t-last_t)
        last_t=p.t
        if d>1000000:
            hole_t.append(p.t)
            correction_value+=d
            print("hole find")
        new_p=p.copy()
        new_p.t-=correction_value
        all_p_filled.append(new_p)
    result_filled={}
    for k in extract.result.keys():
        result_filled[k]=[]

    for p in all_p_filled:
        k=p.addr
        if k in result_filled.keys():
            result_filled[k].append(p)
        if k in others_filled.keys():
            others_filled[k].append(p)
    

    fig,axes = plt.subplots(2,1)
    ax=axes[0]
    result=extract.result
    ax.plot(hole_t,[200]*len(hole_t),"o",label="hole")
    for k in result.keys():
        ax.scatter([r_k.t for r_k in result[k]],[r_k.av for r_k in result[k]],[1],label=k)
    ax.set_title('hole marked')
    ax.legend()
    ax.margins(0.00)

    ax=axes[1]
    ax.plot([p.t for p in others_filled["special"]],[p.av for p in others_filled["special"]],'o',label="special")
    ax.plot([p.t for p in others_filled["window start"]],[p.av for p in others_filled["window start"]],'>',label="window start")
    ax.plot([p.t for p in others_filled["window end"]],[p.av for p in others_filled["window end"]],'<',label="window end")
    
    for k in result_filled.keys():
        ax.scatter([r_k.t for r_k in result_filled[k]],[r_k.av for r_k in result_filled[k]],[1],label=k)
    ax.set_title('hole filled')
    ax.legend()
    ax.margins(0.00)
    fig.set_size_inches(250, 8.5, forward=False)
    fig.savefig("res/no_hole.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig)


def clean():
    global window_start,window_end,others_filled,all_p_cleaned,result_cleaned
    NEAR_TH_DT=1000000
    all_p_cleaned=[]
    result_cleaned={}
    clusters=[]
    result_cleaned["found"]=[]
    for k in extract.result.keys():
        result_cleaned[k]=[]
    
    
    j=0
    last_k=0
    while j<len(all_p_filled):
        p=all_p_filled[j]
        if p.av>190:
            tmp_cluster=[p]
            for k in range(last_k,len(all_p_filled)):
                p_2=all_p_filled[k]
                if p_2.t<(p.t-NEAR_TH_DT):
                    last_k=k
                    continue
                cluster_c=DataPoint(average=tmp_cluster)
                if abs(p_2.t-cluster_c.t)<=NEAR_TH_DT:
                    if p.addr==p_2.addr and p_2.av>190:
                        tmp_cluster.append(p_2)
                        if len(tmp_cluster)>30:
                            #abnormal loop exit: point is not kept
                            cluster_c=DataPoint(average=tmp_cluster)
                            print("cluster @ ", cluster_c.t)
                            last_k=k
                            j=k
                            clusters.append(cluster_c)
                            break
                else:
                    if len(tmp_cluster)>20:
                        print("cluster abort @ ", cluster_c.t)
                    break
        j+=1
    #finding the start of the trace
    start_of_trace=extract.special_point_x[1]

    threshold_all_p=[p for p in all_p_filled if not( p.av<180 or p.av>260)]
    threshold_all_p=threshold_all_p[:int(len(threshold_all_p)*0.95)]

    #cleaning
    NEAR_CLUSTER=2*NEAR_TH_DT
    for p in threshold_all_p:
        skip=False
        
        #remove point before start
        if start_of_trace>p.t:
            skip=True
            continue#skipping
        new_p=p.copy()
        new_p.t-=start_of_trace
        if p.av<180 or p.av>260:#this is the condition on which a point is remove from the data
            skip=True
            continue#skipping
        for c in clusters:
            if abs(p.t-c.t)<NEAR_CLUSTER and p.addr==c.addr:
                    result_cleaned["found"].append(new_p)
                    skip=True
                    continue#skipping
        if not skip :
            k=p.addr
            if p.isAddr():
                result_cleaned[k].append(new_p)
            all_p_cleaned.append(new_p)
    

    window_start=[p.t-start_of_trace for p in others_filled["window start"]]
    window_end=[p.t-start_of_trace for p in others_filled["window end"]]

    print("drawing big figure")
    #first figure
    print(max(extract.all_i))
    max_t=max(extract.all_t)
    min_t=min(extract.all_t)
    fig1,axes=plt.subplots(2,1)
    ax=axes[0]
    ax.plot(extract.special_point_x,[180]*len(extract.special_point_x),'o',label='special')
    ax.plot(extract.window_end_x,[180]*len(extract.window_end_x),'<',label='window_end')
    ax.plot(extract.window_start_x,[180]*len(extract.window_start_x),'>',label='window_start')
    for k in extract.result.keys():
        print("key:",k)
        ax.scatter([r_k.t for r_k in extract.result[k]],[r_k.av for r_k in extract.result[k]],[1],label=k)
        ax.margins(0)
    ax.legend()
    ax.set_xticks(np.linspace(min(extract.all_t), max(extract.all_t)+1, 200))

    print(len(all_p_filled))
    all_p_filled.sort()
    print(len(all_p_filled))
    ax=axes[1]
    for k in result_cleaned.keys():
        ax.scatter([r_k.t for r_k in result_cleaned[k]],[r_k.av for r_k in result_cleaned[k]],[1],label=k)
    ax.margins(0)
    ax.plot([p.t-start_of_trace for p in clusters if p.t-start_of_trace>0],[p.av for p in clusters if p.t-start_of_trace>0],"o",label="clusters")
    #ax.plot([r_k.t for r_k in glbs.result_cleaned["mul cleaned"]],[r_k.av for r_k in glbs.result_cleaned["mul cleaned"]],"-",label="mul cleaned")
    #ax.plot([r_k.t for r_k in glbs.result_cleaned["win cleaned"]],[r_k.av for r_k in glbs.result_cleaned["win cleaned"]],"-",label="win cleaned")
    ax.legend()
    ax.set_xticks(np.linspace(min_t, max_t+1, 200))

    print("saving figure")
    fig1.set_size_inches(250, 8.5, forward=False)

    #fig1.set_tight_layout(True)
    fig1.savefig("res/raw_and_process.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)