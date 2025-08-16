# Makefile for kbhit
# Copyright (c) 2024. All rights reserved.

# Variables
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = kbhit
SOURCE = kbhit.cpp
INSTALL_BIN ?= $(HOME)/bin

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Clean build artifacts
clean:
	rm -f $(TARGET)

# Install to INSTALL_BIN directory
install: $(TARGET)
	@mkdir -p $(INSTALL_BIN)
	cp $(TARGET) $(INSTALL_BIN)/
	@echo "Installed $(TARGET) to $(INSTALL_BIN)/"

# Uninstall from INSTALL_BIN directory
uninstall:
	rm -f $(INSTALL_BIN)/$(TARGET)
	@echo "Uninstalled $(TARGET) from $(INSTALL_BIN)/"

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Show help
help:
	@echo "Available targets:"
	@echo "  all       - Build the program (default)"
	@echo "  clean     - Remove build artifacts"
	@echo "  install   - Install to INSTALL_BIN (default: ~/bin)"
	@echo "  uninstall - Remove from INSTALL_BIN"
	@echo "  debug     - Build with debug symbols"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Variables:"
	@echo "  INSTALL_BIN - Installation directory (default: ~/bin)"
	@echo "  CXX         - C++ compiler (default: g++)"
	@echo "  CXXFLAGS    - Compiler flags"

.PHONY: all clean install uninstall debug help
