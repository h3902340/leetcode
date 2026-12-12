using namespace std;


const int U = 256;
bool se[U + 1];
class Solution {
   public:
    int passwordStrength(string password) {
        memset(se, 0, sizeof(se));
        int res = 0;
        for (auto& c : password) {
            if (!se[c]) {
                if ('a' <= c && c <= 'z') {
                    res++;
                }
                if ('A' <= c && c <= 'Z') {
                    res += 2;
                }
                if ('0' <= c && c <= '9') {
                    res += 3;
                }
                if (c == '!' || c == '@' || c == '#' || c == '$') {
                    res += 5;
                }
                se[c] = true;
            }
        }
        return res;
    }
};
