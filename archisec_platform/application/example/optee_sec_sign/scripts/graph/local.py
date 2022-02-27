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
import glbs

def local_graph():
    global result,special_point_x,all_p,window_end_x,window_start_x,all_t,time_per_tick
    local_aver_x=[]
    local_aver_y=[]
    local_aver_dict={}
    local_dens_dict={}
    #local_dens_dict['6061b80']=[[],[]]
    for k in glbs.result.keys():
        local_dens_dict[k]=[[],[]]
    local_aver_t=[]
    j=0# range(len(all_t)):
    for i in range(1,len(local_aver_x)-1):
        x_i0=local_aver_x[i-1]
        x_i=local_aver_x[i]
        x_i1=local_aver_x[i+1]
        restore_j=j
        loc_count={}
        for k in local_dens_dict.keys():
            local_dens_dict[k][0].append(x_i)
            local_dens_dict[k][1].append(0)
        count=0
        while j<len(all_p):
            t=all_p[j].t
            y=all_p[j].y
            ind=all_p[j].i
            addr=all_p[j].addr
            j+=1
            if t>x_i0 and t<=x_i1:
                if y>160 and y<260:#if it's a hit
                    if not addr in loc_count.keys():
                        loc_count[addr]=1
                    else:
                        loc_count[addr]+=1
                    local_dens_dict[addr][1][-1]+=1
                    count+=1
            elif t<x_i0:
                restore_j=j
            elif t>x_i1:
                j=restore_j 
                break
            #end for
        aver_y=0
        if len(loc_count)>0:
            aver_y=max(loc_count, key=loc_count.get)
            #if aver_y=='6061b80' and loc_count['6061b80']<100:
            #    loc_count['6061b80']=0
            #    aver_y=max(loc_count, key=loc_count.get)
        print(i,aver_y,loc_count)
        if aver_y!=0:
            local_aver_y.append(aver_y)
            if not aver_y in local_aver_dict.keys():
                local_aver_dict[aver_y]=[[x_i],[1.0]]
            else:
                local_aver_dict[aver_y][0].append(x_i)
                local_aver_dict[aver_y][1].append(1.0)
            local_aver_t.append(x_i)
        for addr in local_dens_dict.keys():
            local_dens_dict[addr][1][-1]=local_dens_dict[addr][1][-1] if count>0 else 0 

    fig3,ax=plt.subplots(1,1)
    fig4,ax2=plt.subplots(1,1)
    i=0

    leg=[]
    for k in local_aver_dict.keys():
        print(k)
        ax2.scatter(local_aver_dict[k][0],[i]*len(local_aver_dict[k][0]),[1],label=k)
        leg+=[str(k)]
        i+=1
    ax2.legend()
    leg=[]
    ax.plot(special_point_x,[10]*len(special_point_x),'o',label='special')
    ax.plot(window_end_x,[10]*len(window_end_x),'x',label='window_end')
    ax.plot(window_start_x,[10]*len(window_start_x),'x',label='window_start')
    for k in local_dens_dict.keys():#test4.png"
        print(k)
        ax.plot(local_dens_dict[k][0],local_dens_dict[k][1],label=k)
        leg+=[str(k)]
    ax.legend()
    ax.margins(0)

    ax.set_xlabel("time_per_tick="+str(time_per_tick))
    print("saving figure")
    fig3.set_size_inches(400, 5.5, forward=False)
    ax.set_xticks(np.linspace(min(all_t), max(all_t)+1, 150))
    fig3.savefig("res/test4.jpg",dpi=100,bbox_inches='tight',pad_inches=0)
    fig4.savefig("res/test5.png")
    plt.close(fig3)