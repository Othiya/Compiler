#!/bin/bash
flex lexer.l
g++ -std=c++11 lex.yy.c -o lexer -ll
./lexer input.txt
