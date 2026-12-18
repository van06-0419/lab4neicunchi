#ifndef MY_LIST_HPP
#define MY_LIST_HPP

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

template <typename T, typename Allocator = std::allocator<T>>
class MyList {
    struct Node {
        T value;
        Node* next;
    };

    using NodeAlloc = typename Allocator::template rebind<Node>::other;

public:
    using value_type     = T;
    using allocator_type = Allocator;
    using size_type      = std::size_t;

    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = T;
        using difference_type   = std::ptrdiff_t;
        using pointer           = T*;
        using reference         = T&;

        explicit iterator(Node* p = nullptr) : node_(p) {}

        T& operator*()  const { return node_->value; }
        T* operator->() const { return &node_->value; }

        iterator& operator++() { node_ = node_->next; return *this; }
        iterator  operator++(int) { iterator old = *this; node_ = node_->next; return old; }

        bool operator==(const iterator& other) const { return node_ == other.node_; }
        bool operator!=(const iterator& other) const { return node_ != other.node_; }

    private:
        Node* node_;
        friend class MyList;
    };

    MyList() : nodeAlloc_() {}

    explicit MyList(const Allocator& alloc) : nodeAlloc_(NodeAlloc(alloc)) {}

    MyList(const MyList&) = delete;
    MyList& operator=(const MyList&) = delete;

    ~MyList() { clearStorage(); }

    void push_back(const T& value) {
        Node* node = nodeAlloc_.allocate(1);
        ::new (static_cast<void*>(node)) Node{value, nullptr};

        if (head_ == nullptr) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    size_type size()  const noexcept { return size_; }
    bool      empty() const noexcept { return size_ == 0; }

    iterator       begin() noexcept { return iterator(head_); }
    iterator       end()   noexcept { return iterator(nullptr); }
    iterator       begin() const noexcept { return iterator(head_); }
    iterator       end()   const noexcept { return iterator(nullptr); }

private:
    void clearStorage() noexcept {
        Node* cur = head_;
        while (cur != nullptr) {
            Node* next = cur->next;
            cur->~Node();
            nodeAlloc_.deallocate(cur, 1);
            cur = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    Node* head_ = nullptr;   // первый узел / 头节点
    Node* tail_ = nullptr;   // последний узел / 尾节点
    size_type size_ = 0;     // число элементов / 元素个数
    NodeAlloc nodeAlloc_;    // аллокатор узлов / 节点分配器
};

#endif // MY_LIST_HPP
