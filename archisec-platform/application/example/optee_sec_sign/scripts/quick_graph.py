import numpy as np
import re
import rsa
import matplotlib.pyplot as plt
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker
import multiprocessing as mp
#plt.switch_backend('agg')
#Entering ROI @  4738332204000
#Leaving ROI @  8653303192000


OUTPUT_FILE="m5out/sub1/output.log"
GDB_FILE="res/gdb14.txt"


plt.switch_backend('pdf')
result={}
all_t=[]
all_y=[]
all_i=[]
#special_list=[15536,32819]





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
pending_after_point_x={}
pending_after_point_y={}



try :
    with open(OUTPUT_FILE) as f:
        for l in f.readlines():
            m=re.search(r"^\[(\d+)\]([\da-f]+):\[(\d+),(\d+)\]>m=(\d+),av=(\d+),sec=(\d+);",l)
            if m:
                addr=m.group(2)
                i=int(m.group(1))
                t=int(m.group(3))
                ma=int(m.group(5))
                av=int(m.group(6))
                sec=(int(m.group(7)))
                y=av
                if True:
                    if addr not in result.keys():
                        result[addr]=[[],[],[],[]]
                    result[addr][0].append(t)
                    result[addr][1].append(ma)
                    result[addr][2].append(av)
                    result[addr][3].append(sec)
                    all_t.append(t)
                    all_i.append(int(i))
                    all_y.append([addr,ma,av,sec,i])
                    if type(pending_after_point_ref)!=type(None):
                        if addr not in pending_after_point_x.keys():
                            pending_after_point_x[addr]=[]
                            pending_after_point_y[addr]=[]
                        pending_after_point_x[addr].append(t-pending_after_point_ref)
                        pending_after_point_y[addr].append(y)
except: 
    pass
print(max(all_i))



with open('mnt/private.pem', mode='rb') as privatefile:
    keydata = privatefile.read()
privkey = rsa.PrivateKey.load_pkcs1(keydata)
bits="{0:b}".format(privkey.d)
bits=bits[::-1]
mul_period=0.310*1e7
start_time=1.433*1e8
key_waveform_t=[start_time]
key_waveform_y=[60]
t=start_time
state=0
nbits=6
max_t=max(all_t)
for b in bits:
    if b=='0' and state==0:
        continue
    if b=='0' and state==1:
        key_waveform_t+=[t]
        key_waveform_y+=[60]
        t+=mul_period
    if b=='1' and state!=2:
        state=2
    
    elif state==2:
        nbits-=1
        if (nbits==0):
            for k in range(7):
                key_waveform_t+=[t]
                key_waveform_y+=[260]
                t+=mul_period
            nbits=6
            state=1
            key_waveform_t+=[t]
            key_waveform_y+=[260]
            key_waveform_t+=[t]
            key_waveform_y+=[60]
    if t>max_t:
        break



fig1,axes=plt.subplots(3,1)
id=1
axis_title=["","max","average","sec"]
for ax in axes:
    for k in result.keys():
        ax.scatter(result[k][0],result[k][id],[1],label=k)
        ax.margins(0)
        #ax.plot(key_waveform_t,key_waveform_y,label="key")
        ax.set_title(axis_title[id])
    ax.set_xticks(np.linspace(min(all_t), max(all_t)+1, 200))
    ax.legend()
    id+=1


print("saving figure")
fig1.set_size_inches(250, 15, forward=False)
fig1.savefig("res/quick.jpg",dpi=250,bbox_inches='tight',pad_inches=0)
plt.close(fig1)

