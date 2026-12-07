using namespace std;


const int BIT = 10;
const int CAP = 1 << BIT;
const int MIN_BIT = 6;
const int MASK = (1 << MIN_BIT) - 1;
vector<string> res[BIT + 1];
bool isInit = false;
void init() {
    res[0].push_back("0:00");
    for (int i = 1; i <= BIT; i++) {
        int a = (1 << i) - 1;
        while (a < CAP) {
            int h = a >> MIN_BIT;
            int m = a & MASK;
            if (h < 12 && m < 60) {
                string s = to_string(m);
                if (m < 10) {
                    s = '0' + s;
                }
                s = to_string(h) + ':' + s;
                res[i].push_back(s);
            }
            int r = a & -a;
            int n = a + r;
            a = ((n ^ a) >> 2) / r | n;
        }
    }
}

class Solution {
   public:
    vector<string> readBinaryWatch(int turnedOn) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return res[turnedOn];
    }
};
