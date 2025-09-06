CC = g++
CFLAGS = -c -g -Wall -std=c++17 -fpermissive
EXENAME = DBL

default:double_link.o
	$(CC) double_link.o -o $(EXENAME)

double_link.o:double_link.cpp
	$(CC) $(CFLAGS) "$<"

clean:
	rm -r *.o $(EXENAME)

run:
	./$(EXENAME)