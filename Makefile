CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
BUILD    := build

LIB_SRC  := src/signal.cpp src/filters.cpp src/detector.cpp
LIB_OBJ  := $(LIB_SRC:src/%.cpp=$(BUILD)/%.o)

all: $(BUILD)/ecg

$(BUILD)/ecg: $(LIB_OBJ) $(BUILD)/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/test_ecg: $(LIB_OBJ) tests/test_ecg.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD):
	mkdir -p $(BUILD)

test: $(BUILD)/test_ecg
	./$(BUILD)/test_ecg

run: $(BUILD)/ecg
	./$(BUILD)/ecg

clean:
	rm -rf $(BUILD) ecg_out.csv

.PHONY: all test run clean
