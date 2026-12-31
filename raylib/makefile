# snake avec raylib : make, puis ./snake-raylib (ou ./snake-raylib triche)
# raylib est cherchee dans /usr/local ; sinon : make RAYLIB=/autre/dossier

RAYLIB = /usr/local
CC = cc
CFLAGS = -std=gnu99 -O2 -I$(RAYLIB)/include

ifeq ($(shell uname),Darwin)
LIBS = -framework Cocoa -framework IOKit -framework OpenGL -framework QuartzCore -framework CoreFoundation
else
LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

snake-raylib: snake-raylib.c
	$(CC) $(CFLAGS) snake-raylib.c -o snake-raylib -L$(RAYLIB)/lib -lraylib $(LIBS)

clean mrproper:
	rm -f snake-raylib

.PHONY: clean mrproper
