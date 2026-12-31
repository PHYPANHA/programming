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

### មេរៀនទី ៦.៤៖ មូលដ្ឋានទិន្នន័យវ៉ិចទ័រ និងការស្វែងរកតាមអត្ថន័យសម្រាប់ RAG និង AI Agents
*(Vector Databases & Semantic Search: FAISS, Chroma, HNSW, Metadata Filtering, and Hybrid Search with RRF)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **FAISS (`faiss-cpu`)**, **ChromaDB (`chromadb`)**, NumPy, Scikit-Learn

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីមូលហេតុដែល RDBMS និង Keyword Search មិនគ្រប់គ្រាន់** សម្រាប់ទិន្នន័យគ្មានរចនាសម្ព័ន្ធ (Unstructured Data) និងរៀបរាប់ពីស្ថាបត្យកម្មស្នូលនៃ **មូលដ្ឋានទិន្នន័យវ៉ិចទ័រ (Vector Databases)** និងរង្វាស់ចម្ងាយទាំង $3$ (Cosine, $L_2$, Inner Product)។
2. **វិភាគ និងប្រៀបធៀបក្បួនដោះស្រាយស្វែងរកវ៉ិចទ័រ** រវាង **Exact kNN ($O(N \cdot d)$)** និង **Approximate Nearest Neighbors (ANN)** រួមមាន **IVF (Inverted File Index)**, **HNSW (Hierarchical Navigable Small World — $O(\log N)$)** និង **Product Quantization (PQ)** ព្រមទាំងការថ្លឹងថ្លែងរវាង **Recall@k**, **Latency** និង **RAM Footprint**។
3. **រចនាយុទ្ធសាស្ត្រស្វែងរកកម្រិតឧស្សាហកម្ម** ដោយប្រើប្រាស់ **Metadata Filtering** (Pre-filtering vs. Post-filtering) និង **Hybrid Search** (ផ្សំ Dense Semantic Search + Sparse Lexical Search តាមរូបមន្ត **Reciprocal Rank Fusion — RRF**)។
4. **សរសេរកូដ Python អនុវត្តជាក់ស្តែង** ដោយប្រើ **FAISS**, **ChromaDB** និង **NumPy/Scikit-Learn** ដើម្បីវាស់ស្ទង់ប្រសិទ្ធភាព HNSW, កសាងប្រព័ន្ធ RAG Knowledge Base និងបង្កើត **Hybrid Search Engine** សម្រាប់ AI Agents។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៦.៣ យើងបានប្រើ **SQL និង B-Tree Index** ដើម្បីស្វែងរកទិន្នន័យតារាងដែលត្រូវគ្នាបេះបិទ (Exact Match ដូចជា `WHERE user_id = 12345` ឬ `WHERE price > 100`)។ ប៉ុន្តែនៅក្នុងប្រព័ន្ធ **RAG (Retrieval-Augmented Generation)** និង **AI Agents** អ្នកប្រើប្រាស់សួរសំណួរជាភាសាធម្មជាតិ ឧទាហរណ៍៖ *"តើខ្ញុំត្រូវដោះស្រាយបញ្ហាថ្មកុំព្យូទ័រឆាប់អស់ដោយរបៀបណា?"* ខណៈឯកសារក្នុងក្រុមហ៊ុនសរសេរថា *"វិធីពន្យារអាយុកាលថាមពលនៃ Laptop"* (គ្មានពាក្យដូចគ្នាបេះបិទសោះ!)។

**មូលដ្ឋានទិន្នន័យវ៉ិចទ័រ (Vector Databases)** ដោះស្រាយបញ្ហានេះដោយរក្សាទុក **Dense Vector Embeddings** ($\mathbf{v} \in \mathbb{R}^d$ ដែល $d \in \{384, 768, 1536, 3072\}$) ដែលបង្កើតដោយម៉ូដែល AI និងស្វែងរកឯកសារដែលមាន **អត្ថន័យជិតបំផុត (Semantic Similarity)** ក្នុងចំណោមឯកសាររាប់លានក្នុងរយៈពេលត្រឹមប៉ុន្មានមិល្លីវិនាទី។

---

### ២.១ ស្ថាបត្យកម្ម Vector Database និងរង្វាស់ចម្ងាយ (Distance Metrics)

ប្រព័ន្ធ Vector Database នីមួយៗរក្សាទុកកំណត់ត្រាមួយជា **Tuple ៤ ផ្នែក**៖
$$(\text{ID}, \; \text{Dense Vector } \mathbf{v} \in \mathbb{R}^d, \; \text{Payload / Text Chunk}, \; \text{Structured Metadata JSON})$$

នៅពេលមានសំណួរថ្មី (Query Vector $\mathbf{q} \in \mathbb{R}^d$) ប្រព័ន្ធគណនាភាពជិតគ្នាដោយប្រើរង្វាស់មួយក្នុងចំណោម $3$៖

| រង្វាស់ (Metric) | រូបមន្តគណិតវិទ្យា | លក្ខណៈសំខាន់ និងការប្រើប្រាស់ក្នុង AI |
| :--- | :--- | :--- |
| **Squared Euclidean ($L_2$)** | $d_{L_2}^2(\mathbf{q}, \mathbf{v}) = \sum_{i=1}^{d} (q_i - v_i)^2$ | វាស់ចម្ងាយបន្ទាត់ត្រង់ (កាន់តែតូច កាន់តែជិត)។ ល្អសម្រាប់រូបភាព និង Embeddings ដែលប្រវែងមានន័យ។ |
| **Cosine Distance** | $d_{\cos}(\mathbf{q}, \mathbf{v}) = 1 - \frac{\mathbf{q} \cdot \mathbf{v}}{\Vert\mathbf{q}\Vert_2 \Vert\mathbf{v}\Vert_2}$ | វាស់តែ **មុំទិសដៅ** មិនអាស្រ័យប្រវែងវ៉ិចទ័រ។ **ស្តង់ដារបំផុតសម្រាប់ Text Embeddings & RAG**។ |
| **Inner Product (IP / Dot)** | $s_{\text{IP}}(\mathbf{q}, \mathbf{v}) = \mathbf{q} \cdot \mathbf{v} = \sum_{i=1}^{d} q_i v_i$ | **លឿនបំផុត (SIMD)!** ប្រសិនបើវ៉ិចទ័រទាំងអស់ត្រូវបានធ្វើ **$L_2$ Normalization** ($\Vert\mathbf{v}\Vert_2 = 1$) នោះ **IP = Cosine Similarity** ហើយ $d_{L_2}^2 = 2(1 - \mathbf{q} \cdot \mathbf{v})$! |

