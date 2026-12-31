<style>
  body, p, ul, ol, li {
    font-family: 'Khmer OS Battambang', sans-serif;
    font-size: 12pt;
    line-height: 1.6;
  }
  h1, h2, h3, h4, h5, h6 {
    font-family: 'Khmer OS Battambang', sans-serif;
    font-weight: bold;
  }
</style>

# ផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ (១០០ ម៉ោង)
## ជំពូកទី ៥៖ ការរៀបចំ និងវិស្វកម្មទិន្នន័យជាមួយ NumPy, Pandas និង Polars (៣៥ ម៉ោង)

### មេរៀនទី ៥.២៖ ការរៀបចំ និងវិភាគទិន្នន័យតារាងកម្រិតខ្ពស់ជាមួយ Pandas
*(Advanced Tabular Data Manipulation with Pandas: Memory Optimization, Method Chaining, GroupBy, Merging, and Time-Series)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pandas 2.x+**, NumPy, PyArrow

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **គ្រប់គ្រង និងបង្កើនប្រសិទ្ធភាពអង្គចងចាំ (Memory Footprint)** នៃ `DataFrame` ដោយប្រើប្រាស់ប្រភេទទិន្នន័យសមស្រប (`category`, Numeric Downcasting, PyArrow Backend) និងយល់ដឹងពីយន្តការ **Copy-on-Write (CoW)** ក្នុង Pandas 2.x+។
2. **សរសេរបំពង់បំប្លែងទិន្នន័យស្អាត និងលឿនតាមបែប Method Chaining** (`.loc`, `.query()`, `.assign()`, `.pipe()`) ដោយជៀសវាងកំហុស Chained Indexing (`SettingWithCopyWarning`) និងជៀសវាងការប្រើ `.iterrows()` / `.apply(axis=1)` ដែលយឺតខ្លាំង។
3. **អនុវត្តលំនាំ Split-Apply-Combine (`groupby`)** ដោយបែងចែកឱ្យដាច់រវាង `.agg()` (បង្រួមជួរដេក) និង `.transform()` (រក្សាទំហំជួរដេកដើមសម្រាប់ ML Feature Engineering) ព្រមទាំងការភ្ជាប់តារាងដោយសុវត្ថិភាព (`pd.merge(..., validate=...)`) និងការប្តូរទ្រង់ទ្រាយតារាង (`pivot_table`, `melt`)។
4. **អនុវត្តវិស្វកម្មទិន្នន័យស៊េរីពេលវេលា (Time-Series Feature Engineering)** ដោយប្រើ `DatetimeIndex`, `.resample()`, `.rolling()`, `.shift()` និង `pd.merge_asof()` ព្រមទាំងចេះការពារបញ្ហា **Look-ahead Data Leakage** ក្នុងម៉ូដែលព្យាករណ៍ AI។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

ខណៈដែល **NumPy** (មេរៀនទី ៥.១) ពូកែលើអារ៉េតួលេខប្រភេទតែមួយ (Homogeneous Numerical Tensors) ទិន្នន័យពិភពពិតក្នុងអាជីវកម្ម និង Machine Learning (Tabular Data) ច្រើនតែមានប្រភេទទិន្នន័យចម្រុះក្នុងតារាងតែមួយ (លេខ, អក្សរ, កាលបរិច្ឆេទ, ប្រភេទក្រុម និងតម្លៃបាត់បង់ `NaN`)។ **Pandas** ត្រូវបានកសាងឡើងនៅលើ NumPy និង **Apache Arrow (PyArrow)** ដើម្បីផ្តល់នូវរចនាសម្ព័ន្ធ `Series` ($1\text{D}$) និង `DataFrame` ($2\text{D}$) ដែលមានស្លាកសន្ទស្សន៍ (`Index`) និងឈ្មោះជួរឈរ (`Columns`)។

---

### ២.១ រចនាសម្ព័ន្ធផ្ទៃក្នុង ការសន្សំ RAM និង Copy-on-Write (CoW)

#### ១. Columnar Storage និងការសន្សំអង្គចងចាំ (Memory Optimization)
`DataFrame` ផ្ទុកទិន្នន័យតាម **ជួរឈរ (Column-Oriented)** ដែលជួរឈរនីមួយៗមាន `dtype` តែមួយ។ តាមលំនាំដើម ពេលអានឯកសារ CSV/JSON, Pandas ជ្រើសរើសប្រភេទទិន្នន័យធំហួសតម្រូវការ (`int64`, `float64`, `object` សម្រាប់អក្សរ) ដែលស៊ី RAM ច្រើនខ្លាំង៖

