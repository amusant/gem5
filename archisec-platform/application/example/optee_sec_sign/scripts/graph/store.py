import os
import shutil
import extract
GDB_FILE="attack_gdb.log"

def copy(src,n,allow_overwrite=False):
    outputfile_name=f"res/output{n}.log"
    gdb_name=f"res/gdb{n}.log"
    source_outputname=f"m5out/{src}/output.log"
    source_gdbname=f"m5out/{src}/attack_gdb.log"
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
    if not os.path.exists(source_gdbname):
        print(source_gdbname,"doesn't exist")
        return False
    shutil.copy(source_gdbname,gdb_name)
    print("copied",source_gdbname,"to",gdb_name)
    shutil.copy(source_outputname,outputfile_name)
    print("copied",source_outputname,"to",outputfile_name)
    return True

def copy_upd(src,n):
    copy(src,n)
    extract.select_files(str(n))
    
def copy_upd_OW(src,n):
    copy(src,n,True)
    extract.select_files(str(n))