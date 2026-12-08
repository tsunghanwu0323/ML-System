// 步驟 2～5：SimpleVector
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "mini_test.h"
#include "probe.h"
#include "simple_vector.h"

using P = Probe<true>;    // move 是 noexcept
using PT = Probe<false>;  // move 可能拋例外

// ---------- 步驟 2：配置與建構分開、emplace_back、完美轉發 ----------

TEST(2, push_back_values, "push_back 左值與右值兩個多載") {
    SimpleVector<std::string> v;
    std::string s = "hello";
    v.push_back(s);             // 複製
    v.push_back(std::string("world"));  // 搬移
    CHECK_EQ(v.size(), std::size_t{2});
    CHECK_EQ(v[0], "hello");
    CHECK_EQ(v[1], "world");
    CHECK_EQ(s, "hello");  // 左值版本不會動到 s
}

TEST(2, capacity_doubles, "容量翻倍：0 → 1 → 2 → 4 → 8") {
    SimpleVector<int> v;
    std::vector<std::size_t> caps;
    for (int i = 0; i < 5; ++i) {
        v.push_back(i);
        caps.push_back(v.capacity());
    }
    CHECK((caps == std::vector<std::size_t>{1, 2, 4, 4, 8}));
}

TEST(2, no_default_construction, "配置與建構分開：原始記憶體不會預先建構物件") {
    P::reset();
    {
        SimpleVector<P> v;
        for (int i = 0; i < 10; ++i) v.push_back(P(i));
        CHECK_EQ(v.size(), std::size_t{10});
        CHECK_EQ(v.capacity(), std::size_t{16});
        CHECK_EQ(v[9].id, 9);
        CHECK_EQ(P::defaults, 0);  // 容量 16，但只建構了真正放進去的元素
    }
    CHECK_EQ(P::constructed(), P::dtors);  // 每個建構過的物件都被解構了，不多也不少
}

TEST(2, emplace_constructs_in_place, "可變參數模板與 std::forward：就地建構") {
    P::reset();
    SimpleVector<P> v;
    v.emplace_back(42);  // 直接用 42 呼叫 P(int)，不產生暫時物件
    CHECK_EQ(v[0].id, 42);
    CHECK_EQ(P::values, 1);
    CHECK_EQ(P::moves, 0);
    CHECK_EQ(P::copies, 0);
}

TEST(2, lvalue_copies_rvalue_moves, "std::forward 保留左值／右值") {
    P::reset();
    SimpleVector<P> v;
    v.emplace_back(1);  // 先放一個，容量 1
    v.emplace_back(2);  // 擴容到 2
    P::reset();
    P x(5);
    v.emplace_back(x);             // 左值 → copy 建構（容量 2 已滿，會擴容）
    CHECK_EQ(P::copies, 1);
    v.emplace_back(std::move(x));  // 右值 → move 建構
    CHECK_EQ(P::copies, 1);
    CHECK(P::moves >= 1);
}

TEST(2, at_checks_bounds, "at() 檢查範圍；begin()／end() 讓 range-for 可用") {
    SimpleVector<int> v;
    for (int i = 1; i <= 4; ++i) v.push_back(i);
    int sum = 0;
    for (int x : v) sum += x;
    CHECK_EQ(sum, 10);
    CHECK_EQ(v.at(3), 4);
    CHECK_THROWS(std::out_of_range, v.at(4));
}

// ---------- 步驟 3：擴容的正確順序與例外安全 ----------

TEST(3, throwing_move_falls_back_to_copy, "std::move_if_noexcept：move 不是 noexcept 時改用 copy") {
    PT::reset();
    SimpleVector<PT> v;
    for (int i = 0; i < 10; ++i) v.push_back(PT(i));
    CHECK_EQ(PT::copies, 15);  // 擴容搬動 1 + 2 + 4 + 8 = 15 次，全部是 copy
    CHECK_EQ(PT::moves, 10);   // 只有放入暫時物件時用 move
}

TEST(3, noexcept_move_is_used, "noexcept 的 move 才會在擴容時被使用") {
    P::reset();
    SimpleVector<P> v;
    for (int i = 0; i < 10; ++i) v.push_back(P(i));
    CHECK_EQ(P::copies, 0);
    CHECK_EQ(P::moves, 25);  // 放入 10 次 + 擴容搬動 15 次
}

