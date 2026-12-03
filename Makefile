CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRC = main.cpp Keeper.cpp Base.cpp Poet.cpp Novelist.cpp SciFi.cpp Exceptions.cpp Utils.cpp
lab1: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o lab1
clean:
	rm -f lab1
