using namespace std;


class Solution
{
public:
    int minFlips(string s)
    {
        int n = s.size();
        int one = 0;
        for (int i = 0; i < n; i++)
        {
            if (s[i] == '1')
            {
                one++;
            }
        }
        if (one < 2)
        {
            return 0;
        }
        if (one == 2)
        {
            if (s[0] == '1' && s[n - 1] == '1')
            {
                return 0;
            }
            return 1;
        }
        int zero = n - one;
        if (s[0] == '1' && s[n - 1] == '1')
        {
            if (one - 2 < zero)
            {
                return one - 2;
            }
            return zero;
        }
        if (one - 1 < zero)
        {
            return one - 1;
        }
        return zero;
    }
};
