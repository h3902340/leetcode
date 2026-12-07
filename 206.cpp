using namespace std;


class Solution {
   public:
    ListNode* reverseList(ListNode* head) {
        if (!head) {
            return head;
        }
        ListNode* pre = head;
        ListNode* cur = head->next;
        while (cur) {
            auto temp = cur->next;
            cur->next = head;
            head = cur;
            pre->next = temp;
            cur = temp;
        }
        return head;
    }
};
