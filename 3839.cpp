using namespace std;


class Solution {
   public:
    int prefixConnected(vector<string>& words, int k) {
        int n = words.size();
        unordered_map<string, int> cnt;
        for (int i = 0; i < n; i++) {
            if (words[i].size() < k) {
                continue;
            }
            cnt[words[i].substr(0, k)]++;
        }
        int res = 0;
        for (auto& e : cnt) {
            if (e.second > 1) {
                res++;
            }
        }
        return res;
    }
};