---

### ២.២ Exact kNN ធៀបនឹង Approximate Nearest Neighbors (ANN): IVF, HNSW និង PQ

#### ១. ដែនកំណត់នៃ Exact kNN (Flat Brute-Force Scan)
ការគណនាប្រៀបធៀបសំណួរ $\mathbf{q}$ ជាមួយគ្រប់វ៉ិចទ័រទាំង $N$ ក្នុងមូលដ្ឋានទិន្នន័យ (ហៅថា `IndexFlat` ក្នុង FAISS) ផ្តល់ភាពត្រឹមត្រូវ **$100\%$ Exact Recall** ប៉ុន្តែមានភាពស្មុគស្មាញពេលវេលា **$O(N \cdot d)$**។
* បើ $N = 10,000,000$ វ៉ិចទ័រ និង $d = 1,536$ (`float32` = $4\text{ bytes}$)៖
  * ទំហំ RAM ត្រូវការ $\approx 10^7 \times 1536 \times 4\text{ bytes} \approx 57.2\text{ GB}$!
  * ការស្វែងរក $1$ សំណួរត្រូវធ្វើប្រមាណវិធីគុណ-បូក $1.536 \times 10^{10}$ ដង (យឺតរាប់វិនាទី)។

ដើម្បីស្វែងរកក្នុងពេល $< 10\text{ ms}$ ប្រព័ន្ធ Vector DBs ទំនើបប្រើ **ANN (Approximate Nearest Neighbors)** ដោយព្រមលះបង់ភាពត្រឹមត្រូវបន្តិចបន្តួច (ឧ. Recall@10 $= 97\%$–$99\%$ ជំនួសឱ្យ $100\%$) ដើម្បីទទួលបានល្បឿនលឿនជាងមុន **$100\times$ ដល់ $1,000\times$**!

#### ២. ក្បួនដោះស្រាយ ANN ស្នូលទាំង ៣ ក្នុងឧស្សាហកម្ម AI

1. **IVF (Inverted File Index — Clustering-Based)៖**
   * **គោលការណ៍៖** ប្រើក្បួន K-Means បែងចែកលំហវ៉ិចទ័រជាចង្កោម (Voronoi Cells) ចំនួន `nlist` (ឧ. $1,000$ ចង្កោម)។ ពេលមានសំណួរ $\mathbf{q}$ វាប្រៀបធៀប $\mathbf{q}$ ជាមួយតែចំណុចកណ្តាល (Centroids) ទាំង `nlist` រួចចូលស្វែងរកលម្អិតតែក្នុងចង្កោមជិតបំផុតចំនួន `nprobe` (ឧ. `nprobe = 10` ក្នុងចំណោម $1,000$ $\implies$ កាត់បន្ថយការគណនា $99\%$!)។
   * **Trade-off៖** បង្កើន `nprobe` $\implies$ Recall ខ្ពស់ជាង តែយឺតជាង។

2. **HNSW (Hierarchical Navigable Small World — Graph-Based, ស្តង់ដារឧស្សាហកម្ម!)៖**
   * **គោលការណ៍៖** សាងសង់ **ក្រាហ្វពហុស្រទាប់ (Multi-Layer Proximity Graph)** ស្រដៀងនឹង *Skip List* ឬ *ប្រព័ន្ធហោះហើរ + ផ្លូវល្បឿនលឿន + ផ្លូវភូមិ*៖
     ```
     Layer 2 (Sparse / Express) :  (A) ---------------------------> (Z)
                                    |                                |
     Layer 1 (Medium Highways)  :  (A) --------> (M) --------------> (Z)
                                    |             |                  |
     Layer 0 (All N Vectors)    :  (A)-(B)-(C)--(M)-(N)-(O)-(P)-(Y)-(Z) [រកឃើញជិតបំផុត!]
     ```
   * ការស្វែងរកចាប់ផ្តើមពីស្រទាប់លើបង្អស់ (លោតជំហានវែងៗចូលតំបន់គោលដៅយ៉ាងរហ័ស) រួចចុះមកស្រទាប់ក្រោមជាបន្តបន្ទាប់រហូតដល់ស្រទាប់ $0$ ដោយមានភាពស្មុគស្មាញពេលវេលាត្រឹម **$O(\log N)$**!
   * **ប៉ារ៉ាម៉ែត្រសំខាន់ៗទាំង $3$ នៃ HNSW៖**
     * `M` (ឧ. $16$–$32$)៖ ចំនួនតំណភ្ជាប់ (Edges) អតិបរមាក្នុង $1$ Node (ធំ $\implies$ Recall ខ្ពស់ តែស៊ី RAM ច្រើន)។
     * `efConstruction`៖ ទំហំបញ្ជីស្វែងរកពេលកសាង Index (ធំ $\implies$ គុណភាពក្រាហ្វល្អ តែបង្កើត Index យឺត)។
     * `efSearch`៖ ទំហំបញ្ជីស្វែងរកពេល Query (អាចកែនៅពេល Runtime ដើម្បីថ្លឹងថ្លែង **Recall vs. Latency**!)។

