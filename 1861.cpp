using namespace std;


class Solution
{
public:
    vector<vector<char>> rotateTheBox(vector<vector<char>> &boxGrid)
    {
        int m = boxGrid.size();
        int n = boxGrid[0].size();
        vector<vector<char>> res(n, vector<char>(m));
        for (int i = 0; i < m; i++)
        {
            int b = n - 1;
            for (int j = n - 1; j >= 0; j--)
            {
                if (boxGrid[i][j] == '.')
                {
                    continue;
                }
                if (boxGrid[i][j] == '*')
                {
                    for (int k = b; k > j; k--)
                    {
                        res[k][m - 1 - i] = '.';
                    }
                    res[j][m - 1 - i] = '*';
                    b = j - 1;
                    continue;
                }
                res[b--][m - 1 - i] = '#';
            }
            for (int k = b; k >= 0; k--)
            {
                res[k][m - 1 - i] = '.';
            }
        }
        return res;
    }
};
