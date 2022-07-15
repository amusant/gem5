#*******************************************************
#compatibility mode for windows and linux
#*******************************************************
ARCH          ?= aarch64
CROSS_COMPILE ?= aarch64-none-linux-gnu-
SUFFIX:=
test:= $(shell $(CROSS_COMPILE)gcc.exe --version 2>/dev/null)
ifdef test
test:= $(shell $(CROSS_COMPILE)gcc --version 2>/dev/null)
$(info Windows toolchain found)
ifdef test  
$(info linux toolchain also found : choosing it)
else
SUFFIX:=.exe
endif
else
$(info Windows toolchain not found)
SUFFIX:=
endif
#****************************************
#runable
#****************************************
AS          = $(CROSS_COMPILE)as$(SUFFIX)
LD          = $(CROSS_COMPILE)ld$(SUFFIX)
CC          = $(CROSS_COMPILE)gcc$(SUFFIX)
CXX         = $(CROSS_COMPILE)g++$(SUFFIX)
CPP         = $(CROSS_COMPILE)cpp$(SUFFIX)
AR          = $(CROSS_COMPILE)ar$(SUFFIX)
NM          = $(CROSS_COMPILE)nm$(SUFFIX)
STRIP       = $(CROSS_COMPILE)strip$(SUFFIX)
OBJCOPY     = $(CROSS_COMPILE)objcopy$(SUFFIX)
OBJDUMP     = $(CROSS_COMPILE)objdump$(SUFFIX)
RANLIB      = $(CROSS_COMPILE)ranlib$(SUFFIX)
GDB 		= $(CROSS_COMPILE)gdb$(SUFFIX)
GCC_LIB_DIR		 = $(CROSS_COMPILE:-=)/libc 


HOST_GDB= gdb
CP= cp
RM = rm
MV= mv
RMDIR= rmdir
MKDIR= mkdir
PWD=$(realpath $(shell pwd))

#*************************************************************
GEM5_PYTHONPATH = $(realpath $(GEM5_PATH)/configs/)
GEM5_PATH?=$(realpath $(PWD)/../../../../)


GEM5 = build/ARM/gem5.opt
GEM5_DBG = build/ARM/gem5.debug
GEM5_DBG_CL=$(GEM5_PATH)/$(GEM5_DBG)
GEM5_CL=$(GEM5_PATH)/$(GEM5)
GEM5_CL=$(GEM5_DBG_CL) 
#*************************************************************

DEFAULT_PYTHONPATH=$(realpath $(PWD)/../../../common/configs/):$(GEM5_PYTHONPATH)
COMPAT_PYTHONPATH=$(realpath $(GEM5_PATH)/configs/example/):$(realpath $(GEM5_PATH)/configs/example/arm/)
export PYTHONPATH:=$(PYTHONPATH):$(PWD)/:$(PWD)/configs/:$(DEFAULT_PYTHONPATH):$(COMPAT_PYTHONPATH)

COMMON_SYSTEM=$(realpath $(PWD)/../../../common/system/arm/)
EXAMPLE_SYSTEM=$(realpath $(PWD)/system/)

COMMON_DEFINE = 
CC_DEFINE =			


#****************************************************************
#OPTEE-TF-A
#****************************************************************
TFA_DIR:= $(realpath ../../lib/optee_tf-a/)
export M5_PATH = $(TFA_DIR):$(COMMON_SYSTEM):$(EXAMPLE_SYSTEM)
TEEC_EXPORT=$(TFA_DIR)//out-br/staging/usr
TA_DEV_KIT_DIR=$(TFA_DIR)/optee_os/out/arm/export-ta_arm64
TFA_PRODUCTS = $(TFA_DIR)/binaries/fip.bin  $(TFA_DIR)/disks/rootfs.ext2 $(TFA_DIR)/semihosting/Image \
               $(TEEC_EXPORT)/lib/libteec.so $(TA_DEV_KIT_DIR)/mk/ta_dev_kit.mk
