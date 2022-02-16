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
#Entering ROI @  4738332204000
#Leaving ROI @  8653303192000


OUTPUT_FILE="res/output24.log"
GDB_FILE="res/gdb24.txt"


class DataPoint:
    regex=re.compile(r"^\[(\d+)\]([\da-f]+):\[(\d+),(\d+)\]>m=(\d+),av=(\d+),sec=(\d+);")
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



#first figure
print(max(all_i))

fig1,axes=plt.subplots(2,1)
ax=axes[0]
ax.plot(special_point_x,[180]*len(special_point_x),'o',label='special')
ax.plot(window_end_x,[180]*len(window_end_x),'<',label='window_end')
ax.plot(window_start_x,[180]*len(window_start_x),'>',label='window_start')
for k in result.keys():
    print("key:",k)
    ax.scatter([r_k.t for r_k in result[k]],[r_k.av for r_k in result[k]],[1],label=k)
    ax.margins(0)
ax.legend()
ax.set_xticks(np.linspace(min(all_t), max(all_t)+1, 200))

print(len(all_p))
all_p.sort()
print(len(all_p))

#removing clusters and keeping only hit
NEAR_TH_DT=1000000
all_p_cleaned=[]
result_cleaned={}
clusters=[]
for k in result.keys():
    result_cleaned[k]=[]
result_cleaned["found"]=[]
j=0
last_k=0
while j<len(all_p):
    p=all_p[j]
    if p.av>190:
        tmp_cluster=[p]
        for k in range(last_k,len(all_p)):
            p_2=all_p[k]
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
NEAR_CLUSTER=2*NEAR_TH_DT
for p in all_p:
    skip=False
    if p.av<180 or p.av>260:#this is the condition on which a point is remove from the data
        continue#skipping
    for c in clusters:
        if abs(p.t-c.t)<NEAR_CLUSTER and p.addr==c.addr:
                result_cleaned["found"].append(p)
                skip=True
    if not skip :
        k=p.addr
        result_cleaned[k].append(p)
        all_p_cleaned.append(p)

    
delta_t=50
max_t=max(all_t)
min_t=min(all_t)
print("delta_t",delta_t, "max_t" ,max_t)

max_i=max([p.i for p in all_p])
ressample_time=np.arange(0,max_t,delta_t)
tmp_i=max_i
#filling missing value:

mul_set_i=0
win_set_i=0
result_cont={}
mul_set=[p.t for p in result_cleaned["6061b40"]]
result_cont["mul cleaned"]=[]
win_set=[p.t for p in result_cleaned["6062440"]]
result_cont["win cleaned"]=[]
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
        print("found mul@",ref_t,"/",max_t,"=>",int(100*ref_t/max_t),",d=",tmp_t-ref_t)
    
    ref_t=0 if win_set_i==len(win_set) else win_set[win_set_i]
    if t<ref_t or win_set_i==len(win_set):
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
        result_cont["win cleaned"].append(new_p)
    else:
        win_set_i+=1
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
        result_cont["win cleaned"].append(new_p)
        print("found win@",ref_t,"/",max_t,"=>",int(100*ref_t/max_t),",d=",tmp_t-ref_t)

print("drawing big figure")
ax=axes[1]
for k in result_cleaned.keys():
    ax.scatter([r_k.t for r_k in result_cleaned[k]],[r_k.av for r_k in result_cleaned[k]],[1],label=k)
ax.margins(0)
ax.plot([p.t for p in clusters],[p.av for p in clusters],"o",label="clusters")
#ax.plot([r_k.t for r_k in result_cleaned["mul cleaned"]],[r_k.av for r_k in result_cleaned["mul cleaned"]],"-",label="mul cleaned")
#ax.plot([r_k.t for r_k in result_cleaned["win cleaned"]],[r_k.av for r_k in result_cleaned["win cleaned"]],"-",label="win cleaned")
ax.legend()
ax.set_xticks(np.linspace(min_t, max_t+1, 200))

print("saving figure")
fig1.set_size_inches(250, 8.5, forward=False)

