#CROSS_COMPILE_DIR = /usr/local/bin
#*******************************************************
#compatibility mode for windows and linux
#*******************************************************
ARCH          ?= aarch64
CROSS_COMPILE ?= aarch64-none-linux-gnu
test:= $(shell $(CROSS_COMPILE)-gcc.exe --version 2>/dev/null)
ifdef test
SUFFIX=.exe
$(info Windows toolchain found)
else
$(info Windows toolchain not found)
SUFFIX=
endif
#
#runable
AS           = $(CROSS_COMPILE)-as$(SUFFIX)
LD           = $(CROSS_COMPILE)-ld$(SUFFIX)
CC           = $(CROSS_COMPILE)-gcc$(SUFFIX)
CXX          = $(CROSS_COMPILE)-g++$(SUFFIX)
CPP          = $(CROSS_COMPILE)-cpp$(SUFFIX)
AR           = $(CROSS_COMPILE)-ar$(SUFFIX)
NM           = $(CROSS_COMPILE)-nm$(SUFFIX)
STRIP        = $(CROSS_COMPILE)-strip$(SUFFIX)
OBJCOPY      = $(CROSS_COMPILE)-objcopy$(SUFFIX)
OBJDUMP      = $(CROSS_COMPILE)-objdump$(SUFFIX)
RANLIB      = $(CROSS_COMPILE)-ranlib$(SUFFIX)
LIB_DIR		 = $(CROSS_COMPILE)/lib

CP= cp
RM = rm
MV= mv
RMDIR= rmdir
MKDIR= mkdir


PWD=$(shell pwd)
GEM5 = build/ARM/gem5.opt
GEM5_DBG_CL:=$(GEM5_PATH)/$(GEM5)
GEM5_PATH=$(PWD)/../../../../
GEM5_CL=$(GEM5_PATH)/$(GEM5)




export PYTHONPATH = $(realpath $(PWD)/../../../common/configs/):$(realpath $(PWD)/../../../../configs)
COMMON_SYSTEM=$(realpath $(PWD)/../../../common/system/arm/)
EXAMPLE_SYSTEM=$(realpath $(PWD)/system/)

export M5_PATH = $(COMMON_SYSTEM):$(EXAMPLE_SYSTEM)
COMMON_DEFINE = 
ARM_BASE_DEFINE =			

		







#****************************************************************
#targets
#****************************************************************
TARGET=bin/main
TARGET_DISK=mounted_disk.img
ORIGINAL_TEMPLATE_DIR=../../template/linux_on_aarch64/
#****************************************************************
#LIBS & DISKS
#****************************************************************
LIBS = #no libs
ROOT_DISK = aarch64-ubuntu-trusty-headless.img
#****************************************************************
#src dir & object
#****************************************************************

