from cache_lib import *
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
		#print(attr,":",a[i])
		v=None
		if type(obj.__dict__[attr])==bool:
			v= a[i]=="T" 
		elif type(obj.__dict__[attr])==type(None):
			v= a[i] if(a[i]!="None") else None
		else:
			v=type(obj.__dict__[attr])(a[i])
		obj.__dict__[attr]=v
		i+=1
	return obj

class EntrySource:
	def __init__(self,filename):
		self.filename = filename
		self.ext = filename.split(".")[-1]
		self.file=open(filename,"r")
	def __del__(self):
		self.file.close()
	def from_csv(self):
		line=self.file.readline()
		return from_csv_line(line)
	def from_log(self):
		line=self.file.readline()
		entry=None
		if(TlbEntry.is_entry(line)):
			entry=TlbEntry(line)
		if(CacheEntry.is_entry(line)):
			entry=CacheEntry(line)
		return entry
	def get_entry(self):
		if self.ext=="log":
			return self.from_log()
		elif self.ext=="csv":
			return self.from_csv()
		else:
			return None