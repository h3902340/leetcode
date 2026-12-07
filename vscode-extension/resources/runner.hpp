#pragma once

#if __has_include(<bits/stdc++.h>)
#include <bits/stdc++.h>
#else
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <ranges>
#include <set>
#include <span>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#endif

// The judge supplies these structures. Keep the definitions in the local
// driver so the editable solution can use the official C++ starter code.
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : ListNode(0, nullptr) {}
    ListNode(int x) : ListNode(x, nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : TreeNode(0, nullptr, nullptr) {}
    TreeNode(int x) : TreeNode(x, nullptr, nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

namespace leetcode_examples {

inline ListNode* make_list(std::initializer_list<int> values) {
    ListNode dummy;
    auto* tail = &dummy;
    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

inline TreeNode* make_tree(std::initializer_list<std::optional<int>> values) {
    auto value = values.begin();
    if (value == values.end() || !*value) {
        return nullptr;
    }
    auto* root = new TreeNode(**value++);
    std::queue<TreeNode*> parents;
    parents.push(root);
    while (value != values.end() && !parents.empty()) {
        auto* parent = parents.front();
        parents.pop();
        for (auto slot : {&parent->left, &parent->right}) {
            if (value == values.end()) {
                break;
            }
            if (*value) {
                *slot = new TreeNode(**value);
                parents.push(*slot);
            }
            ++value;
        }
    }
    return root;
}

inline void write_json(std::ostream& out, std::string_view value) {
    constexpr char hex[] = "0123456789abcdef";
    out << '"';
    for (unsigned char ch : value) {
        if (ch == '"' || ch == '\\') {
            out << '\\' << static_cast<char>(ch);
        } else if (ch < 0x20) {
            out << "\\u00" << hex[ch >> 4] << hex[ch & 0x0f];
        } else {
            out << static_cast<char>(ch);
        }
    }
    out << '"';
}

inline void write_json(std::ostream& out, char value) {
    write_json(out, std::string_view(&value, 1));
}

inline void write_json(std::ostream& out, bool value) {
    out << (value ? "true" : "false");
}

template <typename T>
requires (std::is_arithmetic_v<T>)
void write_json(std::ostream& out, T value) {
    if constexpr (std::is_floating_point_v<T>) {
        out << std::setprecision(std::numeric_limits<T>::max_digits10);
    }
    out << +value;
}

inline void write_json(std::ostream& out, const ListNode* node) {
    out << '[';
    std::unordered_set<const ListNode*> seen;
    for (; node; node = node->next) {
        if (!seen.insert(node).second) {
            throw std::runtime_error("The returned linked list has a cycle");
        }
        if (seen.size() != 1) {
            out << ',';
        }
        out << node->val;
    }
    out << ']';
}

inline void write_json(std::ostream& out, const TreeNode* root) {
    std::vector<std::optional<int>> values;
    std::queue<const TreeNode*> queue;
    std::unordered_set<const TreeNode*> seen;
    if (root) {
        queue.push(root);
    }
    while (!queue.empty()) {
        const auto* node = queue.front();
        queue.pop();
        if (!node) {
            values.push_back(std::nullopt);
            continue;
        }
        if (!seen.insert(node).second) {
            throw std::runtime_error("The returned tree has a repeated node");
        }
        values.push_back(node->val);
        queue.push(node->left);
        queue.push(node->right);
    }
    while (!values.empty() && !values.back()) {
        values.pop_back();
    }
    out << '[';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) {
            out << ',';
        }
        if (values[i]) {
            out << *values[i];
        } else {
            out << "null";
        }
    }
    out << ']';
}

template <typename T>
void write_json(std::ostream& out, const std::vector<T>& values) {
    out << '[';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) {
            out << ',';
        }
        write_json(out, values[i]);
    }
    out << ']';
}

}  // namespace leetcode_examples
