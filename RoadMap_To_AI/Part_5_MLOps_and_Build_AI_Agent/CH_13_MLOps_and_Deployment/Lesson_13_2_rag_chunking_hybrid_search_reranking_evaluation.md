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

# ផ្នែកទី ៥៖ ដំណើរការភាសាធម្មជាតិ (NLP), RAG និងប្រព័ន្ធ AI Agents (១០០ ម៉ោង)

## ជំពូកទី ១៣៖ វិស្វកម្ម Prompt, LLMs APIs និង RAG កម្រិតផលិតកម្ម (៣០ ម៉ោង)

### មេរៀនទី ១៣.២៖ ស្ថាបត្យកម្ម RAG (Retrieval-Augmented Generation) កម្រិតផលិតកម្ម៖ Chunking, Hybrid Search, Reranking និង Evaluation

*(Production RAG Architecture: Document Chunking, Hybrid Retrieval with RRF, Cross-Encoder Reranking, and Automated RAG Evaluation)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **NumPy**, **Scikit-Learn**, **Pydantic v2**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីស្ថាបត្យកម្ម End-to-End Production RAG** (Ingestion Pipeline $\to$ Indexing $\to$ Hybrid Retrieval $\to$ Reranking $\to$ Grounded Generation) និងមូលហេតុដែល RAG កាត់បន្ថយ **Hallucination** ក្នុង LLMs បានយ៉ាងមានប្រសិទ្ធភាព។
2. **ជ្រើសរើស និងអនុវត្តយុទ្ធសាស្ត្រ Chunking** (Fixed-Size with Overlap, Recursive Character Splitting, Semantic Chunking និង Parent–Child Retrieval) ដើម្បីរក្សាអត្ថន័យបរិបទឱ្យបានពេញលេញ។
3. **រចនាប្រព័ន្ធ Retrieval ២ ដំណាក់កាល (Two-Stage Retrieval)** ដោយផ្សំ **Hybrid Search** (Dense Embeddings + Sparse BM25/TF-IDF តាម **Reciprocal Rank Fusion — RRF**) និង **Cross-Encoder Reranking**។
4. **វាយតម្លៃគុណភាពប្រព័ន្ធ RAG ដោយបរិមាណ** ទាំងផ្នែក **Retrieval** (**Recall@k**, **MRR**) និងផ្នែក **Generation** (**Faithfulness**, **Answer Relevance**, **Context Precision**) ព្រមទាំងការដាក់ **Citations** យោងប្រភពឯកសារ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

ទោះបីជា Large Language Models (LLMs) មានចំណេះដឹងទូទៅយ៉ាងទូលំទូលាយក៏ដោយ ពួកវាមានដែនកំណត់សំខាន់ៗ $3$ នៅក្នុងស្ថាប័ន និងអាជីវកម្មពិតប្រាកដ៖
1. **Knowledge Cutoff៖** មិនដឹងពីព្រឹត្តិការណ៍ ឬគោលការណ៍ថ្មីៗក្រោយថ្ងៃបញ្ចប់ការហ្វឹកហាត់។
2. **Private / Enterprise Data៖** មិនដែលឃើញឯកសារផ្ទៃក្នុងក្រុមហ៊ុន ឬមូលដ្ឋានទិន្នន័យអតិថិជន។
3. **Hallucination៖** ងាយបង្កើតចម្លើយដែលស្តាប់ទៅសមហេតុផល ប៉ុន្តែខុសការពិត នៅពេលខ្វះភស្តុតាងជាក់លាក់។

**RAG (Retrieval-Augmented Generation)** ដោះស្រាយបញ្ហាទាំង $3$ នេះដោយ **ទាញយកភស្តុតាងពាក់ព័ន្ធបំផុតពីមូលដ្ឋានទិន្នន័យខាងក្រៅ** មកដាក់ក្នុង Prompt មុននឹងឱ្យ LLM សំយោគចម្លើយ។

### ២.១ ស្ថាបត្យកម្ម Production RAG (Indexing vs. Query Pipeline)

```
[OFFLINE INGESTION PIPELINE]
  Documents (PDF / Markdown / HTML)
       │
       ▼  1. Parse & Clean (រក្សា Headers, Tables, Metadata)
       ▼  2. Chunking (Overlapping Chunks 256–512 tokens)
       ▼  3. Dual Indexing: Dense Vector DB (HNSW) + Sparse Index (BM25)

[ONLINE QUERY PIPELINE]
  User Query
       │
       ▼  1. Query Rewrite / Metadata Filter (tenant_id, year)
       ▼  2. Hybrid Retrieval (Dense Top-20 + BM25 Top-20) ──► RRF Fusion (Top-10)
       ▼  3. Cross-Encoder Reranking (Top-10 ──► Top-3 Most Relevant!)
       ▼  4. Grounded Generation (XML Delimiters + Strict Citations [doc_id])
```

