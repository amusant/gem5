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
	
	def __init__(self, *args, **kwargs):
		self.block_per_char=8
		super().__init__(*args, **kwargs)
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
		print()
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
			else:
				print("      \rkey:", self.last_key)
				pass
		
	def update_range(self,offset):
		if not hasattr(self,"pending_range"):
			self.range_start=0 if offset<0 else offset
			self.range_size=len(self.mat)//self.block_per_char
		else:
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
		if hasattr(self,"last_term_time"):
			print(self.last_term_time,time.clock_gettime(0),end=' ')
		if hasattr(self,"date"):	
			print ("date:",self.date,end=' ')
		print(self.term_w,self.term_h,self.mat.shape,end='')
	def draw_interactive(self):
		print("\033[%d;%dH" % ((16*self.line_per_set), 0),end="")
		print(fg.white+bg.black+(self.range_start//self.block_per_char)*" "+"^"+self.range_size//self.block_per_char*" "+'^')
		print(fg.white+bg.black+(self.mat.shape[0]//self.block_per_char)*"=")
	def draw_xy(self,x,y,c):
		print("\033[%d;%dH" % (y*(self.line_per_set), x*self.block_per_char),end=c)
		pass
	def terminal_draw_call(self):
		#going at the start of terminal
		os.system('clear')
		print("\033[0;0H",end='')
		self.print_terminal_state()
		if self.terminal_mode=="zoom":
					buff="->\n" + self.generate_terminal_str(self.pending_range,self.line_per_set,1)
					print(buff,end='')
		else:
					buff="->\n" + self.generate_terminal_str(None,self.line_per_set,self.block_per_char)
					print(buff,end='')
		print("\n")
		#drawing the legend
		for k in self.color_dict.keys():
			print(self.get_term_color(self.color_dict[k])+str(k)+fg.white+bg.black+"  ",sep="",end="")
	def print_msg(self,msg):
		print("\033[%d;%dH" % ((16*self.line_per_set)+3, 0),end="")
		print(fg.white+bg.black,msg)

	def terminal_draw(self,msg,line_per_set=1,block_per_char=8):
		if hasattr(self,"last_term_time"):
			if(self.last_term_time>time.clock_gettime(0)-6):
				self.print_msg(msg)
				self.keyboard_interact()
				self.draw_interactive()
				return False
			else:
				self.line_per_set=line_per_set
				self.block_per_char=block_per_char
				self.terminal_draw_call()
				self.print_msg(msg)
				self.keyboard_interact()
				self.draw_interactive()
		else:
			self.line_per_set=line_per_set
			self.block_per_char=block_per_char
			self.configure_terminal()
			self.update_range(0)
			self.terminal_draw_call()
			self.print_msg(msg)
			self.keyboard_interact()
			self.draw_interactive()
		self.last_term_time=time.clock_gettime(0)
		return True