#include <cstdio>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
// A~Z 对应的电话数字（Q、Z 占位为 0）
const int charMap[26] = {
    2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6,
    6, 6, 7, 0, 7, 7, 8, 8, 8, 9, 9, 9, 0};

int nums[MAXN];
char s[205];

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%s", s);
        int val = 0;
        for (int j = 0; s[j] != '\0'; j++)
        {
            if (s[j] >= '0' && s[j] <= '9')
            {
                val = val * 10 + (s[j] - '0');
            }
            else if (s[j] >= 'A' && s[j] <= 'Z')
            {
                val = val * 10 + charMap[s[j] - 'A'];
            }
            else if (s[j] >= 'a' && s[j] <= 'z')
            {
                val = val * 10 + charMap[s[j] - 'a'];
            }
        }
        nums[i] = val;
    }

    sort(nums, nums + n);
    bool hasDup = false;
    int i = 0;
    while (i < n)
    {
        int j = i + 1;
        while (j < n && nums[j] == nums[i])
        {
            j++;
        }
        int cnt = j - i;
        if (cnt >= 2)
        {
            printf("%03d-%04d %d\n", nums[i] / 10000, nums[i] % 10000, cnt);
            hasDup = true;
        }
        i = j;
    }

    if (!hasDup)
    {
        printf("No duplicates.\n");
    }

    return 0;
}