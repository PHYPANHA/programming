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

## ជំពូកទី ១៤៖ ស្ថាបត្យកម្ម RAG កម្រិតខ្ពស់៖ Query Transformation, Agentic RAG, GraphRAG និង Multimodal RAG (៣៥ ម៉ោង)

### មេរៀនទី ១៤.១៖ ការបំប្លែងសំណួរកម្រិតខ្ពស់សម្រាប់ RAG៖ Query Rewriting, Multi-Query, HyDE, Step-Back និង Contextual Retrieval

*(Advanced RAG Foundations: Query Rewriting, Multi-Query Expansion, Sub-Question Decomposition, Step-Back Prompting, HyDE, and Contextual Retrieval)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **NumPy**, **Scikit-Learn**, **Standard Library (`asyncio`, `json`)**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **វិភាគមូលហេតុដែល Naive RAG បរាជ័យលើសំណួរពិតប្រាកដ** រួមមានបញ្ហាភាពមិនស៊ីមេទ្រីរវាងសំណួរខ្លី និងឯកសារវែង (**Query–Document Asymmetry**), ភាពស្រពិចស្រពិលនៃសព្វនាមក្នុងការសន្ទនាច្រើនជុំ (**Coreference Ambiguity**), សំណួរពហុជំហាន (**Multi-Hop Queries**) និងការបាត់បង់បរិបទពេលកាត់ឯកសារ (**Isolated Chunk Context Loss**)។
2. **រចនា និងអនុវត្តបច្ចេកទេសបំប្លែងសំណួរមុនពេលស្វែងរក (Pre-Retrieval Query Transformations)** រួមមាន **Conversational Query Rewriting**, **Multi-Query Expansion + RRF**, **Sub-Question Decomposition** និង **Step-Back Prompting**។
3. **ពន្យល់ពីគណិតវិទ្យា និងព្រំដែនសុវត្ថិភាពនៃ HyDE (Hypothetical Document Embeddings)** ដោយដឹងច្បាស់ថាតើពេលណា HyDE ជួយបង្កើន Recall និងពេលណា HyDE បង្កគ្រោះថ្នាក់ (Hallucinating Specific Error Codes / Entities)។
4. **អនុវត្តបច្ចេកទេស Contextual Retrieval (Contextual Embeddings + Contextual BM25)** ដើម្បីភ្ជាប់បរិបទឯកសារមេទៅលើ Chunk នីមួយៗមុនពេល Index និងផ្ទៀងផ្ទាត់ការកើនឡើងនៃ **Recall@k** និង **MRR** ដោយកូដ Python ជាក់ស្តែង។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងជំពូកទី ១៣ យើងបានកសាងប្រព័ន្ធ **Hybrid RAG** (Dense + Sparse + RRF + Reranker)។ ប៉ុន្តែនៅពេលដាក់ឱ្យអ្នកប្រើប្រាស់ពិតប្រាកដប្រើប្រាស់ក្នុងស្ថាប័ន វិស្វករ AI តែងសង្កេតឃើញថា ទោះបីម៉ូដែល Embedding និង Reranker ខ្លាំងប៉ុណ្ណាក៏ដោយ ក៏ប្រព័ន្ធនៅតែស្វែងរកឯកសារ **មិនឃើញ ($20\%$–$40\%$ Retrieval Failure)** ដោយសារបញ្ហាធំៗ $2$ នៅ **ចុងម្ខាងនៃសំណួរ (Query Side)** និង **ចុងម្ខាងនៃកំណាត់ឯកសារ (Chunk Side)**៖

1. **បញ្ហាខាងសំណួរ (Query-Side Bottlenecks):**
   * *សំណួរមិនពេញលេញក្នុងការសន្ទនា៖* ជុំទី ១ អ្នកប្រើសួរ *"តើប្រាក់ចំណូលក្រុមហ៊ុន ACME ក្នុងឆ្នាំ 2025 ប៉ុន្មាន?"* ជុំទី ២ គាត់សួរ *"ចុះប្រៀបធៀបនឹងឆ្នាំមុនវិញ?"* — ប្រសិនបើយកប្រយោគទី ២ ទៅបំប្លែងជា Vector ផ្ទាល់ វាមិនមានពាក្យ `"ACME"` ឬ `"ប្រាក់ចំណូល"` ទេ!
   * *Query–Document Asymmetry:* សំណួរអ្នកប្រើខ្លី ប្រើភាសាសាមញ្ញ និងមានទម្រង់ជាសំណួរ (*"Why is my DB stuck?"*) ចំណែកចម្លើយក្នុងឯកសារជាភាសាបច្ចេកទេសវែង (*"Deadlock resolution via Write-Ahead Logging concurrency..."*)។
   * *Multi-Hop Comparison:* សំណួរតែ $1$ ទាមទារភស្តុតាងពីឯកសារ $2$ ដាច់ដោយឡែកពីគ្នា (*"ប្រៀបធៀបគោលការណ៍ឈប់សម្រាកនៅកម្ពុជា និងសិង្ហបុរី"*)។
2. **បញ្ហាខាងកំណាត់ឯកសារ (Chunk-Side Context Loss):**
   * នៅពេលកាត់របាយការណ៍ហិរញ្ញវត្ថុ $50$ ទំព័រជា Chunks តូចៗ Chunk មួយអាចសរសេរត្រឹមថា *"ប្រាក់ចំណូលបានកើនឡើង $12\%$ ធៀបនឹងត្រីមាសមុន"* — **បាត់ឈ្មោះក្រុមហ៊ុន និងបាត់ឆ្នាំ/ត្រីមាស!** ដូច្នេះគ្មាន Retriever ណាអាចដឹងថា Chunk នេះនិយាយអំពីក្រុមហ៊ុនណា ឬឆ្នាំណាឡើយ។