#****************************************************************
#targets
#****************************************************************
TA_BINARY=a734eed9-d6a1-4244-aa50-7c99719e7b7b
TARGET_HOST=bin/main
TARGET_TA=bin/$(TA_BINARY).ta
TARGET_ATTACK=bin/attack
TARGET_DISK=mounted_disk.ext2
ORIGINAL_TEMPLATE_DIR=../../template/linux_optee_on_aarch64/
#****************************************************************
#LIBS & DISKS
#****************************************************************
HOST_LIBS = teec m5 ssl crypto#handle Manually 
ATTACK_LIBS = m m5#handle Manually
H_ARCHI_LIBS =  #(lib from ../../lib) : automatically built HOST
A_ARCHI_LIBS =  #(lib from ../../lib) : automatically built ATTACK
ROOT_DISK = $(TFA_DIR)/disks/rootfs.ext2
#******************************************************************************************************************
#folder structure
#*********************************************************************
$(shell $(MKDIR) -p bin)
#*********************************************************************
#images directory
#*********************************************************************
TARGET_DISKS_DIR=mnt
TARGET_DISK_SIZE=128M
#*********************************************************************
#User configuration 
#*********************************************************************
CPU_COUNT?=4
CPU_TYPE?=hpi

#*****************************************************
#GEM5
#*****************************************************
M5OUT_DIR?=m5out/$(CPU_TYPE)/
CONFIG_FILE=optee_main.py
GEM5_OPTIONS= -v --outdir=$(M5OUT_DIR)
GEM5_DEBUG_FLAGS= --debug-flags=Exec,PMUVerbose,Faults,Arm,Cache
GEM5_RELEASE_FLAGS=--debug-flags=Exec,GDBAll
GEM5_QUIET_FLAGS= --dot-config=config.dot --debug-flags=IsaFake,MMUWatch,GDBAll,PCEvent
ROI_DEBUG_FLAGS= IsaFake,Faults

CONFIG_CPUS_OPTIONS= --num-cores $(CPU_COUNT) --cpu-freq 1GHz --cpu $(CPU_TYPE)
CONFIG_MEM_OPTIONS= --mem-type DDR3_1600_8x8  --mem-size 4GB 

CONFIG_OPTIONS= --machine-type=VExpress_GEM5_Foundation \
				--workload ArmTrustedFirmware\
				$(CONFIG_CPUS_OPTIONS) $(CONFIG_MEM_OPTIONS)\
				--semi-enable --semi-path system/semihosting/ \
				--disk-image=$(ROOT_DISK) --secondary-disk=$(TARGET_DISK)

CONFIG_OPTIONS_GDB= --param 'system.workload.wait_for_remote_gdb = True' 
ifeq (,$(wildcard $(M5OUT_DIR)/cpt.*))
	CONFIG_RESTORE_CHECKPOINT=--from-bootpoint
else
	CONFIG_RESTORE_CHECKPOINT=--restore=$(wildcard $(M5OUT_DIR)/cpt.*) --roi-stdout=roi.log
endif
ROI_LOG?=
CONFIG_ROI=--roi-stdout=$(ROI_LOG)  --roi-debug-flags=$(ROI_DEBUG_FLAGS)
CONFIG_ROI_CHECKPOINT= --start-in-roi $(CONFIG_ROI)
CONFIG_AUTO_SHELL=--readfile=bash.rcS
CONFIG_AUTO_OPTIONS= $(CONFIG_AUTO_SHELL) $(CONFIG_RESTORE_CHECKPOINT) $(CONFIG_ROI)
CONFIG_FILE_PATH=$(CONFIG_FILE)
CHECKPOINT_DIR=$(wildcard $(M5OUT_DIR)/cpt.*) 
BOOTPOINT=m5out/boot/bootpoint/m5.cpt
#***************************************************************************
#GDB
#***************************************************************************
GDB_PORT?=7000
BOOT_SYMBOL_FILES= $(TFA_DIR)/optee_os/out/arm/core/tee.elf $(TFA_DIR)/trusted-firmware-a/build/fvp/debug/bl2/bl2.elf\
 $(TFA_DIR)/trusted-firmware-a/build/fvp/debug/bl1/bl1.elf $(TFA_DIR)/trusted-firmware-a/build/fvp/debug/bl31/bl31.elf\
  $(TFA_DIR)/trusted-firmware-a/build/fvp/debug/bl2u/bl2u.elf $(TFA_DIR)/linux/vmlinux $(TFA_DIR)/u-boot/u-boot
   
BOOT_SYMBOL_DIR=$(TFA_DIR)/optee_os $(TFA_DIR)/trusted-firmware-a $(TFA_DIR)/u-boot $(PWD)/gdb
GEM5_GDB_FLAGS=--debug-flags=Faults,ITS,Interrupt,GIC,Semihosting,CFI
GDB_FLAGS= -ex 'set confirm off'  $(addprefix -ex 'dir ,$(addsuffix ',$(BOOT_SYMBOL_DIR)))\
	$(subst >, ,$(addprefix -ex 'add-symbol-file ,$(addsuffix ',$(BOOT_SYMBOL_FILES)))) \
	-ex 'add-symbol-file $(TFA_DIR)/u-boot/u-boot 0xfef65000 '\
	-ex 'set remote Z-packet on'

