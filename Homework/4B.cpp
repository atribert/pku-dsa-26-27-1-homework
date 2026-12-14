#include <cstdio>
#include <cstring>

using namespace std;

const int MAXN = 1000005;
char s[MAXN];
int nxt[MAXN];

int main()
{
    while (scanf("%s", s) != EOF)
    {
        if (s[0] == '.' && s[1] == '\0')
        {
            break;
        }
        int len = strlen(s);
        nxt[0] = 0;
        for (int i = 1, j = 0; i < len; i++)
        {
            while (j > 0 && s[i] != s[j])
            {
                j = nxt[j - 1];
            }
            if (s[i] == s[j])
            {
                j++;
            }
            nxt[i] = j;
        }
        int p = len - nxt[len - 1];
        if (len % p == 0)
        {
            printf("%d\n", len / p);
        }
        else
        {
            printf("1\n");
        }
    }
    return 0;
}