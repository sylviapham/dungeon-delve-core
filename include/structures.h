#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <memory>
#include <string>
#include <utility>
#include <cstddef>

// ===========================================================================
// InventoryList
// Hand-written singly linked list.
// Each node owns the next node.
// The tail pointer is non-owning.
// ===========================================================================

template <typename T>
class InventoryList {
private:
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        explicit Node(const T& value) : data(value) {}
    };

    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    std::size_t count_ = 0;

public:
    InventoryList() = default;

    InventoryList(const InventoryList&) = delete;
    InventoryList& operator=(const InventoryList&) = delete;

    ~InventoryList()
    {
        clear();
    }

    void insert(const T& value)
    {
        auto node = std::make_unique<Node>(value);
        Node* new_tail = node.get();

        if (tail_)
            tail_->next = std::move(node);
        else
            head_ = std::move(node);

        tail_ = new_tail;
        ++count_;
    }

    bool remove(const T& value)
    {
        std::unique_ptr<Node>* link = &head_;
        Node* previous = nullptr;

        while (*link)
        {
            if ((*link)->data == value)
            {
                auto removed = std::move(*link);
                *link = std::move(removed->next);

                if (removed.get() == tail_)
                    tail_ = previous;

                --count_;
                return true;
            }

            previous = link->get();
            link = &((*link)->next);
        }

        return false;
    }

    const T* find(const T& value) const
    {
        const Node* current = head_.get();

        while (current)
        {
            if (current->data == value)
                return &current->data;

            current = current->next.get();
        }

        return nullptr;
    }

    template <typename Visitor>
    void traverse(Visitor visit) const
    {
        const Node* current = head_.get();

        while (current)
        {
            visit(current->data);
            current = current->next.get();
        }
    }

    bool empty() const
    {
        return count_ == 0;
    }

    std::size_t size() const
    {
        return count_;
    }

    // Iterative destruction prevents recursive stack overflow.
    void clear()
    {
        while (head_)
        {
            auto removed = std::move(head_);
            head_ = std::move(removed->next);
        }

        tail_ = nullptr;
        count_ = 0;
    }
};

// ===========================================================================
// ActionStack
// Last-in-first-out structure for combat undo.
// Each node owns the next node below it.
// ===========================================================================

template <typename T>
class ActionStack {
private:
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        explicit Node(const T& value) : data(value) {}
    };

    std::unique_ptr<Node> top_;
    std::size_t count_ = 0;

public:
    ActionStack() = default;

    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    ~ActionStack()
    {
        clear();
    }

    void push(const T& value)
    {
        auto node = std::make_unique<Node>(value);

        node->next = std::move(top_);
        top_ = std::move(node);

        ++count_;
    }

    bool pop(T& result)
    {
        if (!top_)
            return false;

        result = top_->data;

        auto removed = std::move(top_);
        top_ = std::move(removed->next);

        --count_;
        return true;
    }

    const T* peek() const
    {
        return top_ ? &top_->data : nullptr;
    }

    bool empty() const
    {
        return count_ == 0;
    }

    std::size_t size() const
    {
        return count_;
    }

    void clear()
    {
        while (top_)
        {
            auto removed = std::move(top_);
            top_ = std::move(removed->next);
        }

        count_ = 0;
    }
};

// ===========================================================================
// TurnQueue
// First-in-first-out structure for initiative order.
// The front owns the chain; the rear observes the last node.
// ===========================================================================

template <typename T>
class TurnQueue {
private:
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        explicit Node(const T& value) : data(value) {}
    };

    std::unique_ptr<Node> front_;
    Node* rear_ = nullptr;
    std::size_t count_ = 0;

