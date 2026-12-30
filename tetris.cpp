#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int main() {
    img.W = 300;
    img.H = 600;
    //the position on the board of the shape, from its top leftmost
    int shapeX = 0;
    int shapeY = 0;
    int game[20][10] = {0};
    int currentShape[4][4] = {{0,1,0,0},
                              {1,1,1,0},
                              {0,0,0,0},
                              {0,0,0,0}};
    cout << "Q: quit\n";
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        bool canGoDown = true;
        int y = 0;
        while(y < 4)
        {
            int x = 0;
            while(x < 4)
            {
                if(currentShape[y][x] == 1)
                {
                    if(shapeY + y + 1 >= 20 || game[shapeY + y + 1][shapeX + x] == 1)
                    {
                        canGoDown = false;
                    }
                }
                x++;
            }
            y++;
        }
        if(canGoDown)
        {
            cout << "can go down \n";
            shapeY++;
        }
        y = 0;
        double time = get_time();
        while(y < 20)
        {
            if(time + 0.1 < get_time())
            {
                time = get_time();
                int x = 0;
                while(x < 10)
                {
                    cout << game[y][x] << ' ';
                    x++;
                }
                y++;
                cout << '\n';
            }
        }
        system("cls");
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
