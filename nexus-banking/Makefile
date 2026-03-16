CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
TARGET   = nexus_banking
BUILD    = build

SRCS = src/main.cpp \
       src/Bank.cpp \
       src/Account.cpp \
       src/User.cpp \
       src/VirtualCard.cpp \
       src/Transaction.cpp \
       src/Analytics.cpp

OBJS = $(patsubst src/%.cpp,$(BUILD)/%.o,$(SRCS))

all: $(BUILD) $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(BUILD)/$(TARGET) $^
	@echo ""
	@echo "  Build successful -> ./$(BUILD)/$(TARGET)"
	@echo ""

$(BUILD)/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(BUILD)/$(TARGET)

clean:
	rm -rf $(BUILD)

.PHONY: all run clean
