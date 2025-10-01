all: es1a.exe es1b.exe

es1a.exe: main1a.o ../PRNG/random.o
	g++ -o $@ $^

main1a.o: main1a.cpp
	g++ -c $<

es1b.exe: main1b.o ../PRNG/random.o
	g++ -o $@ $^

main1b.o: main1b.cpp
	g++ -c $<