public:
    TurnQueue() = default;

    TurnQueue(const TurnQueue&) = delete;
    TurnQueue& operator=(const TurnQueue&) = delete;

    ~TurnQueue()
    {
        clear();
    }

    void enqueue(const T& value)
    {
        auto node = std::make_unique<Node>(value);
        Node* new_rear = node.get();

        if (rear_)
            rear_->next = std::move(node);
        else
            front_ = std::move(node);

        rear_ = new_rear;
        ++count_;
    }

    bool dequeue(T& result)
    {
        if (!front_)
            return false;

        result = front_->data;

        auto removed = std::move(front_);
        front_ = std::move(removed->next);

        --count_;

        if (!front_)
            rear_ = nullptr;

        return true;
    }

    const T* peek() const
    {
        return front_ ? &front_->data : nullptr;
    }

    bool empty() const
    {
        return count_ == 0;
    }

    std::size_t size() const
    {
        return count_;
    }

    void clear()
    {
        while (front_)
        {
            auto removed = std::move(front_);
            front_ = std::move(removed->next);
        }

        rear_ = nullptr;
        count_ = 0;
    }
};

// ===========================================================================
// SkillTree
// Hand-written binary search tree.
// Children are owning pointers; parent pointers are non-owning.
// Supports recursive and iterative in-order traversal.
// ===========================================================================

template <typename Key, typename Value>
class SkillTree {
private:
    struct Node {
        Key key;
        Value data;

        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;

        Node* parent;

        Node(const Key& k, const Value& value, Node* p)
            : key(k), data(value), parent(p) {}
    };

    std::unique_ptr<Node> root_;
    std::size_t count_ = 0;

    template <typename Visitor>
    static void recursive_walk(const Node* node, Visitor& visit)
    {
        if (!node)
            return;

        recursive_walk(node->left.get(), visit);
        visit(node->key, node->data);
        recursive_walk(node->right.get(), visit);
    }

public:
    SkillTree() = default;

    SkillTree(const SkillTree&) = delete;
    SkillTree& operator=(const SkillTree&) = delete;

    ~SkillTree()
    {
        clear();
    }

    bool insert(const Key& key, const Value& value)
    {
        std::unique_ptr<Node>* link = &root_;
        Node* parent = nullptr;

        while (*link)
        {
            parent = link->get();

            if (key < parent->key)
                link = &(parent->left);
            else if (parent->key < key)
                link = &(parent->right);
            else
                return false;
        }

        *link = std::make_unique<Node>(key, value, parent);

        ++count_;
        return true;
    }

    const Value* find(const Key& key) const
    {
        const Node* current = root_.get();

        while (current)
        {
            if (key < current->key)
                current = current->left.get();
            else if (current->key < key)
                current = current->right.get();
            else
                return &current->data;
        }

        return nullptr;
    }

    template <typename Visitor>
    void traverse_recursive(Visitor visit) const
    {
        recursive_walk(root_.get(), visit);
    }

    template <typename Visitor>
    void traverse_iterative(Visitor visit) const
    {
        // Use our own ActionStack instead of std::stack.
        ActionStack<const Node*> stack;

        const Node* current = root_.get();

        while (current || !stack.empty())
        {
            while (current)
            {
                stack.push(current);
                current = current->left.get();
            }

            if (!stack.pop(current))
                break;

            visit(current->key, current->data);
            current = current->right.get();
        }
    }

    bool empty() const
    {
        return count_ == 0;
    }

    std::size_t size() const
    {
        return count_;
    }

    // Iterative cleanup avoids recursively destroying a deep tree.
    void clear()
    {
        Node* current = root_.get();

        while (current)
        {
            if (current->left)
            {
                current = current->left.get();
            }
            else if (current->right)
            {
                current = current->right.get();
            }
            else
            {
                Node* parent = current->parent;

                if (!parent)
                {
                    root_.reset();
                    current = nullptr;
                }
                else
                {
                    if (parent->left.get() == current)
                        parent->left.reset();
                    else
                        parent->right.reset();

                    current = parent;
                }
            }
        }

        count_ = 0;
    }
};

#endif // STRUCTURES_H
