// 還沒實作的地方會呼叫 TODO("說明")，執行到時拋出例外，測試會顯示 FAIL
#pragma once
#include <exception>
#include <string>

namespace todo {

class NotImplemented : public std::exception {
public:
    explicit NotImplemented(std::string what) : what_("TODO 還沒實作：" + std::move(what)) {}
    const char* what() const noexcept override { return what_.c_str(); }

private:
    std::string what_;
};

}  // namespace todo

#define TODO(what) throw todo::NotImplemented(what)
