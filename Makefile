all:
	g++ -std=c++11 booklist.cpp controls.cpp books.cpp -o library -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

run: all
	./library
