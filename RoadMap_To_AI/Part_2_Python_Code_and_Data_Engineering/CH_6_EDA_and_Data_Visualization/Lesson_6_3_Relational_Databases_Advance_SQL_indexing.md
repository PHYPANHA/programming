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
## ជំពូកទី ៦៖ ការវិភាគទិន្នន័យបឋម (EDA), ការបង្ហាញទិន្នន័យជាក្រាហ្វ និងមូលដ្ឋានទិន្នន័យ SQL/Vector DBs (៣៥ ម៉ោង)

### មេរៀនទី ៦.៣៖ មូលដ្ឋានទិន្នន័យទំនាក់ទំនង និង SQL កម្រិតខ្ពស់សម្រាប់វិទ្យាសាស្ត្រទិន្នន័យ
*(Relational Databases & Advanced SQL: PostgreSQL / SQLite, Joins, CTEs, Window Functions, and Indexing)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **SQLite (`sqlite3`)**, **PostgreSQL** (Concepts & Syntax), Pandas, NumPy

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីស្ថាបត្យកម្មមូលដ្ឋានទិន្នន័យទំនាក់ទំនង (RDBMS)** រួមមាន Primary/Foreign Keys, លក្ខណៈសម្បត្តិ **ACID Transactions**, **OLTP vs. OLAP** និងភាពខុសគ្នារវាង **Normalization** (សម្រាប់ប្រព័ន្ធប្រតិបត្តិការ) និង **Denormalization** (សម្រាប់ ML Feature Tables)។
2. **សរសេរ SQL Queries កម្រិតខ្ពស់បានស្ទាត់ជំនាញ** ដោយយល់ច្បាស់ពី **លំដាប់ដំណើរការតក្កវិជ្ជានៃ SQL (Logical Execution Order)**, ប្រភេទ **Joins** (`INNER`, `LEFT`, `FULL`), ភាពខុសគ្នារវាង **`WHERE` និង `HAVING`**, **CTEs (`WITH`)** និង **Window Functions** (`ROW_NUMBER`, `RANK`, `LAG`, `LEAD`, Moving Averages គ្មាន Look-ahead Leakage)។
3. **វិភាគ និងបង្កើនល្បឿន SQL Queries** ដោយប្រើ **B-Tree Indexing** ($O(\log N)$ ធៀបនឹង Full Table Scan $O(N)$), Composite Indexes និងការអាន **Query Execution Plan (`EXPLAIN QUERY PLAN`)**។
4. **ការពារសុវត្ថិភាពប្រព័ន្ធ AI និង Database** តាមរយៈ **Parameterized Queries** ដើម្បីទប់ស្កាត់ការវាយប្រហារ **SQL Injection** និងអនុវត្តគោលការណ៍សុវត្ថិភាព (Read-Only Guardrails) សម្រាប់ **Text-to-SQL AI Agents**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងអង្គភាព និងក្រុមហ៊ុនបច្ចេកវិទ្យាពិតប្រាកដ ទិន្នន័យមិនស្ថិតនៅក្នុងឯកសារ CSV លើកុំព្យូទ័រផ្ទាល់ខ្លួនទេ ពោលគឺវាត្រូវបានរក្សាទុកក្នុង **មូលដ្ឋានទិន្នន័យទំនាក់ទំនង (Relational Database Management Systems — RDBMS)** ដូចជា **PostgreSQL**, **MySQL**, **SQL Server** ឬ **SQLite**។ វិស្វករ Machine Learning និង AI Agent ត្រូវប្រើប្រាស់ **SQL (Structured Query Language)** រៀងរាល់ថ្ងៃដើម្បី៖
1. ទាញយក និងចម្រាញ់ទិន្នន័យរាប់លានជួរដេកបង្កើតជា Training Datasets។
2. គណនា Lag/Rolling ML Features ដោយផ្ទាល់ក្នុង Database មុននឹងផ្ទេរមក Python។
3. រក្សាទុកប្រវត្តិសន្ទនា AI Agent (Chat History, Tool Logs) និងកសាង **Text-to-SQL AI Agents** ដែលបម្លែងសំណួរភាសាមនុស្សទៅជា SQL ដោយស្វ័យប្រវត្តិ។

---

### ២.១ ស្ថាបត្យកម្ម RDBMS៖ Keys, ACID, Normalization និង OLTP ធៀបនឹង OLAP

#### ១. គ្រឹះតារាងទំនាក់ទំនង (Relational Schema & Keys)
* **Primary Key (PK)៖** ជួរឈរ (ឬបន្សំជួរឈរ) ដែលកំណត់អត្តសញ្ញាណជួរដេកនីមួយៗដោយ **មិនស្ទួនគ្នា (Unique)** និង **មិនអាច `NULL` បាន** (ឧ. `user_id`, `order_id`)។
* **Foreign Key (FK)៖** ជួរឈរក្នុងតារាងកូនដែលយោងទៅកាន់ Primary Key នៃតារាងមេ ដើម្បីធានា **ភាពត្រឹមត្រូវនៃទំនាក់ទំនង (Referential Integrity)** — ការពារកុំឱ្យមាន `order` សម្រាប់ `user_id` ដែលគ្មានក្នុងប្រព័ន្ធ។

