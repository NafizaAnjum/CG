#include <graphics.h>
#include <iostream>
using namespace std;

int xmin = 100, ymin = 100;
int xmax = 400, ymax = 300;

void liangBarsky(int x1, int y1, int x2, int y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float p[4] = {-dx, dx, -dy, dy};

    float q[4] = {
        x1 - xmin,
        xmax - x1,
        y1 - ymin,
        ymax - y1
    };

    float u1 = 0, u2 = 1;

    for (int i = 0; i < 4; i++)
    {
        if (p[i] == 0)
        {
            if (q[i] < 0)
                return;
        }
        else
        {
            float t = q[i] / p[i];

            if (p[i] < 0)
            {
                if (t > u2)
                    return;

                if (t > u1)
                    u1 = t;
            }
            else
            {
                if (t < u1)
                    return;

                if (t < u2)
                    u2 = t;
            }
        }
    }

    int nx1 = x1 + u1 * dx;
    int ny1 = y1 + u1 * dy;

    int nx2 = x1 + u2 * dx;
    int ny2 = y1 + u2 * dy;

    setcolor(GREEN);
    line(nx1, ny1, nx2, ny2);
}


int main()
{
    int gd = DETECT, gm;

    int x1, y1, x2, y2;

    cout << "Enter line coordinates (x1 y1 x2 y2): ";
    cin >> x1 >> y1 >> x2 >> y2;

    initgraph(&gd, &gm, "");

    // Draw clipping window
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    // Draw original line
    setcolor(RED);
    line(x1, y1, x2, y2);

    // Apply Liang-Barsky algorithm
    liangBarsky(x1, y1, x2, y2);

    getch();
    closegraph();

    return 0;
}
