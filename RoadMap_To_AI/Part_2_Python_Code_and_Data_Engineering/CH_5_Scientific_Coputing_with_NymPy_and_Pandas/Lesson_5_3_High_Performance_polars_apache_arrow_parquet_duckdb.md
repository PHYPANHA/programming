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

### មេរៀនទី ៥.៣៖ វិស្វកម្មទិន្នន័យខ្នាតធំល្បឿនលឿនជាមួយ Polars, Apache Arrow, Parquet និង DuckDB
*(High-Performance Data Engineering with Polars, Apache Arrow, Parquet, and DuckDB)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Polars**, **PyArrow**, **DuckDB**, NumPy

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីស្ថាបត្យកម្មទិន្នន័យទំនើបតាមជួរឈរ (Columnar Architecture)** នៃ **Apache Arrow** (In-Memory Zero-Copy) និង **Apache Parquet** (On-Disk Compression, Row Groups, Metadata) ព្រមទាំងហេតុផលដែលវិស្វករ AI ជំនួសឯកសារ CSV ដោយ Parquet ក្នុងផលិតកម្ម។
2. **ប្រើប្រាស់ Polars Expressions API និង Lazy Execution (`LazyFrame`)** ដើម្បីសរសេរបំពង់ទិន្នន័យល្បឿនលឿនដែលប្រើប្រាស់គ្រប់ CPU Cores (Multi-threaded Rust + SIMD), អនុវត្ត **Predicate / Projection Pushdown** និងដំណើរការទិន្នន័យធំជាង RAM តាមរយៈ **Streaming Engine**។
3. **សរសេរការបំប្លែងទិន្នន័យកម្រិតខ្ពស់ក្នុង Polars** ដោយប្រើ `select`, `with_columns`, `filter`, `group_by`, `when().then().otherwise()` និង **Window Functions (`.over()`)** ដើម្បីបង្កើត ML Features ដោយមិនប្រើ Python UDFs យឺតៗ។
4. **ប្រើប្រាស់ DuckDB (In-Process OLAP SQL Engine)** ដើម្បីសរសេរ SQL វិភាគដោយផ្ទាល់លើឯកសារ Parquet និងភ្ជាប់ទិន្នន័យ **Zero-Copy** ទៅវិញទៅមករវាង DuckDB, Polars, PyArrow និង PyTorch។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

ទោះបីជា **Pandas** (មេរៀនទី ៥.២) ងាយស្រួលប្រើសម្រាប់ទិន្នន័យខ្នាតតូចទៅមធ្យម ($< 1\text{ GB}$) ក៏ដោយ ប៉ុន្តែនៅពេលទិន្នន័យហ្វឹកហាត់ AI ឬទិន្នន័យប្រតិបត្តិការកើនដល់ $5\text{ GB}$ – $100\text{ GB}$ លើម៉ាស៊ីនតែមួយ Pandas ជួបដែនកំណត់ស្នូល $3$៖
1. **Single-Threaded Execution៖** ប្រមាណវិធីភាគច្រើនរត់លើ CPU Core តែ $1$ ប៉ុណ្ណោះ (ទុក Cores ផ្សេងទៀតឱ្យទំនេរ)។
2. **Eager Execution (គ្មាន Query Optimizer)៖** អនុវត្តបន្ទាត់កូដម្តងមួយជំហាន ដោយបង្កើតតារាងកណ្តាលធំៗក្នុង RAM ជារឿយៗ (ត្រូវការ RAM $5\times$ ដល់ $10\times$ នៃទំហំឯកសារ)។
3. **CSV Overhead៖** ការអានឯកសារ CSV ត្រូវបំប្លែងអក្សរទៅជាលេខ (Parsing) គ្រប់ជួរឈរ និងគ្រប់ជួរដេកឡើងវិញរៀងរាល់ដង។

ដើម្បីដោះស្រាយបញ្ហាទាំងនេះ ប្រព័ន្ធវិស្វកម្មទិន្នន័យទំនើប (**Modern Data Stack**) ប្រើប្រាស់សសរស្តម្ភទាំង $4$ គឺ **Apache Arrow**, **Apache Parquet**, **Polars** និង **DuckDB**។

---

### ២.១ Apache Arrow និង Apache Parquet (Columnar Memory & Storage)

