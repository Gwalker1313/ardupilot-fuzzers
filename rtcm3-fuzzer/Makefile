CXX = afl-clang-fast++
CXXFLAGS ?= -O1 -g -Wall -Wextra -Wpedantic -std=c++17
LDFLAGS ?=

ARDUPILOT ?= ../../ardupilot
PARSER = $(ARDUPILOT)/libraries/AP_GPS/RTCM3_Parser.cpp
SOURCES = harness.cpp crc24.cpp $(PARSER)
INCLUDES = -Icompat -I$(ARDUPILOT)/libraries -I$(ARDUPILOT)/libraries/AP_GPS
OUT ?= afl-out
INSTANCE ?= default
REPORTS ?= reports

.PHONY: all build run triage clean asan seeds
all: build

build: rtcm3-afl

rtcm3-afl: $(SOURCES) compat/AP_Math/AP_Math.h compat/AP_Math/crc.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

# Contains a valid, minimal RTCM3 frame (message type 1005), plus a malformed
# frame and noise. AFL mutates these into framing, length, CRC, and resync cases.
seeds:
	mkdir -p corpus
	printf '\323\000\002\076\320\244\340\000\323\003\377\001\002\003\323\000\002\076\320\244\340\323' > corpus/basic

run: build seeds
	afl-fuzz -i corpus -o $(OUT) -- ./rtcm3-afl

# Useful when confirming a minimized crash outside AFL.
asan: CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
asan: LDFLAGS += -fsanitize=address,undefined
asan: rtcm3-afl-asan

rtcm3-afl-asan: $(SOURCES) compat/AP_Math/AP_Math.h compat/AP_Math/crc.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

triage: asan
	./triage.sh $(OUT)/$(INSTANCE)/crashes $(REPORTS)

clean:
	rm -rf rtcm3-afl rtcm3-afl-asan rtcm3-afl.dSYM rtcm3-afl-asan.dSYM
