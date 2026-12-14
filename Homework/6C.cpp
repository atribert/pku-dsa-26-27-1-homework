#include <cstdio>

using namespace std;

const int MAXN = 50005;
int fa[MAXN];

int find(int x)
{
    if (fa[x] == x)
    {
        return x;
    }
    else
    {
        fa[x] = find(fa[x]);
        return fa[x];
    }
}

void unite(int x, int y)
{
    int rx = find(x), ry = find(y);
    if (rx != ry)
    {
        fa[rx] = ry;
    }
}

int main()
{
    int n, m;
    int caseNum = 0;
    while (scanf("%d%d", &n, &m))
    {
        if (n == 0 && m == 0)
        {
            return 0;
        }
        for (int i = 1; i <= n; i++)
        {
            fa[i] = i;
        }
        for (int i = 0; i < m; i++)
        {
            int a, b;
            scanf("%d%d", &a, &b);
            unite(a, b);
        }
        int ans = 0;
        for (int i = 1; i <= n; i++)
        {
            if (fa[i] == i)
            {
                ans++;
            }
        }
        printf("Case %d: %d\n", ++caseNum, ans);
    }
}