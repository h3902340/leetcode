using namespace std;


class Solution {
   public:
    int closestTarget(vector<string>& words, string target, int startIndex) {
        int n = words.size();
        int res = -1;
        for (int i = 0; i < n; i++) {
            if (words[i] == target) {
                int d = abs(i - startIndex);
                if (res == -1) {
                    res = min(d, n - d);
                } else {
                    res = min({res, d, n - d});
                }
            }
        }
        return res;
    }
};
