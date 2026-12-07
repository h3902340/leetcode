using namespace std;


class Solution {
   public:
    int numberOfSpecialChars(string word) {
        int n = word.size();
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (word[i] >= 'a' && word[i] <= 'z') {
                int c = word[i] - 'a';
                if (b & (1 << c)) {
                    a &= ~(1 << c);
                } else {
                    a |= (1 << c);
                }
            } else if (word[i] >= 'A' && word[i] <= 'Z') {
                int c = word[i] - 'A';
                b |= (1 << c);
            }
        }
        return __builtin_popcount(a & b);
    }
};
