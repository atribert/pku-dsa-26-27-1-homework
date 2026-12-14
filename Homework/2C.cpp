#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;
    int m = 2 * n - 1;
    vector<vector<int>> grid(m, vector<int>(m, 0));
    int c = m / 2, r = 0;
    grid[r][c] = 1;
    for (int num = 2; num <= m * m; num++)
    {
        int nr = (r - 1 + m) % m;
        int nc = (c + 1) % m;
        if ((r == 0 && c == m - 1) || grid[nr][nc] != 0)
        {
            r = (r + 1) % m;
        }
        else
        {
            r = nr;
            c = nc;
        }
        grid[r][c] = num;
    }
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (j > 0)
                cout << " ";
            cout << grid[i][j];
        }
        cout << endl;
    }
    return 0;
}