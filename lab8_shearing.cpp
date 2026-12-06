#include <graphics.h>
#include <iostream>
#include <cmath>
#include <conio.h>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int n, choice;
    float x[100], y[100], X[100], Y[100];
    float shx, shy;

    cout << "Enter number of vertices: ";
    cin >> n;

    if(n < 2 || n > 100)
    {
        closegraph();
        return 0;
    }

    cout << "Enter coordinates:\n";

    for(int i = 0; i < n; i++)
        cin >> x[i] >> y[i];

    // Draw original polygon
    setcolor(WHITE);

    for(int i = 0; i < n; i++)
        line(x[i], y[i], x[(i+1)%n], y[(i+1)%n]);

    cout << "1. X-axis Shearing\n";
    cout << "2. Y-axis Shearing\n";
    cout << "3. Combined X-Y Shearing\n";
    cout << "Enter choice: ";
    cin >> choice;

    if(choice == 1)
    {
        cout << "Enter shx: ";
        cin >> shx;

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i] + shx*y[i];
            Y[i] = y[i];
        }
    }

    else if(choice == 2)
    {
        cout << "Enter shy: ";
        cin >> shy;

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i];
            Y[i] = y[i] + shy*x[i];
        }
    }

    else if(choice == 3)
    {
        cout << "Enter shx and shy: ";
        cin >> shx >> shy;

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i] + shx*y[i];
            Y[i] = y[i] + shy*x[i];
        }
    }

    else
    {
        closegraph();
        return 0;
    }

    // Draw transformed polygon
    setcolor(GREEN);

    for(int i = 0; i < n; i++)
        line(round(X[i]), round(Y[i]),
             round(X[(i+1)%n]), round(Y[(i+1)%n]));

    getch();
    closegraph();

    return 0;
}