#include <vector>


using namespace std;


class Solution {
   public:
    void reorderList(ListNode *head) {
        ListNode *a = head;
        ListNode *b = head;
        while (b->next) {
            a = a->next;
            b = b->next->next;
            if (b == nullptr) break;
        }
        b = nullptr;
        while (a) {
            ListNode *temp = a->next;
            a->next = b;
            b = a;
            a = temp;
        }
        a = head;
        while (a->next) {
            ListNode *temp = a->next;
            a->next = b;
            a = temp;
            if (b == nullptr) {
                break;
            }
            temp = b->next;
            b->next = a;
            b = temp;
        }
    }
};
