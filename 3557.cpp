#include <vector>


using namespace std;


class Solution {
   public:
    int maxSubstrings(string word) {
        vector<int> fre(26, -1);
        int res = 0;
        for (int i = 0; i < word.size(); i++) {
            int c = word[i] - 'a';
            if (fre[c] != -1) {
                if (i - fre[c] < 3) continue;
                for (int j = 0; j < 26; j++) {
                    fre[j] = -1;
                }
                res++;
            } else {
                fre[c] = i;
            }
        }
        return res;
    }
};
