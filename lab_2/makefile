CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Idata_structures/include -Idb/include -Ialgorithms/include

BUILD = build
BIN_DIR = bin

SHARED_SRCS = $(wildcard db/src/*.cpp) \
              $(wildcard data_structures/src/*.cpp) \
              $(wildcard algorithms/src/*.cpp)

SHARED_OBJS = $(SHARED_SRCS:%.cpp=$(BUILD)/%.o)

TARGET_MAIN = $(BIN_DIR)/lab2
TARGET_BENCH = $(BIN_DIR)/bench

all: $(TARGET_MAIN) $(TARGET_BENCH)

$(TARGET_MAIN): $(BUILD)/main.o $(SHARED_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TARGET_BENCH): $(BUILD)/benchmark.o $(SHARED_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(BIN_DIR)