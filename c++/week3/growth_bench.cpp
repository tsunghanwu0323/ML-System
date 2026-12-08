// 步驟 5：比較兩種擴容策略的耗時
// 執行：./check.sh 5（會用 Release 建置後執行）
#include <chrono>
#include <cstdio>

#include "simple_vector.h"

template <typename Growth>
double push_n_ms(std::size_t n) {
    const auto t0 = std::chrono::steady_clock::now();  // steady_clock：不受系統校時影響
    SimpleVector<int, Growth> v;
    for (std::size_t i = 0; i < n; ++i) v.push_back(static_cast<int>(i));
    const auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

int main() {
    std::printf("%10s %16s %16s\n", "元素數", "每次加 1 (ms)", "容量翻倍 (ms)");
    for (std::size_t n : {10'000u, 20'000u, 40'000u, 80'000u}) {
        std::printf("%10zu %16.2f %16.3f\n", n, push_n_ms<PlusOneGrowth>(n), push_n_ms<DoubleGrowth>(n));
    }
    std::printf("%10u %16s %16.3f\n", 1'000'000u, "（太慢，不量）", push_n_ms<DoubleGrowth>(1'000'000));
}