#### ២. លក្ខណៈសម្បត្តិ ACID នៃប្រតិបត្តិការ (Transactions)
រាល់ការសរសេរ ឬកែប្រែទិន្នន័យ (`INSERT`, `UPDATE`, `DELETE`) ត្រូវបានការពារដោយគោលការណ៍ **ACID**៖
* **Atomicity (ភាពមិនអាចបំបែកបាន)៖** ធ្វើទាំងអស់ ឬមិនធ្វើទាំងអស់ (All-or-Nothing — បើបរាជ័យពាក់កណ្តាល ត្រូវ `ROLLBACK` ត្រឡប់ក្រោយទាំងស្រុង ឧ. ការផ្ទេរប្រាក់ធនាគារ)។
* **Consistency (ភាពស៊ីសង្វាក់គ្នា)៖** Database តែងតែផ្លាស់ប្តូរពីស្ថានភាពត្រឹមត្រូវមួយទៅស្ថានភាពត្រឹមត្រូវមួយទៀត (គោរព Constraints ទាំងអស់)។
* **Isolation (ភាពដាច់ដោយឡែក)៖** ប្រតិបត្តិការច្រើនដែលរត់ស្របគ្នា (Concurrent Transactions) មិនជ្រៀតជ្រែកធ្វើឱ្យខូចទិន្នន័យគ្នាឡើយ។
* **Durability (ភាពស្ថិតស្ថេរ)៖** នៅពេល `COMMIT` ជោគជ័យ ទិន្នន័យត្រូវបានរក្សាទុកជាអចិន្ត្រៃយ៍លើ Disk ទោះដាច់ភ្លើងភ្លាមៗក៏ដោយ។

#### ៣. Normalization (OLTP) ធៀបនឹង Denormalization (OLAP / ML)

| លក្ខណៈវិនិច្ឆ័យ | OLTP (PostgreSQL / SQLite App DB) | OLAP / ML Feature Store (DuckDB / BigQuery / Parquet) |
| :--- | :--- | :--- |
| **គោលបំណងស្នូល** | ប្រតិបត្តិការប្រចាំថ្ងៃលឿនៗ (ចុះឈ្មោះ, ទិញទំនិញ, Chat Logs) | វិភាគទិន្នន័យខ្នាតធំ, EDA, ហ្វឹកហាត់ម៉ូដែល AI |
| **រចនាសម្ព័ន្ធតារាង** | **Normalized (3NF)** — បំបែកជាច្រើនតារាងដើម្បីកុំឱ្យស្ទួនទិន្នន័យ | **Denormalized (Wide Table)** — ភ្ជាប់ចូលគ្នាជាតារាងតែមួយសម្រាប់ ML |
| **ការសរសេរ/អាន** | `INSERT`/`UPDATE` ញឹកញាប់ តែម្តងប៉ុន្មានជួរដេក | `SELECT` អានរាប់លានជួរដេក តែមិនសូវ `UPDATE` |
| **របៀបផ្ទុកលើ Disk** | Row-Oriented (រហ័សពេលស្វែងរក $1$ ជួរតាម Primary Key) | Column-Oriented (រហ័សពេលគណនា `SUM`/`AVG` លើជួរឈរ) |

---

### ២.២ លំដាប់ដំណើរការតក្កវិជ្ជានៃ SQL (Logical Execution Order) និង Joins

កំហុសធំបំផុតពេលសរសេរ SQL គឺការគិតថា Database អនុវត្តកូដតាមលំដាប់ដែលយើងសរសេរ (`SELECT` មុនគេ)។ ការពិត Database អនុវត្តតាម **លំដាប់តក្កវិជ្ជាទាំង ៧** ខាងក្រោម៖

```
លំដាប់សរសេរ (Syntax Order):     SELECT -> FROM/JOIN -> WHERE -> GROUP BY -> HAVING -> ORDER BY -> LIMIT
                                  │
លំដាប់ដំណើរការពិត (Execution):   1. FROM & JOIN   (ផ្គុំតារាងប្រភព)
                                  2. WHERE         (ចម្រាញ់ជួរដេកឆៅ — មុន Group!)
                                  3. GROUP BY      (បែងចែកក្រុម)
                                  4. HAVING        (ចម្រាញ់ក្រុម — ក្រោយ Aggregation!)
                                  5. SELECT        (គណនា Expressions & Window Functions & Aliases)
                                  6. DISTINCT      (លុបជួរស្ទួន)
                                  7. ORDER BY -> LIMIT (តម្រៀប និងកំណត់ចំនួនជួរលទ្ធផល)
```

> **ហេតុផលសំខាន់នៃ Execution Order៖**
> 1. អ្នក **មិនអាច** ប្រើ Alias ដែលបង្កើតក្នុង `SELECT` (ឧ. `price * qty AS rev`) នៅក្នុង `WHERE rev > 100` បានទេ ព្រោះ `WHERE` រត់ **មុន** `SELECT`! (ប៉ុន្តែអាចប្រើក្នុង `ORDER BY` បាន ព្រោះ `ORDER BY` រត់ក្រោយ `SELECT`)។
> 2. **`WHERE`** ចម្រាញ់ជួរដេកមុនពេល `GROUP BY` (មិនអាចប្រើ `SUM()`/`COUNT()` ក្នុង `WHERE` បានទេ) ចំណែក **`HAVING`** ចម្រាញ់ក្រុមក្រោយពេល `GROUP BY` រួច (ប្រើ `HAVING COUNT(*) >= 5`)។

