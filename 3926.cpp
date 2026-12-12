using namespace std;


class Solution
{
public:
    vector<int> countWordOccurrences(vector<string> &chunks,
                                     vector<string> &queries)
    {
        unordered_map<string, int> mp;
        string a = "";
        for (auto &s : chunks)
        {
            for (auto &c : s)
            {
                if (c >= 'a' && c <= 'z')
                {
                    a += c;
                }
                else if (c == '-')
                {
                    if (a != "")
                    {
                        if (a[a.size() - 1] == '-')
                        {
                            a.pop_back();
                            mp[a]++;
                            a = "";
                        }
                        else
                        {
                            a += c;
                        }
                    }
                }
                else
                {
                    if (a != "")
                    {
                        if (a[a.size() - 1] == '-')
                        {
                            a.pop_back();
                        }
                        mp[a]++;
                        a = "";
                    }
                }
            }
        }
        if (a != "")
        {
            if (a[a.size() - 1] == '-')
            {
                a.pop_back();
            }
            mp[a]++;
        }
        int q = queries.size();
        vector<int> res(q);
        for (int i = 0; i < q; i++)
        {
            res[i] = mp[queries[i]];
        }
        return res;
    }
};