| បច្ចេកទេសសន្សំ RAM | ពីប្រភេទដើម | ទៅប្រភេទថ្មី | ផលប្រយោជន៍ និងកម្រិតសន្សំ RAM |
| :--- | :---: | :---: | :--- |
| **Categorical Encoding** | `object` (`str` ដដែលៗ ឧ. ឈ្មោះខេត្ត) | `category` | ផ្ទុកជាលេខកូដគត់តូចៗ + វចនានុក្រម $\to$ សន្សំ RAM ដល់ **$80\%$–$95\%$** និង `groupby` លឿនជាងមុន! |
| **Numeric Downcasting** | `int64` / `float64` ($8\text{ bytes}$) | `int16`/`int32`, `float32` ($2$–$4\text{ bytes}$) | សន្សំ RAM **$50\%$–$75\%$** (ត្រូវពិនិត្យដែនតម្លៃ `min`/`max` កុំឱ្យ Overflow) |
| **PyArrow Backend** | NumPy `object` strings | `string[pyarrow]` (`dtype_backend="pyarrow"`) | ផ្ទុកអក្សរជាប្លុកជាប់គ្នាក្នុង C++/Arrow ជំនួស Python Pointers លឿន និងស៊ី RAM តិចជាងឆ្ងាយ |

#### ២. ការយល់ដឹងពី Indexing (`.loc` vs `.iloc`) និង Copy-on-Write (CoW)
* **`.loc[row_labels, col_names]`៖** ទាញយកទិន្នន័យតាម **ស្លាកឈ្មោះ (Label-based)** *(ចំណាំ៖ Slicing លើ `.loc[0:5]` **រាប់បញ្ចូលទាំងចុង `5`**)*។
* **`.iloc[row_pos, col_pos]`៖** ទាញយកទិន្នន័យតាម **ទីតាំងលេខគត់ (Integer Position-based)** *(Slicing លើ `.iloc[0:5]` **មិនរាប់បញ្ចូល `5`** ដូច Python/NumPy ធម្មតា)*។
* **បញ្ហា Chained Indexing (`df[df['a'] > 0]['b'] = 10`)៖** ការសរសេរវង់ក្រចកជាន់គ្នាបែបនេះអាចកែប្រែលើច្បាប់ចម្លងបណ្តោះអាសន្ន (Temporary Copy) ដោយមិនប៉ះពាល់ `df` ដើមឡើយ (បង្ក `SettingWithCopyWarning`)។
  * **វិធីត្រឹមត្រូវតែមួយគត់៖** ប្រើ `.loc` តែមួយជំហាន៖ `df.loc[df['a'] > 0, 'b'] = 10`។
  * *(ក្នុង Pandas 2.x/3.0 ការបើក `pd.options.mode.copy_on_write = True` លុបបំបាត់ភាពមិនច្បាស់លាស់រវាង View/Copy ដោយធានាថារាល់ការកែប្រែតាម Chained Assignment នឹងមិនកែប្រែតារាងដើមដោយអចេតនាឡើយ)*។

---

### ២.២ Method Chaining និងឋានានុក្រមល្បឿនក្នុង Pandas

#### ១. ការសរសេរ Pipeline ស្អាតតាមបែប Method Chaining
ជំនួសឱ្យការបង្កើតអថេរកណ្តាលរញ៉េរញ៉ៃ (`df1`, `df2`, `df3`) ឬកែប្រែ `inplace=True` វិស្វករទិន្នន័យស្តង់ដារប្រើ **Method Chaining** ដោយផ្សំ `.query()`, `.assign()`, `.rename()`, `.dropna()` និង `.pipe()` (សម្រាប់ភ្ជាប់អនុគមន៍ផ្ទាល់ខ្លួន) នៅក្នុងវង់ក្រចក `(...)` ដែលអាចអានបានពីលើចុះក្រោមដូចរឿងនិទាន និងគ្មាន Side Effects។

#### ២. ឋានានុក្រមល្បឿនគណនា (Pandas Performance Hierarchy)
កំហុសធំបំផុតរបស់អ្នកចាប់ផ្តើមប្រើ Pandas គឺការសរសេរ `for` loop តាមជួរដេក (`df.iterrows()`) ឬ `df.apply(func, axis=1)` ដែលបំផ្លាញអត្ថប្រយោជន៍នៃ C/SIMD Vectorization៖

$$\underbrace{\text{NumPy / Pandas Vectorized}}_{\text{លឿនបំផុត }(1\times)} \gg \underbrace{\text{List Comp / zip()}}_{\text{មធ្យម }(10\times\text{ យឺតជាង})} \gg \underbrace{\texttt{df.apply(axis=1)}}_{\text{យឺត }(100\times\text{ យឺតជាង})} \gg \underbrace{\texttt{df.iterrows()}}_{\text{យឺតបំផុត }(500\times+\text{ យឺតជាង})}$$

