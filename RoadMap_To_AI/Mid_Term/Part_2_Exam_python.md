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

# វិញ្ញាសាប្រឡងបញ្ចប់ផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ

*(Part 2 Comprehensive Final Examination: Advanced Python Programming and Data Engineering for AI)*

* **កម្មវិធីសិក្សា៖** វិស្វកម្ម Machine Learning និងការកសាងប្រព័ន្ធ AI Agent

* **វិសាលភាពប្រឡង៖** ផ្នែកទី ២ ($100$ ម៉ោង) — ជំពូកទី ៤ (មេរៀន ៤.១–៤.៥), ជំពូកទី ៥ (មេរៀន ៥.១–៥.៥) និង ជំពូកទី ៦ (មេរៀន ៦.១–៦.៥)

* **រយៈពេលប្រឡង៖** $3$ ម៉ោង ($180$ នាទី)

* **ពិន្ទុសរុប៖** $100$ **ពិន្ទុ** (ពិន្ទុជាប់អប្បបរមា៖ $70/100$)

* **បច្ចេកវិទ្យាអនុវត្ត៖** Python 3.10+, **NumPy**, **Pandas**, **Polars**, **DuckDB**, **SQLite (`sqlite3`)**, **Pydantic v2**, **Scikit-Learn**, **Matplotlib/Plotly/Streamlit**

## រចនាសម្ព័ន្ធវិញ្ញាសា និងការបែងចែកពិន្ទុ (Exam Blueprint)

| ផ្នែកនៃវិញ្ញាសា | ប្រភេទសំណួរ | ចំនួនសំណួរ | ពិន្ទុ | ពេលវេលាណែនាំ |
| :--- | :--- | :---: | :---: | :---: |
| **ផ្នែកទី ១** | សំណួរពហុជ្រើសរើស (Multiple Choice Questions) | $15$ សំណួរ | $30$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ២** | លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម (Analytical & Architecture Problems) | $3$ លំហាត់ | $30$ ពិន្ទុ | $55$ នាទី |
| **ផ្នែកទី ៣** | ការវិភាគ និងកែកំហុសកូដ Python / Data / SQL / Vector DB (Debugging Audit) | $4$ ករណី | $20$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ៤** | លំហាត់វិស្វកម្មសំយោគ (Applied Data Engineering & Hybrid SQL+Vector Capstone) | $1$ ប្រធានបទធំ | $20$ ពិន្ទុ | $55$ នាទី |
| **សរុប** | | | **$100$ ពិន្ទុ** | **$180$ នាទី** |

**សេចក្តីណែនាំសម្រាប់បេក្ខជន៖**

1. សម្រាប់ផ្នែកទី ១ និងទី ២ ត្រូវបង្ហាញជំហានគណនា និងហេតុផលស្ថាបត្យកម្មឱ្យបានច្បាស់លាស់។ ហាមប្រើជំនួយ AI ក្នុងពេលប្រឡង។

2. សម្រាប់ផ្នែកទី ៣ និងទី ៤ កូដ Python ត្រូវគោរពតាមស្តង់ដារ Vectorization, ការការពារ Data Leakage, SQL Injection Guardrails និង Type Safety (Pydantic v2)។

---

## ផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ — $2$ ពិន្ទុក្នុងមួយសំណួរ)

*ជ្រើសរើសចម្លើយដែលត្រឹមត្រូវបំផុតតែមួយគត់ (ក, ខ, គ ឬ ឃ) សម្រាប់សំណួរនីមួយៗ៖*

### ជំពូកទី ៤៖ ការសរសេរកូដ Python កម្រិតខ្ពស់ និងរចនាសម្ព័ន្ធទិន្នន័យសម្រាប់ AI (សំណួរ ១–៥)

**១.** ប្រព័ន្ធ RAG មួយត្រូវទាញយកឯកសារកំពូលទាំង $k = 10$ ចេញពីស្ទ្រីមឯកសារចំនួន $n = 10,000,000$ ដោយម៉ាស៊ីនមាន RAM មានកំណត់។ តើការប្រើ **Min-Heap ទំហំ $k$ (`heapq`)** មានភាពស្មុគស្មាញពេលវេលា (Time) និងអង្គចងចាំ (Space) ស្មើប៉ុន្មាន?

* ក) Time $= O(n \log n)$, Space $= O(n)$

* ខ) Time $= O(n \log k)$, Space $= O(k)$

* គ) Time $= O(n^2)$, Space $= O(1)$

* ឃ) Time $= O(\log n)$, Space $= O(n)$

**២.** ហេតុអ្វីបានជាវិស្វករ Python ត្រូវដាក់ **`@functools.wraps(func)`** នៅខាងក្នុង Decorator ជាពិសេសនៅពេលសរសេរ Decorators សម្រាប់ **AI Agent Tools**?

* ក) ដើម្បីបង្ខំឱ្យ Python ត្រួតពិនិត្យ Type Hints នៅពេល Runtime

* ខ) ដើម្បីរក្សាឈ្មោះដើម (`__name__`), Docstring (`__doc__`) និង Metadata នៃអនុគមន៍ដើម ជៀសវាងត្រូវជំនួសដោយ `"wrapper"` និង `None`

* គ) ដើម្បីបិទ Global Interpreter Lock (GIL) ក្នុង CPython

* ឃ) ដើម្បីបម្លែង Generator ទៅជា `list` ដោយស្វ័យប្រវត្តិ

**៣.** កម្មវិធី AI Agent ត្រូវបាញ់សំណើ Async LLM API ចំនួន $6$ សំណើ (ក្នុង $1$ សំណើចំណាយ Network I/O ស្មើ $0.4\text{ s}$) ដោយប្រើ `asyncio.gather` និង **`asyncio.Semaphore(2)`**។ តើពេលវេលាសរុបប្រហាក់ប្រហែលនៃការដំណើរការទាំង $6$ សំណើគឺប៉ុន្មានវិនាទី?

* ក) $\approx 0.4\text{ s}$

* ខ) $\approx 0.8\text{ s}$

* គ) $\approx 1.2\text{ s}$

* ឃ) $\approx 2.4\text{ s}$

**៤.** ការងារបំប្លែងទិន្នន័យមួយជាប្រភេទ **CPU-Bound** សុទ្ធសាធក្នុងកូដ Python (ឧ. ការវិភាគ Text Parsing ស្មុគស្មាញរាប់លានបន្ទាត់)។ តើយន្តការណាមួយដែលគេចផុតពី **Python GIL** និងផ្តល់ **True Multi-Core Parallelism**?

* ក) `asyncio.gather`

* ខ) `threading.Thread` / `ThreadPoolExecutor`

* គ) `concurrent.futures.ProcessPoolExecutor` (`multiprocessing`)

* ឃ) `collections.deque`

**៥.** នៅក្នុងគម្រោង Python Production ហេតុអ្វីបានជាការប្រើ **`pytest` + `unittest.mock.MagicMock` / `AsyncMock`** ជាស្តង់ដារចាំបាច់សម្រាប់ Unit Testing កូដ AI Agent?

