-include Makefile
#***************************************************
#tunable flags
#***************************************************
OPTI=-g -O2
WARNING = -Wall
ARCH= -mabi=lp64 -march=armv8.1-a

#****************************************************************
#src dir & object (HOST)
#****************************************************************
H_LIB_DIR:=lib/ $(TEEC_EXPORT)/ $(GEM5_PATH)/ $(GEM5_PATH)/util/m5/build/arm64/out/ \
$(TFA_DIR)/out-br/target/usr/lib $(TFA_DIR)/out-br/target/usr/lib64
H_LIB_LIST=$(HOST_LIBS) $(H_ARCHI_LIBS)
H_INCLUDE_DIR+=inc include/ host $(addsuffix /include,$(H_LIB_DIR)) $(addsuffix /inc,$(H_LIB_DIR)) 
H_SRC_DIR=src/host/
H_SRC_LIST_C=$(wildcard $(H_SRC_DIR)/*.c) $(wildcard $(H_SRC_DIR)/*/*.c) $(wildcard $(H_SRC_DIR)*/*/*.c) $(wildcard $(H_SRC_DIR)/*/*/*/*.c)
H_SRC_LIST_CXX=$(wildcard $(H_SRC_DIR)/*.cpp) $(wildcard $(H_SRC_DIR)/*/*.cpp) $(wildcard $(H_SRC_DIR)*/*/*.cpp) $(wildcard $(H_SRC_DIR)/*/*/*/*.cpp)
H_OBJ_LIST=$(patsubst %.c,%.o,$(patsubst src/%,obj/%,$(H_SRC_LIST_C))) $(patsubst %.cpp,%.o,$(patsubst src/%,obj/%,$(H_SRC_LIST_CXX)))
H_OBJ_LD_LIST=$(H_OBJ_LIST)
H_DEP=$(wildcard $(addsuffix /*,$(H_INCLUDE_DIR)))
H_COMMON_DEP =host.mk

#***************************************************************************
#AUTO FLAGS (HOST)
#***************************************************************************
DEFINE=  $(COMMON_DEFINE) $(CC_DEFINE)
INCLUDES=$(addsuffix ,$(addprefix -I,$(H_INCLUDE_DIR)))
CFLAGS       = $(OPTI) $(INCLUDES) $(WARNING) -std=c11 $(ARCH)
CXXFLAGS     = $(OPTI) $(INCLUDES) $(WARNING) -fno-exceptions $(ARCH)
ASFLAGS      = -EL $(INCLUDES) $(WARNING)
INCLUDE_LIB_DIR =$(addsuffix , $(addprefix -L,$(H_LIB_DIR))) $(addprefix -L,$(GCC_LIB_DIR)) 	
INCLUDE_LIB =    $(addprefix -l,$(notdir $(HOST_LIBS))) $(addprefix -l,$(notdir $(ARCHI_LIBS)))
LD_FLAGS =  $(COMMON_DEFINE) -lc 

#****************************************************************************
#building target excecutable (the mounted-copy is automatically rename main)
#****************************************************************************
.phony: host
host: $(TARGET_HOST)

$(TARGET_HOST): $(H_OBJ_LD_LIST) $(H_COMMON_DEP) lib/libteec.so  
	$(CC) $(LD_FLAGS) -o $@  $(H_OBJ_LD_LIST) $(INCLUDE_LIB_DIR) $(INCLUDE_LIB) 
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
	
obj/%.o: src/%.c $(H_COMMON_DEP) $(H_DEP)
	$(MKDIR) -p $(dir $@)
	$(CC) $(CFLAGS) $(DEFINE) -o $@ -c $< 

obj/%.o: src/%.cpp $(H_COMMON_DEP) $(H_DEP)
	$(MKDIR) -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEFINE) -o $@ -c $< 