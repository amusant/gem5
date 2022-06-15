
from audioop import add
import numpy as np
import math
import re
import random
import extract
from datapoint import DataPoint
import pydoc
from torch import optim
import torch
from torch import nn 


class ConvModel(nn.Module):
        def __init__(self,input_size,output_size,channel_count=3):
            print(input_size,output_size)
            super(ConvModel, self).__init__()
            kernel_size=9
            i_n=1
            o_n=1
            lin=100
            out_n=input_size-2*(kernel_size-1)
            self.first=nn.Sequential(
                nn.Conv1d(3,3,kernel_size),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1)
            )
            self.combine=nn.Sequential(
                nn.Linear(channel_count,output_size,True),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1),
            )
            self.fin_layer=nn.Sequential(
                nn.Conv1d(output_size,output_size,kernel_size),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1),
                nn.Linear(out_n,1,True),
                nn.Sigmoid(),
                
            )
            self.last=nn.Sequential(
                nn.Linear(output_size,output_size,True),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1),
                nn.Linear(output_size,output_size,True),
                nn.Sigmoid(),
            )
            print(i_n,o_n)
        def forward(self,x):
            v=x
            v=self.first(v)
            #v=self.sec0(v[:,:])
            #v_0=v[:,0:1]
            #v_1=v[:,1:2]
            #v_2=v[:,2:3]
            #v=torch.cat([v_2, v_1, v_0],1)
            #v=torch.stack([v_2, v_1, v_0],2)
            v=torch.swapaxes(v,1,2)
            v=self.combine(v)
            v=torch.swapaxes(v,1,2)
            #v=torch.stack(v,2)
            #print(v.shape)
            v=self.fin_layer(v)
            v=torch.swapaxes(v,1,2)
            v=self.last(v)
            v=torch.swapaxes(v,1,2)
            #v=(self.fin_layer(v)+1)/2
            return v
    
TEST_DATA_RATIO=0.75
#return x_set,y_set
def raw_to_cnnSet(data):
    x_set=np.array([[[e for e in l] for l in s[1]] for s in data],dtype=np.float32)
    y_set=np.array([[s[0]] for s in data],dtype=np.float32)
    x_set=torch.from_numpy(x_set)
    y_set=torch.from_numpy(y_set)
    x_set=torch.swapaxes(x_set,1,2)
    y_set=torch.swapaxes(y_set,1,2)
    return x_set,y_set
    
    
def learn(data:list):#list of pair out_vec,x_vec
    global model
    torch.set_num_threads(10)
    data_cp=data.copy()
    for i in range(len(data_cp)):
        s=data_cp[i]
        s.append(i)
    random.shuffle(data_cp)
    train_size=int(TEST_DATA_RATIO*len(data_cp))
    train_data=data_cp[:train_size]
    assess_data=data_cp[train_size:]
    
    input_n=len(train_data[0][1])
    output_n=len(train_data[0][0])
    #lin=3
    #Lout=1=> 3+2*padding-(kernel_size-1)-1=0
    print(train_size)
    x_train,y_train=raw_to_cnnSet(train_data)
    model=ConvModel(input_size=input_n,output_size=output_n)
    print(x_train.shape)
    print(y_train.shape)
    criterion=nn.MSELoss()
    lr=0.1
    optimizer=optim.SGD(model.parameters(),lr=lr,momentum=0.7)
    exit_times=0
    last_loss=None
    for j in range(30000):
        try:
            input=x_train
            label=y_train
            optimizer.zero_grad()
            outputs=model(input)
            
            loss = criterion(outputs, label)
            loss.backward()
            optimizer.step()
            print("step[",j,"lr=",lr,"]=>",loss.item())
            if last_loss!=None and j> 20:
                if abs(loss.item()-last_loss)<0.0000001 or loss.item()<0.001:
                    break
            last_loss=loss.item()
        except KeyboardInterrupt:
            print("exit")
            
            if exit_times<3:
                lr=lr*0.1
                optimizer=optim.SGD(model.parameters(),lr,momentum=0.1)
                exit_times+=1
            else:
                break
            
    x_assess,y_assess= raw_to_cnnSet(assess_data)
    outputs=model(x_assess)
    print(outputs.shape)
    outputs_discr=torch.from_numpy(np.array([[[1. if e==max(y) else 0. for e in c] for c in y] for y in outputs],dtype=np.float32))
    count=0
    def compare_res(x,y,n):
        for i in range(n):
            if x[i]!=y[i]:
                return False
        return True
    for i in range(y_assess.shape[0]):
        if compare_res(y_assess[i,:,0],outputs_discr[i,:,0],outputs_discr.shape[1]):
            count+=1
        else:
            print("n:",assess_data[i][-1],end=" ")
            print("expected:",y_assess[i].tolist(),end=' => ')
            print("got:",outputs[i].tolist() ,end = ":")
            print()
    print("RES : ",count,"/",y_assess.shape[0] )