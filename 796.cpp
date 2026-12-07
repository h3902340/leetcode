using namespace std;


const int N = 200;
const int M = 100;
int failure[M];
bool avail[N + M - 1];
void buildFailure(string &pattern)
{
    int m = pattern.size();
    failure[0] = 0;
    for (int i = 1; i < m; i++)
    {
        int j = failure[i - 1];
        while (true)
        {
            if (pattern[j] == pattern[i])
            {
                failure[i] = j + 1;
                break;
            }
            if (j == 0)
            {
                failure[i] = 0;
                break;
            }
            j = failure[j - 1];
        }
    }
}
bool KMP(string &s, string &pattern)
{
    int n = s.size();
    int m = pattern.size();
    int k = 0;
    for (int i = 0; i < n; i++)
    {
        while (true)
        {
            if (s[i] == pattern[k])
            {
                k++;
                if (k == m)
                {
                    return true;
                }
                break;
            }
            if (k == 0)
            {
                break;
            }
            k = failure[k - 1];
        }
    }
    return false;
}

class Solution
{
public:
    bool rotateString(string s, string goal)
    {
        int n = s.size();
        int m = goal.size();
        if (n != m)
        {
            return false;
        }
        s += s;
        buildFailure(goal);
        return KMP(s, goal);
    }
};
