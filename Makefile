CC = g++ $(CFLAGS)
CFLAGS = -std=c++11 -Wall -Wextra -pedantic -O0 -g

gfp2Test: GFp2.h GFp2.cpp gfp2Test.cpp
	$(CC) -o gfp2Test gfp2Test.cpp GFp2.cpp

clean:
	rm -f gfp2Test gfp2Test.exe *.o