#### ១. Row-Oriented (CSV / JSON) ធៀបនឹង Column-Oriented (Arrow / Parquet)
* **Row-Oriented (CSV)៖** រក្សាទុកទិន្នន័យតាមជួរដេកជាប់គ្នា។ ប្រសិនបើតារាងមាន $100$ ជួរឈរ ប៉ុន្តែយើងចង់គណនាមធ្យមភាគតែជួរឈរ `price` ($1$ ជួរឈរ) កុំព្យូទ័រត្រូវបង្ខំចិត្តអានទាំង $100$ ជួរឈរពី Disk!
* **Column-Oriented (Parquet / Arrow)៖** រក្សាទុកទិន្នន័យនៃ **ជួរឈរតែមួយជាប់គ្នា**។
  * **អត្ថប្រយោជន៍ទី ១ (Projection Pushdown)៖** បើត្រូវការតែ $2$ ជួរឈរក្នុងចំណោម $100$ ជួរឈរ វាអានតែ $2$ ជួរឈរនោះពី Disk (កាត់បន្ថយ Disk I/O បាន $98\%$)។
  * **អត្ថប្រយោជន៍ទី ២ (High Compression)៖** ទិន្នន័យក្នុងជួរឈរតែមួយមានប្រភេទដូចគ្នា និងតម្លៃស្រដៀងគ្នា ធ្វើឱ្យក្បួនបង្រួម (Snappy, Zstd, Dictionary Encoding, Run-Length Encoding) អាចបង្រួមឯកសារ Parquet ឱ្យតូចជាង CSV ពី **$5\times$ ដល់ $10\times$**!
  * **អត្ថប្រយោជន៍ទី ៣ (Predicate Pushdown តាម Row Group Statistics)៖** ឯកសារ Parquet រក្សាទុក Metadata (`min`, `max`, `null_count`) សម្រាប់ប្លុកជួរដេកនីមួយៗ (Row Groups)។ ប្រសិនបើយើងស្វែងរក `year == 2026` ហើយ Row Group មួយមាន `max(year) = 2024` នោះ Parquet នឹង **រំលង (Skip)** ប្លុកនោះចោលទាំងស្រុងដោយមិនចាំបាច់អាន!

#### ២. Apache Arrow៖ ស្តង់ដារ Zero-Copy In-Memory Format
**Apache Arrow** កំណត់ទម្រង់ផ្ទុកទិន្នន័យតាមជួរឈរក្នុង RAM ជាស្តង់ដារអន្តរជាតិ។ ដោយសារ **Polars**, **DuckDB**, **PyArrow**, **Hugging Face `datasets`** និង **Pandas 2.x** សុទ្ធតែស្គាល់ទម្រង់ Arrow ដូចគ្នា ពួកវាអាចបញ្ជូនទិន្នន័យរាប់ Gigabyte ឱ្យគ្នាទៅវិញទៅមកដោយ **Zero-Copy** (គ្រាន់តែផ្ទេរអាសយដ្ឋាន Memory Pointer ក្នុងពេល $O(1)$ ដោយមិនចម្លងទិន្នន័យឡើងវិញឡើយ)។

| លក្ខណៈប្រៀបធៀប | CSV (Text Row-Based) | Apache Parquet (Binary Columnar) |
| :--- | :---: | :---: |
| **ទំហំឯកសារលើ Disk** | ធំខ្លាំង ($1\times$) | តូចខ្លាំង ($5\times$–$10\times$ តូចជាង CSV) |
| **រក្សាទុក Schema / Data Types?** | **ទេ** (ត្រូវ Parse ឡើងវិញរៀងរាល់ដង) | **បាទ/ចាស** (`int32`, `float32`, `datetime`, `category`) |
| **ល្បឿនអានជួរឈរខ្លះ (Column Pruning)** | យឺត (ត្រូវអានគ្រប់ជួរឈរ) | **លឿនបំផុត** (អានតែជួរឈរដែលត្រូវការ) |
| **ការគាំទ្រក្នុង AI/ML Production** | ប្រើតែសម្រាប់ទិន្នន័យតូចៗ | **ស្តង់ដារឧស្សាហកម្ម** (Data Lakes, Hugging Face Hub) |

---

### ២.២ ស្ថាបត្យកម្ម Polars៖ Rust, Multi-Threading, Lazy Execution និង Streaming

**Polars** គឺជាបណ្ណាល័យ DataFrame ជំនាន់ថ្មីដែលសរសេរជាភាសា **Rust** នៅលើស្នូល **Apache Arrow**។ វាលឿនជាង Pandas ពី **$10\times$ ដល់ $100\times$** ដោយសារគោលការណ៍ស្ថាបត្យកម្ម $3$៖