### ២.២ យុទ្ធសាស្ត្រ Chunking កម្រិតផលិតកម្ម

| យុទ្ធសាស្ត្រ | គោលការណ៍ដំណើរការ | គុណសម្បត្តិ និងពេលណាគួរប្រើ |
| :--- | :--- | :--- |
| **Fixed-Size + Overlap** | កាត់តាមចំនួនពាក្យ/Tokens ថេរ (ឧ. `size=300`, `overlap=50`) | សាមញ្ញ និងលឿន; Overlap ការពារកុំឱ្យដាច់ប្រយោគនៅគែម Chunk |
| **Recursive Splitting** | កាត់តាមឋានានុក្រម `\n\n` $\to$ `\n` $\to$ `. ` $\to$ ` ` | **ស្តង់ដារទូទៅល្អបំផុត** រក្សាកថាខណ្ឌ និងប្រយោគឱ្យនៅពេញលេញ |
| **Structure-Aware** | កាត់តាម Markdown Headers (`##`, `###`) ឬ HTML Sections | ល្អបំផុតសម្រាប់ឯកសារបច្ចេកទេស, គោលការណ៍ HR, API Docs |
| **Parent–Child Retrieval** | Index កំណាត់តូច (**Child**: $128$ tokens) ដើម្បីស្វែងរកសុក្រឹត តែបញ្ជូនកំណាត់ធំ (**Parent**: $512$ tokens) ឱ្យ LLM | ដោះស្រាយ Trade-off រវាង *Retrieval Precision* និង *Generation Context* |

### ២.៣ Two-Stage Retrieval: Hybrid Search (RRF) + Cross-Encoder Reranking

1. **Stage 1 — Hybrid Search + Reciprocal Rank Fusion (RRF):**
   * ផ្សំ **Dense Semantic Search** (យល់អត្ថន័យ និងពាក្យមានន័យដូចគ្នា) ជាមួយ **Sparse Lexical Search (BM25/TF-IDF)** (ចាប់លេខកូដ `ERR-5012`, ឈ្មោះផលិតផល, SKU)។
   * រូបមន្ត **RRF** ($k_{\text{rrf}} = 60$):
     $$\text{RRF}(d) = \sum_{r \in \{\text{dense}, \text{sparse}\}} \frac{1}{k_{\text{rrf}} + \text{rank}_r(d)}$$
2. **Stage 2 — Cross-Encoder Reranking:**
   * Bi-Encoder (Embedding) បម្លែង `query` និង `document` **ដាច់ដោយឡែកពីគ្នា** ទើបលឿន ប៉ុន្តែបាត់បង់អន្តរកម្មពាក្យលម្អិត។
   * **Cross-Encoder** ទទួល `[CLS] query [SEP] document [SEP]` ចូលរួមគ្នា ដើម្បីឱ្យ Self-Attention ប្រៀបធៀបគ្រប់ពាក្យរវាង `query` និង `document` ដោយផ្ទាល់ $\implies$ ភាពសុក្រឹតខ្ពស់បំផុត (ប្រើតែលើ **Top-10/Top-20 Candidates** ពី Stage 1 ដើម្បីកុំឱ្យយឺត)!

### ២.៤ ការវាយតម្លៃប្រព័ន្ធ RAG (RAG Evaluation Metrics)

* **Retrieval Metrics (វាស់គុណភាពស្វែងរក — មិនប្រើ LLM):**
  * **Recall@k:** តើឯកសារចម្លើយពិតស្ថិតនៅក្នុង Top-$k$ ដែលទាញបានដែរឬទេ?
  * **MRR (Mean Reciprocal Rank):** វាស់ថាតើឯកសារត្រឹមត្រូវជាប់ចំណាត់ថ្នាក់ខ្ពស់ប៉ុណ្ណា៖
    $$\text{MRR} = \frac{1}{\vert Q \vert} \sum_{i=1}^{\vert Q \vert} \frac{1}{\text{rank}_i}$$
* **Generation Metrics (RAG Triad — LLM-as-a-Judge):**
  1. **Context Relevance:** តើ Chunks ដែលទាញបានពាក់ព័ន្ធនឹងសំណួរដែរឬទេ?
  2. **Faithfulness (Groundedness):** តើរាល់អំណះអំណាងក្នុងចម្លើយមានភស្តុតាងគាំទ្រក្នុង Context ដែរឬទេ? (ការពារ Hallucination!)
  3. **Answer Relevance:** តើចម្លើយឆ្លើយចំសំណួររបស់អ្នកប្រើប្រាស់ដែរឬទេ?

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Recursive Overlapping Chunker + Two-Stage Hybrid RAG Pipeline (RRF + Reranker)

