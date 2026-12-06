
#include <graphics.h>
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int n;
    int x[20], y[20];

    cout << "Enter number of polygon vertices: ";
    cin >> n;

    cout << "Enter polygon coordinates:\n";
    for(int i = 0; i < n; i++)
    {
        cin >> x[i] >> y[i];
    }

    // Draw polygon
    setcolor(WHITE);
    for(int i = 0; i < n; i++)
    {
        line(x[i], y[i], x[(i+1)%n], y[(i+1)%n]);
    }

    // Scan Line Algorithm
    for(int scanY = 0; scanY < getmaxy(); scanY++)
    {
        int inter[20];
        int count = 0;

        for(int i = 0; i < n; i++)
        {
            int j = (i+1)%n;

            if((y[i] <= scanY && y[j] > scanY) || (y[j] <= scanY && y[i] > scanY))
            {
                int xIntersect = x[i] + (scanY - y[i]) * (x[j] - x[i]) / (y[j] - y[i]);
                inter[count++] = xIntersect;
            }
        }

        // Sort intersection points
        sort(inter, inter + count);

        // Fill between intersection pairs
        setcolor(GREEN);
        for(int i = 0; i < count - 1; i += 2)
        {
            line(inter[i], scanY, inter[i+1], scanY);
        }
    }

    getch();
    closegraph();

    return 0;
}
