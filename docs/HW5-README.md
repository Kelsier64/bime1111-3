# HW5 — FoodPanda Browser: The Composite Pattern

## Goal

HW4 had a single class, `RestaurantBrowser`, and a supplied display function.
HW5 splits that class by job and turns the display into a tree of objects,
using the **Composite design pattern**:

- **Data** (`Restaurant/`): `RestaurantData` holds the restaurants and does the
  filtering, sorting, and updates from HW4. It knows nothing about the screen.
- **Screen** (`Panel/`): everything that is drawn. The restaurant table
  `RestaurantList` also handles the pages (the page handling from HW4).
- **App** (`DeliveryApp`): owns the data and the screen, and draws the screen.

```
                  Renderable                (abstract parent class)
                /            \
           Panel              Border, CenteredText, Title, StatusBar, CommandBar,
     (holds Renderable        TableHeader, RestaurantRow, RestaurantList
      children)               (components: draw themselves, hold no children)
           |
     RestaurantPanel
```

- Everything on the screen is a `Renderable` with `render(out)`.
- A `Panel` contains other `Renderable` objects, including other panels, so the
  whole screen is a tree. Drawing the root draws everything.
- **Components** draw text themselves. They live in `Panel/Component/` (any
  panel can use them) and `Panel/Restaurant/` (used by the restaurant panel).
- The screen has three levels: **App → Panels → components**. The App (the root
  `Panel` inside `DeliveryApp`) only holds panels. Adding a new page (for example
  a menu of items) means adding one more panel.

```
App (root Panel, inside DeliveryApp)
└── RestaurantPanel
    ├── title        Title
    ├── table        RestaurantList     (the current page; handles the pages)
    ├── statusBar    StatusBar          (reads RestaurantData's filters)
    └── commandBar   CommandBar         (the last message)
```

The screen is **built once**, when the `DeliveryApp` is created. After that, its
components read the current state each time they are drawn: the table asks
`RestaurantData` for the filtered and sorted restaurants and shows its current
page, and the status bar shows the current filters. `main` changes the data or
the page and then calls `app.render(std::cout)`.

You write these eleven files, all under `lib/Core/`:

- `Restaurant/RestaurantData.cpp`: filtering and sorting
- `Panel/Panel.cpp`: `Panel`
- `Panel/Component/`: `Border.cpp`, `CenteredText.cpp`, `Title.cpp`,
  `StatusBar.cpp`, `CommandBar.cpp`
- `Panel/Restaurant/RestaurantList.cpp`: `TableHeader`, `RestaurantRow`, and the
  table `RestaurantList`
- `Panel/Restaurant/RestaurantPanel.cpp`: `RestaurantPanel`
- `DeliveryApp.cpp`: builds the screen
- `GetRestaurantData.cpp`: the data file reader

Most of `RestaurantData` and of the table's page handling is provided (the HW4
solution). The TODO comments in the starter mark what you write.

**Submission:** compress the whole `FoodPanda` folder into `FoodPanda.zip` and
submit that file to AutoLab. Delete the `build/` folder and any `main`/`main.exe`
executable first, to keep the file small.

- The grader uses only the eleven files above, taken from `lib/Core/` and its
  subfolders. Keep their names and location; names are case-sensitive.
- Everything else in the zip is ignored (headers, `main.cpp`, CMake files, data).
- A missing file scores 0. Use `.zip` only, not `.rar` or `.7z`.

The judge supplies the original headers and its own main program. Do not change
the class declarations, add main(), use external files, or depend on the demo
dataset. You may add file-local helpers inside your .cpp files. Do not use
global/static mutable state to store app data.

## Project structure

