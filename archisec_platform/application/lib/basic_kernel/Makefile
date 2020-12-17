#CROSS_COMPILE_DIR = /usr/local/bin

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
CP			 = cp
RM 			 = rm
MKDIR 		 = mkdir
CURR_DIR	 =$(dir $(realpath $(lastword $(MAKEFILE_LIST))))

COMMON_DEFINE= 
#DUART0_BASE=0x1c090000 -DUART1_BASE=0x1c0a0000 \
				-DUART2_BASE=0x1c0b0000 -DUART3_BASE=0x1c0c0000 \
				-DSYSREGS_BASE=0x1c010000 -DPHYS_OFFSET=0x80000000\
				-DGIC_DIST_BASE=0x2c000000 \
				-DGIC_REDIST_BASE=0x2c010000 \
				-Dmbox=0x8000fff8 -Ddtb=0x80000100 \
				-DGICV3 
ARM_BASE_DEFINE=-DUART0_BASE=0xffff00001c090000 -DUART1_BASE=0xffff00001c090000 \
				-DUART2_BASE=0xffff00001c090000 -DUART3_BASE=0xffff00001c090000\
				-DSYSREGS_BASE=0x1c010000 -DPHYS_OFFSET=0x80000000\
				-DGIC_DIST_BASE=0x2c000000 \
				-DGIC_REDIST_BASE=0x2c010000 \
				-Dmbox=0x8000fff8 -DDTB_ADDRESS=0x80000100 \
				-DGICV3 

BOOT_FLAGS = -DENABLE_MMU
		







INCLUDE_DIR=inc $(wildcard inc/*)
$(info include dir=$(INCLUDE_DIR))

OBJ_LD_LIST= $(OBJ_LIST)

COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))

#****************************************************************
#dir object names and target
#****************************************************************
INCLUDE_DIR=inc include src/libfdt $(addsuffix /include,$(LIB_DIR))
SRC_LIST_C=$(wildcard src/*.c) $(wildcard src/*/*.c)
OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(SRC_LIST_C)))
LIB_DIR= $(wildcard ../../lib/*)
LIB_LIST=$(addsuffix .a,$(addprefix lib/,$(LIBS)))
OBJ_LD_LIST= $(OBJ_LIST)

TARGET=bin/basic_kernel_example.bin
COMMON_DEP =Makefile $(wildcard $(addsuffix /*,$(INCLUDE_DIR)))


#*********************************************************************
#micro kernel and core tools
#*********************************************************************
FAST_BOOT=1
NO_PREFETCH_BEFORE_BOOT=1


KERNEL_DEFINE= -DFAST_BOOT=$(FAST_BOOT)\
			   -DNO_PREFETCH_BEFORE_BOOT=$(NO_PREFETCH_BEFORE_BOOT)
		
OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a
#***************************************************************************
#AUTO FLAGS
#***************************************************************************
DEFINE=$(KERNEL_DEFINE) $(COMMON_DEFINE) $(ARM_BASE_DEFINE)
INCLUDES=$(addprefix -I,$(INCLUDE_DIR)) 
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL 
#***************************************************************************				 
#receipe	
#***************************************************************************
.PHONY:


default: bin/aarch64_basic_kernel.a
empty:
all: $(OBJ_LIST) bin/aarch64_basic_kernel.a


bin/%.a: $(OBJ_LIST) $(COMMON_DEP)
	$(MKDIR) -p bin
	$(AR) rcs -o $@  $(OBJ_LD_LIST) 
	$(CP) $@ $(addprefix lib,$(notdir $@))
		   
		
obj/%.o: src/%.c $(COMMON_DEP)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 

#obj/%.o: src/basic_kernel/%.c $(COMMON_DEP)
#	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
#obj/%.o: src/libfdt/%.c $(COMMON_DEP)
#	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 
#obj/%.o: src/%.c $(COMMON_DEP)
#	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 



clean_obj/%.o: 
	$(RM) -f $(subst clean_, ,$@)
clean_bin/%: 
	$(RM) -f $(subst clean_, ,$@)
	$(RM) -f $(addprefix lib,$(notdir $@))
clean: $(addprefix clean_,$(OBJ_LIST)) $(addprefix clean_,$(wildcard bin/*)) 
	$(RM) -fr bin
	$(RM) -fr obj

	
