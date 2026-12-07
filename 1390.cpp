using namespace std;


const int N = 1e5;
const int N_SQRT = 317;
const int N_CUBIC = 47;
bool isInit = false;
int cnt[N + 1];
int d[N + 1];
void init() {
    for (int i = 2; i <= N; i++) {
        d[i] += 1 + i;
        if (cnt[i] == 0) {
            for (int j = i; j <= N; j += i) {
                if (i < N_SQRT) {
                    int a = i * i;
                    if (j % a == 0) {
                        cnt[j] = 3;
                        continue;
                    }
                }
                cnt[j]++;
                d[j] += i;
            }
            if (i < N_CUBIC) {
                int a = i * i;
                int b = a * i;
                d[b] += i + a;
                cnt[b] = 2;
            }
        }
    }
}

class Solution {
   public:
    int sumFourDivisors(vector<int>& nums) {
        int n = nums.size();
        if (!isInit) {
            init();
            isInit = true;
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (cnt[nums[i]] == 2) {
                res += d[nums[i]];
            }
        }
        return res;
    }
};
