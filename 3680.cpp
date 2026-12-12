using namespace std;


// time: O(N^3), space: O(N^3)
const int N = 50;
vector<vector<int>> sol[N + 1];
bool isInit = false;
static void init() {
    int edge = 20;
    for (int i = 5; i <= N; i++) {
        sol[i] = vector<vector<int>>(edge);
        int half = i >> 1;
        bool isOdd = i & 1;
        int k = 0;
        for (int l = 2; l < half + isOdd; l++) {
            for (int j = 0; j < i; j++) {
                int a = (j + l) % i;
                sol[i][k++] = {j, a};
            }
            for (int j = 0; j < i; j++) {
                int a = (j + l) % i;
                sol[i][k++] = {a, j};
            }
        }
        if (isOdd) {
            int a = half;
            for (int j = 0; j < i; j++) {
                sol[i][k++] = {a, (a + 1) % i};
                a = (a + 2) % i;
            }
            for (int j = 0; j < i; j++) {
                sol[i][k++] = {(a + 1) % i, a};
                a = (a + 2) % i;
            }
        } else {
            for (int j = 0; j < half; j++) {
                int a = (j + half) % i;
                sol[i][k++] = {j, a};
            }
            for (int j = 0; j < half; j++) {
                int a = (j + half) % i;
                sol[i][k++] = {a, j};
            }
            for (int j = 0; j < i; j += 2) {
                sol[i][k++] = {j, j + 1};
            }
            for (int j = 0; j < i; j += 2) {
                sol[i][k++] = {j + 1, j};
            }
            for (int j = 1; j < i; j += 2) {
                sol[i][k++] = {j, (j + 1) % i};
            }
            for (int j = 1; j < i; j += 2) {
                sol[i][k++] = {(j + 1) % i, j};
            }
        }
        edge += i << 1;
    }
}

class Solution {
   public:
    vector<vector<int>> generateSchedule(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        if (n < 5) {
            return {};
        }
        return sol[n];
    }
};
