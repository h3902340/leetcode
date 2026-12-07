using namespace std;


const int N = 50;
bool mp[N + 1];
class Solution {
   public:
    vector<int> findThePrefixCommonArray(vector<int>& A, vector<int>& B) {
        int n = A.size();
        int c = 0;
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            mp[A[i]] ^= 1;
            if (mp[A[i]] == 0) {
                c++;
            }
            mp[B[i]] ^= 1;
            if (mp[B[i]] == 0) {
                c++;
            }
            res[i] = c;
        }
        return res;
    }
};