---

### ២.៣ លំនាំ Split-Apply-Combine (`groupby`), Safe Merging និង Reshaping

#### ១. `groupby`: `.agg()` ធៀបនឹង `.transform()` ធៀបនឹង `.filter()`
1. **`.agg()` (Aggregation — បង្រួមជួរដេក)៖** បង្រួមក្រុមនីមួយៗមកជា $1$ ជួរដេក (ឧ. រកចំណូលសរុប និងមធ្យមតាមខេត្ត)។ ប្រើ **Named Aggregation** (`mean_sales=("sales", "mean")`) ដើម្បីកំណត់ឈ្មោះជួរឈរស្អាតភ្លាមៗ។
2. **`.transform()` (Broadcast ត្រឡប់ទៅទំហំដើម — សំខាន់បំផុតសម្រាប់ ML)៖** គណនាតម្លៃស្ថិតិតាមក្រុម ប៉ុន្តែត្រឡប់លទ្ធផលដែលមាន **ចំនួនជួរដេកស្មើនឹង `df` ដើមបេះបិទ**!
   * *ឧទាហរណ៍ ML៖* គណនា Z-Score តាមក្រុមផលិតផលនីមួយៗ ឬបំពេញតម្លៃ `NaN` ដោយប្រើ Median នៃក្រុមនីមួយៗ (`df['price'].fillna(df.groupby('cat')['price'].transform('median'))`)។

#### ២. ការភ្ជាប់តារាងដោយសុវត្ថិភាព (`pd.merge` + `validate`)
នៅពេលភ្ជាប់តារាងពីរ (`inner`, `left`, `right`, `outer`) ប្រសិនបើតារាងខាងស្តាំមាន **Key ស្ទួនគ្នាដោយអចេតនា** វានឹងបង្កើតជា **Many-to-Many Cartesian Explosion** (ចំនួនជួរដេកផ្ទុះកើនឡើងស្ទួនៗ ធ្វើឱ្យផលបូកចំណូលខុស និងគាំង RAM)។
* **វិធានសុវត្ថិភាព Production៖** ត្រូវបញ្ជាក់ប៉ារ៉ាម៉ែត្រ **`validate="many_to_one"`** (ឬ `"one_to_one"`, `"one_to_many"`) និង `indicator=True` ជានិច្ច ដើម្បីឱ្យ Pandas បោះ `MergeError` ភ្លាមៗបើមាន Key ស្ទួនខុសប្រក្រតី!

#### ៣. ការប្តូរទ្រង់ទ្រាយតារាង (Wide vs. Long Format)
* **`.pivot_table()` (Long $\to$ Wide)៖** សង្ខេបតារាងជាក្រឡាចត្រង្គ $2\text{D}$ (ឧ. អ្នកប្រើប្រាស់ $\times$ ផលិតផល សម្រាប់ Recommendation System)។
* **`pd.melt()` (Wide $\to$ Long / Tidy Data)៖** បម្លែងជួរឈរច្រើន (ឧ. `Jan`, `Feb`, `Mar`) ទៅជាជួរដេក (`month`, `sales`) ដើម្បីងាយវិភាគ `groupby` និងគូសក្រាហ្វ។

---

### ២.៤ វិស្វកម្មទិន្នន័យស៊េរីពេលវេលា (Time-Series Engineering & Look-ahead Leakage)

នៅពេលបម្លែងជួរឈរកាលបរិច្ឆេទដោយ `pd.to_datetime()` និងកំណត់ជា `DatetimeIndex` យើងអាចអនុវត្តប្រមាណវិធីពេលវេលាដ៏មានឥទ្ធិពល៖
1. **`.resample("D" / "W" / "ME")`៖** បូកសង្ខេបទិន្នន័យតាមចន្លោះពេលវេលាថ្មី (ឧ. ពីទិន្នន័យប្រតិបត្តិការរៀងរាល់នាទី ទៅជាចំណូលប្រចាំថ្ងៃ ឬប្រចាំខែ)។
2. **`.rolling(window=7).mean()` / `.expanding()`៖** គណនាមធ្យមភាគរំកិល (Moving Average) ឬគម្លាតស្តង់ដាររំកិល។
3. **`.shift(k)` (Lag Features)៖** រំកិលទិន្នន័យទៅមុខ $k$ ជំហានដើម្បីបង្កើត Feature ពីអតីតកាល (ឧ. ការលក់កាលពីម្សិលមិញ `lag_1 = sales.shift(1)`)។
4. **`pd.merge_asof()` (Point-in-Time Join)៖** ភ្ជាប់តារាងស៊េរីពេលវេលាពីរដែល Timestamp មិនត្រួតគ្នាបេះបិទ ដោយផ្គូផ្គងទៅនឹងកំណត់ត្រា **អតីតកាលជិតបំផុត (`direction="backward"`)**។

