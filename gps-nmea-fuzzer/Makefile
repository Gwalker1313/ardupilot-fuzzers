CXX = afl-clang-fast++
CXXFLAGS ?= -O1 -g -Wall -Wextra -Wpedantic -std=c++17
LDFLAGS ?=

SOURCES = harness.cpp nmea_detector.cpp
OUT ?= afl-out
INSTANCE ?= default
REPORTS ?= reports

.PHONY: all build run triage clean asan seeds
all: build

build: gps-nmea-afl

gps-nmea-afl: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) -o $@

# Each byte sequence drives sentence types, fields, lengths, and corruptions.
seeds:
	mkdir -p corpus
	printf '\001\000\005\001\002\003\004\005\202\003\377\000\020' > corpus/basic

run: build seeds
	afl-fuzz -i corpus -o $(OUT) -- ./gps-nmea-afl

asan: CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
asan: LDFLAGS += -fsanitize=address,undefined
asan: gps-nmea-afl-asan

gps-nmea-afl-asan: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) -o $@

triage: asan
	./triage.sh $(OUT)/$(INSTANCE)/crashes $(REPORTS)

clean:
	rm -rf gps-nmea-afl gps-nmea-afl-asan gps-nmea-afl.dSYM gps-nmea-afl-asan.dSYM
