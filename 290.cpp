#include <vector>


using namespace std;


unordered_map<char, string> pToWord;
unordered_map<string, char> wordToP;
class Solution {
   public:
    bool wordPattern(string pattern, string s) {
        int n = s.size();
        pToWord.clear();
        wordToP.clear();
        int i = 0;
        for (auto& c : pattern) {
            if (i == n + 1) {
                return false;
            }
            int len = 1;
            while (i + len < n && s[i + len] != ' ') {
                len++;
            }
            string sub = s.substr(i, len);
            if (pToWord.count(c)) {
                if (pToWord[c] != sub) {
                    return false;
                }
            } else {
                pToWord[c] = sub;
            }
            if (wordToP.count(sub)) {
                if (wordToP[sub] != c) {
                    return false;
                }
            } else {
                wordToP[sub] = c;
            }
            i += len + 1;
        }
        if (i != n + 1) {
            return false;
        }
        return true;
    }
};
