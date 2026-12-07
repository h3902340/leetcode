using namespace std;


class Solution {
   public:
    bool isValid(string word) {
        int n = word.size();
        if (n < 3) {
            return false;
        }
        bool hasVowel = false;
        bool hasConsonant = false;
        for (int i = 0; i < n; i++) {
            if (!isNum(word[i]) && !isAlphabet(word[i])) {
                return false;
            }
            if (isNum(word[i])) {
                continue;
            }
            if (isVowel(word[i])) {
                hasVowel = true;
            } else {
                hasConsonant = true;
            }
        }
        return hasVowel && hasConsonant;
    }
    bool isNum(char c) { return c >= '0' && c <= '9'; }
    bool isAlphabet(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }
    bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
               c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
    }
};