3. **Vector Quantization (Scalar Quantization `SQ8` & Product Quantization `PQ`)៖**
   * ដើម្បីកាត់បន្ថយការប្រើប្រាស់ RAM នៃ HNSW/IVF លើវ៉ិចទ័ររាប់សិបលាន គេបង្រួម `float32` ($4\text{ bytes}$) ទៅជា `int8` (**SQ8** — សន្សំ RAM $4\times$) ឬបំបែកវ៉ិចទ័រ $d$ វិមាត្រជា $m$ កំណាត់តូចៗហើយជំនួសដោយលេខកូដ Centroid $1\text{ byte}$ (**PQ** — សន្សំ RAM ដល់ $16\times$–$64\times$!)។

#### ៣. រង្វាស់គុណភាព ANN: **Recall@k**
$$\text{Recall@}k = \frac{\vert \text{ANN\_Top\_}k \cap \text{Exact\_Top\_}k \vert}{k} \in [0, 1]$$
*(ឧទាហរណ៍៖ បើក្នុងចំណោមឯកសារកំពូលទាំង $10$ ដែល HNSW រកឃើញ មាន $9$ ឯកសារត្រូវគ្នានឹងលទ្ធផល Exact Brute-Force នោះ $\text{Recall@10} = 0.90$ ឬ $90\%$)*។

---

### ២.៣ Metadata Filtering និង Hybrid Search (Reciprocal Rank Fusion — RRF)

#### ១. Metadata Filtering: Pre-Filtering vs. Post-Filtering vs. Single-Stage (Filtered HNSW)
ក្នុងប្រព័ន្ធ RAG ពិតប្រាកដ យើងមិនដែលស្វែងរកលើឯកសារទាំងអស់ដោយគ្មានលក្ខខណ្ឌទេ (ឧ. `WHERE tenant_id = 'company_A' AND year >= 2025` ដើម្បីសុវត្ថិភាពព័ត៌មាន Multi-Tenant)៖
* **Post-Filtering (ហានិភ័យ Starvation!)៖** ស្វែងរក ANN យក Top-$k$ (ឧ. $k=10$) សិន រួចទើបចម្រាញ់តាមលក្ខខណ្ឌ Metadata។ *បញ្ហា៖* ប្រសិនបើមានតែ $1\%$ នៃឯកសារត្រូវនឹង Filter នោះក្នុង Top-$10$ អាចសល់ **$0$ លទ្ធផល**!
* **Pre-Filtering៖** ចម្រាញ់តាម Metadata មុន រួចទើបស្វែងរកវ៉ិចទ័រលើសំណុំរងនោះ (ប៉ុន្តែអាចបំផ្លាញតំណភ្ជាប់ក្រាហ្វ HNSW បើមិនគ្រប់គ្រងល្អ)។
* **Single-Stage / Filter-Aware HNSW (ស្តង់ដារ Qdrant, Chroma, pgvector)៖** ត្រួតពិនិត្យលក្ខខណ្ឌ Metadata **ក្នុងពេលកំពុងដើរលើក្រាហ្វ HNSW** ដើម្បីធានាថាបានគ្រប់ $k$ លទ្ធផលដែលត្រូវលក្ខខណ្ឌ និងមានល្បឿនលឿន។

#### ២. Hybrid Search និង Reciprocal Rank Fusion (RRF)
* **ដែនកំណត់នៃ Dense Vector Search តែមួយមុខ៖** ពូកែយល់អត្ថន័យ និងពាក្យមានន័យដូចគ្នា (Synonyms) ប៉ុន្តែ **ខ្សោយលើពាក្យបច្ចេកទេសជាក់លាក់ លេខកូដផលិតផល ឬលេខ Error** (ឧ. ស្វែងរក `"Error Code ERR-4092"` ឬ `"SKU-9981X"`)។
* **ដែនកំណត់នៃ Sparse Keyword Search (BM25 / TF-IDF) តែមួយមុខ៖** ពូកែផ្គូផ្គងពាក្យជាក់លាក់ $100\%$ ប៉ុន្តែមិនយល់អត្ថន័យប្រយោគទេ។
* **ដំណោះស្រាយស្តង់ដារ RAG ទំនើប — Hybrid Search + RRF៖** ដំណើរការស្វែងរកទាំងពីរស្របគ្នា រួចផ្សំលំដាប់លទ្ធផល (Ranks) ចូលគ្នាតាមរូបមន្ត **Reciprocal Rank Fusion (RRF)** (មិនចាំបាច់ធ្វើ Score Normalization ទេ ព្រោះពឹងផ្អែកតែលើលំដាប់ថ្នាក់ $\text{rank}_r(d) \in \{1, 2, 3, \dots\}$ ហើយជាទូទៅកំណត់ $k_{\text{rrf}} = 60$)៖

$$\text{RRF\_Score}(d) = \sum_{r \in \{\text{dense}, \text{sparse}\}} \frac{1}{k_{\text{rrf}} + \text{rank}_r(d)}$$

*(ឯកសារណាដែលជាប់ចំណាត់ថ្នាក់ខ្ពស់ **ទាំងក្នុង Dense Semantic Search និង Sparse Keyword Search** នឹងទទួលបានពិន្ទុ RRF ខ្ពស់បំផុត!)*

---

### ២.៤ តារាងប្រៀបធៀបប្រព័ន្ធ Vector Databases សំខាន់ៗក្នុងឧស្សាហកម្ម AI

