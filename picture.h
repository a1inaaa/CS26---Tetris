#ifndef PICTURE_H
#define PICTURE_H
#include <string>

struct Picture {
    unsigned char pic[1000][1000][3];   // [row y][column x][colour: 0 = red, 1 = green, 2 = blue]
    int W;                              // width of the picture in use
    int H;        
    
    // A
    int a[5][5] = 
{{0,1,1,1,0},
 {1,0,0,0,1},
 {1,1,1,1,1},
 {1,0,0,0,1},
 {1,0,0,0,1}};

 // E
    int e[5][5] = 
{{1,1,1,1,1},
 {1,0,0,0,0},
 {1,1,1,1,0},
 {1,0,0,0,0},
 {1,1,1,1,1}};

// O

    int o[5][5] = 
{{0,1,1,1,0},
 {1,0,0,0,1},
 {1,0,0,0,1},
 {1,0,0,0,1},
 {0,1,1,1,0}};

  // R

    int rl[5][5] = 
{{1,1,1,1,0},
 {1,0,0,0,1},
 {1,1,1,1,0},
 {1,0,1,0,0},
 {1,0,0,1,0}};
// G
    int g[5][5] = 
{{0,1,1,1,0},
 {1,0,0,0,0},
 {1,0,1,1,1},
 {1,0,0,0,1},
 {0,1,1,1,0}};
// M
    int m[5][5] = 
{{1,0,0,0,1},
 {1,1,0,1,1},
 {1,0,1,0,1},
 {1,0,0,0,1},
 {1,0,0,0,1}};

// V
    int v[5][5] = 
{{1,0,0,0,1},
 {1,0,0,0,1},
 {1,0,0,0,1},
 {0,1,0,1,0},
 {0,0,1,0,0}};

// S
    int s[5][5] = 
{{0,1,1,1,1},
 {1,0,0,0,0},
 {0,1,1,1,0},
 {0,0,0,0,1},
 {1,1,1,1,0}};

// C
    int c[5][5] = 
{{0,1,1,1,1},
 {1,0,0,0,0},
 {1,0,0,0,0},
 {1,0,0,0,0},
 {0,1,1,1,1}};

 int numbers[10][5][5] = {
    // 0
    {{0,1,1,1,0},
     {1,0,0,0,1},
     {1,0,0,0,1},
     {1,0,0,0,1},
     {0,1,1,1,0}},

    // 1
    {{0,0,1,0,0},
     {0,1,1,0,0},
     {0,0,1,0,0},
     {0,0,1,0,0},
     {0,1,1,1,0}},

    // 2
    {{0,1,1,1,0},
     {1,0,0,0,1},
     {0,0,0,1,0},
     {0,0,1,0,0},
     {1,1,1,1,1}},

    // 3
    {{1,1,1,1,0},
     {0,0,0,0,1},
     {0,1,1,1,0},
     {0,0,0,0,1},
     {1,1,1,1,0}},

    // 4
    {{1,0,0,1,0},
     {1,0,0,1,0},
     {1,1,1,1,1},
     {0,0,0,1,0},
     {0,0,0,1,0}},

    // 5
    {{1,1,1,1,1},
     {1,0,0,0,0},
     {1,1,1,1,0},
     {0,0,0,0,1},
     {1,1,1,1,0}},

    // 6
    {{0,1,1,1,0},
     {1,0,0,0,0},
     {1,1,1,1,0},
     {1,0,0,0,1},
     {0,1,1,1,0}},

    // 7
    {{1,1,1,1,1},
     {0,0,0,0,1},
     {0,0,0,1,0},
     {0,0,1,0,0},
     {0,0,1,0,0}},

    // 8
    {{0,1,1,1,0},
     {1,0,0,0,1},
     {0,1,1,1,0},
     {1,0,0,0,1},
     {0,1,1,1,0}},

    // 9
    {{0,1,1,1,0},
     {1,0,0,0,1},
     {0,1,1,1,1},
     {0,0,0,0,1},
     {0,1,1,1,0}}
};



void DrawPattern(int pattern[5][5], int xPos, int yPos, int r, int g, int b)
{
    int y = 0;
    while(y < 5)
    {
        int x = 0;
        while(x < 5)
        {
            if(pattern[y][x] == 1)
            {
                pic[yPos + y][xPos + x][0] = r;
                pic[yPos + y][xPos + x][1] = g;
                pic[yPos + y][xPos + x][2] = b;
            }
            else
            {
                pic[yPos + y][xPos + x][0] = 0;
                pic[yPos + y][xPos + x][1] = 0;
                pic[yPos + y][xPos + x][2] = 0;
            }
            x++;
        }
        y++;
    }
}


void DrawScore(int xPos, int yPos, int r, int g, int b, int &score)
{
    // Draw SCORE
    DrawPattern(s,  xPos,      yPos, r, g, b);
    DrawPattern(c,  xPos + 6,  yPos, r, g, b);
    DrawPattern(o,  xPos + 12, yPos, r, g, b);
    DrawPattern(rl, xPos + 18, yPos, r, g, b);
    DrawPattern(e,  xPos + 24, yPos, r, g, b);

    // Convert score into a string
    std::string scoreText = std::to_string(score);

    // Draw each digit
    int i = 0;
    while(i < scoreText.length())
    {
        int digit = scoreText[i] - '0';

        DrawPattern(numbers[digit], xPos + 36 + i * 6, yPos, r, g, b);

        i++;
    }
}
};

/*

display() in helper.h shows a Picture in the window. Everything you want on the
screen (the board, the falling pieces, the score, ...) must be drawn into a
Picture by your own code.

You may change and extend this file. You design the rest of the game yourself.

*/
#endif // PICTURE_H
