# HW2 Makefile
# Uses partial compilation, variables, and wildcards exactly like the MiniLab

COMP = g++
FLAGS = -Wall -std=c++11

output: social_network.o network.o user.o
	$(COMP) $(FLAGS) $^ -o social_network

%.o: %.cpp
	$(COMP) $(FLAGS) -c $< -o $@

clean:
	rm -f *.o social_network
