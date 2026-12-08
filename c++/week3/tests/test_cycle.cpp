// 步驟 8：循環參考
#include "cycle.h"
#include "mini_test.h"

TEST(8, strong_cycle_leaks, "循環參考：shared_ptr 互相指向時計數永遠不會歸零") {
    Node::alive = 0;
    make_strong_cycle();
    CHECK_EQ(Node::alive, 2);  // 兩個節點都洩漏了
}

TEST(8, weak_breaks_cycle, "weak_ptr：不增加計數；expired() 與 lock()") {
    Node::alive = 0;
    std::weak_ptr<Node> w = make_weak_pair();
    CHECK_EQ(Node::alive, 0);
    CHECK(w.expired());
    CHECK(w.lock() == nullptr);
}
