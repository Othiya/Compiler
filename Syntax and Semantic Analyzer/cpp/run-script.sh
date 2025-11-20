#!/bin/bash

export DYLD_LIBRARY_PATH=/usr/local/lib:$DYLD_LIBRARY_PATH

java -Xmx500M -cp "/usr/local/lib/antlr-4.13.2-complete.jar:." org.antlr.v4.Tool -Dlanguage=Cpp C2105095Lexer.g4 C2105095Parser.g4

g++ -std=c++17 -I/usr/local/include/antlr4-runtime -c C2105095Lexer.cpp C2105095Parser.cpp Ctester.cpp

g++ -std=c++17 C2105095Lexer.o C2105095Parser.o Ctester.o -L/usr/local/lib/ -lantlr4-runtime -o Ctester.out -pthread

./Ctester.out $1
