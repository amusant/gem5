import re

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

def compute_scan(filename):
    class VictimScan:
        def get_contender(self,addr):
                return [a for a in self.addr_list if a.set==addr.set and str(a)!=str(addr)]
        def get_foreign_contender(self,addr):
                return [a for a in self.addr_list if a.set==addr.set and str(a)!=str(addr) and "0x6" not in a]
        def __init__(self,filename):
            file=open(filename,"r")
            self.addr_list=[]
            for l in file.readlines():
                m=re.search("^\tAddr: (0x[a-f|\d]*).+ set: (0x[a-f|\d]*)",l)
                if m:
                    i=m.group(1)
                    if not i in self.addr_list:
                        self.addr_list.append(AddrIter(i))
                        self.addr_list[-1].set=m.group(2)
                    else:
                        ind=self.addr_list.index(i)
                        self.addr_list[ind].incr()
            
            self.set_list=compute_setlist(self.addr_list)
            self.set_list.sort(reverse=True)
            self.addr_list.sort(reverse=True)
            self.addr_list_filtered=[a for a in self.addr_list if "0x6" in a.addr]

            self.set_list_filtered=compute_setlist(self.addr_list_filtered)
            self.set_list_filtered.sort(reverse=True)
    return VictimScan(filename)

SCAN_FOLDER="m5out/leak-fix/"

wnd_entry=compute_scan(SCAN_FOLDER+"wnd_entry")
wnd_exit=compute_scan(SCAN_FOLDER+"wnd_exit")
montmul=compute_scan(SCAN_FOLDER+"montmul")
