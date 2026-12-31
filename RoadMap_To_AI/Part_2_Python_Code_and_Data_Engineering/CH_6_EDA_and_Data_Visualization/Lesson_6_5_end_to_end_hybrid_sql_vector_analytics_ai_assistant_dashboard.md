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

### មេរៀនទី ៦.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៦ និងផ្នែកទី ២៖ ការកសាង End-to-End Hybrid SQL + Vector Analytics & AI Assistant Dashboard
*(Chapter 6 & Part 2 Capstone Lab: Building an End-to-End Hybrid SQL + Vector Analytics & AI Assistant Dashboard)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **SQLite (`sqlite3`)**, **NumPy**, **Scikit-Learn (TF-IDF)**, **Pandas**, **Plotly**, **Streamlit**, **Pydantic v2**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៦ និងផ្នែកទី ២ នេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **រចនាស្ថាបត្យកម្មទិន្នន័យកូនកាត់ (Hybrid Data Architecture)** ដែលរួមបញ្ចូលគ្នារវាង **Relational SQL Database** (សម្រាប់ទិន្នន័យតារាងមានរចនាសម្ព័ន្ធ និងការគណនាស្ថិតិជាក់លាក់) និង **Hybrid Vector Search Engine** (Dense + Sparse + RRF + Filter-Aware Metadata) សម្រាប់ឯកសារអត្ថបទ។
2. **អនុវត្តស្រទាប់សុវត្ថិភាពកម្រិតផលិតកម្ម (Production Guardrails)** រួមមាន **Read-Only SQL Validation**, ការការពារ SQL Injection ដោយ Parameterized Queries, ការកំណត់ `LIMIT` និងការត្រួតពិនិត្យទិន្នន័យដោយ **Pydantic v2**។
3. **សំយោគចំណេះដឹងទាំងអស់នៃជំពូកទី ៦ (មេរៀន ៦.១–៦.៤)** ដើម្បីកសាង **Interactive Hybrid Analytics & AI Assistant Dashboard** ពេញលេញដោយប្រើ **Streamlit** (`@st.cache_resource`, `@st.cache_data`, `st.session_state`, `st.write_stream`) និង **Plotly**។
4. **វិភាគ និងដោះស្រាយបញ្ហាវិស្វកម្មជាក់ស្តែង** ក្នុងប្រព័ន្ធ Hybrid AI Apps ដូចជា SQLite Thread Safety (`check_same_thread`), Caching Pitfalls និងការបែងចែកសំណួរអ្នកប្រើប្រាស់ (Query Routing) រវាង SQL Analytics និង Semantic RAG។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (Hybrid Architecture) — ១.៥ ម៉ោង

នៅក្នុងប្រព័ន្ធ AI កម្រិតសហគ្រាសពិតប្រាកដ (Enterprise AI Agents & Analytics Platforms) អ្នកប្រើប្រាស់តែងតែសួរសំណួរ $2$ ប្រភេទលាយឡំគ្នា៖
* **សំណួរទិន្នន័យមានរចនាសម្ព័ន្ធ (Structured Analytical Questions)៖** *"តើចំណូលលក់សរុបនៅរាជធានីភ្នំពេញក្នុងត្រីមាសទី ១ កើនឡើងប៉ុន្មានភាគរយ?"* $\implies$ Vector DB មិនអាចបូកសរុបតួលេខបានត្រឹមត្រូវទេ ត្រូវប្រើ **SQL Engine (CTEs + Window Functions + B-Tree Indexes)**!
* **សំណួរអត្ថបទគ្មានរចនាសម្ព័ន្ធ (Unstructured Semantic Questions)៖** *"តើគោលការណ៍ប្តូរទំនិញ ឬដោះស្រាយកំហុស `ERR-5012` មានលក្ខខណ្ឌយ៉ាងដូចម្តេច?"* $\implies$ SQL `LIKE '%...%'` មិនយល់អត្ថន័យទេ ត្រូវប្រើ **Hybrid Vector + Keyword Search (RRF + Metadata Filtering)**!

### ២.១ ស្ថាបត្យកម្ម End-to-End Hybrid SQL + Vector Analytics Dashboard

```
                     ┌──────────────────────────────────────┐
                     │   Streamlit Interactive Web UI       │
                     │  (Sidebar Filters, KPIs, 3 Tabs,     │
                     │   st.session_state AI Chat Stream)   │
                     └──────────────────┬───────────────────┘
                                        │
           ┌────────────────────────────┴────────────────────────────┐
           ▼                                                         ▼
┌─────────────────────────────────┐       ┌─────────────────────────────────────┐
│   1. Structured SQL Engine      │       │   2. Hybrid RAG Retrieval Engine    │
│   (@st.cache_resource: SQLite)  │       │   (@st.cache_resource: Vector+TFIDF)│
│   • Normalized Tables + B-Tree  │       │   • Filter-Aware Metadata Pre-Filter│
│   • CTEs & Window Functions     │       │   • Dense Cosine (L2-Normalized IP) │
│   • Read-Only SQL Guardrail     │       │   • Sparse TF-IDF Keyword Scoring   │
│   • @st.cache_data -> Plotly    │       │   • Reciprocal Rank Fusion (RRF)    │
└─────────────────────────────────┘       └─────────────────────────────────────┘
           │                                                         │
           └────────────────────────────┬────────────────────────────┘
                                        ▼
                     ┌──────────────────────────────────────┐
                     │   Hybrid Intent Router & AI Analyst  │
                     │   • Routes query -> SQL / RAG / Both │
                     │   • Returns Grounded Citations + KPI │
                     └──────────────────────────────────────┘
```

### ២.២ គោលការណ៍វិស្វកម្មស្នូលទាំង ៤ សម្រាប់ Hybrid AI Data Apps

