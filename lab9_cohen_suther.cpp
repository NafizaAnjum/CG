
#include <graphics.h>
#include <iostream>
using namespace std;

int xmin = 100, ymin = 100;
int xmax = 400, ymax = 300;

int getCode(int x, int y)
{
    int code = 0;

    if (y < ymin) code |= 8;
    if (y > ymax) code |= 4;
    if (x > xmax) code |= 2;
    if (x < xmin) code |= 1;

    return code;
}

void clipLine(int x1, int y1, int x2, int y2)
{
    int c1 = getCode(x1, y1);
    int c2 = getCode(x2, y2);

    while (true)
    {
        if (c1 == 0 && c2 == 0)
        {
            setcolor(GREEN);
            line(x1, y1, x2, y2);
            break;
        }

        if (c1 & c2)
        {
            break;
        }

        int c;
        float x, y;

        c = (c1 != 0) ? c1 : c2;

        if (c & 8)
        {
            x = x1 + (x2-x1) * (ymin-y1)/(float)(y2-y1);
            y = ymin;
        }
        else if (c & 4)
        {
            x = x1 + (x2-x1) *  (ymax-y1)/(float)(y2-y1);
            y = ymax;
        }
        else if (c & 2)
        {
            y = y1 + (y2-y1) *  (xmax-x1)/(float)(x2-x1);
            x = xmax;
        }
        else
        {
            y = y1 + (y2-y1) *   (xmin-x1)/(float)(x2-x1);
            x = xmin;
        }

        if (c == c1)
        {
            x1 = x;
            y1 = y;
            c1 = getCode(x1, y1);
        }
        else
        {
            x2 = x;
            y2 = y;
            c2 = getCode(x2, y2);
        }
    }
}


int main()
{
    int gd = DETECT, gm;
    int x1, y1, x2, y2;

    // User input
    cout << "Enter clipping window coordinates: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    cout << "Enter line coordinates (x1 y1 x2 y2): ";
    cin >> x1 >> y1 >> x2 >> y2;

    initgraph(&gd, &gm, "");

    // Draw clipping window
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    // Draw original line
    setcolor(RED);
    line(x1, y1, x2, y2);

    // Apply Cohen-Sutherland algorithm
    clipLine(x1, y1, x2, y2);

    getch();
    closegraph();

    return 0;
}
