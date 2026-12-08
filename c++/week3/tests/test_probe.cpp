// 步驟 1：Probe
#include <type_traits>
#include <utility>

#include "mini_test.h"
#include "probe.h"

TEST(1, counts_each_kind, "static inline 成員：所有物件共用一份計數") {
    using P = Probe<true>;
    P::reset();
    {
        P a;
        P b(7);
        P c(b);
        P d(std::move(b));
        CHECK_EQ(c.id, 7);
        CHECK_EQ(d.id, 7);
    }
    CHECK_EQ(P::defaults, 1);
    CHECK_EQ(P::values, 1);
    CHECK_EQ(P::copies, 1);
    CHECK_EQ(P::moves, 1);
    CHECK_EQ(P::dtors, 4);
    CHECK_EQ(P::constructed(), P::dtors);
}

TEST(1, reset_clears_counters, "static 成員函式") {
    using P = Probe<false>;
    { P a(1); }
    P::reset();
    CHECK_EQ(P::values + P::dtors + P::copies + P::moves + P::defaults, 0);
}

TEST(1, conditional_noexcept, "noexcept(條件)：由模板參數決定") {
    CHECK(std::is_nothrow_move_constructible_v<Probe<true>>);
    CHECK(!std::is_nothrow_move_constructible_v<Probe<false>>);
}