---

### ២.១ Pre-Retrieval Query Transformations (ការបំប្លែងសំណួរមុនពេលស្វែងរក)

```
                      User Query + Chat History
                                  │
       ┌──────────────────────────┼──────────────────────────┐
       ▼                          ▼                          ▼
 [1. Query Rewrite]      [2. Multi-Query / Sub-Q]    [3. Step-Back / HyDE]
 • បំពេញសព្វនាមពីប្រវត្តិ   • បង្កើត 3–4 សំណួរចម្រុះ     • សួរគោលការណ៍ទូទៅ ឬ
 • បង្កើត Standalone Q    • ឬបំបែកសំណួរ Multi-Hop     បង្កើតចម្លើយសន្មត
       │                          │                          │
       └──────────────────────────┼──────────────────────────┘
                                  ▼
         Parallel Hybrid Retrieval (asyncio.gather) + RRF Fusion
                                  ▼
                  Deduplicated & Reranked Top-k Context
```

#### ១. Conversational Query Rewriting (Standalone Query Condensation)
មុននឹងហៅ Retriever យើងប្រើ Fast LLM បម្លែងសំណួរចុងក្រោយ + ប្រវត្តិសន្ទនា $K$ ជុំចុងក្រោយ ទៅជា **Standalone Query** ដែលមានន័យពេញលេញដោយខ្លួនឯង៖
* *Chat History:* `"What is our 2026 refund window for laptops?"` $\to$ `"30 days with receipt."`
* *Follow-up User Input:* `"What if I lost it?"`
* *Rewritten Standalone Query:* `"Electronics refund policy 2026 if customer lost the receipt"`

#### ២. Multi-Query Expansion (RAG-Fusion)
ដោយសារការជ្រើសរើសពាក្យតែ $1$ របៀបអាចខុសពីវាក្យសព្ទក្នុងឯកសារ យើងឱ្យ LLM បង្កើតសំណួរដែលមានន័យដូចគ្នា ប៉ុន្តែប្រើ **ទស្សនៈ និងពាក្យផ្សេងៗគ្នាចំនួន $M$** ($q_1, q_2, \dots, q_M$, ឧ. $M = 3$–$4$)។ បន្ទាប់មកដំណើរការស្វែងរកស្របគ្នា (`asyncio.gather`) រួចផ្សំលំដាប់ឯកសារទាំងអស់ដោយ **Reciprocal Rank Fusion (RRF)**៖

$$\text{RRF}_{\text{multi}}(d) = \sum_{m=1}^{M} \frac{1}{k_{\text{rrf}} + \text{rank}_{q_m}(d)}$$

#### ៣. Sub-Question Decomposition (សម្រាប់ Multi-Hop Queries)
ប្រសិនបើសំណួរមានលក្ខណៈប្រៀបធៀប ឬពហុផ្នែក ($q = \text{"Compare } A \text{ and } B\text{"}$) ការស្វែងរកតែ $1$ ដងច្រើនតែទាញបានតែឯកសារអំពី $A$ ហើយបាត់ឯកសារអំពី $B$។ យើងបំបែក $q$ ជាសំណួររងឯករាជ្យ $\{q^{(1)}, q^{(2)}, \dots, q^{(m)}\}$ រួចស្វែងរកដាច់ដោយឡែកសម្រាប់សំណួររងនីមួយៗ មុននឹងផ្គុំភស្តុតាងទាំងអស់ចូលគ្នាឱ្យ LLM សំយោគចម្លើយប្រៀបធៀប។

#### ៤. Step-Back Prompting (Zheng et al., Google DeepMind, 2023)
សម្រាប់សំណួរលម្អិតជ្រុល ឬស្មុគស្មាញផ្នែកវិទ្យាសាស្ត្រ/បច្ចេកទេស យើងណែនាំឱ្យ LLM **"ថយក្រោយ ១ ជំហាន"** បង្កើតសំណួរគោលការណ៍កម្រិតខ្ពស់ (**Step-Back Question**) ដើម្បីទាញយកច្បាប់ ឬគោលការណ៍គ្រឹះមកផ្សំជាមួយលទ្ធផលនៃសំណួរដើម៖
* *Original Query:* `"ហេតុអ្វី AdamW ជាមួយ lr=0.01 ធ្វើឱ្យ BatchNorm1d លោត ValueError ពេល batch_size=1?"`
* *Step-Back Query:* `"តើ BatchNorm1d ដំណើរការយ៉ាងដូចម្តេចក្នុង mode train() និង eval() ក្នុង PyTorch?"`

---

### ២.២ HyDE — Hypothetical Document Embeddings (Gao et al., 2022)

**HyDE** ដោះស្រាយបញ្ហា **Query–Document Asymmetry** ដោយវិធីដ៏ប៉ិនប្រសប់៖ ជំនួសឱ្យការបំប្លែងសំណួរខ្លី $q$ ទៅជា Embedding $\mathbf{e}(q)$ ដោយផ្ទាល់ យើងប្រើ LLM សរសេរ **កថាខណ្ឌឯកសារចម្លើយសន្មត (Hypothetical Document $\tilde{d}$)** ជាមុនសិន រួចបំប្លែង $\tilde{d}$ ទៅជា Embedding $\mathbf{e}(\tilde{d})$ ដើម្បីស្វែងរកឯកសារពិតក្នុង Vector DB!

