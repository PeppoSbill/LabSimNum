genetic_search.exe: main.o CommessoViaggiatore.o ../PRNG/random.o
	g++ -o $@ $^

main.o: main.cpp CommessoViaggiatore.h
	g++ -c $<

CommessoViaggiatore.o: CommessoViaggiatore.cpp CommessoViaggiatore.h
	g++ -c $<

clean:
	rm *.o