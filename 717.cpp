using namespace std;


class Solution {
   public:
    bool isOneBitCharacter(vector<int>& bits) {
        int n = bits.size();
        for (int i = 0; i < n; i++) {
            if (bits[i] == 0) {
                if (i == n - 1) {
                    return true;
                }
                continue;
            }
            i++;
        }
        return false;
    }
};
