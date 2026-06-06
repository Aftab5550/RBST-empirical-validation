CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O3 -Isrc

SRC_DIR = src
EXP_DIR = experiments
BUILD_DIR = build
RESULTS_DIR = results

TARGET1 = $(BUILD_DIR)/experiment1
TARGET2 = $(BUILD_DIR)/experiment2
TARGET3 = $(BUILD_DIR)/experiment3

all: dirs $(TARGET1) $(TARGET2) $(TARGET3)

dirs:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(RESULTS_DIR)

$(TARGET1): $(EXP_DIR)/experiment1.cpp $(SRC_DIR)/RBST.h $(SRC_DIR)/BST.h
	$(CXX) $(CXXFLAGS) $(EXP_DIR)/experiment1.cpp -o $(TARGET1)

$(TARGET2): $(EXP_DIR)/experiment2.cpp $(SRC_DIR)/RBST.h $(SRC_DIR)/BST.h
	$(CXX) $(CXXFLAGS) $(EXP_DIR)/experiment2.cpp -o $(TARGET2)

$(TARGET3): $(EXP_DIR)/experiment3.cpp $(SRC_DIR)/RBST.h $(SRC_DIR)/BST.h
	$(CXX) $(CXXFLAGS) $(EXP_DIR)/experiment3.cpp -o $(TARGET3)

clean:
	rm -rf $(BUILD_DIR)/*