#### ប្រភេទ Joins ស្នូលទាំង ៤
* **`INNER JOIN`៖** យកតែជួរដេកដែលមាន Key ត្រូវគ្នាក្នុង **តារាងទាំងពីរ**។
* **`LEFT JOIN` (ប្រើញឹកញាប់បំផុតក្នុង ML)៖** រក្សាគ្រប់ជួរដេកទាំងអស់នៃតារាងខាងឆ្វេង ហើយភ្ជាប់ព័ត៌មានពីតារាងខាងស្តាំ (បើគ្មាន ដាក់ `NULL`)។
* **`FULL OUTER JOIN`៖** រក្សាគ្រប់ជួរដេកទាំងអស់ពីតារាងទាំងពីរ។
* **`CROSS JOIN`៖** ផលគុណ Cartesian គ្រប់គូទាំងអស់ ($N \times M$ ជួរដេក — ប្រើសម្រាប់បង្កើត Date-Store Grid តែត្រូវប្រយ័ត្នការផ្ទុះទំហំ)។

---

### ២.៣ Advanced Analytical SQL: CTEs (`WITH`) និង Window Functions (`OVER`)

#### ១. Common Table Expressions (CTEs — `WITH`)
**CTE** អនុញ្ញាតឱ្យយើងបំបែក SQL Query ស្មុគស្មាញទៅជាជំហានតូចៗដែលមានឈ្មោះច្បាស់លាស់ (ស្រដៀង Method Chaining ក្នុង Pandas/Polars) ជំនួសឱ្យការសរសេរ Nested Subqueries ច្រើនជាន់ដែលពិបាកអាន៖

```sql
WITH clean_orders AS (
    SELECT user_id, order_date, amount
    FROM orders
    WHERE status = 'completed'
),
user_totals AS (
    SELECT user_id, SUM(amount) AS total_spent
    FROM clean_orders
    GROUP BY user_id
)
SELECT * FROM user_totals WHERE total_spent > 500;
```

#### ២. Window Functions (`func() OVER (...)`) — ឧបករណ៍ស្នូលសម្រាប់ ML Feature Engineering ក្នុង SQL
ខុសពី `GROUP BY` ដែលបង្រួមជួរដេក **Window Functions** គណនាតម្លៃឆ្លងកាត់ក្រុមជួរដេក (`PARTITION BY`) តាមលំដាប់ (`ORDER BY`) ដោយ **រក្សាចំនួនជួរដេកដើមទាំងអស់** (ដូច `.transform()` ក្នុង Pandas និង `.over()` ក្នុង Polars)៖

```sql
<function>() OVER (
    PARTITION BY <group_column>
    ORDER BY <time_or_value_column>
    ROWS BETWEEN <start> AND <end>
)
```

| ក្រុម Window Function | អនុគមន៍សំខាន់ៗ | ការប្រើប្រាស់ជាក់ស្តែងក្នុង Data Science / ML |
| :--- | :--- | :--- |
| **Ranking** | `ROW_NUMBER()`, `RANK()`, `DENSE_RANK()` | ទាញយក **Top-$N$ ក្នុងក្រុមនីមួយៗ** (ឧ. Top-3 អតិថិជនតាមខេត្ត), លុបជួរស្ទួន (`rn = 1`) |
| **Offset (Lag/Lead)** | `LAG(col, 1)`, `LEAD(col, 1)` | បង្កើត Time-Series Lag Features, គណនា Month-over-Month (MoM) Growth |
| **Running / Rolling** | `SUM()`, `AVG()`, `COUNT()` ជាមួយ Frame Clause | **Leak-Free Moving Average:** `ROWS BETWEEN 3 PRECEDING AND 1 PRECEDING` (មិនរាប់ជួរដេកបច្ចុប្បន្ន!) |

* **ភាពខុសគ្នានៃ Ranking លើពិន្ទុស្មើគ្នា `[100, 90, 90, 80]`៖**
  * `ROW_NUMBER()` $\to$ `1, 2, 3, 4` (គ្មានលេខស្ទួនឡើយ)
  * `RANK()` $\to$ `1, 2, 2, 4` (រំលងលេខ `3`)
  * `DENSE_RANK()` $\to$ `1, 2, 2, 3` (មិនរំលងលេខទេ)

---

### ២.៤ B-Tree Indexing, Query Plans និងសុវត្ថិភាព SQL Injection សម្រាប់ AI Agents