| ប្រព័ន្ធ / បណ្ណាល័យ | ប្រភេទស្ថាបត្យកម្ម | ចំណុចខ្លាំងស្នូល | ពេលណាគួរប្រើ? |
| :--- | :--- | :--- | :--- |
| **FAISS** (Meta AI) | C++ Vector Index Library | លឿនបំផុត, គាំទ្រ GPU, មាន Index ច្រើន (Flat, IVF, HNSW, PQ) | ការស្រាវជ្រាវ ML, ទិន្នន័យរាប់រយលាន, Custom Retrieval Engines (គ្មាន Metadata DB ស្រាប់) |
| **ChromaDB** | Embedded / Client-Server Vector DB | ងាយតំឡើង (`pip install chromadb`), ភ្ជាប់ Metadata & Embeddings ស្រាប់ | Prototyping រហ័ស, Local RAG, កម្មវិធី AI Agent ខ្នាតតូច-មធ្យម |
| **Qdrant** | Dedicated Vector DB (Rust) | Filter-Aware HNSW លឿនខ្លាំង, គាំទ្រ Hybrid (Dense + Sparse), Quantization | **Production RAG & AI Agents ខ្នាតធំ** ដែលត្រូវការ Metadata Filtering ស្មុគស្មាញ |
| **pgvector** (PostgreSQL) | Extension លើ PostgreSQL | រួមបញ្ចូល SQL ACID + Joins + HNSW ក្នុង Database តែមួយគត់! | ក្រុមហ៊ុនដែលប្រើ PostgreSQL ស្រាប់ (កាត់បន្ថយភាពស្មុគស្មាញប្រព័ន្ធ) |
| **Pinecone** | Fully Managed Cloud SaaS | Serverless Auto-Scaling, មិនបាច់គ្រប់គ្រង Infrastructure | ក្រុមការងារដែលចង់បាន Managed Cloud Service ដោយគ្មាន DevOps |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install faiss-cpu chromadb numpy scikit-learn`)*

### ៣.១ FAISS Benchmark៖ Exact `IndexFlatIP` ធៀបនឹង ANN `IndexHNSWFlat` (Latency & Recall@10)

កូដខាងក្រោមផ្ទៀងផ្ទាត់លើវ៉ិចទ័រ $N = 50,000$ វិមាត្រ $d = 128$ ដោយប្រើ **$L_2$ Normalization** (`faiss.normalize_L2`) ដើម្បីឱ្យ Inner Product ស្មើនឹង Cosine Similarity៖

```python
import time
import faiss
import numpy as np

# ១. បង្កើតម៉ាទ្រីស Embeddings ចំនួន 50,000 ឯកសារ និង 100 សំណួរ (វិមាត្រ d = 128, float32)
rng = np.random.default_rng(42)
N, d, n_queries, k = 50_000, 128, 100, 10

# FAISS ទាមទារប្រភេទទិន្នន័យ float32 និង Contiguous C-Order ជានិច្ច!
doc_vectors = np.ascontiguousarray(rng.standard_normal((N, d)).astype(np.float32))
query_vectors = np.ascontiguousarray(rng.standard_normal((n_queries, d)).astype(np.float32))

# ជំហានសំខាន់បំផុត៖ L2-Normalize ដើម្បីឱ្យ Inner Product == Cosine Similarity!
faiss.normalize_L2(doc_vectors)
faiss.normalize_L2(query_vectors)

# ២. Exact Search Baseline (Brute-Force IndexFlatIP -> 100% Exact Recall)
flat_index = faiss.IndexFlatIP(d)
flat_index.add(doc_vectors)

t0 = time.perf_counter()
_, exact_ids = flat_index.search(query_vectors, k)
t_flat_ms = (time.perf_counter() - t0) * 1000 / n_queries

# ៣. ANN Graph Search (IndexHNSWFlat ជាមួយ Inner Product Metric, M=32)
hnsw_index = faiss.IndexHNSWFlat(d, 32, faiss.METRIC_INNER_PRODUCT)
hnsw_index.hnsw.efConstruction = 64
hnsw_index.add(doc_vectors)

print(f"=== FAISS Benchmark (N={N:,}, d={d}, Top-{k}, avg per query) ===")
print(f"Exact FlatIP (O(N*d)) -> Latency: {t_flat_ms:.3f} ms | Recall@{k}: 100.0%\n")

# ៤. ពិសោធន៍ Trade-off រវាង efSearch, Latency និង Recall@10
for ef_s in [16, 32, 64, 128]:
    hnsw_index.hnsw.efSearch = ef_s
    t0 = time.perf_counter()
    _, ann_ids = hnsw_index.search(query_vectors, k)
    t_ann_ms = (time.perf_counter() - t0) * 1000 / n_queries

    # គណនា Recall@k ជាមធ្យមលើគ្រប់ 100 សំណួរ
    recalls = [
        len(set(exact_ids[i]).intersection(ann_ids[i])) / k
        for i in range(n_queries)
    ]
    avg_recall = float(np.mean(recalls)) * 100
    speedup = t_flat_ms / t_ann_ms
    print(f"HNSW (efSearch={ef_s:3d})  -> Latency: {t_ann_ms:.3f} ms ({speedup:4.1f}x faster) | Recall@{k}: {avg_recall:5.1f}%")
```

---

### ៣.២ ChromaDB សម្រាប់ RAG Knowledge Base ជាមួយ Metadata Filtering (`where` Clause)

```python
import chromadb

# បង្កើត ChromaDB Client ក្នុង RAM (ឬប្រើ chromadb.PersistentClient(path="./chroma_db") ដើម្បីរក្សាលើ Disk)
client = chromadb.EphemeralClient()

# កំណត់ hnsw:space = "cosine" ដើម្បីប្រើ Cosine Distance
collection = client.get_or_create_collection(
    name="company_rag_kb",
    metadata={"hnsw:space": "cosine"},
)

