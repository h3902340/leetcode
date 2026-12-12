using namespace std;


const int N = 1e9;
bool isInit = false;
unordered_map<int, int> mp;
vector<int> arr;
void init() {
    for (int i = 1; i < 1000; i++) {
        for (int j = i; j < 1000; j++) {
            int a = i * i * i + j * j * j;
            if (a <= N) {
                mp[a]++;
            }
        }
    }
    for (auto& e : mp) {
        if (e.second >= 2) {
            arr.push_back(e.first);
        }
    }
    sort(begin(arr), end(arr));
}
class Solution {
   public:
    vector<int> findGoodIntegers(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        int l = 0;
        int r = arr.size() - 1;
        int u = -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (arr[mid] > n) {
                r = mid - 1;
            } else {
                u = mid;
                l = mid + 1;
            }
        }
        vector<int> res(u + 1);
        for (int i = 0; i <= u; i++) {
            res[i] = arr[i];
        }
        return res;
    }
};