1. **Query Routing (ការបែងចែកផ្លូវសំណួរ)៖** ប្រព័ន្ធត្រូវដឹងថាតើសំណួរអ្នកប្រើប្រាស់ត្រូវការទាញទិន្នន័យពី **SQL** (តួលេខ, ផលបូក, និន្នាការប្រចាំខែ), ពី **Hybrid RAG** (គោលការណ៍, លេខកូដ Error, មគ្គុទ្ទេសក៍) ឬ **ទាំងពីរព្រមគ្នា**។
2. **Defense-in-Depth SQL Guardrails៖** រាល់ SQL Query ដែលបង្កើតដោយអ្នកប្រើប្រាស់ ឬ AI Agent ត្រូវឆ្លងកាត់៖
   * ការផ្ទៀងផ្ទាត់ពាក្យបញ្ជាអនុញ្ញាត (ចាប់ផ្តើមដោយ `SELECT` ឬ `WITH` តែប៉ុណ្ណោះ និងហាមឃាត់ `;` ច្រើនបន្ទាត់ ឬ `DROP/DELETE/UPDATE/INSERT/ALTER/PRAGMA`)។
   * ការដាក់កំហិត `LIMIT` អតិបរមា ដើម្បីការពារការផ្ទុកជួរដេករាប់លានចូល Browser RAM។
3. **Filter-Aware Hybrid Search (គ្មាន Post-Filtering Starvation)៖** នៅពេលអ្នកប្រើប្រាស់ចម្រាញ់ `department == "Support"` ក្នុង Sidebar ប្រព័ន្ធត្រូវចម្រាញ់សំណុំរងឯកសារតាម Metadata **មុនពេល** គណនា Dense + Sparse + RRF ដើម្បីធានាថាបានគ្រប់ Top-$k$ លទ្ធផល និងគ្មានការលេចធ្លាយព័ត៌មានឆ្លងផ្នែក។
4. **Streamlit Caching & SQLite Thread Safety៖** ក្នុង Streamlit សំណើអ្នកប្រើប្រាស់អាចរត់លើ Worker Threads ផ្សេងគ្នា។ ដូច្នេះនៅពេលបង្កើត SQLite connection ក្នុង `@st.cache_resource` ត្រូវកំណត់ `check_same_thread=False` (សម្រាប់ Read-Only Analytics DB) និងរុំ Query នីមួយៗក្នុង `@st.cache_data` ដោយបញ្ជូនប៉ារ៉ាម៉ែត្រតម្លៃ Filter (Hashable) ជា Arguments។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install streamlit plotly pandas numpy scikit-learn pydantic`)*

### ៣.១ ម៉ូឌុល Backend (`hybrid_backend.py`)៖ SQLite RDBMS + Safe SQL Guardrail + Hybrid RRF Engine

រក្សាទុកកូដខាងក្រោមជាឯកសារ **`hybrid_backend.py`** (អាចរត់សាកល្បងឯករាជ្យដោយ `python hybrid_backend.py` ដើម្បីផ្ទៀងផ្ទាត់មុនបើក Streamlit Dashboard)៖

```python
# ឯកសារ៖ hybrid_backend.py
import re
import sqlite3
import numpy as np
import pandas as pd
from pydantic import BaseModel, Field
from sklearn.feature_extraction.text import TfidfVectorizer

# ==============================================================================
# ១. Pydantic Schema សម្រាប់ផ្ទៀងផ្ទាត់លទ្ធផលស្វែងរក Hybrid Search
# ==============================================================================
class RetrievedChunk(BaseModel):
    doc_id: str
    department: str
    year: int
    rrf_score: float = Field(..., ge=0.0)
    dense_rank: int
    sparse_rank: int
    text: str

# ==============================================================================
# ២. Structured SQLite Database + B-Tree Indexing + Read-Only SQL Guardrail
# ==============================================================================
_FORBIDDEN_SQL_PATTERN = re.compile(
    r"\b(DROP|DELETE|UPDATE|INSERT|ALTER|CREATE|ATTACH|DETACH|PRAGMA|REPLACE|VACUUM)\b",
    re.IGNORECASE,
)

def build_analytics_db() -> sqlite3.Connection:
    """បង្កើតមូលដ្ឋានទិន្នន័យ SQLite ក្នុង RAM ជាមួយ B-Tree Indexes សម្រាប់ Analytics។"""
    # check_same_thread=False ចាំបាច់សម្រាប់ Streamlit @st.cache_resource (Read-Only Analytics)
    conn = sqlite3.connect(":memory:", check_same_thread=False)
    conn.execute("PRAGMA foreign_keys = ON;")

    rng = np.random.default_rng(42)
    regions = ["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"]
    categories = ["Electronics", "Software", "Home", "Books"]
    months = ["2026-01", "2026-02", "2026-03", "2026-04", "2026-05", "2026-06"]

    with conn:
        conn.executescript("""
            CREATE TABLE customers (
                customer_id INTEGER PRIMARY KEY,
                region TEXT NOT NULL,
                tier TEXT NOT NULL
            );
            CREATE TABLE orders (
                order_id INTEGER PRIMARY KEY,
                customer_id INTEGER NOT NULL,
                order_month TEXT NOT NULL,
                category TEXT NOT NULL,
                amount REAL NOT NULL CHECK (amount >= 0),
                status TEXT NOT NULL,
                FOREIGN KEY (customer_id) REFERENCES customers(customer_id)
            );
            CREATE INDEX idx_orders_month_cat ON orders(order_month, category);
            CREATE INDEX idx_orders_cust ON orders(customer_id);
        """)

        cust_rows = [
            (i, str(rng.choice(regions)), str(rng.choice(["Gold", "Silver", "Bronze"])))
            for i in range(1, 201)
        ]
        conn.executemany("INSERT INTO customers VALUES (?, ?, ?);", cust_rows)

        order_rows = []
        for oid in range(1, 3001):
            m_idx = int(rng.integers(0, len(months)))
            # បន្ថែមនិន្នាការកំណើនបន្តិចតាមខែ
            base_amt = float(rng.lognormal(mean=4.2 + 0.06 * m_idx, sigma=0.6))
            order_rows.append((
                oid,
                int(rng.integers(1, 201)),
                months[m_idx],
                str(rng.choice(categories)),
                round(base_amt, 2),
                str(rng.choice(["completed", "completed", "completed", "cancelled"])),
            ))
        conn.executemany("INSERT INTO orders VALUES (?, ?, ?, ?, ?, ?);", order_rows)

    return conn

