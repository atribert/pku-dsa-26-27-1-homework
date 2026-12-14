#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

struct point
{
    int x;
    int y;
    int z;
};

struct pointpair
{
    point p1;
    point p2;
    int dist;
};

int main()
{
    int n;
    cin >> n;

    vector<point> pts(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> pts[i].x >> pts[i].y >> pts[i].z;
    }

    vector<pointpair> pairs;
    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            int dx = pts[i].x - pts[j].x;
            int dy = pts[i].y - pts[j].y;
            int dz = pts[i].z - pts[j].z;
            pairs.push_back({pts[i], pts[j], dx * dx + dy * dy + dz * dz});
        }
    }

    stable_sort(pairs.begin(), pairs.end(), [](const pointpair &a, const pointpair &b)
                { return a.dist > b.dist; });

    cout << fixed << setprecision(2);
    for (const auto &item : pairs)
    {
        cout << "(" << item.p1.x << "," << item.p1.y << "," << item.p1.z << ")-"
             << "(" << item.p2.x << "," << item.p2.y << "," << item.p2.z << ")="
             << sqrt(item.dist) << "\n";
    }