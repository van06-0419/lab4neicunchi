#ifndef POOL_ALLOCATOR_HPP
#define POOL_ALLOCATOR_HPP

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <utility>
#include <vector>

template <typename T, std::size_t BlockSize = 10>
class PoolAllocator {
public:
    using value_type = T;
    using size_type  = std::size_t;
    using pointer    = T*;

    template <typename U>
    struct rebind {
        using other = PoolAllocator<U, BlockSize>;
    };

    PoolAllocator() noexcept = default;

    explicit PoolAllocator(size_type initialCapacity)
        : state_(std::make_shared<State>()) {
        state_->reserve(initialCapacity);
    }

    PoolAllocator(const PoolAllocator&) noexcept = default;
    PoolAllocator& operator=(const PoolAllocator&) noexcept = default;

    template <typename U>
    PoolAllocator(const PoolAllocator<U, BlockSize>&) noexcept
        : state_(std::make_shared<State>()) {}

    ~PoolAllocator() = default;

    pointer allocate(size_type n) {
        if (n == 0) return nullptr;
        state_->ensure(n);  // расширение при нехватке / 槽位不足时扩容
        void* slot = state_->pop();
        if (!slot) throw std::bad_alloc();
        return static_cast<pointer>(slot);
    }

    void deallocate(pointer p, size_type /*n*/) noexcept {
        if (p != nullptr) state_->push(p);
    }

    void release() noexcept { state_->release(); }

    template <typename U, typename... Args>
    void construct(U* p, Args&&... args) {
        ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...);
    }

    void destroy(pointer p) { p->~T(); }

    size_type chunks()    const noexcept { return state_ ? state_->chunks.size() : 0; }
    size_type reserved()  const noexcept { return state_ ? state_->chunks.size() * BlockSize : 0; }
    size_type freeSlots() const noexcept { return state_ ? state_->freeSlots.size() : 0; }

    template <typename, std::size_t> friend class PoolAllocator;

private:
    struct State {
        std::vector<std::unique_ptr<std::uint8_t[]>> chunks;  // блоки памяти / 内存块
        std::vector<void*> freeSlots;                         // свободные слоты / 空闲槽

        static constexpr size_type stride() {
            return (sizeof(T) + alignof(T) - 1) / alignof(T) * alignof(T);
        }

        void reserve(size_type slots) {
            while (freeSlots.size() < slots) addChunk();
        }

        void ensure(size_type n) {
            if (freeSlots.size() < n) addChunk();
        }

        void addChunk() {
            const size_type bytes = BlockSize * stride();
            auto chunk = std::unique_ptr<std::uint8_t[]>(new std::uint8_t[bytes]);
            std::uint8_t* base = chunk.get();
            for (size_type i = 0; i < BlockSize; ++i)
                freeSlots.push_back(base + i * stride());
            chunks.push_back(std::move(chunk));
        }

        void* pop() {
            if (freeSlots.empty()) return nullptr;
            void* p = freeSlots.back();
            freeSlots.pop_back();
            return p;
        }

        void push(void* p) { freeSlots.push_back(p); }

        void release() noexcept {
            freeSlots.clear();
            chunks.clear();
        }
    };

    std::shared_ptr<State> state_;
};

template <typename T, typename U, std::size_t B>
constexpr bool operator==(const PoolAllocator<T, B>& a,
                          const PoolAllocator<U, B>& b) noexcept {
    return a.state_ == b.state_;
}

template <typename T, typename U, std::size_t B>
constexpr bool operator!=(const PoolAllocator<T, B>& a,
                          const PoolAllocator<U, B>& b) noexcept {
    return !(a == b);
}

#endif // POOL_ALLOCATOR_HPP
