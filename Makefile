CXX = g++
CXXFLAGS=-ggdb -std=c++20 -Wall -Wextra -Werror -Wfatal-errors -pedantic

all:clean hw6

hw6:src/main.cpp obj/bst.o obj/bstree.o obj/avltree.o 
	$(CXX) $(CXXFLAGS) src/main.cpp obj/bst.o obj/bstree.o obj/avltree.o -o bin/hw6

obj/bst.o: src/bst.cpp src/bst.h
	$(CXX) $(CXXFLAGS) -c src/bst.cpp -o obj/bst.o

obj/bstree.o: src/bstree.cpp src/bstree.h
	$(CXX) $(CXXFLAGS) -c src/bstree.cpp -o obj/bstree.o

obj/avltree.o: src/avltree.cpp src/avltree.h
	$(CXX) $(CXXFLAGS) -c src/avltree.cpp -o obj/avltree.o

clean:
	rm -f obj/*.o bin/hw6