* ក) ព្រោះ Mocking ធ្វើឱ្យ Unit Tests លឿន ($< 10\text{ ms}$), មានលទ្ធផលថេរ $100\%$ (Deterministic), មិនអស់ថ្លៃ LLM API Tokens និងរត់ Offline ក្នុង CI/CD បាន

* ខ) ព្រោះ `pytest` មិនអាចតេស្តអនុគមន៍ធម្មតាបានទេបើគ្មាន Mock

* គ) ព្រោះ `MagicMock` ជួយលុបឯកសារ `.env` ចេញពី Git History

* ឃ) ព្រោះ `AsyncMock` ជំនួសតួនាទីរបស់ Pydantic v2 Validation

### ជំពូកទី ៥៖ ការរៀបចំ និងវិស្វកម្មទិន្នន័យជាមួយ NumPy, Pandas និង Polars (សំណួរ ៦–១០)

**៦.** នៅក្នុង NumPy, តើប្រមាណវិធីណាមួយខាងក្រោមដែលត្រឡប់ **View (Zero-Copy — ចែករំលែកអង្គចងចាំ RAM ជាមួយ Array ដើម)**?

* ក) Boolean Masking (`a[a > 0]`)

* ខ) Fancy Indexing (`a[[0, 2, 5]]`)

* គ) Basic Slicing (`a[1:5, ::2]`)

* ឃ) `a.flatten()`

**៧.** តាមវិធាន **NumPy Broadcasting**, តើលទ្ធផលនៃការបូក Array ទ្រង់ទ្រាយ `(8, 1, 6, 1)` ជាមួយ Array ទ្រង់ទ្រាយ `(7, 1, 5)` មានទ្រង់ទ្រាយ (Shape) យ៉ាងដូចម្តេច?

* ក) `(8, 7, 6, 5)`

* ខ) `(8, 7, 6, 1)`

* គ) `(7, 6, 5)`

* ឃ) លោត `ValueError: operands could not be broadcast together`

**៨.** នៅក្នុង Pandas, ហេតុអ្វីបានជាការប្រើ **`df.groupby("category")["amount"].transform("median")`** សមស្របសម្រាប់បំពេញ Missing Values ក្នុង Feature Engineering ជាង `.agg("median")`?

* ក) ព្រោះ `.transform()` បង្រួមតារាងឱ្យសល់ត្រឹម $1$ ជួរដេកក្នុង $1$ ក្រុម

* ខ) ព្រោះ `.transform()` ផ្សាយ (Broadcast) មេដ្យាននៃក្រុមនីមួយៗត្រឡប់ទៅ **ទ្រង់ទ្រាយចំនួនជួរដេកដើមបេះបិទ** ងាយស្រួលបញ្ចូលក្នុង `.fillna()`

* គ) ព្រោះ `.transform()` រត់លើ GPU WebGL ដោយស្វ័យប្រវត្តិ

* ឃ) ព្រោះ `.agg()` មិនគាំទ្រអនុគមន៍ `"median"` ទេ

**៩.** នៅក្នុង **Polars (`pl.scan_parquet(...)`)**, តើបច្ចេកទេស Query Optimization ណាមួយដែលរុញលក្ខខណ្ឌ `.filter(pl.col("year") == 2026)` ទៅរំលង Row Groups ឆ្នាំចាស់ៗដោយផ្ទាល់ពេលអានឯកសារ Parquet ពី Disk?

* ក) Projection Pushdown

* ខ) Predicate Pushdown

* គ) Memory Downcasting

* ឃ) Categorical Coercion

**១០.** ក្នុងតារាងទិន្នន័យកម្ចីធនាគារ អតិថិជនដែលមានបំណុលច្រើនច្រើនតែទុកជួរឈរ `existing_debt` ឱ្យនៅទទេ (`NaN`)។ តើនេះជាយន្តការទិន្នន័យបាត់បង់ប្រភេទណា ហើយតើត្រូវបន្ថែមប៉ារ៉ាម៉ែត្រអ្វីក្នុង `SimpleImputer`?

* ក) MCAR — ត្រូវលុបជួរឈរ `existing_debt` ចោល

* ខ) MAR — ត្រូវប្រើ `MinMaxScaler`

* គ) **MNAR** — ត្រូវបើក **`add_indicator=True`** ដើម្បីរក្សា Missingness Signal (`1/0`)

* ឃ) MNAR — ត្រូវបំពេញដោយ Mean លើទិន្នន័យ Train+Test រួមគ្នា

### ជំពូកទី ៦៖ EDA, ការបង្ហាញទិន្នន័យជាក្រាហ្វ និងមូលដ្ឋានទិន្នន័យ SQL / Vector DBs (សំណួរ ១១–១៥)

**១១.** តើមេរៀនវិទ្យាសាស្ត្រស្នូលនៃ **Anscombe's Quartet** សម្រាប់វិស្វករទិន្នន័យ និង Machine Learning គឺជាអ្វី?

* ក) សំណុំទិន្នន័យដែលមានស្ថិតិសង្ខេបដូចគ្នាបេះបិទ (Mean, Variance, Pearson $r$, Regression Line) អាចមានរូបរាងធរណីមាត្រ និង Outliers ខុសគ្នាស្រឡះ ដូច្នេះត្រូវតែគូសក្រាហ្វ EDA ជានិច្ច

* ខ) រាល់ទិន្នន័យទាំងអស់ក្នុងពិភពពិតសុទ្ធតែដើរតាមរបាយ Gaussian

* គ) Bar Chart មិនចាំបាច់ចាប់ផ្តើមអ័ក្ស $Y$ ពី $0$ ទេ

* ឃ) Correlation តែងតែបង្ហាញពី Causation

**១២.** នៅក្នុងកម្មវិធី **Streamlit** AI Dashboard, តើ Decorator ណាមួយដែលត្រូវប្រើសម្រាប់ផ្ទុក **PyTorch/Scikit-Learn Model ឬ Database Connection** (Singleton) និង Decorator ណាដែលត្រូវប្រើសម្រាប់ផ្ទុក **Pandas/Polars DataFrame**?

* ក) `@st.cache_data` សម្រាប់ Model និង `@st.cache_resource` សម្រាប់ DataFrame

* ខ) **`@st.cache_resource` សម្រាប់ Model/DB Connection** និង **`@st.cache_data` សម្រាប់ DataFrame**

* គ) ប្រើ Python `global` list ធម្មតាសម្រាប់ទាំងពីរ

* ឃ) ប្រើ `st.session_state` តែមួយគត់ជំនួស Cache ទាំងអស់

**១៣.** តាម **SQL Logical Execution Order**, ហេតុអ្វីបានជា Query `SELECT dept, SUM(salary) AS tot FROM emp WHERE tot > 50000 GROUP BY dept;` លោត Syntax/Column Error?

* ក) ព្រោះ `WHERE` រត់ **មុន** `GROUP BY` និង **មុន** `SELECT` (មិនទាន់គណនា `SUM(salary)` និងមិនទាន់ស្គាល់ Alias `tot` ទេ — ត្រូវប្រើ `HAVING SUM(salary) > 50000` ជំនួសវិញ!)

