
import numpy as np
import matplotlib.pyplot as plt
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker

import re
import matplotlib
import os
import shutil
import random
import subprocess
import threading
from telnetlib import Telnet

from ExampleRunner import ExampleRunner

def decompress_passw(passw,n):
    pw=[]
    for i in range(n):
        pw.append((passw>>i)&1)
    return pw

class ExtracterBase:
    DEFAUTL_PASSW=0xff00f0ca
    def password(self):
        return self.pw
    def __init__(self,pw,cpu,args):
        if(pw!=None):
            self.pw=pw
        else:
            self.pw=self.DEFAUTL_PASSW
        self.genuine_pw=decompress_passw(self.pw,32)
        self.rebuilt_pw=None
        self.cpu=cpu
        self.one=None
        self.zero=None
        self.common=None
        self.log_zero=None
        self.log_one=None
        self.args=args
        if(self.args!=None):
            self.average_trace_count=args.average_trace_count
        else:
            self.average_trace_count=1
    def prepare(self):
        pass
    def isReady(self):
        return True
    def extract(self):
        print("method for extracting password not implemented")
        print("the method should return true if there is a success")
    def isSuccessful(self):
        print("this method should return if the paswword was successfully extracted")
        return False

    def process_one(self,x):
        x=-np.log(x)
        dyn= max(0.0001,abs(max(x)-min(x)))
        th=dyn*0.4+min(x)
        tr=[a -th if a>th else 0 for a in x]
        return tr
    def process(self):

        if self.one!=None and self.zero!=None and self.common!=None:
            self.one=sum(self.one)/len(self.one)
            self.zero=sum(self.zero)/len(self.zero)
            self.common=sum(self.common)/len(self.common)

            self.log_one=-np.log(self.one)
            self.log_zero=-np.log(self.zero)
            self.one_dyn= max(0.0001,abs(max(self.log_one)-min(self.log_one)))
            self.zero_dyn= max(0.0001,abs(max(self.log_zero)-min( self.log_zero)))
            self.th_one=self.one_dyn*0.4+min(self.log_one)
            self.th_zero=self.zero_dyn*0.4+min(self.log_zero)

            self.one_tr=[a -self.th_one if a>self.th_one else 0 for a in self.log_one]
            self.zero_tr=[a -self.th_zero if a>self.th_zero else 0 for a in self.log_zero]

    def draw(self):
        pw_str=hex(self.password())
        file_str=pw_str+"_"+str(self.cpu)
        bit_form="{0:#032b}".format(self.password())[::-1]

        fig0,ax=plt.subplots(3,1)
        ax[0].plot(self.one,'r.')
        ax[0].legend(["ones"])
        ax[0].set_xlabel("time")
        ax[0].set_ylabel("cache timings")

        ax[1].plot(self.zero,"b.")
        ax[1].legend(["zeros"])
        ax[1].set_xlabel("time")
        ax[1].set_ylabel("cache timings")

        ax[2].plot(self.common,"g.")
        ax[2].legend(["common"])
        ax[2].set_xlabel("time")
        ax[2].set_ylabel("cache timings")
        fig0.suptitle(pw_str+" "+str(self.cpu)+' raw_data\n'+bit_form)

        fig0.savefig("res/traces/"+file_str+"_raw_data.png")
        fig0.savefig("res/traces/last_raw_data.png")
        plt.close(fig0)

    
        fig1,ax=plt.subplots(3,1)
        ax[0].plot(self.log_one,'r.')
        ax[0].legend(["ones"])
        ax[0].set_xlabel("sample")
        ax[0].set_ylabel("log(cache timings)")
        ax[1].plot(self.log_zero,"b.")
        ax[1].legend(["zeros"])
        ax[1].set_xlabel("sample")
        ax[1].set_ylabel("log(cache timings)")
        ax[2].plot(-np.log(self.common),"g.")
        ax[2].legend(["common"])
        ax[2].set_xlabel("sample")
        ax[2].set_ylabel("log(cache timings)")
        fig1.suptitle(pw_str+" "+str(self.cpu)+' log\n'+bit_form)

        fig1.savefig("res/traces/"+file_str+'_log.png')
        fig1.savefig("res/traces/last_log.png")
        plt.close(fig1)

        #plt.figure()
        #fig2,ax=plt.subplots(3,1)
        #ax[0].plot(np.log(one[0:25])<9.8,'r')
        #ax[0].legend(["ones"])
        #ax[1].plot(np.log(zero[0:25])<9.8)
        #ax[1].legend(["zeros"])
        #ax[2].plot(np.arange(0,50/2,1/2),np.log(common[0:50])<10.5,"g")
        #plt.show()


        fig2,ax=plt.subplots(2,1)
        ax[0].plot(self.one_tr,'r')
        ax[0].legend(["ones"])
        ax[0].set_xlabel("time")
        ax[1].plot(self.zero_tr,"b")
        ax[1].legend(["zeros"])
        ax[1].set_xlabel("time")
        fig2.suptitle(pw_str+" "+str(self.cpu)+' tr\n'+bit_form)

        fig2.savefig("res/traces/"+file_str+"_tr.png")
        fig2.savefig("res/traces/last_tr.png")
        plt.close(fig2)
    def run(self):
        return self.run_example()
    def run_example(self):
        if self.isReady():
            self.example_runner=[ExampleRunner("runs/p"+hex(self.password())+"_a"+str(i)) 
                                    for i in range(self.average_trace_count)]
            self.one=[]
            self.zero=[]
            self.common=[]
            for er in self.example_runner:
                if(self.args!=None):
                    er.L2Size=self.args.l2_size
                    er.L2Assoc=self.args.l2_assoc
                er.cpu=self.cpu
                er.pw=self.password()
                er.parallel()
            for er in self.example_runner:
                er.wait_for_thread()
                self.zero.append(er.run_data[0])
                self.one.append(er.run_data[1])
                self.common.append(er.run_data[2])
            self.process()#method
            self.draw()
            self.extract()
            return self.isSuccessful()
        else:
            return False

    def __call__(self):
        return self.run_example()
    def parallel(self):
        self.prepare()
        self.dedicated_thread=threading.Thread(target=self)
        self.dedicated_thread.start()
    def wait_for_thread(self):
        if self.dedicated_thread!=None:
            self.dedicated_thread.join()
            self.dedicated_thread=None
    def report(self):
        print("basic report")
    
    


