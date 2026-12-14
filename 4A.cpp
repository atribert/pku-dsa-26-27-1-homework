#include <iostream>
#include <string>

using namespace std;

int main()
{
    string str;
    while (cin >> str)
    {
        int l = str.length();
        string comp;
        cin >> comp;
        int i = 0;
        int j = 0;
        bool cor = true;
        while (i < str.length())
        {
            if (j >= comp.length())
            {
                cor = false;
                break;
            }
            if (str[i] == comp[j])
            {
                i++;
                j++;
            }
            else
            {
                j++;
            }
        }
        if (cor == true)
        {
            cout << "Yes" << '\n';
        }
        else
        {
            cout << "No" << '\n';
        }
    }
    return 0;
}