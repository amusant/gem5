import re
from types import NoneType
import numpy as np
class AddrIter:
    def __init__(self,addr):
        self.addr=addr
        self.iter=1
    def incr(self,count=1):
        self.iter+=count
    def __eq__(self,other):
        return str(self.addr)==str(other)
    def __lt__(self,other):
        return self.iter<other.iter
    def __gt__(self,other):
        return self.iter>other.iter
    def __str__(self):
        return str(self.addr)
    def __int__(self):
        return self.iter
    def __add__(self,other):
        return int(self)+int(other)
    def __radd__(self,other):
        return int(self)+int(other)
    def __repr__(self):
        return f"{self.addr}:{self.iter}"

def compute_setlist(addr_list):
    set_list=[]
    for a in addr_list:
        set=a.set
        if not set in set_list:
            set_list.append(AddrIter(set))
            set_list[-1].iter=a.iter
            set_list[-1].set=set
        else:
            id=set_list.index(set)
            set_list[id].incr(a.iter)
    return set_list

class VictimScan:
    """
         addr_list
         set_list:list of set with a counter of hit
         set_list_filtered:list of set filtered
    """
    def get_contender(self,addr):
             return [a for a in self.addr_list if a.set==addr.set and str(a)!=str(addr)]
    def get_foreign_contender(self,addr):
             return [a for a in self.addr_list if a.set==addr.set and str(a)!=str(addr) and "0x6" not in a]
    def __init__(self,filename):
         file=open(filename,"r")
         self.addr_list=[]
         self.set_list=[]
         self.set_list_filtered=[]
         entry=0
         for l in file.readlines():
             m=re.search("^\tAddr: (0x[a-f|\d]*).+ set: (0x[a-f|\d]*)",l)
             if m:
                 i=m.group(1)#addr
                 s=m.group(2)#set
                 if not i in self.addr_list:
                     self.addr_list.append(AddrIter(i))
                     self.addr_list[-1].set=m.group(2)
                 else:
                     ind=self.addr_list.index(i)
                     self.addr_list[ind].incr()
                 #set lists
                 if not s in self.set_list:
                     self.set_list.append(AddrIter(s))
                     self.set_list[-1].entry=entry
                 else:
                     ind=self.set_list.index(s)
                     if self.set_list[ind].entry!=entry:
                         self.set_list[ind].incr()
                     self.set_list[ind].entry=entry
                 if "0x6" in i:
                     if not s in self.set_list_filtered:
                         self.set_list_filtered.append(AddrIter(s))
                         self.set_list_filtered[-1].entry=entry
                     else:
                         ind=self.set_list_filtered.index(s)
                         if self.set_list_filtered[ind].entry!=entry:
                             self.set_list_filtered[ind].incr()
                         self.set_list_filtered[ind].entry=entry
             m=re.search("^dumpCacheRaw:0,l2",l)
             if m:
                 entry+=1
                 print("entry:",entry)
             
         self.entry_count=entry
         self.set_list.sort(reverse=True)
         self.addr_list.sort(reverse=True)
         self.addr_list_filtered=[a for a in self.addr_list if "0x6" in a.addr]
         self.set_list_filtered.sort(reverse=True)
         
    def generate_vectors(self):
        vectors=[]
        with open(filename,"r") as f:
            vec=[0]*1024#1024 sets
            for l in f.readlines():
                m=re.search("^dumpCacheRaw:",l)
                if m:
                    if type(vec)!=NoneType:
                        vectors.append(vec)
                    vec=[0]*1024
                m=re.search("^no valid tags",l)
                if m:
                    vec=None
                m=re.search("^\tAddr: (0x[a-f|\d]*).+ set: (0x[a-f|\d]*)",l)
                if m:
                    addr=int(m.group(1),16)
                    cset=m.groupe(2)
                    vec[cset]=1
        return vectors

def compute_scan(filename):      
    return VictimScan(filename)

