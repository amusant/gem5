import re

r_i=re.compile("i=>.* = (\d+)")
r_sw=re.compile("start window=>.+ = (\d+)")
r_ew=re.compile("end window=>.+ = (\d+)")
r_wbit=re.compile("wbits=.+ = (\d+)")
sw_list=[]
sw_list_info=[]
ew_list=[]
ew_list_info=[]
next_list_for_i=None
with open("res/gdb5.txt") as f:
    for l in f.readlines():
        m=r_i.match(l)
        if(m):
            print("i>",m.group(1))
            if type(next_list_for_i)==type([]):
                next_list_for_i.append(int(m.group(1)))
        m=r_sw.match(l)
        if(m):
            print("sw>",m.group(1))
            sw_list_info.append(int(m.group(1)))
            next_list_for_i=sw_list
        m=r_ew.match(l)
        if(m):
            print("ew>",m.group(1))
            next_list_for_i=ew_list
            ew_list_info.append([int(m.group(1))])

        m=r_wbit.match(l)
        if(m):
            print("wbits>",m.group(1))
            ew_list_info[-1].append(int(m.group(1)))

print(sw_list)
print(ew_list)
