#include <vector>


using namespace std;


struct Data {
    int v;
    int cnt;
};
const int N = 1e4;
Data st[N];
class StockSpanner {
   public:
    int r;
    StockSpanner() { r = -1; }

    int next(int price) {
        int res = 1;
        while (r >= 0 && st[r].v <= price) {
            res += st[r].cnt;
            r--;
        }
        st[++r] = {price, res};
        return res;
    }
};
