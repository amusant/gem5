#CROSS_COMPILE_DIR = /usr/local/bin
#*******************************************************
#compatibility mode for windows and linux
#*******************************************************
ARCH          ?= aarch64
CROSS_COMPILE ?= aarch64-none-elf-
test:= $(shell $(CROSS_COMPILE)-gcc.exe --version 2>/dev/null)
ifdef test
SUFFIX=.exe
$(info Windows toolchain found)
else
$(info Windows toolchain not found)
SUFFIX=
endif
#*******************************************************
#dependancies (program)
#*******************************************************
AS           = $(CROSS_COMPILE)as$(SUFFIX)
LD           = $(CROSS_COMPILE)ld$(SUFFIX)
CC           = $(CROSS_COMPILE)gcc$(SUFFIX)
CXX          = $(CROSS_COMPILE)g++$(SUFFIX)
CPP          = $(CROSS_COMPILE)cpp$(SUFFIX)
AR           = $(CROSS_COMPILE)ar$(SUFFIX)
NM           = $(CROSS_COMPILE)nm$(SUFFIX)
STRIP        = $(CROSS_COMPILE)strip$(SUFFIX)
OBJCOPY      = $(CROSS_COMPILE)objcopy$(SUFFIX)
OBJDUMP      = $(CROSS_COMPILE)objdump$(SUFFIX)
RANLIB      = $(CROSS_COMPILE)ranlib$(SUFFIX)
GDB     = $(CROSS_COMPILE)gdb$(SUFFIX)

LIB_DIR		 := $(realpath $(dir $(shell which $(CC)))/../$(patsubst %-,%,$(CROSS_COMPILE))/lib)

$(info $(LIB_DIR))
CP= cp
RM = rm
MV= mv
RMDIR= rmdir
MKDIR= mkdir


PWD=$(shell pwd)
GEM5 = build/ARM/gem5.opt
GEM5_DBG_CL:=$(GEM5_PATH)/$(GEM5)
GEM5_PATH?=$(realpath $(PWD)/../../../../)
GEM5_CL=$(GEM5_PATH)/$(GEM5)

QEMU=qemu-system-aarch64

#****************************************************************
#GEM environment
#****************************************************************
export PYTHONPATH = $(realpath $(PWD)/../../../common/configs/):$(realpath $(GEM5_PATH)/configs)
COMMON_SYSTEM=$(realpath $(PWD)/../../../common/system/arm/)
EXAMPLE_SYSTEM=$(realpath $(PWD))/system/arm

export M5_PATH = $(EXAMPLE_SYSTEM):$(COMMON_SYSTEM)
COMMON_DEFINE= 
ARM_BASE_DEFINE=			

