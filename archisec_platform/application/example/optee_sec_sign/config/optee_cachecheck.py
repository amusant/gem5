#This file only gole is to check and log 

victims= []
import re

def compute_index(vic,size,assoc):
    id_size=asize/assoc
    id_size_msk=id_size-1
    return (vic&id_size_msk)

def dump_and_filter_cache(cache):
    size=cache.size
    assoc=cache.assoc
    ids=list(set([compute_index(v,size,assoc) for v in victims]))
    tags=cache.dumpCacheTags()
    id_regexps=[re.compile("^.+set:"+hex(id)+".+$") for id in ids]
    tag_list=tags.split("\n")
    ms=[r() for l in tag_list]
    m=[re.search("^.+set: 0x35 .+$",l) for l in a]
    
    file=open("res/tag.test","w+")
    file.write(tags)
    file.close()
