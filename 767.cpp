#include <vector>


using namespace std;


class Solution {
   public:
    string reorganizeString(string s) {
        int n = s.size();
        for (int i = 0; i < n; i++) {
            int j = i + 1;
            while (j < n && s[i] == s[j]) {
                j++;
            }
            if (j < n) {
                swap(s[i + 1], s[j]);
            }
        }
        // second pass is necessary, for example, "babaa", can't be correct
        // without the second pass
        for (int i = n - 1; i >= 0; i--) {
            int j = i - 1;
            while (j >= 0 && s[i] == s[j]) {
                j--;
            }
            if (j >= 0) {
                swap(s[i - 1], s[j]);
            }
        }
        if (s[0] == s[1]) {
            return "";
        }
        return s;
    }
};
