using namespace std;


const int N = 1e5;
int buffer[N];

class Solution {
   public:
    string reverseWords(string s) {
        int n = s.size();
        int cnt = 0;
        int i = 0;
        while (i < n) {
            if (s[i] == ' ') {
                break;
            }
            if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'o' ||
                s[i] == 'u') {
                cnt++;
            }
            i++;
        }
        i++;
        int c = 0;
        int j = i;
        int k = -1;
        for (; i < n; i++) {
            if (s[i] == ' ') {
                if (c == cnt) {
                    while (k >= 0) {
                        s[j++] = buffer[k--];
                    }
                    j++;
                } else {
                    k = -1;
                    j = i + 1;
                }
                c = 0;
            } else {
                if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'o' ||
                    s[i] == 'u') {
                    c++;
                }
                buffer[++k] = s[i];
            }
        }
        if (c == cnt) {
            while (k >= 0) {
                s[j++] = buffer[k--];
            }
        }
        return s;
    }
};
