#This file only goal is to check and log cache entry
import re
import m5
victims= [
    0x6062740,
    0x6063080,
    0x6063180,
]
default_prime_set=[]
uart_file=m5.options.outdir+"/"+"system.realview.uart2.device"

def extract_info_from_uart(path):
    global victims,default_prime_set
    victims=[]
    default_prime_set=[]
    try:
        file=open(path,"r")
        for l in file.readlines():
            m=re.search("^vic=([a-f|\d]*),victim_index=0x[a-f|\d]* ,step=0x[a-f|\d]*",l)
            if m:
                victims.append(int(m.group(1),16))
            m=re.search("addr@[a-f|\d]*=>phy=([a-f|\d]*),off=0x[a-f|\d]*,index=0x[a-f|\d]*",l)
            if m:
                default_prime_set.append("0x"+m.group(1))
        print(victims)
        print(default_prime_set)
    except:
        print("error in uart file extraction")

def printToGdb(root,msg):
    root.system.workload.sendToGdb(msg)

def compute_index(vic,size,assoc,line=64):
    id_size=int(size)//int(assoc)
    id_size_msk=id_size-1
    return ((vic&id_size_msk)//line)

def cachedump_filter(cache):
    global victims,default_prime_set
    size=cache.size
    assoc=cache.assoc
    ids=list(set([compute_index(v,size,assoc) for v in victims]))
    print(ids)
    tags=cache.dumpCacheTags()
    id_regexps=[re.compile("^.+set: "+hex(id)+".+$") for id in ids]
    tag_list=tags.split("\n")
    #ms=[[r(l) for l in tag_list]
    #m=[re.search("^.+set: 0x35 .+$",l) for l in a]
    ms=[[r.match(l) for l in tag_list] for r in id_regexps]
    m_valid=[m for m in sum(ms,[]) if m]
    valid_tags=[m[0] for m in m_valid]
    #file=open("res/tag.test","w+")
    #file.write(tags)
    #file.close()
    return valid_tags


def callibrate_cachecheck(cache,root):
    global victims,default_prime_set
    global prime_tags
    try: prime_tags
    except: 
        extract_info_from_uart(uart_file)
        prime_tags=default_prime_set[::]
        
    valid_tags=cachedump_filter(cache)
    regexp=re.compile("Addr: (0x+[a-f|\d]+)")
    
    new_prime_tags=[]
    printToGdb(root,"Cache callibrate:")
    identical_pref=None
    last_identical_char=0
    for t in valid_tags:
        m=regexp.search(t)
        if m:
            new_prime_tags.append(m.group(1))
            line=m.group(1)# type: str
            if type(identical_pref)==type(None):
                identical_pref=line
                last_identical_char=len(line)
            else:
                for i in range(last_identical_char):
                    if line[i]!=identical_pref[i]:
                        last_identical_char=i
                        break
    c=0
    if type(identical_pref)==type(None):
        identical_pref=""
        last_identical_char=0
    printToGdb(root,f"pref:{identical_pref[:last_identical_char]}\n")
    
    for t in new_prime_tags:
        msg="N:" if t not in prime_tags else ""
        if not t in default_prime_set:
            msg+="!"
        printToGdb(root,f"{msg}{t} ")
        c+=1
        if c%4==0:
            printToGdb(root,"\n")
    
    prime_tags=new_prime_tags
    
    
def cachecheck(cache,root):
    global victims,default_prime_set
    printToGdb(root,"Cache check: \n")
    global prime_tags
    valid_tags=cachedump_filter(cache)
    found=False
    for t in valid_tags:
        found=False
        for a in prime_tags:
            if a in t:
                found=True
                break
        if not found:
            is_victim=bool(sum([hex(v) in t for v in victims],False))
            if is_victim:
                printToGdb(root,"V>"+t[1:]+"\n")
            else:
                printToGdb(root,"F>"+t[1:]+"\n")

def dump_and_filter_cache(cache,root):
    valid_tags=cachedump_filter(cache)
    print("Dump Cache victims found : ",len(valid_tags))
    for t in valid_tags:
        #print(t)
        out=t+"\n"
        printToGdb(root,out)
        
    
def dump_cache(cache,root):
    tags=cache.dumpCacheTags()
    printToGdb(root,tags)
        