import extract
from datapoint import DataPoint
import numpy as np
import matplotlib.pyplot as plt

def correlate():
    global label_cor
    label_cor=sort(extract.all_p)
    draw(label_cor)
def ressample_sum(min_t,max_t,y_vec_dict):
    x_vec=np.arange(min_t,max_t+1)
    y_vec_dict_out={}
    for k in y_vec_dict.keys():
        y_vec_dict_out[k]=np.zeros(len(x_vec))
        for p in y_vec_dict[k]:
            if x_vec[p.t-min_t]!=p.t:
                raise ValueError(f"invalid index:{(p.t-min_t)}!={p.t}")
            y_vec_dict_out[k][p.t-min_t]+=p.y
    return x_vec,y_vec_dict_out

def control_group(labels,points,horizon):
    lab_id=1
    point_id=0
    out_points=[]
    already_one=False
    while(point_id<len(points) and lab_id<(len(labels))):
        l=labels[lab_id]
        l_1=labels[lab_id-1]
        p=points[point_id]
        if p.t>l_1.t and p.t<l.t and not already_one:
            if abs(p.t-l_1.t)>horizon and abs(p.t-l.t)>horizon:
                out_points.append(p)
                already_one=True
        if l.t<p.t:
            already_one=False
            lab_id+=1
        else:
            point_id+=1
    out_labels=[]
    for p in out_points:
        new_l=p.copy()
        new_l.addr="None"
        out_labels.append(new_l)
    return out_labels

def sort(all_p : list[DataPoint]):
    HORIZON=10000
    labels=[p for p in all_p if p.isLabel()]
    points=[p for p in all_p if p.isAddr()]
    label_cor={}
    labels=[l for l in labels if not l.isSpecial()]
    control=control_group(labels,points,HORIZON)
    print(len(control),len(labels))
    labels+=control
    for l in labels:
        if not l.name in label_cor.keys():
            label_cor[l.name]=[[],[]]
    print(label_cor.keys())
    
    i=0
    for p in points:
        print("point[",i,"/",len(points),"]",end='\r')
        for l in labels:
            if abs(p.x-l.x)<HORIZON:
                new_p=p.copy()
                new_p.t-=l.t
                new_l=l.copy()
                new_l.t=0
                label_cor[l.name][0].append(new_l)
                label_cor[l.name][1].append(new_p)
        i+=1
    for k in label_cor.keys():
        new_dict={}
        for p in label_cor[k][1]:
            if p.addr not in new_dict.keys():
                new_dict[p.addr]=[]
            new_dict[p.addr].append(p)
        label_cor[k].append(new_dict)
    return label_cor

def draw(label_cor):
    """
    draw label_cor
    Args:
        label_cor (dict): label cor is a dick where the keys are labels classes
        each entry being : 
        -[0] a list of all the labels in the class
        -[1] a list of all point arround the labeled
        -[2] a dict with point sorted by addresses each key being an address
    """
    print("drawing big figure")
    #first figure
    
    #computing max_t and min_t
    max_t=None
    min_t=None
    for k in label_cor.keys():
        t_list=[p.t  for p in label_cor[k][1]]
        max_tmp=max(t_list)
        min_tmp=min(t_list)
        if type(max_t)==type(None):
            max_t=max_tmp
        elif max_tmp>max_t:
            max_t=max_tmp
        if type(min_t)==type(None):
                min_t=min_tmp   
        elif min_t>min_tmp:
            min_t=min_tmp


    print(max_t,min_t)
    
    fig_count=len(label_cor.keys())
    
    fig1,axes=plt.subplots(fig_count,1)
    
    #sorting point by address

        
    size_inch=80
    i=0
    mu, sig = 0, 100 # mean and standard deviation
    def gaussian(x, mu, sig):
        return np.exp(-np.power(x - mu, 2.) / (2 * np.power(sig, 2.)))
    
    for l in label_cor.keys():
        print("label:",l)
        ax=axes[i]
        addr_dict=label_cor[l][2]
        x_vec,y_vec_dict=ressample_sum(min_t,max_t,addr_dict)
        s=gaussian(x_vec,mu,sig)
        for k in y_vec_dict.keys():
            print("keys:",k)
            y_vec=y_vec_dict[k]
            y_vec=np.convolve(y_vec,s,mode="same")
            ax.scatter(x_vec,y_vec,[1],label=k)
        ax.margins(0)
        ax.legend(loc='upper left')
        
        ax.set_xticks(np.linspace(min_t, max_t, size_inch))
        ax.set_title(l)
        i+=1

    print("saving figure")
    fig1.set_size_inches(size_inch, 10, forward=False)

    #fig1.set_tight_layout(True)
    fig1.savefig("res/correl.jpg",dpi=800,bbox_inches='tight',pad_inches=0)