$$\mathbf{v}_{\text{HyDE}}(q) = \frac{1}{M} \sum_{m=1}^{M} \frac{\mathbf{e}(\tilde{d}_m)}{\Vert \mathbf{e}(\tilde{d}_m) \Vert_2}, \qquad \tilde{d}_m \sim P_{\text{LLM}}(\cdot \mid q)$$

* **ហេតុអ្វី HyDE មានប្រសិទ្ធភាពទោះ $\tilde{d}$ អាចមានតួលេខខុស (Hallucination) ខ្លះក៏ដោយ?**
  ព្រោះក្នុងលំហ Embedding, $\tilde{d}$ មាន **រចនាសម្ព័ន្ធប្រយោគ, វាក្យសព្ទបច្ចេកទេស និងប្រធានបទ** ស្ថិតនៅក្នុង **តំបន់ឯកសារ (Document Manifold)** ដូចឯកសារពិត $d^*$ ដូច្នេះ $\cos\big(\mathbf{e}(\tilde{d}), \mathbf{e}(d^*)\big) > \cos\big(\mathbf{e}(q), \mathbf{e}(d^*)\big)$! (ហើយចុងក្រោយ យើងបោះចោល $\tilde{d}$ ដោយប្រើតែ **ឯកសារពិត $d^*$** ដែលទាញបានមកឆ្លើយជូនអ្នកប្រើ!)
* **⚠️ ព្រំដែនសុវត្ថិភាពនៃ HyDE (The HyDE Trap — ពេលណាហាមប្រើ HyDE!):**
  1. **Internal Codes / Exact SKUs / Proprietary Names:** បើអ្នកប្រើសួរ *"តើគម្រោង Project-X99 របស់ក្រុមហ៊ុនមានថវិកាប៉ុន្មាន?"* LLM មិនស្គាល់ `Project-X99` ទេ ដូច្នេះ $\tilde{d}$ នឹងបង្កើតខ្លឹមសាររវើរវាយដែលទាញ Vector ទៅខុសទិសដៅទាំងស្រុង!
  2. **Latency & Cost:** ត្រូវហៅ LLM បន្ថែម $1$ ដងមុនពេលស្វែងរក (ដូច្នេះគួរប្រើ Fast/Small Model សម្រាប់ HyDE និងផ្សំជាមួយ Sparse BM25 លើសំណួរដើម!)។

---

### ២.៣ Contextual Retrieval (Anthropic, 2024) — ដំណោះស្រាយនៅផ្នែក Chunking & Indexing

បើ Query Transformations កែលម្អខាងសំណួរ នោះ **Contextual Retrieval** កែលម្អខាង **Chunks** នៅពេល Offline Ingestion ដើម្បីកុំឱ្យកំណាត់ឯកសារដាច់បរិបទពីឯកសារមេ។

```
  Raw Chunk (បាត់បរិបទ — Retrieval បរាជ័យ!):
  "The company's revenue grew by 12% compared to the previous quarter."
                                │
                                ▼  (Offline LLM Contextualizer + Prefix Caching!)
  Contextualized Chunk (មានបរិបទពេញលេញ — Index ទាំង Dense & BM25!):
  "[Context: From ACME Corp Q2 2026 Financial Report, Section 2 Revenue Summary.]
   The company's revenue grew by 12% compared to the previous quarter."
```

* **ដំណើរការវិស្វកម្ម៖**
  1. សម្រាប់រាល់ Chunk នីមួយៗក្នុងឯកសារមេ $D$ យើងផ្ញើ `(Full Document D, Raw Chunk c)` ទៅ Fast LLM (ដោយប្រើ **Prompt / Prefix Caching** លើ $D$ ដើម្បីកាត់ចំណាយ $80\%$–$90\%$!) ដើម្បីបង្កើតប្រយោគបរិបទខ្លី $1$–$2$ ជួរ ($50$–$100$ Tokens) មកបិទភ្ជាប់នៅខាងដើម Chunk។
  2. យក **Contextualized Chunk** នោះទៅបង្កើតទាំង **Dense Embedding** និង **Sparse BM25 Index**!
* **ប្រសិទ្ធភាពក្នុងការពិសោធន៍ឧស្សាហកម្ម (Anthropic Benchmarks):** ការផ្សំ **Contextual Embeddings + Contextual BM25** កាត់បន្ថយអត្រាបរាជ័យនៃការស្វែងរក (Top-20 Retrieval Failure Rate) បាន **$49\%$** ហើយនៅពេលបន្ថែម **Cross-Encoder Reranking** កាត់បន្ថយបានដល់ **$67\%$**!

---

### ២.៤ តារាងប្រៀបធៀបបច្ចេកទេស Advanced RAG ទាំង ៥