# ឧទាហរណ៍បញ្ចូលឯកសារជាមួយ Custom Embeddings (វិមាត្រ 3 ដើម្បីងាយមើលអត្ថន័យ) និង Metadata
# ក្នុងផលិតកម្មពិត វ៉ិចទ័រត្រូវបង្កើតដោយ Embedding Model (ឧ. text-embedding-004 ឬ bge-m3)
collection.add(
    ids=["doc_hr_2025", "doc_hr_2026", "doc_eng_2026", "doc_fin_2026"],
    embeddings=[
        [0.90, 0.10, 0.05],  # HR 2025 (ប្រធានបទច្បាប់ឈប់សម្រាក)
        [0.92, 0.08, 0.04],  # HR 2026 (គោលការណ៍ឈប់សម្រាកថ្មី!)
        [0.10, 0.95, 0.05],  # Engineering 2026 (ស្ថាបត្យកម្ម AI)
        [0.15, 0.10, 0.94],  # Finance 2026 (ថវិកាប្រចាំឆ្នាំ)
    ],
    documents=[
        "គោលការណ៍ឈប់សម្រាកប្រចាំឆ្នាំ ២០២៥៖ បុគ្គលិកទទួលបាន ១៥ ថ្ងៃ។",
        "គោលការណ៍ឈប់សម្រាកប្រចាំឆ្នាំ ២០២៦ (ថ្មី)៖ បុគ្គលិកទទួលបាន ១៨ ថ្ងៃ។",
        "ស្ថាបត្យកម្ម RAG ឆ្នាំ ២០២៦ ប្រើប្រាស់ Hybrid Search និង HNSW Index។",
        "របាយការណ៍ថវិកាហិរញ្ញវត្ថុប្រចាំឆ្នាំ ២០២៦ សម្រាប់គម្រោង AI។",
    ],
    metadatas=[
        {"department": "HR", "year": 2025, "access_level": "public"},
        {"department": "HR", "year": 2026, "access_level": "public"},
        {"department": "Engineering", "year": 2026, "access_level": "internal"},
        {"department": "Finance", "year": 2026, "access_level": "confidential"},
    ],
)

# សំណួរអ្នកប្រើប្រាស់អំពីច្បាប់ឈប់សម្រាក (ជិតនឹង HR) + Metadata Filter: យកតែឆ្នាំ >= 2026 និង public!
query_embedding = [[0.91, 0.09, 0.05]]
results = collection.query(
    query_embeddings=query_embedding,
    n_results=2,
    where={"$and": [{"year": {"$gte": 2026}}, {"access_level": {"$eq": "public"}}]},
)

print("=== ChromaDB Filtered Semantic Search (year >= 2026 AND access_level == 'public') ===")
for doc_id, doc_text, dist, meta in zip(
    results["ids"][0], results["documents"][0], results["distances"][0], results["metadatas"][0]
):
    print(f"  ID: {doc_id:12} | Cosine Dist: {dist:.4f} | Meta: {meta}")
    print(f"      Text: {doc_text}")