* ខ) ព្រោះ SQL មិនអនុញ្ញាតឱ្យប្រើ `SUM()` ជាមួយ `GROUP BY` ទេ

* គ) ព្រោះ `SELECT` រត់មុន `FROM` ជានិច្ច

* ឃ) ព្រោះ `WHERE` ដំណើរការបានតែលើ B-Tree Indexed Columns ប៉ុណ្ណោះ

**១៤.** ក្នុងក្បួនដោះស្រាយ **HNSW** នៃ Vector Database (ដូចជា FAISS / Qdrant / Chroma), តើការបង្កើនប៉ារ៉ាម៉ែត្រ **`efSearch`** នៅពេល Query ជះឥទ្ធិពលយ៉ាងដូចម្តេច?

* ក) កាត់បន្ថយ Recall@k និងបង្កើនល្បឿន

* ខ) **បង្កើន Recall@k (សុក្រឹតជាងមុន)** ប៉ុន្តែ **បង្កើន Query Latency (យឺតជាងមុនបន្តិច)**

* គ) លុបចោលតម្រូវការនៃ $L_2$ Normalization

* ឃ) បម្លែង HNSW ទៅជា SQL B-Tree

**១៥.** ក្នុងប្រព័ន្ធ RAG Multi-Tenant, ហេតុអ្វីបានជា **Post-Filtering** (ទាញ Top-$5$ ពី Vector Index សិន រួចចម្រាញ់ `tenant_id == 'A'` តាមក្រោយ) អាចបង្កឱ្យប្រព័ន្ធឆ្លើយថា *"រកមិនឃើញឯកសារ"* ទាំងដែលមានឯកសាររបស់ Tenant A ចំនួន $500$ ឯកសារក្នុង Database?

* ក) ដោយសារបាតុភូត **Post-Filtering Starvation** — លទ្ធផល Top-$5$ ដើមអាចសុទ្ធតែជាឯកសាររបស់ Tenant ផ្សេង ធ្វើឱ្យក្រោយចម្រាញ់នៅសល់ $0$ លទ្ធផល!

* ខ) ដោយសារ Cosine Similarity មិនអាចប្រើជាមួយអក្សរបានទេ

* គ) ដោយសារ FAISS មិនគាំទ្រ `float32`

* ឃ) ដោយសារ RRF លុបចោលឯកសារទាំងអស់ដែលមានលំដាប់ទី $1$

---

## ផ្នែកទី ២៖ លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម ($30$ ពិន្ទុ — $10$ ពិន្ទុក្នុងមួយលំហាត់)

### លំហាត់ទី ១៖ ជំពូកទី ៤ — `asyncio` Concurrency Latency និង $O(1)$ LRU Cache Trace ($10$ ពិន្ទុ)

**១. (**$5$ **ពិន្ទុ) ការគណនា Latency នៃ Async AI Agent Tools:**
AI Agent មួយត្រូវបាញ់សំណើ Embedding API ចំនួន $10$ សំណើ ដែលសំណើនីមួយៗចំណាយពេល Network I/O ស្មើ $0.25\text{ s}$ (មិនគិត CPU Overhead)។ ចូរគណនាពេលវេលាដំណើរការសរុបសម្រាប់ $3$ របៀប៖

* ក) ហៅជាលំដាប់ (Sequential / Synchronous Loop)

* ខ) ហៅស្របគ្នាទាំងអស់គ្មានដែនកំណត់ (`asyncio.gather`)

* គ) ហៅស្របគ្នាដោយកំណត់ព្រំដែន **`asyncio.Semaphore(4)`** ដើម្បីការពារ HTTP 429 Rate Limit ព្រមទាំងពន្យល់ពីមូលហេតុដែលមិនត្រូវប្រើ `time.sleep(0.25)` ក្នុង `async def`។

**២. (**$5$ **ពិន្ទុ) ការតាមដានដំណើរការ `LLMPromptLRUCache` (`OrderedDict`, `capacity = 3`):**
ចូរតាមដានលំដាប់ Keys ក្នុង Cache (ពី **Least Recently Used** $\to$ **Most Recently Used**) និងបញ្ជាក់លទ្ធផលត្រឡប់មកវិញសម្រាប់ប្រតិបត្តិការជាបន្តបន្ទាប់ទាំង $6$ ខាងក្រោម ព្រមទាំងបញ្ជាក់ Time Complexity នៃ `get` និង `put`៖
`1) put("A", 1)` $\to$ `2) put("B", 2)` $\to$ `3) put("C", 3)` $\to$ `4) get("A")` $\to$ `5) put("D", 4)` $\to$ `6) get("B")`។

### លំហាត់ទី ២៖ ជំពូកទី ៥ — NumPy Strides/Broadcasting RAM និង Time-Series Cyclical Encoding ($10$ ពិន្ទុ)

**១. (**$5$ **ពិន្ទុ) NumPy Memory Strides & Accidental Broadcasting Explosion:**

* ក) ម៉ាទ្រីស `A` មានទ្រង់ទ្រាយ `(4, 5)` ប្រភេទ **`float32`** ($4\text{ bytes}$ ក្នុង $1$ ធាតុ) ផ្ទុកតាម **C-Order (Row-Major)**។ តើ `A.strides` ស្មើប៉ុន្មាន?

* ខ) ក្នុងការគណនា `err = y_pred - y_true` ដែល `y_pred` មានទ្រង់ទ្រាយ `(20000, 1)` និង `y_true` មានទ្រង់ទ្រាយ `(20000,)` ប្រភេទ **`float64`** ($8\text{ bytes}$), តើ `err` នឹងមានទ្រង់ទ្រាយ (Shape) អ្វី និងត្រូវការអង្គចងចាំប្រហែលប៉ុន្មាន **GB** ($1\text{ GiB} = 1024^3\text{ bytes}$)? ចូរប្រាប់វិធីកែសម្រួល $1$ បន្ទាត់។

**២. (**$5$ **ពិន្ទុ) Cyclical Time Encoding ($\sin/\cos$) & Time-Series Look-Ahead Leakage:**

* ក) ប្រើរូបមន្ត Cyclical Encoding ($t_{\sin} = \sin(\frac{2\pi t}{24})$, $t_{\cos} = \cos(\frac{2\pi t}{24})$) ដើម្បីគណនាកូអរដោនេ $(t_{\sin}, t_{\cos})$ ត្រង់ម៉ោង $t = 0$, $t = 6$ និង $t = 12$ រួចគណនាចម្ងាយ Euclidean រវាង $(t=0, t=6)$ និង $(t=0, t=12)$។

* ខ) ហេតុអ្វីបានជាការសរសេរ `df["ma7"] = df["sales"].rolling(7).mean()` សម្រាប់ព្យាករណ៍ `sales` នៅថ្ងៃដដែលបង្ក **Look-Ahead Data Leakage**? ចូរសរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ។

