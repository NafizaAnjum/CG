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
    float tx, ty, sx, sy, a;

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

    cout << "1. Coordinate Translation\n";
    cout << "2. Coordinate Rotation\n";
    cout << "3. Coordinate Scaling\n";
    cout << "Enter choice: ";
    cin >> choice;

    if(choice == 1)
    {
        cout << "Enter tx and ty: ";
        cin >> tx >> ty;

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i] - tx;
            Y[i] = y[i] - ty;
        }
    }

    else if(choice == 2)
    {
        cout << "Enter rotation angle: ";
        cin >> a;

        a = a * 3.1416 / 180;

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i]*cos(a) + y[i]*sin(a);
            Y[i] = -x[i]*sin(a) + y[i]*cos(a);
        }
    }

    else if(choice == 3)
    {
        cout << "Enter sx and sy: ";
        cin >> sx >> sy;

        if(sx == 0 || sy == 0)
        {
            cout << "Invalid scaling factor";
            closegraph();
            return 0;
        }

        for(int i = 0; i < n; i++)
        {
            X[i] = x[i]/sx;
            Y[i] = y[i]/sy;
        }
    }

    else
    {
        closegraph();
        return 0;
    }

    // Draw transformed coordinate representation
    setcolor(GREEN);

    for(int i = 0; i < n; i++)
        line(round(X[i]), round(Y[i]),
             round(X[(i+1)%n]), round(Y[(i+1)%n]));

    // Display new coordinates
    cout << "Transformed coordinates:\n";

    for(int i = 0; i < n; i++)
        cout << X[i] << " " << Y[i] << endl;

    getch();
    closegraph();

    return 0;
}