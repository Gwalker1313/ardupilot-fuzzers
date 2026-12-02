CXX = afl-clang-fast++
CXXFLAGS ?= -O1 -g -Wall -Wextra -Wpedantic -std=c++17
LDFLAGS ?=

ARDUPILOT ?= ../../ardupilot
PARSER = $(ARDUPILOT)/libraries/AP_JSON/AP_JSON.cpp
SOURCES = harness.cpp filesystem_stub.cpp $(PARSER)
INCLUDES = -Icompat -I$(ARDUPILOT)/libraries -I$(ARDUPILOT)/libraries/AP_JSON
OUT ?= afl-out
INSTANCE ?= default
REPORTS ?= reports

.PHONY: all build run triage clean asan
all: build

build: ap-json-afl

ap-json-afl: $(SOURCES) compat/AP_Math/AP_Math.h compat/AP_Filesystem/AP_Filesystem.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

run: build
	afl-fuzz -i corpus -o $(OUT) -- ./ap-json-afl

asan: CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
asan: LDFLAGS += -fsanitize=address,undefined
asan: ap-json-afl-asan

ap-json-afl-asan: $(SOURCES) compat/AP_Math/AP_Math.h compat/AP_Filesystem/AP_Filesystem.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

triage: asan
	./triage.sh $(OUT)/$(INSTANCE)/crashes $(REPORTS)

clean:
	rm -rf ap-json-afl ap-json-afl-asan ap-json-afl.dSYM ap-json-afl-asan.dSYM
