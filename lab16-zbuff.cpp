#include <graphics.h>
#include <iostream>
#include <conio.h>
using namespace std;

int main()
{
    initwindow(640, 480);

    const int W = 640, H = 480;

    static int zbuffer[640][480];

    // Initialize Z-buffer
    for(int x = 0; x < W; x++)
    {
        for(int y = 0; y < H; y++)
        {
            zbuffer[x][y] = 9999;
        }
    }

    cleardevice();

    // First polygon (Red)
    for(int x = 100; x <= 350; x++)
    {
        for(int y = 100; y <= 300; y++)
        {
            int z = 200;

            if(z < zbuffer[x][y])
            {
                zbuffer[x][y] = z;
                putpixel(x, y, RED);
            }
        }
    }

    // Second polygon (Green)
    for(int x = 200; x <= 450; x++)
    {
        for(int y = 150; y <= 350; y++)
        {
            int z = 100;

            if(z < zbuffer[x][y])
            {
                zbuffer[x][y] = z;
                putpixel(x, y, GREEN);
            }
        }
    }

    getch();
    closegraph();

    return 0;
} 