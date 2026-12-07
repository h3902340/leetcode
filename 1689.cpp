using namespace std;


class Solution {
   public:
    int minPartitions(string n) {
        int res = 0;
        for (auto& e : n) {
            res = max(res, e - '0');
        }
        return res;
    }
};
