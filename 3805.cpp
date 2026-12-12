using namespace std;


#define ll long long
const int C = 26;
class Solution {
   public:
    long long countPairs(vector<string>& words) {
        int n = words.size();
        int m = words[0].size();
        ll res = 0;
        unordered_map<string, int> cnt;
        for (int i = 0; i < n; i++) {
            char f = words[i][0];
            for (int j = 0; j < m; j++) {
                if (words[i][j] < f) {
                    words[i][j] += C;
                }
                words[i][j] -= f;
            }
            res += cnt[words[i]];
            cnt[words[i]]++;
        }
        return res;
    }
};
