#include <graphics.h>
#include <bits/stdc++.h>
#include <conio.h>
using namespace std;

struct Point
{
    float x, y;
};

int xmin = 150, ymin = 100;
int xmax = 450, ymax = 350;

// Check whether point is inside
bool inside(Point p, int edge)
{
    if(edge == 0) return p.x >= xmin;
    if(edge == 1) return p.x <= xmax;
    if(edge == 2) return p.y >= ymin;

    return p.y <= ymax;
}

// Calculate intersection point
Point intersect(Point p, Point q, int edge)
{
    Point r;

    if(edge == 0 || edge == 1)
    {
        r.x = (edge == 0) ? xmin : xmax;

        r.y = p.y + (q.y-p.y) * (r.x-p.x)/(q.x-p.x);
    }
    else
    {
        r.y = (edge == 2) ? ymin : ymax;

        r.x = p.x + (q.x-p.x) * (r.y-p.y)/(q.y-p.y);
    }
    return r;
}

// Clip polygon against one boundary
vector<Point> clip(vector<Point> poly, int edge)
{
    vector<Point> output;
    int n = poly.size();

    for(int i = 0; i < n; i++)
    {
        Point p = poly[i];
        Point q = poly[(i+1)%n];

        // Inside to Inside
        if(inside(p, edge) && inside(q, edge))
        {
            output.push_back(q);
        }

        // Inside to Outside
        else if(inside(p, edge) && !inside(q, edge))
        {
            output.push_back(intersect(p, q, edge));
        }

        // Outside to Inside
        else if(!inside(p, edge) && inside(q, edge))
        {
            output.push_back(intersect(p, q, edge));
            output.push_back(q);
        }
    }

    return output;
}

// Draw polygon
void draw(vector<Point> poly, int color)
{
    setcolor(color);

    int n = poly.size();

    for(int i = 0; i < n; i++)
    {
        line(round(poly[i].x), round(poly[i].y), round(poly[(i+1)%n].x), round(poly[(i+1)%n].y));
    }
}

int main()
{
    initwindow(640, 480);

    int n;
    Point p;
    vector<Point> poly;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter polygon coordinates:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> p.x >> p.y;
        poly.push_back(p);
    }

    // Draw clipping window
    setcolor(YELLOW);
    rectangle(xmin, ymin, xmax, ymax);

    // Draw original polygon
    draw(poly, WHITE);

    // Clip against four boundaries
    for(int edge = 0; edge < 4; edge++)
    {
        poly = clip(poly, edge);
    }

    // Draw clipped polygon
    draw(poly, GREEN);

    getch();
    closegraph();

    return 0;
}