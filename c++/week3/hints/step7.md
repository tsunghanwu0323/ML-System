# 第 3 週・步驟 7：MySharedPtr　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step7/ 裡的解答。

## 提示 1

copy：cb_->count.fetch_add(1, std::memory_order_relaxed)。release：fetch_sub(1, std::memory_order_acq_rel) 回傳 1 時，代表自己是最後一個，負責 delete。

## 提示 2

operator=(MySharedPtr o)：參數以值接收，本體只要 std::swap(cb_, o.cb_);，o 離開時自然會釋放舊的。