#### ១. របៀបដំណើរការនៃ B-Tree Index ($O(N)$ vs. $O(\log N)$)
* **គ្មាន Index (Full Table Scan — $O(N)$)៖** Database ត្រូវអានត្រួតពិនិត្យគ្រប់ជួរដេកទាំងអស់ពីជួរទី $1$ ដល់ជួរទី $N$ (ប្រៀបដូចអានសៀវភៅ $1,000$ ទំព័រពីដើមដល់ចប់ដើម្បីរកពាក្យ $1$)។
* **មាន B-Tree Index ($O(\log N)$)៖** Database រក្សាទុករចនាសម្ព័ន្ធដើមឈើតម្រៀបតាមលំដាប់ (Balanced Search Tree) ដែលអនុញ្ញាតឱ្យរកឃើញទិន្នន័យក្នុងតារាង $10,000,000$ ជួរដេកដោយប្រើត្រឹមតែ $3$–$4$ Disk Reads ប៉ុណ្ណោះ!
* **Composite Index (Leftmost Prefix Rule)៖** ប្រសិនបើបង្កើត `CREATE INDEX idx_user_date ON orders(user_id, order_date);` នោះ Index នេះអាចប្រើបានសម្រាប់ `WHERE user_id = 5` និង `WHERE user_id = 5 AND order_date >= '2026-01-01'` ប៉ុន្តែ **មិនអាចប្រើប្រសិទ្ធភាពពេញលេញ** សម្រាប់ `WHERE order_date >= '2026-01-01'` តែឯងទេ (ព្រោះខ្វះជួរឈរខាងឆ្វេង `user_id`)។
* **ការថ្លឹងថ្លែង (Trade-off)៖** Index ធ្វើឱ្យ `SELECT` / `JOIN` លឿនខ្លាំង ប៉ុន្តែវាស៊ីទំហំ Disk បន្ថែម និងធ្វើឱ្យ `INSERT` / `UPDATE` យឺតជាងមុនបន្តិចព្រោះត្រូវកែតម្រូវដើមឈើ B-Tree តាមដែរ។

#### ២. សុវត្ថិភាព SQL Injection និង Text-to-SQL AI Agents
* **ហាមប្រើ Python f-string ដើម្បីភ្ជាប់អថេរចូល SQL ជាដាច់ខាត!**
  * ❌ គ្រោះថ្នាក់៖ `cursor.execute(f"SELECT * FROM users WHERE name = '{user_input}'")`
    *(បើអ្នកប្រើប្រាស់វាយ `' OR '1'='1' --` នោះ Query នឹងលេចធ្លាយទិន្នន័យអ្នកប្រើប្រាស់ទាំងអស់ ឬអាចលុបតារាងទាំងមូល!)*
  * ✅ សុវត្ថិភាព៖ ប្រើ **Parameterized Query** (`?` ក្នុង SQLite ឬ `%s` ក្នុង PostgreSQL `psycopg`)៖
    `cursor.execute("SELECT * FROM users WHERE name = ?", (user_input,))`
* **Guardrails សម្រាប់ Text-to-SQL AI Agents៖** នៅពេលអនុញ្ញាតឱ្យ LLM បង្កើត SQL Query ដោយស្វ័យប្រវត្តិ វិស្វករត្រូវដាក់ស្រទាប់ការពារ $3$ ជាន់៖ (១) ភ្ជាប់ដោយ **Read-Only Database User / Mode**, (២) កំណត់ **Query Timeout** និង **`LIMIT`** អតិបរមា និង (៣) ហាមឃាត់ពាក្យបញ្ជា DDL/DML (`DROP`, `DELETE`, `UPDATE`, `ALTER`)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(កូដទាំងអស់ដំណើរការផ្ទាល់ដោយប្រើ `sqlite3` ស្រាប់ក្នុង Python 3.10+ និង `pandas` / `numpy` ដោយមិនបាច់តំឡើង Database Server ខាងក្រៅឡើយ)*

### ៣.១ ការកសាង Relational Schema, ACID Transactions និង Safe Parameterized Queries

```python
import sqlite3
import pandas as pd

# បង្កើតមូលដ្ឋានទិន្នន័យ SQLite ក្នុង RAM (ឬប្តូរ ":memory:" ទៅជា "shop.db" ដើម្បីរក្សាលើ Disk)
conn = sqlite3.connect(":memory:")
conn.execute("PRAGMA foreign_keys = ON;")  # បើកការត្រួតពិនិត្យ Foreign Key ក្នុង SQLite

# ១. បង្កើតតារាង Normalized ជាមួយ Primary Key, Foreign Key និង CHECK Constraints
with conn:  # Context Manager អនុវត្ត COMMIT ស្វ័យប្រវត្តិបើជោគជ័យ ឬ ROLLBACK បើមាន Error (ACID!)
    conn.executescript("""
        CREATE TABLE users (
            user_id INTEGER PRIMARY KEY,
            full_name TEXT NOT NULL,
            region TEXT NOT NULL
        );

        CREATE TABLE orders (
            order_id INTEGER PRIMARY KEY,
            user_id INTEGER NOT NULL,
            order_date TEXT NOT NULL,
            category TEXT NOT NULL,
            amount REAL NOT NULL CHECK (amount >= 0),
            status TEXT NOT NULL CHECK (status IN ('completed', 'cancelled')),
            FOREIGN KEY (user_id) REFERENCES users(user_id)
        );
    """)

    users_data = [
        (1, "Sokha Chan", "Phnom Penh"),
        (2, "Dara Keo", "Siem Reap"),
        (3, "Bopha Lim", "Phnom Penh"),
        (4, "Vanna Meas", "Battambang"),
    ]
    orders_data = [
        (101, 1, "2026-01-02", "Tech", 450.0, "completed"),
        (102, 1, "2026-01-05", "Food", 35.0,  "completed"),
        (103, 1, "2026-01-10", "Tech", 620.0, "completed"),
        (104, 1, "2026-01-15", "Tech", 300.0, "cancelled"),
        (105, 2, "2026-01-03", "Food", 50.0,  "completed"),
        (106, 2, "2026-01-08", "Tech", 800.0, "completed"),
        (107, 3, "2026-01-04", "Tech", 520.0, "completed"),
        (108, 3, "2026-01-12", "Tech", 410.0, "completed"),
    ]
    # ប្រើ executemany + Parameterized Placeholders (?) — លឿន និងការពារ SQL Injection 100%!
    conn.executemany("INSERT INTO users VALUES (?, ?, ?);", users_data)
    conn.executemany("INSERT INTO orders VALUES (?, ?, ?, ?, ?, ?);", orders_data)

# ២. សាកល្បងសុវត្ថិភាព Parameterized Query ទល់នឹងការវាយប្រហារ SQL Injection
malicious_input = "' OR '1'='1"
safe_df = pd.read_sql_query(
    "SELECT * FROM users WHERE full_name = ?",
    conn,
    params=(malicious_input,),
)
print("=== ១. SQL Injection Blocked by Parameterized Query ===")
print(f"Rows returned for malicious input: {len(safe_df)} (Expected: 0!)")
```

