FLAG=-g -Wall -std=c++17 

all: terminal.out server.out interface.out
interface: interface.out

terminal.out:	client/*.cpp common/*.cpp
	g++ $(FLAG) -o terminal.out client/*.cpp common/*.cpp

server.out:	server/*.cpp common/*.cpp
	g++ $(FLAG) -o server.out server/*.cpp common/*.cpp

interface.out: 
	qmake client_gui/interface.pro -o ./client_gui/interface_build
	make -C client_gui/interface_build -f Makefile
	mv ./client_gui/interface_build/interface ./interface.out
	
clean:
	rm -rf ./*.out
	rm -rf ./client_gui/interface_build/*
	