1. **Embarrassingly Parallel (Multi-Threaded & SIMD)៖** គ្មាន Python GIL ទេ! គ្រប់ Expressions ក្នុង `.select([...])` ឬ `.with_columns([...])` និងការធ្វើ `group_by` / `join` ត្រូវបានបែងចែកឱ្យរត់ស្របគ្នាលើ **គ្រប់ CPU Cores ទាំងអស់** ដោយស្វ័យប្រវត្តិ។
2. **Lazy Execution (`LazyFrame`) & Query Optimizer៖**
   * **Eager Mode (`pl.read_parquet` $\to$ `DataFrame`)៖** អនុវត្តភ្លាមៗដូច Pandas។
   * **Lazy Mode (`pl.scan_parquet` $\to$ `LazyFrame`)៖** មិនទាន់អានទិន្នន័យពី Disk ទេ ពោលគឺវាកសាង **Logical Execution Plan** សិន។ នៅពេលហៅ **`.collect()`** កម្មវិធី **Query Optimizer** របស់ Polars នឹងកែលម្អផែនការដោយស្វ័យប្រវត្តិ (ឧ. រុញ `.filter()` ទៅមុខបំផុតហៅថា **Predicate Pushdown** និងអានតែជួរឈរដែលប្រើហៅថា **Projection Pushdown**) មុននឹងដំណើរការ!
3. **Out-of-Core Streaming Engine៖** ប្រសិនបើឯកសារ Parquet មានទំហំ $50\text{ GB}$ ប៉ុន្តែម៉ាស៊ីនមាន RAM ត្រឹម $16\text{ GB}$ យើងគ្រាន់តែហៅ **`.collect(engine="streaming")`** (ឬ `.sink_parquet("out.parquet")`) ដើម្បីឱ្យ Polars ដំណើរការទិន្នន័យម្តងមួយបាច់ (Chunk-by-Chunk) ដោយមិនគាំង Out-of-Memory (OOM) ឡើយ!

```
  pl.scan_parquet("10GB_data.parquet")   [មិនទាន់អាន Disk ទេ!]
        │
        ▼  .filter(pl.col("year") == 2026)
        ▼  .group_by("province").agg(pl.col("sales").sum())
        │
        ▼  .collect() ──► [Query Optimizer: អានតែ 2 ជួរឈរ + រំលង Row Groups ឆ្នាំចាស់ៗ!]
        │
        ▼  លទ្ធផល DataFrame (រត់ Multi-threaded Rust លឿនបំផុត!)
```

---

### ២.៣ Polars Expressions API (No Index, Contexts & Window Functions)

ភាពខុសគ្នាដ៏ធំមួយនៃ Polars ធៀបនឹង Pandas គឺ **Polars គ្មាន Row Index ទេ** (គ្រប់ជួរឈរទាំងអស់សុទ្ធតែជាទិន្នន័យធម្មតា គ្មានភាពស្មុគស្មាញនៃ `reset_index()` ឬ `MultiIndex` ឡើយ)។ ការសរសេរកូដ Polars ផ្អែកលើ **Contexts** និង **Expressions (`pl.col(...)`)**៖

* **Contexts ទាំង ៤៖**
  1. **`.select([...])`៖** ជ្រើសរើស ឬបង្កើតជួរឈរថ្មី (ទម្លាក់ជួរឈរចាស់ដែលមិនបានរាប់បញ្ចូល)។
  2. **`.with_columns([...])`៖** បន្ថែម ឬកែប្រែជួរឈរថ្មី **ដោយរក្សាទុកជួរឈរចាស់ទាំងអស់** (ដូច `.assign()` ក្នុង Pandas តែរត់ស្របគ្នាលើគ្រប់ Cores)។
  3. **`.filter(...)`៖** ចម្រាញ់ជួរដេកតាមលក្ខខណ្ឌ។
  4. **`.group_by(...).agg([...])`៖** បូកសង្ខេបតាមក្រុម។
* **Window Functions (`.over("group_col")`)៖** ជាសមមូលដ៏មានឥទ្ធិពលនៃ `groupby().transform()` ក្នុង Pandas។ វាអនុញ្ញាតឱ្យគណនាស្ថិតិតាមក្រុមដោយ **រក្សាចំនួនជួរដេកដើម** នៅក្នុង `.with_columns()` តែ $1$ បន្ទាត់!
  * *ឧទាហរណ៍ Z-Score តាមក្រុម៖* `((pl.col("amount") - pl.col("amount").mean()) / pl.col("amount").std()).over("category").alias("z_score")`
* **Conditional Logic៖** `pl.when(cond1).then(val1).when(cond2).then(val2).otherwise(default)` (សមមូល Vectorized Rust នៃ `np.select` / `if-elif-else`)។

---

### ២.៤ DuckDB (In-Process OLAP SQL Engine) និងតារាងប្រៀបធៀប

