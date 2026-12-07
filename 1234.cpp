#include <vector>


using namespace std;


const int C = 4;
int fre[C];
class Solution {
   public:
    int balancedString(string s) {
        int n = s.size();
        int t = n >> 2;
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            switch (s[i]) {
                case 'Q':
                    fre[0]++;
                    break;
                case 'W':
                    fre[1]++;
                    break;
                case 'E':
                    fre[2]++;
                    break;
                case 'R':
                    fre[3]++;
                    break;
            }
        }
        bool isOK = check(t);
        if (isOK) return 0;
        int res = n;
        int i = 0;
        for (int j = 0; j < n; j++) {
            switch (s[j]) {
                case 'Q':
                    fre[0]--;
                    break;
                case 'W':
                    fre[1]--;
                    break;
                case 'E':
                    fre[2]--;
                    break;
                case 'R':
                    fre[3]--;
                    break;
            }
            while (check(t)) {
                int len = j - i + 1;
                if (res > len) {
                    res = len;
                }
                switch (s[i]) {
                    case 'Q':
                        fre[0]++;
                        break;
                    case 'W':
                        fre[1]++;
                        break;
                    case 'E':
                        fre[2]++;
                        break;
                    case 'R':
                        fre[3]++;
                        break;
                }
                i++;
            }
        }
        return res;
    }
    bool check(int t) {
        bool isOK = true;
        for (int k = 0; k < 4; k++) {
            if (fre[k] > t) {
                isOK = false;
                break;
            }
        }
        return isOK;
    }
};
