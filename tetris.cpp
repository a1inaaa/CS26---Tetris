#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int main() {
    srand(time(0));
    img.W = 300;
    img.H = 600;
    const int width = 300;
    const int height = 600;
    double t = 0;

    cout << "Q: quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if(is_key_pressed('W'))
        {
            int randomNumber = rand() % 100 + 1;
            int randomR = rand() % 255 + 1;
            int randomG = rand() % 255 + 1;
            int randomB = rand() % 255 + 1;
            int c = 10;
            while(c > 0)
            {
            int i = 5;
            while(i > 0)
            {
            img.pic[i][145 + c + randomNumber][0] = randomR;
            img.pic[i][145 + c + randomNumber][1] = randomG;
            img.pic[i][145 + c + randomNumber][2] = randomB;
            i--;
            }
            c--;
            }
        }
        int  x = img.W - 1;
        int y = img.H - 1;
        int currentr = 0;
        int currentg = 0;
        int currentb = 0;
        static int currentObjectX[width * height];
        static int currentObjectY[height * width];
        int currentcounter = 0;
        static int blacklistWidth[width * height];
        static int blacklistHeight[height * width];
        int blacklistcount = 0;
        if(t + 0.01 < get_time())
                {
                    t = get_time();
        while(y > 0)
        {
            while(x > 0)
            {
                // if current pixel is not black
                if(img.pic[y][x][0] != 0 || img.pic[y][x][1] != 0 || img.pic[y][x][2] != 0)
                {
                    // save colour of current pixel
                    currentr = img.pic[y][x][0];
                    currentg = img.pic[y][x][1];
                    currentb = img.pic[y][x][2];
                    // save coordinates of current pixel
                    currentObjectX[currentcounter] = x;
                    currentObjectY[currentcounter] = y;
                    currentcounter++;
                    blacklistHeight[blacklistcount] = y;
                    blacklistWidth[blacklistcount] = x;
                    blacklistcount++;
                    // object definition loop
                    bool swap = true;
                    int tempx = x;
                    int tempy = y;
                    while(swap == true)
                    {
                    swap = false;
                    int newestcoordx = 0;
                    int newestcoordy = 0;
                    // if current pixel has another pixel of the same object to its right and that pixel has not already been checked
                    if(img.pic[tempy][tempx + 1][0] == currentr && img.pic[tempy][tempx + 1][1] == currentg && img.pic[tempy][tempx + 1][2] == currentb && img.BlacklistChecker(blacklistWidth,blacklistHeight,blacklistcount,tempx + 1,tempy) == false)
                    {
                        currentObjectX[currentcounter] = tempx + 1;
                        currentObjectY[currentcounter] = tempy;
                        currentcounter++;
                        blacklistHeight[blacklistcount] = tempy;
                        blacklistWidth[blacklistcount] = tempx + 1;
                        blacklistcount++;
                        swap = true;
                        // sets the adjacent pixels coords as the latest detected object part
                        newestcoordx = tempx + 1;
                        newestcoordy = tempy;
                    }
                    // if current pixel has another pixel of the same object under it
                    if(img.pic[tempy + 1][tempx][0] == currentr && img.pic[tempy + 1][tempx][1] == currentg && img.pic[tempy + 1][tempx][2] == currentb && img.BlacklistChecker(blacklistWidth,blacklistHeight,blacklistcount,tempx,tempy + 1) == false)
                    {
                        currentObjectX[currentcounter] = tempx;
                        currentObjectY[currentcounter] = tempy + 1;
                        currentcounter++;
                        blacklistHeight[blacklistcount] = tempy + 1;
                        blacklistWidth[blacklistcount] = tempx;
                        blacklistcount++;
                        swap = true;
                        // sets the adjacent pixels coords as the latest detected object part
                        newestcoordx = tempx;
                        newestcoordy = tempy + 1;
                    }
                    // if current pixel has another pixel of the same object to its left
                    if(img.pic[tempy][tempx - 1][0] == currentr && img.pic[tempy][tempx - 1][1] == currentg && img.pic[tempy][tempx - 1][2] == currentb && img.BlacklistChecker(blacklistWidth,blacklistHeight,blacklistcount,tempx - 1,tempy) == false)
                    {
                        currentObjectX[currentcounter] = tempx - 1;
                        currentObjectY[currentcounter] = tempy;
                        currentcounter++;
                        blacklistHeight[blacklistcount] = tempy;
                        blacklistWidth[blacklistcount] = tempx - 1;
                        blacklistcount++;
                        swap = true;
                        // sets the adjacent pixels coords as the latest detected object part
                        newestcoordx = tempx - 1;
                        newestcoordy = tempy;
                    }
                    // if current pixel has another pixel of the same object above it
                    if(img.pic[tempy - 1][tempx][0] == currentr && img.pic[tempy - 1][tempx][1] == currentg && img.pic[tempy - 1][tempx][2] == currentb && img.BlacklistChecker(blacklistWidth,blacklistHeight,blacklistcount,tempx,tempy - 1) == false)
                    {
                        currentObjectX[currentcounter] = tempx;
                        currentObjectY[currentcounter] = tempy - 1;
                        currentcounter++;
                        blacklistHeight[blacklistcount] = tempy - 1;
                        blacklistWidth[blacklistcount] = tempx;
                        blacklistcount++;
                        swap = true;
                        // sets the adjacent pixels coords as the latest detected object part
                        newestcoordx = tempx;
                        newestcoordy = tempy - 1;
                    }
                    if(newestcoordx != 0){tempx = newestcoordx;}
                    if(newestcoordy != 0){tempy = newestcoordy;}
                    }
                    int temp = 0;
                    bool blocked = false;
                    while(temp < currentcounter)
                    {
                        // if current pixel has black under it or same colour as object
                        if((img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][0] != 0 || img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][1] != 0 || img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][2] != 0)
                        && (img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][0] != currentr || img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][1] != currentg ||img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][2] != currentb ))
                        {
                            blocked = true;
                        }

                        temp++;
                    }
                    if(!blocked)
                    {
                        temp = 0;
                        while(temp < currentcounter)
                        {
                        img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][0] = img.pic[currentObjectY[temp]][currentObjectX[temp]][0]; 
                            img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][1] = img.pic[currentObjectY[temp]][currentObjectX[temp]][1];
                            img.pic[currentObjectY[temp] + 1][currentObjectX[temp]][2] = img.pic[currentObjectY[temp]][currentObjectX[temp]][2];

                            img.pic[currentObjectY[temp]][currentObjectX[temp]][0] = 0;
                            img.pic[currentObjectY[temp]][currentObjectX[temp]][1] = 0;
                            img.pic[currentObjectY[temp]][currentObjectX[temp]][2] = 0;
                            temp++;
                        }
                    }
                    currentcounter = 0;
                    
                }
                x--;
                
            }
            x = img.W;
            y--;
        }
    }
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
