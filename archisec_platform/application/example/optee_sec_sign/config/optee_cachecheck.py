#This file only gole is to check and log 

victims= [
    0x6062740,
    0x6063080,
    0x6063180,
]

import re

def printToGdb(root,msg):
    root.system.workload.sendToGdb(msg)

def compute_index(vic,size,assoc,line=64):
    id_size=int(size)//int(assoc)
    id_size_msk=id_size-1
    return ((vic&id_size_msk)//line)

def cachedump_filter(cache):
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
    global prime_tags
    valid_tags=cachedump_filter(cache)
    regexp=re.compile("Addr: (0x+[a-f|\d]+)")
    try: prime_tags
    except: prime_tags=[]
    new_prime_tags=[]
    printToGdb(root,"Cache callibrate: \n")
    for t in valid_tags:
        m=regexp.search(t)
        if m:
            new_prime_tags.append(m.group(1))
    c=0
    for t in new_prime_tags:
        msg="NEW:" if t not in prime_tags else ""
        printToGdb(root,f"{msg}{t} ")
        c+=1
        if c%4==0:
            printToGdb(root,"\n")
    
    prime_tags=new_prime_tags
    
    
def cachecheck(cache,root):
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
        print(t)
        out=t+"\n"
        printToGdb(root,out)
        
    