| បច្ចេកទេស | ដំណាក់កាលអនុវត្ត | Latency បន្ថែមពេល Query | ដោះស្រាយបញ្ហាស្នូលអ្វី? | ហានិភ័យដែលត្រូវប្រយ័ត្ន |
| :--- | :---: | :---: | :--- | :--- |
| **Query Rewriting** | Pre-Retrieval (Online) | តិច (Fast LLM) | ការសន្ទនាច្រើនជុំមានសព្វនាម (`it`, `that`, `ឆ្នាំមុន`) | កែប្រែពាក្យគន្លឹះជាក់លាក់ខុសពីចេតនាដើម |
| **Multi-Query + RRF** | Pre-Retrieval (Online) | មធ្យម (Parallel Search) | ភាពមិនត្រូវគ្នានៃពាក្យ (Vocabulary Gap / Synonyms) | ចំណាយ Vector/BM25 Search កើន $M$ ដង |
| **Sub-Question Decomp.** | Pre-Retrieval (Online) | មធ្យម | សំណួរប្រៀបធៀប និង Multi-Hop ($A$ vs $B$) | បំបែកសំណួរសាមញ្ញលើសតម្រូវការ (Over-decomposition) |
| **HyDE** | Pre-Retrieval (Online) | មធ្យម | Query–Document Asymmetry លើសំណួរទូទៅ/បច្ចេកទេស | **Hallucination លើលេខកូដ ឬឈ្មោះផ្ទៃក្នុងក្រុមហ៊ុន!** |
| **Contextual Retrieval** | **Ingestion (Offline)** | **$0\text{ ms}$ (គ្មាន!)** | **Chunk បាត់បរិបទឯកសារមេ (ឈ្មោះក្រុមហ៊ុន, ឆ្នាំ, ជំពូក)** | ចំណាយ Token ម្តងពេល Ingestion (ត្រូវប្រើ Prefix Cache) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Conversational Query Rewriter + Multi-Query Expansion (RAG-Fusion + RRF)

```python
import numpy as np
from pydantic import BaseModel, Field
from sklearn.feature_extraction.text import TfidfVectorizer

# ១. Pydantic Schemas សម្រាប់ Structured Query Transformation
class RewrittenQuery(BaseModel):
    standalone_query: str = Field(..., min_length=3)
    resolved_entities: list[str] = Field(default_factory=list)

class MultiQueryPlan(BaseModel):
    original_query: str
    expanded_queries: list[str] = Field(..., min_length=2, max_length=5)

# ២. ក្លែងធ្វើ Fast LLM Query Rewriter (ដោះស្រាយសព្វនាមក្នុងការសន្ទនាច្រើនជុំ)
def rewrite_conversational_query(chat_history: list[tuple[str, str]], follow_up: str) -> RewrittenQuery:
    """បម្លែងសំណួរមិនពេញលេញ (ឧ. 'What about for 2026?') ទៅជា Standalone Query ដោយប្រើប្រវត្តិសន្ទនា។"""
    history_text = " ".join(q + " " + a for q, a in chat_history).lower()
    entities = []
    if "acme" in history_text:
        entities.append("ACME Corp")
    if "refund" in history_text or "return" in history_text:
        entities.append("electronics refund policy")

    if any(pron in follow_up.lower() for pron in ("it", "that", "their", "them", "what about")):
        standalone = f"{' '.join(entities)} {follow_up}".strip()
    else:
        standalone = follow_up
    return RewrittenQuery(standalone_query=standalone, resolved_entities=entities)

# ៣. Multi-Query Expansion + Reciprocal Rank Fusion (RAG-Fusion)
def expand_multi_queries(standalone_q: str) -> MultiQueryPlan:
    q_low = standalone_q.lower()
    variants = [standalone_q]
    if "refund" in q_low or "receipt" in q_low:
        variants.extend([
            "return window eligibility without proof of purchase receipt",
            "customer reimbursement rules store credit missing invoice",
        ])
    else:
        variants.extend([f"policy guidelines regarding {standalone_q}", f"technical overview of {standalone_q}"])
    return MultiQueryPlan(original_query=standalone_q, expanded_queries=variants)

def multi_query_rrf_search(
    queries: list[str],
    docs: list[str],
    vectorizer: TfidfVectorizer,
    doc_matrix: np.ndarray,
    k_rrf: int = 60,
    top_k: int = 2,
) -> list[tuple[int, float]]:
    rrf_scores: dict[int, float] = {}
    for q in queries:
        q_vec = vectorizer.transform([q]).toarray()[0]
        ranking = np.argsort(doc_matrix @ q_vec)[::-1].tolist()
        for rank_pos, idx in enumerate(ranking, start=1):
            rrf_scores[idx] = rrf_scores.get(idx, 0.0) + 1.0 / (k_rrf + rank_pos)
    return sorted(rrf_scores.items(), key=lambda x: x[1], reverse=True)[:top_k]

# សាកល្បងលំហូរ Conversational Rewrite -> Multi-Query RAG-Fusion
kb_docs = [
    "ACME Corp laptops can be returned within 30 days with an original sales receipt.",
    "Customers missing proof of purchase or invoice are eligible for store credit exchange only.",
    "ACME Corp annual leave grants 18 vacation days to permanent staff.",
]
vec = TfidfVectorizer(lowercase=True)
mat = vec.fit_transform(kb_docs).toarray()

history = [("What is ACME Corp refund window?", "30 days with receipt.")]
follow_up = "What if I lost it?"

rw = rewrite_conversational_query(history, follow_up)
mq = expand_multi_queries(rw.standalone_query)
raw_top1 = int(np.argmax(mat @ vec.transform([follow_up]).toarray()[0]))
fused_hits = multi_query_rrf_search(mq.expanded_queries, kb_docs, vec, mat, top_k=2)

print("=== ១. Conversational Query Rewriting & Multi-Query RAG-Fusion ===")
print(f"Follow-up (Raw)  : '{follow_up}' -> Naive Top-1 Doc #{raw_top1} (ខុស/ស្មានចៃដន្យ!)")
print(f"Rewritten Query  : '{rw.standalone_query}'")
print(f"Expanded Queries : {mq.expanded_queries}")
print("RAG-Fusion Top-2 :")
for idx, sc in fused_hits:
    print(f"  Doc #{idx} (RRF={sc:.5f}): {kb_docs[idx]}")
```

