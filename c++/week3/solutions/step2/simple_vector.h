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
        (void)other;
        TODO("SimpleVector copy 建構");
    }

    // copy 指派：copy-and-swap
    SimpleVector& operator=(const SimpleVector& other) {
        (void)other;
        TODO("SimpleVector copy 指派");
    }

    // move 建構：接管 other 的三個成員，other 變成空的；元素本身完全不動
    SimpleVector(SimpleVector&& other) noexcept
    {
        (void)other;
    }

    // move 指派
    SimpleVector& operator=(SimpleVector&& other) noexcept {
        (void)other;
        return *this;
    }

    void swap(SimpleVector& other) noexcept {
        (void)other;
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
        // 簡單版：先搬舊元素，再釋放舊空間，最後才建構新元素（步驟 3 會改掉這個順序）
        for (std::size_t i = 0; i < size_; ++i) {
            std::construct_at(new_data + i, std::move(data_[i]));
        }

        // 3. 銷毀並釋放舊陣列
        std::destroy(data_, data_ + size_);
        if (data_) alloc_.deallocate(data_, cap_);
        data_ = new_data;
        cap_ = new_cap;
        std::construct_at(data_ + size_, std::forward<Args>(args)...);
    }

    [[no_unique_address]] std::allocator<T> alloc_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t cap_ = 0;
};
