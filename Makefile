# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++26
LDFLAGS =

# Recursively find all .cpp files
SOURCES := $(shell find . -name '*.cpp')

# Generate executable names (remove .cpp extension)
EXECUTABLES := $(SOURCES:.cpp=)

# Default target
.PHONY: all
all: $(EXECUTABLES)

# Rule to build each executable from its .cpp file
%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

# Clean target
.PHONY: clean
clean:
	rm -f $(EXECUTABLES)
	find . -name '*.o' -delete

# Rebuild everything
.PHONY: rebuild
rebuild: clean all

# Help target
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all      - Build all executables (default)"
	@echo "  clean    - Remove all executables and object files"
	@echo "  rebuild  - Clean and build all"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Found source files:"
	@$(foreach src,$(SOURCES),echo "  $(src)";)
