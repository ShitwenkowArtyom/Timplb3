CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TESTLIBS = -lUnitTest++

all: gronsfeld transposition

tests: test_gronsfeld test_transposition

gronsfeld: main_gronsfeld.o modAlphaCipher.o
	$(CXX) $(CXXFLAGS) -o $@ $^

transposition: main_transposition.o transpositionCipher.o
	$(CXX) $(CXXFLAGS) -o $@ $^

test_gronsfeld: test_gronsfeld.o modAlphaCipher.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(TESTLIBS)

test_transposition: test_transposition.o transpositionCipher.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(TESTLIBS)

main_gronsfeld.o: main_gronsfeld.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

modAlphaCipher.o: modAlphaCipher.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

main_transposition.o: main_transposition.cpp transpositionCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

transpositionCipher.o: transpositionCipher.cpp transpositionCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

test_gronsfeld.o: test_gronsfeld.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

test_transposition.o: test_transposition.cpp transpositionCipher.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: tests
	./test_gronsfeld
	./test_transposition

clean:
	rm -f *.o gronsfeld transposition test_gronsfeld test_transposition

.PHONY: all clean tests test
