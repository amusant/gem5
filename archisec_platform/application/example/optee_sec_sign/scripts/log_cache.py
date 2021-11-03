from cache_lib import *
from cache_visu import *
from cache_terminal import *
import cache_lib

def to_csv_line(obj):
	#print(obj)
	out=type(obj).__name__+";"
	for attr in obj.__dict__.keys():
		v=("T" if obj.__dict__[attr] else 'F') if type(obj.__dict__[attr])==bool else obj.__dict__[attr]
		out+=str(v)+";"
	#print(out)
	return out+"\n"
def from_csv_line(line):
	a=line.split(";")
	obj = getattr(cache_lib,a[0])()
	i=1
	for attr in obj.__dict__.keys():
		print(attr,":",a[i])
		v=None
		if type(obj.__dict__[attr])==bool:
			v= a[i]=="T" 
		elif type(obj.__dict__[attr])==type(None):
			v= a[i] if(a[i]!="None") else None
		else:
			v=type(obj.__dict__[attr])(a[i])
		obj.__dict__[attr]=v
		i+=1
	print(obj)
	return obj
cd=CacheTerminalDisp(64,1024,16)

cd.add_entry_type(~TlbEntry.TlbModel(2,1,1,0))#el1/2/3
cd.add_entry_type(~TlbEntry.TlbModel(3,0,0,0))#el0
cd.add_entry_type(~TlbEntry.TlbModel(2,1,1,1))#el1/2/3s pxn=1
cd.add_entry_type(~TlbEntry.TlbModel(3,1,1,1))#el0s xn=1
cd.add_entry_type(~TlbEntry.TlbModel(2,0,0,1))#el1/2/3s pxn=0
cd.add_entry_type(~TlbEntry.TlbModel(3,0,0,1))#el0s xn=0
cd.terminal_draw("",1)
with open("res/roi.csv" ,"w+" ) as f:
	p= open("res/roi.log","r")
	print("open file")
	while True:
		line =p.readline()
		entry=None
		if(TlbEntry.is_entry(line)):
			entry=TlbEntry(line)
		if(CacheEntry.is_entry(line)):
			entry=CacheEntry(line)
		#draw
		if True:
			if(type(entry)==CacheEntry):
				handle_cache_entry(cd,entry,True)
			elif(type(entry)==TlbEntry):
				handle_tlb_entry(cd,entry)
			#draw_step(cd,entry)
			if cd.terminal_draw("",1):
				cd.clear_recent_access()
		else:
			if(type(entry)==CacheEntry or type(entry)==TlbEntry):
				print(entry)
				f.write(to_csv_line(entry))