**DuckDB** ត្រូវបានគេស្គាល់ថាជា **"SQLite សម្រាប់វិទ្យាសាស្ត្រទិន្នន័យ (In-Process Analytical / OLAP Database)"**៖
* **គ្មាន Server (Serverless / Embedded)៖** មិនបាច់តំឡើង PostgreSQL ឬ Spark Cluster ទេ គ្រាន់តែ `pip install duckdb` ហើយរត់ផ្ទាល់ក្នុង Python Process តែម្តង។
* **Direct Parquet & Zero-Copy SQL៖** DuckDB អាចសរសេរ SQL (`SELECT ... FROM 'data/*.parquet'`) អានឯកសារ Parquet ឬ **Query ដោយផ្ទាល់លើអថេរ Polars/Pandas DataFrame ក្នុង Python** ដោយគ្មានការចម្លងអង្គចងចាំ (Zero-Copy Arrow) ហើយត្រឡប់លទ្ធផលជា Polars (`.pl()`), Pandas (`.df()`) ឬ PyArrow (`.arrow()`)!

#### តារាងប្រៀបធៀប Pandas, Polars និង DuckDB សម្រាប់វិស្វកម្ម AI

| លក្ខណៈវិនិច្ឆ័យ | Pandas 2.x | Polars | DuckDB |
| :--- | :---: | :---: | :---: |
| **ភាសាស្នូល (Core Engine)** | Python / Cython / NumPy | **Rust + Apache Arrow** | **C++ Vectorized OLAP** |
| **ភាសាសរសេរ API** | Python DataFrame API | Python Expressions API | **SQL (ANSI SQL + Extensions)** |
| **Multi-Threading (CPU Cores)** | ភាគច្រើន Single-Core | **Full Multi-Core Parallel** | **Full Multi-Core Parallel** |
| **Query Optimization (Lazy)** | ទេ (Eager Only) | **បាទ/ចាស (`LazyFrame`)** | **បាទ/ចាស (SQL Optimizer)** |
| **ទិន្នន័យធំជាង RAM (Out-of-Core)** | លំបាក (ងាយ OOM) | **ល្អ (`streaming` / `sink_parquet`)** | **ល្អបំផុត (Automatic Disk Spilling)** |
| **ពេលណាគួរប្រើ?** | Prototyping តូចៗ, ភ្ជាប់ Scikit-Learn ចាស់ៗ | **ETL / Feature Engineering ខ្នាតធំ** | **SQL Analytics, Complex Joins លើ Parquet** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install polars duckdb pyarrow`)*

### ៣.១ ការប្រៀបធៀប CSV ធៀបនឹង Parquet និង Polars Lazy Execution (`scan_parquet` + `.explain()`)

```python
import tempfile
import time
from pathlib import Path
import numpy as np
import polars as pl

# ១. បង្កើតទិន្នន័យសប្បនិម្មិត 500,000 ជួរដេក រួចរក្សាទុកជា CSV និង Parquet ដើម្បីប្រៀបធៀប
rng = np.random.default_rng(42)
N = 500_000
df = pl.DataFrame({
    "tx_id": np.arange(N, dtype=np.int32),
    "year": rng.choice([2023, 2024, 2025, 2026], size=N).astype(np.int16),
    "province": rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"], size=N),
    "category": rng.choice(["Electronics", "Food", "Clothing", "Books"], size=N),
    "amount": rng.uniform(5.0, 500.0, size=N).astype(np.float32),
    "qty": rng.integers(1, 10, size=N, dtype=np.int16),
})

