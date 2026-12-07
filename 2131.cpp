#include <vector>


using namespace std;


const int NMAX = 1e5;
const int CHARMAX = 26;
int m[CHARMAX][CHARMAX];

class Solution {
   public:
    int longestPalindrome(vector<string>& words) {
        int n = words.size();
        memset(m, 0, sizeof(m));
        int res = 0;
        for (auto& w : words) {
            m[w[0] - 'a'][w[1] - 'a']++;
        }
        for (int i = 0; i < CHARMAX; i++) {
            for (int j = i + 1; j < CHARMAX; j++) {
                res += (min(m[i][j], m[j][i]) << 2);
            }
        }
        bool hasOdd = false;
        for (int i = 0; i < CHARMAX; i++) {
            res += ((m[i][i] >> 1) << 2);
            hasOdd |= (m[i][i] & 1);
        }
        return res + (hasOdd << 1);
    }
};