#****************************************************************
#target
#****************************************************************
TARGET=bin/basic_kernel_example.elf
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
SRC_DIR = src $(filter %/, $(wildcard src/*/) $(wildcard src/*/*/) $(wildcard src/*/*/*/) $(wildcard src/*/*/*/*/))
INCLUDE_DIR=inc include $(addsuffix /include,$(LIB_DIR)) $(addsuffix /inc,$(LIB_DIR)) $(SRC_DIR)
SRC_LIST_C=$(foreach dir,$(SRC_DIR) ,$(wildcard $(dir)/*.c))
$(info $(SRC_DIR))
$(info $(SRC_LIST_C))
OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(SRC_LIST_C))) obj/boot.o
OBJ_LD_LIST= $(OBJ_LIST)
LNK_SCRIPT   = $(BASIC_KERNEL_DIR)/boot/boot_kernel.ld.S
COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))

#*********************************************************************
#micro kernel and core tools
#*********************************************************************
CPU_COUNT?=2
KERNEL_POSITION?=0x80000000
DTB_ADDR?=0x88000000UL
BOOTARGS?=-date '$(shell date)'
#***************************************************
#tunable flags
#***************************************************
KERNEL_DEFINE= -DKERNEL_POSITION=$(KERNEL_POSITION) \
			   -DDTB_ADDR=$(DTB_ADDR)

OPTI= -O2 -g
WARNING = -Wall
ARCH= -march=armv8-a -fPIC  -mcpu=cortex-a53 -mabi=lp64 -mstrict-align
#*****************************************************
#GEM5
#*****************************************************
CONFIG_FILE= arm_BM.py
GEM5_OPTIONS=-i -v
GEM5_DEBUG_FLAGS=--debug-flags=Exec,PMUVerbose,Faults,Arm,Cache,TLBVerbose,TLB
GEM5_RELEASE_FLAGS=--debug-flags=Exec
GEM5_QUIET_FLAGS=
CONFIG_OPTIONS_SOC=--full_system --caches --cpu=$(CPU_COUNT) --boot_args="$(BOOTARGS)" --cpu_type=TimingSimpleCPU
CONFIG_OPTIONS_KERNEL= --bootmem="boot_v2.arm64" --bin=$(TARGET)  $(CONFIG_OPTIONS_SOC)
CONFIG_OPTIONS_BAREMETAL= --bin=$(TARGET)  $(CONFIG_OPTIONS_SOC)
CONFIG_AUTO_OPTIONS=--auto --auto_exit
CONFIG_FILE_PATH=../../../common/configs/$(CONFIG_FILE)
FSPY_CL=--mem-size=2GB --mem-type=LPDDR3_1600_1x32\
  --enable-security-extensions --machine-type=VExpress_GEM5_V1 \
 --kernel=$(TARGET) \
 --cpu-clock=1GHz --sys-clock=1GHz \
 --caches \
  -n $(CPU_COUNT) --cpu-type=TimingSimpleCPU --disk-image=""
# --caches --l2cache 
#bootmem

#***************************************************************************
#GDB
#***************************************************************************
BOOT_SYMBOL_DIR=$(BASIC_KERNEL_DIR)
GDB_TARGET=remote localhost:7000
GDB_FLAGS= -ex 'set confirm off'  $(addprefix -ex 'dir ,$(addsuffix ',$(BOOT_SYMBOL_DIR)))\
	-ex 'set remote Z-packet on'
#***************************************************************************
#QEMU
#***************************************************************************
QEMU_FLAGS=-M raspi3 -dtb $(ORIGINAL_TEMPLATE_DIR)/system/arm/binaries/bcm2710-rpi-3-b-plus.dtb  -serial file:uart0.log -serial file:uart1.log  -nographic -D trace.log  -singlestep -d in_asm,exec,cpu #,mmu,exec,cpu
#***************************************************************************
#AUTO FLAGS
#***************************************************************************
DEFINE=$(KERNEL_DEFINE) $(COMMON_DEFINE) $(ARM_BASE_DEFINE)
INCLUDES=$(addprefix -I,$(INCLUDE_DIR)) 
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL $(INCLUDES) $(WARNING)
INCLUDE_LIB_DIR = $(addprefix -L,$(LIB_DIR))
LD_INCLUDE_LIB =    -Xlinker --start-group  $(addprefix -l,$(notdir $(LIBS))) -lc -Xlinker --end-group  -lgcc -lm 
LD_FLAGS = $(ARCH) $(INCLUDE_LIB_DIR) $(COMMON_DEFINE) -nostartfiles -nostdlib  -ffreestanding
LD_SCRIPT_FLAGS = -T$(LNK_SCRIPT)  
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
	
bootmem:
	$(MKDIR) -p $(EXAMPLE_SYSTEM)/binaries
	make -C $(BASIC_KERNEL_DIR)/boot BUILDDIR=$(EXAMPLE_SYSTEM)/binaries

#***************************************************************************				 
#gem5
#***************************************************************************
gem5:  $(TARGET) 
	$(GEM5_CL) $(GEM5_RELEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS_KERNEL) $(CONFIG_AUTO_OPTIONS)
gem5_q:  $(TARGET) 
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS_KERNEL) $(CONFIG_AUTO_OPTIONS)
gem5_d:  $(TARGET) 
	$(GEM5_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS_KERNEL) $(CONFIG_AUTO_OPTIONS)
gem5_dd:  $(TARGET) 
	$(GEM5_DBG_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_i:  $(TARGET) 
	$(GEM5_CL) -i $(CONFIG_FILE_PATH)  $(CONFIG_OPTIONS)
gem5_baremetal:  $(TARGET) 
	$(GEM5_CL)  $(GEM5_RELEASE_FLAGS) $(GEM5_PATH)/configs/example/fs.py $(FSPY_CL)
gem5_baremetal_help:  $(TARGET) 
	$(GEM5_CL) -i $(GEM5_RELEASE_FLAGS) $(GEM5_PATH)/configs/example/fs.py --help	
#**************************************************************************
#Gem5 gdb
#****************************************************************************
gem5_gdb:
	$(GDB) $(GDB_FLAGS) $(TARGET) -ex 'target $(GDB_TARGET)'
#***************************************************************************				 
#qemu
#***************************************************************************
_qemu_gdb: $(TARGET).raspi3
	gdb $(TARGET).raspi3 -ex target remote localhost:1234
qemu: $(TARGET).raspi3
	$(QEMU) $(QEMU_FLAGS) -kernel  $(TARGET).raspi3
qemu_img: $(TARGET).raspi3
	$(QEMU) $(QEMU_FLAGS) -kernel  bin/kernel8.img 
qemu_d:
	$(QEMU) -s -S $(QEMU_FLAGS) -kernel  $(TARGET).raspi3
qemu_gdb:
	$(GDB) $(TARGET).raspi3 -ex 'target remote localhost:1234'
	
#************************************
#building target excecutable
#************************************
$(TARGET): $(OBJ_LIST) $(COMMON_DEP) $(LIB_LIST)
	$(MKDIR) -p bin
	$(CPP) $(LNK_SCRIPT) -DBASE_ADDRESS=GEM5_BADDR -DGEM5_BOOT -DINCLUDE_DBG | grep -v "^#">bin/tmp.lds
	$(CC) -Xlinker -Tbin/tmp.lds $(LD_FLAGS) -o $@  $(OBJ_LD_LIST) $(LD_INCLUDE_LIB)


$(TARGET).raspi3 : $(OBJ_LIST) $(COMMON_DEP) $(LIB_LIST)
	$(MKDIR) -p bin
	$(CPP) $(LNK_SCRIPT) -DBASE_ADDRESS=RASPI_BADDR | grep -v "^#"> bin/tmp.lds
	$(CC) -Xlinker -Tbin/tmp.lds $(LD_FLAGS) -o $@  $(OBJ_LD_LIST) $(LD_INCLUDE_LIB)
	$(RM) bin/tmp.lds
	$(OBJCOPY) -O binary $@ $@.bin
	$(CP) $@.bin bin/kernel8.img

$(GEM5_CL):
	scons -C ../../../../$(GEM5) -j10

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
obj/%.o: src/%.c $(COMMON_DEP) $(LIB_LIST)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 


clean_obj/%.o: 
	$(RM) -f $(subst clean_, ,$@)
clean_bin/%: 
	$(RM) -f $(subst clean_, ,$@)
clean: 
	$(RM) -fr bin
	$(RM) -fr obj
	$(RM) -fr m5out