### លំហាត់ទី ៣៖ ជំពូកទី ៦ — SQL Window Ranking, RRF Hybrid Search និង Vector Index RAM ($10$ ពិន្ទុ)

**១. (**$4$ **ពិន្ទុ) SQL Window Ranking Functions:**
ឱ្យតារាងចំណូលលក់តម្រៀបពីខ្ពស់ទៅទាប `[500, 400, 400, 300]`។ ចូរសរសេរលទ្ធផលលំដាប់ថ្នាក់នៃ **`ROW_NUMBER()`**, **`RANK()`** និង **`DENSE_RANK()`** លើជួរទាំង $4$ រួចបញ្ជាក់ថាអនុគមន៍មួយណាត្រូវប្រើសម្រាប់ **Deduplication** (យកតែ $1$ ជួរចុងក្រោយបំផុតក្នុង $1$ `user_id`)។

**២. (**$6$ **ពិន្ទុ) Hybrid Search RRF & Vector Index RAM Estimation:**

* ក) ក្នុង Hybrid Search ($k_{\text{rrf}} = 60$): **`Doc_1`** ជាប់ Dense Rank #1 និង Sparse Rank #4; ចំណែក **`Doc_2`** ជាប់ Dense Rank #2 និង Sparse Rank #2។ គណនាដោយដៃនូវ $\text{RRF}(\text{Doc\_1})$ និង $\text{RRF}(\text{Doc\_2})$ រួចបញ្ជាក់ថាឯកសារណាឈ្នះលេខ $1$។

* ខ) មូលដ្ឋានទិន្នន័យវ៉ិចទ័រមួយផ្ទុក $N = 1,000,000$ វ៉ិចទ័រ វិមាត្រ $d = 768$។ គណនាទំហំ RAM សម្រាប់ Raw Vectors ជា **`float32` ($4\text{ bytes}$)** ធៀបនឹង **Scalar Quantized `int8` ($1\text{ byte}$)** គិតជា **GiB** ($1\text{ GiB} = 1024^3\text{ bytes}$)។

---

## ផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ Python / Data / SQL / Vector DB ($20$ ពិន្ទុ — $5$ ពិន្ទុក្នុងមួយករណី)

*សម្រាប់ករណីនីមួយៗ ចូរ (១) កំណត់កំហុសទាំង $2$ ចំណុច និងពន្យល់មូលហេតុបច្ចេកទេស/សុវត្ថិភាព ($3$ ពិន្ទុ) និង (២) សរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ ($2$ ពិន្ទុ)៖*

### ករណីទី ១៖ Mutable Default Argument Data Leak & Blocking Event Loop (ជំពូកទី ៤ — $5$ ពិន្ទុ)

```python
import asyncio
import time

# កំហុសទី ១៖ ប្រវត្តិសន្ទនារបស់អ្នកប្រើប្រាស់ A លេចធ្លាយចូលអ្នកប្រើប្រាស់ B!
class AgentSession:
    def __init__(self, user_id: str, history: list[str] = []) -> None:
        self.user_id = user_id
        self.history = history

# កំហុសទី ២៖ បិទគាំង (Block) Event Loop ទាំងមូលពេលហៅ Tools ស្របគ្នា!
async def fetch_external_tool(tool_name: str) -> str:
    time.sleep(1.0)
    return f"Result from {tool_name}"
```

### ករណីទី ២៖ Pandas Chained Indexing + Many-to-Many Merge Explosion (ជំពូកទី ៥ — $5$ ពិន្ទុ)

```python
import pandas as pd

# កំហុសទី ១៖ Chained Indexing (SettingWithCopyWarning / បរាជ័យក្រោម Copy-on-Write)
df[df["category"] == "Tech"]["price"] = df[df["category"] == "Tech"]["price"] * 0.90

# កំហុសទី ២៖ តារាង customers មាន customer_id ស្ទួនគ្នា -> ផ្ទុះជួរដេកបំភ្លៃផលបូកចំណូល!
merged = pd.merge(orders, customers, on="customer_id", how="left")
```

### ករណីទី ៣៖ Polars Eager OOM & Slow Python UDF `.map_elements()` (ជំពូកទី ៥ — $5$ ពិន្ទុ)

```python
import polars as pl

# កំហុសទី ១៖ អានឯកសារ Parquet 30GB ទាំងមូលចូល RAM 16GB ភ្លាមៗ (OOM!)
df = pl.read_parquet("huge_30gb_logs.parquet")

# កំហុសទី ២៖ ប្រើ Python UDF .map_elements() ជាប់ GIL យឺតជាង Rust Native Expression 50x!
res = (
    df.filter(pl.col("year") == 2026)
    .with_columns(
        pl.col("amount").map_elements(lambda x: x * 0.9 if x > 100 else x, return_dtype=pl.Float64).alias("net")
    )
)
```

### ករណីទី ៤៖ SQL Injection + `LEFT JOIN` Turning Into `INNER JOIN` + Unnormalized FAISS IP (ជំពូកទី ៦ — $5$ ពិន្ទុ)

```python
# កំហុសទី ១៖ SQL Injection តាម f-string + ដាក់លក្ខខណ្ឌតារាងស្តាំក្នុង WHERE លុបអតិថិជនគ្មាន Order!
def get_region_spending(conn, region: str):
    sql = f"""
        SELECT u.full_name, COALESCE(SUM(o.amount), 0) AS total
        FROM users u
        LEFT JOIN orders o ON u.user_id = o.user_id
        WHERE u.region = '{region}' AND o.status = 'completed'
        GROUP BY u.user_id, u.full_name
    """
    return conn.execute(sql).fetchall()

# កំហុសទី ២៖ ចង់គណនា Cosine Similarity ដោយ FAISS IndexFlatIP តែភ្លេច L2 Normalization!
index = faiss.IndexFlatIP(128)
index.add(raw_doc_vectors)
scores, ids = index.search(raw_query_vector, k=5)
```

---

## ផ្នែកទី ៤៖ លំហាត់វិស្វកម្មសំយោគ — Applied Data Engineering & Hybrid SQL+Vector Capstone ($20$ ពិន្ទុ)

**ប្រធានបទ៖ ការកសាងប្រព័ន្ធ End-to-End Secure Hybrid SQL + Vector Analytics Engine ជាមួយ Leak-Free Feature Pipeline**

ចូរសរសេរកូដ Python កម្រិតផលិតកម្ម (ប្រើ `sqlite3`, `numpy`, `pandas`, `pydantic`, `sklearn`) ដើម្បីអនុវត្តភារកិច្ចទាំង $4$ ខាងក្រោម៖

1. **($5$ ពិន្ទុ) Pydantic Schema & Read-Only SQL Guardrail (`execute_safe_select`)៖**
   * បង្កើតមូលដ្ឋានទិន្នន័យ SQLite (`:memory:`) ដែលមានតារាង `users(user_id PK, region)` និង `orders(order_id PK, user_id FK, order_month, amount, status)` ព្រមទាំងបង្កើត **B-Tree Index** `idx_orders_month_status ON orders(order_month, status)`។
   * សរសេរអនុគមន៍ `execute_safe_select(conn, sql, params=())` ដែលហាម Multi-Statement (`;`), ហាមពាក្យបញ្ជាកែ/លុប (`DROP|DELETE|UPDATE|INSERT|ALTER|PRAGMA`), អនុញ្ញាតតែ `SELECT`/`WITH` និងផ្ទៀងផ្ទាត់ថា Query វាយប្រហារ (`"SELECT 1; DROP TABLE orders;"`) ត្រូវបានទប់ស្កាត់!