```python
import numpy as np
from pydantic import BaseModel
from sklearn.feature_extraction.text import TfidfVectorizer

class DocChunk(BaseModel):
    chunk_id: str
    doc_id: str
    text: str

def recursive_word_chunker(doc_id: str, text: str, chunk_size: int = 18, overlap: int = 4) -> list[DocChunk]:
    """កាត់ឯកសារជា Chunks ដែលមាន Overlap ដើម្បីរក្សាបរិបទនៅគែមប្រយោគ។"""
    words = text.split()
    step = max(1, chunk_size - overlap)
    chunks: list[DocChunk] = []
    for idx, start in enumerate(range(0, len(words), step)):
        piece = " ".join(words[start : start + chunk_size])
        chunks.append(DocChunk(chunk_id=f"{doc_id}#c{idx}", doc_id=doc_id, text=piece))
        if start + chunk_size >= len(words):
            break
    return chunks

def rrf_fuse(rankings: list[list[int]], k_rrf: int = 60) -> list[tuple[int, float]]:
    scores: dict[int, float] = {}
    for rank_list in rankings:
        for r_pos, doc_i in enumerate(rank_list, start=1):
            scores[doc_i] = scores.get(doc_i, 0.0) + 1.0 / (k_rrf + r_pos)
    return sorted(scores.items(), key=lambda x: x[1], reverse=True)

def mock_cross_encoder_score(query: str, chunk_text: str) -> float:
    """ក្លែងធ្វើ Cross-Encoder Reranker ដោយវាស់អន្តរកម្មពាក្យ និង Token Overlap ផ្ទាល់។"""
    q_tokens = set(query.lower().split())
    d_tokens = set(chunk_text.lower().split())
    overlap = len(q_tokens & d_tokens)
    exact_bonus = 2.0 if any(tok.startswith("err-") and tok in chunk_text.lower() for tok in q_tokens) else 0.0
    return overlap / max(1, len(q_tokens)) + exact_bonus

# ១. Ingestion & Chunking
raw_docs = {
    "policy_hr": "Annual leave policy 2026 allows full-time employees 18 paid vacation days per year with manager approval.",
    "ops_error": "Error code ERR-5012 indicates SQLite write lock timeout. Resolve by enabling WAL mode or read-only URI connections.",
    "rag_guide": "Production RAG combines dense vector search and sparse BM25 using Reciprocal Rank Fusion followed by cross-encoder reranking.",
}

all_chunks: list[DocChunk] = []
for did, content in raw_docs.items():
    all_chunks.extend(recursive_word_chunker(did, content, chunk_size=12, overlap=3))

# ២. Dual Indexing (Sparse TF-IDF + Normalized Concept Vectors ជា Dense Embeddings)
tfidf = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
sparse_mat = tfidf.fit_transform([c.text for c in all_chunks]).toarray()

def encode_concept(text: str) -> np.ndarray:
    t = text.lower()
    v = np.array([
        1.0 if any(w in t for w in ("leave", "vacation", "hr", "employee")) else 0.1,
        1.0 if any(w in t for w in ("err-5012", "error", "lock", "sqlite", "timeout")) else 0.1,
        1.0 if any(w in t for w in ("rag", "bm25", "rrf", "reranking", "vector")) else 0.1,
    ], dtype=np.float32)
    return v / np.linalg.norm(v)

dense_mat = np.vstack([encode_concept(c.text) for c in all_chunks])

# ៣. Two-Stage Retrieval: Hybrid RRF -> Cross-Encoder Rerank
def retrieve_and_rerank(query: str, stage1_k: int = 4, top_k: int = 2) -> list[tuple[DocChunk, float]]:
    q_sparse = tfidf.transform([query]).toarray()[0]
    q_dense = encode_concept(query)

    s_rank = np.argsort(sparse_mat @ q_sparse)[::-1].tolist()
    d_rank = np.argsort(dense_mat @ q_dense)[::-1].tolist()

    fused = rrf_fuse([s_rank, d_rank], k_rrf=60)[:stage1_k]
    candidates = [all_chunks[i] for i, _ in fused]

    reranked = sorted(
        [(c, mock_cross_encoder_score(query, c.text)) for c in candidates],
        key=lambda x: x[1],
        reverse=True,
    )
    return reranked[:top_k]

query = "How do I fix ERR-5012 timeout?"
top_chunks = retrieve_and_rerank(query, stage1_k=4, top_k=2)
print("=== Two-Stage Hybrid RAG + Reranking Results ===")
for chunk, score in top_chunks:
    print(f"  [{chunk.chunk_id}] Rerank Score={score:.2f} | {chunk.text}")
```

