CXX = g++
CXXFLAGS = -std=c++17 -Wall -Isrc
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
SRC = src/main.cpp src/PlayerCar.cpp src/EnemyCar.cpp src/Game.cpp
OUT = build/CarDodgeGame

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBS)

clean:
	rm -f $(OUT)
