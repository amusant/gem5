import numpy as np
import math
import re
class DataPoint:
    regex=re.compile("^\[(\d+)\]([\da-f]+):\[(\d+),(\d+)\]>m=(\d+),av=(\d+),sec=(\d+);")
    addr=""
    i=0
    t=0
    ma=0
    av=0
    sec=0
    def __init__(self,average=None,match=None,addr=None,i=None,t=None,ma=None,av=None,sec=None):
        self.special=False
        if match is not None:
            self.addr=match.group(2)
            self.i=int(match.group(1))
            self.t=int(match.group(3))
            self.ma=int(match.group(5))
            self.av=int(match.group(6))
            self.sec=int(match.group(7))
        elif average is not None:
            self.i=average[0].i
            self.addr=average[0].addr
            self.t=sum([p.t for p in average])/len(average)
            self.ma=sum([p.ma for p in average])/len(average)
            self.av=sum([p.av for p in average])/len(average)
            self.sec=sum([p.sec for p in average])/len(average)
            py_set=[p.y for p in average if hasattr(p, 'y')]
            if len(py_set)!=0:
                self.y=sum(py_set)/len(py_set)
        else:
            self.addr=addr
            self.i=i if i is not None else -1
            self.t=t
            self.ma=ma
            self.av=av
            self.sec=sec

    def copy(self):
            p=DataPoint(
                    addr=self.addr,
                    i=self.i,
                    t=self.t,
                    ma=self.ma,
                    av=self.av,
                    sec=self.sec
            )
            if hasattr(self,"y"):
                    p.y=self.y
            return p
    def IS_ADDR(a):
            try:
                a=int(a,16)
                return True
            except:
                return False
    def isAddr(self):
            return DataPoint.IS_ADDR(self.addr)
    def isLabel(self):
            return not DataPoint.isAddr(self)
    #Special is used to ignore label that only contains info about progress of the algorithm
    def setSpecial(self,val=True):
            self.special=val
    def isSpecial(self):
            return self.special
    def __getattr__(self,name):
            if name=='x':
                return self.t
            elif name=='name':
                return self.addr
            else:
                raise AttributeError("DataPoint don't have " + name + " attribute")
    
    
    COMPARISON_MEMBER='t'
    def comparee(self):
        return getattr(self,DataPoint.COMPARISON_MEMBER)
    def __lt__(self, other):
            return self.comparee()<other.comparee()
    def __gt__(self, other):
            return self.comparee()>other.comparee()
    def __eq__(self, other):
            return False
    def __le__(self, other):
            return False
    def __ge__(self, other):
            return False
    def __ne__(self, other):
            return True