#This file only gole is to check and log 

victims= [
    0x6061b40,
    0x6062440,
    0x6062540,
]

import re

def compute_index(vic,size,assoc,line=64):
    id_size=int(size)//int(assoc)
    id_size_msk=id_size-1
    return ((vic&id_size_msk)//line)

def dump_and_filter_cache(cache,root):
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
    
    file=open("res/tag.test","w+")
    file.write(tags)
    file.close()
    print("Dump Cache victims found : ",len(valid_tags))
    for t in valid_tags:
        print(t)
        out=t+"\n"
        root.system.workload.sendToGdb(out)
        
    
