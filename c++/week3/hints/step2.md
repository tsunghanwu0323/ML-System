# 第 3 週・步驟 2：SimpleVector：放入元素　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step2/ 裡的解答。

## 提示 1

emplace_back：容量夠時 std::construct_at(data_ + size_, std::forward<Args>(args)...)；不夠時呼叫 grow_and_emplace。最後 return data_[size_++];。

## 提示 2

push_back(T&& value) 裡的 value 有名字，是左值，要寫 emplace_back(std::move(value)) 才會走 move。