> **ការព្រមានដ៏សំខាន់បំផុតក្នុង ML Time-Series (Look-ahead Data Leakage)៖**
> ដើម្បីទស្សន៍ទាយតម្លៃថ្ងៃទី $t$ ($y_t$) **ហាមដាច់ខាត** ប្រើតម្លៃ $y_t$ ខ្លួនឯងនៅក្នុង `rolling()`! ប្រសិនបើអ្នកសរសេរ `df['ma_3'] = df['sales'].rolling(3).mean()` នោះ `ma_3` ត្រង់ថ្ងៃទី $t$ មានផ្ទុក `sales` នៃថ្ងៃទី $t$ រួចហើយ (Data Leakage!)។ ត្រូវប្រើ **`.shift(1)` ជាមុនជានិច្ច**៖ `df['sales'].shift(1).rolling(3).mean()` ដើម្បីធានាថាប្រើតែព័ត៌មានពីថ្ងៃ $t-3, t-2, t-1$ ប៉ុណ្ណោះ!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Memory Optimization (`category`, Downcasting) និង Method Chaining Pipeline

```python
import numpy as np
import pandas as pd

# ១. បង្កើតតារាងទិន្នន័យប្រតិបត្តិការទំហំ 100,000 ជួរដេក ដើម្បីវាស់ការសន្សំ RAM
rng = np.random.default_rng(42)
N = 100_000
raw_df = pd.DataFrame({
    "tx_id": np.arange(N, dtype=np.int64),
    "province": rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang", "Preah Sihanouk"], size=N),
    "category": rng.choice(["Electronics", "Food", "Clothing", "Books"], size=N),
    "quantity": rng.integers(1, 20, size=N, dtype=np.int64),
    "unit_price": rng.uniform(5.0, 250.0, size=N).astype(np.float64),
})

mem_before = raw_df.memory_usage(deep=True).sum() / (1024 ** 2)

# អនុវត្ត Memory Optimization (category + Downcasting)
def optimize_memory(df: pd.DataFrame) -> pd.DataFrame:
    return df.assign(
        tx_id=lambda d: d["tx_id"].astype("int32"),
        province=lambda d: d["province"].astype("category"),
        category=lambda d: d["category"].astype("category"),
        quantity=lambda d: d["quantity"].astype("int16"),
        unit_price=lambda d: d["unit_price"].astype("float32"),
    )

# ២. បំពង់បំប្លែងទិន្នន័យស្អាតតាម Method Chaining (គ្មានអថេរកណ្តាល និងគ្មាន inplace=True)
summary_df = (
    raw_df
    .pipe(optimize_memory)
    .assign(
        total_amount=lambda d: d["quantity"] * d["unit_price"],
        is_high_value=lambda d: np.where(d["quantity"] * d["unit_price"] >= 500.0, 1, 0).astype("int8"),
    )
    .query("quantity >= 2 and total_amount > 50")
    .groupby(["province", "category"], observed=True, as_index=False)
    .agg(
        tx_count=("tx_id", "count"),
        total_revenue=("total_amount", "sum"),
        avg_order=("total_amount", "mean"),
        high_val_rate=("is_high_value", "mean"),
    )
    .sort_values("total_revenue", ascending=False)
)

mem_after = optimize_memory(raw_df).memory_usage(deep=True).sum() / (1024 ** 2)
print("=== ១. Memory Optimization Report (100,000 rows) ===")
print(f"Memory Before : {mem_before:.2f} MB")
print(f"Memory After  : {mem_after:.2f} MB (សន្សំបាន {(1 - mem_after / mem_before) * 100:.1f}%!)")
print("\n=== ២. Top 5 Province-Category Revenue (Method Chaining) ===")
print(summary_df.head(5).to_string(index=False))
```

---

### ៣.២ `groupby().transform()` សម្រាប់ ML Feature Engineering និង Safe Relational Merging

