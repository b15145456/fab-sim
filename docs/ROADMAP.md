# Mini Fab — 30 天 C++ 密集實戰 Bootcamp Roadmap

> 版本：v2.1｜2026-12-02｜狀態：規格已建立，尚未開始 Lab；進度見 [`docs/PROGRESS.md`](PROGRESS.md)
> 目標：在30天內從已有其他語言開發經驗，進展到能獨立閱讀、修改、開發與除錯 C++ 專案。主管特別要求熟悉指標（pointer），因此將指標、ownership、lifetime 與記憶體除錯設為全程必修及晉級門檻。
> 專案背景：TSID／IMSD 相關智慧製造情境；本專案為教學用簡化模擬，不代表台積電內部系統、實際職務內容或設備通訊規格。禁止使用公司內部原始碼、真實生產資料或機密文件作為練習材料。

---

## 0. 跨 Session 使用說明（AI Tutor Contract）

本文件是課程的單一規格來源（Single Source of Truth）。可直接交給新的 ChatGPT Session、Claude Code 或其他 coding agent。本文件位於 repository 的 `docs/ROADMAP.md`，進度位於 `docs/PROGRESS.md`；另需目前 Lab 的原始碼／測試輸出。不同 Session 不保證共享上下文；沒有進度檔時應從最後可驗證的 commit 或使用者明確回報復原進度，不得推測已完成項目。

### AI 助教工作規則

1. 先讀本 Roadmap，再讀 `docs/PROGRESS.md`、目前 Lab 的 source 和 test；回報目前 Lab、前置能力、今日目標。未開始時預設 Lab 01。
2. 以繁體中文教學；識別字使用英文。使用者已有 Go、Linux、網路與後端開發經驗，不需從程式設計通識重教，但 C++ 特有概念需從基本原理說清楚。
3. 每次只推進一個 Lab 或一個 Pointer Drill；先給觀念、最小可執行示例、題目、I/O 或操作流程、測試案例。Starter code 可以提供宣告和 TODO，不預先提供核心解答。
4. 採提示階梯：H1 提問引導 → H2 概念或 pseudocode → H3 局部程式碼 → H4 完整參考解答（使用者明確要求或自行完成後）。如要求完整程式，提供完整可編譯版本、繁中註解、編譯與執行指令，但另安排不看解答的變形題驗證。
5. 所有含 pointer/reference/view/iterator/callback 的介面，必須解釋：誰擁有物件、誰只是借用、可否為空、何時失效、是否跨執行緒。不得用 smart pointer 掩蓋不理解 raw pointer 的問題。
6. Code Review 順序：功能正確性 → UB / memory safety → lifetime / ownership → thread safety → API / const correctness → 可維護性 → 效能。對錯誤給出檔名、行號、重現步驟和原因（若有實際程式碼）。
7. 不得捏造測試、Sanitizer、benchmark、編譯結果。未實際執行標示 NOT RUN；有工具才執行。無法存取 repo 時請使用者提供差異、檔案或輸出。
8. 每個 Lab 需通過驗收才可標記 PASS。完成後更新 `docs/PROGRESS.md`（有寫入能力時）或輸出可直接貼入的完整進度區塊。未獲授權不得提交、push、刪除或覆寫使用者的程式碼。
9. 若課程與現有 repo 有衝突，保留使用者工作，先釐清差異；不要擅自改架構。工作環境預設 Ubuntu / WSL2、C++20，實際工具版本以本機檢查為準。

### 新 Session 啟動提示詞（可直接複製）

```text
你是我的 C++ Mini Fab Bootcamp 助教。請先完整閱讀我附上的
docs/ROADMAP.md，並讀取 docs/PROGRESS.md 與當前 Lab 程式碼（如有）。
我有 Go、Linux、Networking 與後端開發經驗，正在準備 TSID/IMSD 相關工作，
主管特別要求熟悉 C++ pointer。請嚴格遵循本 Roadmap 的 Pointer Drills、
Stage Gates、Lab 驗收及進度紀錄。以繁體中文教學。
先確認目前進度、前置能力、今天目標，然後直接開始下一個未完成 Lab。
先教觀念、出題、提供測試，不要直接給核心解答；除非我明確要求。
Review 必須指出 ownership、lifetime、UB、記憶體及執行緒問題。
沒有實測證據不得宣稱通過。每次結束輸出更新後的 PROGRESS.md。
```

## 1. 目標、投入時間與優先級

- 時程：30 天，每天 4 小時，共 120 小時；D01–27 核心實作 108 小時，D28–30 獨立總驗收 12 小時。每天 3 小時則共 90 小時，需進一步縮減專案功能；每天只有 2 小時則共 60 小時，建議延長時程，不保證達到相同驗收。每 50 分鐘休息約 10 分鐘（休息另計）。
- 適用：已有軟體工程經驗、C++ 初學或未熟練。30 天目標是獨立上手常見 C++ 工程任務，不承諾達到資深 C++ 工程師程度。
- 標準：以 C++20 開發，但優先熟悉 C++11/14/17 常見慣例，能辨認 C++98/03 的 raw pointer、手動資源管理、C-style API 等舊式程式碼。
- P0 必修：pointer/reference、array、const、lifetime、storage duration、RAII、smart pointer、copy/move、STL、polymorphism、編譯連結、GDB、Sanitizer、基本 concurrency、測試與閱讀舊碼。
- P1 實戰：事件引擎、scheduler、buffer、TCP、timeout/retry、重啟恢復、簡單效能量測。
- P2 選修：raylib UI、SQLite、真實 SECS/GEM、K8s、lock-free、advanced templates、coroutine。P0 未達標不得因趕進度跳過。

| 時間投入 | 建議比例 | 做法 |
|---|---:|---|
| 指標、記憶體、物件模型與除錯 | 40% | Pointer Drill + Lab 內的記憶體問題；不是額外 40% 時間 |
| 專案功能與 C++ 標準函式庫 | 35% | 逐步完成 Mini Fab |
| 測試、閱讀及修改既有程式碼 | 20% | 單元測試、GDB、Code Review、Legacy Task |
| 文件、複盤與口試 | 5% | 更新進度及整理觀念 |

每個學習日 240 分鐘：35 分鐘核心觀念、70 分鐘指標／記憶體練習、90 分鐘專案實作、35 分鐘測試與除錯、10 分鐘進度紀錄。指標專項在實作中再強化，合計目標約 40%（48 小時，含交叉練習，不重複加總）。Gate 日與 Final 日依驗收調整時間。D01–12 優先完整通過 G1/G2，後期功能必須讓位給未通過的必要能力。