2. **($5$ ពិន្ទុ) Analytical SQL Query (CTE + `LEFT JOIN` ត្រឹមត្រូវ + `LAG()` MoM Growth)៖**
   * សរសេរ SQL Query ប្រើ CTE + **`LAG(revenue, 1) OVER (ORDER BY order_month)`** ដើម្បីគណនាចំណូលប្រចាំខែ (តែ `status = 'completed'`) និងភាគរយកំណើនប្រចាំខែ `mom_growth_pct` ព្រមទាំងបង្ហាញ `EXPLAIN QUERY PLAN` ផ្ទៀងផ្ទាត់ការប្រើ Index។

3. **($5$ ពិន្ទុ) Filter-Aware Hybrid Vector + TF-IDF Search Engine (RRF)៖**
   * សរសេរថ្នាក់ `HybridSearchEngine` ដែលរក្សាទុកឯកសារមាន Metadata (`department`, `year`), ធ្វើ **Pre-Filtering តាម Metadata** មុនគណនា **Normalized Dense Cosine** + **Sparse TF-IDF** រួចផ្សំលំដាប់តាម **Reciprocal Rank Fusion ($k_{\text{rrf}} = 60$)** និងត្រឡប់លទ្ធផលជា Pydantic `SearchHit` Model។

4. **($5$ ពិន្ទុ) Leak-Free Scikit-Learn Preprocessing Pipeline (Temporal Split + Cyclical Encoding)៖**
   * សរសេរ `ColumnTransformer` + `Pipeline` លើទិន្នន័យតារាងមាន `amount` (មាន `NaN`), `hour` ($0$–$23$) និង `region` ដោយអនុវត្ត៖ `SimpleImputer(strategy="median", add_indicator=True)` + `RobustScaler()` លើ `amount`, Cyclical `sin`/`cos` លើ `hour`, និង `OneHotEncoder(handle_unknown="ignore", sparse_output=False)` លើ `region` រួចផ្ទៀងផ្ទាត់ថាទិន្នន័យថ្មីដែលមាន `region="Kampot"` (Unseen) និង `amount=np.nan` អាច `.transform()` បានដោយមិនគាំង!

---

# មគ្គុទ្ទេសក៍ចម្លើយ និងតារាងដាក់ពិន្ទុ (Official Answer Key & Solutions Guide)

## ចម្លើយផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ)

| សំណួរ | ចម្លើយ | ការពន្យល់សង្ខេប |
| :---: | :---: | :--- |
| **១** | **ខ** | Min-Heap ទំហំ $k$ រក្សាទុកតែ $k$ ធាតុក្នុង RAM ($O(k)$ Space) និងចំណាយ $O(n \log k)$ Time។ |
| **២** | **ខ** | `@functools.wraps(func)` រក្សា `__name__` និង `__doc__` ដែល AI Agent Tool Calling ត្រូវអានបង្កើត Schema។ |
| **៣** | **គ** | $6$ សំណើរត់ម្តង $2$ ព្រមគ្នា (`Semaphore(2)`) $\implies \lceil 6/2 \rceil = 3$ ជុំ $\times 0.4\text{ s} = \mathbf{1.2\text{ s}}$។ |
| **៤** | **គ** | `ProcessPoolExecutor` បង្កើត OS Processes ដាច់គ្នា (មាន GIL ផ្ទាល់ខ្លួន) ទើបរត់ Multi-Core លើ CPU-Bound បាន។ |
| **៥** | **ក** | Mocking ផ្តល់តេស្តលឿន, ប្រាកដប្រជា $100\%$, ឥតគិតថ្លៃ API និងដំណើរការ Offline ក្នុង CI/CD។ |
| **៦** | **គ** | Basic Slicing (`a[1:5, ::2]`) ត្រឡប់ **View (Zero-Copy)** ចំណែក Masking, Fancy Indexing និង `flatten()` ត្រឡប់ Copy។ |
| **៧** | **ក** | បំពេញ `1` ខាងឆ្វេង: `(8, 1, 6, 1)` + `(1, 7, 1, 5)` $\implies \mathbf{(8, 7, 6, 5)}$។ |
| **៨** | **ខ** | `.transform()` ផ្សាយលទ្ធផលក្រុមត្រឡប់មកទំហំជួរដេកដើមបេះបិទ ដើម្បីភ្ជាប់ផ្ទាល់ចូល `df` ឬ `.fillna()`។ |
| **៩** | **ខ** | **Predicate Pushdown** រុញលក្ខខណ្ឌ `filter` ទៅប្រៀបធៀបនឹង Row Group Metadata (`min`/`max`) ក្នុង Parquet។ |
| **១០** | **គ** | ការបាត់បង់អាស្រ័យលើតម្លៃដែលបាត់ផ្ទាល់គឺ **MNAR** $\implies$ ត្រូវបើក `add_indicator=True` ដើម្បីរក្សាសញ្ញា។ |
| **១១** | **ក** | Anscombe's Quartet បង្ហាញថាស្ថិតិសង្ខេបដូចគ្នាអាចមានរូបរាងក្រាហ្វខុសគ្នាស្រឡះ (ត្រូវធ្វើ Visual EDA ជានិច្ច)។ |
| **១២** | **ខ** | `@st.cache_resource` សម្រាប់ Global Singleton (ML Models/DB Connections); `@st.cache_data` សម្រាប់ Serializable DataFrames។ |
| **១៣** | **ក** | `WHERE` រត់មុន `GROUP BY` និង `SELECT` ដូច្នេះត្រូវប្រើ `HAVING SUM(salary) > 50000`។ |
| **១៤** | **ខ** | បង្កើន `efSearch` ពង្រីកបញ្ជីស្វែងរកលើក្រាហ្វ HNSW $\implies$ **Recall@k កើនឡើង តែ Latency ក៏កើនឡើងបន្តិច**។ |
| **១៥** | **ក** | **Post-Filtering Starvation**: Top-$5$ ដើមអាចសុទ្ធតែជារបស់ Tenants ផ្សេង ធ្វើឱ្យចម្រាញ់សល់ $0$ (ត្រូវប្រើ Filter-Aware Pre-Filter)។ |

## ចម្លើយផ្នែកទី ២៖ លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម ($30$ ពិន្ទុ)

### ដំណោះស្រាយលំហាត់ទី ១ ($10$ ពិន្ទុ)

**១. Async AI Agent Tools Latency ($10$ សំណើ, $0.25\text{ s}$ ក្នុង $1$ សំណើ) ($5$ ពិន្ទុ)៖**

