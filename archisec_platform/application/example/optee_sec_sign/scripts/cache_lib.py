import re
import math
import sys
import os
import time
import shutil
import numpy as np
import collections

class Datable():
	def __init__(self,date,el):
		self.date = date
		self.el = el
	def __gt__(self,other):
		return self.date>other.date
	def __lt__(self,other):
		return self.date<other.date
	def __ge__(self,other):
		return self.date>=other.date
	def __le__(self,other):
		return self.date<=other.date
class TlbEntry(Datable):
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
		
	def __init__(self,logline=None):
		if logline:
			m=TlbEntry.regexp.match(logline)
			g=m.groups()
			self.date=int(g[0])
			self.source=g[1]
			self.phys_pref=int(g[4],16)
			self.secure=g[3]=="1"
			self.size=int(g[5],16)
			self.virt_pref=int(g[2],16)>>int(math.log2(self.size+1))
			self.ap=int(g[6])
			self.xn=g[7]=="1"
			self.pxn=g[8]=="1"
			self.asid=int(g[10])
		else:
			self.date=0
			self.source="None"
			self.phys_pref=0
			self.secure=False
			self.size=0
			self.virt_pref=0
			self.ap=0
			self.xn=False
			self.pxn=False
			self.asid=0
	def pa(self):
		return self.phys_pref*(self.size+1)+self.virt_pref
	def block_pa(self):
		return self.phys_pref*(self.size+1)	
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
	def __mod__(self,other):
		return (self.ap==other.ap and self.xn==other.xn and self.pxn==other.pxn and
				self.secure==other.secure)
	def __invert__(self):
		return TlbEntry.TlbModel(self.ap,self.xn,self.pxn,self.secure)
	def match(self,addr):
		start=self.phys_pref*(self.size+1)
		end=start+self.size
		return addr<=end and addr>=start
	class TlbModel:
		def __init__(self,ap,xn,pxn,secure):
			self.ap = ap
			self.unpriv=ap%2
			self.xn = xn!=0 if type(xn)==int else xn
			self.secure = secure!=0 if type(secure)==int else secure
			self.pxn = pxn!=0 if type(pxn)==int else pxn
		def __invert__(self): 
			return TlbEntry.TlbModel(self.ap,self.xn,self.pxn,self.secure)
		def __eq__(self,other):
			return str(self)==str(other)
			#return (self.unpriv == other.unpriv and self.xn_sel() == other.xn_sel() 
			#and self.secure == other.secure)
		def xn_sel(self):
			if(self.unpriv==1):
				return self.xn
			else:
				return self.pxn
		def __str__(self):
			#return ("el0" if self.unpriv else "el1/2/3")+" "+(f"xn:{int(self.xn)}" if self.unpriv else f"pxn:{int(self.pxn)}") +f" s:{int(self.secure)}"
			return ("el0s" if self.unpriv else "el1/2/3s")+" "+(f"xn:{int(self.xn)}" if self.unpriv else f"pxn:{int(self.pxn)}") if self.secure else ("el0" if self.unpriv else "el1/2/3")
		def __repr__(self):
			return str(self)
		def __hash__(self):
			return f"{self.secure};".__hash__()
		def __bool__(self):
			return True
	
class CacheEntry(Datable):
	def is_entry(line):
		return bool(CacheEntry.regexp.match(line))
	regexp = re.compile("^(\d+):.+\.l2: (.+) state:.+ \| tag: (0x[\d|a-f]+) .+ valid: (0|1) \| set: (0x[\d|a-f]+) way: (0x[\d|a-f]+)")
	def __init__(self,date,tag,size,valid,sets,way):
		self.date=date
		self.size= size
		self.sets=sets
		self.tag=tag
		self.valid=valid
		self.way=way
		self.addr=(self.tag<<16)+(self.sets<<6)
		self.tlb=None
	def __init__(self,logline=None):
		if logline:
			m=CacheEntry.regexp.match(logline)
			g=m.groups()
			self.date=int(g[0])
			self.tag=int(g[2],16)
			self.size=64
			self.sets_count=1024
			self.valid=g[3]=='1' and "CleanEvict" not in g[1]
			self.sets=int(g[4],16)
			self.way=int(g[5],16)
			self.addr=(self.tag<<16)+(self.sets<<6)
			self.tlb=None
		else:	
			self.date=0
			self.tag=0
			self.size= 0
			self.sets_count=1024
			self.valid=False
			self.sets=0
			self.way=0
			self.addr=0
			self.tlb=None
	def capture_tlb(self,tlbE):
		if(not self.valid):
			self.tlb=None
			return True
		if(tlbE.match(self.addr)):
			self.tlb=~tlbE
			return True
		else:
			return False
	def pa(self):
		return self.tag*self.sets_count*self.size+self.sets*self.size
	def hit(self,pa):
		self_pa=self.pa()
		return pa<self_pa+self.size and pa>=self_pa
	def capture_tlbs(self,tlb_list):
		for x in tlb_list:
			if(self.capture_tlb(x)):
				break
	def __eq__(self,other):
		return self.sets== other.sets and self.way==other.way
	def __bool__(self):
		return True
	def hash_src(self):
		return f"{self.sets};{self.way}"
	def __hash__(self):
		return self.hash_src().__hash__()
	def __str__(self):
		return f"{self.date};{self.addr};{self.size};{self.sets};{self.way};{self.tlb}"
	def __repr__(self):
			return str(self)
	def __invert__(self): 
			return ~self.tlb if self.tlb else None