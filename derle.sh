#!/bin/sh
# Gerekli: mingw-w64 (g++, windres)
set -e
x86_64-w64-mingw32-windres r.rc r.o
x86_64-w64-mingw32-g++ -O2 -s -static -mwindows -municode -o KingdomTurkceYama.exe main.cpp r.o -lgdiplus -lgdi32 -lshlwapi -lole32 -luuid -ladvapi32
rm r.o
