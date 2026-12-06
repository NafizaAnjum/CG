#include <graphics.h>
#include<bits/stdc++.h>
using namespace std;

// Direct Line Equation
void DirectLine(int x1, int y1, int x2, int y2)
{
    float m, c, y;

    m = (float)(y2-y1)/(x2-x1);
    c = y1-m*x1;

    for(int x = x1; x <= x2; x++)
    {
        y = m*x+c;
        putpixel(x, round(y), WHITE);
    }
}

// DDA Algorithm (Textbook Method)
void DDA(int x1, int y1, int x2, int y2)
{
    float m, x, y;

    m = (float)(y2-y1)/(x2-x1);

    x = x1;
    y = y1;

    if(abs(m) <= 1)
    {
        while(x <= x2)
        {
            putpixel(round(x), round(y), YELLOW);

            x++;
            y += m;
        }
    }
    else
    {
        while(y <= y2)
        {
            putpixel(round(x), round(y), YELLOW);

            y++;
            x += 1.0/m;
        }
    }
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1, y1, x2, y2;

    cout << "Enter starting point: ";
    cin >> x1 >> y1;

    cout << "Enter ending point: ";
    cin >> x2 >> y2;

    DirectLine(x1, y1, x2, y2);
    DDA(x1, y1+50, x2, y2+50);

    getch();
    closegraph();

    return 0;
}
