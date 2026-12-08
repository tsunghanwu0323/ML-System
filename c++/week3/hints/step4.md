# 第 3 週・步驟 4：SimpleVector 的 rule of five　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step4/ 裡的解答。

## 提示 1

copy 建構：allocate(other.size_)，再用 std::uninitialized_copy 在原始記憶體上逐一 copy 建構。

## 提示 2

move 建構三個成員都用 std::exchange 接管；兩個指派都用 tmp 加 swap。
