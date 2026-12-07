#include <vector>


using namespace std;


const int NUMLO = -1e4;
const int NUMHI = 1e4;
int cnt[NUMHI - NUMLO + 1];

class Solution {
   public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        if (lists.size() == 0) {
            return nullptr;
        }
        memset(cnt, 0, sizeof(cnt));
        int min = NUMHI + 1;
        int max = NUMLO - 1;
        for (auto& l : lists) {
            while (l != nullptr) {
                cnt[l->val - NUMLO]++;
                if (min > l->val) {
                    min = l->val;
                }
                if (max < l->val) {
                    max = l->val;
                }
                l = l->next;
            }
        }
        if (min == NUMHI + 1) {
            return nullptr;
        }
        ListNode* root = new ListNode(min);
        ListNode* cur = root;
        cnt[min - NUMLO]--;
        for (int i = min; i <= max; i++) {
            for (int j = 0; j < cnt[i - NUMLO]; j++) {
                cur->next = new ListNode(i);
                cur = cur->next;
            }
        }
        return root;
    }
};