LIB_DIR:=$(LIB_DIR) $(wildcard ../../lib/*)
LIB_LIST=$(addsuffix .a,$(addprefix lib/,$(LIBS)))
INCLUDE_DIR=inc include $(addsuffix /include,$(LIB_DIR)) $(addsuffix /inc,$(LIB_DIR))
SRC_LIST_C=$(wildcard src/*.c) $(wildcard src/*/*.c) $(wildcard src/*/*/*.c) $(wildcard src/*/*/*/*.c)
OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(SRC_LIST_C)))
OBJ_LD_LIST= $(OBJ_LIST)
COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))
#*********************************************************************
#folder structure
#*********************************************************************
$(shell $(MKDIR) -p bin)
#*********************************************************************
#images directory
#*********************************************************************
TARGET_DISKS_DIR=mnt
TARGET_DISKS_MNT=$(TARGET_DISKS_DIR)_mnt
#*********************************************************************
#User configuration 
#*********************************************************************
ifndef CPU_COUNT
CPU_COUNT=1
endif

#***************************************************
#tunable flags
#***************************************************
OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a
#*****************************************************
#GEM5
#*****************************************************
CONFIG_FILE=example/fs.py
GEM5_OPTIONS= -v
GEM5_DEBUG_FLAGS=-i --debug-flags=Exec,PMUVerbose,Faults,Arm,Cache,TLBVerbose,TLB
GEM5_RELEASE_FLAGS=--debug-flags=Exec
GEM5_QUIET_FLAGS=
CONFIG_CPUS_OPTIONS= --l2cache --caches --cpu-type=HPI --num-cpus=$(CPU_COUNT) --cpu-clock=1GHz
CONFIG_MEM_OPTIONS=--mem-size=2GB --mem-type=LPDDR3_1600_1x32
CONFIG_OPTIONS= --kernel=vmlinux --machine-type=VExpress_GEM5_V1 \
				--command-line="console=ttyAMA0 norandmaps ro root=/dev/sda1" \
				$(CONFIG_CPUS_OPTIONS) $(CONFIG_MEM_OPTIONS)\
				--sys-clock=1GHz\
				--disk-image=$(ROOT_DISK) --disk-image=./$(TARGET_DISK)
ifeq (,$(wildcard m5out/cpt.*))
	CONFIG_AUTO_OPTIONS= --script=bash.rcS 
else
	CONFIG_AUTO_OPTIONS= --script=bash.rcS --checkpoint-restore=1
endif
CONFIG_FILE_PATH=$(GEM5_PATH)/configs/$(CONFIG_FILE)
CHECKPOINT_DIR=$(wildcard m5out/cpt.*)
#***************************************************************************
#AUTO FLAGS
#***************************************************************************
DEFINE= $(KERNEL_DEFINE) $(COMMON_DEFINE) $(ARM_BASE_DEFINE)
INCLUDES=$(addprefix -I,$(INCLUDE_DIR)) 
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL $(INCLUDES) $(WARNING)
INCLUDE_LIB_DIR = $(addprefix -L,$(LIB_DIR))
INCLUDE_LIB =    -Xlinker --start-group  $(addprefix -l,$(notdir $(LIBS))) -lc -Xlinker --end-group -lm -lgcc
LD_FLAGS = $(INCLUDE_LIB_DIR) $(COMMON_DEFINE)
#***************************************************************************				 
#rules	
#***************************************************************************
.PHONY: lib lib/%.a phony_rule clean gem5_export update_makefile

default: $(TARGET) $(TARGET_DISK)

empty:
all: $(OBJ_LIST) $(TARGET) $(TARGET_DISK)
#rool for updating makefile
update_makefile:
ifeq ($(PWD),$(realpath $(PWD)/$(ORIGINAL_TEMPLATE_DIR)))
		$(info original directory)
else
		$(info updating)
		$(MV) -f $(PWD)/Makefile $(PWD)/Makefile.old
		$(CP) -f $(PWD)/$(ORIGINAL_TEMPLATE_DIR)/Makefile $(PWD)/Makefile
endif
#***************************************************************************				 
#terminal
#***************************************************************************
terminal:
	telnet localhost 3456
#***************************************************************************				 
#gem5
#***************************************************************************

gem5:  $(TARGET_DISK) gem5_export 
	$(GEM5_CL) $(GEM5_RELEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_q:  $(TARGET_DISK) gem5_export 
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_d:  $(TARGET_DISK) gem5_export 
	$(GEM5_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_dd:  $(TARGET_DISK) gem5_export 
	$(GEM5_DBG_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_i: $(TARGET_DISK) gem5_export 
	$(GEM5_CL) -i $(CONFIG_FILE_PATH)  $(CONFIG_OPTIONS)
gem5_h:
	$(GEM5_CL) $(CONFIG_FILE_PATH) --help
gem5_cl:
	$(GEM5_CL) $(CONFIG_FILE_PATH) $(CL)
#************************************.
#building target excecutable (the mounted-copy is automatically rename main)
#************************************
$(TARGET): $(OBJ_LIST) $(COMMON_DEP) $(LIB_LIST)
	$(CC) $(LD_FLAGS) -o $@  $(OBJ_LD_LIST) $(INCLUDE_LIB)
	$(MKDIR) -p $(TARGET_DISKS_DIR)
	$(CP) $(TARGET) $(TARGET_DISKS_DIR)/main

$(TARGET_DISK): $(TARGET) $(wildcard $(TARGET_DISKS_DIR)/*) Makefile 
	$(MAKE) update_disk
$(GEM5_CL):
	scons -C ../../../../ $(GEM5) -j10

lib: $(LIB_LIST) $(COMMON_DEP)
#************************************
#image (only compatible with linux and guestmount/guestfish)
#************************************
create_image:
ifeq (,$(wildcard $(TARGET_DISK)))
	dd if=/dev/zero of=$(TARGET_DISK) bs=1024 count=768000
	guestfish add $(TARGET_DISK) : run : mkfs ext2 /dev/sda
endif
	
mount_image:
	$(MKDIR) -p $(TARGET_DISKS_MNT)
	guestmount -a $(TARGET_DISK) -m /dev/sda $(TARGET_DISKS_MNT) 
copy_to_disk:
	$(CP) -r $(TARGET_DISKS_DIR)/. $(TARGET_DISKS_MNT)/
unmount_image:
	guestunmount $(realpath $(TARGET_DISKS_MNT))
	$(RMDIR) $(TARGET_DISKS_MNT)
delete_image:
	$(RM) $(TARGET_DISK)
update_disk: create_image mount_image copy_to_disk unmount_image

#**********************************************
#object files
#**********************************************
lib/%.a: phony_rule
	$(MAKE) -C ../../$(dir $@)
	
obj/%.o: $(BASIC_KERNEL_DIR)/boot/%.S $(COMMON_DEP)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
obj/%.o: $(BASIC_KERNEL_DIR)/boot/%.c $(COMMON_DEP)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
obj/%.o: src/%.c $(COMMON_DEP)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
#**********************************************
#cleaning
#**********************************************

clean_obj/%.o: 
	$(RM) -f $(subst clean_, ,$@)
clean_bin/%: 
	$(RM) -f $(subst clean_, ,$@)
clean_m5out:
	$(RM) -fr m5out
clean:
	$(RM) -fr bin
	$(RM) -fr obj
	$(RM) -fr m5out
	$(RM) -f $(TARGET_DISK)
	$(RM) -fr mnt

