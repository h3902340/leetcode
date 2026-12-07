using namespace std;


class Solution {
   public:
    int minimumDeletions(string s) {
        int n = s.size();
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == 'a') {
                b++;
            } else {
                b = min(b, a);
                a++;
            }
        }
        return min(a, b);
    }
};