```python
import numpy as np
import pandas as pd

# ១. ទិន្នន័យការបញ្ជាទិញ (Orders) និងតារាងអតិថិជន (Customers)
orders = pd.DataFrame({
    "order_id": [101, 102, 103, 104, 105, 106],
    "customer_id": [1, 2, 1, 3, 2, 1],
    "category": ["Tech", "Tech", "Food", "Food", "Tech", "Tech"],
    "amount": [500.0, np.nan, 25.0, 40.0, 700.0, 600.0],
})
customers = pd.DataFrame({
    "customer_id": [1, 2, 3],
    "tier": ["Gold", "Silver", "Bronze"],
})

# ២. Safe Merge ជាមួយ validate="many_to_one" (ការពារ Cartesian Row Explosion)
enriched = pd.merge(
    orders,
    customers,
    on="customer_id",
    how="left",
    validate="many_to_one",
)

# ៣. ប្រើ .groupby().transform() ដើម្បី៖
#    (ក) បំពេញ NaN ដោយមេដ្យាននៃក្រុម category នីមួយៗ
#    (ខ) បង្កើត Feature ថ្មី៖ សមាមាត្រនៃការបញ្ជាទិញធៀបនឹងមធ្យមភាគនៃក្រុម category
enriched = enriched.assign(
    amount_imputed=lambda d: d["amount"].fillna(d.groupby("category")["amount"].transform("median")),
    cat_mean=lambda d: d.groupby("category")["amount_imputed"].transform("mean"),
    amount_to_cat_ratio=lambda d: d["amount_imputed"] / d["cat_mean"],
)

print("=== Safe Merge + GroupBy Transform Feature Engineering ===")
print(enriched.to_string(index=False))
```

---

### ៣.៣ Time-Series Feature Engineering (គ្មាន Look-ahead Leakage) និង Benchmark `.apply` vs Vectorized

```python
import time
import numpy as np
import pandas as pd

# ១. Time-Series Engineering: Resampling, Lag Features និង Leak-Free Rolling Mean
dates = pd.date_range("2026-01-01", periods=10, freq="D")
ts_df = pd.DataFrame({
    "date": dates,
    "sales": [120, 135, 128, 150, 160, 145, 170, 180, 175, 195],
}).set_index("date")

ts_features = ts_df.assign(
    sales_lag_1=lambda d: d["sales"].shift(1),
    # ត្រូវប្រើ .shift(1) មុន .rolling(3) ជានិច្ច ដើម្បីការពារ Look-ahead Data Leakage!
    rolling_3d_mean_safe=lambda d: d["sales"].shift(1).rolling(window=3).mean(),
    pct_change_1d=lambda d: d["sales"].shift(1).pct_change(),
)

print("=== ១. Leak-Free Time-Series Features (Shift -> Rolling) ===")
print(ts_features.round(2))

# Resample ពីប្រចាំថ្ងៃទៅជាមធ្យមភាគប្រចាំសប្តាហ៍ (Weekly)
weekly_sales = ts_df["sales"].resample("W").agg(["count", "sum", "mean"])
print("\n=== ២. Weekly Resampled Sales ===")
print(weekly_sales.round(2))

# ២. Benchmark ល្បឿន៖ df.apply(axis=1) ធៀបនឹង Vectorized np.where (50,000 rows)
rng = np.random.default_rng(42)
bench_df = pd.DataFrame({"a": rng.random(50_000), "b": rng.random(50_000)})

t0 = time.perf_counter()
res_apply = bench_df.apply(lambda row: row["a"] * 2.0 + row["b"] if row["a"] > 0.5 else row["b"], axis=1)
t_apply = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
res_vec = np.where(bench_df["a"] > 0.5, bench_df["a"] * 2.0 + bench_df["b"], bench_df["b"])
t_vec = (time.perf_counter() - t0) * 1000

print("\n=== ៣. Performance Benchmark (50,000 rows) ===")
print(f"df.apply(axis=1) : {t_apply:7.2f} ms")
print(f"Vectorized where : {t_vec:7.2f} ms -> លឿនជាង {t_apply / t_vec:.0f} ដង!")
print(f"Results Match    : {np.allclose(res_apply.to_numpy(), res_vec)}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **ការសន្សំ RAM** ដោយបម្លែងជួរឈរអក្សរដដែលៗទៅជា `category` និងធ្វើ Downcasting (`int32`/`float32`) អាចកាត់បន្ថយការប្រើប្រាស់អង្គចងចាំបាន **$70\%$–$90\%$**។
* **Method Chaining** (`.assign()`, `.query()`, `.pipe()`) និងការប្រើ **`.loc`** ជំនួស Chained Indexing ធ្វើឱ្យបំពង់ទិន្នន័យស្អាត និងគ្មាន `SettingWithCopyWarning`។ ត្រូវជៀសវាង `.iterrows()` និង `.apply(axis=1)` ហើយជំនួសដោយ Vectorized Operations (`np.where`, `np.select`)។
* ក្នុង `groupby`, ប្រើ **`.agg()`** ដើម្បីសង្ខេបទិន្នន័យ និងប្រើ **`.transform()`** ដើម្បីបង្កើត Group-level Features រក្សាចំនួនជួរដេកដើម។ ពេលភ្ជាប់តារាង ត្រូវដាក់ **`validate="many_to_one"`** ជានិច្ចដើម្បីការពារការផ្ទុះជួរដេក។
* ក្នុង **Time-Series ML** ត្រូវប្រើ **`.shift(1)` មុន `.rolling()`** និងប្រើ `pd.merge_asof(..., direction="backward")` ដើម្បីការពារ **Look-ahead Data Leakage**។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង `df.groupby("dept")["salary"].agg("mean")` និង `df.groupby("dept")["salary"].transform("mean")` ទាំងទ្រង់ទ្រាយលទ្ធផល (Shape) និងការប្រើប្រាស់ជាក់ស្តែងក្នុង Feature Engineering។
2. ហេតុអ្វីបានជាការបម្លែងជួរឈរអក្សរដែលមានតម្លៃដដែលៗតិច (Low Cardinality ឧ. ប្រទេស ២០ ក្នុងចំណោម $1,000,000$ ជួរដេក) ទៅជា `dtype="category"` សន្សំ RAM បានច្រើនណាស់? ផ្ទុយទៅវិញ តើគួរប្រើ `category` សម្រាប់ជួរឈរ `user_uuid` (តម្លៃខុសគ្នាទាំង $1,000,000$ ជួរដេក) ដែរឬទេ? ពន្យល់មូលហេតុ។
3. ពន្យល់ពីភាពខុសគ្នារវាង `.loc[0:5]` និង `.iloc[0:5]` លើ DataFrame ដែលមានសន្ទស្សន៍លេខគត់ `[0, 1, 2, 3, 4, 5, 6]`។ តើមួយណាត្រឡប់ $6$ ជួរដេក និងមួយណាត្រឡប់ $5$ ជួរដេក?
4. នៅក្នុងបញ្ហាព្យាករណ៍ការលក់ប្រចាំថ្ងៃ (Time-Series Forecasting) ហេតុអ្វីបានជាការសរសេរ `df["ma7"] = df["sales"].rolling(7).mean()` ដើម្បីទស្សន៍ទាយ `df["sales"]` នៅថ្ងៃដដែលនោះ បង្កឱ្យមាន **Look-ahead Data Leakage**?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Chained Indexing Bug & ល្បឿនយឺតនៃ `iterrows()`)៖** និស្សិតម្នាក់ចង់បញ្ចុះតម្លៃ $10\%$ សម្រាប់ទំនិញទាំងអស់ក្នុងក្រុម `"Books"` ប៉ុន្តែកូដទី ១ លោត `SettingWithCopyWarning` (ហើយមិនកែតារាងដើមក្នុង CoW mode) ចំណែកកូដទី ២ ដំណើរការយឺតខ្លាំងលើ $500,000$ ជួរដេក៖

```python
import pandas as pd

