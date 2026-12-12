#include <vector>


using namespace std;


class Solution {
   public:
    vector<string> partitionString(string s) {
        unordered_set<string> se;
        int n = s.size();
        vector<string> res;
        int i = 0;
        for (int j = 0; j < n; j++) {
            string seg = s.substr(i, j - i + 1);
            if (se.count(seg)) {
                continue;
            }
            se.insert(seg);
            res.push_back(seg);
            i = j + 1;
        }
        return res;
    }
};
