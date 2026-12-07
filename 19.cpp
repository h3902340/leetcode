#include <vector>


using namespace std;


class Solution {
   public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* temp = head;
        ListNode* temp2 = head;
        for (int i = 0; i < n; i++) {
            temp = temp->next;
        }
        if (temp == nullptr) {
            return head->next;
        }
        temp = temp->next;
        while (temp) {
            temp = temp->next;
            temp2 = temp2->next;
        }
        temp2->next = temp2->next->next;
        return head;
    }
};