```
FoodPanda/
├── include/                            lib/Core/
│   ├── DeliveryApp.h                   ├── DeliveryApp.cpp
│   ├── Restaurant/                     ├── GetRestaurantData.h/.cpp
│   │   ├── Restaurant.h                ├── Restaurant/
│   │   └── RestaurantData.h            │   └── RestaurantData.cpp
│   └── Panel/                          └── Panel/
│       ├── Panel.h                         ├── Panel.cpp
│       ├── Component/                      ├── Component/
│       │   ├── Border.h                    │   ├── Border.cpp
│       │   ├── CenteredText.h              │   ├── CenteredText.cpp
│       │   ├── Title.h                     │   ├── Title.cpp
│       │   ├── StatusBar.h                 │   ├── StatusBar.cpp
│       │   └── CommandBar.h                │   └── CommandBar.cpp
│       └── Restaurant/                     └── Restaurant/
│           ├── RestaurantList.h                ├── RestaurantList.cpp
│           └── RestaurantPanel.h               └── RestaurantPanel.cpp
├── data/restaurants.csv
└── tools/cli/main.cpp
```

- `include/Restaurant/Restaurant.h`: the `Restaurant` record (plain data, no `.cpp`).
- `include/Restaurant/RestaurantData.h`: `SortMode` and `RestaurantData`.
- `include/Panel/Panel.h`: `Renderable`, `Panel`, and `kInnerWidth`.
- `include/Panel/Component/`: components any panel can use.
- `include/Panel/Restaurant/`: the restaurant table and the restaurant panel.
- `include/DeliveryApp.h`: the App.
- `lib/Core/` files with the same names and folders (`.cpp` instead of `.h`):
  your implementation (submitted).
- `lib/Core/GetRestaurantData.h`: declares `getRestaurantData()` (provided).
- `data/restaurants.csv`: demo restaurant data (`id,name,deliveryFee,rating`).
  Run `main` from the `FoodPanda/` folder so this relative path is found.
- `tools/cli/main.cpp`: command parsing and application flow.

Include headers by their path below `include/`, for example
`#include "Panel/Component/Title.h"`; the provided files already do this.

Every header documents its classes and functions with Doxygen comments
(`/** ... */` with `@param`, `@return`, and `@throws`). Most editors show them
when you hover over a name; `doxygen` can also turn them into web pages.

The starter compiles, but `main` cannot run until you implement the
`RestaurantPanel` and `DeliveryApp` constructors (TODO 13 and 14): before that,
`app.table()` follows a null pointer. Test the other parts with small programs
of your own first.

## Build and preview

Use the provided `CMakeLists.txt` with CMake 3.16 or newer and a C++17
compiler. From the `FoodPanda` directory:

```sh
cmake -S . -B build
cmake --build build
./build/main
```

Alternatively, use `make` and `./main` (`make clean` removes the executable).

Commands: `n`, `p`, `fee 30`, `rating 40`, `sort id`, `sort fee`,
`sort rating`, `clear`, `update 102 25 49`, and `q`.
Ratings are entered as integers: 40 means 4.0 stars.
An unsuccessful operation displays a message. The demo has 15 restaurants (judge data differs).

`main` calls `RestaurantData` for `fee`, `rating`, `sort`, `clear`, and
`update`, and the table for `n` and `p`. After every successful change of the
data it calls `table.firstPage()`, so new results start on page 1.

## Restaurant data and ownership

- `id`: positive unique integer. IDs need not be consecutive or input-sorted.
- `name`: arbitrary string, preserved exactly. (No validation required)
- `deliveryFee`: a nonnegative integer.
- `rating`: integer 0..50 inclusive, representing 0.0..5.0.
- Input vectors may be empty. Up to 100,000 restaurants may be supplied.
- `RestaurantData` owns a copy of its constructor input. Later changes to that
  vector must not affect it. Returned vectors are copies and cannot modify it.
- Separate `RestaurantData` objects must not affect each other.

## Reading the data file

`getRestaurantData(path = "data/restaurants.csv")` reads a CSV file and returns
its restaurants in file order:

- Throw `std::runtime_error` if the file cannot be opened.
- The first line is a header and is skipped, whatever it contains. An empty file
  returns an empty vector.
- Remove a trailing `'\r'` from each line (Windows line endings) and skip empty lines.
- Every other line is `id,name,deliveryFee,rating`. The name is everything
  between the first comma and the second-to-last comma, so it may contain commas.
  If the name is at least 2 characters long and both starts and ends with `"`,
  remove those two quotes: `7,"Noodle, Rice & Tea",30,44` gives the name
  `Noodle, Rice & Tea`. Any other quotes stay in the name.
