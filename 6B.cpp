#include <cstdio>

using namespace std;

const int MAXN = 100005;
int fa[MAXN * 2];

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
    int T;
    scanf("%d", &T);
    while (T--)
    {
        int N, M;
        scanf("%d%d", &N, &M);
        for (int i = 0; i <= 2 * N; i++)
        {
            fa[i] = i;
        }
        while (M--)
        {
            char op[2];
            int a, b;
            scanf("%s%d%d", op, &a, &b);
            if (op[0] == 'D')
            {
                unite(a, b + N);
                unite(b, a + N);
            }
            else
            {
                if (find(a) == find(b))
                {
                    printf("In the same gang.\n");
                }
                else if (find(a) == find(b + N))
                {
                    printf("In different gangs.\n");
                }
                else
                {
                    printf("Not sure yet.\n");
                }
            }
        }
    }

    return 0;
}