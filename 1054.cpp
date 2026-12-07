#include <map>
#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int n = barcodes.size();
        for (int i = 0; i < n; i++) {
            int j = i + 1;
            while (j < n && barcodes[i] == barcodes[j]) {
                j++;
            }
            if (j < n) {
                swap(barcodes[i + 1], barcodes[j]);
            }
        }
        for (int i = n - 1; i >= 0; i--) {
            int j = i - 1;
            while (j >= 0 && barcodes[i] == barcodes[j]) {
                j--;
            }
            if (j >= 0) {
                swap(barcodes[i - 1], barcodes[j]);
            }
        }
        return barcodes;
    }
};
