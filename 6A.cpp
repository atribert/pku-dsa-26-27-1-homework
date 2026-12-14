#include <cstdio>

const int MAXN = 10005;
const int MAXLEN = 20005;

char s[MAXLEN];
int bin_d[MAXN];
int child_cnt[MAXN];

int main()
{
    int t = 0;
    while (scanf("%s", s) == 1 && s[0] != '#')
    {
        int top = 0;
        bin_d[0] = 0;
        child_cnt[0] = 0;

        int cur_d = 0;
        int h1 = 0, h2 = 0;

        for (int i = 0; s[i] != '\0'; ++i)
        {
            if (s[i] == 'd')
            {
                ++cur_d;
                if (cur_d > h1)
                    h1 = cur_d;

                ++child_cnt[top];
                int next_d = bin_d[top] + child_cnt[top];
                if (next_d > h2)
                    h2 = next_d;

                ++top;
                bin_d[top] = next_d;
                child_cnt[top] = 0;
            }
            else
            {
                --cur_d;
                --top;
            }
        }

        printf("Tree %d: %d => %d\n", ++t, h1, h2);
    }
    return 0;
}