---

### ៣.២ ការអនុវត្ត HyDE (Hypothetical Document Embeddings) និងការវិភាគ HyDE Trap

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# ឯកសារបច្ចេកទេសដែលប្រើភាសាផ្លូវការ (ខុសពីភាសាសំណួរខ្លីរបស់អ្នកប្រើប្រាស់)
tech_docs = [
    "Write-Ahead Logging (WAL) prevents SQLite concurrency deadlock and write lock contention timeouts.",
    "Internal Incident Code INC-9042: Billing webhook retry queue stalled due to TLS certificate expiry.",
    "Gradient clipping caps global L2 norm to stabilize exploding gradients during backpropagation.",
]
tv = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
d_mat = tv.fit_transform(tech_docs).toarray()

def cosine_rank(text: str) -> list[tuple[int, float]]:
    q_v = tv.transform([text]).toarray()[0]
    scores = d_mat @ q_v
    return [(int(i), float(scores[i])) for i in np.argsort(scores)[::-1]]

# ករណី A (HyDE ជោគជ័យខ្លាំង!): សំណួរសាមញ្ញគ្មានពាក្យបច្ចេកទេសត្រួតគ្នា
q_conceptual = "Why does my database freeze when many users write at once?"
hypothetical_doc_a = (
    "Database write freezes under high concurrency are caused by write lock contention and deadlocks. "
    "Enabling Write-Ahead Logging (WAL) resolves SQLite write lock timeouts."
)

# ករណី B (The HyDE Trap!): សំណួរអំពីលេខកូដផ្ទៃក្នុង INC-9042 ដែល LLM មិនស្គាល់ -> Hallucination!
q_proprietary = "What caused INC-9042?"
hypothetical_doc_b_hallucinated = (
    "Incident INC-9042 refers to a neural network gradient explosion during backpropagation training."
)

print("\n=== ២. HyDE: When It Wins vs. The Proprietary-Entity Trap ===")
print(f"[Case A: Conceptual Query] '{q_conceptual}'")
print(f"  Direct Query Top-1 -> Doc #{cosine_rank(q_conceptual)[0][0]} (Score: {cosine_rank(q_conceptual)[0][1]:.4f})")
print(f"  HyDE Doc     Top-1 -> Doc #{cosine_rank(hypothetical_doc_a)[0][0]} (Score: {cosine_rank(hypothetical_doc_a)[0][1]:.4f}) -> ឈ្នះដាច់!")

