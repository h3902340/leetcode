#include <vector>


using namespace std;


class Solution {
   public:
    vector<string> getLongestSubsequence(vector<string>& words,
                                         vector<int>& groups) {
        int n = groups.size();
        vector<string> res;
        int i = 0;
        while (i < n) {
            int bit = groups[i];
            res.push_back(words[i]);
            i++;
            while (i < n && groups[i] == bit) {
                i++;
            }
        }
        return res;
    }
};
