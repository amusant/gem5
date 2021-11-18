from cache_lib import *
from cache_visu import *
from cache_terminal import *
import cache_lib
from entry_io import * 


cd=CacheTerminalDisp(64,1024,16)

cd.add_entry_type(~TlbEntry.TlbModel(2,1,1,0))#el1/2/3
cd.add_entry_type(~TlbEntry.TlbModel(3,0,0,0))#el0
cd.add_entry_type(~TlbEntry.TlbModel(2,1,1,1))#el1/2/3s pxn=1
cd.add_entry_type(~TlbEntry.TlbModel(3,1,1,1))#el0s xn=1
cd.add_entry_type(~TlbEntry.TlbModel(2,0,0,1))#el1/2/3s pxn=0
cd.add_entry_type(~TlbEntry.TlbModel(3,0,0,1))#el0s xn=0
cd.terminal_draw("",1)
ES=EntrySource("res/roi2.log")
with open("res/roi.csv" ,"w+" ) as f:

	while True:
		if True:
			entry=ES.get_entry()
			cd.print_msg(str(entry))
			if(type(entry)==CacheEntry):
				handle_cache_entry(cd,entry,True)
			elif(type(entry)==TlbEntry):
				handle_tlb_entry(cd,entry)
			#draw_step(cd,entry)
			if cd.terminal_draw(""):
				cd.clear_recent_access()
		else:
			if(type(entry)==CacheEntry or type(entry)==TlbEntry):
				print(entry)
				f.write(to_csv_line(entry))
