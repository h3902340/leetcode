using namespace std;


struct Queue {
    int f;
    vector<int> arr;
};
#define ll long long
const int MEM = 1e5;
const int DES = 2e5;
const vector<int> EMPTY = {};
vector<int> mem[MEM];
Queue mp[DES + 1];

class Router {
   public:
    unordered_set<ll> exist;
    unordered_set<int> first;
    int i;
    int j;
    int n;
    int cnt;
    int t;
    Router(int memoryLimit) {
        i = 0;
        j = -1;
        n = memoryLimit;
        cnt = 0;
    }
    ll encode(int source, int destination) {
        return ((ll)source << 32) + destination;
    }
    void checkFirst(int destination) {
        if (!first.count(destination)) {
            mp[destination].f = 0;
            mp[destination].arr.clear();
            first.insert(destination);
        }
    }
    bool addPacket(int source, int destination, int timestamp) {
        checkFirst(destination);
        ll key = encode(source, destination);
        if (t == timestamp) {
            if (exist.count(key)) {
                return false;
            }
        } else {
            exist.clear();
            t = timestamp;
        }
        exist.insert(key);
        mp[destination].arr.push_back(timestamp);
        j++;
        if (j == n) {
            j = 0;
        }
        if (i == j) {
            forwardPacket();
        }
        mem[j] = {source, destination, timestamp};
        cnt++;
        return true;
    }

    vector<int> forwardPacket() {
        if (cnt == 0) {
            return EMPTY;
        }
        vector<int>& res = mem[i++];
        if (i == n) {
            i = 0;
        }
        mp[res[1]].f++;
        if (t == res[2]) {
            ll key = encode(res[0], res[1]);
            exist.erase(key);
        }
        cnt--;
        return res;
    }

    int getCount(int destination, int startTime, int endTime) {
        checkFirst(destination);
        auto& arr = mp[destination].arr;
        auto s = begin(arr) + mp[destination].f;
        auto e = end(arr);
        auto l = lower_bound(s, e, startTime);
        auto r = upper_bound(s, e, endTime);
        return distance(l, r);
    }
};
