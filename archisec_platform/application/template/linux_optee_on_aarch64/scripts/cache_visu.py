import re
import math
import sys
import os
import time
import shutil
import numpy as np
import collections
import matplotlib
import textwrap
matplotlib.use("Agg")
import matplotlib.patches as mpatches
import matplotlib.pyplot as plt
from matplotlib import colors
import matplotlib.cm as cm
import matplotlib.animation as animation
from sty import fg, bg, ef, rs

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
	def __init__(self,logline):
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
			self.xn = xn
			self.secure = secure
			self.pxn = pxn
		def __invert__(self): 
			return TlbEntry.TlbModel(self.ap,self.xn,self.pxn,self.secure)
		def __eq__(self,other):
			return (self.secure == other.secure) and (not self.secure
			 or (self.unpriv == other.unpriv and self.xn_sel() == other.xn_sel() ) )
			#return (self.unpriv == other.unpriv and self.xn_sel() == other.xn_sel() 
			#and self.secure == other.secure)
		def xn_sel(self):
			if(self.unpriv==1):
				return self.xn
			else:
				return self.pxn
		def __str__(self):
			#return ("el0" if self.unpriv else "el1/2/3")+" "+(f"xn:{int(self.xn)}" if self.unpriv else f"pxn:{int(self.pxn)}") +f" s:{int(self.secure)}"
			return ("el0s" if self.unpriv else "el1/2/3s")+" "+(f"xn:{int(self.xn)}" if self.unpriv else f"pxn:{int(self.pxn)}") if self.secure else "unsecure"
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
	def __init__(self,logline):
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

class MemoryDrawing:
	basic_colors=		["white","darkred"	,"blue"		,"green"	,"mediumorchid"	,"grey"		,"goldenrod"	,"saddlebrown","hotpink"]
	highlight_colors=	["white","red"		,"cyan"		,"lime"		,"Darkviolet"	,"black"	,"gold"			,"chocolate"  ,"deeppink"]
	terminal_color= [fg.black+bg.black,fg.white+bg.red,fg.white+bg.blue,fg.white+bg.green,
					fg.white+bg.magenta,fg.white+bg.cyan,fg.white+bg.yellow,fg.black+bg.white,fg.white+bg.black]
	def update(self,date_src):
		self.date= date_src.date
		if(hasattr(date_src,'el')):
			if(date_src.el):
				self.el=date_src.el
	def __init__(self,block_s,row_l,total_size):
		self.frames=[]
		self.block_s=block_s
		self.row_l=row_l
		self.total_size=total_size
		self.column_l=total_size//(row_l*block_s)
		print(self.column_l,self.row_l,)
		self.mat=np.zeros((self.column_l,self.row_l),dtype=np.int32)
		self.default_color_index=1
		self.color_dict={None:0}
	def add_entry_type(self,entry,color_id=None):
		if(color_id==None):
			color_id=self.default_color_index
			self.default_color_index=self.default_color_index+1
			print(color_id,self.basic_colors[color_id])
			print(len(self.color_dict.keys()))
			print(entry)
		self.color_dict[~entry]=color_id
	def draw_block_xy(self,x,y,cid):
		self.mat[x,y]=cid
	def draw_block(self,adress,color_id):
		row=adress//self.block_s
		col=row//self.row_l
		row=row%self.row_l
		#print(col,row,color_id)
		self.draw_block_xy(col,row,color_id)
	
	def draw_tlb(self,entry):
		self.update(entry)
		if(~entry not in self.color_dict.keys()):
			self.add_entry_type(~entry)
		self.draw_block(entry.phys_pref*(entry.size+1),self.color_dict[~entry])
	
	def draw_to_term(self):
		print(self.mat)
	def draw_image(self,video_dir=None):
		if not hasattr(self,"frame_count"):
			self.frame_count=0
		if not hasattr(self,"fig"):
			self.fig = plt.figure()
		else:
			plt.close(self.fig)
			self.fig = plt.figure()
		cmap=colors.ListedColormap(MemoryDrawing.basic_colors[0:self.default_color_index],)
		ax=plt.imshow(self.mat, cmap=cmap,extent=[1,self.row_l+1,0,self.column_l], aspect='auto',interpolation="none")
		plt.title(f"{self.date}")
		cbar =self.fig.colorbar(ax,ticks=range(0,self.default_color_index))
		ax.set_clim(0,self.default_color_index-1)
		ticks_l=["\n".join(textwrap.wrap(str(k),width=10)) for k in self.color_dict.keys()]
		#print(ticks_l)
		start, end = cbar.ax.get_xlim()
		cbar.set_ticks(range(0,self.default_color_index))
		cbar.ax.set_yticklabels(ticks_l) 
		if(video_dir):
			self.fig.savefig(video_dir+"/"+str(self.frame_count)+".png",dpi = 100)
		
		self.frame_count=self.frame_count+1
		#plt.save(name,dpi = 1000)
	def save_img(self,name):
		leg=[]
		for k in self.color_dict.keys():
			#print(self.color_dict[k],k,MemoryDrawing.basic_colors[self.color_dict[k]])
			patch = mpatches.Patch(color=MemoryDrawing.basic_colors[self.color_dict[k]], label=str(k))
			leg+=[patch]
		plt.legend(handles=leg,loc='upper center', bbox_to_anchor=(0.5, 1.1), ncol=3)
		self.fig.savefig(name,dpi = 1000)
		
	def save_ani(self,name):
		ani = animation.ArtistAnimation(self.fig, self.frames, interval=50, blit=True,
								repeat_delay=100)
		ani.save(name,dpi = 1000)

