# C++ 第 3 週：容器實作與 smart pointer

自己實作 vector、unique_ptr、shared_ptr，弄懂標準函式庫在記憶體、例外與所有權上替你處理了什麼。

對應教材：《A Tour of C++》第 6、7、12、15 章

## 怎麼用

1. 一次只做一步，照順序做。每一步要改的檔案都標了 `TODO`。
2. 改完執行驗收腳本：

   ```bash
   ./check.sh 1      # 只驗收步驟 1
   ./check.sh        # 驗收全部步驟
   ```

   這一步的測試全部 PASS、最後一行出現「✔ 驗收通過」，就算完成。建置有警告也算沒通過。
3. 卡住時依序看 `hints/stepN.md` 的提示 1、提示 2，最後才看 `solutions/stepN/`。解答只包含這一步改到的檔案。
4. 每一步做完，回答下面的「說明題」：寫在 README 或直接貼給 Claude 批改。能說清楚原因，這一步才算真的學會。

## 步驟總覽

| 步驟 | 主題 | 要改的檔案 | 測試數 |
| --- | --- | --- | --- |
| 1 | 計數類別 Probe | probe.h | 3 |
| 2 | SimpleVector：放入元素 | simple_vector.h | 6 |
| 3 | 擴容的正確順序與例外安全 | simple_vector.h | 4 |
| 4 | SimpleVector 的 rule of five | simple_vector.h | 4 |
| 5 | 擴容策略與效能 | simple_vector.h | 1 |
| 6 | MyUniquePtr | smart_ptr.h | 5 |
| 7 | MySharedPtr | smart_ptr.h | 3 |
| 8 | 循環參考與 weak_ptr | cycle.h | 2 |

## 步驟 1：計數類別 Probe

**要學的**

- static inline 成員
- noexcept(條件)
- 建構與解構的次數

**要做的**

- 完成 Probe 的五個建構／解構計數、reset，以及依模板參數決定是否 noexcept 的 move 建構子。

**驗收**

`./check.sh 1`，以下測試全部 PASS：

- `counts_each_kind`：static inline 成員：所有物件共用一份計數
- `reset_clears_counters`：static 成員函式
- `conditional_noexcept`：noexcept(條件)：由模板參數決定

**說明題**

- 為什麼計數要用 static？每個 Probe<true> 物件看到的是同一份還是各自一份？Probe<true> 和 Probe<false> 呢？

## 步驟 2：SimpleVector：放入元素

**要學的**

- 配置與建構分開
- std::allocator
- std::construct_at 與 std::destroy
- 可變參數模板
- std::forward 完美轉發
- emplace_back
- 攤還 O(1) 的翻倍擴容

**要做的**

- 完成兩個 push_back、emplace_back、at，以及 grow_and_emplace 的簡單版。
- 簡單版的順序：配置新空間 → 把舊元素 std::move 過去 → 銷毀並釋放舊空間 → 建構新元素。步驟 3 會改掉這個順序。

**驗收**

`./check.sh 2`，以下測試全部 PASS：

- `push_back_values`：push_back 左值與右值兩個多載
- `capacity_doubles`：容量翻倍：0 → 1 → 2 → 4 → 8
- `no_default_construction`：配置與建構分開：原始記憶體不會預先建構物件
- `emplace_constructs_in_place`：可變參數模板與 std::forward：就地建構
- `lvalue_copies_rvalue_moves`：std::forward 保留左值／右值
- `at_checks_bounds`：at() 檢查範圍；begin()／end() 讓 range-for 可用

**說明題**

- 為什麼不能用 new T[cap] 配置？不能直接寫 data_[size_] = value 的原因是什麼？
- std::forward<Args>(args)... 和 std::move 有什麼不同？

## 步驟 3：擴容的正確順序與例外安全

**要學的**

- std::move_if_noexcept
- 強例外保證
- 先建構新元素，v.push_back(v[0]) 才安全

**要做的**

- 把 grow_and_emplace 改成：先在新空間建構新元素 → 用 std::move_if_noexcept 搬舊元素 → 銷毀並釋放舊空間。
- 任何一步拋出例外時，要清掉新空間裡已經建好的東西，舊陣列保持不變，再把例外往外拋。

**驗收**

`./check.sh 3`，以下測試全部 PASS：

- `throwing_move_falls_back_to_copy`：std::move_if_noexcept：move 不是 noexcept 時改用 copy
- `noexcept_move_is_used`：noexcept 的 move 才會在擴容時被使用
- `self_push_back_during_growth`：擴容時先建構新元素，v.push_back(v[0]) 才安全
- `strong_guarantee_on_growth`：強例外保證：擴容失敗時原本的內容不變

