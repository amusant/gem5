import Extracters
from ExampleRunner import ExampleRunner
from MLbased_Extracter import ML_Extracter
import os
import random
import numpy as np
from hmmlearn import hmm

class HMM_Extracter(ML_Extracter):
    class SavedState(ML_Extracter.SavedModel):
        def __init__(self):
            self.run_results=None
            self.pw_set=None

    def __init__(self,*args, **kwargs):
        self.weights=None
        super(HMM_Extracter, self).__init__(*args,**kwargs)
    
    def learn_model(self):
        i_n=len(self.run_results[0])
        self.run_results=np.array(self.run_results,dtype=np.float32)
        #lin=3
        #Lout=1=> 3+2*padding-(kernel_size-1)-1=0
        tst_size=int(len(self.run_results)*0.1)
        print(tst_size)
        x_train_set=self.run_results[tst_size:]
        y_train_set=np.array([[Extracters.decompress_passw(pw,32)] for pw in self.pw_set[tst_size:]],dtype=np.float32)
        
        x_train=np.array([[a for a in r[0:3]]for r in x_train_set],dtype=np.float32)
        self.model=hmm.GaussianHMM(32,"full",n_iter=100)
        lengths=[len(x) for x in x_train]
        self.model.fit(np.concatenate([x for x in x_train]),lengths) 
       
        self.assessment()
    def assessment(self):
        self.run_results=np.array(self.run_results,dtype=np.float32)
        tst_size=int(len(self.run_results)*0.10)
        x_test_set=np.array([[a for a in r[0:3]] for r in self.run_results[0:tst_size]],dtype=np.float32)
        y_test_set=np.array([[Extracters.decompress_passw(pw,32)] for pw in self.pw_set[0:tst_size]],dtype=np.float32)
        print("example:")
        print("ref",[int(x) for x in y_test_set[0][0]])
        #ex_out=self.model(torch.stack([x_train[0]]))
        ex_out=self.model.predict(x_test_set[0])
        print("calcul ",ex_out)
        print("calcul ",[1 if x>0.5 else 0 for x in ex_out[0][0]])
        
        """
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
        """

    
    def load_model(self):
        pass

    def save_model(self):
        pass
        #torch.save(self.model, self.getModelFilename())
    def isModelReady(self):
        return False
    def isExtracterLoaded(self):
        return self.run_results==None

if __name__ == "__main__":
    #test procedure
    e=HMM_Extracter("res/cnn_exmaple2.save",pw=None,cpu=2,args=None)
    e.prepare()
    if(not e.isReady()):
        e.generate_dataset(5000)
        e.save_extracter()
        e.prepare()