class Solution {
public:
    int numberOfAlternatingGroups(vector<int>& colors, int k) {
        int n = colors.size();
        int i = 0;
        int j = 0;
        int groupSize = 1;
        int num = 0;
        while (i < n) {
            if (colors[j % n] == colors[(j + 1) % n]) {
                groupSize = 1;
                i = j + 1;
            } else {
                groupSize++;
                if (groupSize == k) {
                    num++;
                    i++;
                    groupSize--;
                }
            }
            j++;
        }
        return num;
    }
};