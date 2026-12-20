CC       = gcc
CXX      = g++
CFLAGS   = -std=c++11 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -Iinclude
GTEST_FLAGS = -lgtest -lgtest_main -pthread

SRC_DIR   = src
INC_DIR   = include
TEST_DIR  = tests
BUILD_DIR = build

MODULE_SRCS = $(SRC_DIR)/job_card.c $(SRC_DIR)/billing.c $(SRC_DIR)/file_handler.c
MODULE_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(MODULE_SRCS))
MAIN_OBJ    = $(BUILD_DIR)/main.o
TEST_SRCS   = $(wildcard $(TEST_DIR)/test_*.cpp)
TEST_OBJS   = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_SRCS))

ifeq ($(OS),Windows_NT)
	APP_EXT   = .exe
	MKDIR_CMD = if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	RM_CMD    = if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	RUN_APP   = $(subst /,\,$(TARGET))
	RUN_TEST  = $(subst /,\,$(TEST_TARGET))
else
	APP_EXT   =
	MKDIR_CMD = mkdir -p $(BUILD_DIR)
	RM_CMD    = rm -rf $(BUILD_DIR)
	RUN_APP   = ./$(TARGET)
	RUN_TEST  = ./$(TEST_TARGET)
endif

TARGET      = $(BUILD_DIR)/service_tracker$(APP_EXT)
TEST_TARGET = $(BUILD_DIR)/run_tests$(APP_EXT)

.PHONY: all run test clean

all: $(TARGET)

$(BUILD_DIR):
	$(MKDIR_CMD)

$(TARGET): $(MAIN_OBJ) $(MODULE_OBJS)
	$(CC) $(CFLAGS) -o $@ $(MAIN_OBJ) $(MODULE_OBJS)

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c $(INC_DIR)/job_card.h $(INC_DIR)/billing.h $(INC_DIR)/file_handler.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/job_card.o: $(SRC_DIR)/job_card.c $(INC_DIR)/job_card.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/billing.o: $(SRC_DIR)/billing.c $(INC_DIR)/billing.h $(INC_DIR)/job_card.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/file_handler.o: $(SRC_DIR)/file_handler.c $(INC_DIR)/file_handler.h $(INC_DIR)/job_card.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: $(TEST_DIR)/test_%.cpp $(INC_DIR)/job_card.h $(INC_DIR)/billing.h $(INC_DIR)/file_handler.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): $(MODULE_OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(TEST_OBJS) $(MODULE_OBJS) $(GTEST_FLAGS)

run: $(TARGET)
	$(RUN_APP)

test: $(TEST_TARGET)
	$(RUN_TEST)

clean:
	$(RM_CMD)
