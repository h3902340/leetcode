#include <bitset>


using namespace std;


const int N = 500;
const int M = 500;
bitset<N> lang[M];
bool need[M];
int know[N];

class Solution {
   public:
    int minimumTeachings(int n, vector<vector<int>>& languages,
                         vector<vector<int>>& friendships) {
        int m = languages.size();
        for (int i = 0; i < m; i++) {
            lang[i] = 0;
            need[i] = false;
        }
        for (int i = 0; i < n; i++) {
            know[i] = 0;
        }
        for (int i = 0; i < m; i++) {
            auto& l = languages[i];
            for (auto& e : l) {
                lang[i][e - 1] = 1;
            }
        }
        int needCnt = 0;
        for (auto& f : friendships) {
            int a = f[0] - 1;
            int b = f[1] - 1;
            if ((lang[a] & lang[b]).any()) {
                continue;
            }
            if (!need[a]) {
                for (int i = 0; i < languages[a].size(); i++) {
                    know[languages[a][i] - 1]++;
                }
                need[a] = true;
                needCnt++;
            }
            if (!need[b]) {
                for (int i = 0; i < languages[b].size(); i++) {
                    know[languages[b][i] - 1]++;
                }
                need[b] = true;
                needCnt++;
            }
        }
        int max = 0;
        for (int i = 0; i < n; i++) {
            if (max < know[i]) {
                max = know[i];
            }
        }
        return needCnt - max;
    }
};
