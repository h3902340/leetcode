#include <algorithm>
#include <stack>
#include <utility>

class MinStack {
    std::stack<std::pair<int, int>> values;

public:
    MinStack() = default;

    void push(int value) {
        const int currentMin = values.empty() ? value : std::min(value, values.top().second);
        values.emplace(value, currentMin);
    }

    void pop() { values.pop(); }
    int top() { return values.top().first; }
    int getMin() { return values.top().second; }
};