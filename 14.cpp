#include <vector>


using namespace std;


class Solution {
   public:
    string longestCommonPrefix(vector<string>& strs) {
        int m = strs.size();
        int i = 0;
        bool stop = false;
        while (!stop) {
            char c = 0;
            for (int j = 0; j < m; j++) {
                if (i >= strs[j].size()) {
                    stop = true;
                    break;
                }
                if (c == 0) {
                    c = strs[j][i];
                    continue;
                }
                if (c != strs[j][i]) {
                    stop = true;
                    break;
                }
            }
            if (!stop) {
                i++;
            }
        }
        if (i == 0) {
            return "";
        }
        return strs[0].substr(0, i);
    }
};
