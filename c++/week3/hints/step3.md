# 第 3 週・步驟 3：擴容的正確順序與例外安全　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step3/ 裡的解答。

## 提示 1

self_push_back_during_growth 失敗或當掉，代表新元素是在舊陣列被釋放（或被 move 走）之後才建構的。

## 提示 2

搬舊元素時用一個 built 變數記錄已經建好幾個；catch 裡 std::destroy(new_data, new_data + built)、再 destroy_at 新元素、deallocate，最後 throw;。
