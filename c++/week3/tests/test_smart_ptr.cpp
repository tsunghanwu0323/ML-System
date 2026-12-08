// 步驟 6、7：smart pointer
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

#include "mini_test.h"
#include "smart_ptr.h"

namespace {
struct Tracked {
    static inline int alive = 0;
    int id;
    explicit Tracked(int i) : id(i) { ++alive; }
    ~Tracked() { --alive; }
};
}  // namespace

// ---------- 步驟 6：MyUniquePtr ----------

TEST(6, cannot_copy, "= delete：禁止複製，表達獨佔所有權") {
    CHECK(!std::is_copy_constructible_v<MyUniquePtr<int>>);
    CHECK(!std::is_copy_assignable_v<MyUniquePtr<int>>);
    CHECK(std::is_nothrow_move_constructible_v<MyUniquePtr<int>>);
}

TEST(6, destructor_frees, "RAII：離開作用域自動釋放") {
    Tracked::alive = 0;
    { MyUniquePtr<Tracked> p(new Tracked(1)); }
    CHECK_EQ(Tracked::alive, 0);
}

TEST(6, move_transfers_ownership, "move：所有權轉移，來源變成空的") {
    Tracked::alive = 0;
    MyUniquePtr<Tracked> a(new Tracked(1));
    MyUniquePtr<Tracked> b(std::move(a));
    CHECK(!a);
    CHECK(b);
    CHECK_EQ(b->id, 1);
    MyUniquePtr<Tracked> c(new Tracked(2));
    c = std::move(b);  // c 原本的物件要被釋放
    CHECK_EQ(Tracked::alive, 1);
    CHECK_EQ(c->id, 1);
}

TEST(6, self_move_keeps_object, "自我 move 不能刪掉自己的物件") {
    Tracked::alive = 0;
    MyUniquePtr<Tracked> a(new Tracked(3));
    MyUniquePtr<Tracked>& alias = a;
    a = std::move(alias);
    CHECK(a);
    CHECK_EQ(Tracked::alive, 1);
}

TEST(6, reset_and_release, "reset 釋放舊物件；release 交出所有權但不釋放") {
    Tracked::alive = 0;
    MyUniquePtr<Tracked> p(new Tracked(1));
    p.reset(new Tracked(2));
    CHECK_EQ(Tracked::alive, 1);
    CHECK_EQ(p->id, 2);
    Tracked* raw = p.release();
    CHECK(!p);
    CHECK_EQ(Tracked::alive, 1);  // release 不釋放
    delete raw;
    CHECK_EQ(Tracked::alive, 0);
}

// ---------- 步驟 7：MySharedPtr ----------

TEST(7, use_count_sequence, "控制區塊與參考計數") {
    Tracked::alive = 0;
    {
        MySharedPtr<Tracked> a(new Tracked(3));
        CHECK_EQ(a.use_count(), 1);
        MySharedPtr<Tracked> b = a, c = a, d = a;
        CHECK_EQ(a.use_count(), 4);
        {
            MySharedPtr<Tracked> e = a, f = a;
            CHECK_EQ(a.use_count(), 6);
        }
        CHECK_EQ(a.use_count(), 4);
        MySharedPtr<Tracked> g = std::move(d);  // move 不改變計數
        CHECK_EQ(a.use_count(), 4);
        CHECK(!d);
        MySharedPtr<Tracked>& alias = a;
        a = alias;  // 自我指派
        CHECK_EQ(a.use_count(), 4);
        b.reset();
        c.reset();
        CHECK_EQ(a.use_count(), 2);
        CHECK_EQ(Tracked::alive, 1);
    }
    CHECK_EQ(Tracked::alive, 0);  // 最後一個離開時才釋放，而且只釋放一次
}

TEST(7, assignment_releases_old, "指派時舊物件的計數要減 1") {
    Tracked::alive = 0;
    MySharedPtr<Tracked> a(new Tracked(1));
    MySharedPtr<Tracked> b(new Tracked(2));
    b = a;  // 2 號物件沒人用了，要被釋放
    CHECK_EQ(Tracked::alive, 1);
    CHECK_EQ(b->id, 1);
    CHECK_EQ(a.use_count(), 2);
}

TEST(7, atomic_count_across_threads, "std::atomic 計數：多執行緒同時複製與釋放") {
    Tracked::alive = 0;
    {
        MySharedPtr<Tracked> root(new Tracked(4));
        std::vector<std::thread> pool;
        for (int t = 0; t < 4; ++t) {
            pool.emplace_back([root] {  // 以值捕獲：每個執行緒各自持有一份
                for (int i = 0; i < 100000; ++i) {
                    MySharedPtr<Tracked> copy = root;
                    (void)copy;
                }
            });
        }
        for (auto& th : pool) th.join();
        CHECK_EQ(root.use_count(), 1);
    }
    CHECK_EQ(Tracked::alive, 0);
}
