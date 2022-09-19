import json
from zipfile import ZipFile
from ExampleRunner import ExampleRunner
from AutoBuildingRun import AutoBuildingRun
import os
import random
import numpy as np
import shutil




class DatasetGenerator:
    THREAD_COUNT=30
    class SaveModel:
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
                    try:
                        if obj[a]!=None:
                            self.__dict__[a]=obj[a]
                    except:
                        pass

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
        def __init__(self):
            self.ready=False
            self.generating=False
            self.dataset_file=None
            self.complete=False
            self.data_count=0
            self.pw_set=None
            self.datagen_i=0
            self.run_results=None


    def __init__(self,dataset_file):
        self.dataset_file=dataset_file
        self.ready=False
        self.generating=False
        self.complete=False
        self.data_count=0
        self.pw_set=None
        if os.path.exists(self.dataset_file):
            self.loadFromFile()

    def loadFromFile(self):
        s=self.SaveModel()
        s.loadFrom(self.dataset_file)
        s.transferTo(self)
        print("dataset loaded from file :",self.dataset_file, "ready=",self.ready, "generating=",self.generating)
    def saveToFile(self):
        s=self.SaveModel()
        s.transferFrom(self)
        s.saveTo(self.dataset_file)
        print("Saved dataset to file :",self.dataset_file, "ready=",self.ready, "generating=",self.generating)
    def prepare(self,count):
        if not self.ready:
            self.data_count=count
            self.run_results=[None]*self.data_count
            if self.pw_set==None:
                self.set_PWset(None)
            self.generating=False
            self.ready=True
            self.complete=False
        elif self.complete and count!=self.data_count:
            if count>self.data_count:
                delta_count=count-self.data_count
                self.datagen_i=self.data_count
                self.run_results+=[None]*(delta_count)
                self.pw_set+=self.gen_pw(delta_count)
                self.data_count=count
                self.generating=True
                self.ready=True
                self.complete=False
            else:
                print("count is greater than already generated data! we don't throw away already generated data")
    def gen_pw(self,n):
        return [random.randint(0,0xffffffff) for i in range(n)]
    def set_PWset(self,pw_set):
        if pw_set==None:
            self.pw_set=self.gen_pw(self.data_count)
        else:
            if len(pw_set)==self.data_count:
                self.pw_set=pw_set
    def dir_run_pw(self,pw):
        return "runs/dset_p"+hex(pw)+"/"
    def isReady(self):
        return self.ready
    def prepare_build(self):
        self.tmp_build_dir="runs/tmp_ds_build/"
        self.tmp_build=AutoBuildingRun(self.tmp_build_dir)
        self.tmp_build.prepare()
    
    def clean_build(self):
        if hasattr(self, "tmp_build"):
            self.tmp_build.remove_dir()
            self.tmp_build=None

    def run_instantiate(self,pw,*args, **kwargs):
        if os.path.exists(self.dir_run_pw(pw)):
            shutil.rmtree(self.dir_run_pw(pw))
        r=ExampleRunner(self.dir_run_pw(pw),*args, **kwargs)
        r.original_bin=self.tmp_build.bin
        r.cpu=self.cpu
        r.pw=pw
        return r

    def generation_step(self,i,partial_count):#full count is in self.data_count
        low_bound=i
        upper_bound=min(i+partial_count,self.data_count)
        runs=[self.run_instantiate(pw) for pw in self.pw_set[low_bound:upper_bound]]
        print("batch [",low_bound,":",upper_bound,"/",self.data_count,"]")
        for j in range(len(runs)):
            r=runs[j]
            r.prepare(dont_build=True,use_symlinks=True)
            r.parallel()
        for j in range(len(runs)):
                r=runs[j]
                r.isFinished()
                self.run_results[i+j]=r.run_data
                r.remove_dir()
        return upper_bound


    def generate(self):
        if self.isReady() and not self.complete:
            self.prepare_build()
            if not self.generating:
                self.datagen_i=0
                self.generating=True
                self.saveToFile()
            try:
                while self.datagen_i<self.data_count:
                    self.datagen_i=self.generation_step(self.datagen_i,self.THREAD_COUNT)
                    self.saveToFile()
            except Exception as e:
                raise e
            finally:
                self.saveToFile()

            self.complete=True
            self.generating=False
            self.saveToFile()
            self.clean_build()
        else:
            print("Can't start generation : complete=",self.complete, "ready=",self.ready)
    def __del__(self):
        pass
        #self.saveToFile()

if __name__ == "__main__":
    #test procedure
    ds=DatasetGenerator("res/ds2.dataset")
    ds.cpu=2
    ds.prepare(18000)
    ds.generate()
