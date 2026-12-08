# 第 3 週・步驟 1：計數類別 Probe　提示

先看提示 1；還是卡住再看提示 2；最後才看 solutions/step1/ 裡的解答。

## 提示 1

每個建構子與解構子各把對應的 static 計數加 1。

## 提示 2

move 建構子寫成 Probe(Probe&& o) noexcept(NoexceptMove) : id(o.id) { ++moves; }。
