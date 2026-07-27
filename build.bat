@echo off

set CFLAGS=-Wall -Wextra -Wunused --std=c++17 

g++ %CFLAGS% -I include -c src/main.cpp -o objs/main.o 
g++ objs/main.o -o main.exe %CFLAGS% -I include  
