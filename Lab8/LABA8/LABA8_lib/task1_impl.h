#pragma once
#include <memory>
#include <functional>
#include <vector>
#include <stdexcept>

template<typename Key, typename Value = int, typename Compare = std::less<Key>>
class BinarySearchTree {
public:
    struct Node {
        std::pair<const Key, Value> data;
        std::weak_ptr<Node> parent;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;
        Node(const Key& k, const Value& v = Value{}) : data(k, v) {}
    };

protected:
    using NodePtr = std::shared_ptr<Node>;
    NodePtr root;
    Compare comp;
    size_t count;

    NodePtr addRec(NodePtr n, const Key& k, const Value& v) {
        if (!n) {
            ++count;
            return std::make_shared<Node>(k, v);
        }
        if (comp(k, n->data.first)) {
            n->left = addRec(n->left, k, v);
            if (n->left) n->left->parent = n;
        } else if (comp(n->data.first, k)) {
            n->right = addRec(n->right, k, v);
            if (n->right) n->right->parent = n;
        }
        return n;
    }

    NodePtr findMin(NodePtr n) const {
        while (n && n->left) n = n->left;
        return n;
    }

    NodePtr findMax(NodePtr n) const {
        while (n && n->right) n = n->right;
        return n;
    }

    NodePtr removeRec(NodePtr n, const Key& k) {
        if (!n) return nullptr;
        if (comp(k, n->data.first)) {
            n->left = removeRec(n->left, k);
            if (n->left) n->left->parent = n;
        } else if (comp(n->data.first, k)) {
            n->right = removeRec(n->right, k);
            if (n->right) n->right->parent = n;
        } else {
            --count;
            if (!n->left && !n->right) return nullptr;
            if (!n->left) {
                auto res = n->right;
                if (res) res->parent = n->parent;
                return res;
            }
            if (!n->right) {
                auto res = n->left;
                if (res) res->parent = n->parent;
                return res;
            }
            auto succ = findMin(n->right);
            // Копируем только значение, ключ остаётся неизменным
            const_cast<Key&>(n->data.first) = succ->data.first;
            n->data.second = succ->data.second;
            n->right = removeRec(n->right, succ->data.first);
            if (n->right) n->right->parent = n;
        }
        return n;
    }

    NodePtr findRec(NodePtr n, const Key& k) const {
        if (!n) return nullptr;
        if (k == n->data.first) return n;
        return comp(k, n->data.first) ? findRec(n->left, k) : findRec(n->right, k);
    }

    void traverseInOrderRec(NodePtr n, const std::function<void(const Key&, const Value&)>& cb) const {
        if (!n) return;
        traverseInOrderRec(n->left, cb);
        cb(n->data.first, n->data.second);
        traverseInOrderRec(n->right, cb);
    }

    NodePtr findLCARec(NodePtr n, const Key& k1, const Key& k2) const {
        if (!n) return nullptr;
        if (comp(k1, n->data.first) && comp(k2, n->data.first))
            return findLCARec(n->left, k1, k2);
        if (comp(n->data.first, k1) && comp(n->data.first, k2))
            return findLCARec(n->right, k1, k2);
        return n;
    }

public:
    BinarySearchTree(Compare c = Compare{}) : root(nullptr), comp(c), count(0) {}

    bool add(const Key& key, const Value& val = Value{}) {
        if (contains(key)) return false;
        root = addRec(root, key, val);
        return true;
    }

    bool remove(const Key& key) {
        if (!contains(key)) return false;
        root = removeRec(root, key);
        return true;
    }

    bool find(const Key& key, Value& out) const {
        auto n = findRec(root, key);
        if (n) { out = n->data.second; return true; }
        return false;
    }

    bool contains(const Key& key) const {
        return findRec(root, key) != nullptr;
    }

    void traverseInOrder(const std::function<void(const Key&, const Value&)>& cb) const {
        traverseInOrderRec(root, cb);
    }

    void traversePreOrder(const std::function<void(const Key&, const Value&)>& cb) const {
        std::function<void(NodePtr)> helper = [&](NodePtr n) {
            if (!n) return;
            cb(n->data.first, n->data.second);
            helper(n->left);
            helper(n->right);
        };
        helper(root);
    }

    void traversePostOrder(const std::function<void(const Key&, const Value&)>& cb) const {
        std::function<void(NodePtr)> helper = [&](NodePtr n) {
            if (!n) return;
            helper(n->left);
            helper(n->right);
            cb(n->data.first, n->data.second);
        };
        helper(root);
    }

    std::vector<std::pair<Key, Value>> toVector() const {
        std::vector<std::pair<Key, Value>> res;
        traverseInOrder([&res](const Key& k, const Value& v) {
            res.emplace_back(k, v);
        });
        return res;
    }

    Key findLCA(const Key& k1, const Key& k2) const {
        if (!contains(k1) || !contains(k2))
            throw std::invalid_argument("Key not found");
        auto lca = findLCARec(root, k1, k2);
        if (!lca) throw std::runtime_error("LCA not found");
        return lca->data.first;
    }

    class iterator {
        NodePtr cur;
        static NodePtr findNext(NodePtr n) {
            if (!n) return nullptr;
            if (n->right) {
                n = n->right;
                while (n->left) n = n->left;
                return n;
            }
            while (auto p = n->parent.lock()) {
                if (p->left && p->left.get() == n.get()) return p;
                n = p;
            }
            return nullptr;
        }
    public:
        explicit iterator(NodePtr p = nullptr) : cur(p) {}
        std::pair<const Key, Value>& operator*() { return cur->data; }
        std::pair<const Key, Value>* operator->() { return &(cur->data); }
        iterator& operator++() { cur = findNext(cur); return *this; }
        bool operator!=(const iterator& o) const { return cur != o.cur; }
        bool operator==(const iterator& o) const { return cur == o.cur; }
    };

    iterator begin() const { return iterator(findMin(root)); }
    iterator end() const { return iterator(nullptr); }

    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    void clear() { root = nullptr; count = 0; }
    NodePtr getRoot() const { return root; }

    bool insertSubtree(const Key& parentKey, BinarySearchTree&& subtree, bool asLeft) {
        auto parent = findRec(root, parentKey);
        if (!parent || !subtree.root) return false;
        if (asLeft) {
            parent->left = subtree.root;
            subtree.root->parent = parent;
        } else {
            parent->right = subtree.root;
            subtree.root->parent = parent;
        }
        count += subtree.count;
        return true;
    }

    bool removeSubtree(const Key& rootKey) { return remove(rootKey); }
    bool insertAtPosition(const Key&, const Key& newKey, const Value& newVal, bool) {
        return add(newKey, newVal);
    }
};