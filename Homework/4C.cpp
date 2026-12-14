#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<string> hw(n);
    for (int i = 0; i < n; i++)
    {
        cin >> hw[i];
    }

    string tpl;
    cin >> tpl;

    vector<string> pattern;
    for (int i = 0; i < tpl.size(); i++)
    {
        if (tpl[i] == '[')
        {
            string group;
            i++;
            while (i < tpl.size() && tpl[i] != ']')
            {
                group += tolower(static_cast<unsigned char>(tpl[i]));
                i++;
            }
            pattern.push_back(group);
        }
        else
        {
            string single(1, tolower(static_cast<unsigned char>(tpl[i])));
            pattern.push_back(single);
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (hw[i].size() != pattern.size())
        {
            continue;
        }

        bool ok = true;
        for (int j = 0; j < hw[i].size(); j++)
        {
            char c = tolower(static_cast<unsigned char>(hw[i][j]));
            if (pattern[j].find(c) == string::npos)
            {
                ok = false;
                break;
            }
        }

        if (ok)
        {
            cout << i + 1 << ' ' << hw[i] << '\n';
        }
    }

    return 0;
}