df = pd.DataFrame({"category": ["Books", "Tech", "Books"], "price": [20.0, 100.0, 15.0]})

# វិធីទី ១ (Chained Indexing Bug)
df[df["category"] == "Books"]["price"] = df[df["category"] == "Books"]["price"] * 0.9

# វិធីទី ២ (Slow Loop)
for idx, row in df.iterrows():
    if row["category"] == "Books":
        df.at[idx, "price"] = row["price"] * 0.9
```

* **សំណួរ៖** ហេតុអ្វីបានជាវិធីទី ១ មានបញ្ហា និងវិធីទី ២ យឺតខ្លាំង? ចូរសរសេរកូដ Vectorized តែ $1$ បន្ទាត់ដែលត្រឹមត្រូវ និងលឿនបំផុត (ប្រើ `.loc` ឬ `np.where`)។

**ករណីទី ២ (Many-to-Many Merge Row Explosion)៖** វិស្វករម្នាក់ភ្ជាប់តារាង `orders` ($3$ ជួរដេក មានផលបូកចំណូល $\$300$) ជាមួយតារាង `customers` ដែលមាន `customer_id = 1` ស្ទួនគ្នា $2$ ដងដោយអចេតនា។ ក្រោយ `pd.merge()` ចំនួនជួរដេកកើនឡើង ហើយផលបូកចំណូលសរុបកើនខុសពីការពិតទៅជា $\$500$!

```python
import pandas as pd

orders = pd.DataFrame({"order_id": [1, 2, 3], "customer_id": [1, 1, 2], "amount": [100, 100, 100]})
customers = pd.DataFrame({"customer_id": [1, 1, 2], "city": ["PP", "SR", "BB"]})

