using namespace std;


class Solution {
   public:
    int numberOfSpecialChars(string word) {
        int n = word.size();
        int res = 0;
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (word[i] >= 'a' && word[i] <= 'z') {
                a |= (1 << (word[i] - 'a'));
            } else if (word[i] >= 'A' && word[i] <= 'Z') {
                b |= (1 << (word[i] - 'A'));
            }
        }
        return __builtin_popcount(a & b);
    }
};