def execute_safe_select(
    conn: sqlite3.Connection,
    sql: str,
    params: tuple = (),
    max_rows: int = 500,
) -> pd.DataFrame:
    """អនុវត្ត SQL Guardrail៖ អនុញ្ញាតតែ SELECT/WITH ១ បន្ទាត់ និងដាក់កំហិតចំនួនជួរដេក។"""
    cleaned = sql.strip().rstrip(";")
    if ";" in cleaned:
        raise ValueError("ហាមដាច់ខាតបញ្ជូន SQL ច្រើនបន្ទាត់ (Multi-Statement Blocked)!")
    if not re.match(r"^(SELECT|WITH)\b", cleaned, re.IGNORECASE):
        raise ValueError("អនុញ្ញាតតែពាក្យបញ្ជា SELECT ឬ WITH (Read-Only) ប៉ុណ្ណោះ!")
    if _FORBIDDEN_SQL_PATTERN.search(cleaned):
        raise ValueError("រកឃើញពាក្យបញ្ជាកែប្រែ/លុបទិន្នន័យដែលត្រូវបានហាមឃាត់!")

    df = pd.read_sql_query(cleaned, conn, params=params)
    return df.head(max_rows)

# ==============================================================================
# ៣. Hybrid RAG Search Engine (Filter-Aware Metadata + Dense + Sparse + RRF)
# ==============================================================================
class HybridKnowledgeEngine:
    """ម៉ាស៊ីនស្វែងរកកូនកាត់ផ្សំ Dense Semantic Embeddings + Sparse TF-IDF ដោយប្រើ RRF។"""

    def __init__(self) -> None:
        # សំណុំឯកសារផ្ទៃក្នុងក្រុមហ៊ុន (មាន Metadata + Normalized 4D Concept Embeddings)
        # 4D Concept Axes: [Refund/Policy, Tech/Error, Analytics/SQL, HR/Leave]
        self.docs: list[dict] = [
            {
                "id": "POL-001", "department": "Support", "year": 2026,
                "text": "គោលការណ៍ប្តូរទំនិញឆ្នាំ ២០២៦ (Return & Refund Policy): អតិថិជនអាចសុំសងប្រាក់វិញក្នុងរយៈពេល ៣០ ថ្ងៃសម្រាប់ទំនិញ Electronics។",
                "vec": [0.97, 0.10, 0.05, 0.05],
            },
            {
                "id": "POL-002", "department": "Support", "year": 2025,
                "text": "គោលការណ៍ប្តូរទំនិញចាស់ឆ្នាំ ២០២៥ (Old Refund Policy): អនុញ្ញាតត្រឹម ១៤ ថ្ងៃប៉ុណ្ណោះ។",
                "vec": [0.95, 0.12, 0.05, 0.05],
            },
            {
                "id": "TECH-409", "department": "Engineering", "year": 2026,
                "text": "Error Code ERR-5012: SQLite database lock timeout during concurrent writes. Fix by enabling WAL mode or Read-Only URI.",
                "vec": [0.05, 0.94, 0.30, 0.05],
            },
            {
                "id": "TECH-410", "department": "Engineering", "year": 2026,
                "text": "Optimizing Vector Search latency with FAISS HNSW efSearch tuning and L2 normalization for Cosine Similarity.",
                "vec": [0.05, 0.96, 0.20, 0.05],
            },
            {
                "id": "DATA-201", "department": "Analytics", "year": 2026,
                "text": "Standard SQL KPI definition: Revenue only includes orders where status = 'completed'. Use LAG() for MoM growth.",
                "vec": [0.10, 0.25, 0.96, 0.05],
            },
            {
                "id": "HR-105", "department": "HR", "year": 2026,
                "text": "គោលការណ៍ឈប់សម្រាកប្រចាំឆ្នាំ ២០២៦ (Annual Leave): បុគ្គលិកពេញសិទ្ធិទទួលបាន ១៨ ថ្ងៃក្នុងមួយឆ្នាំ។",
                "vec": [0.10, 0.05, 0.05, 0.98],
            },
        ]

        # ធ្វើ L2-Normalization លើ Dense Vectors ដើម្បីឱ្យ Inner Product == Cosine Similarity
        raw_vecs = np.array([d["vec"] for d in self.docs], dtype=np.float32)
        self.dense_matrix = raw_vecs / np.linalg.norm(raw_vecs, axis=1, keepdims=True)

        # បង្កើត Sparse TF-IDF Matrix
        self.tfidf = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
        self.sparse_matrix = self.tfidf.fit_transform([d["text"] for d in self.docs]).toarray()

    @staticmethod
    def _encode_query_dense(query: str) -> np.ndarray:
        """ក្លែងធ្វើ Embedding Model 4D សម្រាប់សំណួរអ្នកប្រើប្រាស់ (ក្នុង Production ប្រើ Embedding API)។"""
        q_low = query.lower()
        scores = np.array([0.1, 0.1, 0.1, 0.1], dtype=np.float32)
        if any(w in q_low for w in ("refund", "return", "ប្តូរ", "សងប្រាក់", "policy")):
            scores[0] += 0.9
        if any(w in q_low for w in ("err-", "error", "lock", "hnsw", "vector", "faiss", "latency")):
            scores[1] += 0.9
        if any(w in q_low for w in ("sql", "revenue", "mom", "kpi", "ចំណូល", "completed")):
            scores[2] += 0.9
        if any(w in q_low for w in ("leave", "hr", "ឈប់សម្រាក", "បុគ្គលិក")):
            scores[3] += 0.9
        return scores / np.linalg.norm(scores)

    def search(
        self,
        query: str,
        department: str = "ALL",
        min_year: int = 2025,
        top_k: int = 3,
        k_rrf: int = 60,
    ) -> list[RetrievedChunk]:
        """Filter-Aware Hybrid Search (Pre-Filter Metadata -> Dense + Sparse -> RRF)។"""
        # ជំហាន ១៖ Filter-Aware Pre-filtering ដើម្បីការពារ Starvation!
        valid_indices = [
            i for i, d in enumerate(self.docs)
            if (department == "ALL" or d["department"] == department) and d["year"] >= min_year
        ]
        if not valid_indices:
            return []

        # ជំហាន ២៖ គណនា Dense Cosine Scores និង Sparse TF-IDF Scores តែលើសំណុំរង valid_indices
        q_dense = self._encode_query_dense(query)
        q_sparse = self.tfidf.transform([query]).toarray()[0]

        sub_dense = self.dense_matrix[valid_indices] @ q_dense
        sub_sparse = self.sparse_matrix[valid_indices] @ q_sparse

        dense_order = [valid_indices[i] for i in np.argsort(sub_dense)[::-1]]
        sparse_order = [valid_indices[i] for i in np.argsort(sub_sparse)[::-1]]

        dense_rank_map = {doc_i: r for r, doc_i in enumerate(dense_order, start=1)}
        sparse_rank_map = {doc_i: r for r, doc_i in enumerate(sparse_order, start=1)}

        # ជំហាន ៣៖ Reciprocal Rank Fusion (RRF)
        fused: list[RetrievedChunk] = []
        for doc_i in valid_indices:
            dr = dense_rank_map[doc_i]
            sr = sparse_rank_map[doc_i]
            rrf = (1.0 / (k_rrf + dr)) + (1.0 / (k_rrf + sr))
            d = self.docs[doc_i]
            fused.append(RetrievedChunk(
                doc_id=d["id"],
                department=d["department"],
                year=d["year"],
                rrf_score=round(rrf, 5),
                dense_rank=dr,
                sparse_rank=sr,
                text=d["text"],
            ))

        fused.sort(key=lambda item: item.rrf_score, reverse=True)
        return fused[:top_k]