TEST(3, self_push_back_during_growth, "擴容時先建構新元素，v.push_back(v[0]) 才安全") {
    SimpleVector<std::string> v;
    v.push_back(std::string(40, 'a'));  // 40 個字元：字串配置在 heap 上，錯的寫法會被 AddressSanitizer 抓到
    CHECK_EQ(v.size(), v.capacity());   // 已滿，下一次 push_back 會擴容
    v.push_back(v[0]);
    CHECK_EQ(v.size(), std::size_t{2});
    CHECK_EQ(v[1], std::string(40, 'a'));
    CHECK_EQ(v[0], v[1]);
}

namespace {
// copy 第 n 次時拋出例外的型別
struct Bomb {
    static inline int countdown = 1000;
    int id;
    explicit Bomb(int i) : id(i) {}
    Bomb(const Bomb& o) : id(o.id) {
        if (--countdown == 0) throw std::runtime_error("boom");
    }
    Bomb(Bomb&& o) : id(o.id) {  // 故意不是 noexcept：擴容時會改用 copy
        if (--countdown == 0) throw std::runtime_error("boom");
    }
};
}  // namespace

TEST(3, strong_guarantee_on_growth, "強例外保證：擴容失敗時原本的內容不變") {
    SimpleVector<Bomb> v;
    for (int i = 0; i < 4; ++i) v.push_back(Bomb(i));  // 容量 4，已滿
    Bomb::countdown = 3;  // 下一次 push_back：放入元素 1 次、搬第 1 個舊元素 1 次、搬第 2 個時拋出
    bool threw = false;
    try {
        v.push_back(Bomb(99));
    } catch (const std::runtime_error&) {
        threw = true;
    }
    Bomb::countdown = 1000;
    CHECK(threw);
    CHECK_EQ(v.size(), std::size_t{4});
    CHECK_EQ(v.capacity(), std::size_t{4});
    for (int i = 0; i < 4; ++i) CHECK_EQ(v[static_cast<std::size_t>(i)].id, i);
}

// ---------- 步驟 4：rule of five ----------

TEST(4, copy_is_independent, "copy 建構：只複製 size 個元素") {
    P::reset();
    SimpleVector<P> a;
    for (int i = 0; i < 3; ++i) a.emplace_back(i);  // 容量 4
    P::reset();
    SimpleVector<P> b(a);
    CHECK_EQ(P::copies, 3);
    CHECK_EQ(b.size(), std::size_t{3});
    CHECK_EQ(b.capacity(), std::size_t{3});
    b[0].id = 100;
    CHECK_EQ(a[0].id, 0);
}

TEST(4, move_steals_buffer, "move 建構：只交換指標，元素一個都不搬") {
    SimpleVector<P> a;
    for (int i = 0; i < 3; ++i) a.emplace_back(i);
    P::reset();
    SimpleVector<P> b(std::move(a));
    CHECK_EQ(P::moves + P::copies, 0);
    CHECK_EQ(b.size(), std::size_t{3});
    CHECK_EQ(a.size(), std::size_t{0});
    CHECK_EQ(a.capacity(), std::size_t{0});
}

TEST(4, copy_assignment_and_self_assignment, "copy-and-swap 處理覆蓋與自我指派") {
    SimpleVector<std::string> a, b;
    a.push_back("x");
    b.push_back("1");
    b.push_back("2");
    b = a;
    CHECK_EQ(b.size(), std::size_t{1});
    CHECK_EQ(b[0], "x");
    SimpleVector<std::string>& alias = b;
    b = alias;
    CHECK_EQ(b[0], "x");
}

TEST(4, move_assignment, "move 指派：舊資料被釋放，來源變成空的") {
    SimpleVector<std::string> a, b;
    a.push_back("new");
    b.push_back("old");
    b = std::move(a);
    CHECK_EQ(b.size(), std::size_t{1});
    CHECK_EQ(b[0], "new");
    CHECK_EQ(a.size(), std::size_t{0});
    CHECK(std::is_nothrow_move_assignable_v<SimpleVector<std::string>>);
}

// ---------- 步驟 5：擴容策略 ----------

TEST(5, plus_one_growth, "策略模板參數：用型別決定行為") {
    SimpleVector<int, PlusOneGrowth> v;
    for (int i = 0; i < 5; ++i) {
        v.push_back(i);
        CHECK_EQ(v.capacity(), static_cast<std::size_t>(i + 1));
    }
}
