using namespace std;


const int N = 7;
const int C = 26;
const char A = 'A';
int fre[N + 1];
int mp[C];

class Solution {
   public:
    int numTilePossibilities(string tiles) {
        int n = tiles.size();
        for (int i = 0; i < n; i++) {
            tiles[i] -= A;
            mp[tiles[i]] = -1;
        }
        int j = 1;
        for (int i = 0; i < n; i++) {
            if (mp[tiles[i]] == -1) {
                mp[tiles[i]] = j++;
            }
        }
        unordered_set<int> seen;
        for (int i = 0; i < n; i++) {
            tiles[i] = mp[tiles[i]];
            fre[tiles[i]]++;
        }
        for (int i = 1; i < j; i++) {
            fre[i] += fre[i - 1];
        }
        string temp(n, 0);
        for (int i = n - 1; i >= 0; i--) {
            temp[--fre[tiles[i]]] = tiles[i];
        }
        for (int i = 0; i < j; i++) {
            fre[i] = 0;
        }
        swap(tiles, temp);
        int res = 0;
        int cap = 1 << n;
        for (int m = 1; m < cap; m++) {
            int v = 0;
            for (int i = 0; i < n; i++) {
                if (m & (1 << i)) {
                    fre[tiles[i]]++;
                    v = v * j + tiles[i];
                }
            }
            if (seen.count(v)) {
                for (int i = 0; i < n; i++) {
                    if (m & (1 << i)) {
                        fre[tiles[i]] = 0;
                    }
                }
                continue;
            }
            seen.insert(v);
            int tot = 1;
            int a = 0;
            for (int i = 0; i < n; i++) {
                if (m & (1 << i)) {
                    for (int j = 1; j <= fre[tiles[i]]; j++) {
                        a++;
                        tot = tot * a / j;
                    }
                    fre[tiles[i]] = 0;
                }
            }
            res += tot;
        }
        return res;
    }
};