with tempfile.TemporaryDirectory() as tmpdir:
    csv_path = Path(tmpdir) / "transactions.csv"
    pq_path = Path(tmpdir) / "transactions.parquet"

    df.write_csv(csv_path)
    df.write_parquet(pq_path, compression="zstd")

    csv_mb = csv_path.stat().st_size / (1024 ** 2)
    pq_mb = pq_path.stat().st_size / (1024 ** 2)

    # ២. វាស់ល្បឿនអាន និងបូកសង្ខេប៖ CSV Eager vs Parquet Lazy (Predicate + Projection Pushdown)
    t0 = time.perf_counter()
    res_csv = (
        pl.read_csv(csv_path)
        .filter(pl.col("year") == 2026)
        .group_by("province")
        .agg(pl.col("amount").sum().alias("total_rev"))
    )
    t_csv = (time.perf_counter() - t0) * 1000

    # Lazy Query Plan (មិនទាន់អាន Disk រហូតដល់ហៅ .collect())
    lazy_query = (
        pl.scan_parquet(pq_path)
        .filter(pl.col("year") == 2026)
        .group_by("province")
        .agg(pl.col("amount").sum().alias("total_rev"))
    )

    t0 = time.perf_counter()
    res_pq = lazy_query.collect()
    t_pq = (time.perf_counter() - t0) * 1000

    print("=== ១. CSV vs Parquet (500,000 rows, Zstd Compression) ===")
    print(f"File Size -> CSV: {csv_mb:.2f} MB | Parquet: {pq_mb:.2f} MB (តូចជាង {csv_mb / pq_mb:.1f} ដង!)")
    print(f"Query Time-> CSV Eager: {t_csv:.2f} ms | Parquet Lazy: {t_pq:.2f} ms (លឿនជាង {t_csv / t_pq:.1f} ដង!)")
    print("\n=== ២. Polars Optimized Query Plan (.explain()) ===")
    # សង្កេតមើល PROJECT 3/6 COLUMNS និង SELECTION (Predicate Pushdown)!
    print(lazy_query.explain())
```

---

### ៣.២ Polars Expressions API៖ Window Functions (`.over()`) និង `when().then().otherwise()`

```python
import polars as pl

orders = pl.DataFrame({
    "order_id": [1, 2, 3, 4, 5, 6],
    "category": ["Tech", "Tech", "Tech", "Food", "Food", "Food"],
    "amount": [500.0, None, 900.0, 20.0, 30.0, 100.0],
})

# សរសេរ ML Feature Engineering ទាំងអស់ក្នុង Pipeline តែមួយ (រត់ Multi-Threaded Parallel!)
features_df = (
    orders
    .with_columns(
        # ១. បំពេញ Null ដោយប្រើ Median នៃក្រុម category នីមួយៗតាម Window Function .over()
        pl.col("amount")
        .fill_null(pl.col("amount").median().over("category"))
        .alias("amount_clean")
    )
    .with_columns([
        # ២. គណនាមធ្យមភាគ និង Z-Score តាមក្រុម category (សមមូល groupby().transform() ក្នុង Pandas)
        pl.col("amount_clean").mean().over("category").alias("cat_mean"),
        (
            (pl.col("amount_clean") - pl.col("amount_clean").mean())
            / pl.col("amount_clean").std()
        ).over("category").alias("cat_z_score"),
        # ៣. Conditional Expression ជំនួស if/elif/else
        pl.when(pl.col("amount_clean") >= 600.0)
        .then(pl.lit("HIGH"))
        .when(pl.col("amount_clean") >= 50.0)
        .then(pl.lit("MEDIUM"))
        .otherwise(pl.lit("LOW"))
        .alias("order_tier"),
    ])
)

print("=== Polars Window Functions (.over) & Conditional Expressions ===")
print(features_df)
```

---

### ៣.៣ DuckDB In-Process SQL លើ Parquet និង Zero-Copy Interoperability ជាមួយ Polars

```python
import tempfile
from pathlib import Path
import duckdb
import polars as pl

# បង្កើតតារាងទិន្នន័យ Polars
sales_pl = pl.DataFrame({
    "user_id": [101, 102, 101, 103, 102, 101],
    "region": ["PP", "SR", "PP", "BB", "SR", "PP"],
    "amount": [120.0, 80.0, 250.0, 45.0, 190.0, 310.0],
})

# ១. DuckDB អាច Query ដោយផ្ទាល់លើអថេរ Polars DataFrame `sales_pl` ដោយ Zero-Copy!
sql_result_pl = duckdb.sql("""
    SELECT
        region,
        COUNT(*) AS tx_count,
        ROUND(SUM(amount), 2) AS total_sales,
        ROUND(AVG(amount), 2) AS avg_sales
    FROM sales_pl
    GROUP BY region
    ORDER BY total_sales DESC
""").pl()  # ត្រឡប់ជា Polars DataFrame ដោយ Zero-Copy Apache Arrow!

print("=== ១. DuckDB Zero-Copy SQL Directly on Polars DataFrame ===")
print(sql_result_pl)

