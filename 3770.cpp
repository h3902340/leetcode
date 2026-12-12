using namespace std;


const int N = 5e5;
int prime[N + 1];
bool isInit = false;
void init() {
    prime[0] = 0;
    prime[1] = 0;
    for (int i = 2; i <= N; i++) {
        prime[i] = 1;
    }
    for (int i = 2; i <= 707; i++) {
        if (prime[i]) {
            for (int j = i + i; j <= N; j += i) {
                prime[j] = 0;
            }
        }
    }
    int s = 2;
    int mx = 2;
    prime[2] = 2;
    for (int i = 3; i <= N; i++) {
        if (prime[i]) {
            if (s < N) {
                s += i;
            }
            if (prime[i] == 2) {
                mx = i;
            }
            prime[i] = 0;
        }
        if (s <= N && prime[s]) {
            prime[s] = 2;
        }
        prime[i] = mx;
    }
}
class Solution {
   public:
    int largestPrime(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return prime[n];
    }
};