* **ក) Sequential Loop:** $10 \times 0.25\text{ s} = \mathbf{2.50\text{ s}}$
* **ខ) Unlimited `asyncio.gather`:** $\max(0.25, \dots, 0.25) = \mathbf{0.25\text{ s}}$ ($10\times$ លឿនជាង!)
* **គ) `asyncio.Semaphore(4)`:** ចែកជា $\lceil 10 / 4 \rceil = 3$ ជុំ ($4 + 4 + 2$) $\implies 3 \times 0.25\text{ s} = \mathbf{0.75\text{ s}}$។
* **ហេតុផលហាមប្រើ `time.sleep(0.25)`៖** `time.sleep` បិទគាំង (Block) OS Thread នៃ Event Loop ទាំងមូល ធ្វើឱ្យ Tasks ផ្សេងៗមិនអាចឆ្លាស់វេនរត់បានទេ (ធ្លាក់ត្រឡប់ទៅ $2.50\text{ s}$ ដូច Sequential — ត្រូវប្រើ `await asyncio.sleep(0.25)` ឬ `await asyncio.to_thread(...)`)។

**២. `LLMPromptLRUCache` (`OrderedDict`, `capacity = 3`) ($5$ ពិន្ទុ)៖**

1. `put("A", 1)` $\to$ `[A]`
2. `put("B", 2)` $\to$ `[A, B]`
3. `put("C", 3)` $\to$ `[A, B, C]`
4. `get("A")` $\to$ ត្រឡប់ **`1`**, រំកិល `A` ទៅចុង (MRU) $\to$ `[B, C, A]` (ឥឡូវ `B` ជា LRU!)
5. `put("D", 4)` $\to$ ពេញ Capacity លុប LRU គឺ **`B`** ចោល $\to$ `[C, A, D]`
6. `get("B")` $\to$ ត្រឡប់ **`None`** (Cache Miss!)

* **Time Complexity:** ទាំង `get()` (`move_to_end`) និង `put()` (`popitem(last=False)`) ក្នុង `OrderedDict` ចំណាយពេល **$O(1)$**!

### ដំណោះស្រាយលំហាត់ទី ២ ($10$ ពិន្ទុ)

**១. NumPy Strides & Accidental Broadcasting ($5$ ពិន្ទុ)៖**

* **ក) `A.strides` សម្រាប់ `(4, 5)` `float32` ($4\text{ bytes}$) ក្នុង C-Order:**
  * រំកិល $1$ ជួរឈរ (axis 1): $4\text{ bytes}$
  * រំកិល $1$ ជួរដេក (axis 0): $5 \times 4 = 20\text{ bytes}$
  * ដូច្នេះ `A.strides = (20, 4)`។
* **ខ) Accidental Broadcasting `(20000, 1) - (20000,)` (`float64` = $8\text{ bytes}$):**
  * លទ្ធផល `err` រីកជាម៉ាទ្រីស **`(20000, 20000)`** ($4 \times 10^8$ ធាតុ)។
  * ទំហំ RAM: $\frac{4 \times 10^8 \times 8}{1024^3} = \frac{3.2 \times 10^9}{1,073,741,824} \approx \mathbf{2.98\text{ GiB}}$ ($\approx 3.2\text{ GB}$)!
  * **កូដកែសម្រួល៖** `err = y_pred.ravel() - y_true` (ទ្រង់ទ្រាយ `(20000,)`, ប្រើ RAM ត្រឹម $160\text{ KB}$!)។

**២. Cyclical Time Encoding & Look-Ahead Leakage ($5$ ពិន្ទុ)៖**

* **ក) កូអរដោនេ $(t_{\sin}, t_{\cos})$ ($T = 24$)៖**
  * $t = 0$: $(\sin 0, \cos 0) = \mathbf{(0, 1)}$
  * $t = 6$: $(\sin \frac{\pi}{2}, \cos \frac{\pi}{2}) = \mathbf{(1, 0)}$
  * $t = 12$: $(\sin \pi, \cos \pi) = \mathbf{(0, -1)}$
  * ចម្ងាយ៖ $d(0, 6) = \sqrt{(1 - 0)^2 + (0 - 1)^2} = \sqrt{2} \approx \mathbf{1.4142}$; $d(0, 12) = \sqrt{(0 - 0)^2 + (-1 - 1)^2} = \mathbf{2.0000}$។
* **ខ) Look-Ahead Leakage:** `rolling(7).mean()` ត្រង់ថ្ងៃទី $t$ រាប់បញ្ចូលតម្លៃគោលដៅ `sales[t]` ខ្លួនឯង ដែលមិនទាន់ដឹងក្នុង Production ទេ។ **កូដកែសម្រួល៖** `df["ma7"] = df["sales"].shift(1).rolling(7).mean()`។

### ដំណោះស្រាយលំហាត់ទី ៣ ($10$ ពិន្ទុ)

**១. SQL Window Ranking លើ `[500, 400, 400, 300]` ($4$ ពិន្ទុ)៖**

* `ROW_NUMBER()` $\to$ `[1, 2, 3, 4]`
* `RANK()` $\to$ `[1, 2, 2, 4]` (រំលងលេខ `3`)
* `DENSE_RANK()` $\to$ `[1, 2, 2, 3]` (មិនរំលងលេខទេ)
* **សម្រាប់ Deduplication:** ត្រូវប្រើ **`ROW_NUMBER()`** (filter `WHERE rn = 1`) ព្រោះវាធានាត្រឡប់ **តែ $1$ ជួរគត់** ក្នុង $1$ `user_id` ទោះមាន Timestamp ឬតម្លៃស្ទួនគ្នាក៏ដោយ!

**២. Hybrid Search RRF & Vector RAM Estimation ($6$ ពិន្ទុ)៖**

* **ក) RRF ($k_{\text{rrf}} = 60$)៖**
  * $\text{RRF}(\text{Doc\_1}) = \frac{1}{60 + 1} + \frac{1}{60 + 4} = \frac{1}{61} + \frac{1}{64} \approx 0.01639 + 0.01563 = \mathbf{0.03202}$
  * $\text{RRF}(\text{Doc\_2}) = \frac{1}{60 + 2} + \frac{1}{60 + 2} = \frac{2}{62} \approx \mathbf{0.03226}$
  * **ឈ្នះលេខ $1$៖** **`Doc_2`** ($0.03226 > 0.03202$) ព្រោះជាប់ចំណាត់ថ្នាក់ខ្ពស់ជាប់លាប់ទាំង Dense និង Sparse!
* **ខ) Raw Vector RAM ($N = 10^6, d = 768$)៖**
  * **`float32` ($4\text{ bytes}$):** $\frac{10^6 \times 768 \times 4}{1024^3} = \frac{3,072,000,000}{1,073,741,824} \approx \mathbf{2.861\text{ GiB}}$
  * **`int8` SQ8 ($1\text{ byte}$, តូចជាង $4\times$):** $\frac{2.861}{4} \approx \mathbf{0.715\text{ GiB}}$ (សន្សំ RAM $75\%$!)។

## ចម្លើយផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ ($20$ ពិន្ទុ)

