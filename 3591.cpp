#include <vector>


using namespace std;


const int NUM = 100;
bool prime[NUM + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    for (int i = 2; i <= NUM; i++) {
        prime[i] = true;
    }
    prime[1] = false;
    int nsqrt = sqrt(NUM);
    for (int i = 2; i <= nsqrt; i++) {
        if (prime[i]) {
            for (int j = i + i; j <= NUM; j += i) {
                prime[j] = false;
            }
        }
    }
    isInit = true;
}
int fre[NUM + 1];
class Solution {
   public:
    bool checkPrimeFrequency(vector<int>& nums) {
        init();
        for (int i = 0; i <= NUM; i++) {
            fre[i] = 0;
        }
        for (auto e : nums) {
            fre[e]++;
        }
        for (int i = 0; i <= NUM; i++) {
            if (prime[fre[i]]) {
                return true;
            }
        }
        return false;
    }
};
