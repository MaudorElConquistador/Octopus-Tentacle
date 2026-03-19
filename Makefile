# -------------------------
# Compiler
# -------------------------
CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

# -------------------------
# Project paths
# -------------------------
PROJECT_ROOT := $(CURDIR)
MUJOCO_DIR   := "$(PROJECT_ROOT)/third_party/mujoco"

# -------------------------
# Includes
# --------- ----------------
CXXFLAGS += -I$(MUJOCO_DIR)/include

# -------------------------
# Linker
# -------------------------
LDFLAGS = \
	$(MUJOCO_DIR)/lib/libmujoco.so \
	-lglfw -lGL -ldl -lpthread -lm \
	-Wl,-rpath,'$$ORIGIN/third_party/mujoco/lib'

# -------------------------
# Files
# -------------------------
SRC = main.cpp tentacle.cpp viewer.cpp
OBJ = $(SRC:.cpp=.o)
BIN = tentacle_sim

# -------------------------
# Targets
# -------------------------
all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp tentacle.h
	$(CXX) -c $< -o $@ $(CXXFLAGS)

clean:
	rm -f $(OBJ) $(BIN)

showPaths:
	echo $(PROJECT_ROOT)
	echo $(MUJOCO_DIR)

.PHONY: all clean
