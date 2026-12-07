CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Idata_structures/include -g --coverage
LDFLAGS_MAIN = --coverage
LDFLAGS_TESTS = -lgtest -lgtest_main -pthread --coverage

TARGET_MAIN = bin/lab_3
TARGET_TESTS = bin/tests
BUILD = build
BUILD_TESTS = build_tests

SRCS_MAIN = main.cpp $(wildcard data_structures/src/*.cpp)
OBJS_MAIN = $(SRCS_MAIN:%.cpp=$(BUILD)/%.o)

SRCS_TESTS = $(wildcard tests/*.cpp) $(wildcard data_structures/src/*.cpp)
OBJS_TESTS = $(SRCS_TESTS:%.cpp=$(BUILD_TESTS)/%.o)

all: $(TARGET_MAIN) coverage

$(TARGET_MAIN): $(OBJS_MAIN)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS_MAIN)

$(TARGET_TESTS): $(OBJS_TESTS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS_TESTS)

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_TESTS)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

coverage: $(TARGET_TESTS)
	./$(TARGET_TESTS)
	lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch,gcov
	lcov --remove coverage.info '/usr/*' --output-file coverage.info --ignore-errors unused
	genhtml coverage.info --output-directory coverage_report

clean:
	rm -rf $(BUILD) $(BUILD_TESTS) bin *.gcda *.gcno coverage.info coverage_report *.bin