SCAN_FOLDER="m5out/victim-scan/"

wnd_entry=compute_scan(SCAN_FOLDER+"wnd_entry")
wnd_exit=compute_scan(SCAN_FOLDER+"wnd_exit")
montmul=compute_scan(SCAN_FOLDER+"montmul")
none=compute_scan(SCAN_FOLDER+"none")


def compete_scans(contender,target,i):
    if not target.set_list_filtered[i] in contender.set_list:
        return 0
    return (contender.set_list[contender.set_list.index(target.set_list_filtered[i])].iter/target.set_list_filtered[i].iter)*target.set_list_filtered[0].iter
def test(scan_1,scan_2,i1,i2):
    return compete_scans(scan_1,scan_2,i2)

def test3(scan_1,scan_2,scan_3,i1,i2,i3,none):
    return (compete_scans(scan_1,scan_2,i2)+compete_scans(scan_2,scan_1,i1)+
            compete_scans(scan_3,scan_2,i2)+compete_scans(scan_1,scan_3,i3)+
            compete_scans(scan_3,scan_1,i1)+compete_scans(scan_2,scan_3,i3)+
            compete_scans(none,scan_1,i1)+compete_scans(none,scan_3,i3)+
            compete_scans(none,scan_2,i2)
    )   

n=30
def optim_result():
    a=sum(sum([[[(i1,i2,i3,test3(montmul,wnd_exit,wnd_entry,i1,i2,i3,none)) for i1 in range(n)] for i2 in range(n)] for i3 in range(n)],[]),[])
    min_a=a[[c[-1] for c in a].index(min([c[-1] for c in a]))]
    set_mm=montmul.set_list[min_a[0]]
    set_we=wnd_exit.set_list[min_a[1]]
    set_ws=wnd_entry.set_list[min_a[2]]
    addr_mm=[addr for addr in montmul.addr_list if addr.set==set_mm]
    addr_we=[addr for addr in wnd_exit.addr_list if addr.set==set_we]
    addr_ws=[addr for addr in wnd_entry.addr_list if addr.set==set_ws]
    fp_set_mm=none.set_list[none.set_list.index(set_mm)] if set_mm in none.set_list else 0
    fp_set_we=none.set_list[none.set_list.index(set_we)] if set_we in none.set_list else 0
    fp_set_ws=none.set_list[none.set_list.index(set_ws)] if set_ws in none.set_list else 0
    fp_addr_mm=[addr for addr in none.addr_list if addr.set==set_mm]
    fp_addr_we=[addr for addr in none.addr_list if addr.set==set_we]
    fp_addr_ws=[addr for addr in none.addr_list if addr.set==set_ws]
    print("score :",min_a)
    print("Top address:",montmul.addr_list[0].__repr__(),wnd_exit.addr_list[0].__repr__(),wnd_entry.addr_list[0].__repr__())
    print("Top set:",montmul.set_list[0].__repr__(),wnd_exit.set_list[0].__repr__(),wnd_entry.set_list[0].__repr__())
    print("best_choices:")
    print("mont_mul:",set_mm.__repr__(),addr_mm)
    print("wnd_exit:",set_we.__repr__(),addr_we)
    print("wnd_start:",set_ws.__repr__(),addr_ws)
    print("false positives:")
    print("mont_mul:",fp_set_mm.__repr__(),fp_addr_mm)
    print("wnd_exit:",fp_set_we.__repr__(),fp_addr_we)
    print("wnd_start:",fp_set_ws.__repr__(),fp_addr_ws)


#a=sum(sum([[[(i1,i2,i3,test3(montmul,wnd_exit,wnd_entry,i1,i2,i3)) for i1 in range(n)] for i2 in range(n)] for i3 in range(n)],[]),[])
#on cherche une set dans chaque set list filtered telle que:
#ligne.iter soit maximum
#ensuite que set équivalent depuis les autres