#include <iostream>
#include <string>

using namespace std;

int main()
{
    string str, substr;
    while (cin >> str >> substr)
    {
        int max_idx = 0;
        for (int i = 1; i < str.length(); i++)
        {
            if (str[i] > str[max_idx])
            {
                max_idx = i;
            }
        }
        str.insert(max_idx + 1, substr);
        cout << str << endl;
    }
    return 0;
}