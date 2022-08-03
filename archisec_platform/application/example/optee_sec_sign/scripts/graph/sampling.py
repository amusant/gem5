import extract
from datapoint import DataPoint
import numpy as np
import matplotlib.pyplot as plt

SIZE_INCH=80

def draw(dict_in,x_vec,filename="none-sample",ax=None,size_inch=SIZE_INCH,):
    fig1=None
    if type(ax)==type(None):
        fig1,ax=plt.subplots(1,1)
    for k in dict_in.keys():
        print("keys:",k)
        y_vec=dict_in[k]
        ax.scatter(x_vec,y_vec,[1],label=k)
        
    #clso
    if type(fig1)!=type(None):
        
        ax.margins(0)
        ax.legend(loc='upper left')
        ax.set_title("correl_draw")
        ax.set_xticks(np.linspace(min(x_vec), max(x_vec), size_inch))
        fig1.set_size_inches(size_inch, 10, forward=False)
        #fig1.set_tight_layout(True)
        print("saving figure",filename+".jpg")
        fig1.savefig("res/"+filename+".jpg",dpi=800,bbox_inches='tight',pad_inches=0)
        plt.close(fig1)


def gaussian_filter(y_vecs,x_vec,sigma,delta):
    mu = 0 # mean
    def gaussian(x,):
            return np.exp(-np.power(x - mu, 2.) / (2 * np.power(sigma, 2.)))
    gauss_delay=10*sigma
    gauss_x=np.concatenate((np.arange(-gauss_delay,0,delta),np.arange(0,gauss_delay,delta)))
    gauss_y=gaussian(gauss_x)
    for k in y_vecs.keys():
        y_vecs[k]=np.convolve(y_vecs[k],gauss_y,mode='same')
    #x_vec-=gauss_delay
    return x_vec,y_vecs

def sample(points:list[DataPoint],delta,sigma=None):
    """_summary_

    Args:
        points (list[DataPoint]): _description_
        delta (_type_): _description_
        sigma (_type_, optional): _description_. Defaults to None.

    Returns:
        _type_: _description_
    """
    
    x_s=[p.x for p in points]
    min_t=min(x_s)
    max_t=max(x_s)
    
    y_vecs={}
    x_vec=np.arange(min_t,max_t,delta)
    i=0
    j=0
    last_i={}
    while(i<len(x_vec) and j<len(points)):
        p=points[j]
        x=x_vec[i]
        y=p.y
        t=p.t
        addr=p.addr
        if p.isAddr():
            if not addr in y_vecs.keys():
                y_vecs[addr]=np.zeros(len(x_vec))
                last_i[addr]=None
            if abs(t-x)<delta:
                print("p:",j,"/",len(points),"  x:",i,"/",len(x_vec)," er:",last_i[addr]!=i)
                y_vecs[addr][i]=y
                if last_i[addr]==i:
                    raise Exception("overwrote a value")
                last_i[addr]=i
                
                j+=1
            else:
                i+=1
        else:
            j+=1#skipping point
    if j<len(points):
        raise Exception("points could not be ressampled")
    #gaussian convolution
    if sigma!=None:
        x_vec,y_vecs=gaussian_filter(y_vecs,x_vec,sigma,delta)
        
    return x_vec,y_vecs