using namespace std;


const int N = 1000;
int prime[N + 1];
bool isInit = false;
void init()
{
    memset(prime, 1, sizeof(prime));
    prime[0] = 0;
    prime[1] = 0;
    for (int i = 2; i <= N; i++)
    {
        if (prime[i] == 0)
        {
            prime[i] = prime[i - 1];
            continue;
        }
        for (int j = i * 2; j <= N; j += i)
        {
            prime[j] = 0;
        }
        prime[i] = prime[i - 1] + i;
    }
}
class Solution
{
public:
    int sumOfPrimesInRange(int n)
    {
        if (!isInit)
        {
            init();
            isInit = true;
        }
        int r = 0;
        int a = n;
        while (a > 0)
        {
            r = r * 10 + a % 10;
            a /= 10;
        }
        if (n < r)
        {
            swap(n, r);
        }
        return prime[n] - prime[r - 1];
    }
};
