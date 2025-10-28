#### BiqBin makefile ####

# Directories
WRAPPER_BUILD_DIR   = build/wrapper
DATAGETTER_BUILD_DIR = build/data_getter

# Compiler
CPP = mpic++

LINALG 	 = -lopenblas -lm 
CPPOPTI  = -O3 -fexceptions -fPIC -fno-common -ffast-math -fvisibility=hidden

PYTHON_VERSION := $(shell python3 -c "import sys; print(f'{sys.version_info.major}.{sys.version_info.minor}')")
PYTHON_INCLUDE := $(shell python3-config --includes)
PYBIND11_INCLUDES := $(shell python3 -m pybind11 --includes)
PYTHON_LDFLAGS := $(shell python3-config --ldflags)
PYTHON_LIBS := $(shell python3-config --libs)

# Add explicit python lib
PYTHON_LIB := -lpython$(PYTHON_VERSION) $(PYTHON_LDFLAGS) $(PYTHON_LIBS)

INCLUDES += $(PYBIND11_INCLUDES) $(PYTHON_INCLUDE) -Iinclude -Iinclude/data_getter
LIB += $(PYTHON_LIB) $(LINALG)

# Targets
BIQBIN_SO      = biqbin.so

RUN_ENVS = OPENBLAS_NUM_THREADS=1 GOTO_NUM_THREADS=1 OMP_NUM_THREADS=1

# Objects
OBJS_WRAPPER      = $(WRAPPER_BUILD_DIR)/biqbin.o $(WRAPPER_BUILD_DIR)/heuristic.o $(WRAPPER_BUILD_DIR)/wrapper.o 
OBJS_DATAGETTER   = $(DATAGETTER_BUILD_DIR)/data_getter.o $(DATAGETTER_BUILD_DIR)/data_getter_wrapper.o

# All objects flags
CPPFLAGS = $(CPPOPTI) -Wall -W -pedantic 

#### Rules ####

.PHONY : all clean test tests

# Default rule is to create all binaries #
all: clean $(BIQBIN_SO)
	

# Clean rule #
clean:
	rm -rf build/
	rm -f $(BIQBIN_SO)

# Ensure build directories exist
$(WRAPPER_BUILD_DIR):
	mkdir -p $@

$(DATAGETTER_BUILD_DIR):
	mkdir -p $@

# Compile wrapper sources
$(WRAPPER_BUILD_DIR)/%.o: src/%.cpp | $(WRAPPER_BUILD_DIR)
	$(CPP) $(CPPFLAGS) $(INCLUDES) -c -o $@ $<

# Compile data_getter sources
$(DATAGETTER_BUILD_DIR)/%.o: src/data_getter/%.cpp | $(DATAGETTER_BUILD_DIR)
	$(CPP) $(CPPFLAGS) $(INCLUDES) -c -o $@ $<

# Link biqbin.so (depends on data_getter.o)
$(BIQBIN_SO): $(OBJS_WRAPPER) $(OBJS_DATAGETTER)
	$(CPP) -shared -fPIC -o $@ $^ $(INCLUDES) $(LIB) -Wl,--no-undefined
