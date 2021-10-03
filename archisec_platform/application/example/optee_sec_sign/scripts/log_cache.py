from cache_lib import *
from cache_visu import *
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
cd=CacheDrawing(64,1024,16)
with open("roi.csv" ,"w" ) as f:
	p= open("roi.log","r")
	while True:
		line =p.readline()
		entry=None
		if(TlbEntry.is_entry(line)):
			entry=TlbEntry(line)
			f.write(to_csv_line(entry))
		if(CacheEntry.is_entry(line)):
			entry=CacheEntry(line)
			f.write(to_csv_line(entry))
		#draw

		if(type(entry)==CacheEntry):
			handle_cache_entry(cd,entry)
		elif(type(entry)==TlbEntry):
			handle_tlb_entry(cd,entry)
		draw_step(cd,entry)
