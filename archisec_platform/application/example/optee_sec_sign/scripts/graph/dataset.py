from audioop import add
import matplotlib.pyplot as plt
import numpy as np
import math
import re
import random
import extract
from datapoint import DataPoint
import pydoc
import cnn

#mont mul
#window end
#window start
#special
#addr
def dataset_from_raw():
    datasets(extract.all_p)
    
TIME_ORIGIN=0
SAMPLE_PERIOD=1000
def ressample(p_list:list[DataPoint]) -> list[DataPoint]:
    out_list=[]
    i=0
    p_list.sort()
    while i<len(p_list):
        p=p_list[i]
        new_p=p.copy()
        new_p.t=((p.t-TIME_ORIGIN)//SAMPLE_PERIOD)*SAMPLE_PERIOD+TIME_ORIGIN
        out_list.append(new_p)
        i+=1#next point

    return out_list
    
#dataset are build using the N possible point that are before an event
#point are number where each bit correpond to the presence of one of the possible adresses
DATASET_S=200
def isHit(p:DataPoint):
    if p.y>190:
        return True
    else:
        return False
def draw(name,addr_p,label_p,special_p=[]):
    print("drawing big figure")
    all_t=[p.t for p in addr_p]+[p.t for p in label_p]+[p.t for p in special_p]
    addr_list=list(set([p.addr for p in addr_p]))
    lab_list=list(set([p.addr for p in label_p]))
    #first figure
    max_t=max(all_t)
    min_t=min(all_t)
    fig1,axes=plt.subplots(1,1)
    ax=axes
    for l in lab_list:
        x=[p.t for p in label_p if p.addr==l]
        y=[p.y for p in label_p if p.addr==l]
        ax.plot(x,y,'|',label=l)
    if len(special_p)>0:
        x=[p.t for p in special_p]
        y=[p.t for p in special_p]
        ax.plot(x,y,'o',label='special')
    
    for k in addr_list:
        print("key:",k)
        ax.scatter([p.t for p in addr_p if p.addr==k],[p.y for p in addr_p if p.addr==k],[1],label=k)
    #ax.margins(0.1)
    ax.legend()
    size_inch=5
    ax.set_xticks(np.linspace(min_t, max_t+1, size_inch))

    print("saving figure")
    fig1.set_size_inches(size_inch, 4, forward=False)
    #fig1.set_tight_layout(True)
    fig1.savefig("res/"+name+".jpg",dpi=800,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)
    
def draw_dataset(name,data_s,addr_list):
    data=np.array(data_s)
    fig1,axes=plt.subplots(len(addr_list),1)
    size_inch=5
    for i in range(len(addr_list)):
        ax=axes[i]
        ax.plot(data[:,i],label=addr_list[i])
        ax.legend()
        ax.set_yticks([0,0.5,1])
        
    print("saving figure")
    fig1.set_size_inches(size_inch, 4, forward=False)
    #fig1.set_tight_layout(True)
    fig1.savefig("res/"+name+".jpg",dpi=800,bbox_inches='tight',pad_inches=0)
    plt.close(fig1)
    


NEGATIVE_PROPORTION=0.9
def datasets(all_p:list[DataPoint]):
    global labeled_sets,addr_set
    addr_p=[p for p in all_p if p.isAddr()]
    label_p=[p for p in all_p if not p.isAddr() and p.name!="special"]
    res_label_p=ressample([p for p in label_p])
    negative_count=int(NEGATIVE_PROPORTION*len(label_p)/(1-NEGATIVE_PROPORTION))
    res_addr_p=ressample([p for p in addr_p])
    #preparing negative labels
    negative_labels=[]
    positive_labels_t=[p.t for p in res_label_p]
    for i in range(negative_count):
        p_i=random.randint(0,len(res_addr_p)-1)
        p=res_addr_p[p_i]
        while p in negative_labels or p.t in positive_labels_t:
            p_i=random.randint(0,len(res_addr_p)-1)
            p=res_addr_p[p_i]
        negative_labels.append(p)
    for p in negative_labels:
        new_p=p.copy()
        new_p.addr="None"
        res_label_p.append(new_p)
    #NOW res_label_p contains both positive labels (real event) and negative labels (no event)
    
    raw_sets=[]
    set_horizon=DATASET_S*SAMPLE_PERIOD
    print("selecting point for each label (raw)")
    for k in range(len(res_label_p)):
        lab=res_label_p[k]
        print("set ", k,"/",len(res_label_p))
        raw_set=[lab,[]]
        for p in res_addr_p:
            if abs(lab.t-p.t)<set_horizon:
                raw_set[1].append(p)
        raw_sets.append(raw_set)    
    #ressampling sets
    addr_set=list(set([p.addr for p in addr_p]))
    def addrToInt(a):
        return 2**(addr_set.index(a)) if a in addr_set else 0
    def addrToIndex(a):
        return addr_set.index(a)
    def f_th(x):
        return np.exp(((x-190)-abs(x-190))/10)
    labeled_sets=[]
    print("refinning data set :")
    for k in range(len(raw_sets)):
        s=raw_sets[k]
        print("set ", k,"/",len(raw_sets))
        labeled_set=[s[0],[s[0].t-i*SAMPLE_PERIOD for i in range(-DATASET_S//2,DATASET_S//2)],[None]*DATASET_S,[[]]*DATASET_S]
        p_list=s[1]
        at_least_a_point=False
        at_least_a_hit=False
        for i in range(len(labeled_set[1])):
            t=labeled_set[1][i]
            labeled_set[2][i]=[0]*len(addr_set)
            for p in p_list:
                if p.t==t:
                    labeled_set[3][i].append(p)
                    if isHit(p):
                       at_least_a_hit=True
                    labeled_set[2][i][addrToIndex(p.addr)]=f_th(p.y)
                        
            if len(labeled_set[3][i])!=0:
                at_least_a_point=True
        if not at_least_a_point:
            print("error no point for a label")
            print(s[0].name,s[0].t)
            print(len(p_list))
            return
        if not at_least_a_hit and s[0].name!= "None":
            print("error no hit for an event")
            print(s[0].name,s[0].t)
            print(len(p_list))
        labeled_sets.append(labeled_set)
    random.shuffle(labeled_sets)

def print_labeled_sets():
    global labeled_sets
    text=""
    for s in labeled_sets:
        lab=s[0]
        text +="label: "+str(lab.name)+" t:"+str(lab.t)+"\n"
        text+= str(s[2])+"\n"
    pydoc.pager(text)


def draw_print_labeled_sets():
    global labeled_sets,ml_sets,addr_set
    while True:
        i=None
        while type(i)!=int or not(i<len(labeled_sets)) or i<0:
            print("choose set (",len(labeled_sets),"):")
            i=int(input())
        s=labeled_sets[i]
        addr_p=sum(s[3],[])
        label_p=[s[0]]
        lab=s[0]
        draw("labeled_set",addr_p,label_p,[])
        draw_dataset("dataset",s[2],addr_set)
        print("set drawn: label:",lab.name)
        print("set:",s[2])
        
        

#uses 
# @globals labeled_sets : list of set 
# with s
# s[0] label
# s[1] time for possible point of the set
# s[2] list of presence of each address for the time instant s[1][i] (dataset)
# s[3] list of the point for each time instant s[1][i]
# addr_set
#produce:
# @globals ml_sets
def try_ml_on_dataset():
    global labeled_sets,ml_sets,addr_set
    ml_sets=[]
    out_vec_events=list(set([s[0].name for s in labeled_sets if s[0].name!= "None" or True]))
    for s in labeled_sets:
        out_vec=[0]*len(out_vec_events)
        if s[0].name!="None" or True:
            out_vec[out_vec_events.index(s[0].name)]=1
        x_vec=s[2]
        #x_vec=[[0.0]*len(addr_set)]*DATASET_S
        #for i in range(len(s[3])):
        #    for p in s[3][i]:
        #        j=addr_set.index(p.addr)
        #        x_vec[i][j]=p.y
        if sum(sum(x_vec,[]))==0 and s[0].name!="None":
            print("illegal example")
            print(s[0].name,s[0].t)
            print(s[2])
            return
        ml_sets.append([out_vec,x_vec])
        
    cnn.learn(ml_sets)
    print(out_vec_events)
    