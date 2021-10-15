from cache_lib import *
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



class MemoryDrawing:
	basic_colors=		["white","darkred"	,"blue"		,"green"	,"mediumorchid"	,"grey"		,"goldenrod"	,"saddlebrown","hotpink"]
	highlight_colors=	["white","red"		,"cyan"		,"lime"		,"Darkviolet"	,"black"	,"gold"			,"chocolate"  ,"deeppink"]
	terminal_color= [ fg.black+bg.black,fg.white+bg.red,fg.white+bg.blue,fg.white+bg.green,
					fg.white+bg.magenta,fg.white+bg.cyan,fg.black+bg.yellow,fg.black+bg.white,"r"]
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
			print(color_id,self.basic_colors[color_id] ,"=>",entry)
			print(len(self.color_dict.keys()))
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
	def get_term_color(self,col_id):
		return self.terminal_color[col_id]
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
			if((~cacheE).secure):
				self.secure_set.add(cacheE.sets)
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
	def draw_secure_sets(self,dir,always_draw=True,no_save=True):
		if(self.sec_draw_updated or always_draw):
			if not hasattr(self,"sec_frame_count"):
				self.sec_frame_count=0
				if not no_save:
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
				if not no_save:
					self.fig2.savefig(dir+"/"+str(self.sec_frame_count)+".png",dpi = 100)
				
				self.sec_frame_count+=1
				self.sec_draw_updated=False
				plt.close(self.fig2)
				self.mat=abs(self.mat)
		#self.terminal_draw("saved:"+dir+"/"+str(self.sec_frame_count)+".png",2)
		self.terminal_draw("",2)

	def clear_recent_access(self):
		self.mat=abs(self.mat)
	#return out_val,out_sym
	def td_cache_sym(self,new,old,i,j):
		sym=""
		sign_new=new<0
		mag_new=abs(new)
		if old!=0:#override
			sign_old=old<0
			mag_old=abs(old)
			mag_out=max(mag_old,mag_new)
			sign_out=sign_old or sign_new
			sym=("%"if sign_out else "/")
		else:
			mag_out=mag_new
			sign_out=sign_new
			sym=("°"if sign_out else "·")
		out_sym=(((fg.white if mag_out==0 else "") +hex(j)[-1]) if i==0 else sym)
		return mag_out*(-1 if sign_out else 1),out_sym
	def terminal_draw(self,msg,line_per_set=1,block_per_char=8):
		w,h=shutil.get_terminal_size((1024, 64))
		if hasattr(self,"last_term_time"):
			if(self.last_term_time>time.clock_gettime(0)-6):
				print("\033[%d;%dH" % ((16*line_per_set)+5, 0),end="")
				#print(fg.white+bg.black,msg)
				return False
		os.system('clear')
		print("\033[0;0H",end='')
		if hasattr(self,"last_term_time"):
			print(self.last_term_time,time.clock_gettime(0),end=' ')
		if hasattr(self,"date"):	
			print ("date:",self.date,end=' ')
		print(w,h,self.mat.shape,end='')
		j=0#counter for set in cache (way number)
		buff="->\n"
		for s in self.mat.T:
			i=0#counter for the block in set
			while i<len(s):
				c=0
				sym=" "
				for k in range(block_per_char):
					e=s[i]
					c,sym=self.td_cache_sym(c,e,i//block_per_char,j)
					i+=1
				buff+=self.get_term_color(abs(c)) + sym
				if i%((w*block_per_char)//line_per_set)==0:
					buff+="\n"
			j+=1
			buff+="\n"
			if(j==h-2):
				break
		print(buff,end="=================================================\n")
		for k in self.color_dict.keys():
			print(self.get_term_color(self.color_dict[k])+str(k)+fg.white+bg.black+"  ",sep="",end="")
		print("\n")
		print(fg.white+bg.black,msg)
		self.last_term_time=time.clock_gettime(0)
		return True
tlb_set=set()
cache_set=[[None]*16]*1024
a=0
last_date=0


def handle_tlb_entry(cd,entry):
	tlb_set.add(entry)
	#md.draw_tlb(entry)
	pa=entry.pa()
	sets=pa%(1024*64)//64
	if(sets in cd.secure_set):
				for c in cache_set[sets]:
					if(c and c.hit(pa)):
						cd.draw_cache(c,True)
def handle_cache_entry(cd,entry,force_update=False):
	entry.capture_tlbs(tlb_set)
	new_in_cs=not bool(cache_set[entry.sets][entry.way]) or not bool(cache_set[entry.sets][entry.way].tlb)
	cache_set[entry.sets][entry.way]=entry
	cd.draw_cache(entry,new_in_cs or force_update)
def draw_step(cd,entry,date_diff=100000):
	global last_date
	if not 'last_date' in locals():
		last_date=0
	if(entry and entry.date>last_date+date_diff):
					#print("date:" + str(entry.date))
					last_date=entry.date
					#cd.draw_image("video/")
					cd.draw_secure_sets("video_sec2/")

#md=MemoryDrawing(4096,2*1024,16*1024*1024*1024)
#cd=CacheDrawing(64,1024,16)
#with open("roi.log","r") as f:
#	for line in f: 
#		entry=None
#		if(TlbEntry.is_entry(line)):
#			entry=TlbEntry(line)
#			tlb_set.add(entry)
#			#md.draw_tlb(entry)
#			pa=entry.pa()
#			sets=pa%(1024*64)//64
#			if(sets in cd.secure_set):
#				for c in cache_set[sets]:
#					if(c and c.hit(pa)):
#						cd.draw_cache(c,True)
#		if(CacheEntry.is_entry(line)):
#			entry=CacheEntry(line)
#			entry.capture_tlbs(tlb_set)
#			new_in_cs=not bool(cache_set[entry.sets][entry.way]) or not bool(cache_set[entry.sets][entry.way].tlb)
#			cache_set[entry.sets][entry.way]=entry
#			cd.draw_cache(entry,new_in_cs)
#		if(entry and entry.date>last_date+100000):
#					#print("date:" + str(entry.date))
#					last_date=entry.date
#					#cd.draw_image("video/")
#					cd.draw_secure_sets("video_sec2/")
#
#md.draw_image()
#md.save_img("test.png")
#cd.save_ani("cd_ani.mp4")