#fig1.set_tight_layout(True)
fig1.savefig("res/raw_and_process.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
plt.close(fig1)




fig1,ax=plt.subplots(1,1)
ax.scatter([r_k.t for r_k in result_cont["mul cleaned"]],[r_k.av for r_k in result_cont["mul cleaned"]],[1],label="mul cleaned")
ax.scatter([r_k.t for r_k in result_cont["win cleaned"]],[r_k.av for r_k in result_cont["win cleaned"]],[1],label="win cleaned")
ax.margins(x=0,y=0.2)
ax.set_xticks(np.linspace(min_t, max_t+1, 200))
ax.legend()
fig1.set_size_inches(250, 8.5, forward=False)
print("saving figure")
fig1.savefig("res/cont.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
plt.close(fig1)


window=scipy.signal.windows.hamming(len(ressample_time))

print("fft compute and figure")
fig1,ax=plt.subplots(1,1)

mul_fft_input=np.array([r_k.av for r_k in result_cont["mul cleaned"]],dtype=np.float64)
win_fft_input=np.array([r_k.av for r_k in result_cont["win cleaned"]],dtype=np.float64)

mul_fft_input-=(sum(mul_fft_input)/len(mul_fft_input))
win_fft_input-=(sum(win_fft_input)/len(win_fft_input))

result_cont["mul cleaned fft"]=[
    scipy.fft.fftfreq(len(mul_fft_input)),
    np.abs(scipy.fft.fft(mul_fft_input))
    ]
result_cont["win cleaned fft"]=[
    scipy.fft.fftfreq(len(win_fft_input)),
    np.abs(scipy.fft.fft(win_fft_input))
    ]
ax.plot(result_cont["mul cleaned fft"][0],result_cont["mul cleaned fft"][1],"-",label="mul fft")
ax.plot(result_cont["win cleaned fft"][0],result_cont["win cleaned fft"][1],"-",label="win fft")

maxima_id=(-result_cont["mul cleaned fft"][1]).argsort()[:15]
maxima=np.array([[result_cont["mul cleaned fft"][0][id],result_cont["mul cleaned fft"][1][id]] for id in maxima_id if abs(result_cont["mul cleaned fft"][0][id])>0.001])
print(maxima)
ax.plot(maxima[:,0],maxima[:,1],"o",label="maxima")
ax.margins(x=0,y=0.2)
ax.legend()
fig1.set_size_inches(150, 8.5, forward=False)
#fig1.set_tight_layout(True)
print("saving figure")
fig1.savefig("res/fft_cont.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
plt.close(fig1)
#DCT HIT
#max_T=max_t/10
#N_T=100
#T_space=np.linspace(0,max_T,N_T+1,endpoint=True)[1:]
#T_range=range(len(T_space))


#fig1,ax=plt.subplots(1,1)
#leg=[]
#leg+=["special"]
#ax.plot(special_point_x,[180]*len(special_point_x),'o',label='special')
#for k in ['6062300']:
#    print("key:",k)
#    print("l_t",len(result[k][0]))
#    print("l_m",len(result[k][1]))
#    print("l_a",len(result[k][2]))
#    ax.scatter(result[k][0],result[k][2],[1],label=k)
#    ax.margins(0)
#    leg+=[str(k)]
#ax.legend()
#print("saving figure")
#fig1.set_size_inches(200, 10.5, forward=False)
#ax.set_xticks(np.linspace(min(all_t), max(all_t)+1, 200))
#fig1.savefig("res/test22.png",dpi=200,bbox_inches='tight',pad_inches=0)
#plt.close(fig1)



N_aver=1000000
local_aver_x=np.linspace(min(all_t),max(all_t),N_aver)
time_per_tick=(max(all_t)-min(all_t))/N_aver

#result2={}
#for k in result.keys():
#    result2[k]=[[],[]]
#    for i in range(len(result[k][0])):
#        r=None
#        if abs(result[k][2][i]-210)<10:
#            r=1
#        elif abs(result[k][2][i]-150)<10:
#            r=0
#        if r!=None:
#            result2[k][0].append(result[k][0][i])
#            result2[k][1].append(r)
#fig2,ax=plt.subplots(1,1)
#leg=[]
#for k in result2.keys():
#    ax.scatter(result2[k][0],result2[k][1],[1])
#    leg+=[str(k)]
#ax.legend(leg)
#print("saving figure")
#fig2.savefig("res/test3.png")
#plt.close(fig2)
#

#WINDOW classification
fig2,ax=plt.subplots(2,1)
max_t=0
for k in after_iw_point_x.keys():
    max_t=max(max_t,max(after_iw_point_x[k]))
    max_t=max(max_t,max(after_ow_point_x[k]))
    ax[0].scatter(after_iw_point_x[k],after_iw_point_y[k],[1],label=str(k))
    ax[1].scatter(after_ow_point_x[k],after_ow_point_y[k],[1],label=str(k))
    ax[0].margins(0.001)
    ax[1].margins(0.001)
ax[0].plot(quit_iw_point_x,[180]*len(quit_iw_point_x),"x",label="quit in window")
ax[1].plot(quit_ow_point_x,[180]*len(quit_ow_point_x),"x",label="quit out window")
ax[0].legend()
ax[1].legend()
ax[0].set_xticks(np.linspace(0, max_t, 100))
ax[1].set_xticks(np.linspace(0, max_t, 100))
ax[0].set_title("in window")
ax[1].set_title("out window")
print("saving figure")
fig2.set_size_inches(100, 8.5, forward=False)
fig2.savefig("res/cmp_window.png",dpi=250,bbox_inches='tight',pad_inches=0)
plt.close(fig2)


#DCT window

#print("compute DCT")
#DCT_iw={}
#DCT_ow={}
##hammingreturn self.comparee()<other.comparee()
#def w_h(x,L):
#    return 0.54*-0.46*np.cos(2*np.pi*x/L)
#def dct_one(arg):
#    x,y,T,x_r=arg
#    L=max(x)
#    return np.abs(np.sum([ w_h(x[i],L)*y[i]*np.exp(-2j*np.pi*x[i]/T) for i in x_r]))
#
#
#for k in after_iw_point_x.keys():
#    ith_y=[0 if y<160 else 300 for y in after_iw_point_y[k]]
#    oth_y=[0 if y<160 else 300 for y in after_ow_point_y[k]]
#    x_range_i=range(len(after_iw_point_x[k]))
#    x_range_o=range(len(after_ow_point_x[k]))
#    with mp.Pool(processes = 10) as p:
#        DCT_iw[k]=p.map(dct_one,[ (after_iw_point_x[k],ith_y,T,x_range_i) for T in T_space])
#        DCT_ow[k]=p.map(dct_one,[ (after_ow_point_x[k],oth_y,T,x_range_o) for T in T_space])
#    #for j in range(len(T_space)):
#    #    print(j,"/",len(T_space))
#    #    T=T_space[j]
#    #    DCT_iw[k].append(np.sum([after_iw_point_y[k][i]*2*np.cos(2*np.pi*after_iw_point_x[k][i]/T) for i in x_range_i]))
#    #DCT_ow[k]=[]
#    #for j in range(len(T_space)):
#    #    print(j,"/",len(T_space))
#    #    T=T_space[j]
#    #    DCT_ow[k].append(np.sum([after_ow_point_y[k][i]*2*np.cos(2*np.pi*after_ow_point_x[k][i]/T) for i in x_range_o]))
#    #DCT_iw[k]=[sum([after_iw_point_y[k][i]*2*np.cos(2*np.pi*after_iw_point_x[k][i]/T) for i in x_range]) for T in T_space]
#    #DCT_ow[k]=[sum([after_ow_point_y[k][i]*2*np.cos(2*np.pi*after_ow_point_x[k][i]/T) for i in x_range]) for T in T_space]
#
#fig2,ax=plt.subplots(2,1)
#for k in DCT_iw.keys():
#    ax[0].plot(T_space,DCT_iw[k],label=str(k))
#    ax[1].plot(T_space,DCT_ow[k],label=str(k))
#    ax[0].margins(0)
#    ax[1].margins(0)
#ax[0].legend()
#ax[1].legend()
#ax[0].set_xticks(np.linspace(0, max_T, 100))
#ax[1].set_xticks(np.linspace(0, max_T, 100))
#ax[0].set_title("in window DCT")
#ax[1].set_title("out window DCT")
#print("saving figure")
#fig2.set_size_inches(100, 8.5, forward=False)
#fig2.savefig("res/dct_window.png",dpi=250,bbox_inches='tight',pad_inches=0)
#plt.close(fig2)



local_aver_y=[]
local_aver_dict={}
local_dens_dict={}
#local_dens_dict['6061b80']=[[],[]]
for k in result.keys():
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

