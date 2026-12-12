#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
   public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {
        int m = s.size(), n = sub.size();
        vector<unordered_set<char>> map(256);
        for (const auto& mapping : mappings) {
            map[mapping[0]].insert(mapping[1]);
        }
        for (int i = 0; i + n <= m; ++i) {
            bool match = true;
            for (int j = 0; j < n; j++) {
                if (s[i + j] == sub[j]) {
                    continue;
                }
                if (map[sub[j]].count(s[i + j])) {
                    continue;
                }
                match = false;
                break;
            }
            if (match) {
                return true;
            }
        }
        return false;
    }
};