class CacheDrawing(MemoryDrawing):   
	def __init__(self,line,sets,way):
		self.frames=[]
		self.block_s=line
		self.row_l=way
		self.total_size=way*sets*64
		self.column_l=sets
		print(self.column_l,self.row_l,)
		self.mat=np.zeros((self.column_l,self.row_l),dtype=np.int32)
		self.default_color_index=1
		self.color_dict={None:0}
		self.secure_set=set()
		self.sec_draw_updated=False
	def draw_cache(self,cacheE,access):
		self.update(cacheE)
		cid=None
		if(not ~cacheE):
			cid=0
		else:
			self.sec_draw_updated=True
			if(~cacheE not in self.color_dict.keys()):
				self.add_entry_type(~cacheE)
			if((~cacheE).secure and (~cacheE).unpriv):
				self.secure_set.add(cacheE.sets)
				print(self.secure_set)
			cid=self.color_dict[~cacheE]
		if(access):
			cid=-cid
		self.draw_block_xy(cacheE.sets,cacheE.way,cid)
	def cmap(self):
		return colors.ListedColormap(MemoryDrawing.highlight_colors[self.default_color_index-1:0:-1]+MemoryDrawing.basic_colors[0:self.default_color_index],)
	def norm(self):
		color_id=self.default_color_index
		class my_norm(colors.NoNorm):
			def __call__(self,a,clip=None):
				return a+color_id-1
			def inverse(self,a):
				return a-color_id+1
		return my_norm()
	def draw_secure_sets(self,dir):
		if(self.sec_draw_updated):
			if not hasattr(self,"sec_frame_count"):
				self.sec_frame_count=0
				shutil.rmtree(dir)
				os.mkdir(dir)
			if(len(self.secure_set)):
				self.fig2 = plt.figure()
				ax=plt.imshow(self.mat[list(self.secure_set)], cmap=self.cmap(),norm=self.norm(), aspect='auto',interpolation="none")
				#ax.set_clim(1-self.default_color_index,self.default_color_index-1)
				plt.title(f"{self.date}")
				cbar =self.fig2.colorbar(ax,ticks=range(0,self.default_color_index),values=range(0,self.default_color_index),pad=-0.1)
				cbar2 =self.fig2.colorbar(cm.ScalarMappable(self.norm(),self.cmap().reversed()),values=range(0,self.default_color_index),ticks=[],pad=0.05)

				ticks_l=["\n".join(textwrap.wrap(str(k),width=10)) for k in self.color_dict.keys()]
				#print(ticks_l)
				start, end = cbar.ax.get_xlim()
				cbar.set_ticks(range(0,self.default_color_index))
				cbar2.set_ticks([])
				cbar.ax.set_yticklabels(ticks_l) 
				plt.tight_layout()
				self.fig2.savefig(dir+"/"+str(self.sec_frame_count)+".png",dpi = 100)
				self.terminal_draw("saved:"+dir+"/"+str(self.sec_frame_count)+".png")
				self.sec_frame_count+=1
				self.sec_draw_updated=False
				plt.close(self.fig2)
				self.mat=abs(self.mat)
	def terminal_draw(self,msg):
		w,h=shutil.get_terminal_size((1024, 64))
		if hasattr(self,"last_term_time"):
			if(self.last_term_time>time.clock_gettime(0)-6):
				print("\033[%d;%dH" % (16+5, 0),end="")
				print(fg.white+bg.black,msg)
				return
		os.system('cls||clear')
		if hasattr(self,"last_term_time"):
			print(self.last_term_time,time.clock_gettime(0))
		
		print(w,h,self.mat.shape)
		j=0
		buff=""
		for s in self.mat.T:
			i=0
			it=0
			ids=np.floor(np.linspace(0,w-1,len(s)))
			c=0
			for id in range(len(s)):
				e=s[id]
				c=(-abs(c) if c<0 or e<0 else c) if abs(c)>abs(e) else (-abs(e) if c<0 or e<0 else e) 
				if(ids[id]>i):
					i+=1
					buff+=self.terminal_color[abs(c)] + ("|"if c<0 else " ")
					c=0
			j+=1
			buff+=self.terminal_color[abs(c)] + ("|"if c<0 else " ") 
			buff+=fg.white+bg.black+"\n"
			if(j==h-2):
				break
		print(buff)
		for k in self.color_dict.keys():
			print(self.terminal_color[self.color_dict[k]]+str(k),sep="",end="")
		print("")
		print(fg.white+bg.black,msg)
		self.last_term_time=time.clock_gettime(0)
tlb_set=set()
cache_set=[[None]*16]*1024
a=0
last_date=0
md=MemoryDrawing(4096,2*1024,16*1024*1024*1024)
cd=CacheDrawing(64,1024,16)
with open("roi.log","r") as f:
	for line in f: 
		entry=None
		if(TlbEntry.is_entry(line)):
			entry=TlbEntry(line)
			tlb_set.add(entry)
			#md.draw_tlb(entry)
			pa=entry.pa()
			sets=pa%(1024*64)//64
			#if(sets in cd.secure_set):
			#	for c in cache_set[sets]:
			#		if(c and c.hit(pa)):
			#			cd.draw_cache(c,True)
		if(CacheEntry.is_entry(line)):
			entry=CacheEntry(line)
			entry.capture_tlbs(tlb_set)
			new_in_cs=not bool(cache_set[entry.sets][entry.way]) or not bool(cache_set[entry.sets][entry.way].tlb)
			cache_set[entry.sets][entry.way]=entry
			cd.draw_cache(entry,new_in_cs)
		if(entry and entry.date>last_date+100000):
					#print("date:" + str(entry.date))
					last_date=entry.date
					#cd.draw_image("video/")
					cd.draw_secure_sets("video_sec2/")

md.draw_image()
md.save_img("test.png")
cd.save_ani("cd_ani.mp4")
