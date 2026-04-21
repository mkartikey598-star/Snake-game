RAYLIB_INC=/opt/homebrew/opt/raylib/include
RAYLIB_LIB=/opt/homebrew/opt/raylib/lib
CXX=g++
CXXFLAGS=-std=c++17 -I$(RAYLIB_INC) -Wall -Wextra -g
LDFLAGS=-L$(RAYLIB_LIB) -lraylib
SRC=snakegame.cpp
OUT=snakegame

all: $(OUT)

$(OUT): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

run: all
	pkill -f $(OUT) || true
	./$(OUT)

clean:
	pkill -f $(OUT) || true
	rm -f $(OUT)

.PHONY: all run clean
