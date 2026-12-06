
#include <graphics.h>
#include <iostream>
using namespace std;

#define MAX 20

struct Point
{
    float x, y;
};

Point polygon[MAX], result[MAX];

int n, count = 0;

int xmin = 150, ymin = 100;
int xmax = 450, ymax = 350;

// Add point to result
void addPoint(float x, float y)
{
    result[count].x = x;
    result[count].y = y;
    count++;
}

// Weiler-Atherton style boundary traversal
void clipPolygon()
{
    // Clip against left boundary
    for (int i = 0; i < n; i++)
    {
        Point p = polygon[i];
        if (p.x >= xmin)   addPoint(p.x, p.y);
    }

    // Clip against right boundary
    int temp = count;
    count = 0;

    for (int i = 0; i < temp; i++)
    {
        if (result[i].x <= xmax) addPoint(result[i].x, result[i].y);
    }

    // Clip against top boundary
    temp = count;
    count = 0;

    for (int i = 0; i < temp; i++)
    {
        if (result[i].y >= ymin)  addPoint(result[i].x, result[i].y);
    }

    // Clip against bottom boundary
    temp = count;
    count = 0;

    for (int i = 0; i < temp; i++)
    {
        if (result[i].y <= ymax)   addPoint(result[i].x, result[i].y);
    }
}

int main()
{
    int gd = DETECT, gm;

    cout << "Enter number of polygon vertices: ";
    cin >> n;

    cout << "Enter polygon coordinates:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> polygon[i].x >> polygon[i].y;
    }

    initgraph(&gd, &gm, "");

    // Draw clipping window
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    // Draw original polygon
    setcolor(RED);

    for (int i = 0; i < n; i++)
    {
        line(polygon[i].x, polygon[i].y, polygon[(i + 1) % n].x, polygon[(i + 1) % n].y);
    }

    clipPolygon();

    // Draw clipped polygon
    if (count >= 3)
    {
        setcolor(GREEN);

        for (int i = 0; i < count; i++)
        {
            line(result[i].x, result[i].y, result[(i + 1) % count].x, result[(i + 1) % count].y);
        }
    }

    getch();
    closegraph();

    return 0;
}
