import os
import shutil
import extract
def copy(src,n,allow_overwrite=False):
    outputfile_name=f"res/output{n}.log"
    gdb_name=f"res/gdb{n}.log"
    source_outputname=f"m5out/{src}/output.log"
    if not allow_overwrite:
        if os.path.exists(outputfile_name):
            print(outputfile_name,"(destination) already exists")
            return False
        if os.path.exists(gdb_name):
            print(gdb_name,"(destination) already exists")
            return False
    else:
        print("overwrite is allowed!!!")
    if not os.path.exists(source_outputname):
        print(source_outputname,"(source) doesn't exist")
        return False
    if not os.path.exists("gdb.log"):
        print("gdb.log doesn't exist")
        return False
    shutil.copy("gdb.log",gdb_name)
    print("copied gdb.log to",gdb_name)
    shutil.copy(source_outputname,outputfile_name)
    print("copied",source_outputname,"to",outputfile_name)
    return True

def copy_upd(src,n):
    copy(src,n)
    extract.override_files(str(n))
    
def copy_upd_OW(src,n):
    copy(src,n,True)
    extract.override_files(str(n))