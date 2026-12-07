using namespace std;


class Solution
{
public:
    ListNode *rotateRight(ListNode *head, int k)
    {
        if (!head)
        {
            return head;
        }
        int n = 1;
        auto tail = head;
        while (tail->next)
        {
            tail = tail->next;
            n++;
        }
        k %= n;
        if (k == 0)
        {
            return head;
        }
        tail->next = head;
        for (int i = 0; i < n - k - 1; i++)
        {
            head = head->next;
        }
        tail = head;
        head = head->next;
        tail->next = nullptr;
        return head;
    }
};
