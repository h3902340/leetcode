using namespace std;


const int A = 'a';
const int mask = (1 << ('a' - A)) + (1 << ('e' - A)) + (1 << ('i' - A)) +
                 (1 << ('o' - A)) + (1 << ('u' - A));
class Solution {
   public:
    bool doesAliceWin(string s) {
        for (auto &c : s) {
            if ((mask >> (c - A)) & 1) {
                return true;
            }
        }
        return false;
    }
};
