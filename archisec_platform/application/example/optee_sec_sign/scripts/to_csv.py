from cache_lib import *
from cache_visu import *
from cache_terminal import *
import cache_lib
from entry_io import * 

ES=EntrySource("res/roi.log")
with open("res/roi2.csv" ,"w+" ) as f:
	while True:
		entry=ES.get_entry()
		if(type(entry)==CacheEntry or type(entry)==TlbEntry):
			print(type(entry),str(entry))
			f.write(to_csv_line(entry))
