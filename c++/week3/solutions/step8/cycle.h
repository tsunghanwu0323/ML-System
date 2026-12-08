// 步驟 8：循環參考與 weak_ptr
#pragma once
#include <memory>

#include "todo.h"

struct Node {
    static inline int alive = 0;  // 目前還活著的 Node 數量
    Node() { ++alive; }
    ~Node() { --alive; }

    std::shared_ptr<Node> next;  // 強參考：會讓計數加 1
    std::weak_ptr<Node> prev;    // 弱參考：不會讓計數加 1
};

// 建立兩個節點 a、b，讓它們用 shared_ptr 互相指向（a->next = b，b->next = a）
// 函式結束後兩個節點都不會被釋放：回傳之後 Node::alive 仍是 2
inline void make_strong_cycle() {
    auto a = std::make_shared<Node>();
    auto b = std::make_shared<Node>();
    a->next = b;
    b->next = a;  // 形成循環：a、b 的計數都是 2，離開函式後各剩 1，永遠不會歸零
}

// 建立兩個節點 a、b：a->next = b 用強參考，b->prev = a 用弱參考
// 回傳 b 的弱參考；函式結束後兩個節點都會被釋放
inline std::weak_ptr<Node> make_weak_pair() {
    auto a = std::make_shared<Node>();
    auto b = std::make_shared<Node>();
    a->next = b;
    b->prev = a;  // 弱參考不增加 a 的計數，所以 a 離開作用域時計數歸零
    return b;
}
