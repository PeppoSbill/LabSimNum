all: es1.exe es2a.exe es2b.exe

es1.exe: main1.o ../PRNG/random.o
	g++ -o $@ $^

es2a.exe: main2a.o ../PRNG/random.o
	g++ -o $@ $^

es2b.exe: main2b.o ../PRNG/random.o
	g++ -o $@ $^

main1.o: main1.cpp
	g++ -c $<

main2a.o: main2a.cpp
	g++ -c $<

main2b.o: main2b.cpp
	g++ -c $<

clean:
	rm *.o