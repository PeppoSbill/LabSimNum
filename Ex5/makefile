all: Psi100_U.exe Psi210_U.exe Psi100_G.exe Psi210_G.exe

Psi100_U.exe: Psi100_U.o ../PRNG/random.o
	g++ -o $@ $^

Psi100_U.o: Psi100_U.cpp
	g++ -c $<

Psi210_U.exe: Psi210_U.o ../PRNG/random.o
	g++ -o $@ $^

Psi210_U.o: Psi210_U.cpp
	g++ -c $<

Psi100_G.exe: Psi100_G.o ../PRNG/random.o
	g++ -o $@ $^

Psi100_G.o: Psi100_G.cpp
	g++ -c $<

Psi210_G.exe: Psi210_G.o ../PRNG/random.o
	g++ -o $@ $^

Psi210_G.o: Psi210_G.cpp
	g++ -c $<

clean:
	rm *.o

remove:
	rm *.o *.exe