print(f"\n[Case B: Proprietary Code] '{q_proprietary}'")
print(f"  Direct Query Top-1 -> Doc #{cosine_rank(q_proprietary)[0][0]} (Score: {cosine_rank(q_proprietary)[0][1]:.4f}) -> ត្រឹមត្រូវ!")
print(f"  HyDE Halluc. Top-1 -> Doc #{cosine_rank(hypothetical_doc_b_hallucinated)[0][0]} (Score: {cosine_rank(hypothetical_doc_b_hallucinated)[0][1]:.4f}) -> ខុសដោយសារ HyDE Trap!")
```

---

### ៣.៣ ការប្រៀបធៀប Raw Chunking ធៀបនឹង Contextual Retrieval (Recall@1 & MRR Benchmark)

ឧទាហរណ៍ខាងក្រោមបង្ហាញពីបញ្ហាពិតប្រាកដនៃរបាយការណ៍ហិរញ្ញវត្ថុ៖ Chunks ឆៅទាំង $4$ មានប្រយោគស្ទើរដូចគ្នាទាំងស្រុងដោយ **បាត់ឈ្មោះក្រុមហ៊ុន និងឆ្នាំ**។ នៅពេលបន្ថែម Contextual Prefix ក្នុងដំណាក់កាល Offline Ingestion, **Recall@1 លោតពី $25\%$ ឡើង $100\%$!**

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# ទិន្នន័យពិតប្រហាក់ប្រហែល៖ Chunks ឆៅពីរបាយការណ៍ 4 ផ្សេងគ្នាដែលបាត់ឈ្មោះក្រុមហ៊ុន/ត្រីមាស!
chunk_records = [
    {
        "id": "acme_2025_q4",
        "raw": "Total revenue increased by 14% compared to the prior quarter, driven by cloud subscriptions.",
        "context_prefix": "From ACME Corp Q4 2025 Financial Report (Cloud Division).",
    },
    {
        "id": "acme_2026_q1",
        "raw": "Total revenue increased by 22% compared to the prior quarter, driven by AI agent licenses.",
        "context_prefix": "From ACME Corp Q1 2026 Financial Report (AI Division).",
    },
    {
        "id": "beta_2025_q4",
        "raw": "Total revenue increased by 8% compared to the prior quarter, driven by hardware sales.",
        "context_prefix": "From BetaTech Q4 2025 Financial Report (Hardware Division).",
    },
    {
        "id": "beta_2026_q1",
        "raw": "Total revenue increased by 19% compared to the prior quarter, driven by enterprise support.",
        "context_prefix": "From BetaTech Q1 2026 Financial Report (Support Division).",
    },
]

eval_queries = [
    ("What was ACME Corp revenue growth in Q4 2025?", "acme_2025_q4"),
    ("What was ACME Corp revenue growth in Q1 2026?", "acme_2026_q1"),
    ("What was BetaTech revenue growth in Q4 2025?", "beta_2025_q4"),
    ("What was BetaTech revenue growth in Q1 2026?", "beta_2026_q1"),
]

def benchmark_index(corpus_texts: list[str], ids: list[str]) -> tuple[float, float]:
    vec = TfidfVectorizer(lowercase=True)
    mat = vec.fit_transform(corpus_texts).toarray()
    r1_hits = 0
    rr_sum = 0.0
    for q, target_id in eval_queries:
        scores = mat @ vec.transform([q]).toarray()[0]
        ranked_ids = [ids[i] for i in np.argsort(scores)[::-1]]
        rank = ranked_ids.index(target_id) + 1
        if rank == 1:
            r1_hits += 1
        rr_sum += 1.0 / rank
    return r1_hits / len(eval_queries), rr_sum / len(eval_queries)

ids_list = [r["id"] for r in chunk_records]
raw_corpus = [r["raw"] for r in chunk_records]
ctx_corpus = [f"{r['context_prefix']} {r['raw']}" for r in chunk_records]

r1_raw, mrr_raw = benchmark_index(raw_corpus, ids_list)
r1_ctx, mrr_ctx = benchmark_index(ctx_corpus, ids_list)

print("\n=== ៣. Raw Chunking vs. Contextual Retrieval Benchmark ===")
print(f"Raw Chunks (Context Lost)        | Recall@1: {r1_raw*100:5.1f}% | MRR: {mrr_raw:.4f}")
print(f"Contextualized Chunks (Enriched) | Recall@1: {r1_ctx*100:5.1f}% | MRR: {mrr_ctx:.4f} (Zero Extra Query Latency!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Conversational Query Rewriting** បំពេញសព្វនាមពីប្រវត្តិសន្ទនាទៅជា Standalone Query មុននឹងស្វែងរក; **Multi-Query Expansion + RRF** ពង្រីកពាក្យគន្លឹះច្រើនទស្សនៈ; **Sub-Question Decomposition** ដោះស្រាយសំណួរ Multi-Hop/ប្រៀបធៀប; និង **Step-Back Prompting** ទាញយកគោលការណ៍គ្រឹះកម្រិតខ្ពស់។
* **HyDE** បង្កើតឯកសារចម្លើយសន្មតដើម្បីបិទគម្លាត Query–Document Asymmetry ប៉ុន្តែ **ហាមប្រើតែមួយមុខលើលេខកូដ/ឈ្មោះផ្ទៃក្នុងក្រុមហ៊ុន** ព្រោះ LLM អាច Hallucinate ខុសទិសដៅ (ត្រូវផ្សំជាមួយ Sparse BM25 លើសំណួរដើម)។
* **Contextual Retrieval** ភ្ជាប់បរិបទឯកសារមេទៅលើ Chunk នីមួយៗក្នុងដំណាក់កាល **Offline Ingestion** (ប្រើ Prefix Caching ដើម្បីសន្សំចំណាយ) ដែលជួយបង្កើន Recall@k យ៉ាងខ្លាំងដោយ **គ្មាន Latency បន្ថែមពេល Query ឡើយ**!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)
1. ពន្យល់ពីបាតុភូត **Query–Document Asymmetry** ក្នុង Dense Vector Search និងរបៀបដែល **HyDE** ដោះស្រាយបញ្ហានេះ។ តើចម្លើយចុងក្រោយដែលបង្ហាញដល់អ្នកប្រើប្រាស់ត្រូវប្រើព័ត៌មានពី Hypothetical Document $\tilde{d}$ ឬពីឯកសារពិត $d^*$? ហេតុអ្វី?
2. ហេតុអ្វីបានជា **Contextual Retrieval** មានគុណសម្បត្តិផ្នែក **Online Query Latency** ល្អជាង HyDE និង Multi-Query Expansion? ហើយតើបច្ចេកទេសណាមួយពីមេរៀន ១៣.៥ ដែលជួយកាត់បន្ថយចំណាយ LLM Tokens ពេលបង្កើត Contextual Prefixes លើឯកសារ $100$ ទំព័រ?
3. ប្រៀបធៀប **Multi-Query Expansion** និង **Sub-Question Decomposition**។ ផ្តល់ឧទាហរណ៍សំណួរ $1$ សម្រាប់បច្ចេកទេសនីមួយៗដែលវាសមស្របបំផុត។
4. នៅក្នុងប្រព័ន្ធ RAG សម្រាប់ការសន្ទនាច្រើនជុំ ហេតុអ្វីបានជាការផ្ញើ `follow_up = "Does it apply to contractors too?"` ដោយផ្ទាល់ទៅ Embedding Model តែងតែផ្តល់លទ្ធផលស្វែងរកអន់ខ្លាំង?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)
**ករណីទី ១ (HyDE បំផ្លាញភាពសុក្រឹតលើសំណួរលេខកូដផលិតផល និង Error Codes!):** វិស្វករម្នាក់បើក **HyDE** ជាលំនាំដើមសម្រាប់សំណួរអ្នកប្រើប្រាស់ទាំង $100\%$ ក្នុងប្រព័ន្ធ Tech Support RAG ដោយបោះចោលសំណួរដើមរបស់អ្នកប្រើប្រាស់។ ជាលទ្ធផល សំណួរសួរគោលការណ៍ទូទៅប្រសើរឡើង $+15\%$ ប៉ុន្តែសំណួរសួរអំពីលេខកូដផ្ទៃក្នុង (ឧ. `"ERR-8821"`, `"SKU-KH-99"`) ធ្លាក់ Recall ពី $95\%$ មកសល់ត្រឹម $20\%$!
* **សំណួរ៖** ហេតុអ្វីបានជា HyDE ធ្វើឱ្យ Recall លើលេខកូដផ្ទៃក្នុងធ្លាក់ចុះធ្ងន់ធ្ងរ? ចូររចនាស្ថាបត្យកម្ម **Adaptive Hybrid Routing** (2 ជំហាន) ដើម្បីទទួលបានផលប្រយោជន៍ពី HyDE ដោយមិនបាត់បង់ភាពសុក្រឹតលើលេខកូដជាក់លាក់!

**ករណីទី ២ (Latency ហក់ឡើង $4\times$ ក្រោយបន្ថែម Multi-Query Expansion!):** និស្សិតម្នាក់អនុវត្ត Multi-Query Expansion ($M = 4$ សំណួរ) ដោយប្រើ `for q in expanded_queries: results.append(search_vector_db(q))` (ហៅជាលំដាប់ Sequential ដោយ $1$ ដងចំណាយ $180\text{ ms}$) ធ្វើឱ្យ Retrieval Latency កើនពី $180\text{ ms}$ ឡើងដល់ $720\text{ ms}$។
* **សំណួរ៖** តើត្រូវកែសម្រួលកូដ Python ដោយប្រើឧបករណ៍ណាមួយ (ពីជំពូកទី ៤ មេរៀន ៤.៣) ដើម្បីទាញ Latency នៃ Multi-Query ទាំង $4$ មកត្រឹម $\approx 180\text{ ms}$ វិញ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)
1. **លំហាត់ទី ១ (Sub-Question Decomposition + Per-Subquery Retrieval សម្រាប់ Multi-Hop Queries):**
   * ឱ្យសំណុំឯកសារ $4$ អំពីគោលការណ៍ឈប់សម្រាក និងប្រាក់ឧបត្ថម្ភនៅ **Cambodia** និង **Singapore**។
   * សរសេរអនុគមន៍ `decompose_comparison_query(query: str) -> list[str]` ដែលបំបែកសំណួរប្រៀបធៀប (ឧ. `"Compare annual leave in Cambodia and Singapore"`) ទៅជាសំណួររង $2$ (`"annual leave in Cambodia"`, `"annual leave in Singapore"`) រួចទាញ Top-1 ឯកសារពីសំណួររងនីមួយៗ និងប្រៀបធៀបការគ្របដណ្តប់ប្រភព (Evidence Coverage: តើបានទាំង $2$ ប្រទេសឬទេ?) ធៀបនឹងការស្វែងរកសំណួរដើមតែ $1$ ដង (`top_k=2`)!
2. **លំហាត់ទី ២ (Async Parallel Multi-Query Search Benchmark):**
   * សរសេរអនុគមន៍ `async def async_multi_query_search(queries, latency_sec=0.15)` ដោយប្រើ `asyncio.gather` រួចវាស់ល្បឿនប្រៀបធៀបរវាង Sequential Loop និង Async Concurrent Multi-Query លើ $M = 4$ សំណួរ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Query–Document Asymmetry** គឺជាភាពខុសគ្នានៃរចនាសម្ព័ន្ធ ប្រវែង និងវាក្យសព្ទរវាងសំណួរខ្លី និងឯកសារចម្លើយវែង ដែលធ្វើឱ្យ Embedding របស់វាមាន Cosine Similarity ទាប។ **HyDE** បង្កើតឯកសារសន្មត $\tilde{d}$ ដើម្បីស្វែងរកក្នុងតំបន់ Document Manifold ដូចគ្នា។ ចម្លើយចុងក្រោយ **ត្រូវប្រើតែព័ត៌មានពីឯកសារពិត $d^*$ ដែលទាញបានប៉ុណ្ណោះ** (បោះចោល $\tilde{d}$ ចោល!) ដើម្បីការពារ Hallucination។
2. **Contextual Retrieval** ដំណើរការបង្កើត Contextual Prefixes តែម្តងគត់នៅពេល **Offline Ingestion** ដូច្នេះពេលអ្នកប្រើប្រាស់សួរ Online វាមាន **Extra Latency $= 0\text{ ms}$** (ខុសពី HyDE/Multi-Query ដែលត្រូវហៅ LLM រាល់សំណួរ!)។ ដើម្បីកាត់ចំណាយ Token ពេល Contextualize Chunks ទាំងអស់នៃឯកសារ $100$ ទំព័រ យើងប្រើ **Prefix / Prompt Caching** (ដាក់ឯកសារមេ $D$ ជា Static Prefix ដូចគ្នានៅដើម Prompt ដើម្បីសន្សំថ្លៃ Input Tokens $80\%$–$90\%$)!
3. **Multi-Query Expansion** បង្កើតសំណួរន័យដូចគ្នាច្រើនរបៀបដើម្បីចាប់ពាក្យមានន័យដូចគ្នា (ឧ. *"How to speed up slow database?"* $\to$ *"optimize query latency"*, *"database indexing performance"*)។ **Sub-Question Decomposition** បំបែកសំណួរធំដែលមានច្រើនផ្នែកដាច់ដោយឡែកទៅជាសំណួររងឯករាជ្យ (ឧ. *"Compare Q1 revenue of ACME and BetaTech"* $\to$ Q1 ACME + Q1 BetaTech)។
4. សំណួរ `"Does it apply to contractors too?"` គ្មានប្រធានបទស្នូល (`"it"` សំដៅលើអ្វី?) ដូច្នេះ Vector Embedding របស់វាគ្រាន់តែចាប់យកពាក្យ `"contractors"` ដោយមិនដឹងថាត្រូវស្វែងរកគោលការណ៍ឈប់សម្រាក គោលការណ៍ធានារ៉ាប់រង ឬប្រាក់រង្វាន់ឡើយ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (HyDE Trap on Internal Codes):** LLM មិនស្គាល់អត្ថន័យនៃ `"ERR-8821"` ឬ `"SKU-KH-99"` ទេ ដូច្នេះ HyDE នឹងសរសេរចម្លើយសន្មតខុសប្រធានបទដែលអូស Vector ទៅខុសទិស។ **ដំណោះស្រាយ Adaptive Hybrid Routing:** (១) រក្សា **Sparse BM25 Search លើសំណួរដើម** ជានិច្ច (ដើម្បីចាប់លេខកូដ `ERR-8821` $100\%$), រួចផ្សំជាមួយ Dense HyDE តាម **RRF**, និង (២) បន្ថែម Router/Regex Check ដើម្បី **រំលង HyDE** ដោយស្វ័យប្រវត្តិនៅពេលសំណួរមាន Exact Entity/Error Code!
2. **ករណីទី ២ (Multi-Query Sequential Latency):** ប្រើ **`asyncio.gather`** (ពីមេរៀន ៤.៣) ដើម្បីបាញ់សំណើស្វែងរកទាំង $4$ **ស្របគ្នា (Concurrently)** ដែលបង្រួមពេលសរុបពី $\sum_{m=1}^{4} t_m \approx 720\text{ ms}$ មកត្រឹម $\max_m t_m \approx \mathbf{180\text{ ms}}$!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import asyncio
import re
import time
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Sub-Question Decomposition សម្រាប់ Multi-Hop Comparison ---
country_docs = {
    "kh_leave": "Cambodia office policy: full-time employees receive 18 days of annual leave and 14 public holidays.",
    "kh_bonus": "Cambodia office policy: annual bonus equals one month base salary paid in April.",
    "sg_leave": "Singapore office policy: full-time employees receive 14 days of annual leave and 11 public holidays.",
    "sg_bonus": "Singapore office policy: performance bonus ranges from 1 to 3 months depending on KPI rating.",
}

doc_ids = list(country_docs.keys())
doc_texts = list(country_docs.values())
vec = TfidfVectorizer(lowercase=True)
mat = vec.fit_transform(doc_texts).toarray()

def decompose_comparison_query(query: str) -> list[str]:
    """បំបែកសំណួរប្រៀបធៀប 'Compare <topic> in <A> and <B>' ទៅជា ២ សំណួររងឯករាជ្យ។"""
    m = re.search(r"compare\s+(.+?)\s+in\s+(\w+)\s+and\s+(\w+)", query, re.IGNORECASE)
    if m:
        topic, ent_a, ent_b = m.group(1), m.group(2), m.group(3)
        return [f"{topic} in {ent_a}", f"{topic} in {ent_b}"]
    return [query]

q_multi = "Compare annual leave in Cambodia and Singapore"
sub_qs = decompose_comparison_query(q_multi)

# ប្រមូល Top-1 ពីសំណួររងនីមួយៗ (ធានាបានភស្តុតាងគ្រប់ប្រទេសទាំង ២!)
decomposed_ids = []
for sq in sub_qs:
    top_idx = int(np.argmax(mat @ vec.transform([sq]).toarray()[0]))
    decomposed_ids.append(doc_ids[top_idx])

print("=== Lab 1: Multi-Hop Sub-Question Decomposition ===")
print(f"Original Query : '{q_multi}'")
print(f"Sub-Questions  : {sub_qs}")
print(f"Retrieved Docs : {decomposed_ids} -> Both Countries Covered: {set(decomposed_ids) == {'kh_leave', 'sg_leave'}}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Async Parallel Multi-Query Search Benchmark ---
async def mock_vector_search(q: str, latency: float = 0.12) -> str:
    await asyncio.sleep(latency)
    return f"hits({q})"

async def run_lab2() -> None:
    queries = ["q1", "q2", "q3", "q4"]
    t0 = time.perf_counter()
    for q in queries:
        await mock_vector_search(q, latency=0.12)
    t_seq = (time.perf_counter() - t0) * 1000

    t0 = time.perf_counter()
    await asyncio.gather(*(mock_vector_search(q, latency=0.12) for q in queries))
    t_async = (time.perf_counter() - t0) * 1000

    print("=== Lab 2: Sequential vs. Async Concurrent Multi-Query (M=4) ===")
    print(f"Sequential Loop : {t_seq:6.1f} ms")
    print(f"asyncio.gather  : {t_async:6.1f} ms (លឿនជាង {t_seq / t_async:.1f}x!)")

asyncio.run(run_lab2())
```