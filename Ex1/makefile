all: 1_1e2.exe 1_3.exe 2.exe 3.exe

1_1e2.exe: main1_1e2.o ../PRNG/random.o
	g++ -o $@ $^

1_3.exe: main1_3.o ../PRNG/random.o
	g++ -o $@ $^

2.exe: main2.o ../PRNG/random.o
	g++ -o $@ $^

3.exe: main3.o ../PRNG/random.o
	g++ -o $@ $^

main1_1e2.o: main1_1e2.cpp
	g++ -c $<

main1_3.o: main1_3.cpp
	g++ -c $<

main2.o: main2.cpp
	g++ -c $<

main3.o: main3.cpp
	g++ -c $<

clean:
	rm *.o