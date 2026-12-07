#include <vector>


using namespace std;


class Solution {
   public:
    vector<string> divideString(string s, int k, char fill) {
        vector<string> res;
        int n = s.size();
        int i = 0;
        while (i + k - 1 < n) {
            res.push_back(s.substr(i, k));
            i = i + k;
        }
        if (i == n) return res;
        string a = s.substr(i, n - i);
        for (int i = a.size(); i < k; i++) {
            a += fill;
        }
        res.push_back(a);
        return res;
    }
};
