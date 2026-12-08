// 步驟 6、7：自己實作的 unique_ptr 與 shared_ptr
#pragma once
#include <atomic>
#include <utility>

#include "todo.h"

// ---------- 步驟 6：MyUniquePtr ----------

template <typename T>
class MyUniquePtr {
public:
    explicit MyUniquePtr(T* p = nullptr) noexcept : ptr_(p) {}

    // 解構時釋放物件
    ~MyUniquePtr() {
    }

    // 獨佔所有權：不能複製
    // TODO（步驟 6）：禁止複製（目前編譯器會自動產生 copy，兩個物件會 delete 同一個指標）

    // move：接管所有權，來源變成空的
    MyUniquePtr(MyUniquePtr&& o) noexcept : ptr_(nullptr) {
        (void)o;
    }

    // move 指派：自我 move 時不能把物件刪掉
    MyUniquePtr& operator=(MyUniquePtr&& o) noexcept {
        (void)o;
        return *this;
    }

    // 換成新的指標，並釋放舊的物件
    void reset(T* p = nullptr) noexcept {
        (void)p;
    }

    // 放棄所有權：回傳指標，自己變成空的，不釋放物件
    T* release() noexcept {
        return nullptr;
    }

    T& operator*() const { return *ptr_; }
    T* operator->() const noexcept { return ptr_; }
    T* get() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

private:
    T* ptr_;
};

// ---------- 步驟 7：MySharedPtr ----------

template <typename T>
class MySharedPtr {
    // 控制區塊：所有共享同一個物件的 MySharedPtr 指向同一個控制區塊
    struct ControlBlock {
        T* ptr;
        std::atomic<long> count{1};
    };

public:
    MySharedPtr() noexcept = default;

    explicit MySharedPtr(T* p) {
        (void)p;
        TODO("MySharedPtr(T*)");
    }

    // copy：共用同一個控制區塊，計數加 1
    MySharedPtr(const MySharedPtr& o) noexcept : cb_(o.cb_) {
    }

    // move：接管控制區塊，計數不變
    MySharedPtr(MySharedPtr&& o) noexcept : cb_(nullptr) {
        (void)o;
    }

    // 以值接收參數：呼叫端傳左值時 o 是複製來的，傳右值時 o 是 move 來的；再交換即可（copy-and-swap）
    MySharedPtr& operator=(MySharedPtr o) noexcept {
        (void)o;
        return *this;
    }

    ~MySharedPtr() { release(); }

    void reset() noexcept {
    }

    long use_count() const noexcept {
        return -1;
    }

    T& operator*() const { return *cb_->ptr; }
    T* operator->() const noexcept { return get(); }
    T* get() const noexcept { return cb_ ? cb_->ptr : nullptr; }
    explicit operator bool() const noexcept { return get() != nullptr; }

private:
    // 計數減 1；減到 0 的那一個負責刪除物件與控制區塊；最後把自己設成空的
    void release() noexcept {
    }

    ControlBlock* cb_ = nullptr;
};
