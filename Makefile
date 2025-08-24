CXX = g++
CXXFLAGS = -std=c++23 -I/opt/homebrew/opt/sfml@2/include -I./main/header/
LDFLAGS = -L/opt/homebrew/opt/sfml@2/lib -lsfml-graphics -lsfml-window -lsfml-system
TARGET = ox
SRCS = main/implementation/2048.cpp main/implementation/gui.cpp main/implementation/MainMenu.cpp main/implementation/LoginScreen.cpp main/implementation/Player.cpp main/implementation/Queue.cpp 

all:
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
