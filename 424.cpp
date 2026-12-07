#include <vector>


using namespace std;


// using lee's sliding window technique (remember the current best by moving i
// and j simultaneously)
const int C = 26;
int fre[C];

class Solution {
   public:
    int characterReplacement(string s, int k) {
        int n = s.size();
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        int maxFre = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            char c = s[j] - 'A';
            fre[c]++;
            maxFre = max(maxFre, fre[c]);
            if (j - i + 1 - maxFre > k) {
                fre[s[i] - 'A']--;
                i++;
            }
        }
        return n - i;
    }
};
