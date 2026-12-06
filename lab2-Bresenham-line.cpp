#include <graphics.h>
#include <iostream>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1, y1, x2, y2;

    cout << "Enter starting point: ";
    cin >> x1 >> y1;

    cout << "Enter ending point: ";
    cin >> x2 >> y2;

    int x = x1, y = y1;

    int dx = x2 - x1;
    int dy = y2 - y1;

    int dS = 2 * dy;
    int dT = 2 * (dy - dx);

    int d = 2 * dy - dx;

    putpixel(x, y, WHITE);

    while (x < x2)
    {
        x++;

        if (d < 0)
        {
            d = d + dS;
        }
        else
        {
            y++;
            d = d + dT;
        }

        putpixel(x, y, WHITE);
    }

    getch();
    closegraph();

    return 0;
}