# ២. DuckDB Query ដោយផ្ទាល់លើឯកសារ Parquet លើ Disk (ស្តង់ដារ Data Lake)
with tempfile.TemporaryDirectory() as tmpdir:
    pq_file = Path(tmpdir) / "sales.parquet"
    sales_pl.write_parquet(pq_file)

    top_users = duckdb.sql(f"""
        SELECT user_id, SUM(amount) AS lifetime_value
        FROM '{pq_file.as_posix()}'
        GROUP BY user_id
        HAVING SUM(amount) > 200
        ORDER BY lifetime_value DESC
    """).pl()

    print("\n=== ២. DuckDB Direct SQL Query on Parquet File ===")
    print(top_users)
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Apache Parquet** បង្រួមទំហំឯកសារតូចជាង CSV ពី $5\times$–$10\times$, រក្សា Data Types និងគាំទ្រ **Projection / Predicate Pushdown**។ **Apache Arrow** អនុញ្ញាតឱ្យប្តូរទិន្នន័យ **Zero-Copy** រវាង Polars, DuckDB, PyArrow និង PyTorch។
* **Polars** (ស្នូល Rust) រត់ **Multi-Threaded Parallel** លើគ្រប់ CPU Cores, ប្រើ **Lazy Execution (`scan_parquet` $\to$ `.collect()`)** ដើម្បីឱ្យ Query Optimizer កែលម្អផែនការគណនា និងគាំទ្រ **Streaming** សម្រាប់ទិន្នន័យធំជាង RAM។
* ក្នុង Polars ប្រើ **`.over("group_col")`** (Window Functions) សម្រាប់បង្កើត Group-level ML Features និងប្រើ **`pl.when().then().otherwise()`** ជំនួស `for` loop ឬ Python UDFs។
* **DuckDB** ជា Serverless OLAP SQL Engine ដែលអាចសរសេរ SQL វិភាគដោយផ្ទាល់លើឯកសារ Parquet និង Polars DataFrame ដោយ Zero-Copy។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីបច្ចេកទេសបង្កើនល្បឿនទាំង $2$ របស់ Polars Query Optimizer លើឯកសារ Parquet៖ **(ក) Projection Pushdown** និង **(ខ) Predicate Pushdown**។ ហេតុអ្វីបានជាបច្ចេកទេសទាំងពីរនេះដំណើរការបានល្អជាងនៅពេលប្រើ `pl.scan_parquet()` ធៀបនឹង `pl.read_parquet()`?
2. តើ **Zero-Copy Interoperability** នៃ Apache Arrow មានន័យយ៉ាងដូចម្តេច? ហេតុអ្វីបានជាវាសំខាន់នៅពេលយើងប្រើ DuckDB វិភាគទិន្នន័យ រួចបញ្ជូនបន្តទៅ Polars ឬ PyTorch?
3. ប្រៀបធៀបភាពខុសគ្នានៃការប្រើប្រាស់ `.group_by("cat").agg(pl.col("x").mean())` និង `.with_columns(pl.col("x").mean().over("cat"))` ក្នុង Polars។ តើមួយណាត្រូវនឹង `.transform()` ក្នុង Pandas?
4. នៅក្នុងសេណារីយ៉ូណាខ្លះដែលវិស្វករគួរជ្រើសរើសប្រើ **Polars** និងសេណារីយ៉ូណាខ្លះដែលគួរជ្រើសរើសប្រើ **DuckDB**?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Eager `read_parquet` ធ្វើឱ្យគាំង RAM លើទិន្នន័យធំជាង RAM)៖** វិស្វករម្នាក់មានឯកសារ Parquet ទំហំ $25\text{ GB}$ (មាន $80$ ជួរឈរ) លើម៉ាស៊ីន RAM $16\text{ GB}$ ហើយគាត់ចង់បូកសង្ខេបតែជួរឈរ `sales` តាម `region` សម្រាប់ឆ្នាំ `2026` ប៉ុន្តែកម្មវិធីគាំង **OOM (Out of Memory)** តាំងពីបន្ទាត់ទី ១៖

```python
import polars as pl

# កំហុស៖ ប្រើ Eager read_parquet អានទាំង 80 ជួរឈរ និងគ្រប់ឆ្នាំចូល RAM ភ្លាមៗ!
df = pl.read_parquet("huge_25gb_data.parquet")
res = df.filter(pl.col("year") == 2026).group_by("region").agg(pl.col("sales").sum())
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដនេះគាំង OOM? ចូរសរសេរកូដកែសម្រួលដោយប្រើ **Lazy API + Streaming Engine** ដើម្បីឱ្យរត់បានយ៉ាងរលូនលើម៉ាស៊ីន RAM $16\text{ GB}$។

**ករណីទី ២ (Python UDF `.map_elements()` បំផ្លាញល្បឿន Rust របស់ Polars)៖** និស្សិតម្នាក់ចង់គណនា `net_price = price * 0.9` បើ `price > 100` ពុំនោះទេទុកដដែល ប៉ុន្តែគាត់សរសេរដោយប្រើ `.map_elements(lambda ...)` ធ្វើឱ្យកូដ Polars រត់យឺតជាងមុន $50$ ដង និងបង្ហាញ `PolarsInefficientMapWarning`៖

```python
import polars as pl

