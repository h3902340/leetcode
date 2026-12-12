using namespace std;


#define ll long long
#define LOG2(X) (8 * sizeof(ll) - __builtin_clzll((X)) - 1)
const int C = 26;

class Solution {
   public:
    char kthCharacter(long long k, vector<int>& operations) {
        k--;
        char res = 'a';
        while (k != 0) {
            int a = LOG2(k);
            if (operations[a] == 1) {
                res++;
                if (res > 'z') {
                    res -= C;
                }
            }
            k -= ((ll)1 << a);
        }
        return res;
    }
};
