import re
import math

class TlbEntry:
    regexp=re.compile("^(\d+): .+\.mmu\.(.+): Lookup (0x[\d|a-f]+).+ -> hit .+secure (1|0) ppn (0x[\d|a-f]+) size: (0x[\d|a-f]+).+ ap:(\d) xn:(0|1) pxn:(0|1) ns:(0|1) .+asid: (\d+)")
    def is_entry(line):
        return bool(TlbEntry.regexp.match(line))

    def __init__(self,date,source,virt_pref,phys_pref,
                  secure, size, ap, xn,pxn,asid):
                self.date = date
                self.source = source
                self.phys_pref = phys_pref
                self.virt_pref = virt_pref
                self.size = size
                self.ap = ap
                self.xn = xn
                self.pxn = pxn
                self.asid = asid
                self.secure= secure
    def __init__(self,logline):
        m=TlbEntry.regexp.match(logline)
        g=m.groups()
        self.date=int(g[0])
        self.source=g[1]
        self.phys_pref=int(g[4],16)
        self.secure=bool(g[3])
        self.size=int(g[5],16)
        self.virt_pref=int(g[2],16)>>int(math.log2(self.size+1))
        self.ap=int(g[6])
        self.xn=bool(g[7])
        self.pxn=bool(g[8])
        self.asid=int(g[10])
    def hash_src(self):
        return f"{self.phys_pref};{self.virt_pref};{self.xn};{self.ap};{self.pxn};{self.asid};{self.secure};{self.size}"
    def __str__(self):
        return f"date={self.date} source={self.source} phys={hex(self.phys_pref)} virt={hex(self.virt_pref)} xn={self.xn} ap={self.ap} pxn={self.pxn} asid={self.asid} sec={self.secure} size={self.size}"
    def __repr__(self):
        return str(self)+'\n'
    def __eq__(self,other):
        return (self.phys_pref == other.phys_pref and
               self.virt_pref == other.virt_pref and
               self.asid==other.asid and
               self.size==other.size and
               self.xn == other.xn and
               self.pxn == other.pxn and
               self.secure==other.secure and
               self.ap == other.ap)
    def __hash__(self):
        return self.hash_src().__hash__()
    def __gt__(self,other):
        return self.date>other.date
    def __lt__(self,other):
        return self.date<other.date
    def __ge__(self,other):
        return self.date>=other.date
    def __le__(self,other):
        return self.date<=other.date
tlb_set=set()
a=0
with open("roi_head.log","r") as f:
    for line in f: 
        if(TlbEntry.is_entry(line)):
            tlb_set.add(TlbEntry(line))
print(tlb_set)