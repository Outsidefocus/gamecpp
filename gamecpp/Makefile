CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
TARGET = racing_game
OBJS = main.o Car.o Game.o Track.o Opponent.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Game.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Car.o: Car.cpp Car.h
	$(CXX) $(CXXFLAGS) -c Car.cpp

Game.o: Game.cpp Game.h Car.h Track.h Opponent.h InputHandler.h
	$(CXX) $(CXXFLAGS) -c Game.cpp

Track.o: Track.cpp Track.h Car.h Opponent.h
	$(CXX) $(CXXFLAGS) -c Track.cpp

Opponent.o: Opponent.cpp Opponent.h Car.h Track.h
	$(CXX) $(CXXFLAGS) -c Opponent.cpp

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)