if __name__ == "__main__":
    # ផ្ទៀងផ្ទាត់ដំណើរការ Backend ទាំង SQL និង Hybrid RAG
    db = build_analytics_db()
    kpi_df = execute_safe_select(db, "SELECT COUNT(*) AS n_orders, ROUND(SUM(amount), 2) AS rev FROM orders WHERE status = 'completed'")
    print("=== SQLite Analytics Check ===")
    print(kpi_df.to_string(index=False))

    rag = HybridKnowledgeEngine()
    hits = rag.search("How to fix ERR-5012 database lock?", min_year=2026, top_k=2)
    print("\n=== Hybrid RRF Search Check ===")
    for h in hits:
        print(f"  [{h.doc_id}] RRF={h.rrf_score:.5f} (Dense#{h.dense_rank}, Sparse#{h.sparse_rank}) -> {h.text}")
```

---

### ៣.២ កម្មវិធី Streamlit + Plotly Hybrid Dashboard (`hybrid_app.py`)

រក្សាទុកកូដខាងក្រោមជាឯកសារ **`hybrid_app.py`** ក្នុងថតតែមួយជាមួយ `hybrid_backend.py` រួចដំណើរការដោយពាក្យបញ្ជា៖ **`streamlit run hybrid_app.py`**

```python
# ឯកសារ៖ hybrid_app.py — ដំណើរការដោយ: streamlit run hybrid_app.py
import time
import pandas as pd
import plotly.express as px
import streamlit as st
from hybrid_backend import HybridKnowledgeEngine, build_analytics_db, execute_safe_select

# ១. ការកំណត់ទំព័រ (ត្រូវហៅមុនគេបង្អស់)
st.set_page_config(page_title="Hybrid SQL + Vector AI Dashboard", page_icon="🚀", layout="wide")

# ២. @st.cache_resource សម្រាប់ Database Connection និង Hybrid Search Engine (Singleton)
@st.cache_resource
def get_db_connection():
    return build_analytics_db()

@st.cache_resource
def get_hybrid_engine():
    return HybridKnowledgeEngine()