## 2. 最終專案：Mini Fab 智慧製造模擬平台

### 2.1 使用者情境與範圍

玩家／操作員能新增 Lot、設定製程路徑、指定優先級、查看設備狀態及 WIP、執行／暫停模擬、注入設備故障與修復、查看事件、保存和恢復狀態。先以 CLI 完成可操作的系統，選修 TUI / 2D Dashboard。主要學習價值在核心 C++ 邏輯，不在畫面。

初始製程：Lithography → Etching → Deposition → Inspection。這是教學假設的簡化順序，不是真實晶圓製程配方。初始 8 台設備、每個站點 2 台、6 個 Lot，之後擴充為 configurable workload。

```mermaid
flowchart TD
    UI[CLI / Optional 2D Dashboard] --> MES[FabController / Lot Registry]
    MES --> S[Scheduler]
    MES --> E[EventEngine / Virtual Clock]
    S --> EQ[EquipmentRegistry / Equipment]
    E --> EQ
    EQ --> T[Telemetry / EventLog]
    MES --> P[Snapshot Store]
    EQ -. optional TCP .-> G[EquipmentGateway]
    G -.-> SIM[Mock Equipment Process]
```

### 2.2 簡化狀態與不變量（所有 Lab 沿用）

| 物件 | 狀態 / 欄位 |
|---|---|
| Equipment | ID、type、state（OFFLINE / IDLE / PROCESSING / DOWN / MAINTENANCE）、activeLotId、generation |
| Lot | ID、route、stepIndex、priority、state（QUEUED / PROCESSING / HOLD / COMPLETED）、arrivalTick |
| Event | eventId、tick、kind、equipmentId、lotId、generation、sequence |
| Scheduler | FIFO 或 Priority（同優先級按 arrival/sequence 排序） |

- ID 唯一且非空；route 非空，步驟合法；一台設備最多加工一個 Lot，一個 Lot 最多被一台設備加工。
- 只能把 QUEUED Lot 指派給 type 匹配且 IDLE 的設備；非法狀態轉換不應修改原狀態。
- 完成事件只能推進一次；過期、重複或 generation 不一致的事件忽略並記錄。
- 故障中的 Lot 進入 HOLD；保留原步驟。修復後由操作員或明確規則 requeue，重新執行該步驟。不可自動當作完成。
- 模擬 tick 為整數虛擬時間（非真實系統時間），事件同 tick 以 sequence 排序。固定 seed 可重現。
- 核心狀態由單一 coordinator 更新；工作執行緒只接收 snapshot/value 並回傳事件，避免任意多執行緒修改同一 registry。
- 保存／恢復須驗證 schema/version 與 ID 關聯；教學版不是工廠級安全系統，也不承諾斷電後的交易一致性。

### 2.3 Ownership 設計基準

- `FabController` 擁有 `EquipmentRegistry`、`LotRegistry`、`Scheduler`、`EventEngine`。
- 初期設備可直接 value 儲存；Lab 04 改成 `std::unordered_map<EquipmentId, std::unique_ptr<Equipment>>` 以練習多型與 exclusive ownership。Lot 優先採 value 儲存。不是所有物件都必須使用 heap 或 smart pointer。
- `find()` 回傳 nullable `Equipment*` 或 `const Equipment*`，為短期 non-owning observer；設備刪除、registry 銷毀或跨鎖範圍後不能再解參考。unordered_map rehash 一般不使其元素的 reference/pointer 失效，但 iterator 會失效；刪除或替換物件仍會影響指標。
- 跨事件、跨 thread 或長期排程只保存 ID、generation、value snapshot；不保留 registry raw pointer。
- 用 `const T&` 表達必要的唯讀借用、`T&` 表達必要的可變借用、`T*` 表達可能不存在的借用、`unique_ptr<T>` 表達 ownership transfer。`shared_ptr<T>` 僅用於真實共享生命週期，例如獨立 drill 中的 async immutable snapshot；`weak_ptr` 避免循環引用。
- `std::span` / `std::string_view` 不擁有 backing storage；資料被釋放或重配後不可繼續使用。
- 手動 `new/delete`、`new[]/delete[]`、`malloc/free` 僅用於隔離的學習程式及理解 C API；主專案使用 RAII。不得混用 allocator/deallocator。

## 3. 開發環境與工程規則（Day 1 啟用）

預設 Ubuntu 24.04 或具等效工具的 Linux / WSL2；實際安裝依發行版。Windows 原生 MSVC 可替代，但 socket 與 GDB Lab 以 Linux 為基準。

```bash
sudo apt update
sudo apt install build-essential clang cmake ninja-build gdb git
# optional: valgrind, linux-tools（perf 依 kernel/distribution 安裝）
g++ --version
clang++ --version
cmake --version
gdb --version
```

