# FoodPanda Kiosk（期末專題）

延續作業的 FoodPanda 訂餐軟體。HW5 只能「瀏覽餐廳」，期末加上「選完餐廳之後」：看菜單、用點餐碼點餐、購物車、結帳，之後再加手機 QR 菜單和店家後台。

課程限制：只能用 C++ 標準函式庫（gtest 只能在測試裡用），不能呼叫作業系統 API、不能執行外部程式、不能連網。違反就是零分，所以每次交件前都要跑 `make check`。

## 建置與執行

在專案資料夾執行（程式會讀 `data/restaurants.csv` 和 `data/menus/`）：

```sh
make            # 用 g++ 建置，產生 ./main
./main          # 開始；--no-clear 不清除畫面（方便用管線餵指令）
make check      # 檢查有沒有違反課程規範
make test       # 建置並執行 gtest 單元測試（需要先安裝 gtest）
make CXX=clang++ BUILD=build-clang   # 換 clang++ 建置
```

也可以用 CMake（3.16 以上）：

```sh
cmake -S . -B build
cmake --build build
./build/main
```

WSL Ubuntu 要安裝 CMake 和 gtest：`sudo apt install cmake libgtest-dev`。

Windows 使用者請先在 PowerShell 或 cmd 執行 `chcp 65001`，再執行 `./main.exe`，讓中文與框線以 UTF-8 正確顯示。使用 `--no-color` 可關閉 ANSI 色彩與清畫面控制碼。建議終端機寬度至少 80 欄。

## 操作方式

所有輸入都是「打一行字再按 Enter」，因為不能用作業系統 API 讀取單一按鍵。

餐廳頁：
- 輸入餐廳編號（例如 `107` 或 `open 107`）開啟菜單。用 `n` 和 `p` 翻頁。
- `fee 30` 設定最高外送費，`rating 4.5` 設定最低星等，`clear` 清除篩選條件。
- 星等可輸入 0 至 5，四捨五入至小數點後一位。原本大於 5 的整數寫法仍可用，例如 `rating 45` 等於 4.5 顆星。
- 用 `sort id`、`sort fee` 或 `sort rating` 排序。

菜單頁：
- 點餐碼：`A1x2 B1 #no cilantro, extra soup C2*3`
  - 代碼是字母加數字，大小寫都可以；`x` 或 `*` 後面接數量 1–99；
  - `#` 後面是前一道菜的備註，一直到下一個代碼為止。
- `u` 復原上一筆，`n` 和 `p` 翻菜單頁，`b` 回餐廳列表，`qr` 查詢手機菜單（準備中）。
- `pay` 結帳後會顯示收據。按 Enter 回到餐廳列表，即可開始新的訂單。

輸入 `help` 或 `?` 可查看完整指令。店主可用 `update 102 25 49` 更新外送費與星等（店主指令的星等用 0 至 50 的整數）。用 `q` 離開。

範例菜單：`data/menus/107.csv`（中英文）、`108.csv`、`114.csv`。未提供菜單的餐廳會顯示 "This restaurant has no menu yet"。

## 程式結構

```
include/                    lib/Core/
  DeliveryApp.h               DeliveryApp.cpp          App：餐廳、菜單、收據與說明頁
  Kiosk.h                     Kiosk.cpp                指令迴圈（原本在 main.cpp）
  Restaurant/                 Restaurant/              HW4/HW5：篩選、排序、更新
  Panel/                      Panel/                   HW5：Composite 畫面元件
    Component/ Restaurant/      Component/ Restaurant/
    Menu/                       Menu/                  菜單、購物車與收據
  Menu/                       Menu/                    新：菜單資料、讀取 CSV
  Order/                      Order/                   新：購物車、點餐碼解析、點餐狀態
  Qr/                         Qr/                      新：QR 編碼器（尚未實作）
  Util/                       Util/                    新：中文字寬、CSV 工具
tools/cli/main.cpp          程式進入點
tools/check_rules.sh        課程規範檢查（make check）
data/                       餐廳和菜單資料
docs/HW5-README.md          HW5 原本的說明（輸出格式規格）
```

## 和 HW5 相比的改動

- 延續 HW5 的 Composite 結構，以 80 欄 Unicode 框線和 ANSI 色彩呈現。畫面用終端機欄寬對齊中英文。
- `RestaurantData` 加了 `findById()`，可由餐廳編號開啟菜單。
- 標頭檔的 `#pragma once` 改成標準的 include guard，避免被當成編譯器擴充功能。

## 還沒做的部分（分給組員）

| 項目 | 位置 | 說明 |
|---|---|---|
| QR 編碼器 | `lib/Core/Qr/QrCode.cpp` | 依 ISO/IEC 18004 實作 byte mode、Reed-Solomon、遮罩；目前會丟 `std::logic_error` |
| QR 畫面 | 新的 `Panel/Qr/` | 用半格字元畫 QR，依分類、語言分頁 |
| 訂單日誌 | `OrderSession::placeOrder()` | 寫入檔案，當機後能復原；給廚房叫號用 |
| 店家後台 | 新頁面 | PIN、改價格、標售完、翻譯 |
| 多語言 | 新模組 | 菜單翻譯檔，沒翻譯時用預設語言 |
