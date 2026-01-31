#include <limits>
#include <memory>
#include <stdexcept>
#include <iterator>
#include <initializer_list>

template<typename T, size_t NodeMaxSize = 10, typename Allocator = std::allocator<T>>
class unrolled_list {
public:
    using value_type = T;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using allocator_type = Allocator;
    using reference = T&;
    using const_reference = const T&;

    unrolled_list() : head_(nullptr), tail_(nullptr), size_(0), node_allocator_() {}

    unrolled_list(const Allocator& a) : head_(nullptr), tail_(nullptr), size_(0), node_allocator_(a) {}

    template<typename InputIt>
    unrolled_list(InputIt first, InputIt last, const Allocator& a = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), node_allocator_(a) {
        try {
            for (; first != last; ++first) {
                push_back(*first);
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    unrolled_list(std::initializer_list<T> list, const Allocator& a = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), node_allocator_(a) {
        try {
            for (const_reference value : list) {
                push_back(value);
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    unrolled_list(size_type count, const T& value, const Allocator& a = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), node_allocator_(a) {
        try {
            for (size_type i = 0; i < count; ++i) {
                push_back(value);
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    unrolled_list(const unrolled_list& other, const Allocator& a = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), node_allocator_(a) {
        try {
            for (const_reference value : other) {
                push_back(value);
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    unrolled_list& operator=(const unrolled_list& other) {
        if (this != &other) {
            unrolled_list tmp(other, node_allocator_);
            swap(tmp);
        }
        return *this;
    }

    unrolled_list& operator=(std::initializer_list<T> ilist) {
        clear();
        try {
            for (const_reference value : ilist) {
                push_back(value);
            }
        } catch (...) {
            clear();
            throw;
        }
        return *this;
    }

    ~unrolled_list() {
        clear();
    }

    size_type size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    size_type max_size() const {
        return std::numeric_limits<size_type>::max();
    }

    allocator_type get_allocator() const {
        return allocator_type(node_allocator_);
    }

    reference front() {
        if (empty()) {
            throw std::out_of_range("unrolled_list is empty");
        }
        return head_->data_[0];
    }

    const_reference front() const {
        if (empty()) {
            throw std::out_of_range("unrolled_list is empty");
        }
        return head_->data_[0];
    }

    reference back() {
        if (empty()) {
            throw std::out_of_range("unrolled_list is empty");
        }
        return tail_->data_[tail_->size_ - 1];
    }

    const_reference back() const {
        if (empty()) {
            throw std::out_of_range("unrolled_list is empty");
        }
        return tail_->data_[tail_->size_ - 1];
    }

    void swap(unrolled_list& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
        std::swap(node_allocator_, other.node_allocator_);
    }

    template<bool IsConst>
    class UniIterator {
    public:
        using ContainerType = typename std::conditional<IsConst, const unrolled_list, unrolled_list>::type;
        using NodeType = typename std::conditional<IsConst, const typename ContainerType::Node, typename ContainerType::Node>::type;
        using value_type = T;
        using pointer = typename std::conditional<IsConst, const T*, T*>::type;
        using reference = typename std::conditional<IsConst, const T&, T&>::type;
        using iterator_category = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;

        UniIterator(NodeType* node, size_type index, const ContainerType* list)
            : node_(node), index_(index), list_(list) {}

        operator UniIterator<true>() const {
            return UniIterator<true>(node_, index_, list_);
        }

        reference operator*() const {
            return node_->data_[index_];
        }
        pointer operator->() const {
            return &(node_->data_[index_]);
        }

        UniIterator& operator++() {
            if (!node_) {
                return *this;
            }
            if (index_ + 1 < node_->size_) {
                ++index_;
            } else {
                node_ = node_->next_;
                index_ = 0;
            }
            return *this;
        }

        UniIterator operator++(int) {
            UniIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        UniIterator& operator--() {
            if (!node_) {
                node_ = list_->tail_;
                if (node_) {
                    index_ = node_->size_ - 1;
                }
            } else if (index_ > 0) {
                --index_;
            } else {
                node_ = node_->prev_;
                if (node_) {
                    index_ = node_->size_ - 1;
                }
            }
            return *this;
        }

        UniIterator operator--(int) {
            UniIterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const UniIterator& other) const {
            return node_ == other.node_ && index_ == other.index_;
        }

        bool operator!=(const UniIterator& other) const {
            return !(*this == other);
        }

        NodeType* get_node() const {
            return node_;
        }

        size_type get_index() const {
            return index_;
        }

        const ContainerType* get_container() const noexcept {
            return list_;
        }

    private:
        NodeType* node_;
        size_type index_;
        const ContainerType* list_;
    };

    using iterator = UniIterator<false>;
    using const_iterator = UniIterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    iterator begin() {
        return iterator(head_, 0, this);
    }

    iterator end() {
        return iterator(nullptr, 0, this);
    }

    const_iterator begin() const {
        return const_iterator(head_, 0, this);
    }

    const_iterator end() const {
        return const_iterator(nullptr, 0, this);
    }

    const_iterator cbegin() const {
        return begin();
    }

    const_iterator cend() const {
        return end();
    }

    reverse_iterator rbegin() {
        return reverse_iterator(tail_, tail_ ? tail_->size_ - 1 : 0, this);
    }

    reverse_iterator rend() {
        return reverse_iterator(nullptr, 0, this);
    }

    const_reverse_iterator rbegin() const {
        return const_reverse_iterator(tail_, tail_ ? tail_->size_ - 1 : 0, this);
    }

    const_reverse_iterator rend() const {
        return const_reverse_iterator(nullptr, 0, this);
    }

    const_reverse_iterator crbegin() const {
        return rbegin();
    }

    const_reverse_iterator crend() const  {
        return rend();
    }

    iterator insert(const_iterator pos, const_reference value) {
        Node* node = const_cast<Node*>(pos.get_node());
        size_type index = pos.get_index();
    
        if (!node) {
            if (!tail_) {
                node = allocate_node();
                head_ = tail_ = node;
                index = 0;
            } else {
                node = tail_;
                index = node->size_;
            }
        }
    
        if (node->size_ < NodeMaxSize) {
            for (size_type i = node->size_; i > index; --i) {
                node_allocator_traits::construct(node_allocator_, &node->data_[i], node->data_[i - 1]);
                node_allocator_traits::destroy(node_allocator_, &node->data_[i - 1]);
            }
            try {
                node_allocator_traits::construct(node_allocator_, &node->data_[index], value);
            } catch (...) {
                for (size_type i = index; i < node->size_; ++i) {
                    node_allocator_traits::construct(node_allocator_, &node->data_[i], node->data_[i + 1]);
                    node_allocator_traits::destroy(node_allocator_, &node->data_[i + 1]);
                }
                throw;
            }
            ++node->size_;
            ++size_;
            return iterator(node, index, this);
        } else {
            Node* new_node = allocate_node();
            new_node->next_ = node->next_;
            if (node->next_) {
                node->next_->prev_ = new_node;
            } else {
                tail_ = new_node;
            }
            node->next_ = new_node;
            new_node->prev_ = node;
    
            size_type first_node_size = (NodeMaxSize + 1) / 2;
            size_type second_node_size = NodeMaxSize - first_node_size;
    
            try {
                for (size_type i = 0; i < second_node_size; ++i) {
                    node_allocator_traits::construct(node_allocator_, &new_node->data_[i], node->data_[first_node_size + i]);
                    node_allocator_traits::destroy(node_allocator_, &node->data_[first_node_size + i]);
                }
            } catch (...) {
                for (size_type i = 0; i < second_node_size; ++i) {
                    node_allocator_traits::construct(node_allocator_, &node->data_[first_node_size + i], new_node->data_[i]);
                    node_allocator_traits::destroy(node_allocator_, &new_node->data_[i]);
                }
                deallocate_node(new_node);
                throw;
            }
    
            new_node->size_ = second_node_size;
            node->size_ = first_node_size;
    
            if (index < first_node_size) {
                for (size_type i = node->size_; i > index; --i) {
                    node_allocator_traits::construct(node_allocator_, &node->data_[i], node->data_[i - 1]);
                    node_allocator_traits::destroy(node_allocator_, &node->data_[i - 1]);
                }
                try {
                    node_allocator_traits::construct(node_allocator_, &node->data_[index], value);
                } catch (...) {
                    for (size_type i = index; i < node->size_; ++i) {
                        node_allocator_traits::construct(node_allocator_, &node->data_[i], node->data_[i + 1]);
                        node_allocator_traits::destroy(node_allocator_, &node->data_[i + 1]);
                    }
                    throw;
                }
                ++node->size_;
                ++size_;
                return iterator(node, index, this);
            } else {
                index -= first_node_size;
                for (size_type i = new_node->size_; i > index; --i) {
                    node_allocator_traits::construct(node_allocator_, &new_node->data_[i], new_node->data_[i - 1]);
                    node_allocator_traits::destroy(node_allocator_, &new_node->data_[i - 1]);
                }
                try {
                    node_allocator_traits::construct(node_allocator_, &new_node->data_[index], value);
                } catch (...) {
                    for (size_type i = index; i < new_node->size_; ++i) {
                        node_allocator_traits::construct(node_allocator_, &new_node->data_[i], new_node->data_[i + 1]);
                        node_allocator_traits::destroy(node_allocator_, &new_node->data_[i + 1]);
                    }
                    throw;
                }
                ++new_node->size_;
                ++size_;
                return iterator(new_node, index, this);
            }
        }
    }

    iterator insert(const_iterator pos, size_type n, const_reference value) noexcept {
        for (size_type i = 0; i < n; ++i) {
            pos = insert(pos, value);
        }
        return pos;
    }

    iterator erase(const_iterator pos) noexcept {
        Node* node = const_cast<Node*>(pos.get_node());
        size_type index = pos.get_index();
        node_allocator_traits::destroy(node_allocator_, &node->data_[index]);
    
        for (size_type i = index; i < node->size_ - 1; ++i) {
            node_allocator_traits::construct(node_allocator_, &node->data_[i], node->data_[i + 1]);
            node_allocator_traits::destroy(node_allocator_, &node->data_[i + 1]);
        }
        --node->size_;
        --size_;
    
        if (node->size_ == 0 && (node != head_ || node != tail_)) {
            Node* next_node = node->next_;
            if (node->prev_) {
                node->prev_->next_ = node->next_;
            } else {
                head_ = node->next_;
            }
            if (node->next_) {
                node->next_->prev_ = node->prev_;
            } else {
                tail_ = node->prev_;
            }
            deallocate_node(node);
            return iterator(next_node, 0, this);
        }
    
        return iterator(node, index, this);
    }


    iterator erase(const_iterator first, const_iterator last) noexcept {
        while (first != last) {
            first = erase(first);
        }
        return first;
    }

    void push_back(const_reference value) {
        if (tail_ == nullptr || tail_->size_ == NodeMaxSize) {
            Node* new_node = allocate_node();
            try {
                node_allocator_traits::construct(node_allocator_, &new_node->data_[0], value);
            } catch (...) {
                deallocate_node(new_node);
                throw;
            }
    
            new_node->prev_ = tail_;
            if (tail_ != nullptr) {
                tail_->next_ = new_node;
            } else {
                head_ = new_node;
            }
            tail_ = new_node;
            new_node->size_ = 1;
        } else {
            try {
                node_allocator_traits::construct(node_allocator_, &tail_->data_[tail_->size_], value);
            } catch (...) {
                throw;
            }
            ++tail_->size_;
        }
        ++size_;
    }

    void pop_back() noexcept {
        if (!empty()) {
            erase(--end());
        }
    }

    void push_front(const_reference value) {
        if (head_ == nullptr || head_->size_ == NodeMaxSize) {
            Node* new_node = allocate_node();
            try {
                node_allocator_traits::construct(node_allocator_, &new_node->data_[0], value);
            } catch (...) {
                deallocate_node(new_node);
                throw;
            }

            new_node->next_ = head_;
            if (head_ != nullptr) {
                head_->prev_ = new_node;
            } else {
                tail_ = new_node;
            }
            head_ = new_node;
            new_node->size_ = 1;
        } else {
            for (size_type i = head_->size_; i > 0; --i) {
                node_allocator_traits::construct(node_allocator_, &head_->data_[i], head_->data_[i - 1]);
                node_allocator_traits::destroy(node_allocator_, &head_->data_[i - 1]);
            }
            try {
                node_allocator_traits::construct(node_allocator_, &head_->data_[0], value);
            } catch (...) {
                for (size_type i = 0; i < head_->size_; ++i) {
                    node_allocator_traits::construct(node_allocator_, &head_->data_[i], head_->data_[i + 1]);
                    node_allocator_traits::destroy(node_allocator_, &head_->data_[i + 1]);
                }
                throw;
            }
            ++head_->size_;
        }
        ++size_;
    }

    void pop_front() noexcept {
        if (!empty()) {
            erase(begin());
        }
    }

    void clear() noexcept {
        while (head_) {
            Node* next = head_->next_;
            for (size_type i = 0; i < head_->size_; ++i) {
                node_allocator_traits::destroy(node_allocator_, &head_->data_[i]);
            }
            node_allocator_traits::deallocate(node_allocator_, head_, 1);
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    bool operator==(const unrolled_list& other) const {
        if (size_ != other.size_) {
            return false;
        }
        const_iterator it1 = begin(), it2 = other.begin();
        while (it1 != end()) {
            if (*it1 != *it2) {
                return false;
            }
            ++it1;
            ++it2;
        }
        return true;
    }

    bool operator!=(const unrolled_list& other) const  {
        return !(*this == other);
    }
private:
    struct Node {
        value_type data_[NodeMaxSize];
        size_type size_;
        Node* next_;
        Node* prev_;
    };

    Node* head_;
    Node* tail_;
    size_type size_;

    using NodeAllocator = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
    NodeAllocator node_allocator_;
    using node_allocator_traits = std::allocator_traits<NodeAllocator>;

    Node* allocate_node() {
        Node* node = node_allocator_traits::allocate(node_allocator_, 1);
        node->size_ = 0;
        node->next_ = nullptr;
        node->prev_ = nullptr;
        return node;
    }

    void deallocate_node(Node* node) {
        node_allocator_traits::deallocate(node_allocator_, node, 1);
    }
};
