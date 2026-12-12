using namespace std;


const int N = 100;
char st[N];
char st2[N];
class Solution {
   public:
    string reverseByType(string s) {
        int n = s.size();
        int j = 0;
        int j2 = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] >= 'a' && s[i] <= 'z') {
                st[j++] = s[i];
            } else {
                st2[j2++] = s[i];
            }
        }
        for (int i = 0; i < n; i++) {
            if (s[i] >= 'a' && s[i] <= 'z') {
                s[i] = st[--j];
            } else {
                s[i] = st2[--j2];
            }
        }
        return s;
    }
};
