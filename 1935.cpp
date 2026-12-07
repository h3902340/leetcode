using namespace std;


const char A = 'a';
const char SPACE = ' ';
const int C = 26;
bool broken[C];
class Solution {
   public:
    int canBeTypedWords(string text, string brokenLetters) {
        for (int i = 0; i < C; i++) {
            broken[i] = false;
        }
        for (auto& c : brokenLetters) {
            broken[c - A] = true;
        }
        int res = 0;
        bool isBroken = false;
        for (auto& c : text) {
            if (c == SPACE) {
                if (!isBroken) {
                    res++;
                }
                isBroken = false;
                continue;
            }
            if (isBroken) {
                continue;
            }
            if (broken[c - A]) {
                isBroken = true;
            }
        }
        if (!isBroken) {
            res++;
        }
        return res;
    }
};
