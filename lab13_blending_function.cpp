
#include <graphics.h>
#include <iostream>
#include <conio.h>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    float x[4], y[4];

    cout << "Enter four control points (x y):\n";

    for (int i = 0; i < 4; i++)
    {
        cout << "P" << i << ": ";
        cin >> x[i] >> y[i];
    }

    // Draw control points
    setcolor(RED);

    for (int i = 0; i < 4; i++)
    {
        circle(x[i], y[i], 4);
    }

    // Draw control polygon
    setcolor(WHITE);

    for (int i = 0; i < 3; i++)
    {
        line(x[i], y[i], x[i + 1], y[i + 1]);
    }

    // Draw Bezier curve
    setcolor(GREEN);

    for (float t = 0; t <= 1; t += 0.001)
    {
        float b0 = (1 - t) * (1 - t) * (1 - t);
        float b1 = 3 * t * (1 - t) * (1 - t);
        float b2 = 3 * t * t * (1 - t);
        float b3 = t * t * t;

        float px = b0 * x[0] + b1 * x[1] + b2 * x[2] + b3 * x[3];
        float py = b0 * y[0] + b1 * y[1] + b2 * y[2] + b3 * y[3];

        putpixel((int)px, (int)py, GREEN);
    }

    getch();
    closegraph();

    return 0;
}
