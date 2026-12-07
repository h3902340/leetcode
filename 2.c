/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2){
    struct ListNode* output = (struct ListNode*)malloc(sizeof(struct ListNode));
    struct ListNode* l3 = output;
    int carry = 0;
    while(true){
        int sum = carry;
        if(l1 != NULL){
            sum += l1->val;
        }

        if(l2 != NULL){
            sum += l2->val;
        }

        l3->val = sum % 10;
        carry = floor(sum*.1);
        if(l1 != NULL){
            l1 = l1->next;
        }
        if(l2 != NULL){
            l2 = l2->next;
        }
        if(l1 == NULL && l2 == NULL && carry == 0) {
            l3->next = NULL;
            break;
        }
        l3->next = (struct ListNode*)malloc(sizeof(struct ListNode));
        l3 = l3->next;
    }
    return output;
}