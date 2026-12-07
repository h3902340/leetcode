using namespace std;


const int MOD = 1e9 + 7;
const int N = 1000;
struct People {
    int day;
    int cnt;
};
struct Deque {
    int l;
    int r;
    People arr[N];
    int total;
};
Deque s;
Deque f;

class Solution {
   public:
    int peopleAwareOfSecret(int n, int delay, int forget) {
        s.l = 0;
        s.r = -1;
        f.l = 0;
        f.r = -1;
        s.arr[++s.r] = {delay, 1};
        s.total = 1;
        f.total = 0;
        int delta = forget - delay;
        for (int i = 0; i < n; i++) {
            if (s.l <= s.r && s.arr[s.l].day == i) {
                int a = s.arr[s.l].cnt;
                f.arr[++f.r] = {i + delta, a};
                s.total = sub(s.total, a);
                f.total = add(f.total, a);
                s.l++;
            }
            if (f.l <= f.r && f.arr[f.l].day == i) {
                f.total = sub(f.total, f.arr[f.l].cnt);
                f.l++;
            }
            if (f.total > 0) {
                s.arr[++s.r] = {i + delay, f.total};
                s.total = add(s.total, f.total);
            }
        }
        return add(s.total, f.total);
    }
    int add(int a, int b) {
        a += b;
        if (a >= MOD) {
            a -= MOD;
        }
        return a;
    }
    int sub(int a, int b) {
        a -= b;
        if (a < 0) {
            a += MOD;
        }
        return a;
    }
};