### ករណីទី ១ ($5$ ពិន្ទុ)

* **កំហុសទី ១ (Mutable Default Argument):** `history: list[str] = []` ត្រូវបានបង្កើតតែម្តងគត់ពេល `def __init__` ដូច្នេះគ្រប់ Objects ទាំងអស់ចែករំលែក List តែមួយ (Cross-User Data Leak!)។
* **កំហុសទី ២ (Blocking Event Loop):** `time.sleep(1.0)` បិទគាំង OS Thread នៃ `asyncio` Event Loop (ត្រូវប្រើ `await asyncio.sleep(1.0)` ឬ `await asyncio.to_thread(...)`)។
* **កូដកែសម្រួល៖**

```python
import asyncio

class AgentSession:
    def __init__(self, user_id: str, history: list[str] | None = None) -> None:
        self.user_id = user_id
        self.history = list(history) if history is not None else []

async def fetch_external_tool(tool_name: str) -> str:
    await asyncio.sleep(1.0)
    return f"Result from {tool_name}"
```

### ករណីទី ២ ($5$ ពិន្ទុ)

* **កំហុសទី ១ (Chained Indexing):** `df[...]["price"] = ...` កែប្រែលើ Temporary Copy (មិនកែតារាងដើមក្រោម Copy-on-Write) $\to$ ត្រូវប្រើ `.loc` តែមួយជំហាន។
* **កំហុសទី ២ (Many-to-Many Merge Explosion):** ភ្លេចសម្អាតជួរស្ទួនក្នុង `customers` និងភ្លេចដាក់ `validate="many_to_one"` ក្នុង `pd.merge` ដើម្បីចាប់កំហុស Key ស្ទួនភ្លាមៗ។
* **កូដកែសម្រួល៖**

```python
df.loc[df["category"] == "Tech", "price"] *= 0.90

customers_clean = customers.drop_duplicates(subset=["customer_id"], keep="last")
merged = pd.merge(orders, customers_clean, on="customer_id", how="left", validate="many_to_one")
```

### ករណីទី ៣ ($5$ ពិន្ទុ)

* **កំហុសទី ១ (Eager OOM):** `pl.read_parquet` ផ្ទុកឯកសារ $30\text{ GB}$ ទាំងមូលចូល RAM $16\text{ GB}$ ភ្លាមៗ $\to$ ត្រូវប្រើ Lazy `pl.scan_parquet(...)` + `.collect(engine="streaming")`។
* **កំហុសទី ២ (Python UDF `.map_elements()`):** បង្ខំឱ្យ Polars រត់ក្នុង Python Interpreter ជាប់ GIL $\to$ ត្រូវប្រើ Native Rust Expression `pl.when().then().otherwise()`។
* **កូដកែសម្រួល៖**

```python
import polars as pl

res = (
    pl.scan_parquet("huge_30gb_logs.parquet")
    .filter(pl.col("year") == 2026)
    .with_columns(
        pl.when(pl.col("amount") > 100.0)
        .then(pl.col("amount") * 0.9)
        .otherwise(pl.col("amount"))
        .alias("net")
    )
    .collect(engine="streaming")
)
```

### ករណីទី ៤ ($5$ ពិន្ទុ)

* **កំហុសទី ១ (SQL Injection + `LEFT JOIN` Trap):** ប្រើ f-string `'{region}'` បើកចន្លោះ SQL Injection (ត្រូវប្រើ Parameterized `?`) និងដាក់ `o.status = 'completed'` ក្នុង `WHERE` ដែលលុបជួរ `NULL` ធ្វើឱ្យ `LEFT JOIN` ក្លាយជា `INNER JOIN` (ត្រូវលើកទៅដាក់ក្នុង `ON`)។
* **កំហុសទី ២ (Missing $L_2$ Normalization in FAISS IP):** `IndexFlatIP` គណនា Inner Product ($\Vert\mathbf{q}\Vert\Vert\mathbf{v}\Vert\cos\theta$) ដូច្នេះត្រូវហៅ `faiss.normalize_L2(...)` លើទាំង Documents និង Query មុនទើបស្មើ Cosine Similarity។
* **កូដកែសម្រួល៖**

```python
def get_region_spending_safe(conn, region: str):
    sql = """
        SELECT u.full_name, COALESCE(SUM(o.amount), 0) AS total
        FROM users u
        LEFT JOIN orders o
            ON u.user_id = o.user_id AND o.status = 'completed'
        WHERE u.region = ?
        GROUP BY u.user_id, u.full_name
    """
    return conn.execute(sql, (region,)).fetchall()

faiss.normalize_L2(raw_doc_vectors)
faiss.normalize_L2(raw_query_vector)
index = faiss.IndexFlatIP(128)
index.add(raw_doc_vectors)
scores, ids = index.search(raw_query_vector, k=5)
```

## ចម្លើយផ្នែកទី ៤៖ កូដដំណោះស្រាយលំហាត់វិស្វកម្មសំយោគ ($20$ ពិន្ទុ)