```

---

### ៣.៣ ការកសាង Hybrid Search Engine (Dense + Sparse TF-IDF + Reciprocal Rank Fusion — RRF)

កូដខាងក្រោមបង្ហាញពីមូលហេតុដែល **Hybrid Search + RRF** ឈ្នះទាំង Dense-Only និង Sparse-Only នៅពេលសំណួរមានទាំងអត្ថន័យទូទៅ និងលេខកូដបច្ចេកទេសជាក់លាក់ (`ERR-4092`)៖

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# សំណុំឯកសារជំនួយបច្ចេកទេស (Tech Support Knowledge Base)
corpus = [
    "Troubleshooting laptop battery drain and power optimization tips",        # Doc 0
    "Error code ERR-4092: GPU out of memory during FAISS index creation",      # Doc 1 (មានលេខកូដ ERR-4092!)
    "How to speed up vector database queries using HNSW efSearch tuning",      # Doc 2
    "Fixing CUDA memory allocation failures in PyTorch deep learning",         # Doc 3 (អត្ថន័យជិត GPU memory)
    "SQL indexing best practices with PostgreSQL B-Tree and pgvector",         # Doc 4
]

# ១. Sparse Retriever (TF-IDF Keyword Search)
tfidf = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
sparse_matrix = tfidf.fit_transform(corpus).toarray()

# ២. ក្លែងធ្វើ Dense Semantic Embeddings (Normalized វិមាត្រ 3: [Hardware/Battery, GPU/Memory, DB/Index])
dense_matrix = np.array([
    [0.98, 0.10, 0.05],  # Doc 0: Battery
    [0.05, 0.90, 0.43],  # Doc 1: GPU OOM + FAISS
    [0.05, 0.20, 0.97],  # Doc 2: Vector DB HNSW
    [0.05, 0.99, 0.10],  # Doc 3: GPU Memory (ពិន្ទុ Dense ខ្ពស់ជាង Doc 1 បន្តិច!)
    [0.02, 0.10, 0.99],  # Doc 4: SQL / pgvector
], dtype=np.float32)
dense_matrix /= np.linalg.norm(dense_matrix, axis=1, keepdims=True)

def reciprocal_rank_fusion(
    ranked_lists: list[list[int]],
    k_rrf: int = 60,
) -> list[tuple[int, float]]:
    """ផ្សំបញ្ជីលំដាប់ឯកសារពី Retrievers ច្រើនចូលគ្នាតាមរូបមន្ត RRF។"""
    rrf_scores: dict[int, float] = {}
    for ranking in ranked_lists:
        for rank_pos, doc_idx in enumerate(ranking, start=1):
            rrf_scores[doc_idx] = rrf_scores.get(doc_idx, 0.0) + (1.0 / (k_rrf + rank_pos))
    return sorted(rrf_scores.items(), key=lambda x: x[1], reverse=True)

# សំណួរអ្នកប្រើប្រាស់៖ មានទាំងអត្ថន័យ GPU Memory និងលេខកូដជាក់លាក់ ERR-4092
query_text = "how to fix GPU memory issue ERR-4092"
query_dense = np.array([0.05, 0.95, 0.30], dtype=np.float32)
query_dense /= np.linalg.norm(query_dense)

# គណនាលំដាប់ថ្នាក់ដាច់ដោយឡែកពី Dense និង Sparse
dense_scores = dense_matrix @ query_dense
sparse_scores = sparse_matrix @ tfidf.transform([query_text]).toarray()[0]

dense_ranking = np.argsort(dense_scores)[::-1].tolist()
sparse_ranking = np.argsort(sparse_scores)[::-1].tolist()
hybrid_rrf = reciprocal_rank_fusion([dense_ranking, sparse_ranking], k_rrf=60)

print(f"Query: '{query_text}'\n")
print(f"Dense-Only  Top-1 -> Doc {dense_ranking[0]}: {corpus[dense_ranking[0]]}")
print(f"Sparse-Only Top-1 -> Doc {sparse_ranking[0]}: {corpus[sparse_ranking[0]]}")
print("\n=== Hybrid Search (Dense + Sparse via RRF) Top-3 ===")
for doc_idx, score in hybrid_rrf[:3]:
    print(f"  Doc {doc_idx} | RRF Score: {score:.5f} | {corpus[doc_idx]}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Vector Databases** រក្សាទុក Dense Embeddings ($\mathbb{R}^d$) រួមជាមួយ Payload និង Metadata ដើម្បីស្វែងរកតាមអត្ថន័យ (**Semantic Search**) សម្រាប់ប្រព័ន្ធ RAG និង AI Agent Long-Term Memory។
* **Exact Flat Search ($O(N \cdot d)$)** ផ្តល់ Recall $100\%$ តែយឺតលើទិន្នន័យធំ ចំណែក **ANN (IVF, HNSW — $O(\log N)$)** និង **Quantization (SQ8/PQ)** បង្កើនល្បឿនរាប់រយដងដោយរក្សា **Recall@k** ខ្ពស់ ($95\%$–$99\%$)។
* ដើម្បីការពារបញ្ហា **Post-Filtering Starvation** ត្រូវប្រើ **Filter-Aware / Single-Stage Metadata Filtering** (ដូចក្នុង Chroma, Qdrant, pgvector)។
* **Hybrid Search** (Dense Semantic + Sparse Keyword/BM25 ផ្សំដោយ **Reciprocal Rank Fusion — RRF**) គឺជាស្តង់ដារឧស្សាហកម្មសម្រាប់ប្រព័ន្ធ RAG ដែលត្រូវការទាំងការយល់អត្ថន័យ និងភាពសុក្រឹតលើលេខកូដ/ពាក្យបច្ចេកទេសជាក់លាក់។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីរបៀបដំណើរការនៃក្រាហ្វពហុស្រទាប់ក្នុងក្បួនដោះស្រាយ **HNSW (Hierarchical Navigable Small World)**។ តើការបង្កើនប៉ារ៉ាម៉ែត្រ **`efSearch`** នៅពេល Query ជះឥទ្ធិពលយ៉ាងដូចម្តេចទៅលើ **Latency** និង **Recall@k**?
2. ហេតុអ្វីបានជាការប្រើប្រាស់ **Dense Vector Search តែមួយមុខ** ជារឿយៗបរាជ័យលើសំណួរដែលមានលេខកូដផលិតផល ឬលេខសម្គាល់ជាក់លាក់ (ឧ. `"Invoice #INV-2026-8841"`) ហើយតើ **Hybrid Search + RRF** ដោះស្រាយបញ្ហានេះយ៉ាងដូចម្តេច?
3. គណនាដោយដៃនូវពិន្ទុ **RRF** ($k_{\text{rrf}} = 60$) សម្រាប់ឯកសារ $2$ គឺ `Doc_A` (ជាប់លេខ $1$ ក្នុង Dense និងលេខ $5$ ក្នុង Sparse) និង `Doc_B` (ជាប់លេខ $2$ ក្នុង Dense និងលេខ $2$ ក្នុង Sparse)។ តើឯកសារណាឈ្នះចំណាត់ថ្នាក់ទី $1$?
4. ក្នុងប្រព័ន្ធ Multi-Tenant SaaS AI ដែលក្រុមហ៊ុននីមួយៗមានឯកសារសម្ងាត់ផ្ទាល់ខ្លួន ហេតុអ្វីបានជាវិស្វករត្រូវប្រើ **Filter-Aware Metadata Filtering** (`tenant_id == 'company_A'`) ជំនួសឱ្យការប្រើ Post-Filtering លើលទ្ធផល Top-10?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (ភ្លេច $L_2$ Normalization មុនប្រើ FAISS `IndexFlatIP`)៖** វិស្វករម្នាក់ចង់ស្វែងរកឯកសារតាម **Cosine Similarity** ដោយប្រើ `faiss.IndexFlatIP(d)` ប៉ុន្តែឯកសារ `Doc_1` ដែលមានទិសដៅខុសពីសំណួរ (`cos = 0.60`) បែរជាជាប់ចំណាត់ថ្នាក់ទី $1$ ឈ្នះឯកសារ `Doc_0` ដែលមានទិសដៅដូចគ្នាបេះបិទ (`cos = 1.00`)!

```python
import faiss
import numpy as np

# Doc_0 មានទិសដៅដូច query បេះបិទ តែប្រវែងខ្លី; Doc_1 មានប្រវែងធំជាង 10 ដង!
docs = np.array([[1.0, 0.0], [6.0, 8.0]], dtype=np.float32)
query = np.array([[1.0, 0.0]], dtype=np.float32)

index = faiss.IndexFlatIP(2)
index.add(docs)
scores, ids = index.search(query, k=2)
print("Top IDs:", ids[0], "| Scores:", scores[0])  # Output: Top IDs: [1, 0] | Scores: [6.0, 1.0] (ខុស!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `Doc_1` ទទួលបានពិន្ទុ `6.0` ឈ្នះ `Doc_0` (`1.0`)? ចូរកែសម្រួលកូដនេះដោយប្រើ `faiss.normalize_L2` ដើម្បីឱ្យ `IndexFlatIP` គណនា Cosine Similarity ពិតប្រាកដ។