- `id`, `deliveryFee`, and `rating` must each be an integer that fits in an `int`,
  and `std::stoi` must use the entire field (`4.5`, `3abc`, and an empty field
  are not allowed). Otherwise, or if a line has fewer than four fields, throw
  `std::runtime_error`.
- Do not range-check the values (for example, a rating of 99 is returned as is);
  the `RestaurantData` constructor validates them.

## `RestaurantData` (filters, sorting, updates)

**Provided vs. yours.** `RestaurantData.cpp` already contains the constructor,
`setMaxDeliveryFee`, `setMinRating`, `clearFilters`, `setSortMode`, and
`updateRestaurant` (from the HW4 solution). You implement
**`getFilteredAndSorted()`** (TODO 1).

### Construction

`RestaurantData(restaurants)` validates all data above. Duplicate IDs are
invalid. Throw `std::invalid_argument` for invalid data. On success, both
filters are disabled and the sort mode is `SortMode::IdAscending`.

### Filters

`setMaxDeliveryFee(fee)` accepts nonnegative fees and includes restaurants whose
`deliveryFee` is **less than or equal to** the limit.
`setMinRating(rating)` accepts 0..50 and includes ratings **greater than or
equal to** the limit. Both filters apply simultaneously (AND). The other filter
and the sort mode remain unchanged.

`clearFilters()` disables both filters, preserving sorting. Getters return -1
for disabled filters; passing -1 to a filter setter is invalid. Filtering must
not delete source restaurants: relaxing a condition restores them.

### Sorting

`setSortMode(mode)` supports exactly:

| Mode | Order | Tie-breaker |
| --- | --- | --- |
| `IdAscending` | ID ascending | IDs are unique |
| `DeliveryFeeAscending` | delivery fee ascending | ID ascending |
| `RatingDescending` | rating descending | ID ascending |

It preserves filters. Other enum values throw `std::invalid_argument`.

### Updating

`updateRestaurant(id, deliveryFee, rating)`:

1. Validate fee and rating **before** looking for the ID. Invalid values throw
   `std::invalid_argument`, even when the ID does not exist.
2. If no restaurant has that ID (including a nonpositive ID), return false and
   leave **all state unchanged**.
3. Otherwise update only fee and rating; preserve ID and name. Preserve filters
   and sorting, and return true, even if values are unchanged.

A hidden-by-filter restaurant must still be updatable. Later queries must reflect
updated membership and ordering. Every failed setter/update leaves all state
unchanged. Exception messages are not graded; exception types are.

### Query

`getFilteredAndSorted()` returns copies of the restaurants that meet both
filters, in the current sort order. It does not change any state.

## The screen (Composite pattern)

### `Renderable` and `Panel` (`Panel/Panel.cpp`)

`Renderable` is the common parent class. Its only operation is the pure virtual
`render(std::ostream& out) const`, which writes the object to `out`. Nothing on
the screen prints to `std::cout` directly, so the judge can render into a
`std::ostringstream` and compare the text.

`Panel` is the container:

- `addComponent(child)` takes ownership of a `std::unique_ptr<Renderable>` and
  appends it. `child` may be a component or another `Panel`. A null child throws
  `std::invalid_argument` and leaves the panel unchanged.
- `childCount()` returns the number of **direct** children.
- `render(out)` renders every direct child in the order it was added. An empty
  panel prints nothing. Nested panels render their own children, so rendering
  the root draws the whole tree.

`Panel::render` must not check whether a child is a component or a panel. The
judge also adds its own component classes to your `Panel`.

`addComponent()` belongs only to `Panel`, not to `Renderable`, because a
component cannot have children. Panels hold `std::unique_ptr`, so they cannot be
copied.

### Components

`W = kInnerWidth = 60`. Every component ends with `'\n'` except `CommandBar`.

`Panel/Component/`, components any panel can use:

- `Border(edge)`: `edge`, `W` dashes, `edge`.
- `CenteredText(text)`: `'|'`, `text` centered in `W` columns, `'|'`.
  Let `pad = W - text.size()`. If `pad > 0`, put `pad / 2` spaces on the left
  and the rest on the right; otherwise print no padding.
