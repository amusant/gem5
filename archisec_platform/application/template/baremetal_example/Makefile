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
RM = rm
MKDIR= mkdir
PWD=$(shell pwd)
GEM5 = build/ARM/gem5.opt
GEM5_DBG_CL:=$(GEM5_PATH)/$(GEM5)
GEM5_PATH=$(PWD)/../../../../
GEM5_CL=$(GEM5_PATH)/$(GEM5)


CONFIG_FILE= arm_BM.py
LNK_SCRIPT   = boot/boot.ld
export PYTHONPATH=$(PWD)/../../../common/configs/:$(PWD)/../../../../configs

COMMON_DEFINE= 

ARM_BASE_DEFINE=-DUART0_BASE=0x1c090000 -DUART1_BASE=0x1c0a0000 \
				-DUART2_BASE=0x1c0b0000 -DUART3_BASE=0x1c0c0000 \
				-DSYSREGS_BASE=0x1c010000 -DPHYS_OFFSET=0x80000000\
				-DGIC_DIST_BASE=0x2c000000 \
				-DGIC_REDIST_BASE=0x2c010000 \
				-Dmbox=0x8000fff8 -Ddtb=0x80000100 \
				-DGICV3 

BOOT_FLAGS = 
		







#****************************************************************
#dir object names and target
#****************************************************************
INCLUDE_DIR=inc include $(addsuffix /include,$(LIB_DIR))
SRC_LIST_C=$(wildcard src/*.c) $(wildcard src/*/*.c)
OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(SRC_LIST_C))) obj/boot.o
LIBS = basic_kernel/aarch64_basic_kernel
LIB_DIR= $(wildcard ../../lib/*)
LIB_LIST=$(addsuffix .a,$(addprefix lib/,$(LIBS)))
OBJ_LD_LIST= $(OBJ_LIST)

TARGET=bin/basic_kernel_example.bin
COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))

#*********************************************************************
#micro kernel and core tools
#*********************************************************************
ifndef CPU_COUNT
CPU_COUNT=8
endif
RAM_BASE_ADDRESS=0x80000000


#***************************************************
#tunable flags
#***************************************************
KERNEL_DEFINE= -DRAM_START_ADRESS=$(RAM_BASE_ADDRESS) \
			   -DCPU_COUNT=$(CPU_COUNT) -DFAST_BOOT=$(FAST_BOOT)\
			   -DNO_PREFETCH_BEFORE_BOOT=$(NO_PREFETCH_BEFORE_BOOT)

OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a
GEM5_OPTIONS=-i -v
GEM5_DEBUG_FLAGS=--debug-flags=Exec,PMUVerbose,Faults,Arm#,TLBVerbose,TLB
GEM5_RELAEASE_FLAGS=--debug-flags=Exec
CONFIG_OPTIONS= --bin=$(TARGET)  --full_system --caches --cpu=$(CPU_COUNT) 
CONFIG_AUTO_OPTIONS=--auto --auto_exit
CONFIG_FILE_PATH=../../../common/configs/$(CONFIG_FILE)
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
.PHONY: lib lib/%.a phony_rule clean gem5_export

default: bin/basic_kernel_example.bin

empty:
all: $(OBJ_LIST) bin/basic_kernel_example.bin




gem5:  $(TARGET) gem5_export
	$(GEM5_CL) $(GEM5_RELAEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_d:  $(TARGET) gem5_export
	$(GEM5_DBG_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_i: gem5_export
	$(GEM5_CL) -i $(CONFIG_FILE_PATH)  $(CONFIG_OPTIONS)
gem5_baremetal: gem5_export
	$(GEM5_CL) -i $(GEM5_RELAEASE_FLAGS) $(GEM5_PATH)/configs/example/arm/baremetal.py --kernel=$(TARGET) --num-cores=$(CPU_COUNT) --cpu=hpi --disk-image=/cal/homes/forcioli/gem5/archisec_examples/systems/armv8/linaro-minimal-aarch64.img

	


#************************************
#building target excecutable
#************************************
$(TARGET): $(OBJ_LIST) $(COMMON_DEP) $(LIB_LIST)
	$(CC) $(LD_FLAGS) -o $@  $(OBJ_LD_LIST) $(INCLUDE_LIB)

$(GEM5_CL):
	scons -C ../../../../ $(GEM5) -j10

lib: $(LIB_LIST) $(COMMON_DEP)
#**********************************************
#object files
#**********************************************
lib/%.a: phony_rule
	$(MAKE) -C ../../$(dir $@)
	
obj/%.o: boot/%.S $(COMMON_DEP)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
obj/%.o: boot/%.c $(COMMON_DEP)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
obj/%.o: src/%.c $(COMMON_DEP)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 


clean_obj/%.o: 
	$(RM) -f $(subst clean_, ,$@)
clean_bin/%: 
	$(RM) -f $(subst clean_, ,$@)
clean: $(addprefix clean_,$(OBJ_LIST)) $(addprefix clean_,$(wildcard bin/*))