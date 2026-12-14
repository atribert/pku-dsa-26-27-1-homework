#include <cstdio>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

int main()
{
    int v, a;
    scanf("%d%d", &v, &a);

    vector<vector<int>> adj(v + 1);
    vector<int> inDegree(v + 1, 0);

    for (int i = 0; i < a; i++)
    {
        int u, w;
        scanf("%d %d", &u, &w);
        adj[u].push_back(w);
        inDegree[w]++;
    }

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 1; i <= v; i++)
    {
        if (inDegree[i] == 0)
        {
            pq.push(i);
        }
    }
    bool first = true;
    while (!pq.empty())
    {
        int curr = pq.top();
        pq.pop();
        if (!first)
            printf(" ");
        printf("v%d", curr);
        first = false;

        for (int next : adj[curr])
        {
            inDegree[next]--;
            if (inDegree[next] == 0)
            {
                pq.push(next);
            }
        }
    }
    printf("\n");

    return 0;
}