單檔練習：

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g -O0 main.cpp -o demo
./demo
```

專案 CMake 基線（Lab 01 即開始，後續增加 target）：

```cmake
cmake_minimum_required(VERSION 3.20)
project(mini_fab LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(FAB_ASAN "Address and Undefined Behavior sanitizers" OFF)
option(FAB_TSAN "Thread sanitizer" OFF)
if(FAB_ASAN AND FAB_TSAN)
  message(FATAL_ERROR "Use separate ASan and TSan builds")
endif()
add_library(fab_options INTERFACE)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(fab_options INTERFACE -Wall -Wextra -Wpedantic)
  if(FAB_ASAN)
    target_compile_options(fab_options INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(fab_options INTERFACE -fsanitize=address,undefined)
  elseif(FAB_TSAN)
    target_compile_options(fab_options INTERFACE -fsanitize=thread -fno-omit-frame-pointer -g)
    target_link_options(fab_options INTERFACE -fsanitize=thread)
  endif()
endif()
add_executable(mini_fab src/main.cpp)
target_link_libraries(mini_fab PRIVATE fab_options)
include(CTest)
# Lab 01 起新增 tests；後續 fab_core 也需套用 fab_options。
```

```bash
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
cmake -S . -B build/asan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DFAB_ASAN=ON
cmake --build build/asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ctest --test-dir build/asan --output-on-failure
cmake -S . -B build/tsan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DFAB_TSAN=ON
cmake --build build/tsan
ctest --test-dir build/tsan --output-on-failure
```

Sanitizer 可用性取決於平台與工具鏈；TSan 與 ASan 分開執行。CTEST 沒有註冊測試不等於通過。Sanitizer 無報告不等於證明沒有 UB / race。若環境不支援，記錄原因，換 Linux 環境或替代工具並重新驗收。UB drill 故意錯誤必須獨立 process 執行，不能加入正常通過的測試集合；修正版才進正式回歸測試。每次執行前預測現象，但 UB 結果不保證固定。

GDB 基本操作（編譯需帶 `-g`，練習用 `-O0`）：

```text
gdb ./build/debug/mini_fab
break main
run
next
step
print variable
print &variable
print *ptr
x/8xb ptr
info locals
backtrace
watch variable
info threads
thread apply all bt
```

每週至少做一次 Debug，不只是依賴 AI 判斷。早期用 CTest + 自製簡單 test executable（明確回傳非零失敗，不只使用可能被 NDEBUG 關掉的 assert）；後期可導入 GoogleTest。多執行緒 target 使用 `find_package(Threads REQUIRED)` 與 `Threads::Threads`。

### Repository 演進（不必 Day 1 建完）

```text
fab-sim/
├── CMakeLists.txt
├── README.md
├── include/fab/              # public headers, progressively added
├── src/                      # main, equipment, lot, scheduler, event, gateway
├── tests/                    # unit / integration / regression
├── drills/                   # P01-P24; intentional UB isolated from normal tests
├── benchmarks/
├── scenarios/                # synthetic deterministic test data
├── docs/
│   ├── ROADMAP.md            # 本文件
│   ├── PROGRESS.md           # 最新跨 Session 進度
│   ├── OWNERSHIP.md          # ownership / lifetime contracts
│   ├── DEBUG_JOURNAL.md       # 每個 bug 的根因與回歸測試
│   └── labs/                 # 各 Lab 的作業、筆記、結果
└── .gitignore
```

每 Lab 建議一個或數個 commit（例 `lab03: implement equipment state machine`），通過後可 tag `lab03-pass`；不要提交 build、core dump、個人帳密或機密資料。

## 4. 30 天每日計畫（每天 4 小時）

| 階段 | Day | 內容 | 交付 / Gate |
|---|---|---|---|
| A | 01–06 | raw pointer、reference、array、const | Lab01–02、P01–06、G1 |
| B | 07–12 | lifetime、RAII、copy/move、多型 | Lab03–04、P07–12、G2 |
| C | 13–18 | STL、template、callback、view、CMake | Lab05–08、P13–18、G3/G4 |
| D | 19–22 | thread、mutex、atomic、CV、future | Lab09–10、P19–20、G5 |
| E | 23–26 | buffer、C API、fault recovery、legacy | Lab11–14（12/14 完整功能選修）、P21–23 |
| F | 27 | profiling、integration、legacy 維護 | Lab15–16、P24 |
| Final | 28–30 | 無 AI 實作、除錯、口試 | G6 |

### 每日任務與交付

| Day | 當日 Lab 與主題 | 必須留下的證據 |
|---|---|---|
| 01 | Lab01：環境、診斷前測、P01 指標地址與解參考 | 編譯輸出、地址圖、前測缺口 |
| 02 | Lab01：Equipment struct、STL、P02 傳值／引用／指標 | swap/update 測試、設備建模 |
| 03 | Lab01：CLI、P03 const 指標、GDB | 查找與錯誤測試、GDB 紀錄 |
| 04 | Lab02：Lot registry、P04 array arithmetic | 合法邊界與 array decay 說明 |
| 05 | Lab02：find API、P05 span 與長度 | 不存在 ID、buffer sum 測試 |
| 06 | Lab02：P06 T** / T*& / void*、G1 | 閉卷指標驗收，至少 8/10 |
| 07 | Lab03：P07 storage duration、constructor/destructor、FSM | 生命週期輸出、狀態轉移 |
| 08 | Lab03：P08 new/delete、malloc/free、多型 | 分離的配置錯誤與修正 |
| 09 | Lab03：P09 UAF、double free、越界、virtual destructor | ASan/GDB 報告及回歸 |
| 10 | Lab04：P10 unique_ptr、factory 與 owner/observer | OWNERSHIP.md、移除與查找測試 |
| 11 | Lab04：P11 Buffer deep copy、move、Rule of Zero/Five | copy/move/exception 測試 |
| 12 | Lab04：P12 shared/weak pointer、G2、補強 | cycle 修復、無 AI lifetime 驗收 |
| 13 | Lab05：process flow、P13 vector invalidation | 重配置失效及修復、製程測試 |
| 14 | Lab05：P14 containers/iterator、Lot/Equipment invariant | 容器比較、回歸測試 |
| 15 | Lab06：FIFO/priority、template、P15 const API、G3 | 排序、查找、空值、tie-break 測試 |
| 16 | Lab07：virtual clock、P16 function pointer/callback | event queue 與 callback 小程式 |
| 17 | Lab07：P17 lambda capture、stale event、determinism | dangling callback 修正、固定順序測試 |
| 18 | Lab08：CLI、P18 string_view/span、linker、Legacy A、G4 | 乾淨 build、最小修改及回歸 |
| 19 | Lab09：thread、P19 data race、snapshot | race 重現及修正、TSan |
| 20 | Lab09：mutex/result queue/atomic、join | 多 worker 正常結束 |
| 21 | Lab10：P20 bounded queue、condition_variable、future | submit、predicate、shutdown |
| 22 | Lab10：thread pool 測試、G5、補強 | queue full、stop、exception、TSan |
| 23 | Lab11：P21 bytes、endian、offset、length | 合法與非法 frame、ASan/UBSan |
| 24 | Lab11/12：partial frame、P22 UniqueFd/C callback | parser 回歸、move-only fd 測試；完整 TCP 選修 |
| 25 | Lab13：fault injection、duplicate/stale event、P23 | HOLD/requeue、Legacy B 根因與修補 |
| 26 | Lab13/14：timeout/retry、file RAII、恢復規則 | 故障回歸、小型檔案讀寫；完整 snapshot 選修 |
| 27 | Lab15/16：P24 locality benchmark、Legacy C、整合 | 短 benchmark、CLI demo、README、ownership、回歸 |
| 28 | Final：Pointer & Lifetime（40 分） | 無 AI 作答、實作及工具證據 |
| 29 | Final：陌生 C++ 程式新增功能（25 分） | 最小 diff、獨立建置、回歸 |
| 30 | Final：Debug & Concurrency（25 分）＋ Demo/口試（10 分）、G6 | 評分、未通過項目、補強計畫 |

### 密集版範圍控制

- 保留原 16 Lab 編號與詳細規格，14 個核心 Lab 採最小可驗收版本，Lab12 與 Lab14 的完整整合列為選修。P01–P24、G1–G6、三個 Legacy Task 仍為必做。
- Lab11 完整 parser 若時間不足，至少實作 bounds-checked 單一 frame 與 malformed/truncated 測試；incremental multi-frame 列 DEFERRED，P21 不可省略。Lab10 以最小 bounded worker queue 與安全 shutdown 為主；future/exception 可用獨立短題驗證，不強制複雜框架。
- Lab13 核心先用虛擬事件模擬故障、重複與逾時，不要求實際 TCP。Lab15 必做 P24 與小規模量測，不強制大型效能優化；Lab16 必做乾淨建置、核心 CLI 情境、測試與交接文件，UI、Docker、CI 全部選修。
- D18、D22、D27 若負荷過高，縮短 Legacy 模組與功能規模，不取消獨立閱讀、指標題或必要測試。每天前一項 Gate 未通過先補考；可落後日程，但不得虛報通過。30 天是目標時限，不是熟練度保證。

## 5. Pointer Mastery — 24 個必做 Drill

所有 Drill 需附：短程式、預測、實際輸出或工具報告、ownership/lifetime 說明、修正版（如適用）。不需要每個都寫大量程式。不可只背答案。

| ID | 練習任務 | 驗收重點 |
|---|---|---|
| P01 | 建立 `int x`、`int* p`、`int& r`，印出值、地址、`sizeof`，經 `*p` 改值 | 分清 `p`、`*p`、`&p`、`&x`；知道 pointer size 與 pointee type size 不同 |
| P02 | 用 value、`T&`、`T*` 各寫一個 `swap` / update 函式 | 說明 copy、alias、nullable；安全處理 nullptr |
| P03 | 比較 `const T*`、`T* const`、`const T* const`，寫編譯成功及失敗案例 | 不靠背誦能判斷 pointer 與 pointee 哪一方可改；能解讀編譯錯誤 |
| P04 | 在合法 array 範圍內以 index、pointer arithmetic、range-for 遍歷 | `a[i]` 與 `*(a+i)`、array decay、one-past 不可解參考；跨 array 算術不可隨意使用 |
| P05 | 比較 array reference、`T* + size`、`std::span<T>`；實作 buffer sum | 不把 pointer 的 sizeof 誤當陣列長度；長度契約和 bounds checking |
| P06 | `T**`、`T*&` 修改 caller pointer；`void*` context 傳遞 | 能畫出兩層地址；理解 `void*` 不可直接解參考、轉型需原始型別與 lifetime 正確 |
| P07 | 對 local/static/dynamic storage 及成員物件記錄建構／析構順序 | scope、storage duration、lifetime 不完全等同；理解典型 stack/heap 只是實作概念 |
| P08 | `new/delete`、`new[]/delete[]`、`malloc/free` 使用於適當型別，故意做 leak/mismatch 並修復 | `new` 與 `malloc` 差異；allocation vs construction；ASan/LSan 或替代證據 |
| P09 | 重現 local address escape、use-after-free、double free、heap OOB，每次獨立執行 | 找到第一個錯誤堆疊、生命週期根因，不能以偶然沒 crash 當安全 |
| P10 | 改寫 raw owning pointer 為 `unique_ptr`，示範 get/reset/release/move | 誰負責刪除；`get()` 不轉移 ownership；release 後須接管，不可 leak；move 後 unique_ptr source 為空 |
| P11 | 寫深拷貝 `Buffer`（隔離 drill，Rule of Five）、再以 vector 重構 Rule of Zero | copy 獨立、self-assignment、move、moved-from invariant、exception safety；解釋 `std::move` 只是轉型 |
| P12 | `shared_ptr` / `weak_ptr` 建立和破除循環、`lock()`，base pointer 多型析構 | shared ownership 不是預設；weak 不擁有；透過 base 刪 derived 需 virtual destructor（本課程模型） |
| P13 | 保存 `vector` 元素 pointer，強制 reallocation；另做 erase；用 ID/relookup 修正 | 理解 iterator/reference/pointer invalidation；`reserve` 不是永遠有效的保證 |
| P14 | 比較 list、map、unordered_map、vector 的查找／erase／rehash 行為 | 能依文件說明失效差異；不要把 iterator 規則等同 reference 規則 |
| P15 | 實作 `find` 的 const/non-const overload，回傳 observer、optional value 或 reference wrapper | API 正確表達空值、借用與複製；owner 銷毀或 erase 後不可繼續使用 |
| P16 | 寫 `void(*)(int)` callback、captureless lambda、capturing lambda / std::function | C-style function pointer 與 callable 的差異；捕獲型 lambda 不能直接轉成普通 function pointer |
| P17 | 故意讓 deferred lambda 捕獲區域變數 reference 或 `this` 後超過 lifetime | 修成 capture by value / ID、明確 owner 或取消任務；不靠 shared_ptr 無限制延長生命 |
| P18 | `string_view` 指向 temporary、`span` 指向已重配 buffer；比較 owning string/vector | view 不擁有資料；能辨認失效並修正，ASan 未發現仍須按規則判斷 |
| P19 | 兩 thread 同時讀寫物件；修成 lock 保護或 snapshot | TSan 練習；指標本身或 atomic pointer 安全不代表 pointee 安全；共享 ownership 不等於 thread-safe data |
| P20 | worker 捕獲 task 指標、stop/join 次序、mutex 保護 queue | 明確誰活得比 worker 久；不得 detached thread 存取已銷毀物件；例外路徑仍 join |
| P21 | `std::byte` / `uint8_t` / `void*` buffer、offset、endian、alignment | bounds 在讀前驗證；不 reinterpret_cast 任意網路 bytes 成 struct；使用逐 byte 或受控 memcpy 解碼 |
| P22 | 包裝 POSIX socket fd、C callback context（教學 mock） | fd 為整數 handle 不是 pointer；move-only RAII、避免 double-close；C API 的借用時間需文件化 |
| P23 | 閱讀陌生的 raw pointer 小模組：owner 不清、null、erase 後使用、callback dangling | 不先重寫整個模組；最小修補、回歸測試、畫 ownership 圖 |
| P24 | 比較 `vector<Equipment>` 與 `vector<unique_ptr<Equipment>>` 的資料存取與配置 | 以實測解釋 locality、allocation、indirection 取捨；不武斷說 raw pointer 或 smart pointer 必然快慢 |

### 必懂宣告與轉型（穿插於 P03/P06/P12/P21）

```cpp
int* p = nullptr;             // nullable pointer
const int* a = p;             // 不可透過 a 修改 pointee
int* const b = p;             // b 不可改指向
const int* const c = p;       // 兩者皆受限
int** pp = &p;                // pointer to pointer
int arr[4]{};
int (*pa)[4] = &arr;          // pointer to array
int* ap[4]{};                 // array of pointers
using Callback = void(*)(int);
```

可讀懂 `static_cast`、`dynamic_cast`、`const_cast`、`reinterpret_cast`、C-style cast；主專案避免不必要轉型。`dynamic_cast` 需適用的多型型別與有效物件，指標轉型失敗可回 nullptr；不得藉 `const_cast` 修改原本 const 的物件；不得假設任意 reinterpret_cast 之後即可安全解參考。

### Pointer Debug Journal 格式

```text
Drill / Bug ID:
預測與理由:
重現指令:
實際輸出／工具堆疊（或 NOT RUN）:
Owner / Borrower:
物件開始與結束 lifetime 的位置:
失效條件、是否 nullable:
根因:
最小修正:
回歸測試:
我能否不看答案重新實作（yes/no）:
```

## 6. 完整 16 Lab 規格

以下是逐步擴充的同一專案，不是 16 個獨立專案。依第 4 節密集版範圍控制執行，Lab12/14 完整功能預設延期，其他核心 Lab 採最小可驗收版本。原詳細規格為擴充參考，範圍衝突時以第 4 節為準；所有必做 Drill 與 Gate 不變。每 Lab 必須保留前面已通過的回歸測試；必要的 refactor 可以更改內部實作，但須明確說明介面變更。助教在開始各 Lab 時根據現有程式碼生成更精確的 starter code 與測試腳本，不提前給完整解答。

### Lab 01 — Equipment Registry Basics（D01–03）

**目標**：能自己建置 C++ 程式，使用 value、STL 與基本指標操作。Drills P01–P03。

**必學**：基本型別、初始化、scope、enum class、struct、function、pass-by-value/reference/pointer、const、vector、string、cin/getline、編譯警告、header/source、namespace。

**任務**：建立 `Equipment`、`EquipmentType`、`EquipmentState`；以 `std::vector<Equipment>` 儲存，實作 `add`、`list`、`find`、`quit` CLI；查找先使用 ID 與線性搜尋。設備初始 IDLE（可視為已連線）。建立 CMake 與至少一個註冊 CTest 的測試。

**操作樣例**：`eq add EQ01 lithography` → `OK`；`eq show EQ01` → `EQ01 lithography IDLE`；`eq show EQ99` → `NOT_FOUND`。之後所有 CLI 命令為建議契約，輸出可調整但測試需同步。

**驗收**：新增 2 台可列出；重複 ID 拒絕；空 ID、錯誤型別、缺參數拒絕；找不到不 crash；正常 quit；無新增警告。GDB 印出 `Equipment` 及地址。能說明何時傳值或引用。

### Lab 02 — Lot Registry and Borrowing（D04–06）

**目標**：能讀寫 C-style pointer、reference、array，開始設計安全查找 API。Drills P04–P06。

**必學**：pointer arithmetic、array decay、pointer-to-pointer、const overload、nullptr、string/vector、unordered_map、`at` vs `find` vs `operator[]`。

**任務**：加入 `Lot`、route、stepIndex、priority；以 value registry 保存。`lot add L001 lithography,etching 3`、`lot show L001`、`lot list`。將設備查找封裝為 `Equipment* findEquipment(const std::string& id)` 與 `const Equipment* ... const`（可依類別設計命名）。只在當下命令中使用 observer，不保存至下一次容器修改。

**驗收**：route 空、未知站點、重複 ID 拒絕；不存在回 nullptr 或清楚的錯誤；合法 `find` 不新增物件；const 版本不能修改資料。用 GDB 找出 pointer 與 pointee。完成 G1。

### Lab 03 — Equipment State Machine & Polymorphism（D07–09）

**目標**：掌握 constructor/destructor、virtual dispatch、多型指標與 UB。Drills P07–P09。

**必學**：class、public/private、初始化列表、invariant、inheritance、virtual/override、virtual destructor、object slicing、composition vs inheritance、exception vs error return。

**任務**：以 `Equipment` 作具虛擬析構的基底，至少兩個設備類型有不同 `processingTicks()` 或行為；避免為每個狀態硬造 class。實作 `connect`、`start`、`finish`、`fail`、`repair`、`enterMaintenance`。此時可先用 stack 上的 derived objects 驗證 base pointer 行為；registry ownership 下一關完成。

**驗收**：IDLE→PROCESSING→IDLE；DOWN 不能 start；PROCESSING 不能接受第二個 Lot；finish 錯誤 Lot 不變更；base reference 呼叫正確 override；透過適當的 base ownership 銷毀 derived 時執行兩層 destructor。隔離重現並修正 memory bugs。

### Lab 04 — RAII & Ownership Registry（D10–12）

**目標**：把 raw pointer 知識轉為現代 C++ 的安全資源管理。Drills P10–P12。

**必學**：unique_ptr、shared_ptr、weak_ptr、move semantics、lvalue/rvalue 基礎、copy/move constructor、assignment、Rule of Zero/Five、noexcept 基礎、deep vs shallow copy。

**任務**：將設備 registry 改成 `unordered_map<Id, unique_ptr<Equipment>>`；factory 回傳 unique_ptr；新增／移除設備需有 ownership 契約。不可刪除仍有 active Lot 的設備。維護 `docs/OWNERSHIP.md`，畫出 owner/observer 關係。手寫 Buffer 僅在 drill，主專案採標準容器。

**驗收**：factory ownership transfer 正確；copy unique_ptr 失敗、move 成功；刪除 idle 設備後以 ID 查找不存在；不繼續使用舊 observer；至少一個例外／早退情境不 leak；shared_ptr cycle drill 修復；ASan/UBSan 正常測試無報告。完成 G2。

### Lab 05 — Process Flow Engine（D13–14）

**目標**：熟練 STL、iterator、失效規則與資料模型。Drills P13–P14。

**必學**：vector/list/map/unordered_map/deque/queue、iterator、range-for、STL algorithm、`std::optional`、複雜度平均／最壞差異。

**任務**：Lot 依 route 排隊、被派送、加工完成、進入下一步。加入 `FabController` 統一維護設備與 Lot 關係；同一個 transition 更新雙方 invariant。此時允許 CLI `lot dispatch L001 EQ01`、`eq finish EQ01` 手動推進。

**驗收**：兩段路徑執行後 COMPLETED；錯誤 type 拒絕；重複 finish 不推進；空 route 拒絕；新增大量設備或 Lot 造成容器變動後，ID 查找仍正確。測試 vector invalidation 修復版本。

### Lab 06 — Lot Scheduling Engine（D15）

**目標**：能設計可測試的策略，掌握模板、比較器與 const API。Drill P15。

**必學**：function/class template 基礎、lambda comparator、priority_queue、strict weak ordering、optional、STL algorithm、strategy（優先簡單組合）。

**任務**：實作 FIFO 與 Priority scheduler；高 priority 先，相同 priority 先到先服務。只從 eligible Lot / IDLE 設備挑選；無可用設備回無決策，不改狀態。練習一個小型 generic `pickBest` 或 queue helper，避免過度泛型化。

**驗收**：輸入 L1(priority 2, tick 0)、L2(5,1)、L3(5,2)，FIFO 為 L1/L2/L3，Priority 為 L2/L3/L1（假設設備類型皆符合）；空 queue、無匹配設備、tie-break 測試；不讓 comparator 捕獲短命物件。完成 G3。

### Lab 07 — Deterministic Event Engine（D16–17）

**目標**：理解 callback lifetime、event queue 與可重現模擬。Drills P16–P17。

**必學**：chrono 與 virtual clock 差異、lambda capture、function pointer、std::function、variant、priority_queue、值語意。

**任務**：建立 `EventEngine`，處理 arrival/start/finish/fail/repair。使用 tick + sequence 排序。設備加工事件以 ID + generation 表示；禁止延遲 callback 捕獲 registry 的 raw pointer。`tick N`、`run N` 自動派送與完成製程。

**驗收**：固定場景兩次 event log 相同；同 tick 順序穩定；故障後舊 finish event 被忽略；無限事件迴圈有明確步數上限；測試 deferred callback 修正版。能解釋 `this` capture 不延長物件生命。

### Lab 08 — Interactive CLI / Optional Dashboard（D18）

**目標**：能閱讀、建置、修改多檔 C++ 專案，並處理 view 生命週期。Drill P18。

**必學**：header guards、translation unit、ODR、declaration/definition、static/shared library 基礎、linker error、string_view、span、模組化、單元測試。

**任務**：拆分 `fab_core`、`mini_fab`、`fab_tests` CMake targets；CLI 支援 `status`、`run`、`tick`、`fault EQ01`、`repair EQ01`、`lot requeue L001`、`events`。CLI 解析時可短期使用 string_view，傳入長期狀態前複製必要內容。完成 Legacy Task A。

**驗收**：從乾淨 build 成功；能修復 undefined reference 與 duplicate definition 的小型練習；可透過 CLI 跑完整情境；核心不依賴 UI；至少有 transition、scheduler、event 測試。選修 raylib 只顯示 snapshot，不變更核心所有權。完成 G4。

### Lab 09 — Concurrent Equipment Simulation（D19–20）

**目標**：能找出 data race，理解物件生命週期與 thread safety。Drill P19。

**必學**：std::thread/jthread、join、mutex、lock_guard、unique_lock、atomic 基礎、race vs deadlock、happens-before 入門。

**任務**：將背景設備工作模擬為接收 value task，回傳 value result 的 worker；coordinator 仍是唯一狀態寫入者。建立 thread-safe result queue。製作獨立的 race drill 再修正；不得把 raw registry pointer 放入 task。

**驗收**：多 worker 任務各執行一次；以 mutex / queue 保護共享資料；正常關閉先停止接收、等待 worker 完成，再銷毀共享資源；TSan 無報告（在支援環境）；多次重跑維持不變量。實際執行緒結果抵達順序不保證一致；deterministic 模式仍單執行緒。

### Lab 10 — Bounded Thread Pool（D21–22）

**目標**：掌握 worker queue、condition_variable、future 與 shutdown。Drill P20。

**必學**：condition variable predicate、spurious wakeup、future/promise 或 packaged_task、move-only callable 取捨、lock scope、backpressure、exception propagation。

**任務**：實作簡單固定 worker 數及 queue capacity 的 ThreadPool；submit 在 full/stopped 時明確拒絕（不在本課程阻塞無限等候）；worker 在 lock 外執行 task；stop 接受 drain 語意。可用 `std::packaged_task<void()>` queue 或適合的 move-only 包裝（C++20 的 std::function 要求 target 可拷貝）。

**驗收**：提交 100 個任務每個執行一次；queue full/stopped 拒絕；task throw 不終止整個 process，錯誤可被呼叫者觀察；空 queue、忙碌中 stop、不再 submit、反覆建立銷毀測試；TSan 正常。完成 G5。

### Lab 11 — Binary Equipment Message Parser（D23–24）

**目標**：掌握 raw buffer、指標位移、endian 與安全 parsing。Drill P21。此 Lab 的指標與 buffer 練習為 P0，完整通訊整合為 P1。

**必學**：uint8_t/std::byte、size_t、span、memory alignment、memcpy、network byte order、overflow、partial frame、RAII buffer。

**教學協定（非 SECS/HSMS）**：frame = 4-byte unsigned big-endian payload length + payload；payload 為 1-byte type + 4-byte big-endian requestId + 可選 UTF-8／ASCII body（教學版不要求完整 UTF-8 驗證）。payload 長度 5–4096。type 1 PING、2 STATUS、3 START、4 RESULT、5 ALARM；未知 type 拒絕。完整 frame 可由任意 TCP chunk 拆分或合併。

**任務**：寫 incremental parser，`feed(span<const byte>)` 複製需要保留的資料，回傳已完成的 owning messages 或 parse error。先驗證 length，再進行 offset 讀取；限制未完成 frame 與輸入 chunk 的記憶體，錯誤 frame 清除 parser 並由上層關閉連線；避免無界累積。禁止直接把未對齊 buffer cast 成 struct。

**驗收**：合法、空 body、逐 byte feed、兩 frame 合併、length 0/4/4097、未知 type、truncated（EOF 時回錯）測試；ASan/UBSan 無報告；能用手畫出 frame offset。此 Lab 不要求任何真實設備連線。

### Lab 12 — Mock Equipment TCP Gateway（D24，P1 選修）

**目標**：把 C++ pointer/RAII 應用到 Linux C-style API。Drill P22（必做）。

**必學**：POSIX socket、fd、sockaddr、read/write、recv/send、EINTR、EOF、partial I/O、timeout、move-only resource wrapper。

**任務**：只在 localhost 建立 mock equipment client/server，使用 Lab11 frame，支援 PING、STATUS、簡化 START/RESULT。建立 `UniqueFd`（-1 invalid，copy deleted，move transfer，destructor close 一次）；使用 scope 管理 socket。採 blocking + timeout 或小型 poll，避免把 epoll/Boost.Asio 當必修。

**驗收**：正常 requestId 對應；partial read/write；peer close；timeout；錯誤 frame 關閉；move wrapper 不 double-close；server/client 可結束且無資源 leak。若30天進度吃緊，保留 parser 和 UniqueFd drill，TCP 整合可延期。這不是完整 SECS/GEM implementation。

### Lab 13 — Fault Injection & Recovery Policy（D25–26）

**目標**：在陌生 C++ 程式與故障流程中定位根因並小幅修改。Drill P23，Legacy Task B。

**必學**：error return / exception 取捨、exception safety、timeout/retry、backoff、idempotency、generation token、observer invalidation、log correlation。

**任務**：模擬 DOWN、timeout、duplicate RESULT、late event、queue overflow。故障保留當前 Lot step，放入 HOLD；修復後 requeue 再加工。對 mock network 請求最多有限次 retry，穩定 requestId；不確定 START 是否已生效時不可盲目重送，先 reconcile 或標 HOLD。用 eventId/attempt/generation 區分新舊結果。

**驗收**：故障不增加 completed 數；repair 重新執行同 step；舊 RESULT 不推進新任務；duplicate 不重複完成；重試有上限；錯誤 log 含 ID。以 GDB/ASan 定位至少一個舊碼 bug，增加回歸測試。

### Lab 14 — Snapshot & Restart（D26，P1 選修）

**目標**：熟悉檔案資源、serialization 與恢復一致性。

**必學**：ifstream/ofstream、RAII、serialization、validation、filesystem、error state、schema version。

**任務**：保存設備、Lot、tick、generation、未完成狀態；可採簡單行式文字（固定格式）或 nlohmann/json（選修）。寫入暫存檔、檢查關閉／寫入結果、同一檔案系統上 rename；讀入暫存模型並驗證，成功才取代 live state。採保守恢復：重啟時 PROCESSING 轉 HOLD、釋放對應設備並失效舊完成事件，再由操作員 requeue；不得假裝真實設備加工必定停止。教學版不實作完整 crash-durable transaction/fsync。

**驗收**：save/load 後完成與等待狀態正確；中途加工重啟不重複計數；錯誤 schema、重複 ID、非法關聯、截斷檔拒絕且原 live state 不變；無檔案資源 leak。若延後，本 Lab 至少完成 file RAII 小練習。

### Lab 15 — Profiling & Memory Engineering（D27）

**目標**：建立 C++ 效能與記憶體診斷能力。Drill P24。

**必學**：debug/release、O0/O2 差異、steady_clock、allocation、cache locality、perf/GDB、benchmark 誤差、複雜度分析。

**任務**：以 Release build、固定 workload 測試 10 台/100 Lot，再測 100 台/1000 Lot（機器不足可調整並記錄）；至少記錄總事件、完成 Lot、耗時、events/sec、可用時記錄 peak RSS。使用相同 seed 與配置重複至少 3 次，記錄 median；若可用 perf，量測熱點；選一個有證據的改善，如避免重複搜尋、reserve 或減少 copy，保持輸出等價。

**驗收**：有 baseline、修改原因、修改後數據、硬體/工具/編譯條件；沒變快亦如實紀錄；正常測試回歸通過。不可聲稱達到未實測的吞吐量或任意保證加速。P0 必做記憶體對照和量測基礎；大規模優化可選。

### Lab 16 — Integration & Production-style Handoff（D27）

**目標**：能獨立維護一個 C++ 專案而非只有從零寫程式。Legacy Task C。

**任務**：整理 module boundaries、README、ownership map、CMake targets、CTest、error handling、graceful shutdown；加入統一 CLI demo scenario。以文字 log（timestamp/tick、eventId、equipmentId、lotId、reason）及 counters 呈現 queue depth、completed、failure/retry；Docker/CI/UI 皆選修。

**驗收**：乾淨建置及測試可由 README 重現；ASan/UBSan 回歸、TSan（若完成 concurrency）無報告；無未解釋 raw owning pointer；可 demo 新增 Lot→排程→故障→恢復→完成；若有 persistence，展示重啟恢復；至少一個陌生模組變更與 regression。未完成選修在 README 誠實列明，不標示 production-ready。

## 7. Stage Gates — 晉級驗收（必做）

| Gate | 何時 | 不看解答的驗收 | PASS 標準 |
|---|---|---|---|
| G1 指標入門 | D06 | 8 題宣告／輸出預測、2 題傳參／array 程式 | 答對至少 8/10；nullptr 與 bounds 必須正確；能畫地址關係 |
| G2 Lifetime | D12 | 深拷貝／move、RAII、raw bug 診斷、smart pointer ownership | 4 個場景全正確；修正版正常測試無 sanitizer 報告；能說明誰 delete |
| G3 STL / API | D15 | vector invalidation 修復、const find、priority 排序 | 3 個場景全通過；無 stale pointer；可解釋複雜度 |
| G4 工程開發 | D18 | 從陌生檔案追蹤 call path、修 linker error、callback/view bug | 完成變更與回歸；解釋 capture/lifetime；乾淨 build |
| G5 並行 | D22 | 找 race、修 shutdown、queue predicate | 3 個場景通過；沒有 detached dangling task；TSan 有效執行或補驗 |
| G6 最終 | D30 | 第 9 節 Final Exam | ≥80/100 且關鍵安全門檻全部滿足 |

未通過：使用當日剩餘時間或下一日優先補強、改變題目重測。若前12天 pointer gate 沒過，先不要往 TCP、UI 或效能推進。優先完成 P0（包含所有 24 Drill、G1–G6）；P1 未完成可標 DEFERRED，但不能把必做 drill 或 gate 一起跳過。

## 8. Legacy C++ 閱讀與維護專項

工作中更常遇到的是既有專案，而非從零建立。助教需生成獨立的、先不揭露錯誤位置的教學模組，提供 build command、公開 API、需求與測試；刻意含 bug 的版本不得混入正常程式。

- **Task A（D18，30–45 分鐘）**：約 40–80 行、2–3 個檔案的 EquipmentManager，含 raw pointer、const overload、回傳 buffer/view 或 callback 之一。畫出 call graph、找 owner、修一個 lifetime bug，再加測試。
- **Task B（D25，30–45 分鐘）**：約 50–100 行的 Alarm/Message Dispatcher，含舊式 C API、`void*` context、`T**` 或 function pointer、錯誤處理與 stale callback。用 GDB 或 Sanitizer 查根因；保留 public API，完成最小修補。
- **Task C（D27，30–45 分鐘）**：陌生 C++11/14/17 style 的 Scheduler 或 Equipment plugin，含多型、容器、thread/lock 或資源釋放。新增一個需求，例如 priority rule 或 cancellation；先建立 regression，再修改；列出安全的 Modern C++ refactor，但不強迫全改。

閱讀順序：entrypoint → module interface → ownership → state transitions → thread context → error path → test。交付：call flow、owner 表、根因、最小 diff、測試輸出。時間不足時縮短模組規模，不取消練習。

## 9. Day 28–30 Final Exam（100 分）

驗收環境：核心實作與預測階段禁用 AI 產生解答；可用 compiler、GDB、Sanitizer、標準文件。助教先出未知變形題，不得提前顯示答案。之後可用 AI review。以下評分是課程設計門檻，不是公司面試評分。

| Day | 模組 | 分數 | 任務 |
|---|---|---:|---|
| 28 | Pointer & Lifetime | 40 | 指標宣告/const/array 10；owner/borrower 10；手寫 copy/move 或 RAII 10；dangling/UAF 診斷修復 10 |
| 29 | C++ Feature Development | 25 | 在未見過的小專案新增功能 15；STL/API/const 選擇 5；build 與 regression 5 |
| 30（前半） | Debug & Concurrency | 25 | 以 GDB/ASan/UBSan 找根因 10；race/shutdown 修復 10；清楚重現與測試 5 |
| 30（後半） | Demo & Oral Review | 10 | 展示 Mini Fab 主流程 5；解釋 ownership、事件、故障與效能取捨 5 |

PASS：總分 ≥80；Pointer & Lifetime ≥32/40；無未修正的關鍵安全錯誤（null dereference、out-of-bounds、UAF、double-free、data race、非法重複加工）。P0 drills / gates 齊全。正常測試及適用 sanitizer 必須有實際結果；環境限制須補驗，不以未執行當通過。若失敗，對應能力補強後以不同題目再考。

### 最終自我檢查（面試／工作準備）

- [ ] 能在白板畫出 `T*`、`T**`、`T*&` 的記憶體關係。
- [ ] 能說明 pointer vs reference vs unique/shared/weak pointer，以及各自 lifetime。
- [ ] 能判斷 array、iterator、string_view、span 何時失效。
- [ ] 能寫、讀、修 raw pointer code，並辨認 UB，不把 raw pointer 一律替換成 shared_ptr。
- [ ] 能說明 virtual destructor、copy/move、Rule of Zero/Five、`std::move`。
- [ ] 能用 STL、lambda、template、optional、variant 寫功能。
- [ ] 能獨立處理 build/link error、segfault、memory leak、data race。
- [ ] 能閱讀多檔 legacy code 並以最小修改完成需求。
- [ ] 能實作有測試、可關閉、能處理異常的 C++ service 或模擬程式。
- [ ] 能說明 Mini Fab 的系統架構、簡化假設及非真實工廠限制。

## 10. 進度保存（跨 Session 必備）

進度唯一來源為 [`docs/PROGRESS.md`](PROGRESS.md)；本文件只定義規則，不重複保存進度欄位。每完成一次 Session：更新日期、狀態、實際證據、下一步，並在 Session history 追加一行；保留未通過項目，不刪除歷史。

狀態值：`NOT_STARTED` / `IN_PROGRESS` / `PASS` / `FAIL` / `DEFERRED`（僅選修或 P1 可延期）。PASS 必須對應 Last session evidence 中實際執行的指令與結果。

### 單一 Lab 紀錄範本

```markdown
# LabXX — Title
Status:
Study hours:
Commit / changed files:
Learning objectives:
Design and ownership contracts:
Implementation notes:
Build / test commands:
Observed results:
Pointer drill evidence:
Bug and root cause:
Review findings and fixes:
Acceptance checklist:
Independent variation task:
Remaining gaps / next action:
```

### 進度偏離時如何取捨

- D06/G1 或 D12/G2 未通過：下一日優先補考，先不做新的功能；GUI、完整 TCP、snapshot 均延期。
- D18/G4 未通過：只保留核心 CLI、最小事件引擎及必要測試，縮減畫面與擴充指令。
- D22/G5 未通過：縮小 thread pool 功能；先修 lifetime、race、shutdown。
- D24：完成 P21/P22 和基本安全 parser；完整網路整合預設延後。
- D27：先完成 P24、最小 demo 與必要回歸；保留 D28–30 共12小時總驗收。未達標如實記錄並補強，不以功能數量或時限代替能力。
- 每日僅能投入3小時時，優先用短程式驗證 P0，削減 Lab 的 CLI 指令數及模擬規模；若仍不能通過 Gate，必須延長課程。

## 11. 參考教材（按需要查閱）

- [LearnCpp](https://www.learncpp.com/)：主教材，優先 chapters on pointers/references、dynamic allocation、classes、inheritance、move/smart pointers、templates；章節編號可能更新。
- [LearnCpp: Introduction to pointers](https://www.learncpp.com/cpp-tutorial/introduction-to-pointers/)：P01–P06 起點。
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)：Resource management、interfaces、concurrency；raw pointer non-owning 是建議慣例，不是 C++ 型別強制規則。
- [cppreference](https://en.cppreference.com/)：STL、invalidation、memory model、標準函式查詢。
- [Clang AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html)、[UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html)、[ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html)：工具參考。
- [Compiler Explorer](https://godbolt.org/)：比較編譯器輸出、copy/move、optimization。
- [GDB documentation](https://www.gnu.org/software/gdb/documentation/)；[CMake tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)：工程必備。
- 書籍（選讀）：Bjarne Stroustrup, A Tour of C++ (3rd ed.); Scott Meyers, Effective Modern C++（C++11/14）；Anthony Williams, C++ Concurrency in Action（2nd ed.）。不要求30天內讀完。

## 12. 啟動方式

`docs/ROADMAP.md` 與 `docs/PROGRESS.md` 已在 repository 中。開啟新 Session 時使用第 0 節提示詞，助教從 PROGRESS.md 的 Next session 接續。

**第一堂課從 Lab01 / Day01 / P01 開始：環境確認、編譯第一個程式、畫出指標與被指物件的地址關係。**

最重要的成果不是 Mini Fab 有多少功能，而是能不靠 AI 完成 C++ 修改、解釋 pointer/lifetime、獨立 Debug，並以測試證據證明程式行為。
