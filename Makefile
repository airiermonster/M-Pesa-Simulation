# Cross-platform Makefile for the M-Pesa Simulation CLI.
# Works on Linux, macOS, and MinGW on Windows.

CXX      ?= g++
CXXSTD   ?= -std=c++17
WARNINGS ?= -Wall -Wextra -Wpedantic
OPT      ?= -O2
CXXFLAGS ?= $(CXXSTD) $(WARNINGS) $(OPT)

SRCS := main.cpp menu.cpp transactions.cpp userdata.cpp utils.cpp network.cpp
OBJS := $(SRCS:.cpp=.o)

ifeq ($(OS),Windows_NT)
    BIN := mpesa_sim.exe
else
    BIN := mpesa_sim
endif
# `make` on Windows is almost always invoked via MSYS2 / MinGW / Cygwin,
# all of which ship GNU coreutils, so `rm -f` works everywhere.
RM ?= rm -f

.PHONY: all run clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp mpesa.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	$(RM) $(OBJS) $(BIN)
