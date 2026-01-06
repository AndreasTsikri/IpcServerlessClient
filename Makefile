CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS = -lboost_thread -lboost_system -pthread

SRC = src/main.cpp src/SharedMemorySegment.cpp src/ReaderThread.cpp src/WriterThread.cpp src/IPCClient.cpp src/ThreadSafeOutput.cpp src/SharedSegmentCommon.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = build/IPCClient

TEST_SRC = test/test_ipc.cpp
TEST_OBJ = $(TEST_SRC:.cpp=.o)
TEST_TARGET = test_ipc

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

test: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

test/%.o: test/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(TARGET) $(TEST_TARGET)
