all: circonference.exe square.exe

circonference.exe: punti_circ.o ../../PRNG/random.o
	g++ -o $@ $^

punti_circ.o: punti_circ.cpp
	g++ -c $<

square.exe: punti_square.o ../../PRNG/random.o
	g++ -o $@ $^

punti_square.o: punti_square.cpp
	g++ -c $<

clean:
	rm *.o