merged = pd.merge(orders, customers, on="customer_id", how="left")
print(f"Row count: {len(merged)} | Total Revenue: ${merged['amount'].sum()}")  # 5 rows, $500 (ខុស!)
```

* **សំណួរ៖** តើត្រូវបន្ថែមប៉ារ៉ាម៉ែត្រអ្វីក្នុង `pd.merge(...)` ដើម្បីចាប់កំហុសនេះភ្លាមៗដោយស្វ័យប្រវត្តិ និងត្រូវសម្អាតតារាង `customers` យ៉ាងដូចម្តេចមុនពេល Merge?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Group-wise Z-Score Normalization & Anomaly Detection ដោយ Method Chaining)៖**
   * បង្កើត `DataFrame` នៃប្រតិបត្តិការធនាគារចំនួន $1,000$ ជួរដេក ដែលមានជួរឈរ `user_id` ($20$ នាក់), `merchant_type` (`"Grocery"`, `"Electronics"`, `"Travel"`) និង `amount` (លេខវិជ្ជមាន រួមមានប្រតិបត្តិការធំខុសប្រក្រតីខ្លះ)។
   * ប្រើ **Method Chaining** និង **`groupby("merchant_type")["amount"].transform(...)`** ដើម្បីគណនា `group_mean`, `group_std`, `z_score` តាមក្រុមអាជីវកម្មនីមួយៗ រួចចម្រាញ់រកប្រតិបត្តិការសង្ស័យ (Anomalies) ដែលមាន `z_score > 3.0`។
2. **លំហាត់ទី ២ (Point-in-Time Join ដោយ `pd.merge_asof` សម្រាប់ AI Trading / Pricing)៖**
   * បង្កើតតារាង `trades` (ពេលវេលាទិញលក់៖ `09:00:05`, `09:00:18`, `09:00:35`) និងតារាង `quotes` (តម្លៃទីផ្សារ៖ `09:00:00 -> $100`, `09:00:10 -> $102`, `09:00:25 -> $105`)។
   * ប្រើ **`pd.merge_asof(..., on="timestamp", direction="backward")`** ដើម្បីភ្ជាប់តម្លៃទីផ្សារចុងក្រោយបំផុតដែលមាន **មុន ឬស្មើ** ពេលវេលាប្រតិបត្តិការនីមួយៗ (ធានាគ្មាន Look-ahead Leakage) រួចផ្ទៀងផ្ទាត់លទ្ធផល។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **`.agg("mean")`** បង្រួមទិន្នន័យឱ្យសល់ត្រឹម $1$ ជួរដេកក្នុង $1$ ក្រុម (`Shape = (num_depts,)`) សម្រាប់សង្ខេបរបាយការណ៍។ ចំណែក **`.transform("mean")`** ផ្សាយ (Broadcast) មធ្យមភាគនៃក្រុមនីមួយៗត្រឡប់ទៅគ្រប់ជួរដេកដើមវិញ (`Shape = (len(df),)`) ដែលអនុញ្ញាតឱ្យភ្ជាប់ជាជួរឈរថ្មីក្នុង `df` ដោយផ្ទាល់ (ឧ. គណនាគម្លាតប្រាក់ខែបុគ្គលិកធៀបនឹងមធ្យមភាគផ្នែក)។
2. សម្រាប់ជួរឈរ Low Cardinality (`20` ប្រទេសក្នុង $10^6$ ជួរដេក), `category` ផ្ទុកឈ្មោះប្រទេសតែ $20$ ដងក្នុងតារាងវចនានុក្រម រួចផ្ទុកលេខកូដ `int8` ($1\text{ byte}$) សម្រាប់ $10^6$ ជួរដេក (ប្រើ RAM ត្រឹម $\approx 1\text{ MB}$ ធៀបនឹង $\approx 60\text{ MB}$ នៃ `object`)។ **មិនគួរប្រើ `category` សម្រាប់ `user_uuid` ទេ** ព្រោះគ្រប់តម្លៃខុសគ្នាទាំងអស់ (High Cardinality) ដែលធ្វើឱ្យវចនានុក្រមត្រូវផ្ទុកអក្សរទាំង $10^6$ ដដែល បូកបន្ថែមអារ៉េលេខកូដ `int32` ធ្វើឱ្យស៊ី RAM **ច្រើនជាងដើម**!
3. `.loc[0:5]` ប្រើ Label-based slicing ដែល **រាប់បញ្ចូលទាំងចុង `5`** $\implies$ ត្រឡប់ **$6$ ជួរដេក** (`0, 1, 2, 3, 4, 5`)។ ចំណែក `.iloc[0:5]` ប្រើ Position-based slicing ដែល **មិនរាប់បញ្ចូល `5`** $\implies$ ត្រឡប់ **$5$ ជួរដេក** (`0, 1, 2, 3, 4`)។
4. `df["sales"].rolling(7).mean()` ត្រង់ថ្ងៃទី $t$ គណនាមធ្យមភាគនៃថ្ងៃ $\{t-6, t-5, \dots, t-1, \mathbf{t}\}$ ដែល **រួមបញ្ចូលតម្លៃគោលដៅ `sales[t]` ខ្លួនឯង**។ នៅពេលដាក់ឱ្យម៉ូដែលប្រើពិតប្រាកដ យើងមិនទាន់ដឹង `sales[t]` ឡើយ ដូច្នេះវាជា **Look-ahead Data Leakage** (ត្រូវសរសេរ `df["sales"].shift(1).rolling(7).mean()`)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** វិធីទី ១ (`df[...]["price"] = ...`) ជា Chained Indexing ដែលអាចកែប្រែលើច្បាប់ចម្លងបណ្តោះអាសន្ន ហើយវិធីទី ២ (`iterrows()`) បង្កើត Pandas `Series` ថ្មីរាប់សែនដងក្នុង Python Loop យឺតខ្លាំង។
   * **កូដកែសម្រួល (Vectorized)៖** `df.loc[df["category"] == "Books", "price"] *= 0.9` (ឬប្រើ `df = df.assign(price=lambda d: np.where(d["category"] == "Books", d["price"] * 0.9, d["price"]))`)។
2. **ករណីទី ២៖** បន្ថែម **`validate="many_to_one"`** ក្នុង `pd.merge(...)` ដើម្បីឱ្យ Pandas បោះ `MergeError` ភ្លាមៗ។ មុនពេល Merge ត្រូវសម្អាតជួរស្ទួននៃតារាងខាងស្តាំដោយ `customers_clean = customers.drop_duplicates(subset=["customer_id"], keep="last")`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import pandas as pd

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Group-wise Z-Score Anomaly Detection (Method Chaining) ---
rng = np.random.default_rng(42)
N = 1_000
tx_df = pd.DataFrame({
    "user_id": rng.integers(1, 21, size=N),
    "merchant_type": rng.choice(["Grocery", "Electronics", "Travel"], size=N),
    "amount": rng.lognormal(mean=3.5, sigma=0.6, size=N),
})
# បញ្ចូលប្រតិបត្តិការធំខុសប្រក្រតី (Anomalies) ៣ ករណី
tx_df.loc[[10, 250, 777], "amount"] *= 12.0

anomalies = (
    tx_df
    .assign(
        group_mean=lambda d: d.groupby("merchant_type")["amount"].transform("mean"),
        group_std=lambda d: d.groupby("merchant_type")["amount"].transform("std"),
        z_score=lambda d: (d["amount"] - d["group_mean"]) / d["group_std"],
    )
    .query("z_score > 3.0")
    .sort_values("z_score", ascending=False)
)

print("=== Lab 1: Group-wise Z-Score Anomalies (z_score > 3.0) ===")
print(f"Total Anomalies Detected: {len(anomalies)}")
print(anomalies[["user_id", "merchant_type", "amount", "group_mean", "z_score"]].head(5).round(2).to_string(index=False))

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Point-in-Time Join ដោយ pd.merge_asof ---
trades = pd.DataFrame({
    "timestamp": pd.to_datetime(["2026-01-01 09:00:05", "2026-01-01 09:00:18", "2026-01-01 09:00:35"]),
    "trade_id": ["T1", "T2", "T3"],
    "qty": [10, 25, 15],
})
quotes = pd.DataFrame({
    "timestamp": pd.to_datetime(["2026-01-01 09:00:00", "2026-01-01 09:00:10", "2026-01-01 09:00:25"]),
    "market_price": [100.0, 102.0, 105.0],
})

# merge_asof ទាមទារឱ្យតារាងទាំងពីរត្រូវបានតម្រៀបតាមជួរឈរ timestamp ពីតូចទៅធំជាមុន
matched_trades = pd.merge_asof(
    trades.sort_values("timestamp"),
    quotes.sort_values("timestamp"),
    on="timestamp",
    direction="backward",  # យកតែតម្លៃទីផ្សារមុន ឬស្មើពេលវេលាប្រតិបត្តិការ (គ្មាន Look-ahead Leakage)
)

print("\n=== Lab 2: Point-in-Time Join via pd.merge_asof (direction='backward') ===")
print(matched_trades.to_string(index=False))
```