# ៣. @st.cache_data សម្រាប់លទ្ធផល SQL Analytics Queries (មិនរត់ SQL ឡើងវិញបើ Filter ដដែល!)
@st.cache_data
def fetch_mom_revenue(_conn, region_filter: str) -> pd.DataFrame:
    """គណនាចំណូលប្រចាំខែ និងភាគរយកំណើន MoM ដោយប្រើ SQL CTE + LAG() Window Function។"""
    where_region = "" if region_filter == "ALL" else "AND c.region = ?"
    params = () if region_filter == "ALL" else (region_filter,)
    sql = f"""
        WITH monthly AS (
            SELECT
                o.order_month,
                COUNT(o.order_id) AS tx_count,
                ROUND(SUM(o.amount), 2) AS revenue
            FROM orders o
            INNER JOIN customers c ON o.customer_id = c.customer_id
            WHERE o.status = 'completed' {where_region}
            GROUP BY o.order_month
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
    return execute_safe_select(_conn, sql, params=params)

@st.cache_data
def fetch_category_breakdown(_conn, region_filter: str) -> pd.DataFrame:
    where_region = "" if region_filter == "ALL" else "AND c.region = ?"
    params = () if region_filter == "ALL" else (region_filter,)
    sql = f"""
        SELECT
            o.category,
            c.tier,
            COUNT(o.order_id) AS orders_count,
            ROUND(SUM(o.amount), 2) AS total_revenue
        FROM orders o
        INNER JOIN customers c ON o.customer_id = c.customer_id
        WHERE o.status = 'completed' {where_region}
        GROUP BY o.category, c.tier
        ORDER BY total_revenue DESC
    """
    return execute_safe_select(_conn, sql, params=params)

# ផ្ទុកធនធានពី Cache
conn = get_db_connection()
rag_engine = get_hybrid_engine()

# ៤. Sidebar Controls
st.sidebar.header("⚙️ Hybrid Dashboard Filters")
sel_region = st.sidebar.selectbox(
    "តំបន់ (SQL Region Filter):",
    options=["ALL", "Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"],
)
sel_dept = st.sidebar.selectbox(
    "ផ្នែកឯកសារ (RAG Metadata Filter):",
    options=["ALL", "Support", "Engineering", "Analytics", "HR"],
)
min_year = st.sidebar.radio("ឆ្នាំឯកសារអប្បបរមា (RAG Year):", options=[2025, 2026], index=1, horizontal=True)

# ទាញទិន្នន័យ SQL ពី Cache
mom_df = fetch_mom_revenue(conn, sel_region)
cat_df = fetch_category_breakdown(conn, sel_region)

# ៥. Executive KPI Row
st.title("🚀 End-to-End Hybrid SQL + Vector Analytics & AI Assistant")
total_rev = float(mom_df["revenue"].sum())
total_tx = int(mom_df["tx_count"].sum())
latest_mom = mom_df["mom_growth_pct"].iloc[-1] if not mom_df.empty else 0.0

k1, k2, k3 = st.columns(3)
k1.metric("ចំណូលសរុប (Completed SQL)", f"${total_rev:,.2f}")
k2.metric("ចំនួនការបញ្ជាទិញជោគជ័យ", f"{total_tx:,}")
k3.metric("កំណើនខែចុងក្រោយ (MoM %)", f"{latest_mom:+.2f}%")

# ៦. Tabs ទាំង ៣ នៃប្រព័ន្ធ
tab_sql, tab_rag, tab_agent = st.tabs([
    "📊 1. SQL & Plotly Analytics",
    "🔎 2. Hybrid Vector RAG Explorer",
    "🤖 3. Hybrid AI Assistant Chat",
])

with tab_sql:
    c_left, c_right = st.columns(2)
    with c_left:
        fig_line = px.line(
            mom_df, x="order_month", y="revenue", markers=True,
            hover_data={"mom_growth_pct": True, "tx_count": True},
            title=f"Monthly Completed Revenue Trend ({sel_region})",
            template="plotly_white",
        )
        st.plotly_chart(fig_line, use_container_width=True)
    with c_right:
        fig_bar = px.bar(
            cat_df, x="category", y="total_revenue", color="tier", barmode="group",
            title=f"Revenue by Category & Customer Tier ({sel_region})",
            template="plotly_white",
        )
        st.plotly_chart(fig_bar, use_container_width=True)

    with st.expander("🛡️ សាកល្បង Read-Only SQL Sandbox (មាន SQL Guardrail ការពារ)"):
        user_sql = st.text_area(
            "សរសេរ SQL SELECT Query:",
            value="SELECT category, COUNT(*) AS n, ROUND(AVG(amount), 2) AS avg_amt FROM orders WHERE status='completed' GROUP BY category ORDER BY avg_amt DESC",
        )
        if st.button("ដំណើរការ SQL"):
            try:
                res_df = execute_safe_select(conn, user_sql)
                st.dataframe(res_df, use_container_width=True)
            except Exception as exc:
                st.error(f"SQL Guardrail Blocked: {exc}")

with tab_rag:
    st.subheader("Filter-Aware Hybrid Search (Dense Cosine + Sparse TF-IDF + RRF)")
    rag_query = st.text_input("វាយសំណួរស្វែងរកឯកសារ ឬលេខកូដ Error:", value="How to fix ERR-5012 database lock?")
    hits = rag_engine.search(rag_query, department=sel_dept, min_year=min_year, top_k=3)

    if not hits:
        st.warning("រកមិនឃើញឯកសារដែលត្រូវនឹង Metadata Filter បច្ចុប្បន្នទេ!")
    else:
        for h in hits:
            st.info(
                f"**[{h.doc_id}]** ({h.department}, {h.year}) | "
                f"**RRF Score:** `{h.rrf_score:.5f}` (Dense Rank #{h.dense_rank}, Sparse Rank #{h.sparse_rank})\n\n"
                f"{h.text}"
            )

with tab_agent:
    if "hybrid_messages" not in st.session_state:
        st.session_state["hybrid_messages"] = [
            {"role": "assistant", "content": "សួស្តី! សួរខ្ញុំអំពី **ចំណូល/ស្ថិតិលក់ (SQL)** ឬ **គោលការណ៍/Error Code (Hybrid RAG)**!"}
        ]

    for m in st.session_state["hybrid_messages"]:
        with st.chat_message(m["role"]):
            st.markdown(m["content"])

    if prompt := st.chat_input("ឧ. 'តើចំណូលសរុបប៉ុន្មាន?' ឬ 'ដោះស្រាយ ERR-5012 យ៉ាងដូចម្តេច?'"):
        st.session_state["hybrid_messages"].append({"role": "user", "content": prompt})
        with st.chat_message("user"):
            st.markdown(prompt)

        # Hybrid Intent Router: កំណត់ផ្លូវសំណួរទៅ SQL ឬ Hybrid RAG
        p_low = prompt.lower()
        if any(k in p_low for k in ("ចំណូល", "revenue", "sales", "លក់", "orders", "កំណើន")):
            answer = (
                f"**[Routed to SQL Analytics Engine — Region: {sel_region}]**\n\n"
                f"ចំណូលសរុបនៃការបញ្ជាទិញជោគជ័យគឺ **${total_rev:,.2f}** (ពី **{total_tx:,}** ប្រតិបត្តិការ) "
                f"ជាមួយកំណើនខែចុងក្រោយ **{latest_mom:+.2f}%**។"
            )
        else:
            top_hits = rag_engine.search(prompt, department=sel_dept, min_year=min_year, top_k=2)
            if top_hits:
                citations = "\n".join(f"- **[{h.doc_id} | {h.year}]** {h.text}" for h in top_hits)
                answer = f"**[Routed to Hybrid RAG Engine — Filter: {sel_dept}, Year >= {min_year}]**\n\n{citations}"
            else:
                answer = "មិនមានឯកសារត្រូវនឹង Filter បច្ចុប្បន្នទេ។ សូមសាកល្បងប្តូរ Filter ទៅ `ALL`។"

        def stream_tokens():
            for token in answer.split(" "):
                yield token + " "
                time.sleep(0.02)

        with st.chat_message("assistant"):
            full_text = st.write_stream(stream_tokens())
        st.session_state["hybrid_messages"].append({"role": "assistant", "content": full_text})
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន ជំពូកទី ៦ និងផ្នែកទី ២ (Chapter 6 & Part 2 Summary)

* **ស្ថាបត្យកម្ម Hybrid SQL + Vector RAG** រួមបញ្ចូលភាពសុក្រឹតនៃ **RDBMS SQL** (CTEs, Window Functions, B-Tree Indexes, Read-Only Guardrails) ជាមួយការយល់អត្ថន័យនៃ **Hybrid Search (Dense + Sparse + RRF + Filter-Aware Metadata)** ហើយបង្ហាញតាមរយៈ **Streamlit + Plotly**។
* **ការសំយោគជំពូកទី ៦ ទាំងមូល (៣៥ ម៉ោង)៖**
  * *មេរៀន ៦.១ (EDA, Matplotlib & Seaborn)* $\to$ Systematic EDA, Anscombe's Quartet, OO API និង ML Diagnostic Plots។
  * *មេរៀន ៦.២ (Plotly & Streamlit)* $\to$ Interactive WebGL Visualization, `@st.cache_data`, `@st.cache_resource` និង `st.session_state`។
  * *មេរៀន ៦.៣ (RDBMS & Advanced SQL)* $\to$ ACID, Joins, CTEs, Window Functions, B-Tree Indexing និងការការពារ SQL Injection។
  * *មេរៀន ៦.៤ & ៦.៥ (Vector DBs & Hybrid Capstone)* $\to$ FAISS/HNSW, ChromaDB, Filter-Aware Metadata, Hybrid RRF និងការកសាង End-to-End Hybrid AI Dashboard។

### សង្ខេបរួមនៃផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ (១០០ ម៉ោង)

ការបញ្ចប់មេរៀនទី ៦.៥ នេះ គឺជាការបិទបញ្ចប់ **ផ្នែកទី ២ ទាំងមូល ($100$ ម៉ោង)** ដែលផ្តល់នូវសមត្ថភាពវិស្វកម្មទិន្នន័យ និងកម្មវិធី Python ពេញលេញសម្រាប់វិស្វករ ML & AI Agent៖
1. **ជំពូកទី ៤ (៣០ ម៉ោង)៖** Big-O & Data Structures, OOP/Decorators/Generators, `asyncio` Concurrency, Pydantic v2, Structured Logging, `pytest` និង `pyproject.toml` Packaging។
2. **ជំពូកទី ៥ (៣៥ ម៉ោង)៖** High-Performance NumPy, Advanced Pandas, Polars/Arrow/Parquet/DuckDB, Leak-Free Feature Engineering និង Medallion Pipelines។
3. **ជំពូកទី ៦ (៣៥ ម៉ោង)៖** Systematic EDA, Matplotlib/Seaborn/Plotly/Streamlit, Advanced SQL/Indexing និង Vector Databases/Hybrid RAG។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៦ (Chapter 6 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាប្រព័ន្ធ Enterprise AI Assistant មិនអាចប្រើ **Vector Database តែមួយមុខ** ដើម្បីឆ្លើយគ្រប់សំណួរអាជីវកម្មទាំងអស់ (ឧ. ការគណនាផលបូកចំណូលប្រចាំត្រីមាស ឬកំណើន MoM%)? តើ **Hybrid SQL + Vector Architecture** ដោះស្រាយបញ្ហានេះយ៉ាងដូចម្តេច?
2. នៅក្នុងឯកសារ `hybrid_app.py` (ផ្នែក ៣.២) ហេតុអ្វីបានជាយើងដាក់សញ្ញា `_` នៅពីមុខប៉ារ៉ាម៉ែត្រ `_conn` ក្នុង `@st.cache_data def fetch_mom_revenue(_conn, region_filter: str):`? តើនឹងមានអ្វីកើតឡើងប្រសិនបើយើងសរសេរ `conn` (គ្មាន `_`)?
3. ពន្យល់ពីមូលហេតុដែលអនុគមន៍ `execute_safe_select` (ផ្នែក ៣.១) ហាមឃាត់សញ្ញា `;` នៅកណ្តាល SQL Query ទោះបីជា Query ចាប់ផ្តើមដោយពាក្យ `SELECT` ក៏ដោយ។ ចូរលើកឧទាហរណ៍ការវាយប្រហារ $1$ ដែលប្រើ `;`។
4. ប្រៀបធៀបលំដាប់ការចម្រាញ់ Metadata ក្នុង `HybridKnowledgeEngine.search()` (ផ្នែក ៣.១) ធៀបនឹង Post-Filtering។ តើការចម្រាញ់ `valid_indices` ជាមុនជួយដោះស្រាយបញ្ហាអ្វីខ្លះ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`sqlite3.ProgrammingError: SQLite objects created in a thread can only be used in that same thread`)៖** និស្សិតម្នាក់បង្កើត SQLite connection ក្នុង Streamlit `@st.cache_resource` ដោយសរសេរ `sqlite3.connect("analytics.db")` ធម្មតា។ ពេលបើក Dashboard លើកទី $1$ ដំណើរការធម្មតា ប៉ុន្តែពេលចុចផ្លាស់ប្តូរ Filter ក្នុង Sidebar កម្មវិធីគាំងភ្លាមៗដោយលោត `ProgrammingError`!

* **សំណួរ៖** ហេតុអ្វីបានជាកើតមាន `ProgrammingError` នេះនៅក្នុង Streamlit? ចូរបង្ហាញវិធីកែសម្រួល $2$ យ៉ាង (១. ការបន្ថែមប៉ារ៉ាម៉ែត្រក្នុង `sqlite3.connect` សម្រាប់ Read-Only និង ២. ការប្រើ Read-Only URI `file:analytics.db?mode=ro` ដើម្បីការពារការសរសេរទិន្នន័យ)។

**ករណីទី ២ (កំហុស Caching ធ្វើឱ្យ Dashboard មិនផ្លាស់ប្តូរទិន្នន័យពេលប្តូរ Filter ឬគាំង Browser RAM)៖** វិស្វករម្នាក់សរសេរ Query ទាញទិន្នន័យពីតារាង `logs` ដែលមាន $2,000,000$ ជួរដេកដោយគ្មាន `LIMIT` ហើយបញ្ជូនផ្ទាល់ទៅ `st.dataframe(df)` និង `px.scatter(df, ...)` (គ្មាន WebGL) ធ្វើឱ្យ Browser អ្នកប្រើប្រាស់គាំងទាំងស្រុង។

* **សំណួរ៖** តើត្រូវកែសម្រួលយុទ្ធសាស្ត្រទាំង $3$ ផ្នែក (SQL Layer, Plotly Layer និង Streamlit UI Layer) យ៉ាងដូចម្តេចដើម្បីឱ្យ Dashboard ដំណើរការរលូនក្នុងរយៈពេល $< 500\text{ ms}$?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៦ (Chapter 6 Capstone Labs)

1. **លំហាត់ទី ១ (បង្កើត `SafeSQLQueryTool` មាន Pydantic Validation + `EXPLAIN QUERY PLAN` Audit)៖**
   * សរសេរថ្នាក់ Pydantic `SQLToolResponse(sql: str, query_plan: str, row_count: int, preview_records: list[dict])`។
   * សរសេរអនុគមន៍ `run_audited_sql(conn, sql, params=()) -> SQLToolResponse` ដែល៖
     1. ផ្ទៀងផ្ទាត់សុវត្ថិភាពដោយ `execute_safe_select` (ការពារ `DROP`/`DELETE`/Multi-statement)។
     2. ទាញយក `EXPLAIN QUERY PLAN` ដើម្បីពិនិត្យថា Query ប្រើ `SEARCH ... USING INDEX` ឬ `SCAN`។
     3. ត្រឡប់លទ្ធផលជា `SQLToolResponse` ត្រឹមត្រូវ (សាកល្បងទាំង Query ត្រឹមត្រូវ និង Query គ្រោះថ្នាក់ `SELECT * FROM orders; DROP TABLE orders;`)។
2. **លំហាត់ទី ២ (បន្ថែម Interactive 2D Embedding Visualization នៃលទ្ធផល Hybrid RAG ជាមួយ Plotly)៖**
   * ប្រើ `PCA(n_components=2)` លើ `rag_engine.dense_matrix` (ពី `hybrid_backend.py`) ដើម្បីបម្លែងឯកសារទាំង $6$ និងវ៉ិចទ័រសំណួរ `q_dense` មកលំហ $2\text{D}$។
   * សរសេរអនុគមន៍ `plot_rag_retrieval_map(rag_engine, query, top_k=2)` ដែលប្រើ `plotly.express.scatter` គូសឯកសារទាំងអស់ (ពណ៌តាម `department`), គូសបញ្ជាក់ឯកសារ Top-$k$ ដែលរកឃើញដោយ RRF និងគូសចំណុចផ្កាយពណ៌ក្រហមសម្រាប់ `Query` រួចរក្សាទុកជា `rag_retrieval_map.html`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. Vector Database រក្សាទុកតែ Embeddings និងស្វែងរកភាពជិតគ្នាប្រហាក់ប្រហែល (ANN) លើកំណាត់អត្ថបទតូចៗ (Top-$k$ chunks) ដូច្នេះវា **មិនអាច** ធ្វើការគណនាប្រមាណវិធីស្ថិតិជាក់លាក់ (`SUM`, `AVG`, `GROUP BY`, `LAG()`) លើប្រតិបត្តិការរាប់លានជួរដេកបានឡើយ។ **Hybrid SQL + Vector Architecture** បែងចែកភារកិច្ចយ៉ាងច្បាស់៖ SQL ដោះស្រាយទិន្នន័យតារាងនិងតួលេខជាក់លាក់ ចំណែក Vector/Hybrid Search ដោះស្រាយអត្ថបទនិងគោលការណ៍។
2. `@st.cache_data` ត្រូវធ្វើ **Hash លើគ្រប់ Arguments ទាំងអស់** ដើម្បីបង្កើត Cache Key។ ដោយសារ `sqlite3.Connection` មិនអាចធ្វើ Hash បាន (`UnhashableParamError`) ការដាក់សញ្ញា `_` នៅពីមុខឈ្មោះប៉ារ៉ាម៉ែត្រ (`_conn`) ប្រាប់ Streamlit ឱ្យ **រំលងការ Hash ប៉ារ៉ាម៉ែត្រនោះ** ហើយប្រើតែ `region_filter` ជា Cache Key។
3. ប្រសិនបើអនុញ្ញាតឱ្យមាន `;` នៅកណ្តាល អ្នកវាយប្រហារ (ឬ Prompt Injection លើ Text-to-SQL Agent) អាចសរសេរ **Stacked Queries** ដូចជា `SELECT 1; DROP TABLE orders;` ដែលចាប់ផ្តើមដោយ `SELECT` ត្រឹមត្រូវ ប៉ុន្តែបំផ្លាញតារាងទាំងមូលនៅបន្ទាត់ទី $2$!
4. ការចម្រាញ់ `valid_indices` ជាមុន (**Filter-Aware Pre-Filtering**) ធានាថា៖ (១) គ្មានបញ្ហា **Post-Filtering Starvation** (តែងតែរកឃើញគ្រប់ Top-$k$ ឯកសារក្នុងផ្នែកដែលជ្រើសរើស) និង (២) គ្មានការលេចធ្លាយឯកសារពីផ្នែកផ្សេង (Security / Access Control)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (SQLite Thread Safety)៖** Streamlit ដំណើរការសំណើ Rerun នីមួយៗលើ Thread ផ្សេងគ្នា ប៉ុន្តែតាមលំនាំដើម Python `sqlite3` ហាមមិនឱ្យប្រើ Connection ឆ្លង Thread ទេ។
   * **ដំណោះស្រាយទី ១ (In-Memory / Read-Only)៖** `sqlite3.connect("analytics.db", check_same_thread=False)`។
   * **ដំណោះស្រាយទី ២ (សុវត្ថិភាពខ្ពស់បំផុតលើ Disk)៖** បើកជា **Read-Only URI Mode**៖ `sqlite3.connect("file:analytics.db?mode=ro", uri=True, check_same_thread=False)` ដើម្បីឱ្យ OS/SQLite ហាមការសរសេរ ឬលុបទិន្នន័យដោយស្វ័យប្រវត្តិ។
2. **ករណីទី ២ (2M Rows Crash)៖**
   * **SQL Layer៖** ធ្វើ Aggregation (`GROUP BY`) ក្នុង SQL ឬដាក់ `LIMIT 1000` (កុំទាញ $2,000,000$ ជួរឆៅមក Python ដោយគ្មានហេតុផល)។
   * **Plotly Layer៖** បើត្រូវគូសចំណុចច្រើន ($> 10,000$) ត្រូវប្រើ `render_mode="webgl"` ឬបង្ហាញជា 2D Histogram / Aggregated Chart។
   * **Streamlit Layer៖** បង្ហាញតែទំព័រសង្ខេប (`df.head(100)`) ឬ Pagination ជំនួសឱ្យការបញ្ជូន $2,000,000$ ជួរចូល `st.dataframe`។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 6 Capstone Lab Solutions)

```python
import plotly.express as px
import plotly.graph_objects as go
import numpy as np
import pandas as pd
from pydantic import BaseModel
from sklearn.decomposition import PCA
from hybrid_backend import HybridKnowledgeEngine, build_analytics_db, execute_safe_select

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Audited SafeSQLQueryTool ជាមួយ Pydantic + EXPLAIN QUERY PLAN ---
class SQLToolResponse(BaseModel):
    sql: str
    query_plan: str
    row_count: int
    preview_records: list[dict]

def run_audited_sql(conn, sql: str, params: tuple = ()) -> SQLToolResponse:
    # ១. ផ្ទៀងផ្ទាត់សុវត្ថិភាព និងដំណើរការ Query (Read-Only Guardrail)
    df = execute_safe_select(conn, sql, params=params, max_rows=100)

    # ២. ទាញយក Query Execution Plan ដើម្បីពិនិត្យការប្រើប្រាស់ B-Tree Index
    cleaned_sql = sql.strip().rstrip(";")
    plan_rows = conn.execute(f"EXPLAIN QUERY PLAN {cleaned_sql}", params).fetchall()
    plan_str = " | ".join(str(row[3]) for row in plan_rows)

    return SQLToolResponse(
        sql=cleaned_sql,
        query_plan=plan_str,
        row_count=len(df),
        preview_records=df.head(5).to_dict(orient="records"),
    )

print("=== Lab 1: Audited SafeSQLQueryTool ===")
db_conn = build_analytics_db()
good_sql = "SELECT order_month, COUNT(*) AS n, ROUND(SUM(amount), 2) AS rev FROM orders WHERE order_month = ? GROUP BY order_month"
audit_res = run_audited_sql(db_conn, good_sql, params=("2026-06",))
print(f"Query Plan : {audit_res.query_plan}")
print(f"Row Count  : {audit_res.row_count} | Preview: {audit_res.preview_records}")

try:
    run_audited_sql(db_conn, "SELECT * FROM orders; DROP TABLE orders;")
except ValueError as err:
    print(f"Blocked Attack -> {err}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Interactive 2D Plotly RAG Retrieval Map ---
def plot_rag_retrieval_map(rag: HybridKnowledgeEngine, query: str, top_k: int = 2) -> None:
    hits = rag.search(query, department="ALL", min_year=2025, top_k=top_k)
    hit_ids = {h.doc_id for h in hits}

    # បម្លែង 4D Embeddings នៃឯកសារ + Query មក 2D ដោយ PCA
    q_vec = rag._encode_query_dense(query).reshape(1, -1)
    pca = PCA(n_components=2, random_state=42)
    docs_2d = pca.fit_transform(rag.dense_matrix)
    q_2d = pca.transform(q_vec)[0]

    plot_df = pd.DataFrame({
        "PC1": docs_2d[:, 0],
        "PC2": docs_2d[:, 1],
        "doc_id": [d["id"] for d in rag.docs],
        "department": [d["department"] for d in rag.docs],
        "retrieved": ["Top-k Retrieved" if d["id"] in hit_ids else "Other Docs" for d in rag.docs],
        "snippet": [d["text"][:80] + "..." for d in rag.docs],
    })

    fig = px.scatter(
        plot_df, x="PC1", y="PC2", color="department", symbol="retrieved",
        hover_name="doc_id", hover_data={"snippet": True, "PC1": ":.2f", "PC2": ":.2f"},
        title=f"Interactive 2D RAG Retrieval Map — Query: '{query}'",
        template="plotly_white",
    )
    fig.update_traces(marker={"size": 13})

    # បន្ថែមចំណុចផ្កាយពណ៌ក្រហមតំណាងឱ្យសំណួរ Query
    fig.add_trace(go.Scatter(
        x=[q_2d[0]], y=[q_2d[1]], mode="markers+text", name="User Query",
        text=["★ QUERY"], textposition="top center",
        marker={"color": "#DC2626", "size": 18, "symbol": "star"},
    ))
    fig.write_html("rag_retrieval_map.html", include_plotlyjs="cdn")
    print("Lab 2 -> Saved interactive map to 'rag_retrieval_map.html' successfully.")

rag_eng = HybridKnowledgeEngine()
plot_rag_retrieval_map(rag_eng, query="How to fix ERR-5012 database lock?", top_k=2)
```