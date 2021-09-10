import re
import numpy as np
import matplotlib.pyplot as plt
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker
plt.switch_backend('agg')

terminal_output_file="m5out/system.terminal"
log_file="logs.log"
events=[]
events_times=[]
events_cpus=[]
mutex=[]
mutex_times=[]
mutex_cpus=[]
def register_ev(ev):
    if(not ev in events):
        events.append(ev)
        events_times.append([])
        events_cpus.append([])
def register_mutex(m):
    if(not m in mutex):
        mutex.append(m)
        mutex_times.append([])
        mutex_cpus.append([])
def lock_mutex(m,cpu,time):
    idx=mutex.index(m)
    if(len(mutex_cpus[idx])>0 and mutex_cpus[idx][-1]==cpu):
        mutex_times[idx].append(None)
        mutex_cpus[idx].append(None)
    mutex_times[idx].append(time)
    mutex_cpus[idx].append(cpu)
def unlock_mutex(m,cpu,time):
    idx=mutex.index(m)
    mutex_times[idx].append(time)
    mutex_cpus[idx].append(cpu)

with open(log_file) as exec_log :
    lines = exec_log.readlines()
    for l in lines:
        m=re.search(r"^(\d+).+cpus(\d+).+mutex_lock.+str   x1, \[x0, #8\].+A=(0x[a-f0-9]+)",l)
        if(m):
            print("lock",m.group(1),",",m.group(2),",",hex(int(m.group(3),16)-8))
            mu=int(m.group(3),16)
            register_mutex(mu)
            time=int(m.group(1))
            cpu=int(m.group(2))
            lock_mutex(mu,cpu,time)
        m=re.search(r"^(\d+).+cpus(\d+).+mutex_unlock.+strb   wzr, \[w0\].+A=(0x[a-f0-9]+)",l)
        if(m):
            mu=int(m.group(3),16)
            register_mutex(mu)
            time=int(m.group(1))
            cpu=int(m.group(2))
            unlock_mutex(mu,cpu,time)
            print("unlock",m.group(1),",",m.group(2),",",m.group(3))

        m=re.search(r"^(\d+).+cpus(\d+).+@wait_for_event    :.+D=(0x[a-f0-9]+)",l)
        if(m):
            ev=int(m.group(3),16)
            register_ev(ev)
            i=events.index(ev)
            time=int(m.group(1))
            cpu=int(m.group(2))
            events_times[i].append(time)
            events_cpus[i].append(cpu)
            events_times[i].append(None)
            events_cpus[i].append(None)
            print("wait started",m.group(1),",",m.group(2),",",hex(ev))
        
        m=re.search(r"^(\d+).+cpus(\d+).+wait_for_event.+strb   wzr, \[w3, #16\].+A=(0x[a-f0-9]+)",l)
        if(m):
            ev=int(m.group(3),16)-0x10
            register_ev(ev)
            i=events.index(ev)
            time=int(m.group(1))
            cpu=int(m.group(2))
            events_times[i].append(time)
            events_cpus[i].append(cpu)
            print("wait ended",m.group(1),",",m.group(2),",",hex(ev))
        m=re.search(r"^(\d+).+cpus(\d+).+@set_event.+strb   w1, \[w3, #16\].+A=(0x[a-f0-9]+)",l)
        if(m):
            ev=int(m.group(3),16)-0x10
            register_ev(ev)
            i=events.index(ev)
            time=int(m.group(1))
            cpu=int(m.group(2))
            events_times[i].append(time)
            events_cpus[i].append(cpu)
            print("set event",m.group(1),",",m.group(2),",",hex(ev))

print(events)
fig0,ax=plt.subplots(1,1)
for i in range(1,len(events)):
    ax.plot(events_times[i],events_cpus[i])
    print(i,":",min([a if a!=None else float("inf") for a  in events_times[i]]),",",max([a if a!=None else float("-inf") for a in events_times[i]]))
fig0.savefig("res/traces/event_traces.pdf")
print(events_times)
print(events_cpus)
plt.tight_layout()
plt.close(fig0)
fig1,ax=plt.subplots(1,1)
for i in range(3,len(mutex)):
    ax.plot(mutex_times[i],mutex_cpus[i])
fig1.savefig("res/traces/mutex_traces.pdf")  