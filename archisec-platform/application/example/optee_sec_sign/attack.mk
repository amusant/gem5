-include Makefile
ARCH          ?= aarch64
CROSS_COMPILE ?= aarch64-none-linux-gnu-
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

CP= cp
RM = rm
MV= mv
RMDIR= rmdir
MKDIR= mkdir
PWD=$(shell pwd)

#***************************************************
#tunable flags
#***************************************************
OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a

#****************************************************************
#src dir & object (ATTACL)
#****************************************************************
A_LIB_DIR:=lib/ $(TEEC_EXPORT)/ $(GEM5_PATH)/ $(GEM5_PATH)/util/m5/build/arm64/out/ \
$(TFA_DIR)/out-br/target/usr/lib $(TFA_DIR)/out-br/target/usr/lib64
A_LIB_LIST=$(ATTACK_LIBS) $(A_ARCHI_LIBS) $(OP)
A_INCLUDE_DIR+=inc include/ include/attack $(addsuffix /include,$(A_LIB_DIR)) $(addsuffix /inc,$(A_LIB_DIR)) 
A_SRC_DIR=src/attack/
A_SRC_LIST_C=$(wildcard $(A_SRC_DIR)/*.c) $(wildcard $(A_SRC_DIR)/*/*.c) $(wildcard $(A_SRC_DIR)*/*/*.c) $(wildcard $(A_SRC_DIR)/*/*/*/*.c)
A_SRC_LIST_CXX=$(wildcard $(A_SRC_DIR)/*.cpp) $(wildcard $(A_SRC_DIR)/*/*.cpp) $(wildcard $(A_SRC_DIR)*/*/*.cpp) $(wildcard $(A_SRC_DIR)/*/*/*/*.cpp)
A_OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(A_SRC_LIST_C))) $(patsubst %.cpp,%.o,$(patsubst src/%,obj/%,$(A_SRC_LIST_CXX)))
A_OBJ_LD_LIST=$(A_OBJ_LIST)
A_DEP=$(wildcard $(addsuffix /*,$(A_INCLUDE_DIR)))
A_COMMON_DEP =attack.mk
#***************************************************************************
#AUTO FLAGS (ATTACK)
#***************************************************************************
DEFINE=  $(COMMON_DEFINE) $(CC_DEFINE)
INCLUDES=$(addsuffix ,$(addprefix -I,$(A_INCLUDE_DIR)))
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL $(INCLUDES) $(WARNING)
INCLUDE_LIB_DIR =$(addsuffix , $(addprefix -L,$(A_LIB_DIR))) $(addprefix -L,$(GCC_LIB_DIR)) 	
INCLUDE_LIB =    $(addprefix -l,$(notdir $(ATTACK_LIBS))) $(addprefix -l,$(notdir $(ARCHI_LIBS)))
LD_FLAGS =  $(COMMON_DEFINE) -lc 
#****************************************************************************
#building target excecutable (the mounted-copy is automatically rename main)
#****************************************************************************

.PHONY: attack 
attack: $(TARGET_ATTACK)

$(TARGET_ATTACK): $(A_OBJ_LD_LIST) $(A_COMMON_DEP) lib/libteec.so  
	$(CXX) $(LD_FLAGS) -o $@  $(A_OBJ_LD_LIST) $(INCLUDE_LIB_DIR) $(INCLUDE_LIB) 
	$(MKDIR) -p $(TARGET_DISKS_DIR)
	$(CP) $@ $(TARGET_DISKS_DIR)/
lib/libteec.so: $(TEEC_EXPORT)/lib/libteec.so 
	rm -f lib/libteec.so
	$(MKDIR) -p lib
	ln -s $(realpath $(TEEC_EXPORT)/lib/libteec.so) lib/libteec.so
#**********************************************
#object files
#**********************************************
lib/%.a: phony_rule
	$(MAKE) -C ../../$(dir $@)
	
obj/%.o: src/%.c $(A_COMMON_DEP) $(A_DEP)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 

obj/%.o: src/%.cpp $(A_COMMON_DEP) $(A_DEP)
	$(MKDIR) -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEFINE) -o $@ -c $< 