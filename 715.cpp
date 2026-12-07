using namespace std;


class RangeModule {
   public:
    set<int> a;
    RangeModule() {}

    void addRange(int left, int right) {
        if (a.empty()) {
            a.insert(left);
            a.insert(right);
            return;
        }
        auto l = a.lower_bound(left);
        int x = distance(a.begin(), l);
        auto r = a.lower_bound(right + 1);
        int y = distance(r, a.end());
        a.erase(l, r);
        if (x % 2 == 0) {
            a.insert(left);
        }
        if (y % 2 == 0) {
            a.insert(right);
        }
    }

    bool queryRange(int left, int right) {
        if (a.empty()) {
            return false;
        }
        auto l = a.upper_bound(left);
        int x = distance(a.begin(), l);
        if (x % 2 == 0) {
            return false;
        }
        return *l >= right;
    }

    void removeRange(int left, int right) {
        if (a.empty()) {
            return;
        }
        auto l = a.lower_bound(left);
        int x = distance(a.begin(), l);
        auto r = a.lower_bound(right + 1);
        int y = distance(r, a.end());
        a.erase(l, r);
        if (x % 2 == 1) {
            a.insert(left);
        }
        if (y % 2 == 1) {
            a.insert(right);
        }
    }
};
