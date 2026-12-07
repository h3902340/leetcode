using namespace std;


const int SYM = 118;
int cnt[SYM];
int i;
class Solution {
   public:
    string sortVowels(string s) {
        i = 65;
        for (auto &c : s) {
            pick(c);
        }
        for (auto &c : s) {
            put(c);
        }
        return s;
    }
    void pick(char &c) {
        if (isVowel(c)) {
            cnt[c]++;
        }
    }
    void put(char &c) {
        if (isVowel(c)) {
            while (cnt[i] == 0) {
                i++;
            }
            c = i;
            cnt[i]--;
        }
    }
    bool isVowel(char c) {
        return c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U' ||
               c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }
};
