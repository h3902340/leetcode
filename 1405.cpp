#include <vector>


using namespace std;


struct Data {
    char c;
    int cnt;
};
class Solution {
   public:
    string longestDiverseString(int a, int b, int c) {
        Data arr[3]{{'a', a}, {'b', b}, {'c', c}};
        auto cmp = [](Data& a, Data& b) { return a.cnt > b.cnt; };
        sort(begin(arr), begin(arr) + 3, cmp);
        int n = a + b + c;
        string res = "";
        while (true) {
            if (arr[1].cnt == 0) {
                for (int j = 0; j < min(2, arr[0].cnt); j++) {
                    res += arr[0].c;
                }
                break;
            }
            if (arr[0].cnt > arr[1].cnt) {
                res += arr[0].c;
                arr[0].cnt--;
            }
            res += arr[0].c;
            res += arr[1].c;
            arr[0].cnt--;
            arr[1].cnt--;
            sort(begin(arr), begin(arr) + 3, cmp);
        }
        return res;
    }
};
