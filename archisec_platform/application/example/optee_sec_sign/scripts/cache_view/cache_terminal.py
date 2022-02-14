from cache_lib import *
from cache_visu import *
import re
import math
import sys
import os
import select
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
import sys,tty,os,termios

class CacheTerminalDisp(CacheDrawing):

	terminal_color= [ fg.black+bg.black,fg.white+bg.red,fg.white+bg.blue,fg.white+bg.green,
					fg.white+bg.magenta,fg.white+bg.cyan,fg.black+bg.yellow,fg.black+bg.white,"r"]
	mode_list=["full","zoom"]
	def __init__(self,*args,mode="full", **kwargs):
		super().__init__(*args, **kwargs)
		self.terminal_mode=mode if mode in self.mode_list else "full"
		self.block_per_char=1 if self.terminal_mode=="zoom" else 8
		self.line_per_set=1
		self.range_start=0 
		self.range_size=len(self.mat)//self.block_per_char
		
	#try displaying 2 value in 1 character : return a tuple with the new_value and its associated symbole
	def td_mono_sym(self,new_value,i,j):
		sym=""
		sign_new=new<0
		mag_new=abs(new)
		mag_out=mag_new
		sign_out=sign_new
		sym=("°"if sign_out else "·")
		out_sym=(((fg.white if mag_out==0 else "") +hex(j)[-1]) if i==0 else sym)
		return out_sym
	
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
	def terminal_pos(self,x,y):
		w=(x-self.range_start)//self.block_per_char
		h=y*self.line_per_set
		return w,h
	def update_xy_term(self,x,y):
		if self.terminal_mode=="zoom":
			w,h=self.terminal_pos(x,y)
			color=self.get_term_color(self.mat[x,y])
			print("\033[%d;%dH" % (w,h),end=color)
		else:
			pass
	def generate_terminal_str(self,set_range=None,line_per_set=1,block_per_char=8):
		w,h=shutil.get_terminal_size((1024, 64))
		buff=""
		if not set_range:
			set_range=range(0,len(self.mat.T))
		j=0#counter for set in cache (way number)
		for set_a in self.mat.T:#for each way
			s=set_a[set_range]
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
		return buff
	def get_key(self):
		if len(select.select([sys.stdin.fileno()],[],[],0)[0])>0:
			try:
				while True:
					b = os.read(sys.stdin.fileno(), 3).decode()
					if len(b)>1:
						self.last_key = ord(b[-1])
					else:
						self.last_key = ord(b)
					return True
			except IOError:
				return False
			return True
		else:
			return False
	def keyboard_interact(self):
		if(self.get_key()):
			if(self.last_key==68):#left
				self.update_range(-self.block_per_char)
			elif(self.last_key==67):#right
				self.update_range(self.block_per_char)
			elif(self.last_key==65):#up
				self.terminal_mode="zoom"
				self.terminal_draw("",stall=False,force=True)
			elif(self.last_key==66):#down
				self.terminal_mode="full"
				self.terminal_draw("",stall=False,force=True)
			else:
				print("      \rkey:", self.last_key)
				return False
		else:
			return False
		return True
	def print_from(self,w,h,msg):
		print("\033[%d;%dH" % (h, w),end=msg)	
	def update_range(self,offset):
		#udating range
		self.range_start+=offset
		self.range_start=0 if self.range_start<0 else self.range_start
		self.pending_range=range(self.range_start,self.range_size)
	def configure_terminal(self):
		tty.setcbreak(sys.stdin.fileno())
		print("\x1b[?25l",end="") 
		self.term_w,self.term_h=shutil.get_terminal_size((1024, 64))
		if not hasattr(self,"terminal_mode"):
			self.terminal_mode="full"
		pass
	def print_terminal_state(self):
		print("\033[2K",end='')
		if hasattr(self,"last_term_time"):
			print(self.last_term_time,time.clock_gettime(0),sep='',end=' ')
		if hasattr(self,"date"):	
			print ("date:",self.date,end=' ')
		print(self.term_w,self.term_h,self.mat.shape,self.terminal_mode,end='')
	def draw_interactive(self,only_update=False):
		print("\033[%d;%dH" % ((16*self.line_per_set)+2, 0),end="\033[2K")#
		print(fg.white+bg.black+(self.range_start//self.block_per_char)*" "+"^"+self.range_size//self.block_per_char*" "+'^')
		if not only_update:
			print("\033[%d;%dH" % ((16*self.line_per_set)+2, 0),fg.white+bg.black+(self.mat.shape[0]//self.block_per_char)*"=")
	def draw_xy_color(self,x,y,c):
		print("\033[%d;%dH" % (y*(self.line_per_set)+1, x*self.block_per_char),end=c)
	def terminal_clear(self):
		os.system('clear')
		print("\033[0;0H",end=''+fg.white+bg.black)
	def terminal_reset(self):
		print("\033[0;0H",end=''+fg.white+bg.black)
	def terminal_draw_zoom(self):
		buff=self.generate_terminal_str(self.pending_range,self.line_per_set,1)
		print("\033[2;0H",buff,end='',sep='')
	def terminal_draw_full(self):
		buff=self.generate_terminal_str(None,self.line_per_set,self.block_per_char)
		print("\033[2;0H",buff,end='',sep='')
	def terminal_draw_call(self):
		#going at the start of terminal
		self.terminal_reset()
		self.print_terminal_state()
		if self.terminal_mode=="zoom":
				self.terminal_draw_zoom()	
		else:
				self.terminal_draw_full()	
		print("\n")
		#drawing the legend
		for k in self.color_dict.keys():
			print(self.get_term_color(self.color_dict[k])+str(k)+fg.white+bg.black+"  ",sep="",end="")
	def print_msg(self,msg):
		if not hasattr(self,"msg_roll_i"):
			self.msg_roll_i=0
		print("\033[2K\033[%d;%dH" % ((16*self.line_per_set)+5+self.msg_roll_i, 0),end="")
		self.msg_roll_i=self.msg_roll_i+1 if self.msg_roll_i<6 else 0
		print(fg.white+bg.black,msg)
	def terminal_settings(self,line_per_set=1,block_per_char=8):
		self.line_per_set=line_per_set
		self.block_per_char=block_per_char
	def terminal_draw(self,msg,stall=False,force=False):
		if hasattr(self,"last_term_time"):
			while(self.last_term_time>time.clock_gettime(0)-6 and not force):
				#self.print_msg(msg)
				if self.keyboard_interact():
					self.draw_interactive(True)
				if(not stall):
					return False

			self.terminal_draw_call()
			self.print_msg(msg)
			self.keyboard_interact()
			self.draw_interactive(False)
		else:
			self.configure_terminal()
			self.terminal_clear()
			self.update_range(0)
			self.terminal_draw_call()
			self.print_msg(msg)
			self.keyboard_interact()
			self.draw_interactive(False)
		self.last_term_time=time.clock_gettime(0)
		return True