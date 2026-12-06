#include <graphics.h>
#include <iostream>
#include <cmath>
#include <conio.h>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int n;
    float P[3][100], T[3][3];
    float R[3][100] = {0};

    cout << "Enter number of vertices: ";
    cin >> n;

    if(n < 2 || n > 100)
    {
        closegraph();
        return 0;
    }

    cout << "Enter coordinate matrix:\n";

    for(int i = 0; i < 2; i++)
        for(int j = 0; j < n; j++)
            cin >> P[i][j];

    // Homogeneous coordinates
    for(int j = 0; j < n; j++)
        P[2][j] = 1;

    // Draw original object
    setcolor(WHITE);

    for(int i = 0; i < n; i++)
        line(P[0][i], P[1][i],
             P[0][(i+1)%n], P[1][(i+1)%n]);

    // Input transformation matrix
    cout << "Enter 3x3 transformation matrix:\n";

    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            cin >> T[i][j];

    // Matrix multiplication: R = T * P
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < n; j++)
        {
            for(int k = 0; k < 3; k++)
            {
                R[i][j] += T[i][k] * P[k][j];
            }
        }
    }

    // Display result matrix
    cout << "Transformed matrix:\n";

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < n; j++)
            cout << R[i][j] << " ";

        cout << endl;
    }

    // Draw transformed object
    setcolor(GREEN);

    for(int i = 0; i < n; i++)
        line(round(R[0][i]), round(R[1][i]),
             round(R[0][(i+1)%n]),
             round(R[1][(i+1)%n]));

    getch();
    closegraph();

    return 0;
}