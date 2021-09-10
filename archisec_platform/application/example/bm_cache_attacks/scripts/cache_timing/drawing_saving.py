import re
import numpy as np
import matplotlib.pyplot as plt
from matplotlib import cm
from matplotlib.colors import ListedColormap, LinearSegmentedColormap
import matplotlib.ticker as ticker
plt.switch_backend('agg')


def draw_pw_success_matrix(args,pws=None,s_matr=None,cpus=None,result=None):
    if(pws is None or s_matr is None or cpus is None or result is None):
        result=[]
        pws=[]
        cpus=[]
        s_matr=restore_full_result(cpus,result,pws)
    
    print(s_matr)
    print(pws)
    print(result)
    t_matr=0
    if(s_matr.shape[0]==len(pws)):
        t_matr=s_matr
    else:
        t_matr=s_matr.transpose()
    fig_pw,ax=plt.subplots(1,1)
    top = cm.get_cmap('Oranges_r', 128)
    bottom = cm.get_cmap('Blues', 128)  
    newcolors = np.vstack((top(np.linspace(0, 1, 128)),
                        bottom(np.linspace(0, 1, 128))))
    newcmp = ListedColormap(newcolors, name='OrangeBlue')
    plt.imshow(t_matr,interpolation='none',vmin=0, vmax=1, aspect='equal',cmap=newcmp)
    ax.set_xticklabels(cpus)
    ax.set_xticks([i for i in range(len(cpus))])
    ax.set_yticklabels([hex(p)for p in pws])
    ax.set_yticks([i for i in range(len(pws))])
    plt.xlabel("number of cpu")
    plt.ylabel("passwords")
    plt.title("atc="+str(args.average_trace_count))
    plt.tight_layout()  
    fig_pw.savefig("res/"+str(args.average_trace_count)+"_pw_succes_mattrix.png")
    plt.close(fig_pw)

    print("cpus=",cpus)
    print("result=",result)

    fig=plt.figure(2)
    plt.plot(cpus,result)
    plt.xlabel("number of cpu")
    plt.ylabel("success rate")
    plt.title("atc="+str(args.average_trace_count))
    plt.tight_layout()
    fig.savefig("res/"+str(args.average_trace_count)+"_success_rate.png")
    plt.close(fig)

def restore_full_result(cpus,result,pws):
    s_matr=[]
    with open("res/full_result.txt","r") as result_f:
        lines=result_f.readlines()
        t=lines[0].rstrip().split(";")[1:-1]
        cpus=[int(a) for a in t]
        for l in lines[1:]:
            t=l.rstrip().split(";")
            pws.append(int(t[0]))
            s_matr.append([int(a)==1 for a in t[1:-1]])
    s_matr=np.array(s_matr)
    for c in s_matr.T:
        result.append(sum(c)/len(c))
    return s_matr

def write_full_result(pws,cpus,pw_result):
    with open("res/full_result.txt","w") as full_res_file:
            full_res_file.write(";")
            for c in cpus:
                full_res_file.write(str(c))
                full_res_file.write(";")
            full_res_file.write("\n")
            for i in range(len(pws)):
                full_res_file.write(str(pws[i]))
                full_res_file.write(";")
                for j in range(len(cpus)):
                    full_res_file.write(str(int(pw_result[j][i])))
                    full_res_file.write(";")
                full_res_file.write("\n")

def save_passwords(pw_set):
    with open("res/pws","w") as PW_file:
        for pw in pw_set:
            PW_file.write(str(pw)+";")
    
    output=open("res/output.txt","w")
    output.write("PWS=")
    for pw in pw_set:
            output.write(str(pw)+";")
    output.write("\n")
    output.close()

def save_password(pw):
    PW_file=open("res/pw","w")
    PW.write(str(pw))
    PW_file.close()
    return pw
def restore_password():
    PW_file=open("res/pw")
    pw=int(PW_file.read())
    PW_file.close()
    return pw


def restore_passwords():
    with open("res/output.txt","r") as output_f:
        for l in output_f.readlines():
            m=re.search(r"^PWS=([\d;]+)",l)
            if(m):
                pw_set=[int(a) for a in m.group(1).rstrip().split(";")[:-1]]
    return pw_set
    
    