// 極簡測試框架：不需要安裝任何套件
// 用法：TEST(步驟, 名稱, "知識點") { CHECK(條件); }
#pragma once
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>
#include <vector>

#include <sys/wait.h>
#include <unistd.h>

#include "todo.h"

namespace mt {

struct Case {
    int step;
    const char* name;
    const char* kp;
    void (*fn)();
};

inline std::vector<Case>& cases() {
    static std::vector<Case> all;
    return all;
}

struct Reg {
    Reg(int step, const char* name, const char* kp, void (*fn)()) { cases().push_back({step, name, kp, fn}); }
};

struct Failure {
    std::string message;
};

inline std::string where(const char* file, int line) {
    std::string f = file;
    const auto slash = f.find_last_of('/');
    if (slash != std::string::npos) f = f.substr(slash + 1);
    return f + ":" + std::to_string(line);
}

inline int run_all(int argc, char** argv) {
    int only = 0;
    bool list_kp = false;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--kp") list_kp = true;
        else only = std::atoi(argv[i]);
    }
    if (list_kp) {
        for (const auto& c : cases()) std::printf("%d\t%s\t%s\n", c.step, c.name, c.kp);
        return 0;
    }
    int max_step = 0;
    for (const auto& c : cases()) max_step = c.step > max_step ? c.step : max_step;
    int total_pass = 0, total = 0;
    for (int s = 1; s <= max_step; ++s) {
        if (only && s != only) continue;
        int pass = 0, n = 0;
        for (const auto& c : cases()) {
            if (c.step != s) continue;
            ++n;
            std::fflush(stdout);
            // 每個測試在獨立的子行程執行：某個測試當掉（例如被 AddressSanitizer 攔下），不會影響其他測試
            const pid_t pid = fork();
            if (pid == 0) {
                std::string why;
                try {
                    c.fn();
                } catch (const Failure& f) {
                    why = f.message;
                } catch (const todo::NotImplemented& e) {
                    why = e.what();
                } catch (const std::exception& e) {
                    why = std::string("未預期的例外：") + e.what();
                } catch (...) {
                    why = "未預期的例外";
                }
                if (why.empty()) std::printf("  PASS  步驟 %d  %s\n", s, c.name);
                else std::printf("  FAIL  步驟 %d  %s\n        %s\n", s, c.name, why.c_str());
                std::fflush(stdout);
                _exit(why.empty() ? 0 : 3);  // 3：測試失敗（1 留給 sanitizer 的錯誤結束碼）
            }
            int status = 0;
            waitpid(pid, &status, 0);
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                ++pass;
            } else if (!WIFEXITED(status) || WEXITSTATUS(status) != 3) {
                std::printf("  FAIL  步驟 %d  %s\n        程式當掉了（上方 stderr 有 sanitizer 或系統的錯誤訊息）\n", s, c.name);
            }
        }
        if (n) std::printf("步驟 %d：%d / %d 通過%s\n\n", s, pass, n, pass == n ? "  ✔ 完成" : "");
        total_pass += pass;
        total += n;
    }
    if (only == 0) std::printf("全部：%d / %d 通過\n", total_pass, total);
    return total_pass == total ? 0 : 1;
}

}  // namespace mt

#define MT_CAT2(a, b) a##b
#define MT_CAT(a, b) MT_CAT2(a, b)

#define TEST(step, name, kp)                                       \
    static void name();                                            \
    static const mt::Reg MT_CAT(mt_reg_, name)(step, #name, kp, name); \
    static void name()

#define CHECK(expr)                                                                        \
    do {                                                                                   \
        if (!(expr)) throw mt::Failure{mt::where(__FILE__, __LINE__) + "  CHECK(" #expr ")"}; \
    } while (0)

#define CHECK_EQ(actual, expected)                                                           \
    do {                                                                                     \
        const auto& mt_a = (actual);                                                         \
        const auto& mt_e = (expected);                                                       \
        if (!(mt_a == mt_e))                                                                 \
            throw mt::Failure{mt::where(__FILE__, __LINE__) + "  CHECK_EQ(" #actual ", " #expected ")"}; \
    } while (0)

#define CHECK_NEAR(actual, expected, tol)                                                    \
    do {                                                                                     \
        const double mt_a = (actual), mt_e = (expected);                                     \
        if (!(mt_a - mt_e <= (tol) && mt_e - mt_a <= (tol)))                                 \
            throw mt::Failure{mt::where(__FILE__, __LINE__) + "  CHECK_NEAR(" #actual "): 實際 " + \
                              std::to_string(mt_a) + "，預期 " + std::to_string(mt_e)};          \
    } while (0)

// 預期拋出 Ex 型別的例外；還沒實作（TODO）時一律算失敗
#define CHECK_THROWS(Ex, expr)                                                                 \
    do {                                                                                       \
        bool mt_ok = false;                                                                    \
        try {                                                                                  \
            (void)(expr);                                                                      \
        } catch (const todo::NotImplemented&) {                                                \
            throw;                                                                             \
        } catch (const Ex&) {                                                                  \
            mt_ok = true;                                                                      \
        } catch (...) {                                                                        \
        }                                                                                      \
        if (!mt_ok) throw mt::Failure{mt::where(__FILE__, __LINE__) + "  預期拋出 " #Ex "：" #expr}; \
    } while (0)