---

### ៣.២ Analytical SQL: CTEs, `LEFT JOIN` ត្រឹមត្រូវ និង Window Functions (Top-$N$ & Leak-Free Features)

```python
# ១. CTE + Window Function: រក Top-1 អតិថិជនចំណាយច្រើនបំផុតក្នុងខេត្តនីមួយៗ (រួមទាំងអ្នកគ្មានការបញ្ជាទិញដោយ LEFT JOIN)
top_customers_sql = """
WITH user_spending AS (
    SELECT
        u.user_id,
        u.full_name,
        u.region,
        COUNT(o.order_id) AS completed_orders,
        COALESCE(SUM(o.amount), 0.0) AS total_spent
    FROM users u
    LEFT JOIN orders o
        ON u.user_id = o.user_id
        AND o.status = 'completed'  -- ដាក់លក្ខខណ្ឌតារាងស្តាំក្នុង ON ដើម្បីរក្សា LEFT JOIN!
    GROUP BY u.user_id, u.full_name, u.region
),
ranked_users AS (
    SELECT
        *,
        DENSE_RANK() OVER (PARTITION BY region ORDER BY total_spent DESC) AS region_rank
    FROM user_spending
)
SELECT region, region_rank, full_name, completed_orders, total_spent
FROM ranked_users
WHERE region_rank <= 2
ORDER BY region, region_rank;
"""
print("=== ២. CTE + LEFT JOIN + DENSE_RANK() Top Customers per Region ===")
print(pd.read_sql_query(top_customers_sql, conn).to_string(index=False))

# ២. Window Function សម្រាប់ ML Time-Series Features គ្មាន Look-ahead Leakage!
# សង្កេត៖ ROWS BETWEEN 2 PRECEDING AND 1 PRECEDING គណនាតែលើ 2 ការបញ្ជាទិញមុនប៉ុណ្ណោះ (មិនរាប់បច្ចុប្បន្ន!)
ml_features_sql = """
SELECT
    order_id,
    user_id,
    order_date,
    amount,
    LAG(amount, 1) OVER (PARTITION BY user_id ORDER BY order_date) AS prev_order_amt,
    ROUND(
        AVG(amount) OVER (
            PARTITION BY user_id
            ORDER BY order_date
            ROWS BETWEEN 2 PRECEDING AND 1 PRECEDING
        ), 2
    ) AS prev2_avg_amt_no_leakage,
    ROW_NUMBER() OVER (PARTITION BY user_id ORDER BY order_date) AS user_order_seq
FROM orders
WHERE status = 'completed'
ORDER BY user_id, order_date;
"""
print("\n=== ៣. Leak-Free ML Feature Engineering via SQL Window Functions ===")
print(pd.read_sql_query(ml_features_sql, conn).to_string(index=False))
```

---

### ៣.៣ B-Tree Indexing Benchmark និងការអាន Query Execution Plan (`EXPLAIN QUERY PLAN`)

