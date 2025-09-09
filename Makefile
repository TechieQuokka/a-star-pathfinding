CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -Iinclude
LDFLAGS = -lm

SRCDIR = src
INCDIR = include
OBJDIR = obj
TESTDIR = tests

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TARGET = astar

.PHONY: all clean test debug install

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(OBJDIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

test: $(TARGET)
	@echo "Running A-Star algorithm tests..."
	./$(TARGET) all

clean:
	rm -rf $(OBJDIR) $(TARGET)

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET)

help:
	@echo "Available targets:"
	@echo "  all      - Build the A-Star executable (default)"
	@echo "  debug    - Build with debug symbols and DEBUG flag"
	@echo "  test     - Run all test cases"
	@echo "  clean    - Remove build artifacts"
	@echo "  install  - Install to /usr/local/bin"
	@echo "  uninstall- Remove from /usr/local/bin"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make                 # Build the program"
	@echo "  make test           # Build and run tests"
	@echo "  make debug          # Build with debugging"
	@echo "  ./astar 1           # Run specific test"
	@echo "  ./astar all         # Run all tests"

# Dependencies
$(OBJDIR)/main.o: $(INCDIR)/grid.h $(INCDIR)/astar.h $(INCDIR)/utils.h
$(OBJDIR)/grid.o: $(INCDIR)/grid.h
$(OBJDIR)/priority_queue.o: $(INCDIR)/priority_queue.h $(INCDIR)/grid.h
$(OBJDIR)/utils.o: $(INCDIR)/utils.h $(INCDIR)/grid.h
$(OBJDIR)/astar.o: $(INCDIR)/astar.h $(INCDIR)/grid.h $(INCDIR)/priority_queue.h $(INCDIR)/utils.h