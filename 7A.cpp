#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge
{
    int u, v, w;
};

bool cmp(const Edge &a, const Edge &b)
{
    return a.w < b.w;
}

int parent[30];

int findRoot(int x)
{
    if (parent[x] == x)
        return x;
    return parent[x] = findRoot(parent[x]);
}

int main()
{
    int n;
    cin >> n;

    vector<Edge> edges;

    for (int i = 0; i < n - 1; i++)
    {
        char startChar;
        int k;
        cin >> startChar >> k;
        int u = startChar - 'A'; // 字母转数字 0 ~ 25

        for (int j = 0; j < k; j++)
        {
            char endChar;
            int w;
            cin >> endChar >> w;
            int v = endChar - 'A';
            edges.push_back({u, v, w}); // 存入边表
        }
    }

    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    sort(edges.begin(), edges.end(), cmp);

    int totalWeight = 0;
    int edgeCount = 0;

    for (int i = 0; i < edges.size(); i++)
    {
        int rootU = findRoot(edges[i].u);
        int rootV = findRoot(edges[i].v);

        if (rootU != rootV)
        {
            parent[rootU] = rootV;
            totalWeight += edges[i].w;
            edgeCount++;
            if (edgeCount == n - 1)
                break;
        }
    }

    cout << totalWeight << endl;
    return 0;
}