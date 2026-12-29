
CXX := g++

GENERALFLAGS := -std=c++11 -pedantic-errors
INCLUDE := -Iinclude -Iinclude/SQLiteCpp -I./ -Iinclude/boost -Iinclude/boost -Iinclude/nlohmann -Iendpoints/activity

# Build configuration
BUILDPATH ?= build
EXTRAFLAGS ?=

TARGET := program
OUTPUT := $(BUILDPATH)/$(TARGET).exe

# Source and object files
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)
BUILDOBJS := $(addprefix $(BUILDPATH)/,$(OBJS))

# Libraries
LINKLIBS := -L external/libs -lws2_32 -lSQLiteCpp

.PHONY: all debug clean

all: $(OUTPUT)

# Debug build
debug:
	$(MAKE) BUILDPATH=debug EXTRAFLAGS="-g -O0" all

# Compile
$(BUILDPATH)/%.o: %.cpp
	if not exist "$(BUILDPATH)" mkdir "$(BUILDPATH)"
	$(CXX) $(GENERALFLAGS) $(EXTRAFLAGS) $(INCLUDE) -c $< -o $@

# Link
$(OUTPUT): $(BUILDOBJS)
	$(CXX) $(GENERALFLAGS) $(EXTRAFLAGS) $(subst /,\,$^) -o $(subst /,\,$@) $(LINKLIBS)

clean:
	del /Q /F build
