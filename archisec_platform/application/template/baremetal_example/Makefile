#CROSS_COMPILE_DIR = /usr/local/bin
#*******************************************************
#compatibility mode for windows and linux
#*******************************************************
ARCH          ?= aarch64
CROSS_COMPILE ?= aarch64-none-elf
test:= $(shell $(CROSS_COMPILE)-gcc.exe --version 2>/dev/null)
ifdef test
SUFFIX=.exe
$(info Windows toolchain found)
else
$(info Windows toolchain not found)
SUFFIX=
endif
#*******************************************************
#dependancies
#*******************************************************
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


#****************************************************************
#GEM environment
#****************************************************************
export PYTHONPATH = $(realpath $(PWD)/../../../common/configs/):$(realpath $(PWD)/../../../../configs)
COMMON_SYSTEM=$(realpath $(PWD)/../../../common/system/arm/)
EXAMPLE_SYSTEM=$(realpath $(PWD)/system/)

export M5_PATH = $(COMMON_SYSTEM):$(EXAMPLE_SYSTEM)
COMMON_DEFINE= 
ARM_BASE_DEFINE=			

#****************************************************************
#target
#****************************************************************
TARGET=bin/basic_kernel_example.bin
ORIGINAL_TEMPLATE_DIR=../../template/baremetal_example/
#****************************************************************
#library
#****************************************************************
LIBS = basic_kernel/aarch64_basic_kernel
BASIC_KERNEL_DIR= ../../lib/basic_kernel
#****************************************************************
#dir/objects names
#****************************************************************
LIB_DIR:=$(LIB_DIR) $(wildcard ../../lib/*)
LIB_LIST=$(addsuffix .a,$(addprefix lib/,$(LIBS)))
INCLUDE_DIR=inc include $(addsuffix /include,$(LIB_DIR)) $(addsuffix /inc,$(LIB_DIR))
SRC_LIST_C=$(wildcard src/*.c) $(wildcard src/*/*.c) $(wildcard src/*/*/*.c) $(wildcard src/*/*/*/*.c)
OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(SRC_LIST_C))) obj/boot.o
OBJ_LD_LIST= $(OBJ_LIST)
LNK_SCRIPT   = $(BASIC_KERNEL_DIR)/boot/boot.ld
COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))

#*********************************************************************
#micro kernel and core tools
#*********************************************************************
ifndef CPU_COUNT
CPU_COUNT=2
endif
KERNEL_POSITION=0x80000000
DTB_ADDR=0x88000000UL
ifndef BOOTARGS
BOOTARGS=-date '$(shell date)'
endif
#***************************************************
#tunable flags
#***************************************************
KERNEL_DEFINE= -DKERNEL_POSITION=$(KERNEL_POSITION) \
			   -DDTB_ADDR=$(DTB_ADDR)

OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a
#*****************************************************
#GEM5
#*****************************************************
CONFIG_FILE= arm_BM.py

GEM5_OPTIONS=-i -v
GEM5_DEBUG_FLAGS=--debug-flags=Exec,PMUVerbose,Faults,Arm,Cache,TLBVerbose,TLB
GEM5_RELEASE_FLAGS=--debug-flags=Exec
GEM5_QUIET_FLAGS=
CONFIG_OPTIONS= --bin=$(TARGET)  --full_system --caches --cpu=$(CPU_COUNT) --boot_args="$(BOOTARGS)"
CONFIG_AUTO_OPTIONS=--auto --auto_exit
CONFIG_FILE_PATH=../../../common/configs/$(CONFIG_FILE)
FSPY_CL=--mem-size=8GB --enable-security-extensions --arm-iset=aarch64 --machine-type=VExpress_GEM5_V2 --kernel=$(TARGET)  --bootloader=$(TARGET) -n $(CPU_COUNT) --cpu-type=DerivO3CPU --caches --l2cache --disk-image=/home/users/forcioli/HomeUsers/linaro-minimal-aarch64.img 
#***************************************************************************
#AUTO FLAGS
#***************************************************************************
DEFINE=$(KERNEL_DEFINE) $(COMMON_DEFINE) $(ARM_BASE_DEFINE)
INCLUDES=$(addprefix -I,$(INCLUDE_DIR)) 
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL $(INCLUDES) $(WARNING)
INCLUDE_LIB_DIR = $(addprefix -L,$(LIB_DIR))
INCLUDE_LIB =    -Xlinker --start-group  $(addprefix -l,$(notdir $(LIBS))) -lc -Xlinker --end-group -lm -lgcc
LD_FLAGS = $(INCLUDE_LIB_DIR) $(COMMON_DEFINE) -nostartfiles -fPIC -nostdlib -static -Xlinker -T$(LNK_SCRIPT) 
#***************************************************************************				 
#rules	
#***************************************************************************
.PHONY: lib lib/%.a phony_rule clean gem5_export update_makefile

default: $(TARGET)

empty:
all: $(OBJ_LIST) $(TARGET)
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
#gem5
#***************************************************************************

gem5:  $(TARGET) gem5_export
	$(GEM5_CL) $(GEM5_RELEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_q:  $(TARGET) gem5_export
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_d:  $(TARGET) gem5_export
	$(GEM5_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_dd:  $(TARGET) gem5_export
	$(GEM5_DBG_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_i:  $(TARGET) gem5_export
	$(GEM5_CL) -i $(CONFIG_FILE_PATH)  $(CONFIG_OPTIONS)
gem5_baremetal:  $(TARGET) gem5_export
	$(GEM5_CL) -i $(GEM5_RELEASE_FLAGS) $(GEM5_PATH)/configs/example/fs.py $(FSPY_CL)

#************************************
#building target excecutable
#************************************
$(TARGET): $(OBJ_LIST) $(COMMON_DEP) $(LIB_LIST)
	$(MKDIR) -p bin
	$(CC) $(LD_FLAGS) -o $@  $(OBJ_LD_LIST) $(INCLUDE_LIB)

$(GEM5_CL):
	scons -C ../../../../ $(GEM5) -j10

lib: $(LIB_LIST) $(COMMON_DEP)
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


clean_obj/%.o: 
	$(RM) -f $(subst clean_, ,$@)
clean_bin/%: 
	$(RM) -f $(subst clean_, ,$@)
clean: 
	$(RM) -fr bin
	$(RM) -fr obj
	$(RM) m5out

