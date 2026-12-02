CXX = afl-clang-fast++
CXXFLAGS ?= -O1 -g -Wall -Wextra -Wpedantic -std=c++17
LDFLAGS ?=

ARDUPILOT ?= ../../ardupilot
PARSER = $(ARDUPILOT)/libraries/AP_MSP/msp.cpp
SOURCES = harness.cpp msp_stubs.cpp $(PARSER)
INCLUDES = -Icompat -I$(ARDUPILOT)/libraries -I$(ARDUPILOT)/libraries/AP_MSP
OUT ?= afl-out
INSTANCE ?= default
REPORTS ?= reports

.PHONY: all build run triage clean asan seeds
all: build

build: msp-afl

msp-afl: $(SOURCES) compat/AP_HAL/UARTDriver.h compat/AP_Math/AP_Math.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

# Valid v1, v2-native, and v2-over-v1 request frames, followed by invalid
# length/checksum cases. The frames retain their checksums under trimming.
seeds:
	mkdir -p corpus
	printf '\044\115\074\003\012\001\002\003\011\044\130\074\000\064\022\002\000\252\125\377\044\115\074\010\377\001\065\022\002\000\252\125\363\337\044\115\074\300\001\044\130\074\000\064\022\377\377' > corpus/basic

run: build seeds
	afl-fuzz -i corpus -o $(OUT) -- ./msp-afl

asan: CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
asan: LDFLAGS += -fsanitize=address,undefined
asan: msp-afl-asan

msp-afl-asan: $(SOURCES) compat/AP_HAL/UARTDriver.h compat/AP_Math/AP_Math.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LDFLAGS) -o $@

triage: asan
	./triage.sh $(OUT)/$(INSTANCE)/crashes $(REPORTS)

clean:
	rm -rf msp-afl msp-afl-asan msp-afl.dSYM msp-afl-asan.dSYM
