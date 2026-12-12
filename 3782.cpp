using namespace std;


#define ll long long
class Solution {
   public:
    ll lastInteger(ll n) { return ((n - 1) & 0xAAAAAAAAAAAAAAAA) + 1; }
};
