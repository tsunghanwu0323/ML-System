// 步驟 1：計數用的類別，記錄每一種建構與解構被呼叫幾次
#pragma once
#include "todo.h"

// NoexceptMove 決定 move 建構子是不是 noexcept
template <bool NoexceptMove>
struct Probe {
    // static inline：所有 Probe<同一個 NoexceptMove> 物件共用同一份計數
    static inline int defaults = 0;  // Probe()
    static inline int values = 0;    // Probe(int)
    static inline int copies = 0;    // copy 建構
    static inline int moves = 0;     // move 建構
    static inline int dtors = 0;     // 解構

    int id = 0;

    // 每一個都要把對應的計數加 1
    Probe() {
        ++defaults;
    }

    explicit Probe(int i) : id(i) {
        ++values;
    }

    Probe(const Probe& o) : id(o.id) {
        ++copies;
    }

    // noexcept(條件)：條件為 true 時才是 noexcept
    // TODO（步驟 1）：依照模板參數 NoexceptMove 決定是否 noexcept
    Probe(Probe&& o) noexcept(NoexceptMove) : id(o.id) {
        ++moves;
    }

    ~Probe() {
        ++dtors;
    }

    // 五個計數全部歸零
    static void reset() {
        defaults = 0;
        values = 0;
        copies = 0;
        moves = 0;
        dtors = 0;
    }

    // 建構的總次數
    static int constructed() { return defaults + values + copies + moves; }
};
