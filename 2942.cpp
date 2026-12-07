#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> findWordsContaining(vector<string>& words, char x) {
        int n = words.size();
        vector<int> res;
        for (int i = 0; i < n; i++) {
            string w = words[i];
            for (auto& c : w) {
                if (c == x) {
                    res.push_back(i);
                    break;
                }
            }
        }
        return res;
    }
};
