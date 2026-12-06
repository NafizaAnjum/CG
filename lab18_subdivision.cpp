
#include <graphics.h>
#include <iostream>
using namespace std;

void subdivision(int x1, int y1, int x2, int y2, int level)
{
    // Stop subdivision
    if(level == 0)
    {
        rectangle(x1, y1, x2, y2);
        return;
    }

    int mx = (x1 + x2) / 2;
    int my = (y1 + y2) / 2;

    // Divide area into four parts
    subdivision(x1, y1, mx, my, level - 1);
    subdivision(mx, y1, x2, my, level - 1);
    subdivision(x1, my, mx, y2, level - 1);
    subdivision(mx, my, x2, y2, level - 1);
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int level;

    cout << "Enter subdivision level (1-5): ";
    cin >> level;

    if(level < 1 || level > 5)
    {
        cout << "Invalid level!";
        getch();
        closegraph();
        return 0;
    }

    setcolor(GREEN);

    subdivision(50, 50, 590, 430, level);

    getch();
    closegraph();

    return 0;
}