```python
import time
import numpy as np

# បង្កើតតារាងធំ 200,000 ជួរដេក ដើម្បីវាស់ល្បឿនរវាង Full Table Scan O(N) និង B-Tree Index O(log N)
rng = np.random.default_rng(42)
N = 200_000
large_conn = sqlite3.connect(":memory:")
large_conn.execute("CREATE TABLE logs (log_id INTEGER PRIMARY KEY, user_id INTEGER, latency_ms REAL);")

rows = list(zip(
    range(1, N + 1),
    rng.integers(1, 50_001, size=N).tolist(),
    rng.uniform(10.0, 500.0, size=N).tolist(),
))
with large_conn:
    large_conn.executemany("INSERT INTO logs VALUES (?, ?, ?);", rows)

target_user = 12345
query = "SELECT COUNT(*), AVG(latency_ms) FROM logs WHERE user_id = ?;"

# ១. មុនពេលបង្កើត Index (Full Table Scan)
plan_before = large_conn.execute(f"EXPLAIN QUERY PLAN {query}", (target_user,)).fetchall()
t0 = time.perf_counter()
for _ in range(50):
    large_conn.execute(query, (target_user,)).fetchall()
t_before_ms = (time.perf_counter() - t0) * 1000 / 50

# ២. បង្កើត B-Tree Index លើជួរឈរ user_id
large_conn.execute("CREATE INDEX idx_logs_user_id ON logs(user_id);")

plan_after = large_conn.execute(f"EXPLAIN QUERY PLAN {query}", (target_user,)).fetchall()
t0 = time.perf_counter()
for _ in range(50):
    large_conn.execute(query, (target_user,)).fetchall()
t_after_ms = (time.perf_counter() - t0) * 1000 / 50

print("=== B-Tree Indexing Benchmark (200,000 rows, avg of 50 queries) ===")
print(f"Plan BEFORE Index : {plan_before[0][3]}")
print(f"Time BEFORE Index : {t_before_ms:.3f} ms (Full Table Scan O(N))")
print(f"Plan AFTER  Index : {plan_after[0][3]}")
print(f"Time AFTER  Index : {t_after_ms:.4f} ms (B-Tree Search O(log N) -> លឿនជាង {t_before_ms / t_after_ms:.0f} ដង!)")

conn.close()
large_conn.close()
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **RDBMS (PostgreSQL / SQLite)** ធានាសុវត្ថិភាពទិន្នន័យតាមរយៈ Primary/Foreign Keys, Constraints និង **ACID Transactions**។ វិស្វករ ML ភ្ជាប់តារាង Normalized ទៅជា Wide Feature Tables សម្រាប់ហ្វឹកហាត់ម៉ូដែល AI។
* ត្រូវចងចាំ **SQL Logical Execution Order** (`FROM/JOIN` $\to$ `WHERE` $\to$ `GROUP BY` $\to$ `HAVING` $\to$ `SELECT` $\to$ `ORDER BY` $\to$ `LIMIT`) ដើម្បីប្រើ `WHERE` ធៀបនឹង `HAVING` និង `LEFT JOIN` បានត្រឹមត្រូវ។
* **CTEs (`WITH`)** ធ្វើឱ្យ SQL ស្អាត និង Modular ចំណែក **Window Functions (`OVER`)** (`ROW_NUMBER`, `DENSE_RANK`, `LAG`, `ROWS BETWEEN ... PRECEDING AND 1 PRECEDING`) អនុញ្ញាតឱ្យបង្កើត ML Features ដោយគ្មាន Look-ahead Leakage ផ្ទាល់ក្នុង Database។
* **B-Tree Indexes** បង្កើនល្បឿន Query ពី $O(N)$ មក $O(\log N)$ (ផ្ទៀងផ្ទាត់ដោយ `EXPLAIN QUERY PLAN`) ហើយ **Parameterized Queries** គឺជាវិធានសុវត្ថិភាពដាច់ខាតដើម្បីការពារ **SQL Injection**។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង **`WHERE`** និង **`HAVING`** ក្នុង SQL ដោយផ្អែកលើលំដាប់ដំណើរការតក្កវិជ្ជា (Logical Execution Order)។ ហេតុអ្វីបានជាការសរសេរ `WHERE SUM(amount) > 500` លោត Error?
2. ប្រៀបធៀបលទ្ធផលនៃ `ROW_NUMBER()`, `RANK()` និង `DENSE_RANK()` លើជួរឈរពិន្ទុ `[95, 90, 90, 85, 80]` តម្រៀបពីធំទៅតូច។ ប្រសិនបើអ្នកចង់ទាញយក **អតិថិជនតែ $1$ នាក់គត់ក្នុងខេត្តនីមួយៗ** (ដើម្បីលុបជួរស្ទួន) តើអនុគមន៍មួយណាដែលមានសុវត្ថិភាពជាងគេ?
3. ក្នុងការបង្កើត **Composite Index** `CREATE INDEX idx_cat_date ON sales(category, sale_date);` តើ Query ណាមួយខាងក្រោមអាចប្រើប្រាស់ Index នេះបានពេញលេញ និងមួយណាមិនអាច (តាម Leftmost Prefix Rule)?
   * ក) `SELECT * FROM sales WHERE category = 'Tech' AND sale_date >= '2026-01-01';`
   * ខ) `SELECT * FROM sales WHERE sale_date >= '2026-01-01';`
4. នៅពេលកសាង **Text-to-SQL AI Agent** ដែលបម្លែងសំណួរអ្នកប្រើប្រាស់ទៅជា SQL ហើយរត់លើមូលដ្ឋានទិន្នន័យក្រុមហ៊ុន តើស្រទាប់ការពារសុវត្ថិភាព (Guardrails) យ៉ាងតិច $3$ អ្វីខ្លះដែលវិស្វករត្រូវតែដាក់បញ្ចូលជាកំហិត?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`LEFT JOIN` ក្លាយជា `INNER JOIN` ដោយមិនដឹងខ្លួន!)៖** វិស្វករម្នាក់ចង់បង្ហាញ **អតិថិជនទាំងអស់** (រួមទាំងអតិថិជនថ្មីដែលមិនទាន់មានការបញ្ជាទិញណាមួយសោះ ដូចជា `Vanna Meas` ក្នុងផ្នែក ៣.១) ព្រមទាំងផលបូកការបញ្ជាទិញដែល `'completed'` ប៉ុន្តែ `Vanna Meas` បែរជាបាត់ចេញពីលទ្ធផល!

```sql
SELECT u.full_name, COALESCE(SUM(o.amount), 0) AS total_spent
FROM users u
LEFT JOIN orders o ON u.user_id = o.user_id
WHERE o.status = 'completed'   -- កំហុសលាក់កំបាំងនៅត្រង់នេះ!
GROUP BY u.user_id, u.full_name;
```

* **សំណួរ៖** ហេតុអ្វីបានជាបន្ទាត់ `WHERE o.status = 'completed'` លុបចោលអតិថិជនដែលគ្មានការបញ្ជាទិញ (ធ្វើឱ្យ `LEFT JOIN` ក្លាយជា `INNER JOIN`)? ចូរកែសម្រួល Query នេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (កំហុសសុវត្ថិភាព SQL Injection ក្នុង Python Backend)៖** និស្សិតម្នាក់សរសេរអនុគមន៍ស្វែងរកព័ត៌មានអ្នកប្រើប្រាស់តាម `email` ដូចខាងក្រោម៖

```python
def get_user_by_email(conn, email: str):
    sql = f"SELECT user_id, full_name FROM users WHERE email = '{email}'"
    return conn.execute(sql).fetchall()
