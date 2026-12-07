#include <vector>


using namespace std;


#define ll long long
struct Car {
    int pos;
    int speed;
};
const int N = 1e5;
Car cars[N];
class Solution {
   public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        for (int i = 0; i < n; i++) {
            cars[i] = {position[i], speed[i]};
        }
        auto cmp = [](Car& a, Car& b) { return a.pos < b.pos; };
        sort(begin(cars), begin(cars) + n, cmp);
        int res = 1;
        int j = n - 1;
        for (int i = n - 2; i >= 0; i--) {
            if (!canReached(cars[i], cars[j], target)) {
                res++;
                j = i;
            }
        }
        return res;
    }
    bool canReached(Car& a, Car& b, int target) {
        return (ll)(target - b.pos) * a.speed >= (ll)(target - a.pos) * b.speed;
    }
};
