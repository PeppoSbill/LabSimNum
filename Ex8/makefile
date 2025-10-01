all: es8_1.exe es8_2.exe

es8_1.exe: main8_1.o funzioni.o ../PRNG/random.o
	g++ -o $@ $^

main8_1.o: main8_1.cpp
	g++ -c $<

es8_2.exe: main8_2.o funzioni.o ../PRNG/random.o
	g++ -o $@ $^

main8_2.o: main8_2.cpp
	g++ -c $<

funzioni.o: funzioni.cpp funzioni.h
	g++ -c $<

clean:
	rm *.o