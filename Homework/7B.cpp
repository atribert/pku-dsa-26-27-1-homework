#include <iostream>
#include <string>
#include <map>

using namespace std;

const int INF = 1e9;
const int MAXP = 35;

int dist[MAXP][MAXP]; // dist[i][j] 表示 i 到 j 的最短距离
int nxt[MAXP][MAXP];  // nxt[i][j] 表示从 i 到 j 最短路上的下一步节点
string names[MAXP];
map<string, int> nameToId;

int main()
{
    int P;
    if (!(cin >> P))
        return 0;

    // 1. 读入地点并建立名称与编号的双向映射
    for (int i = 0; i < P; i++)
    {
        cin >> names[i];
        nameToId[names[i]] = i;
    }

    // 初始化距离矩阵与路径矩阵
    for (int i = 0; i < P; i++)
    {
        for (int j = 0; j < P; j++)
        {
            dist[i][j] = (i == j) ? 0 : INF;
            nxt[i][j] = -1;
        }
    }

    // 2. 读入道路（无向图 + 防止重边覆盖更短路径）
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; i++)
    {
        string s1, s2;
        int w;
        cin >> s1 >> s2 >> w;
        int u = nameToId[s1];
        int v = nameToId[s2];
        if (w < dist[u][v])
        {
            dist[u][v] = dist[v][u] = w;
            nxt[u][v] = v;
            nxt[v][u] = u;
        }
    }

    // 3. Floyd 算法求任意两点最短路并记录路径
    for (int k = 0; k < P; k++)
    {
        for (int i = 0; i < P; i++)
        {
            for (int j = 0; j < P; j++)
            {
                if (dist[i][k] < INF && dist[k][j] < INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nxt[i][j] = nxt[i][k];
                }
            }
        }
    }

    // 4. 处理 R 次查询并按格式输出路径
    int R;
    cin >> R;
    for (int i = 0; i < R; i++)
    {
        string startName, endName;
        cin >> startName >> endName;
        int curr = nameToId[startName];
        int target = nameToId[endName];

        cout << names[curr];
        while (curr != target)
        {
            int nextNode = nxt[curr][target];
            cout << "->(" << dist[curr][nextNode] << ")->" << names[nextNode];
            curr = nextNode;
        }
        cout << "\n";
    }

    return 0;
}