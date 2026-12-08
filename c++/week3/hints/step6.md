# 第 3 週・步驟 6：MyUniquePtr　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step6/ 裡的解答。

## 提示 1

MyUniquePtr(const MyUniquePtr&) = delete; 和 copy 指派各寫一行。

## 提示 2

move 指派寫成 reset(std::exchange(o.ptr_, nullptr));：自我 move 時 o.ptr_ 先被清空，reset 不會誤刪。