#	-ex 'add-symbol-file bin/attack 0x00400000 '
#******************************************************************************************************************
#src dir & object (TA)
#******************************************************************************************************************
TA_SRC_LIST=$(wildcard src/ta/*.c) $(wildcard src/ta/*/*.c) $(wildcard src/ta/*/*/*.c) $(wildcard src/ta/*/*/*/*.c)
TA_INCLUDE_DIRS=include/ta include/ $(GEM5_PATH)/include
TA_LIBS=m5
TA_LIB_DIRS=$(GEM5_PATH)/util/m5/build/arm64/out/
#**************************************************************************
export TA_SRC_LIST:=$(realpath $(TA_SRC_LIST)) 
export TA_INCLUDE_DIRS:=$(realpath $(TA_INCLUDE_DIRS))
export TA_LIBS:=$(TA_LIBS)
export TA_LIB_DIRS:=$(realpath $(TA_LIB_DIRS))
#**************************************************************************
#***************************************************************************				 
#rules	
#***************************************************************************

ifeq ($(word 1,$(MAKEFILE_LIST)),Makefile)
.PHONY: lib lib/%.a phony_rule clean update_makefile $(TARGET_TA) $(TARGET_HOST) $(TARGET_ATTACK)
endif
default: $(TARGET_DISK)
system_semihosting: system/semihosting/devtree.dtb system/semihosting/Image
required_to_run: system_semihosting $(TFA_PRODUCTS) $(GEM5_CL)

empty:
ta: $(TARGET_TA)
host: $(TARGET_HOST)
all: $(OBJ_LIST) $(TARGET_HOST) $(TARGET_DISK) $(TARGET_TA) $(TARGET_ATTACK)
arm_tfa_optee: $(TFA_PRODUCTS)
#rule for updating makefile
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
m5term:
	$(GEM5_PATH)/util/term/m5term 3456
m5term2:
	$(GEM5_PATH)/util/term/m5term 3458
m5term_tee:
	$(GEM5_PATH)/util/term/m5term 3457
m5term_port:
	$(GEM5_PATH)/util/term/m5term $(PORT)
#***************************************************************************				 
#gem5
#***************************************************************************
gem5:  $(TARGET_DISK) required_to_run $(BOOTPOINT)
	$(GEM5_CL) $(GEM5_RELEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_q:  $(TARGET_DISK) required_to_run $(BOOTPOINT)
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_roi:  $(TARGET_DISK) required_to_run 
	$(GEM5_CL) $(GEM5_ROI_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_ROI_CHECKPOINT) $(CONFIG_AUTO_SHELL)
gem5_qr: $(TARGET_DISK) required_to_run $(BOOTPOINT)
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_SHELL)
gem5_q_noroi: $(TARGET_DISK) required_to_run $(BOOTPOINT)
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS) --ignore_roi
gem5_dd:  $(TARGET_DISK)  required_to_run $(BOOTPOINT)
	$(GEM5_DBG_CL) $(GEM5_DEBUG_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
gem5_i: $(TARGET_DISK) required_to_run $(BOOTPOINT)
	$(GEM5_CL) -i $(CONFIG_FILE_PATH)  $(CONFIG_OPTIONS) --interactive
gem5_h:
	$(GEM5_CL) $(CONFIG_FILE_PATH) --help
gem5_a: required_to_run
	$(GEM5_CL) $(CONFIG_FILE_PATH) $(ARGS)
gem5_cl: $(GEM5_CL)
	$(GEM5_CL) $(ARGS)
#***************************************************************************				 
#gem5 (only boot)
#***************************************************************************
gem5_boot:  required_to_run $(TARGET_DISK) 
	$(GEM5_CL) $(GEM5_RELEASE_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) --build-bootpoint
gem5_boot_q:  required_to_run $(TARGET_DISK)
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) --build-bootpoint

#***************************************************************************				 
#gem5 gdb debug
#***************************************************************************
gdb_gem5_boot_q:
	$(HOST_GDB)  -ex 'dir $(GEM5_PATH)'  --args $(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) --build-bootpoint
gdb_gem5_boot_gdb:  system_semihosting $(TARGET_DISK)
	$(HOST_GDB)  -ex 'dir $(GEM5_PATH)' --args $(GEM5_DBG_CL)  $(GEM5_GDB_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_OPTIONS_GDB) --build-bootpoint
gdb_gem5_q:  system_semihosting $(TARGET_DISK)
	$(HOST_GDB)  -ex 'dir $(GEM5_PATH)' --args $(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_AUTO_OPTIONS)
#***************************************************************************
#Application GDB
#***************************************************************************
gem5_boot_gdb:  system_semihosting $(TARGET_DISK)
	$(GEM5_CL) $(GEM5_GDB_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) $(CONFIG_OPTIONS_GDB)  --build-bootpoint
tee_gdb: 
	cd $(M5OUT_DIR) && $(GDB) $(GDB_FLAGS) $(TFA_DIR)/optee_os/out/arm/core/tee.elf -ex 'set $$gdb_port=$(GDB_PORT)' -ex 'eval "target remote localhost:%u",$$gdb_port'
#***************************************************************************************************
#Targets Disk,Host,TA and attack
#***************************************************************************************************
disk: $(TARGET_DISK)
$(TARGET_HOST): 
	make -f host.mk host
$(TARGET_ATTACK):
	make -f attack.mk attack
$(TARGET_TA): $(TFA_PRODUCTS)
	make -C ta_mk  CROSS_COMPILE=$(CROSS_COMPILE) O=$(realpath bin/) \
	TA_BINARY=$(TA_BINARY) TA_DEV_KIT_DIR=$(realpath $(TA_DEV_KIT_DIR)) LDFLAGS="" 
	$(MKDIR) -p $(TARGET_DISKS_DIR) 
	$(MKDIR) -p $(TARGET_DISKS_DIR)/ta
	$(CP) $(TARGET_TA) $(TARGET_DISKS_DIR)/ta/
$(TARGET_DISKS_DIR)/private.pem:
	openssl genrsa -out $@ 1024
	openssl rsa -in $(TARGET_DISKS_DIR)/private.pem -pubout -out $(TARGET_DISKS_DIR)/public.pem 
$(TARGET_DISK): $(wildcard $(TARGET_DISKS_DIR)/*) Makefile $(TARGET_TA) $(TARGET_HOST) $(TARGET_ATTACK) $(TARGET_DISKS_DIR)/private.pem
	rm -f $(TARGET_DISK)
	mke2fs -b 1024 -L "OPTEE-archisec" -d $(TARGET_DISKS_DIR) -r 1 -m 5 -t ext2 -N 0 -O ^64bit $(TARGET_DISK) $(TARGET_DISK_SIZE)
fix_disk:
	fsck.ext2 $(TARGET_DISK) -y

$(GEM5_CL):
	scons -C $(GEM5_PATH) $(GEM5) -j10
$(TFA_PRODUCTS):
	make -C $(TFA_DIR)

lib: $(H_ARCHI_LIBS) $(A_ARCHI_LIBS)  $(COMMON_DEP)

#**********************************************
#SEMIHOSTING
#**********************************************
system/semihosting/devtree.dtb: Makefile  $(TFA_PRODUCTS) 
	$(MKDIR) -p system/semihosting
	$(GEM5_CL) -v --outdir=m5out/tmp/ $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) --dtb-gen 
	mv m5out/tmp/system.dtb system/semihosting/devtree.dtb
system/semihosting/Image: $(TFA_PRODUCTS)
	$(MKDIR) -p system/semihosting
	rm -f system/semihosting/Image 
	ln -s ../../$(TFA_DIR)/semihosting/Image system/semihosting/Image 
#***********************************************
#BOOTPOINT (quiet boot)
#***********************************************
bootpoint :$(BOOTPOINT)
$(BOOTPOINT): #system/semihosting/devtree.dtb system/semihosting/Image
	$(GEM5_CL) $(GEM5_QUIET_FLAGS) $(GEM5_OPTIONS) $(CONFIG_FILE_PATH) $(CONFIG_OPTIONS) --build-bootpoint
#**********************************************
#TESTS
#**********************************************
test_sign:$(TARGET_DISKS_DIR)/private.pem
	echo -n  "test message" | openssl dgst -sha1 -sign $(TARGET_DISKS_DIR)/private.pem  | od  -A n -t x1 
#**********************************************
#cleaning
#**********************************************
clean_m5out:
	$(RM) -fr $(M5OUT_DIR)
clean_bin:
	$(RM) -fr bin
	$(RM) -fr obj
clean_img:
	$(RM) -fr system
	$(RM) -fr mnt
clean:
	$(RM) -fr bin
	$(RM) -fr obj
	$(RM) -fr m5out
	$(RM) -fr system
	$(RM) -f $(TARGET_DISK)
	$(RM) -fr mnt

