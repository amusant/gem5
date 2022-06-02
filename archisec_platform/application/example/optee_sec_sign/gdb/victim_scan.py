#This file have to be imported inside gdb 
import gdb
import sys
class Executor:
    def __init__(self, cmd):
        self.__cmd = cmd

    def __call__(self):
        gdb.execute(self.__cmd)

gdb.execute("set pagination off")

def gdb_continue():
    gdb.execute("continue")

def monitor(fun):
    gdb.execute("monitor "+fun)
     

def gdb_si(f,*args, **kwargs):
    global after_si_f,after_si_args,after_si_kwargs
    after_si_f=f
    after_si_args=args
    after_si_kwargs=kwargs
    return gdb.execute("si")
    


def disableAttack():
    monitor("disableAttack")
    
class MyBreakpoint (gdb.Breakpoint):
      def init_file(self,filename):
          self.filename=filename
          self.file=open(self.filename,"w+")
          self.file.close()
          #self.file_std=self.file.fileno()
      def close_file(self):
        self.file.close()
      def set_log(self):
          gdb.execute("set logging off")
          gdb.execute("set logging file "+self.filename)
          gdb.execute("set logging on")
      def stop (self):
        self.set_log()
        print(self._label)
        #monitor call are reversed on purpose
        monitor("flush")
        monitor("dumpCacheRaw:0,l2")
        #gdb.execute("si")
        #gdb.execute("continue")
        return False
    
def event_handler(event):
    global after_si_f,after_si_args,after_si_kwargs
    print("my evt handler")
    try:
        
        after_si_f(after_si_args,after_si_kwargs)
    except:
        pass
   
def stop2():
    monitor("flush")
    gdb.execute("continue")
    
def stop(bp):
    monitor("dumpCache:0,l2")
    c=gdb_si(stop2)
    print(c)


gdb.events.stop.connect(event_handler)
disableAttack()
#v=gdb.execute("continue",to_string=True)
#print(type(v),v)
montmul=MyBreakpoint ("bignum.c:2040")#bignum.c:2033
montmul._label="montmul"
montmul.init_file("montmul")
wnd_entry=MyBreakpoint ("bignum.c:2253")
wnd_entry._label="window start"
wnd_entry.init_file("wnd_entry")
wnd_exit=MyBreakpoint ("bignum.c:2271")
wnd_exit._label="window exit"
wnd_exit.init_file("wnd_exit")
#monitor call are reversed on purpose
monitor("flush")
monitor("dumpCache:0,l2")

#disabling attack