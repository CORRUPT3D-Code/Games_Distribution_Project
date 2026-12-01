# Builds the Front End into ./frontend (frontend.exe on Windows)
#
# Linux / macOS:  make            make clean
# Windows:        mingw32-make    mingw32-make clean   (PowerShell, cmd or Git Bash)


CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
DEPFLAGS = -MMD -MP

SRC_DIR   = src
BUILD_DIR = build
TARGET    = frontend

# On Windows g++ names the program frontend.exe, so that is the file make checks for.
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
endif

# Windows' own make (mingw32-make) runs commands with cmd.exe, which has no
# "mkdir -p" or "rm -rf", so the folder commands below use cmd syntax there.
# The make from MSYS2 or Cygwin runs commands with sh, like Linux and macOS.
ifeq ($(OS),Windows_NT)
    ifeq ($(findstring msys,$(MAKE_HOST))$(findstring cygwin,$(MAKE_HOST)),)
        WINDOWS_CMD := yes
        SHELL := cmd.exe
    endif
endif

# every .cpp, found automattically
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
# src/User.cpp -> build/User.o
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Link: join all .o files into ./frontend
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile one .cpp into one .o and one .h into one .d
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD_DIR):
ifdef WINDOWS_CMD
	mkdir $(BUILD_DIR)
else
	mkdir -p $(BUILD_DIR)
endif

clean:
ifdef WINDOWS_CMD
	if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	if exist $(TARGET) del /q $(TARGET)
else
	rm -rf $(BUILD_DIR) $(TARGET)
endif

.PHONY: clean

# Recompile a .cpp when a header it uses changes
-include $(OBJECTS:.o=.d)
