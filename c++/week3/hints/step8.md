# 第 3 週・步驟 8：循環參考與 weak_ptr　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step8/ 裡的解答。

## 提示 1

用 std::make_shared<Node>() 建立節點；strong 版 a->next = b; b->next = a;。

## 提示 2

weak 版 a->next = b; b->prev = a;，最後 return b;（shared_ptr 會自動轉成 weak_ptr）。
