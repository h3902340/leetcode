#include <string>


using namespace std;


// TODO: time is bad (60 ms)
class Solution {
   public:
    string smallestPalindrome(string s) {
        int n = s.size();
        int fre[26]{0};
        for (int i = 0; i < n; i++) {
            fre[s[i] - 'a']++;
        }
        string ans = "";
        int oddIndex = -1;
        for (int i = 0; i < 26; i++) {
            if (fre[i] & 1) {
                oddIndex = i;
            }
            for (int j = 0; j < fre[i] >> 1; j++) {
                ans += ('a' + i);
            }
        }
        if (oddIndex != -1) {
            ans += ('a' + oddIndex);
        }
        for (int i = (n >> 1) - 1; i >= 0; i--) {
            ans += ans[i];
        }
        return ans;
    }
};
