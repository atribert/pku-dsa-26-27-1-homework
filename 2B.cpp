#include <iostream>
#include <map>
#include <functional>

using namespace std;

int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        map<int, int, greater<int>> cnn;
        int num, exp;
        for (int i = 0; i < 2; i++)
        {
            while (cin >> num >> exp)
            {
                if (exp < 0)
                    break;
                cnn[exp] += num;
            }
        }
        bool first = true;
        for (const auto &[e, c] : cnn)
        {
            if (c == 0)
                continue;
            if (!first)
                cout << " ";
            cout << "[ " << c << " " << e << " ]";
            first = false;
        }
        cout << endl;
    }
    return 0;
}