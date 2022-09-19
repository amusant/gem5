import json
from zipfile import ZipFile
import Extracters
from Extracters import ExtracterBase
from ExampleRunner import ExampleRunner
from AutoBuildingRun import * 
import os
import random
import numpy as np


        

class ML_Extracter(ExtracterBase):
    class SavedModel:
        def transferTo(self,obj):
            for a in self.__dict__:
                if self.__dict__[a]!=None:
                    try:
                        obj.__dict__[a]=self.__dict__[a]
                    except:
                        pass
        def transferFrom(self,obj):
            for a in self.__dict__:
                try:
                    if obj.__dict__[a]!=None:
                        self.__dict__[a]=obj.__dict__[a]
                except:
                    if obj[a]!=None:
                        self.__dict__[a]=obj[a]

        def saveTo(self, filename):
            def default(obj):
                try:
                    return obj.__dict__
                except:
                    if type(np.array([]))==type(obj):
                        return obj.tolist()
                    else:
                        return obj.__repr__
            save_data=json.dumps(self, default=default, sort_keys=True, indent=4)
            with ZipFile(filename,"w") as file:
                file.writestr("save",save_data)

        def loadFrom(self, filename):
            with ZipFile(filename,) as file:
                self.transferFrom(json.loads(file.read("save").decode("utf-8")))

    def __init__(self,learning_file,*args, **kwargs):
        self.learning_file = learning_file
        self.run_results=None
        self.pw_set=None
        self.ready=False
        super(ML_Extracter, self).__init__(*args,**kwargs)

    def load_extracter(self):
        print("loading from file")
        save=self.SavedState()
        save.loadFrom(self.learning_file)
        save.transferTo(self)
        print("extracter loaded from ",self.learning_file)

    def save_extracter(self):
        save=self.SavedState()
        save.transferFrom(self)
        save.saveTo(self.learning_file)
        print("extracter saved to ",self.learning_file)
        

    def dir_run_pw(self,pw):
        return "runs/lex_p"+hex(pw)+"/"
    def isReady(self):
        return self.ready
    def getModelFilename(self):
        return self.learning_file+".mdl"
    def prepare_build(self):
        self.tmp_build_dir="runs/tmp_ml_build/"
        self.tmp_build=AutoBuildingRun(self.tmp_build_dir)
        self.tmp_build.prepare()
    
    def clean_build(self):
        if hasattr(self, "tmp_build"):
            self.tmp_build.remove_dir()
            self.tmp_build=None

    def run_instantiate(self,*args, **kwargs):
        r=ExampleRunner(*args, **kwargs)
        r.original_bin=self.tmp_build.bin
        r.cpu=self.cpu
        return r
    def generate_dataset(self,count):
        self.pw_set=[random.randint(0,0xffffffff) for i in range(count)]
        self.prepare_build()
        runs=[self.run_instantiate(self.dir_run_pw(pw)) for pw in self.pw_set]
        self.run_results=[]
        i=0
        THREAD_COUNT=10
        for j in range(0,len(runs),THREAD_COUNT):
            upper_bound=min(j+THREAD_COUNT,len(runs))
            print("batch [",j,":",upper_bound,"/",len(runs),"]")
            for r in runs[j: upper_bound]:
                r.pw=self.pw_set[i]
                r.prepare(dont_build=True,use_symlinks=True)
                r.parallel()
                i+=1
            for r in runs[j:j+THREAD_COUNT]:
                r.isFinished()
                if(type(r.run_data)!=type(None)):
                    if len(self.run_results)==0 or len(r.run_data[0])==len(self.run_results[-1][0]):
                        self.run_results.append(r.run_data)
                    else:
                        exit(1)
                else:
                        exit(1)
                
                r.remove_dir()
        self.clean_build()
    
    def prepare(self):
        try:
            if(self.isExtracterLoaded()):
                self.load_extracter()
        except:
            print("error")
            return
        if(self.isModelReady()):
            self.load_model()
        else:
            self.learn_model()
            self.save_model()
        self.ready=True
    #virtual methods
    def isExtracterLoaded(self):#defaut version ()
        return self.run_results==None
    #abstract methods
    def load_model(self):
        raise NotImplementedError("load_model is an abstract method")
    def save_model(self):
        raise NotImplementedError("save_model is an abstract method")
    def isModelReady(self):
        raise NotImplementedError("isModelReady is an abstract")
    def assessment(self):
        raise NotImplementedError("assessment is an abstract method")
    def learn_model(self):
        raise NotImplementedError("learn_model is an abstract method")

    