- `Title(text)`: three lines, exactly what `Border(' ')`, `CenteredText(text)`,
  and `Border('|')` print, in that order. A component may create and render
  other components to do this.
- `StatusBar(data)`:
  `Max fee: <maxFee> | Min rating: <minRating> (-1 = off) | Sort: <mode>`,
  where the values are `data`'s **current** filters, read each time it is drawn,
  and `<mode>` is `ID ascending`, `Fee ascending`, or `Rating descending`.
- `CommandBar(message)`: exactly this text (written as C++ string literals),
  ending with `"command> "` and no newline. `setMessage()` (provided) changes
  the message.

```cpp
"\n[n] next page    [p] previous page    [q] quit\n"
"[fee N] max fee    [rating N] min rating    [clear] reset filters\n"
"[sort id/fee/rating] sort    [update ID FEE RATING] update restaurant\n"
">> " + message + "\n\ncommand> "
```

`Border`, `CenteredText`, `Title`, and `CommandBar` store copies of their
values. `StatusBar` and `RestaurantList` keep a reference to a `RestaurantData`,
which must outlive them.

### The table: `RestaurantList` (`Panel/Restaurant/RestaurantList.cpp`)

The two row components:

- `TableHeader()`: `"| "`, `ID` left-aligned in width 10, `" | "`, `Restaurant`
  left-aligned in width 24, `" | "`, `Fee` right-aligned in width 9, `" | "`,
  `Rating` right-aligned in width 6, `" |"`.
- `RestaurantRow(r)`: `"| "`, the ID right-aligned in width 10, `" | "`, the
  first 24 bytes of the name left-aligned in width 24, `" | "`, the delivery fee
  right-aligned in width 9, `" | "`, the rating as `X.Y` (45 → `4.5`)
  right-aligned in width 6, `" |"`. The stored name is not changed.

`RestaurantList(data, pageSize)` is the table. It shows one page of
`data.getFilteredAndSorted()` and handles the pages:

- The constructor (provided) throws `std::invalid_argument` unless
  `1 <= pageSize <= 8`, and starts on page 1.
- `getTotalPages()` (TODO 2) is the ceiling of the number of filtered
  restaurants / page size, but at least 1.
- `getCurrentPage()` (provided) is the current page, but never more than
  `getTotalPages()`: if the data changed so that the page no longer exists, the
  last page is shown.
- `nextPage()` advances unless already on the last page; `prevPage()` goes back
  unless already on page 1; `firstPage()` goes to page 1 (all provided).
- `getCurrentItems()` (provided) returns the records of the current page. A final
  partial page is allowed. With no matches, it returns an empty vector and the
  page is 1/1.
- `render(out)` (TODO 12) draws the current page. Build a local `Panel`, fill it
  with these components, and render it:

```
TableHeader
Border('|')
RestaurantRow(r)   for each r in getCurrentItems()
(or CenteredText("No matching restaurants") when there are none)
Border('|')
CenteredText("Page <getCurrentPage()> / <getTotalPages()>")
Border(' ')
```

Query functions and `render()` do not change the page.

### The restaurant panel: `RestaurantPanel` (`Panel/Restaurant/RestaurantPanel.cpp`)

`RestaurantPanel(data, pageSize)` is a `Panel`. Its constructor (TODO 13) adds
four children, from top to bottom:

```
RestaurantPanel (Panel)
├── title        Title("FoodPanda Restaurant Browser")
├── table        RestaurantList(data, pageSize)
├── statusBar    StatusBar(data)
└── commandBar   CommandBar("")
```

The panel owns its children. Before moving the table and the command bar into
the panel, store their addresses (`unique_ptr::get()`) in `table_` and
`commandBar_`; the provided `table()` and `setMessage()` use them.

### The App: `DeliveryApp` (`DeliveryApp.cpp`)

`DeliveryApp(restaurants, pageSize = 5)` creates `data_` from `restaurants`
(provided) and then builds the screen (TODO 14): create a
`RestaurantPanel(data_, pageSize)`, store its address in `restaurantPanel_`, and
add it to `screen_`. The App holds only panels:

