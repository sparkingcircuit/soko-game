cc=cc
flags=
# Raylib libraries
libs=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11
# libs=
warnings=-Wall -Wextra
name=soko-game

all:
	$(cc) main.c $(flags) $(libs) -o $(name) $(warnings)
