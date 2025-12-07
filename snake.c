#include <curses.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) 
{
WINDOW *win;
int 	posX = 0, posY = 0,
	dirX = 1, dirY = 0,
	foodX, foodY,
	pressed;

win = initscr();
keypad(win,true);
nodelay(win,true);

foodX = rand() % 20;
foodY = rand() % 20;

while(true) {
    	pressed = wgetch(win);
    	if(pressed == KEY_LEFT) {
        	dirX = -1;
        	dirY = 0;
    		}

	else if(pressed == KEY_RIGHT) {
        	dirX = 1;
        	dirY = 0;
    		}

	else if(pressed == KEY_UP) {
        	dirX = 0;
        	dirY = -1;
        	}

	else if(pressed == KEY_DOWN) {
        	dirX = 0;
        	dirY = 1;
    		}

    	posX += dirX;
    	posY += dirY;

    	erase();

    	mvaddstr(posY, posX, "*");
    	mvaddstr(foodY, foodX, "&");

    	if(foodX == posX && foodY == posY) {
        	foodX = rand() % 20;
        	foodY = rand() % 20;
    		}

    	usleep(100000);
	}

endwin();
return(0);
}