```
screen_ (the App, a Panel)
└── RestaurantPanel(data_, pageSize)
```

The provided member functions give access to the parts: `data()` for filters,
sorting, and updates; `table()` for the pages; `setMessage()` for the command
bar; `screen()` for the root; and `render(out)`, which draws the whole screen.
The screen refers to `data_`, so a `DeliveryApp` cannot be copied.

So the App has 1 direct child and the restaurant panel has 4.

This is the screen for page size 2 and the four records of the example below,
after `data().setMaxDeliveryFee(20)` and
`data().setSortMode(SortMode::DeliveryFeeAscending)`, with message `OK`:

```
 ------------------------------------------------------------ 
|                FoodPanda Restaurant Browser                |
|------------------------------------------------------------|
| ID         | Restaurant               |       Fee | Rating |
|------------------------------------------------------------|
|        104 | D                        |        10 |    4.5 |
|        101 | A                        |        20 |    4.2 |
|------------------------------------------------------------|
|                         Page 1 / 1                         |
 ------------------------------------------------------------ 
Max fee: 20 | Min rating: -1 (-1 = off) | Sort: Fee ascending

[n] next page    [p] previous page    [q] quit
[fee N] max fee    [rating N] min rating    [clear] reset filters
[sort id/fee/rating] sort    [update ID FEE RATING] update restaurant
>> OK

command> 
```

## Worked example

Use these records (input order may differ):

| ID | Name | Fee | Rating |
| --- | --- | --- | --- |
| 101 | A | 20 | 42 |
| 102 | B | 50 | 48 |
| 103 | C | 30 | 45 |
| 104 | D | 10 | 45 |

Create `RestaurantData data(records)` and `RestaurantList table(data, 2)`, then
call `data.setMaxDeliveryFee(20)` and
`data.setSortMode(SortMode::DeliveryFeeAscending)`. The table now has 1 page,
containing 104,101: it reads the new filters without being told.

`data.updateRestaurant(102, 15, 48)` returns true. 102 now passes the fee
filter: the table has 2 pages, page 1 = 104,102 and page 2 = 101.

Go to page 2 with `table.nextPage()`, then call
`data.updateRestaurant(104, 50, 45)`. 104 leaves the filter, so only 102,101
match and there is 1 page: `table.getCurrentPage()` is now 1, the last page.

## Scale and grading

The judge calls the classes directly. It compares records, ordering, state,
return values, and exceptions. For the screen, it renders components, panels,
and the App into a `std::ostringstream` and compares the exact text. It does
not run `main` or read terminal output.

Eight groups are graded. Each group is all-or-nothing:

| Group | Points | What it checks |
| --- | --- | --- |
| filtering | 10 | `RestaurantData`: both filters, inclusive limits, independent objects |
| sorting | 10 | `RestaurantData`: the three sort modes and ID tie-breaks |
| pagination | 10 | `RestaurantList`: page counts, page changes, data that changes under the table |
| sequences | 5 | Long random operation sequences on the data and the table |
| panel | 15 | `Panel`: order, nesting, ownership, null children |
| components | 15 | The exact text of every component |
| screen | 20 | `RestaurantList::render`, `RestaurantPanel`, and `DeliveryApp`, compared with your own components |
| data | 15 | `getRestaurantData()`: names with commas and quotes, line endings, errors |

The provided functions are not graded on their own, but the groups above use
them, so do not change them.

The screen group compares the table, the panel, and the App with your own
components drawn in the required order, so a formatting mistake in a component
costs only the components group.

Note that debug output may still slow execution and should be removed before submission.

Compilation uses `g++ -std=c++17 -O2`. Each group has a 5-second limit.

## Some hints
1. How does `Panel::render` draw a nested panel without knowing it is a panel?
2. Why does a `Panel` hold `std::unique_ptr<Renderable>` instead of `Renderable` objects?
3. Why does `Renderable` need a virtual destructor?
4. How can the table and the status bar show new filters without being rebuilt?
5. Why must `RestaurantPanel` store `table_` before moving the table into the panel?