df = pl.DataFrame({"price": [50.0, 120.0, 200.0, 80.0]})
df_slow = df.with_columns(
    pl.col("price").map_elements(lambda x: x * 0.9 if x > 100 else x, return_dtype=pl.Float64).alias("net_price")
)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `.map_elements()` យឺតខ្លាំងក្នុង Polars? ចូរសរសេរឡើងវិញដោយប្រើ Native Polars Expression (`pl.when().then().otherwise()`) ដែលរត់ក្នុង Rust Multi-threaded។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Polars Lazy Feature Engineering Pipeline ជាមួយ Window Functions)៖**
   * បង្កើត Polars `DataFrame` នៃទិន្នន័យការលក់ចំនួន $50,000$ ជួរដេក (`store_id` ពី $1$–$10$, `category` ពី `["Food", "Tech", "Home"]`, `price`, `qty`) រួចរក្សាទុកជាឯកសារ Parquet បណ្តោះអាសន្ន។
   * ប្រើ **`pl.scan_parquet(...)`** (LazyFrame) ដើម្បី៖
     1. បង្កើតជួរឈរ `revenue = price * qty`។
     2. បង្កើតជួរឈរ `store_avg_rev` (មធ្យមភាគ `revenue` តាម `store_id` ដោយប្រើ `.over("store_id")`)។
     3. បង្កើតជួរឈរ `is_above_store_avg` (`True` បើ `revenue > store_avg_rev`)។
     4. បូកសង្ខេបតាម `category` រកចំណូលសរុប និងអត្រាភាគរយនៃ `is_above_store_avg` រួចហៅ `.collect()`។
2. **លំហាត់ទី ២ (DuckDB + Polars Hybrid Analytics Pipeline)៖**
   * ប្រើឯកសារ Parquet ពីលំហាត់ទី $1$ រួចសរសេរ **DuckDB SQL Query** (ប្រើ Window Function `RANK() OVER (PARTITION BY category ORDER BY total_rev DESC)` ឬ `GROUP BY`) ដើម្បីស្វែងរក **ហាងកំពូលទាំង $2$ (Top-2 `store_id`)** ដែលរកចំណូលបានខ្ពស់ជាងគេបំផុតក្នុងក្រុម `category` នីមួយៗ រួចបម្លែងលទ្ធផលទៅជា Polars DataFrame (`.pl()`)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **(ក) Projection Pushdown** គឺជាការអានតែជួរឈរណាដែលពិតជាត្រូវការប្រើក្នុង Query ពីឯកសារ Parquet (មិនអានជួរឈរផ្សេងទៀតទេ)។ **(ខ) Predicate Pushdown** គឺជាការរុញលក្ខខណ្ឌ `filter` ទៅអនុវត្តផ្ទាល់ពេលកំពុងអាន Parquet ដើម្បីរំលង Row Groups ដែលមិនត្រូវលក្ខខណ្ឌតាមរយៈ Metadata (`min`/`max`)។ បច្ចេកទេសទាំងពីរនេះដំណើរការបានពេញលេញតែពេលប្រើ `pl.scan_parquet()` (Lazy) ព្រោះ `pl.read_parquet()` (Eager) បង្ខំឱ្យអានតារាងទាំងមូលចូល RAM មុនពេលដឹងពី `.filter()` ឬ `.select()` ខាងក្រោយ។
