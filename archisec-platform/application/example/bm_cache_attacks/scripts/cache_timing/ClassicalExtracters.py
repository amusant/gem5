# -*- coding: utf-8 -*-
"""
Created on Fri Jun 19 15:15:07 2020

@author: Qlala
"""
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
from telnetlib import Telnet

import argparse
from Extracters import *
from drawing_saving import *

class ClassicalExtracter(ExtracterBase):
    PEAK_TH=1#max number of following-high that will register as peak
    LAND_TH=1#number of low to register a land
    PRE_PEAK=False
    ZERO_V=0
    def __init__(self,*args, **kwargs):
        self.extraction_sucess=None
        super(ClassicalExtracter, self).__init__(*args,**kwargs)
    def to_land_peak(self,t):
        land_counter=self.LAND_TH
        peak_counter=0
        out=[]
        if(t[0]>t[1]):
            if(self.PRE_PEAK):
                out.append("P")
            land_counter=0
            peak_counter+=1
        else:
            land_counter+1
            peak_counter=0
        for i in range(1,len(t)-2):
            if(t[i-1]<t[i] and t[i]>=t[i+1]):#peak
                out.append("P")
                land_counter=0
                peak_counter+=1
            elif t[i]!=0 and land_counter<self.LAND_TH and peak_counter>0:#plateau
                if peak_counter<self.PEAK_TH:
                    out.append("P")
                land_counter=0
                peak_counter+=1
            elif t[i-1]==0 and t[i-1]<t[i] and not(t[i+1]>=t[i+2])  and peak_counter==0:
                out.append("P")
                land_counter=0
                peak_counter+=1
            else:
                if peak_counter==0 and t[i]!=self.ZERO_V:
                    out.append("P")
                peak_counter=0
                if land_counter>=self.LAND_TH:
                    if len(out)==0:
                        out.append("L")
                    elif out[-1] !="L":  
                        out.append("L")

                else:
                    land_counter+=1
        return out
    def extract(self):
        self.z_tab=self.to_land_peak(self.zero_tr)
        self.o_tab=self.to_land_peak(self.one_tr)
        z,o=0,0
        self.rebuilt_passw=[]
        while(z<len(self.z_tab) or o<len(self.o_tab)):
            i=0
            while(o<len(self.o_tab) and self.o_tab[o]!="L"):
                self.rebuilt_passw.append(1)
                i+=1
                o+=1
                if(o>=len(self.o_tab) or (self.o_tab[o]=="L" and z<len(self.z_tab) and self.z_tab[z]=="L")):
                    z+=1
            if i>0:
                print(str(i)+"Po", end=', ')
                #print("L@o["+str(o)+"]", end=', ')
            i=0
            while(z<len(self.z_tab)and self.z_tab[z]!="L"):
                self.rebuilt_passw.append(0)
                i+=1
                z+=1
                if(z>= len(self.z_tab) or( self.z_tab[z]=="L" and o<len(self.o_tab) and self.o_tab[o]=="L")):
                    o+=1
            if i>0:
                print(str(i)+"Pz", end=', ')
                #print("L@z["+str(o)+"]", end=', ')
            if((z>=len(self.z_tab) or self.z_tab[z]=="L") and ( o>=len(self.o_tab)or self.o_tab[o]=="L")):
                z+=1
                o+=1
        if len(self.rebuilt_passw)<32:
            self.rebuilt_passw=[self.rebuilt_passw[0]]*(32-len(self.rebuilt_passw)) +self.rebuilt_passw
        print("")
        self.extraction_success=(self.rebuilt_passw==self.genuine_pw)
        return self.extraction_success
    def isSuccessful(self):
        return self.extraction_success
    def report(self):
        print("ones dyn=",self.one_dyn)
        print("zero_dyn=",self.zero_dyn)
        print("ones="+str(self.to_land_peak(self.z_tab)))
        print("zeros="+str(self.to_land_peak(self.o_tab)))
        print("rebuilt pasword:")
        print(self.rebuilt_passw)
        print("genuine pasword(python):")
        print(self.genuine_pw)
        if(self.isSuccessful()):
            print("PASS")
        else:
            print("FAIL")

def count_peak(c):
    count=0
    for i in range(0,len(c)-1):
        if(c[i]=="P" and c[i+1]=="L"):
            count += 1
    return count
def decompress_passw(passw,n):
    pw=[]
    for i in range(n):
        pw.append((passw>>i)&1)
    return pw


def demo_flash_reload(args,cpu=2,test_pw=random.randint(0,0xffffffff),extractor_type=ClassicalExtracter):
    print("cmp_password="+str(test_pw))
    e=extractor_type(test_pw,cpu,args)
    e()
    return e.isSuccessful()



def demo_flash_reload_n(args,cpu=2,pws=None,extractor_type=ClassicalExtracter):
    if pws==None:
        pws=[random.randint(0,0xffffffff) for a in range(args.N)]
    success=0
    e=[]
    for i in range(0,len(pws)):
        test_pw=pws[i]
        e.append(extractor_type(test_pw,cpu,args))
        e.parallel()
    for i in range(0,len(pws)):
        print(e.report())
        e.wait_for_thread()
        if(e.isSuccessful()):
            print(i)
        else:
            success+=1
    return success/len(pws)