```

* **សំណួរ៖** ប្រសិនបើ Hacker បញ្ចូល `email = "x' OR 1=1 --"` តើ Query ពេញលេញនឹងប្រែទៅជាអ្វី? ចូរសរសេរអនុគមន៍នេះឡើងវិញឱ្យមានសុវត្ថិភាព $100\%$។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនា Month-over-Month Revenue Growth ដោយ CTE + `LAG()`)៖**
   * បង្កើតតារាង SQLite ឈ្មោះ `monthly_sales(month_str TEXT, revenue REAL)` ដែលមានទិន្នន័យ $6$ ខែ (`'2026-01'` ដល់ `'2026-06'`, តម្លៃ `[10000, 12000, 11400, 14250, 15000, 18000]`)។
   * សរសេរ SQL Query ប្រើ CTE និង **`LAG(revenue, 1) OVER (ORDER BY month_str)`** ដើម្បីគណនាជួរឈរ `prev_revenue` និងភាគរយកំណើនប្រចាំខែ `mom_growth_pct = ROUND((revenue - prev_revenue) * 100.0 / prev_revenue, 2)` ព្រមទាំង **Cumulative Running Total** (`SUM(revenue) OVER (ORDER BY month_str)`)។
2. **លំហាត់ទី ២ (Deduplication ដោយ `ROW_NUMBER()` និងការផ្ទៀងផ្ទាត់ `EXPLAIN QUERY PLAN`)៖**
   * បង្កើតតារាង `user_events(event_id INT, user_id INT, updated_at TEXT, status TEXT)` ដែលមាន `user_id` ស្ទួនគ្នាច្រើនជួរនៅពេលវេលាខុសៗគ្នា។
   * សរសេរ SQL Query ប្រើ CTE + **`ROW_NUMBER() OVER (PARTITION BY user_id ORDER BY updated_at DESC)`** ដើម្បីទាញយក **ស្ថានភាពចុងក្រោយបំផុតតែ $1$ ជួរគត់** សម្រាប់ `user_id` នីមួយៗ (ស្តង់ដារ Deduplication ក្នុង Silver Layer!)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. តាម Logical Execution Order, **`WHERE`** រត់ **មុន** `GROUP BY` ដើម្បីចម្រាញ់ជួរដេកឆៅ ដូច្នេះវាមិនទាន់ស្គាល់តម្លៃសង្ខេប `SUM(amount)` ទេ (ទើបលោត Error)។ ចំណែក **`HAVING`** រត់ **ក្រោយ** `GROUP BY` ដើម្បីចម្រាញ់លទ្ធផលនៃក្រុម (`HAVING SUM(amount) > 500`)។
2. លើពិន្ទុ `[95, 90, 90, 85, 80]`៖
   * `ROW_NUMBER()` $\to$ `[1, 2, 3, 4, 5]`
   * `RANK()` $\to$ `[1, 2, 2, 4, 5]`
   * `DENSE_RANK()` $\to$ `[1, 2, 2, 3, 4]`
   * ដើម្បីធានាថាយក **តែ $1$ ជួរគត់** ក្នុងក្រុមនីមួយៗ (Deduplication) ត្រូវប្រើ **`ROW_NUMBER()`** (ព្រោះ `RANK`/`DENSE_RANK` អាចត្រឡប់ $2$ ជួរប្រសិនបើមានពិន្ទុស្មើគ្នា)។
3. តាម **Leftmost Prefix Rule**៖ **(ក)** អាចប្រើ Index `idx_cat_date(category, sale_date)` បានពេញលេញ ព្រោះមានលក្ខខណ្ឌលើជួរឈរខាងឆ្វេង (`category`)។ **(ខ)** មិនអាចប្រើ B-Tree Search ពេញលេញបានទេ (ធ្លាក់ទៅ Scan) ព្រោះរំលងជួរឈរដំបូង `category`។
4. ស្រទាប់ការពារសុវត្ថិភាព $3$ សម្រាប់ Text-to-SQL AI Agent៖
   1. ប្រើ **Read-Only Database Credentials / Mode** (មិនអនុញ្ញាតឱ្យសរសេរ ឬលុបទិន្នន័យ)។
   2. ផ្ទៀងផ្ទាត់ SQL AST / Whitelist (អនុញ្ញាតតែ `SELECT` / `WITH` និងហាម `DROP`, `DELETE`, `UPDATE`, `ALTER`)។
   3. កំណត់ **Execution Timeout** និងបង្ខំបន្ថែម **`LIMIT`** (ឧ. អតិបរមា $100$ ជួរដេក) ដើម្បីការពារការទាញទិន្នន័យរាប់លានជួរធ្វើឱ្យគាំងប្រព័ន្ធ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`LEFT JOIN` + `WHERE` Trap)៖** សម្រាប់អតិថិជនដែលគ្មានការបញ្ជាទិញ (`Vanna Meas`), `LEFT JOIN` បំពេញ `o.status = NULL`។ នៅពេលបន្ទាត់ `WHERE o.status = 'completed'` រត់ក្រោយ `JOIN`, ការប្រៀបធៀប `NULL = 'completed'` ផ្តល់ `UNKNOWN` (False) ធ្វើឱ្យ `Vanna Meas` ត្រូវបានលុបចោល!
   * **កូដកែសម្រួល៖** លើកលក្ខខណ្ឌតារាងខាងស្តាំទៅដាក់ក្នុង **`ON`** នៃ `LEFT JOIN`៖
     ```sql
     SELECT u.full_name, COALESCE(SUM(o.amount), 0) AS total_spent
     FROM users u
     LEFT JOIN orders o
         ON u.user_id = o.user_id AND o.status = 'completed'
     GROUP BY u.user_id, u.full_name;
     ```
2. **ករណីទី ២ (SQL Injection)៖** Query នឹងប្រែទៅជា `SELECT user_id, full_name FROM users WHERE email = 'x' OR 1=1 --'` ដែលលក្ខខណ្ឌ `1=1` ពិតជានិច្ច ហើយ `--` លុបចោលសញ្ញា `'` ខាងក្រោយ ធ្វើឱ្យ Hacker ទាញយកឈ្មោះអ្នកប្រើប្រាស់ **ទាំងអស់** ក្នុង Database!
   * **កូដកែសម្រួល (Parameterized Query)៖**
     ```python
     def get_user_by_email(conn, email: str):
         sql = "SELECT user_id, full_name FROM users WHERE email = ?"
         return conn.execute(sql, (email,)).fetchall()
     ```

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import sqlite3
import pandas as pd

conn = sqlite3.connect(":memory:")

# --- ដំណោះស្រាយលំហាត់ទី ១៖ MoM Revenue Growth & Running Total ដោយ CTE + LAG() ---
with conn:
    conn.execute("CREATE TABLE monthly_sales (month_str TEXT PRIMARY KEY, revenue REAL);")
    conn.executemany(
        "INSERT INTO monthly_sales VALUES (?, ?);",
        [
            ("2026-01", 10000.0), ("2026-02", 12000.0), ("2026-03", 11400.0),
            ("2026-04", 14250.0), ("2026-05", 15000.0), ("2026-06", 18000.0),
        ],
    )

mom_sql = """
WITH lagged AS (
    SELECT
        month_str,
        revenue,
        LAG(revenue, 1) OVER (ORDER BY month_str) AS prev_revenue,
        SUM(revenue) OVER (ORDER BY month_str ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW) AS running_total
    FROM monthly_sales
)
SELECT
    month_str,
    revenue,
    prev_revenue,
    ROUND((revenue - prev_revenue) * 100.0 / prev_revenue, 2) AS mom_growth_pct,
    running_total
FROM lagged
ORDER BY month_str;
"""
print("=== Lab 1: Month-over-Month Growth & Running Total ===")
print(pd.read_sql_query(mom_sql, conn).to_string(index=False))

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Deduplication ដោយ ROW_NUMBER() ---
with conn:
    conn.execute("CREATE TABLE user_events (event_id INT, user_id INT, updated_at TEXT, status TEXT);")
    conn.executemany(
        "INSERT INTO user_events VALUES (?, ?, ?, ?);",
        [
            (1, 10, "2026-01-01 08:00:00", "pending"),
            (2, 10, "2026-01-01 09:30:00", "verified"),
            (3, 10, "2026-01-02 10:00:00", "active"),
            (4, 20, "2026-01-01 11:00:00", "pending"),
            (5, 20, "2026-01-01 15:45:00", "suspended"),
        ],
    )

dedup_sql = """
WITH ranked_events AS (
    SELECT
        *,
        ROW_NUMBER() OVER (PARTITION BY user_id ORDER BY updated_at DESC) AS rn
    FROM user_events
)
SELECT event_id, user_id, updated_at, status
FROM ranked_events
WHERE rn = 1
ORDER BY user_id;
"""
print("\n=== Lab 2: Latest User Status Deduplication via ROW_NUMBER() ===")
print(pd.read_sql_query(dedup_sql, conn).to_string(index=False))

conn.close()
```