```python
from __future__ import annotations

import re
import sqlite3
import numpy as np
import pandas as pd
from pydantic import BaseModel, Field
from sklearn.compose import ColumnTransformer
from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.impute import SimpleImputer
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import FunctionTransformer, OneHotEncoder, RobustScaler

# ==============================================================================
# ១. SQLite Schema + B-Tree Index + Read-Only SQL Guardrail (5 ពិន្ទុ)
# ==============================================================================
_FORBIDDEN_SQL = re.compile(
    r"\b(DROP|DELETE|UPDATE|INSERT|ALTER|CREATE|ATTACH|DETACH|PRAGMA|REPLACE|VACUUM)\b",
    re.IGNORECASE,
)


def init_db() -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.execute("PRAGMA foreign_keys = ON;")
    with conn:
        conn.executescript("""
            CREATE TABLE users (
                user_id INTEGER PRIMARY KEY,
                region TEXT NOT NULL
            );
            CREATE TABLE orders (
                order_id INTEGER PRIMARY KEY,
                user_id INTEGER NOT NULL,
                order_month TEXT NOT NULL,
                amount REAL NOT NULL CHECK (amount >= 0),
                status TEXT NOT NULL,
                FOREIGN KEY (user_id) REFERENCES users(user_id)
            );
            CREATE INDEX idx_orders_month_status ON orders(order_month, status);
        """)
        conn.executemany("INSERT INTO users VALUES (?, ?);", [(1, "Phnom Penh"), (2, "Siem Reap"), (3, "Battambang")])
        conn.executemany(
            "INSERT INTO orders VALUES (?, ?, ?, ?, ?);",
            [
                (101, 1, "2026-01", 1000.0, "completed"),
                (102, 2, "2026-01",  500.0, "cancelled"),
                (103, 1, "2026-02", 1200.0, "completed"),
                (104, 2, "2026-02",  300.0, "completed"),
                (105, 1, "2026-03", 1800.0, "completed"),
            ],
        )
    return conn


def execute_safe_select(conn: sqlite3.Connection, sql: str, params: tuple = ()) -> pd.DataFrame:
    cleaned = sql.strip().rstrip(";")
    if ";" in cleaned:
        raise ValueError("Multi-statement SQL blocked!")
    if not re.match(r"^(SELECT|WITH)\b", cleaned, re.IGNORECASE):
        raise ValueError("Only read-only SELECT/WITH queries are allowed!")
    if _FORBIDDEN_SQL.search(cleaned):
        raise ValueError("Forbidden write/DDL SQL keyword detected!")
    return pd.read_sql_query(cleaned, conn, params=params)


# ==============================================================================
# ២. Analytical SQL (CTE + LAG MoM Growth + EXPLAIN QUERY PLAN) (5 ពិន្ទុ)
# ==============================================================================
MOM_SQL = """
WITH monthly AS (
    SELECT
        order_month,
        COUNT(order_id) AS tx_count,
        ROUND(SUM(amount), 2) AS revenue
    FROM orders
    WHERE status = 'completed'
    GROUP BY order_month
)
SELECT
    order_month,
    tx_count,
    revenue,
    ROUND(
        (revenue - LAG(revenue, 1) OVER (ORDER BY order_month)) * 100.0
        / LAG(revenue, 1) OVER (ORDER BY order_month),
        2
    ) AS mom_growth_pct
FROM monthly
ORDER BY order_month
"""


# ==============================================================================
# ៣. Filter-Aware Hybrid Vector + TF-IDF Search Engine (RRF) (5 ពិន្ទុ)
# ==============================================================================
class SearchHit(BaseModel):
    doc_id: str
    department: str
    year: int
    rrf_score: float = Field(..., ge=0.0)
    text: str


class HybridSearchEngine:
    def __init__(self, docs: list[dict]) -> None:
        self.docs = docs
        raw_vecs = np.array([d["vec"] for d in docs], dtype=np.float32)
        self.dense_mat = raw_vecs / (np.linalg.norm(raw_vecs, axis=1, keepdims=True) + 1e-12)
        self.tfidf = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
        self.sparse_mat = self.tfidf.fit_transform([d["text"] for d in docs]).toarray()

    def search(
        self, query: str, query_vec: np.ndarray, department: str = "ALL", min_year: int = 2025, top_k: int = 2, k_rrf: int = 60
    ) -> list[SearchHit]:
        # Filter-Aware Pre-Filtering (ការពារ Post-Filtering Starvation!)
        valid_idx = [
            i for i, d in enumerate(self.docs)
            if (department == "ALL" or d["department"] == department) and d["year"] >= min_year
        ]
        if not valid_idx:
            return []

        q_d = query_vec / (np.linalg.norm(query_vec) + 1e-12)
        q_s = self.tfidf.transform([query]).toarray()[0]

        d_order = [valid_idx[i] for i in np.argsort(self.dense_mat[valid_idx] @ q_d)[::-1]]
        s_order = [valid_idx[i] for i in np.argsort(self.sparse_mat[valid_idx] @ q_s)[::-1]]

        rrf_scores: dict[int, float] = {}
        for ranking in (d_order, s_order):
            for rank_pos, idx in enumerate(ranking, start=1):
                rrf_scores[idx] = rrf_scores.get(idx, 0.0) + 1.0 / (k_rrf + rank_pos)

        ranked = sorted(rrf_scores.items(), key=lambda x: x[1], reverse=True)[:top_k]
        return [
            SearchHit(
                doc_id=self.docs[i]["id"],
                department=self.docs[i]["department"],
                year=self.docs[i]["year"],
                rrf_score=round(sc, 5),
                text=self.docs[i]["text"],
            )
            for i, sc in ranked
        ]


# ==============================================================================
# ៤. Leak-Free Preprocessing Pipeline (Temporal Split + Cyclical Encoding) (5 ពិន្ទុ)
# ==============================================================================
def encode_hour_cyclical(arr: np.ndarray) -> np.ndarray:
    h = np.asarray(arr, dtype=np.float64)
    return np.hstack([np.sin(2.0 * np.pi * h / 24.0), np.cos(2.0 * np.pi * h / 24.0)])


def build_feature_pipeline() -> ColumnTransformer:
    return ColumnTransformer(
        transformers=[
            ("amt", Pipeline([("imp", SimpleImputer(strategy="median", add_indicator=True)), ("sc", RobustScaler())]), ["amount"]),
            ("cyc", FunctionTransformer(encode_hour_cyclical, validate=False), ["hour"]),
            ("cat", OneHotEncoder(handle_unknown="ignore", sparse_output=False), ["region"]),
        ],
        remainder="drop",
    )


if __name__ == "__main__":
    # ផ្ទៀងផ្ទាត់ភារកិច្ច ១ & ២
    conn = init_db()
    try:
        execute_safe_select(conn, "SELECT 1; DROP TABLE orders;")
        raise AssertionError("Guardrail failed to block SQL injection!")
    except ValueError as err:
        print(f"[Task 1] SQL Guardrail Verified : {err}")

    mom_df = execute_safe_select(conn, MOM_SQL)
    plan = conn.execute(f"EXPLAIN QUERY PLAN {MOM_SQL}").fetchall()
    print("\n[Task 2] MoM Completed Revenue (CTE + LAG):")
    print(mom_df.to_string(index=False))
    print("Query Plan:", " | ".join(str(r[3]) for r in plan))

    # ផ្ទៀងផ្ទាត់ភារកិច្ច ៣
    docs = [
        {"id": "D1", "department": "Eng", "year": 2026, "vec": [0.95, 0.1], "text": "Fix ERR-5012 SQLite lock via WAL mode"},
        {"id": "D2", "department": "Eng", "year": 2025, "vec": [0.90, 0.2], "text": "Legacy SQLite notes 2025"},
        {"id": "D3", "department": "HR",  "year": 2026, "vec": [0.10, 0.95], "text": "Annual leave 18 days policy 2026"},
    ]
    engine = HybridSearchEngine(docs)
    hits = engine.search("ERR-5012 lock", np.array([0.95, 0.1], dtype=np.float32), department="Eng", min_year=2026, top_k=2)
    print("\n[Task 3] Filter-Aware Hybrid RRF Search (Eng, year >= 2026):")
    for h in hits:
        print(" ", h.model_dump())

    # ផ្ទៀងផ្ទាត់ភារកិច្ច ៤
    train_df = pd.DataFrame({
        "amount": [100.0, np.nan, 250.0, 400.0, 150.0],
        "hour": [0, 6, 12, 18, 23],
        "region": ["Phnom Penh", "Siem Reap", "Phnom Penh", "Battambang", "Siem Reap"],
    })
    prod_new_df = pd.DataFrame({"amount": [np.nan], "hour": [23], "region": ["Kampot"]})
    pipe = build_feature_pipeline().fit(train_df)
    X_new = pipe.transform(prod_new_df)
    print(f"\n[Task 4] Leak-Free Pipeline Inference on Unseen ('Kampot', NaN) -> Shape: {X_new.shape} | Values: {np.round(X_new[0], 3).tolist()}")
    conn.close()
```