**ករណីទី ២ (Post-Filtering Starvation)៖** វិស្វករម្នាក់សាងសង់ប្រព័ន្ធស្វែងរកដោយទាញយក `top_k = 5` ពី FAISS សិន រួចប្រើ Python `if doc["year"] == 2026:` ដើម្បីចម្រាញ់លទ្ធផល។ ជាលទ្ធផល ប្រព័ន្ធ RAG ជារឿយៗត្រឡប់បញ្ជីទទេ `[]` ធ្វើឱ្យ LLM ឆ្លើយថា *"រកមិនឃើញព័ត៌មាន"* ទាំងដែលមានឯកសារឆ្នាំ `2026` ចំនួន $200$ ឯកសារក្នុងមូលដ្ឋានទិន្នន័យ!

* **សំណួរ៖** ពន្យល់ពីបាតុភូត **Post-Filtering Starvation** នេះ និងបង្ហាញដំណោះស្រាយ $2$ យ៉ាង (១. ការប្រើ Vector DB ដែលគាំទ្រ Filter-Aware Index ដូច Chroma/Qdrant ឬ ២. Over-fetching / Partitioning បើប្រើ FAISS)។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនា RAM Footprint នៃ Vector Index & ការសន្សំដោយ Quantization)៖**
   * សរសេរអនុគមន៍ Python `estimate_vector_ram_gb(n_vectors: int, dim: int, dtype_bytes: int = 4, hnsw_m: int = 16) -> dict` ដែលគណនាទំហំ RAM ប្រហាក់ប្រហែលគិតជា GB សម្រាប់៖
     * Raw Vectors: $N \times d \times \text{dtype\_bytes}$
     * HNSW Graph Overhead (ប្រហាក់ប្រហែល $N \times M \times 2 \times 4\text{ bytes}$)
   * ប្រៀបធៀបទំហំ RAM សម្រាប់ $N = 10,000,000$ វ៉ិចទ័រ វិមាត្រ $d = 1,536$ រវាង `float32` (`4 bytes`) និង Scalar Quantized `int8` (`1 byte`)។
2. **លំហាត់ទី ២ (AI Agent Long-Term Episodic Memory ជាមួយ Time-Decay Reranking)៖**
   * ក្នុង AI Agent អង្គចងចាំដែលទើបកើតឡើងថ្មីៗ (Recency) តែងមានសារៈសំខាន់ជាងអង្គចងចាំចាស់ៗកាលពី $1$ ឆ្នាំមុន។
   * សរសេរអនុគមន៍ `retrieve_agent_memory(query_vec, memories, alpha_decay=0.05, top_k=2)` ដែលគណនាពិន្ទុរួម៖
     $$\text{Final\_Score}(m) = \text{CosineSim}(\mathbf{q}, \mathbf{v}_m) \times \exp(-\alpha_{\text{decay}} \cdot \text{age\_days}_m)$$
   * សាកល្បងលើកំណត់ត្រាចងចាំ $3$ (១. អត្ថន័យជិតខ្លាំងតែចាស់ $60$ ថ្ងៃ, ២. អត្ថន័យជិតខ្លាំងនិងថ្មី $1$ ថ្ងៃ, ៣. អត្ថន័យឆ្ងាយតែថ្មី $0$ ថ្ងៃ) ដើម្បីផ្ទៀងផ្ទាត់ថាការ Rerank ដំណើរការត្រឹមត្រូវ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **HNSW** រៀបចំវ៉ិចទ័រជាក្រាហ្វពហុស្រទាប់ ដែលស្រទាប់លើៗមាន Nodes តិចនិងតំណភ្ជាប់វែង (Express Highways) សម្រាប់លោតចូលតំបន់គោលដៅយ៉ាងលឿន ចំណែកស្រទាប់ $0$ មានគ្រប់វ៉ិចទ័រទាំងអស់សម្រាប់ស្វែងរកលម្អិត ($O(\log N)$)។ ការបង្កើន **`efSearch`** ធ្វើឱ្យក្បួនដោះស្រាយត្រួតពិនិត្យ Nodes ជិតខាងច្រើនជាងមុន $\implies$ **Recall@k កើនឡើង** ប៉ុន្តែ **Latency ក៏កើនឡើង (យឺតជាងមុនបន្តិច)** ដែរ។
2. Dense Embedding Models បង្រួមប្រយោគទៅជាវ៉ិចទ័រអត្ថន័យ ដូច្នេះលេខកូដដូច `"INV-2026-8841"` ជារឿយៗត្រូវបានកាត់ជា Subword Tokens ដែលគ្មានអត្ថន័យច្បាស់ក្នុងលំហ Embedding។ **Hybrid Search** រួមបញ្ចូល **Sparse Keyword Search (BM25/TF-IDF)** ដែលផ្គូផ្គង `"INV-2026-8841"` ត្រឹមត្រូវ $100\%$ ជាមួយ **Dense Search** ដែលយល់អត្ថន័យ រួចផ្សំលំដាប់ថ្នាក់ដោយ **RRF**។
3. ការគណនាពិន្ទុ RRF ($k_{\text{rrf}} = 60$)៖
   * $\text{RRF}(\text{Doc\_A}) = \frac{1}{60 + 1} + \frac{1}{60 + 5} = \frac{1}{61} + \frac{1}{65} \approx 0.01639 + 0.01538 = \mathbf{0.03178}$
   * $\text{RRF}(\text{Doc\_B}) = \frac{1}{60 + 2} + \frac{1}{60 + 2} = \frac{2}{62} \approx \mathbf{0.03226}$
   * **សន្និដ្ឋាន៖** **`Doc_B`** ឈ្នះចំណាត់ថ្នាក់ទី $1$ ($0.03226 > 0.03178$) ព្រោះវាទទួលបានចំណាត់ថ្នាក់ខ្ពស់ជាប់លាប់ទាំងពីរប្រព័ន្ធ!
