#include <bitset>


using namespace std;


const int RIDER = 1000;
const int DRIVER = 1000;
bitset<RIDER + 1> riderBit;
class Queue {
    int q[RIDER];
    int l;
    int r;

   public:
    void push(int v) { q[r++] = v; }
    void pop() { l++; }
    int front() { return q[l]; }
    bool empty() { return l == r; }
    void clear() {
        l = 0;
        r = 0;
    }
};
Queue riders;
Queue drivers;

class RideSharingSystem {
    const vector<int> ERR = {-1, -1};

   public:
    RideSharingSystem() {
        riders.clear();
        drivers.clear();
    }

    void addRider(int riderId) {
        riders.push(riderId);
        riderBit.set(riderId, 1);
    }

    void addDriver(int driverId) { drivers.push(driverId); }

    vector<int> matchDriverWithRider() {
        if (drivers.empty()) {
            return ERR;
        }
        int d = drivers.front();
        while (!riders.empty()) {
            int r = riders.front();
            riders.pop();
            if (!riderBit.test(r)) {
                continue;
            }
            drivers.pop();
            return {d, r};
        }
        return ERR;
    }

    void cancelRider(int riderId) { riderBit.set(riderId, 0); }
};
