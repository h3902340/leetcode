using namespace std;


class Solution {
   public:
    bool isHappy(int n) {
        unordered_set<int> se;
        while (!se.count(n) && n != 1) {
            se.insert(n);
            int a = 0;
            while (n > 0) {
                int d = n % 10;
                a += d * d;
                n /= 10;
            }
            n = a;
        }
        return n == 1;
    }
};
