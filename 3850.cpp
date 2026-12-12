using namespace std;


const int LO = -12;
const int HI = 38;
const int B = HI - LO + 1;
const int U = 6;
const int p[3]{2, 3, 5};
const int EXP[U + 1]{0,
                     -LO - LO* B - LO * B * B,
                     -LO + 1 - LO* B - LO * B * B,
                     -LO + (-LO + 1) * B - LO * B * B,
                     -LO + 2 - LO* B - LO * B * B,
                     -LO - LO* B + (-LO + 1) * B* B,
                     -LO + 1 + (-LO + 1) * B - LO * B * B};

class Solution {
   public:
    int countSequences(vector<int>& nums, long long k) {
        int n = nums.size();
        int v = 0;
        for (int i = 2; i >= 0; i--) {
            int e = 0;
            while (k % p[i] == 0) {
                k /= p[i];
                e++;
            }
            v = (v * B) + e - LO;
        }
        if (k > 1) {
            return 0;
        }
        unordered_map<int, int> mp;
        unordered_map<int, int> mp2;
        mp[EXP[1]] = 1;
        for (int i = 0; i < n; i++) {
            mp2.clear();
            for (auto& e : mp) {
                mp2[e.first] += e.second;
                mp2[e.first + EXP[nums[i]] - EXP[1]] += e.second;
                int a = e.first;
                int b = EXP[nums[i]];
                bool ok = true;
                for (int j = 0; j < 3; j++) {
                    int x = a % B;
                    int y = b % B;
                    a /= B;
                    b /= B;
                    if (x - y < LO) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    mp2[e.first - EXP[nums[i]] + EXP[1]] += e.second;
                }
            }
            swap(mp, mp2);
        }
        return mp[v];
    }
};
