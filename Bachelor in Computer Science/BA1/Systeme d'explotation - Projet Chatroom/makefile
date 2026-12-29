FLAGS=-Wall -pedantic

all:client.c server.c common.h
	gcc -o client client.c common.h -pthread $(FLAGS)
	gcc -o server server.c common.h $(FLAGS)