**說明題**

- throwing_move_falls_back_to_copy 為什麼預期 copies 是 15？這 15 是怎麼算出來的？
- 什麼是強例外保證？strong_guarantee_on_growth 是怎麼測它的？

## 步驟 4：SimpleVector 的 rule of five

**要學的**

- copy 建構只建構 size 個
- copy-and-swap
- move 只交換指標
- std::uninitialized_copy

**要做的**

- 完成 copy 建構、copy 指派、move 建構、move 指派、swap。

**驗收**

`./check.sh 4`，以下測試全部 PASS：

- `copy_is_independent`：copy 建構：只複製 size 個元素
- `move_steals_buffer`：move 建構：只交換指標，元素一個都不搬
- `copy_assignment_and_self_assignment`：copy-and-swap 處理覆蓋與自我指派
- `move_assignment`：move 指派：舊資料被釋放，來源變成空的

**說明題**

- move 一個有 100 萬個元素的 SimpleVector，要搬幾個元素？為什麼可以是 noexcept？

## 步驟 5：擴容策略與效能

**要學的**

- 策略模板參數（policy）
- O(n²) 與攤還 O(1)
- std::chrono::steady_clock

**要做的**

- 完成 PlusOneGrowth::next。
- 執行 ./check.sh 5，記下 growth_bench 印出的表格，寫進 README：元素數翻倍時，兩種策略的耗時各變成幾倍？

**驗收**

`./check.sh 5`，以下測試全部 PASS：

- `plus_one_growth`：策略模板參數：用型別決定行為

**說明題**

- 每次加 1 的版本，元素數翻倍時耗時為什麼約變成 4 倍？翻倍版的總搬動次數為什麼小於 2n？
- 容量從 1 開始每次翻倍，要放下 1,000,000 個元素需要擴容幾次？

## 步驟 6：MyUniquePtr

**要學的**

- = delete 禁止複製
- 所有權轉移
- 自我 move
- reset 與 release

**要做的**

- 完成 MyUniquePtr：禁止複製、move、reset、release、解構時釋放。

**驗收**

`./check.sh 6`，以下測試全部 PASS：

- `cannot_copy`：= delete：禁止複製，表達獨佔所有權
- `destructor_frees`：RAII：離開作用域自動釋放
- `move_transfers_ownership`：move：所有權轉移，來源變成空的
- `self_move_keeps_object`：自我 move 不能刪掉自己的物件
- `reset_and_release`：reset 釋放舊物件；release 交出所有權但不釋放

**說明題**

- 沒有 = delete 的話，auto b = a; 之後會發生什麼事？
- 為什麼建議用 std::make_unique，而不是 std::unique_ptr<T>(new T)？
- 使用預設 deleter 的 std::unique_ptr 佔多少記憶體？為什麼說它是零成本抽象？

## 步驟 7：MySharedPtr

**要學的**

- 控制區塊
- std::atomic 參考計數
- memory_order_relaxed 與 acq_rel
- 以值接收參數的指派運算子

**要做的**

- 完成 MySharedPtr。./check.sh 7 會另外用 ThreadSanitizer 跑一次多執行緒測試。

**驗收**

`./check.sh 7`，以下測試全部 PASS：

- `use_count_sequence`：控制區塊與參考計數
- `assignment_releases_old`：指派時舊物件的計數要減 1
- `atomic_count_across_threads`：std::atomic 計數：多執行緒同時複製與釋放

**說明題**

- 計數加 1 為什麼用 relaxed 就夠？減 1 為什麼要 acq_rel？
- std::make_shared 和 shared_ptr<T>(new T) 差在哪裡？

## 步驟 8：循環參考與 weak_ptr

**要學的**

- 循環參考造成洩漏
- weak_ptr 不增加計數
- expired() 與 lock()

**要做的**

- 完成 make_strong_cycle 與 make_weak_pair。
- （macOS 選做）想親眼看到洩漏報告：寫一個 main 呼叫 make_strong_cycle()，不開 sanitizer 建置後執行 leaks --atExit -- ./你的程式。

**驗收**

`./check.sh 8`，以下測試全部 PASS：

- `strong_cycle_leaks`：循環參考：shared_ptr 互相指向時計數永遠不會歸零
- `weak_breaks_cycle`：weak_ptr：不增加計數；expired() 與 lock()

**說明題**

- 為什麼互相指向的兩個 shared_ptr 永遠不會被釋放？weak_ptr 怎麼解決？用之前為什麼要 lock()？
