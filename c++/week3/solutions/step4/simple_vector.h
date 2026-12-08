// 步驟 2～5：自己實作的 vector
#pragma once
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

#include "todo.h"

// 擴容策略：給一個目前的容量，回傳新的容量
struct DoubleGrowth {
    static std::size_t next(std::size_t cap) { return cap == 0 ? 1 : cap * 2; }
};

struct PlusOneGrowth {  // 步驟 5：每次只多 1 格，用來比較效能
    static std::size_t next(std::size_t cap) {
        (void)cap;
        TODO("PlusOneGrowth::next");
    }
};

template <typename T, typename Growth = DoubleGrowth>
class SimpleVector {
public:
    SimpleVector() noexcept = default;

    // 解構：先逐一解構元素，再釋放記憶體（release() 已經寫好）
    ~SimpleVector() { release(); }

    // ---------- 步驟 4：rule of five ----------

    // copy 建構：只配置 size 個位置，逐一複製建構
    SimpleVector(const SimpleVector& other) {
        data_ = allocate(other.size_);
        cap_ = other.size_;
        try {
            // 在原始記憶體上逐一 copy 建構；中途失敗會自動解構已建好的部分
            std::uninitialized_copy(other.data_, other.data_ + other.size_, data_);
        } catch (...) {
            if (data_) alloc_.deallocate(data_, cap_);
            data_ = nullptr;
            cap_ = 0;
            throw;
        }
        size_ = other.size_;
    }

    // copy 指派：copy-and-swap
    SimpleVector& operator=(const SimpleVector& other) {
        SimpleVector tmp(other);
        swap(tmp);
        return *this;
    }

    // move 建構：接管 other 的三個成員，other 變成空的；元素本身完全不動
    SimpleVector(SimpleVector&& other) noexcept
        : data_(std::exchange(other.data_, nullptr)),
          size_(std::exchange(other.size_, 0)),
          cap_(std::exchange(other.cap_, 0)) {}

    // move 指派
    SimpleVector& operator=(SimpleVector&& other) noexcept {
        SimpleVector tmp(std::move(other));  // 先把 other 搬進 tmp
        swap(tmp);                           // 再和 tmp 交換；tmp 帶走舊資料
        return *this;
    }

    void swap(SimpleVector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(cap_, other.cap_);
    }

    // ---------- 步驟 2：放入元素 ----------

    void push_back(const T& value) {
        emplace_back(value);  // 左值：之後會呼叫 copy 建構
    }

    void push_back(T&& value) {
        emplace_back(std::move(value));  // value 有名字，是左值；要用 std::move 轉回右值
    }

    // 用 args 直接在容器裡建構一個新元素
    template <typename... Args>
    T& emplace_back(Args&&... args) {
        if (size_ < cap_) {
            std::construct_at(data_ + size_, std::forward<Args>(args)...);
        } else {
            grow_and_emplace(std::forward<Args>(args)...);
        }
        return data_[size_++];
    }

    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }

    // 越界時拋出 std::out_of_range
    T& at(std::size_t i) {
        if (i >= size_) throw std::out_of_range("SimpleVector::at");
        return data_[i];
    }

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return cap_; }
    T* begin() noexcept { return data_; }
    T* end() noexcept { return data_ + size_; }

private:
    // 拿 n 個 T 大小的原始記憶體；只配置，不建構任何物件
    T* allocate(std::size_t n) { return n ? alloc_.allocate(n) : nullptr; }

    void release() noexcept {
        std::destroy(data_, data_ + size_);  // 逐一呼叫解構子
        if (data_) alloc_.deallocate(data_, cap_);
        data_ = nullptr;
        size_ = cap_ = 0;
    }

    // 容量已滿：配置更大的空間，把舊元素搬過去，再放入新元素
    template <typename... Args>
    void grow_and_emplace(Args&&... args) {
        const std::size_t new_cap = Growth::next(cap_);
        T* new_data = alloc_.allocate(new_cap);
        // 1. 先建構新元素：args 可能參考舊陣列裡的元素（例如 v.push_back(v[0])），此時舊陣列還在
        try {
            std::construct_at(new_data + size_, std::forward<Args>(args)...);
        } catch (...) {
            alloc_.deallocate(new_data, new_cap);
            throw;
        }

        // 2. 搬舊元素：move 建構子是 noexcept 才 move，否則 copy，維持強例外保證
        std::size_t built = 0;
        try {
            for (; built < size_; ++built) {
                std::construct_at(new_data + built, std::move_if_noexcept(data_[built]));
            }
        } catch (...) {
            std::destroy(new_data, new_data + built);
            std::destroy_at(new_data + size_);
            alloc_.deallocate(new_data, new_cap);
            throw;  // 舊陣列完好無損
        }

        // 3. 銷毀並釋放舊陣列
        std::destroy(data_, data_ + size_);
        if (data_) alloc_.deallocate(data_, cap_);
        data_ = new_data;
        cap_ = new_cap;
    }

    [[no_unique_address]] std::allocator<T> alloc_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t cap_ = 0;
};
