#include <vector>


using namespace std;


class Solution {
   public:
    bool hasCycle(ListNode* head) {
        if (head == nullptr) {
            return false;
        }
        // Floyd's tortoise and hare
        ListNode* a = head;
        ListNode* b = head->next;
        while (b) {
            if (a == b) return true;
            a = a->next;
            if (b->next == nullptr) {
                return false;
            }
            b = b->next->next;
        }
        return false;
    }
};