### ៣.២ ការគណនារង្វាស់វាយតម្លៃ Retrieval (`Recall@k` និង `MRR`)

```python
def evaluate_retrieval(eval_queries: list[tuple[str, str]], k: int = 2) -> dict[str, float]:
    hits = 0
    rr_sum = 0.0
    for q, expected_doc_id in eval_queries:
        retrieved = retrieve_and_rerank(q, stage1_k=5, top_k=k)
        doc_ids = [c.doc_id for c, _ in retrieved]
        if expected_doc_id in doc_ids:
            hits += 1
            rr_sum += 1.0 / (doc_ids.index(expected_doc_id) + 1)
    n = len(eval_queries)
    return {f"Recall@{k}": round(hits / n, 4), "MRR": round(rr_sum / n, 4)}

golden_rag_eval = [
    ("How many vacation days for employees?", "policy_hr"),
    ("Fix ERR-5012 write lock", "ops_error"),
    ("Why use cross-encoder reranking with BM25?", "rag_guide"),
]
print("\n=== Automated RAG Retrieval Evaluation ===")
print(evaluate_retrieval(golden_rag_eval, k=2))
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Production RAG** ភ្ជាប់ចំណេះដឹងថ្មីៗ និងទិន្នន័យឯកជនចូលទៅក្នុង LLM Prompt ដើម្បីកាត់បន្ថយ **Hallucination** និងបង្កើតចម្លើយដែលមាន **Citations** យោងប្រភព។
* **Recursive / Structure-Aware Chunking** និង **Parent–Child Retrieval** រក្សាបានទាំងភាពសុក្រឹតនៃការស្វែងរក និងភាពពេញលេញនៃបរិបទ។
* **Two-Stage Retrieval (Hybrid Search + RRF** $\to$ **Cross-Encoder Reranking)** គឺជាស្តង់ដារឧស្សាហកម្មដែលឈ្នះទាំង Dense-Only និង Sparse-Only។
* **Automated RAG Evals** វាស់ទាំងផ្នែក **Retrieval** (**Recall@k**, **MRR**) និងផ្នែក **Generation** (**Faithfulness**, **Answer Relevance**)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី
1. ហេតុអ្វីបានជា **Cross-Encoder Reranker** មានភាពសុក្រឹតខ្ពស់ជាង Bi-Encoder (Embedding) ប៉ុន្តែយើងមិនអាចប្រើ Cross-Encoder ស្កេនលើឯកសារទាំង $100,000$ Chunks ដោយផ្ទាល់បាន?
2. ពន្យល់ពីគោលការណ៍ **Parent–Child Chunk Retrieval** និងបញ្ហាដែលវាដោះស្រាយ។
3. ប្រសិនបើប្រព័ន្ធ RAG ទាញបានឯកសារត្រឹមត្រូវនៅ **Rank #1, Rank #2 និង Rank #4** សម្រាប់សំណួរ $3$ ផ្សេងគ្នា ចូរគណនា **MRR** ដោយដៃ។

### ខ. លំហាត់ប្រតិបត្តិ
1. បន្ថែមអនុគមន៍ `build_grounded_rag_prompt(query, top_chunks)` ដែលដាក់ Chunks ក្នុង XML Tags `<source id="doc_id">...</source>` និងបញ្ជាឱ្យ LLM ឆ្លើយតែផ្អែកលើប្រភពទាំងនោះព្រមទាំងដាក់ Citation `[doc_id]`។
2. បន្ថែមសំណួរតេស្តថ្មី $2$ ចូល `golden_rag_eval` រួចប្រៀបធៀប `Recall@1` និង `MRR`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

1. **Cross-Encoder** ដំណើរការ Self-Attention រួមគ្នារវាង `[query, document]` គ្រប់គូពាក្យ ទើបសុក្រឹតជាង Bi-Encoder ប៉ុន្តែមិនអាច Pre-compute Vector Embeddings ទុកមុនបានទេ។ ដូច្នេះត្រូវប្រើ **Stage 1 (Hybrid Search + RRF)** បង្រួមពី $100,000$ មកត្រឹម Top-10/20 សិន រួចទើបប្រើ Cross-Encoder នៅ **Stage 2**។
2. **Parent–Child Retrieval** ប្រើ **Child Chunks តូចៗ** សម្រាប់ Vector Search (Precision ខ្ពស់ គ្មាន Noise) ប៉ុន្តែនៅពេលរកឃើញ វាបញ្ជូន **Parent Chunk ធំ** ទៅឱ្យ LLM ដើម្បីឱ្យ LLM មានបរិបទពេញលេញ។
3. $\text{MRR} = \frac{1}{3}\left(\frac{1}{1} + \frac{1}{2} + \frac{1}{4}\right) = \frac{1}{3}(1.75) \approx \mathbf{0.5833}$។