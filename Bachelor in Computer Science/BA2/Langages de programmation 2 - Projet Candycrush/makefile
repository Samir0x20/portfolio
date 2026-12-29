FLAG=-g -Wall -std=c++17
FLTKCONFIG = /usr/local/bin/fltk-config
LINKFLTK     = $(shell $(FLTKCONFIG) --ldstaticflags)
LINKFLTK_GL  = $(shell $(FLTKCONFIG) --use-gl --ldstaticflags)
LINKFLTK_IMG = $(shell $(FLTKCONFIG) --use-images --ldstaticflags)
LINKFLTK_ALL = $(shell $(FLTKCONFIG) --use-images --use-gl --ldstaticflags)

candyCrush.out :
	g++ $(FLAG) -o candyCrush.out ./*.cpp $(LINKFLTK) $(LINKFLTK_GL) $(LINKFLTK_IMG) $(LINKFLTK_ALL)

clean:
	rm -rf ./*.out