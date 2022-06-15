import sys
sys.path.append("scripts/graph")
import extract 
import  window 
import fft
import clean 
import importlib
import synchro
import dataset
import raw
import sampling
import store
import correlate

def reload_module(module):
    importlib.reload(module)
def reload_modules():
    global steps
    reload_module(clean)
    reload_module(extract)
    reload_module(fft)
    reload_module(window)
    reload_module(synchro)
    reload_module(dataset)
    reload_module(raw)
    steps = [ 
        extract.extract,
        clean.remove_hole,
        clean.clean,
        fft.ressample,
        fft.fft,
        fft.clean_up,
        window.compute_from_clean,
        synchro.synchro
    ]

reload_modules()

def main():
    for s in steps:
        s()
curr_step=0
def reset_step():
    global curr_step
    curr_step=0
def next_step():
    global curr_step
    steps[curr_step]()
    curr_step+=1
    
 

if __name__ == "__main__":
    pass#main()

