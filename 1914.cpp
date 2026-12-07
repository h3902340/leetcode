using namespace std;


const int M = 50;
const int N = 50;
int buf[M * 2 + N * 2 - 4];
class Solution
{
public:
    vector<vector<int>> rotateGrid(vector<vector<int>> &grid, int k)
    {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = min(m / 2, n / 2) - 1; i >= 0; i--)
        {
            int h = m - i * 2;
            int w = n - i * 2;
            int l = 0;
            for (int j = 0; j < w - 1; j++)
            {
                buf[l++] = grid[i][i + j];
            }
            for (int j = 0; j < h - 1; j++)
            {
                buf[l++] = grid[i + j][i + w - 1];
            }
            for (int j = 0; j < w - 1; j++)
            {
                buf[l++] = grid[i + h - 1][i + w - 1 - j];
            }
            for (int j = 0; j < h - 1; j++)
            {
                buf[l++] = grid[i + h - 1 - j][i];
            }
            int a = k;
            for (int j = 0; j < w - 1; j++)
            {
                grid[i][i + j] = buf[a++ % l];
            }
            for (int j = 0; j < h - 1; j++)
            {
                grid[i + j][i + w - 1] = buf[a++ % l];
            }
            for (int j = 0; j < w - 1; j++)
            {
                grid[i + h - 1][i + w - 1 - j] = buf[a++ % l];
            }
            for (int j = 0; j < h - 1; j++)
            {
                grid[i + h - 1 - j][i] = buf[a++ % l];
            }
        }
        return grid;
    }
};
