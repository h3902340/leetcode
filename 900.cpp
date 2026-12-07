using namespace std;


class RLEIterator {
public:
    vector<int> e;
    int c;
    int i;
    int sz;
    RLEIterator(vector<int>& encoding) {
        e = encoding;
        sz = encoding.size();
        c = 0;
        i = 0;
    }

    int next(int n) {
        if (i - 2 == sz) {
            return -1;
        }
        c += n;
        while (c > 0) {
            if (i == sz) {
                return -1;
            }
            c -= e[i];
            i += 2;
        }
        return e[i - 1];
    }
};
