CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
LIBS = -lpthread

# Target executables
TARGETS = search_engine web_server

# Source files
SRC = src/main.cpp src/search_engine.cpp src/indexer.cpp src/utils.cpp
WEB_SRC = src/web_server.cpp src/search_engine.cpp src/indexer.cpp src/utils.cpp

# Object files
OBJ = $(SRC:.cpp=.o)
WEB_OBJ = $(WEB_SRC:.cpp=.o)

# Crow include path for the web_server target. Override with e.g.:
#   make web_server CROW_INCLUDE=-I/opt/crow/include
CROW_INCLUDE ?= -I$(HOME)/.local/include

INCLUDE = -Iinclude $(CROW_INCLUDE)

# Build both executables by default
all: $(TARGETS)

# CLI search engine (no external dependencies)
search_engine: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Crow-based web server (requires Crow headers at CROW_INCLUDE)
web_server: $(WEB_OBJ)
	$(CXX) $(CXXFLAGS) $(INCLUDE) $(LIBS) -o $@ $^

# Compile individual .cpp files into .o files (with dependency tracking)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE) -MMD -MP -c $< -o $@

-include $(OBJ:.o=.d) $(WEB_OBJ:.o=.d)

# Build and run the engine test suite
test: search_engine
	bash run_tests.sh

clean:
	rm -f $(OBJ) $(WEB_OBJ) $(TARGETS) src/*.d test_engine
	rm -rf data

.PHONY: all test clean
