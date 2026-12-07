using namespace std;


const int N = 100;
bool vis[N];
int adj[N][N];
class Solution
{
public:
    void findSecretWord(vector<string> &words, Master &master)
    {
        int n = words.size();
        for (int i = 0; i < n; i++)
        {
            vis[i] = false;
            for (int j = 0; j < n; j++)
            {
                adj[i][j] = 0;
                for (int k = 0; k < 6; k++)
                {
                    if (words[i][k] == words[j][k])
                    {
                        adj[i][j]++;
                    }
                }
            }
        }
        for (int t = 0; t < n; t++)
        {
            int i = rand() % n;
            while (vis[i])
            {
                i = rand() % n;
            }
            int a = master.guess(words[i]);
            if (a == 6)
            {
                break;
            }
            vis[i] = true;
            for (int j = 0; j < n; j++)
            {
                if (adj[i][j] != a)
                {
                    vis[j] = true;
                }
            }
        }
    }
};