2. **Zero-Copy Interoperability** មានន័យថាប្រព័ន្ធពីរ (ឧ. DuckDB និង Polars) អាចចែករំលែកទិន្នន័យដដែលក្នុងអង្គចងចាំ RAM ដោយផ្ទេរតែ Memory Address (Arrow C Data Interface) មិនចាំបាច់ចម្លង Bytes ឬធ្វើ Serialization/Deserialization ឡើងវិញឡើយ។ វាសំខាន់ខ្លាំងព្រោះជួយសន្សំ RAM បាន $50\%$ និងលុបបំបាត់ពេលវេលាផ្ទេរទិន្នន័យរវាងដំណាក់កាល ETL និងការហ្វឹកហាត់ PyTorch។
3. `.group_by("cat").agg(...)` បង្រួមចំនួនជួរដេកមកត្រឹមចំនួនក្រុម (សមមូល `.agg()` ក្នុង Pandas) ចំណែក `.with_columns(pl.col("x").mean().over("cat"))` គណនាមធ្យមភាគតាមក្រុមហើយបញ្ចូលត្រឡប់ទៅគ្រប់ជួរដេកដើមវិញដោយ **រក្សាចំនួនជួរដេកដើមដដែល** (សមមូល `.groupby().transform()` ក្នុង Pandas)។
4. គួរប្រើ **Polars** នៅពេលសរសេរ Python Feature Engineering Pipelines ស្មុគស្មាញ (Expression Chaining, Time-Series, Modular Python Functions) និងគួរប្រើ **DuckDB** នៅពេលក្រុមការងារស្ទាត់ជំនាញ **SQL**, ត្រូវធ្វើ Complex Multi-Table Joins / Window Analytics លើឯកសារ Parquet ច្រើន (ឬ S3/Cloud) ឬត្រូវការ Automatic Disk Spilling។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Eager OOM)៖** `pl.read_parquet` ព្យាយាមពន្លា និងផ្ទុកទិន្នន័យទាំង $25\text{ GB}$ (គ្រប់ $80$ ជួរឈរ និងគ្រប់ឆ្នាំ) ចូលក្នុង RAM $16\text{ GB}$ ព្រមគ្នា។
   * **កូដកែសម្រួល (Lazy + Streaming)៖**
     ```python
     res = (
         pl.scan_parquet("huge_25gb_data.parquet")
         .filter(pl.col("year") == 2026)
         .group_by("region")
         .agg(pl.col("sales").sum())
         .collect(engine="streaming")
     )
     ```
2. **ករណីទី ២ (Slow `.map_elements()`)៖** `.map_elements()` បង្ខំឱ្យ Polars បម្លែងទិន្នន័យម្តងមួយធាតុពី Rust/Arrow ទៅជា Python Object ហើយរត់ក្នុង Python Interpreter ដែលជាប់ **GIL (Single-Threaded)** បាត់បង់ល្បឿន SIMD និង Multi-threading ទាំងអស់។
   * **កូដកែសម្រួល (Native Rust Expression)៖**
     ```python
     df_fast = df.with_columns(
         pl.when(pl.col("price") > 100.0)
         .then(pl.col("price") * 0.9)
         .otherwise(pl.col("price"))
         .alias("net_price")
     )
     ```

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import tempfile
from pathlib import Path
import duckdb
import numpy as np
import polars as pl

rng = np.random.default_rng(42)
N = 50_000
raw_sales = pl.DataFrame({
    "store_id": rng.integers(1, 11, size=N, dtype=np.int16),
    "category": rng.choice(["Food", "Tech", "Home"], size=N),
    "price": rng.uniform(10.0, 300.0, size=N).astype(np.float32),
    "qty": rng.integers(1, 6, size=N, dtype=np.int16),
})

with tempfile.TemporaryDirectory() as tmpdir:
    pq_path = Path(tmpdir) / "store_sales.parquet"
    raw_sales.write_parquet(pq_path)

    # --- ដំណោះស្រាយលំហាត់ទី ១៖ Polars Lazy Feature Engineering Pipeline ---
    lab1_res = (
        pl.scan_parquet(pq_path)
        .with_columns((pl.col("price") * pl.col("qty")).alias("revenue"))
        .with_columns(pl.col("revenue").mean().over("store_id").alias("store_avg_rev"))
        .with_columns((pl.col("revenue") > pl.col("store_avg_rev")).alias("is_above_store_avg"))
        .group_by("category")
        .agg([
            pl.col("revenue").sum().round(2).alias("total_revenue"),
            (pl.col("is_above_store_avg").mean() * 100).round(2).alias("pct_above_store_avg"),
        ])
        .sort("total_revenue", descending=True)
        .collect()
    )
    print("=== Lab 1: Polars Lazy Pipeline Result ===")
    print(lab1_res)

    # --- ដំណោះស្រាយលំហាត់ទី ២៖ DuckDB SQL Top-2 Stores per Category ---
    lab2_res = duckdb.sql(f"""
        WITH store_cat_rev AS (
            SELECT
                category,
                store_id,
                ROUND(SUM(price * qty), 2) AS total_rev
            FROM '{pq_path.as_posix()}'
            GROUP BY category, store_id
        ),
        ranked AS (
            SELECT
                category,
                store_id,
                total_rev,
                RANK() OVER (PARTITION BY category ORDER BY total_rev DESC) AS rnk
            FROM store_cat_rev
        )
        SELECT category, store_id, total_rev, rnk
        FROM ranked
        WHERE rnk <= 2
        ORDER BY category, rnk
    """).pl()

    print("\n=== Lab 2: DuckDB Top-2 Stores per Category (Zero-Copy -> Polars) ===")
    print(lab2_res)
```