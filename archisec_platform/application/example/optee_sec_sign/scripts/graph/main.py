import sys
sys.path.append("scripts/graph")
import extract 
import  window 
import fft
import clean 
import importlib
import synchro
import raw
def reload_module():
    global steps
    importlib.reload(clean)
    importlib.reload(extract)
    importlib.reload(fft)
    importlib.reload(window)
    importlib.reload(synchro)
    importlib.reload(raw)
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

reload_module()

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

