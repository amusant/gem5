import Extracters
from ExampleRunner import ExampleRunner
from MLbased_Extracter import ML_Extracter
import os
from torch import optim
import torch
from torch import nn 
import random
import numpy as np
import copy
class NN_Extracter(ML_Extracter):
    class SavedState(ML_Extracter.SavedModel):
        def __init__(self):
            self.run_results=None
            self.pw_set=None

    def __init__(self,*args, **kwargs):
        self.weights=None
        super(NN_Extracter, self).__init__(*args,**kwargs)
    test_data_ratio=0.6
    class ConvModel(nn.Module):
        def __init__(self,input_size=100):
            print(input_size)
            super(NN_Extracter.ConvModel, self).__init__()
            kernel_size=3
            i_n=3
            o_n=1
            lin=100
            out_n=input_size-5*(kernel_size-1)
            self.first=nn.Sequential(
                nn.Conv1d(i_n,i_n,kernel_size),
                torch.nn.InstanceNorm1d(i_n),
                nn.Conv1d(i_n,i_n,kernel_size),
                nn.ReLU(),
            )
            self.sec0=nn.Sequential(
                torch.nn.InstanceNorm1d(1),
                nn.Conv1d(1,1,kernel_size),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1),
                nn.Conv1d(1,1,kernel_size),
                nn.Sigmoid(),
                torch.nn.InstanceNorm1d(1),
                nn.Conv1d(1,1,kernel_size),
                nn.ReLU(),
            )
            self.sec1=copy.deepcopy(self.sec0)
            self.sec2=copy.deepcopy(self.sec0)
            
            self.fin_layer=nn.Sequential(
                torch.nn.InstanceNorm1d(out_n*3),
                nn.Linear(out_n*3,32,True),
                nn.Sigmoid(),
            )
            print(i_n,o_n)
        def forward(self,x):
            v=x
            v=self.first(v)
            #v=self.sec0(v[:,:])
            v_0=self.sec0(v[:,0:1])
            v_1=self.sec1(v[:,1:2])
            v_2=self.sec2(v[:,2:3])
            v=torch.cat([v_2, v_1, v_0],2)
            #v=torch.stack([v_2, v_1, v_0],2)
            #v=torch.stack([v],1)
            v=self.fin_layer(v)
            #v=(self.fin_layer(v)+1)/2
            return v
    def learn_model(self):
        i_n=len(self.run_results[0])
        print([[len(a) for a in self.run_results[i]] for i in range(len(self.run_results))])
        self.run_results=np.array(self.run_results,dtype=np.float32)
        #lin=3
        #Lout=1=> 3+2*padding-(kernel_size-1)-1=0
        tst_size=int(len(self.run_results)*self.test_data_ratio)
        print(tst_size)
        x_train_set=self.run_results[tst_size:]
        
        y_train_set=np.array([[Extracters.decompress_passw(pw,32)] for pw in self.pw_set[tst_size:]],dtype=np.float32)
        

        self.model=self.ConvModel(input_size=len(self.run_results[0,0]))
        x_train=np.array([[a for a in r[0:3]]for r in x_train_set],dtype=np.float32)
        x_train=torch.from_numpy(x_train)
        y_train=torch.from_numpy(y_train_set)

        print(x_train.shape)
        print(y_train.shape)
        criterion=nn.MSELoss()
        lr=0.1
        optimizer=optim.SGD(self.model.parameters(),lr=lr,momentum=0.7)
        exit_times=0
        last_loss=None
        for j in range(30000):
            try:
                input=x_train
                label=y_train
                optimizer.zero_grad()
                outputs=self.model(input)
                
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
                    optimizer=optim.SGD(self.model.parameters(),lr,momentum=0.1)
                    exit_times+=1
                else:
                    break

        self.assessment()
    def extract(self):
        data=np.array([[self.zero,self.one,self.common]],dtype=np.float32)
        self.rebuilt_passw=self.model(torch.from_numpy(data))
        self.rebuilt_passw=[1 if x>0.5 else 0 for x in self.rebuilt_passw[0][0]]
        self.extraction_success=(self.rebuilt_passw==self.genuine_pw)
        return self.extraction_success
    def report(self):
        print("rebuilt pasword:")
        print(self.rebuilt_passw)
        print("genuine pasword(python):")
        print(self.genuine_pw)
        if(self.isSuccessful()):
            print("PASS")
        else:
            print("FAIL")

    def isSuccessful(self):
        return self.extraction_success
    def train_assessment(self):
        self.run_results=np.array(self.run_results,dtype=np.float32)
        tst_size=int(len(self.run_results)*self.test_data_ratio)
        x_train_set=self.run_results[tst_size:]
        y_train_set=np.array([[Extracters.decompress_passw(pw,32)] for pw in self.pw_set[tst_size:]],dtype=np.float32)
        x_train_set=torch.from_numpy(x_train_set)
        y_train_set=torch.from_numpy(y_train_set)

        print("example:")
        #ex_out=self.model(torch.stack([x_train[0]]))
        ex_out=self.model(x_train_set[0:1])
        print(ex_out)
        print([1 if x>0.5 else 0 for x in ex_out[0][0]])
        print([int(x) for x in y_train_set[0][0]])
        success=0
        for i in range(len(x_train_set)):
            ex_out=self.model(x_train_set[i:i+1])
            rb_pw=[1 if x>0.5 else 0 for x in ex_out[0][0]]
            gn_pw=[int(x) for x in y_train_set[i][0]]
            if(rb_pw==gn_pw):
                success+=1
            else:
                pass

        print("train success rate :",success,"/",len(x_train_set),"=",success/len(y_train_set))
    def assessment(self):
        self.run_results=np.array(self.run_results,dtype=np.float32)
        tst_size=int(len(self.run_results)*self.test_data_ratio)
        x_test_set=np.array([[a for a in r[0:3]] for r in self.run_results[0:tst_size]],dtype=np.float32)
        y_test_set=np.array([[Extracters.decompress_passw(pw,32)] for pw in self.pw_set[0:tst_size]],dtype=np.float32)
        x_test_set=torch.from_numpy(x_test_set)
        y_test_set=torch.from_numpy(y_test_set)

        print("example:")
        #ex_out=self.model(torch.stack([x_train[0]]))
        ex_out=self.model(x_test_set[0:1])
        print(ex_out)
        print([1 if x>0.5 else 0 for x in ex_out[0][0]])
        print([int(x) for x in y_test_set[0][0]])
        success=0
        for i in range(len(x_test_set)):
            ex_out=self.model(x_test_set[i:i+1])
            rb_pw=[1 if x>0.5 else 0 for x in ex_out[0][0]]
            gn_pw=[int(x) for x in y_test_set[i][0]]
            if(rb_pw==gn_pw):
                success+=1
            else:
                pass

        print("success rate :",success,"/",len(x_test_set),"=",success/len(y_test_set))

    
    def load_model(self):
        self.model=self.ConvModel()
        self.model=torch.load(self.getModelFilename())
        self.model.eval()

    def save_model(self):
        torch.save(self.model, self.getModelFilename())
        #pass
    def isModelReady(self):
        return os.path.exists(self.getModelFilename())
    def isExtracterLoaded(self):
        return self.run_results==None
    
    
            

if __name__ == "__main__":
    #test procedure

    e=NN_Extracter("res/cnn_exmaple3.save",pw=None,cpu=2,args=None)
    e.prepare()
    if(not e.isReady()):
        e.generate_dataset(3000)
        e.save_extracter()
        e.prepare()
    e.train_assessment()
    