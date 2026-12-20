
CC = gcc
CXX = g++

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=c++17 -Iinclude

TEST_SOURCES = test/test_validation.cpp \
               test/test_appliance.cpp \
               test/test_tariff.cpp \
               test/test_file_handler.cpp \
               test/test_report.cpp

MODULE_OBJECTS = $(OBJDIR)/validation.o \
                 $(OBJDIR)/appliance.o \
                 $(OBJDIR)/tariff.o \
                 $(OBJDIR)/file_handler.o \
                 $(OBJDIR)/report.o

ifeq ($(OS),Windows_NT)

    EXE = .exe
    OBJDIR = build/windows

    RUN_APP = .\energy_analyzer.exe
    RUN_TESTS = .\run_tests.exe

    MKDIR = if not exist "$(OBJDIR)" mkdir "$(OBJDIR)"
    CLEAN_CMD = if exist build rmdir /S /Q build
    CLEAN_FILES = del /Q *.o energy_analyzer.exe run_tests.exe 2>nul

else

    EXE =
    OBJDIR = build/linux

    RUN_APP = ./energy_analyzer
    RUN_TESTS = ./run_tests

    MKDIR = mkdir -p $(OBJDIR)
    CLEAN_CMD = rm -rf build
    CLEAN_FILES = rm -f *.o energy_analyzer run_tests

endif

.PHONY: all run test clean

all: energy_analyzer$(EXE)

$(OBJDIR):
	$(MKDIR)

$(OBJDIR)/main.o: src/main.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/%.o: src/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

energy_analyzer$(EXE): $(OBJDIR)/main.o $(MODULE_OBJECTS)
	$(CC) -o $@ $^

run: all
	$(RUN_APP)

run_tests$(EXE): $(TEST_SOURCES) $(MODULE_OBJECTS)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) $(MODULE_OBJECTS) -lgtest -lgtest_main -pthread -o $@

test: run_tests$(EXE)
	$(RUN_TESTS)

clean:
	$(CLEAN_CMD)
	$(CLEAN_FILES)