4. ក្នុង Multi-Tenant SaaS, បើប្រើ Post-Filtering លើ Top-10 លទ្ធផលដើមទាំង $10$ អាចសុទ្ធតែជាឯកសាររបស់ក្រុមហ៊ុនផ្សេង (ធ្វើឱ្យចម្រាញ់សល់ $0$ លទ្ធផល — Starvation)។ ការប្រើ **Filter-Aware Metadata Filtering** ធានាទាំង **សុវត្ថិភាពព័ត៌មាន (Zero Cross-Tenant Data Leak)** និងធានាថានឹងរកឃើញគ្រប់ $k$ ឯកសារល្អបំផុតក្នុងចំណោមឯកសាររបស់ក្រុមហ៊ុននោះ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Missing $L_2$ Normalization)៖** `IndexFlatIP` គណនាផលគុណស្កាលែ $\mathbf{q} \cdot \mathbf{v} = \Vert\mathbf{q}\Vert_2 \Vert\mathbf{v}\Vert_2 \cos\theta$។ ដោយសារ `Doc_1` មានប្រវែង $\Vert[6, 8]\Vert_2 = 10$ នោះ $1 \times 10 \times 0.6 = 6.0 > 1.0$។
   * **កូដកែសម្រួល៖** ហៅ `faiss.normalize_L2(docs)` និង `faiss.normalize_L2(query)` មុនពេល `index.add(docs)` និង `index.search(query, k=2)` (ពេលនោះ `Doc_0` នឹងឈ្នះដោយពិន្ទុ `1.0` ធៀបនឹង `0.6`)។
2. **ករណីទី ២ (Post-Filtering Starvation)៖** ឯកសារកំពូលទាំង $5$ ពី FAISS សុទ្ធតែជាឆ្នាំចាស់ៗ (ឧ. 2023–2025) ដូច្នេះក្រោយចម្រាញ់ `year == 2026` លទ្ធផលសល់ទទេ `[]`។
   * **ដំណោះស្រាយទី ១ (ល្អបំផុត)៖** ប្រើ Vector DB ដែលគាំទ្រ Filter-Aware HNSW (Chroma, Qdrant, pgvector) ដោយបញ្ជូនលក្ខខណ្ឌ `where={"year": 2026}` ចូលផ្ទាល់ក្នុង Query។
   * **ដំណោះស្រាយទី ២ (សម្រាប់ FAISS)៖** ប្រើ `faiss.IDSelectorBatch` (Filtered Search ក្នុង FAISS ជំនាន់ថ្មី) ឬបង្កើត Index ដាច់ដោយឡែកតាម Partition (ឧ. តាម `year` / `tenant_id`) ឬធ្វើ Over-fetching (ទាញ $5k$–$10k$ រួចចម្រាញ់)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np

# --- ដំណោះស្រាយលំហាត់ទី ១៖ គណនា RAM Footprint នៃ Vector Index (FP32 vs SQ8) ---
def estimate_vector_ram_gb(n_vectors: int, dim: int, dtype_bytes: int = 4, hnsw_m: int = 16) -> dict[str, float]:
    gb = 1024 ** 3
    vec_gb = (n_vectors * dim * dtype_bytes) / gb
    graph_gb = (n_vectors * hnsw_m * 2 * 4) / gb
    return {"vectors_gb": vec_gb, "hnsw_graph_gb": graph_gb, "total_gb": vec_gb + graph_gb}

fp32_mem = estimate_vector_ram_gb(10_000_000, dim=1536, dtype_bytes=4, hnsw_m=16)
sq8_mem = estimate_vector_ram_gb(10_000_000, dim=1536, dtype_bytes=1, hnsw_m=16)

print("=== Lab 1: Vector Index RAM Estimation (N=10M, d=1536, HNSW M=16) ===")
print(f"FP32 (4B) -> Vectors: {fp32_mem['vectors_gb']:.2f} GB | Graph: {fp32_mem['hnsw_graph_gb']:.2f} GB | Total: {fp32_mem['total_gb']:.2f} GB")
print(f"SQ8  (1B) -> Vectors: {sq8_mem['vectors_gb']:.2f} GB | Graph: {sq8_mem['hnsw_graph_gb']:.2f} GB | Total: {sq8_mem['total_gb']:.2f} GB")
print(f"Memory Saved by SQ8: {(1 - sq8_mem['total_gb'] / fp32_mem['total_gb']) * 100:.1f}%\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ AI Agent Episodic Memory ជាមួយ Time-Decay Reranking ---
def retrieve_agent_memory(
    query_vec: np.ndarray,
    memories: list[dict],
    alpha_decay: float = 0.05,
    top_k: int = 2,
) -> list[tuple[float, float, dict]]:
    q_norm = query_vec / (np.linalg.norm(query_vec) + 1e-12)
    scored = []
    for mem in memories:
        v = np.asarray(mem["vector"], dtype=np.float64)
        cos_sim = float(np.dot(q_norm, v / (np.linalg.norm(v) + 1e-12)))
        decay = float(np.exp(-alpha_decay * mem["age_days"]))
        final_score = cos_sim * decay
        scored.append((final_score, cos_sim, mem))
    return sorted(scored, key=lambda x: x[0], reverse=True)[:top_k]

agent_memories = [
    {"id": "mem_old",    "text": "User preferred Python 3.9 last year",    "age_days": 60, "vector": [0.99, 0.10, 0.0]},
    {"id": "mem_recent", "text": "User switched to Python 3.12 + uv!",     "age_days": 1,  "vector": [0.95, 0.15, 0.0]},
    {"id": "mem_off",    "text": "User ordered iced coffee this morning",  "age_days": 0,  "vector": [0.05, 0.10, 0.99]},
]
q = np.array([1.0, 0.1, 0.0], dtype=np.float64)

print("=== Lab 2: AI Agent Episodic Memory with Time-Decay Reranking ===")
for final_s, cos_s, m in retrieve_agent_memory(q, agent_memories, alpha_decay=0.05, top_k=2):
    print(f"  {m['id']:10} | Final: {final_s:.4f} (Cos: {cos_s:.4f}, Age: {m['age_days']:2d}d) | '{m['text']}'")
```