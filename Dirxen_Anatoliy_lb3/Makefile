CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -MMD -MP

MODULES_DIR = modules

GAME_SOURCES = $(wildcard $(MODULES_DIR)/*.cpp)
GAME_OBJECTS = $(GAME_SOURCES:.cpp=.o)

TARGET = robot_game
TEST_TARGET = robot_tests

all: $(TARGET)

$(TARGET): $(GAME_OBJECTS) main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_TARGET): $(GAME_OBJECTS) tests.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(GAME_OBJECTS:.o=.d) main.d tests.d

clean:
	rm -f *.o *.d modules/*.o modules/*.d $(TARGET) $(TEST_TARGET)

.PHONY: all test run clean
