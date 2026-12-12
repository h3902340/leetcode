#include <vector>


using namespace std;


const int PMAX = 1e5;
bool isInit = false;
vector<int> prime(PMAX, 1);
static void init() {
    if (isInit) return;
    prime[2] = 1;
    int i = 2;
    while (prime[i]) {
        for (int j = i * 2; j < PMAX; j += i) {
            prime[j] = 0;
        }
    }
    isInit = true;
}

class Solution {
   public:
    long long sumOfLargestPrimes(string s) {
        int n = s.size();
        long long p1 = 0;
        long long p2 = 0;
        long long p3 = 0;
        for (int i = n; i > 0; i--) {
            for (int j = 0; j <= n - i; j++) {
                long long num = 0;
                for (int k = j; k < j + i; k++) {
                    num = num * 10 + (s[k] - '0');
                }
                if (num == 1) continue;
                bool isPrime = true;
                long long l = 2;
                while (l * l <= num) {
                    if (num % l == 0) {
                        isPrime = false;
                        break;
                    }
                    l++;
                    if (l == PMAX) break;
                    while (!prime[l]) {
                        l++;
                    }
                }
                if (p1 == num || p2 == num || p3 == num) continue;
                if (!isPrime) continue;
                if (p1 > num) {
                    if (p2 > num) {
                        if (p3 > num) {
                            continue;
                        } else {
                            p3 = num;
                        }
                    } else {
                        p3 = p2;
                        p2 = num;
                    }
                } else {
                    p3 = p2;
                    p2 = p1;
                    p1 = num;
                }
            }
        }
        return p1 + p2 + p3;
    }
};
