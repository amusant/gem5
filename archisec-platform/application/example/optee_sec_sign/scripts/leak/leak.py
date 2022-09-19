
import re
class AddrIter:
    def __init__(self,addr):
        self.addr=addr
        self.iter=1
    def __eq__(self,other):
        return str(self.addr)==str(other)
    def __lt__(self,other):
        return self.iter<other.iter
    def __gt__(self,other):
        return self.iter>other.iter
    def __str__(self):
        return str(self.addr)
    def __repr__(self):
        return f"{self.addr}:{self.iter}"

f=open("gdb_leak.log")

r=re.compile("F>Addr: (.+),")

addr_list=[]

for l in f.readlines():
    m=r.search(l)
    if m:
        ad=m.group(1) 
        if ad in addr_list:
            i=addr_list.index(ad)
            addr_list[i].iter+=1
        else:
            addr_list.append(AddrIter(ad))



    