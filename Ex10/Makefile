genetic_search.exe: main.o CommessoViaggiatore.o ../PRNG/random.o
	mpic++ -o $@ $^

main.o: main.cpp CommessoViaggiatore.h
	mpic++ -c $<

CommessoViaggiatore.o: CommessoViaggiatore.cpp CommessoViaggiatore.h
	g++ -c $<

clean:
	rm *.o