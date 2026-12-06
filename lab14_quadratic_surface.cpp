
#include <graphics.h>
#include <iostream>
#include <cmath>
#include <conio.h>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x, y;
    int px, py;
    int scale = 4;

    // Draw the quadratic surface
    setcolor(GREEN);

    // Lines along the x direction
    for (y = -20; y <= 20; y += 2)
    {
        for (x = -20; x <= 20; x++)
        {
            float z = (x * x + y * y) / 20.0;

            px = 320 + (x - y) * scale;
            py = 100 + (x + y) * 2 + z * 2;

            if (x == -20)
                moveto(px, py);
            else
                lineto(px, py);
        }
    }

    // Lines along the y direction
    setcolor(YELLOW);

    for (x = -20; x <= 20; x += 2)
    {
        for (y = -20; y <= 20; y++)
        {
            float z = (x * x + y * y) / 20.0;

            px = 320 + (x - y) * scale;
            py = 100 + (x + y) * 2 + z * 2;

            if (y == -20)
                moveto(px, py);
            else
                lineto(px, py);
        }
    }

    getch();
    closegraph();

    return 0;
}
