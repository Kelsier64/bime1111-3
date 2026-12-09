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

## 操作方式

所有輸入都是「打一行字再按 Enter」，因為不能用作業系統 API 讀取單一按鍵。

餐廳頁（HW5 的指令，再加 `open`）：
`n`、`p`、`fee 30`、`rating 40`、`sort id|fee|rating`、`clear`、`update 102 25 49`、`open 107`、`q`

菜單頁：
- 點餐碼：`A1x2 B1 #no cilantro, extra soup C2*3`
  - 代碼是字母加數字，大小寫都可以；`x` 或 `*` 後面接數量 1–99；
  - `#` 後面是前一道菜的備註，一直到下一個代碼為止。
- `u` 復原上一筆、`pay` 結帳、`qr` 手機菜單、`b` 回餐廳列表、`q` 離開

範例菜單：`data/menus/107.csv`（中英文）、`108.csv`、`114.csv`。其他餐廳還沒有菜單，會顯示 "This restaurant has no menu yet"。

## 程式結構

```
include/                    lib/Core/
  DeliveryApp.h               DeliveryApp.cpp          App：兩個頁面（餐廳、菜單）
  Kiosk.h                     Kiosk.cpp                指令迴圈（原本在 main.cpp）
  Restaurant/                 Restaurant/              HW4/HW5：篩選、排序、更新
  Panel/                      Panel/                   HW5：Composite 畫面元件
    Component/ Restaurant/      Component/ Restaurant/
    Menu/                       Menu/                  新：菜單頁、購物車畫面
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

- 實作了 HW5 的 15 個 TODO，輸出和 HW5 README 的範例逐字相同。
- `CenteredText`、`RestaurantRow` 改成用「終端機欄寬」計算，中文名字也會對齊；只有英文時輸出和 HW5 一樣。
- `CommandBar` 多一行 `[open ID] see the menu and order`。
- `RestaurantData` 加了 `findById()`；`DeliveryApp` 加了菜單頁（HW5 文件原本就預留這個擴充方式）。
- 標頭檔的 `#pragma once` 改成標準的 include guard，避免被當成編譯器擴充功能。

## 還沒做的部分（分給組員）

| 項目 | 位置 | 說明 |
|---|---|---|
| QR 編碼器 | `lib/Core/Qr/QrCode.cpp` | 依 ISO/IEC 18004 實作 byte mode、Reed-Solomon、遮罩；目前會丟 `std::logic_error` |
| QR 畫面 | 新的 `Panel/Qr/` | 用半格字元畫 QR，依分類、語言分頁 |
| 點餐碼建議 | `suggestItemCode()` in `Order/OrderCode.cpp` | 打錯代碼時提示 "Did you mean A2?" |
| 訂單日誌 | `OrderSession::placeOrder()` | 寫入檔案，當機後能復原；給廚房叫號用 |
| 店家後台 | 新頁面 | PIN、改價格、標售完、翻譯 |
| 多語言 | 新模組 | 菜單翻譯檔，沒翻譯時用預設語言 |
| 單元測試 | `tests/` | gtest：HW5 範例、字寬、CSV、點餐碼、購物車、Kiosk 腳本測試 |
