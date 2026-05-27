out/game.out : o out o/root.o o/Dstart.o o/Dloop.o o/wadreader.o o/lumpreader.o o/map.o o/playpal.o o/renderline.o o/rendercircle.o
	cc o/root.o o/Dstart.o o/Dloop.o o/wadreader.o o/lumpreader.o o/map.o o/playpal.o o/renderline.o o/rendercircle.o -o out/game.out -lSDL2 -lm

o : 
	mkdir o
out : 
	mkdir out

o/root.o : code/root.c code/base/Dstart.h o
	cc -c code/root.c -o o/root.o -I code
o/Dstart.o : code/base/Dstart.c code/state.h code/render/renderstate.h code/game/gamestate.h
	cc -c code/base/Dstart.c -o o/Dstart.o -I code
o/Dloop.o : code/base/Dloop.c code/base/Dloop.h
	cc -c code/base/Dloop.c -o o/Dloop.o -I code
o/wadreader.o : code/base/wadreader.c code/base/wadreader.h
	cc -c code/base/wadreader.c -o o/wadreader.o -I code
o/lumpreader.o : code/base/lumpreader.c code/base/lumpreader.h code/base/wadreader.h
	cc -c code/base/lumpreader.c -o o/lumpreader.o -I code
o/map.o : code/base/map.c
	cc -c code/base/map.c -o o/map.o -I code
o/playpal.o : code/render/playpal.c code/render/playpal.h
	cc -c code/render/playpal.c -o o/playpal.o -I code
o/renderline.o : code/render/renderline.c
	cc -c code/render/renderline.c -o o/renderline.o -I code
o/rendercircle.o : code/render/rendercircle.c
	cc -c code/render/rendercircle.c -o o/rendercircle.o -I code

run : out/game.out
	./r.sh

clean : 
	rm out o -r
