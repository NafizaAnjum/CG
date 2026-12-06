
#include <graphics.h>
#include <iostream>
#include <cmath>
using namespace std;

// Function to plot 8 symmetric points
void plot8(int xc, int yc, int x, int y, int color)
{
    putpixel(xc + x, yc + y, color);
    putpixel(xc + y, yc + x, color);
    putpixel(xc - y, yc + x, color);
    putpixel(xc - x, yc + y, color);
    putpixel(xc - x, yc - y, color);
    putpixel(xc - y, yc - x, color);
    putpixel(xc + y, yc - x, color);
    putpixel(xc + x, yc - y, color);
}

// 1. Symmetric Point Method
void symmetricCircle(int xc, int yc, int r)
{
    int x = 0, y = r;

    while (x <= y)
    {
        plot8(xc, yc, x, y, WHITE);
        x++;
        y = round(sqrt(r * r - x * x));
    }
}

// 2. Second-Order Polynomial Method
void polynomialCircle(int xc, int yc, int r)
{
    for (int x = 0; x <= r / sqrt(2); x++)
    {
        int y = round(sqrt(r * r - x * x));

        plot8(xc, yc, x, y, YELLOW);
    }
}

// 3. Trigonometric Method
void trigonometricCircle(int xc, int yc, int r)
{
    for (float angle = 0; angle <= 3.14159 / 4; angle += 0.01)
    {
        int x = round(r * cos(angle));
        int y = round(r * sin(angle));

        plot8(xc, yc, x, y, LIGHTGREEN);
    }
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int r;

    cout << "Enter circle radius: ";
    cin >> r;

    symmetricCircle(150, 200, r);
    polynomialCircle(350, 200, r);
    trigonometricCircle(550, 200, r);

    getch();
    closegraph();

    return 0;
}
