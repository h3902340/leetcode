using namespace std;


class Solution {
   public:
    int maxDistance(vector<int>& colors) {
        int n = colors.size();
        if (colors[0] != colors[n - 1]) {
            return n - 1;
        }
        int i = 1;
        int j = n - 2;
        while (colors[i - 1] == colors[i]) {
            i++;
        }
        while (colors[j + 1] == colors[j]) {
            j--;
        }
        return max(n - 1 - i, j);
    }
};
