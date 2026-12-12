using namespace std;


#define ll long long
struct Data {
    int one;
    int zero;
    int c;
};
const int N = 1e5;
const int U = 1e4;
const int MOD = 1e9 + 7;
const auto cmp = [](Data& a, Data& b) {
    return a.one == b.one ? a.c > b.c : a.one < b.one;
};
int one[U + 1];
int zero[U + 1];
int two[U * 2 + 1];
Data arr[N];
int mul(int a, int b) { return (ll)a * b % MOD; }
int add(int a, int b) { return (a + b) % MOD; }
bool isInit = false;
void init() {
    one[0] = 0;
    zero[0] = 1;
    for (int i = 1; i <= U; i++) {
        one[i] = add(mul(one[i - 1], 2), 1);
        zero[i] = mul(zero[i - 1], 2);
    }
    two[0] = 1;
    for (int i = 1; i <= U * 2; i++) {
        two[i] = mul(two[i - 1], 2);
    }
}
class Solution {
   public:
    int maxValue(vector<int>& nums1, vector<int>& nums0) {
        if (!isInit) {
            init();
            isInit = true;
        }
        int n = nums1.size();
        int j = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (nums0[i] == 0) {
                res = add(mul(res, two[nums1[i]]), one[nums1[i]]);
                continue;
            }
            arr[j++] = {nums1[i], nums0[i], nums1[i] + nums0[i]};
        }
        sort(begin(arr), begin(arr) + j, cmp);
        for (int i = j - 1; i >= 0; i--) {
            res = add(mul(res, two[arr[i].one]), one[arr[i].one]);
            res = mul(res, two[arr[i].zero]);
        }
        return res;
    }
};
