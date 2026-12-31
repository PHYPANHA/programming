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

### មេរៀនទី ១៤.៣៖ GraphRAG និង Knowledge Graphs សម្រាប់ Multi-Hop & Global Reasoning (Entity/Relation Extraction, Community Detection, Local/Global Search និង Hybrid Vector+Graph Retrieval)

*(GraphRAG and Knowledge Graphs for Multi-Hop & Global Reasoning: Structured Extraction, Entity Resolution, Leiden Community Detection, Map-Reduce Global Search, and Hybrid Vector+Graph Retrieval)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **NumPy**, **Scikit-Learn**, **Standard Library (`collections`, `re`, `json`)** *(និងគោលការណ៍ Neo4j / Cypher / NetworkX)*

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **វិភាគចំណុចខ្វះខាតស្នូលទាំង ២ នៃ Vector-Only RAG** គឺ **(១) Multi-Hop Relational Reasoning** (ការភ្ជាប់ទំនាក់ទំនងឆ្លងឯកសារ $A \to B \to C$) និង **(២) Global Corpus-Wide Sensemaking** (សំណួរសង្ខេបនិន្នាការរួមលើឯកសាររាប់ពាន់)។
2. **រចនា Knowledge Graph (KG) ពីអត្ថបទគ្មានរចនាសម្ព័ន្ធ** ដោយប្រើប្រាស់គំរូ **Triples $(h, r, t)$**, **LLM Structured Extraction (Pydantic v2)** និង **Entity Resolution / Canonicalization** ដើម្បីការពារបញ្ហា Duplicate Nodes។
3. **ពន្យល់ពីស្ថាបត្យកម្ម Microsoft GraphRAG** រួមមាន **Hierarchical Community Detection (ក្បួន Leiden & Modularity $Q$)**, ការបង្កើត **Community Summaries**, **Local Graph Search ($k$-Hop Subgraph)** និង **Global Search (Map-Reduce)**។
4. **សរសេរកូដ Python អនុវត្តជាក់ស្តែង** ដើម្បីកសាង Knowledge Graph Pipeline ពីសូន្យ, ស្វែងរកផ្លូវភ្ជាប់ Multi-Hop (BFS), អនុវត្ត Global Map-Reduce Summarization និងផ្សំ **Hybrid Vector + Graph Retrieval**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១៤.១ និង ១៤.២ យើងបានកែលម្អ Vector RAG ដោយ **Query Transformations**, **CRAG** និង **Self-RAG**។ ប៉ុន្តែទោះបីជា Vector Search ខ្លាំងប៉ុណ្ណាក៏ដោយ វាដំណើរការដោយផ្អែកលើ **ភាពស្រដៀងគ្នានៃឯកសារឯករាជ្យម្តង ១ Chunk (Top-$k$ Local Similarity)** ដែលបណ្តាលឱ្យបរាជ័យធ្ងន់ធ្ងរលើសំណួរកម្រិតខ្ពស់ចំនួន $2$ ប្រភេទ៖

### ២.១ ចំណុចងងឹតទាំង ២ នៃ Vector-Only RAG (The Two Blind Spots)

1. **បញ្ហា Multi-Hop Relational Reasoning (ការតភ្ជាប់ឆ្លងឯកសារ $A \to B \to C$)៖**
   * *ឯកសារទី ១៖* *"ក្រុមហ៊ុន **AlphaAI** បានទិញយកក្រុមហ៊ុន **NovaChip** ក្នុងឆ្នាំ 2025។"*
   * *ឯកសារទី ២៖* *"ក្រុមហ៊ុន **NovaChip** គឺជាអ្នកផ្គត់ផ្គង់ឈីបផ្តាច់មុខឱ្យគម្រោង **Project-Falcon**។"*
   * *ឯកសារទី ៣៖* *"លោក **Dara** ជាប្រធានវិស្វករដឹកនាំគម្រោង **Project-Falcon**។"*
   * *សំណួរអ្នកប្រើប្រាស់៖* **"តើការទិញយកក្រុមហ៊ុនរបស់ AlphaAI ជះឥទ្ធិពលដល់គម្រោងរបស់លោក Dara យ៉ាងដូចម្តេច?"**
   * **ហេតុអ្វី Vector RAG បរាជ័យ?** ឯកសារទី ១ មានពាក្យ `"AlphaAI"` តែគ្មាន `"Dara"`, ឯកសារទី ៣ មាន `"Dara"` តែគ្មាន `"AlphaAI"`, ឯឯកសារទី ២ (ស្ពានភ្ជាប់ `"NovaChip"` $\leftrightarrow$ `"Project-Falcon"`) **គ្មានទាំងពាក្យ `"AlphaAI"` និងគ្មានទាំង `"Dara"`!** ដូច្នេះ Vector Search ស្ទើរតែមិនអាចទាញបានឯកសារទី ២ មកតភ្ជាប់ស្ពានឡើយ!

2. **បញ្ហា Global Corpus-Wide Sensemaking (សំណួរទិដ្ឋភាពរួមទាំងមូល)៖**
   * *សំណួរអ្នកប្រើប្រាស់៖* **"តើហានិភ័យសំខាន់ៗទាំង ៣ ដែលលេចឡើងញឹកញាប់បំផុតនៅទូទាំងរបាយការណ៍សវនកម្មទាំង $500$ ឯកសារគឺជាអ្វី?"**
   * **ហេតុអ្វី Vector RAG បរាជ័យ?** Vector Search ទាញបានតែ Top-$5$ ឬ Top-$10$ Chunks (តិចជាង $0.1\%$ នៃឯកសារទាំងអស់) ដូច្នេះ LLM មិនអាចមើលឃើញនិន្នាការរួម (Global Themes) នៃសំណុំឯកសារទាំង $500$ បានឡើយ!

ដើម្បីដោះស្រាយបញ្ហាទាំង $2$ នេះ វិស្វកម្ម RAG ទំនើបប្រើប្រាស់ **Knowledge Graphs (KGs)** និង **GraphRAG**។

---

### ២.២ គ្រឹះនៃ Knowledge Graph: Triples, Entity Resolution និង Property Graphs

#### ១. និយមន័យគណិតវិទ្យានៃ Knowledge Graph
**Knowledge Graph** គឺជាក្រាហ្វមានទិសដៅ និងស្លាកសម្គាល់ $G = (V, E, R)$៖
* $V$ (**Nodes / Entities**): វត្ថុ បុគ្គល ក្រុមហ៊ុន គម្រោង គោលការណ៍ ឬព្រឹត្តិការណ៍។
* $R$ (**Relation Types**): ប្រភេទទំនាក់ទំនង (ឧ. `ACQUIRED`, `SUPPLIES`, `LEADS`, `DEPENDS_ON`)។
* $E \subseteq V \times R \times V$ (**Directed Edges / Triples**): កំណត់ត្រាទំនាក់ទំនងទម្រង់ **Triple $(h, r, t)$** = `(Head Entity, Relation, Tail Entity)`។

$$
(\text{AlphaAI}, \; \text{ACQUIRED}, \; \text{NovaChip}) \longrightarrow (\text{NovaChip}, \; \text{SUPPLIES}, \; \text{Project-Falcon}) \longleftarrow (\text{Dara}, \; \text{LEADS}, \; \text{Project-Falcon})
$$

#### ២. Labeled Property Graph & Cypher Query (Neo4j Standard)
ក្នុងមូលដ្ឋានទិន្នន័យក្រាហ្វកម្រិតផលិតកម្ម (ដូចជា **Neo4j**, **Memgraph**, **KuzuDB**) គេប្រើ **Property Graph** ដែលទាំង Node និង Edge អាចផ្ទុក Key-Value Properties (ឧ. `year=2025`, `source_doc="doc_01"`, `confidence=0.95`) និងសរសេរសំណួរតាមភាសា **Cypher**៖

```cypher
// ឧទាហរណ៍ Cypher Query រកផ្លូវភ្ជាប់ Multi-Hop (1 ដល់ 3 ជំហាន) រវាង AlphaAI និង Dara
MATCH p = shortestPath((a:Entity {name: "AlphaAI"})-[*1..3]-(b:Entity {name: "Dara"}))
RETURN p;
```

#### ៣. បញ្ហាដ៏គ្រោះថ្នាក់បំផុតពេលកសាង KG ដោយ LLM៖ Entity Resolution (Canonicalization)
ប្រសិនបើឯកសារទី ១ សរសេរថា `"ACME Corp."`, ឯកសារទី ២ សរសេរថា `"ACME Corporation"` និងឯកសារទី ៣ សរសេរថា `"acme"` ហើយយើងមិនធ្វើ **Entity Resolution (Canonicalization)** ទេ ក្រាហ្វនឹងបង្កើត Nodes ដាច់ដោយឡែកចំនួន $3$ ដែល **ដាច់ស្ពានមិនតភ្ជាប់គ្នា (Graph Fragmentation)**!
* **ដំណោះស្រាយ៖** អនុវត្ត **Normalization + Alias Dictionary + Embedding Similarity Merging** (បើ $\cos(\mathbf{e}_u, \mathbf{e}_v) \ge 0.92$ និងប្រភេទដូចគ្នា ត្រូវបង្រួមចូល Canonical Node តែមួយ) មុនពេលបញ្ចូលក្នុងក្រាហ្វ!

---

### ២.៣ ស្ថាបត្យកម្ម Microsoft GraphRAG (Edge et al., 2024)

**Microsoft GraphRAG** ពង្រីក Knowledge Graph ធម្មតាឱ្យដោះស្រាយបានទាំង **Local Multi-Hop Queries** និង **Global Sensemaking Queries** តាមរយៈដំណាក់កាល $4$៖

```
[OFFLINE GRAPH INDEXING PIPELINE]
  Documents ──► Chunking ──► 1. LLM Entity & Relation Extraction (Pydantic Triples)
                                      │
                                      ▼
                             2. Entity Resolution & Graph Construction G = (V, E)
                                      │
                                      ▼
                             3. Hierarchical Community Detection (Leiden Algorithm)
                                (បែងចែកក្រាហ្វជាសហគមន៍/ចង្កោមទំនាក់ទំនង C_1, C_2, ..., C_M)
                                      │
                                      ▼
                             4. Bottom-Up LLM Community Summaries (សង្ខេបសហគមន៍នីមួយៗទុកជាមុន!)

[ONLINE QUERY PIPELINE — 2 MODES]
  ├── Local Search  (សំណួរជាក់លាក់ / Multi-Hop): Seed Entities -> k-Hop Subgraph + Source Chunks -> Answer
  └── Global Search (សំណួរទិដ្ឋភាពរួម Corpus-Wide):
        Map Step    -> ឱ្យ LLM អាន Community Summary នីមួយៗស្របគ្នា បង្កើត Partial Answer + Importance Score
        Reduce Step -> តម្រៀប Partial Answers តាមពិន្ទុ រួចសំយោគជា Final Global Answer!
```

#### គណិតវិទ្យានៃ Community Detection (Modularity $Q$ & Leiden Algorithm)
ដើម្បីបំបែកក្រាហ្វធំ $G = (V, E)$ ជាសហគមន៍ (Communities) ដែល Nodes ក្នុងសហគមន៍តែមួយមានតំណភ្ជាប់ណែនជាងការតភ្ជាប់ទៅក្រៅសហគមន៍ ក្បួនដោះស្រាយ **Louvain / Leiden** បង្កើនអនុគមន៍ **Modularity ($Q \in [-0.5, 1.0]$)** ឱ្យធំបំផុត៖

$$
Q = \frac{1}{2m} \sum_{i, j \in V} \left[ A_{ij} - \frac{k_i k_j}{2m} \right] \delta(c_i, c_j)
$$

* $A_{ij}$៖ ទម្ងន់នៃ Edge រវាង Node $i$ និង $j$ ($0$ បើគ្មាន Edge)។
* $k_i = \sum_j A_{ij}$៖ ដឺក្រេ (Degree) នៃ Node $i$ និង $m = \frac{1}{2}\sum_{i,j} A_{ij}$ ជាទម្ងន់ Edges សរុប។
* $\delta(c_i, c_j) = 1$ បើ Node $i$ និង $j$ ស្ថិតក្នុងសហគមន៍ដូចគ្នា ($c_i = c_j$) និងស្មើ $0$ បើខុសគ្នា។
* *(ក្បួន **Leiden** កែលម្អលើ Louvain ដោយធានាថាគ្រប់សហគមន៍ទាំងអស់មានការតភ្ជាប់ផ្ទៃក្នុងពេញលេញ — Well-Connected Communities!)*

---

### ២.៤ Hybrid Vector + Graph Retrieval និងតារាងប្រៀបធៀបស្ថាបត្យកម្ម

ក្នុងប្រព័ន្ធផលិតកម្មពិតប្រាកដ យើង **មិនបោះបង់ Vector Search ចោលទេ**! ព្រោះ Knowledge Graph ពូកែលើ **ទំនាក់ទំនងរចនាសម្ព័ន្ធ (Explicit Relations & Multi-Hop Paths)** ប៉ុន្តែអាចបាត់បង់ព័ត៌មានលម្អិតតូចៗក្នុងប្រយោគ (Nuance) ពេលបង្ហាប់ទៅជា Triples។ **Hybrid Vector + GraphRAG** ដំណើរការល្អបំផុតដោយ៖
1. ស្វែងរក **Seed Entities** ពីសំណួរ រួចទាញយក **$k$-Hop Subgraph ($k = 1$ ឬ $2$)** និង **Source Chunks** ដែលភ្ជាប់នឹង Edges ទាំងនោះ។
2. ដំណើរការ **Vector/BM25 Hybrid Search** ស្របគ្នាដើម្បីទាញយក Semantic Chunks។
3. ផ្សំ **Graph Triples Context + Deduplicated Source Chunks** បញ្ជូនទៅ LLM (ដោយកំណត់ **Graph Token Budget** ដើម្បីការពារការផ្ទុះ Context Window លើ Super-Nodes ដែលមាន Degree ខ្ពស់!)។

#### តារាងប្រៀបធៀប៖ Vector RAG ធៀបនឹង Local GraphRAG, Global GraphRAG និង Hybrid

| លក្ខណៈវិនិច្ឆ័យ | Standard Vector / Hybrid RAG | Local GraphRAG ($k$-Hop) | Global GraphRAG (Map-Reduce) | Hybrid Vector + GraphRAG |
| :--- | :--- | :--- | :--- | :--- |
| **សំណួរ Fact ទោល ($1$-Hop)** | **ល្អបំផុត និងលឿនបំផុត** | ល្អ | មិនសមស្រប (យឺត & ថ្លៃ) | **ល្អបំផុត** |
| **សំណួរ Multi-Hop ($A \to B \to C$)** | **ខ្សោយ** (បាត់ស្ពានកណ្តាល) | **ល្អបំផុត** | មធ្យម | **ល្អបំផុត** |
| **សំណួរ Global Sensemaking** | **បរាជ័យ** (មើលតែ Top-$k$) | ខ្សោយ | **ល្អបំផុត!** | **ល្អបំផុត** (ជាមួយ Router) |
| **ចំណាយ Indexing (Offline)** | ទាប (Embeddings ប៉ុណ្ណោះ) | **ខ្ពស់** (LLM Extraction) | **ខ្ពស់បំផុត** (+ Summaries) | ខ្ពស់ |
| **Query Latency (Online)** | ទាប ($< 200\text{ ms}$) | មធ្យម ($300$–$600\text{ ms}$) | ខ្ពស់ ($2$–$8\text{ s}$ Map-Reduce) | មធ្យម (អាស្រ័យ Router) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Structured Entity & Relation Extraction (Pydantic v2) + Entity Canonicalization

```python
import re
from pydantic import BaseModel, Field

class Entity(BaseModel):
    name: str = Field(..., min_length=1)
    entity_type: str = Field(..., min_length=1)  # ORG, PERSON, PROJECT, POLICY, RISK

class RelationTriple(BaseModel):
    head: str = Field(..., min_length=1)
    relation: str = Field(..., min_length=1)
    tail: str = Field(..., min_length=1)
    source_doc: str
    evidence: str

class ExtractionOutput(BaseModel):
    entities: list[Entity]
    triples: list[RelationTriple]

# ១. Entity Canonicalization (ដោះស្រាយបញ្ហា "AlphaAI Inc." vs "alphaai" ដើម្បីកុំឱ្យក្រាហ្វដាច់ស្ពាន!)
ALIAS_MAP: dict[str, str] = {
    "alphaai inc.": "AlphaAI",
    "alphaai corp": "AlphaAI",
    "alphaai": "AlphaAI",
    "novachip ltd": "NovaChip",
    "novachip": "NovaChip",
    "project-falcon": "Project-Falcon",
    "falcon project": "Project-Falcon",
    "mr. dara": "Dara",
    "dara": "Dara",
}

def canonicalize_entity(raw_name: str) -> str:
    cleaned = re.sub(r"\s+", " ", raw_name.strip())
    return ALIAS_MAP.get(cleaned.lower(), cleaned)

# ២. សំណុំឯកសារ 5 ដែលមានព័ត៌មាន Multi-Hop ដាច់ពីគ្នា និងឈ្មោះ Alias ផ្សេងៗគ្នា!
corpus_docs: dict[str, str] = {
    "doc_1": "AlphaAI Inc. acquired NovaChip Ltd in 2025 to expand its custom hardware roadmap.",
    "doc_2": "NovaChip is the sole AI accelerator chip supplier for Project-Falcon.",
    "doc_3": "Mr. Dara leads the engineering team for Falcon Project in Phnom Penh.",
    "doc_4": "Audit Risk: Heavy reliance on a single supplier like NovaChip creates supply chain risk.",
    "doc_5": "CloudTeam migrated PaymentAPI to MultiRegionDB to eliminate single-point-of-failure outages.",
}

# ក្លែងធ្វើ Structured Extraction Output ពី LLM (Pydantic-validated Triples)
raw_extractions = [
    ExtractionOutput(
        entities=[Entity(name="AlphaAI Inc.", entity_type="ORG"), Entity(name="NovaChip Ltd", entity_type="ORG")],
        triples=[RelationTriple(head="AlphaAI Inc.", relation="ACQUIRED", tail="NovaChip Ltd", source_doc="doc_1", evidence=corpus_docs["doc_1"])],
    ),
    ExtractionOutput(
        entities=[Entity(name="NovaChip", entity_type="ORG"), Entity(name="Project-Falcon", entity_type="PROJECT")],
        triples=[RelationTriple(head="NovaChip", relation="SUPPLIES", tail="Project-Falcon", source_doc="doc_2", evidence=corpus_docs["doc_2"])],
    ),
    ExtractionOutput(
        entities=[Entity(name="Mr. Dara", entity_type="PERSON"), Entity(name="Falcon Project", entity_type="PROJECT")],
        triples=[RelationTriple(head="Mr. Dara", relation="LEADS", tail="Falcon Project", source_doc="doc_3", evidence=corpus_docs["doc_3"])],
    ),
    ExtractionOutput(
        entities=[Entity(name="NovaChip", entity_type="ORG"), Entity(name="SupplyChainRisk", entity_type="RISK")],
        triples=[RelationTriple(head="NovaChip", relation="POSES_RISK", tail="SupplyChainRisk", source_doc="doc_4", evidence=corpus_docs["doc_4"])],
    ),
    ExtractionOutput(
        entities=[Entity(name="CloudTeam", entity_type="ORG"), Entity(name="PaymentAPI", entity_type="PROJECT"), Entity(name="MultiRegionDB", entity_type="PROJECT")],
        triples=[
            RelationTriple(head="CloudTeam", relation="MIGRATED", tail="PaymentAPI", source_doc="doc_5", evidence=corpus_docs["doc_5"]),
            RelationTriple(head="PaymentAPI", relation="USES", tail="MultiRegionDB", source_doc="doc_5", evidence=corpus_docs["doc_5"]),
        ],
    ),
]

print("=== ១. Entity Canonicalization Check ===")
for raw in ["AlphaAI Inc.", "NovaChip Ltd", "Falcon Project", "Mr. Dara"]:
    print(f"  '{raw:16}' -> Canonical Node: '{canonicalize_entity(raw)}'")
```

---

### ៣.២ Knowledge Graph Construction, Multi-Hop BFS Path Finding និង $k$-Hop Subgraph Retrieval

```python
from collections import defaultdict, deque

class InMemoryKnowledgeGraph:
    """Knowledge Graph ទម្ងន់ស្រាលគាំទ្រ Canonicalization, BFS Shortest Path, k-Hop Subgraph & Communities។"""

    def __init__(self) -> None:
        self.entities: dict[str, str] = {}  # canonical_name -> entity_type
        self.triples: list[RelationTriple] = []
        # Undirected Adjacency List សម្រាប់ Multi-Hop Traversal (រក្សាទិសដៅដើមក្នុង Triple)
        self.adj: dict[str, list[tuple[str, RelationTriple]]] = defaultdict(list)

    def ingest(self, extractions: list[ExtractionOutput]) -> None:
        seen_triples: set[tuple[str, str, str]] = set()
        for ext in extractions:
            for ent in ext.entities:
                canon = canonicalize_entity(ent.name)
                self.entities[canon] = ent.entity_type
            for tr in ext.triples:
                h_c = canonicalize_entity(tr.head)
                t_c = canonicalize_entity(tr.tail)
                key = (h_c, tr.relation, t_c)
                if key in seen_triples:
                    continue
                seen_triples.add(key)
                canon_tr = RelationTriple(
                    head=h_c, relation=tr.relation, tail=t_c, source_doc=tr.source_doc, evidence=tr.evidence
                )
                self.triples.append(canon_tr)
                self.adj[h_c].append((t_c, canon_tr))
                self.adj[t_c].append((h_c, canon_tr))

    def shortest_connecting_path(self, start: str, goal: str, max_hops: int = 4) -> list[RelationTriple] | None:
        """BFS ស្វែងរកខ្សែសង្វាក់ទំនាក់ទំនងខ្លីបំផុត (Multi-Hop Bridge) រវាង Entity ពីរ។"""
        s, g = canonicalize_entity(start), canonicalize_entity(goal)
        if s not in self.adj or g not in self.adj:
            return None
        queue: deque[tuple[str, list[RelationTriple]]] = deque([(s, [])])
        visited: set[str] = {s}

        while queue:
            curr, path = queue.popleft()
            if curr == g:
                return path
            if len(path) >= max_hops:
                continue
            for neighbor, triple in self.adj[curr]:
                if neighbor not in visited:
                    visited.add(neighbor)
                    queue.append((neighbor, path + [triple]))
        return None

    def get_k_hop_subgraph(self, seed_entities: list[str], k: int = 2, max_edges: int = 12) -> list[RelationTriple]:
        """Local GraphRAG: ទាញយក k-Hop Subgraph ជុំវិញ Seed Entities ដោយមាន Edge Budget!"""
        collected: list[RelationTriple] = []
        seen: set[tuple[str, str, str]] = set()
        queue: deque[tuple[str, int]] = deque()
        visited: set[str] = set()

        for seed in seed_entities:
            c = canonicalize_entity(seed)
            if c in self.adj and c not in visited:
                visited.add(c)
                queue.append((c, 0))

        while queue and len(collected) < max_edges:
            curr, depth = queue.popleft()
            if depth >= k:
                continue
            for neighbor, triple in self.adj[curr]:
                t_key = (triple.head, triple.relation, triple.tail)
                if t_key not in seen:
                    seen.add(t_key)
                    collected.append(triple)
                    if len(collected) >= max_edges:
                        break
                if neighbor not in visited:
                    visited.add(neighbor)
                    queue.append((neighbor, depth + 1))
        return collected

    def detect_communities(self) -> list[list[str]]:
        """រកសហគមន៍ក្រាហ្វ (Connected / Modular Communities) សម្រាប់ Global GraphRAG Map-Reduce។"""
        visited: set[str] = set()
        communities: list[list[str]] = []
        for node in self.entities:
            if node in visited:
                continue
            comp: list[str] = []
            q: deque[str] = deque([node])
            visited.add(node)
            while q:
                curr = q.popleft()
                comp.append(curr)
                for nb, _ in self.adj[curr]:
                    if nb not in visited:
                        visited.add(nb)
                        q.append(nb)
            communities.append(sorted(comp))
        return communities

kg = InMemoryKnowledgeGraph()
kg.ingest(raw_extractions)

print("\n=== ២. Multi-Hop Bridge Discovery (AlphaAI <-> Dara: 3-Hop Reasoning!) ===")
bridge = kg.shortest_connecting_path("AlphaAI", "Dara", max_hops=4)
if bridge:
    for hop_i, tr in enumerate(bridge, start=1):
        print(f"  Hop {hop_i}: ({tr.head}) --[{tr.relation}]--> ({tr.tail})  [Source: {tr.source_doc}]")
```

* **ការសង្កេតដ៏សំខាន់៖** តាមរយៈ Entity Canonicalization (`"Falcon Project"` $\to$ `"Project-Falcon"`, `"NovaChip Ltd"` $\to$ `"NovaChip"`), ក្រាហ្វអាចតភ្ជាប់ស្ពាន $3$-Hop ពី **`AlphaAI`** $\xrightarrow{\text{ACQUIRED}}$ **`NovaChip`** $\xrightarrow{\text{SUPPLIES}}$ **`Project-Falcon`** $\xleftarrow{\text{LEADS}}$ **`Dara`** បានយ៉ាងសុក្រឹត ទោះបីឯកសារកណ្តាល `doc_2` គ្មានពាក្យ `"AlphaAI"` ឬ `"Dara"` សោះក៏ដោយ!

---

### ៣.៣ Global GraphRAG (Map-Reduce Community Summaries) & Hybrid Vector+Graph Retrieval

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# ១. បង្កើត Community Summaries (Offline Indexing Step នៃ Microsoft GraphRAG)
communities = kg.detect_communities()
community_summaries: list[dict[str, object]] = []

for cid, members in enumerate(communities):
    member_set = set(members)
    comm_triples = [t for t in kg.triples if t.head in member_set and t.tail in member_set]
    summary_text = (
        f"Community #{cid} covers entities {members}. "
        + " ".join(f"{t.head} {t.relation.lower()} {t.tail} [{t.source_doc}]." for t in comm_triples)
    )
    community_summaries.append({"community_id": cid, "members": members, "summary": summary_text})

# ២. Global GraphRAG Map-Reduce Search (សម្រាប់សំណួរទិដ្ឋភាពរួម Corpus-Wide)
def global_graphrag_map_reduce(query: str, summaries: list[dict[str, object]]) -> str:
    """Map: វាយតម្លៃ Community Summary នីមួយៗដាច់ដោយឡែក -> Reduce: ផ្សំ Partial Findings!"""
    q_words = {w for w in re.findall(r"[\w-]+", query.lower()) if len(w) > 2}
    mapped_partials: list[tuple[float, str]] = []

    for comm in summaries:
        s_text = str(comm["summary"])
        s_words = set(re.findall(r"[\w-]+", s_text.lower()))
        # ក្លែងធ្វើ LLM Importance Score (0..10) ក្នុង Map Step
        overlap = len(q_words & s_words)
        importance = min(10.0, 2.0 + 3.0 * overlap)
        mapped_partials.append((importance, f"(Importance {importance:.1f}/10) {s_text}"))

    # Reduce Step: តម្រៀបតាម Importance ខ្ពស់ទៅទាប រួចសំយោគ
    mapped_partials.sort(key=lambda x: x[0], reverse=True)
    return "GLOBAL SYNTHESIS:\n  " + "\n  ".join(p for _, p in mapped_partials)

# ៣. Hybrid Vector + Local GraphRAG Retrieval (ប្រៀបធៀប Vector-Only vs Hybrid on Multi-Hop Query!)
doc_ids = list(corpus_docs.keys())
doc_texts = list(corpus_docs.values())
vec = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
doc_mat = vec.fit_transform(doc_texts).toarray()

def hybrid_vector_graph_retrieve(query: str, vector_top_k: int = 2) -> dict[str, object]:
    # (ក) Vector/Lexical Retrieval Top-k
    q_v = vec.transform([query]).toarray()[0]
    vec_idx = np.argsort(doc_mat @ q_v)[::-1][:vector_top_k]
    vec_docs = [doc_ids[i] for i in vec_idx]

    # (ខ) Graph Entity Linking + 2-Hop Subgraph / Connecting Path
    matched_entities = [ent for ent in kg.entities if ent.lower() in query.lower()]
    graph_triples = kg.get_k_hop_subgraph(matched_entities, k=2, max_edges=8)
    graph_docs = sorted({t.source_doc for t in graph_triples})

    # (គ) Union of Vector Docs + Graph-Discovered Bridge Docs!
    combined_docs = list(dict.fromkeys(vec_docs + graph_docs))
    return {
        "vector_only_docs": vec_docs,
        "graph_bridge_docs": graph_docs,
        "hybrid_combined_docs": combined_docs,
        "graph_triples_count": len(graph_triples),
    }

q_multihop = "How does AlphaAI acquisition affect Dara?"
res_hybrid = hybrid_vector_graph_retrieve(q_multihop, vector_top_k=2)

print("=== ៣. Vector-Only vs. Hybrid Vector+GraphRAG on Multi-Hop Query ===")
print(f"Query                : '{q_multihop}'")
print(f"Vector-Only Top-2    : {res_hybrid['vector_only_docs']}  (បាត់ doc_2 ដែលជាស្ពានភ្ជាប់!)")
print(f"Graph 2-Hop Bridge   : {res_hybrid['graph_bridge_docs']}  (រកឃើញ doc_2 និង doc_4!)")
print(f"Hybrid Combined Docs : {res_hybrid['hybrid_combined_docs']}")

print("\n=== ៤. Global GraphRAG Map-Reduce Search (Corpus-Wide Themes) ===")
print(global_graphrag_map_reduce("What are the main architecture and supply chain risks across all projects?", community_summaries))
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Vector-Only RAG** បរាជ័យលើសំណួរ **Multi-Hop Relational ($A \to B \to C$)** (បាត់ឯកសារស្ពានកណ្តាល) និងសំណួរ **Global Sensemaking** (មើលតែ Top-$k$ Chunks)។
* **Knowledge Graph Construction** បំប្លែងអត្ថបទជា **Triples $(h, r, t)$** ដោយ Pydantic Structured Outputs និង **ត្រូវតែធ្វើ Entity Canonicalization** ដើម្បីការពារ Duplicate Nodes និង Graph Fragmentation។
* **Microsoft GraphRAG** ប្រើ **Leiden Community Detection** (បង្កើន Modularity $Q$) និងបង្កើត **Community Summaries** ទុកមុន ដើម្បីគាំទ្រទាំង **Local Search ($k$-Hop Subgraph)** និង **Global Search (Map-Reduce)**។
* **Hybrid Vector + GraphRAG** គឺជាស្ថាបត្យកម្មដ៏រឹងមាំបំផុត ដោយផ្សំភាពលម្អិតនៃ Semantic Chunks ជាមួយខ្សែសង្វាក់ទំនាក់ទំនងពី Knowledge Graph (ដោយដាក់ Edge/Token Budget ដើម្បីការពារ Super-Node Explosion)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីមូលហេតុដែល **Vector-Only RAG** បរាជ័យលើសំណួរ **Multi-Hop** ($A \to B \to C$) និងសំណួរ **Global Corpus-Wide** (*"តើប្រធានបទធំៗទាំង ៥ ក្នុងឯកសារទាំង ១,០០០ គឺជាអ្វី?"*)។
2. តើ **Entity Resolution / Canonicalization** គឺជាអ្វី? ហេតុអ្វីបានជាការមិនធ្វើ Entity Resolution ពេលបង្កើត Knowledge Graph ពី LLM បណ្តាលឱ្យ Multi-Hop Traversal បរាជ័យ?
3. ប្រៀបធៀប **Local GraphRAG Search** និង **Global GraphRAG Search (Map-Reduce)** ទាំងប្រភេទសំណួរដែលសមស្រប ដំណើរការគណនា និង Latency/Token Cost។
4. ហេតុអ្វីបានជាប្រព័ន្ធ Production និយមប្រើ **Hybrid Vector + GraphRAG** ជំនួសឱ្យការប្រើ **Pure Knowledge Graph (គ្មាន Source Text Chunks)** តែមួយមុខ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Super-Node Context Window Explosion ក្នុង $2$-Hop Subgraph!):** ក្រុមហ៊ុនមួយកសាង Knowledge Graph ហើយមាន Hub / Super-Node មួយឈ្មោះ `"Cambodia"` ដែលភ្ជាប់ជាមួយ Edges ចំនួន $15,000$! នៅពេលអ្នកប្រើសួរសំណួរដែលមានពាក្យ `"Cambodia"`, កូដ `get_k_hop_subgraph(["Cambodia"], k=2)` ដោយ **គ្មាន `max_edges` និងគ្មាន Edge Reranking** បានទាញយក $40,000$ Triples ($\approx 600,000$ Tokens) ធ្វើឱ្យ LLM API គាំងភ្លាមៗដោយ `ContextLengthExceededError`!

* **សំណួរ៖** តើត្រូវកែស្ថាបត្យកម្ម `get_k_hop_subgraph` ដោយបន្ថែមយន្តការវិស្វកម្មអ្វីខ្លះ (យ៉ាងតិច $3$ យ៉ាង) ដើម្បីការពារបញ្ហា Super-Node Explosion?

**ករណីទី ២ (ចំណាយ Offline Indexing ខ្ពស់ហួសហេតុលើ Microsoft GraphRAG!):** ក្រុមហ៊ុន Startup មួយមានឯកសារ $50,000$ Chunks ហើយពួកគេប្រើ Frontier Reasoning Model (`$5 / $15` per 1M tokens) ដើម្បីរត់ Entity/Relation Extraction + Community Summarization លើគ្រប់ Chunks ទាំងអស់ ធ្វើឱ្យចំណាយ Offline Indexing ហក់ឡើងដល់ $\$3,500$ គ្រាន់តែសម្រាប់ដាក់ទិន្នន័យលើកទី ១!

* **សំណួរ៖** តើមានយុទ្ធសាស្ត្រវិស្វកម្មអ្វីខ្លះដើម្បីកាត់បន្ថយចំណាយ GraphRAG Indexing ចុះ $80\%$–$95\%$?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ពង្រីក `InMemoryKnowledgeGraph` ដោយបន្ថែម Degree-Aware / Query-Ranked Subgraph Pruning):**
   * បន្ថែម Method `get_relevant_k_hop_triples(query: str, seed_entities: list[str], k: int = 2, max_edges: int = 4)` ទៅក្នុង `InMemoryKnowledgeGraph` (ផ្នែក ៣.២) ដែល៖
     1. ទាញយក Candidate Triples ក្នុង $k$-Hop។
     2. ដាក់ពិន្ទុភាពពាក់ព័ន្ធ (Token Overlap ឬ Cosine Similarity) រវាង `query` និង Triple នីមួយៗ (ព្រមទាំងបន្ថែមទម្ងន់អាទិភាពដល់ Triples ជិត $1$-Hop) រួចរក្សាទុកតែ **Top `max_edges`** ដើម្បីការពារ Super-Node Context Overflow!
   * សាកល្បងលើសំណួរ `"What supply chain risk affects NovaChip and Project-Falcon?"` ជាមួយ `max_edges = 2`។
2. **លំហាត់ទី ២ (សរសេរ Dynamic GraphRAG Query Router: Local vs. Global vs. Direct Vector):**
   * សរសេរអនុគមន៍ `route_graphrag_mode(query: str, kg: InMemoryKnowledgeGraph) -> str` ដែលសម្រេចចិត្តដោយស្វ័យប្រវត្តិ៖
     * ត្រឡប់ `"global_map_reduce"` បើសំណួរមានពាក្យសួរទិដ្ឋភាពរួម (ឧ. `"overall"`, `"main themes"`, `"across all"`, `"summarize all"`)។
     * ត្រឡប់ `"local_hybrid_graph"` បើសំណួរមាន Entities ដែលស្គាល់ក្នុង `kg.entities` (ជាពិសេស $\ge 2$ Entities ឬសំណួរអំពីទំនាក់ទំនង `"affect"`, `"connect"`, `"depends"`)។
     * ត្រឡប់ `"vector_rag"` សម្រាប់សំណួរទូទៅផ្សេងទៀត។
   * សាកល្បងលើសំណួរ $3$ ប្រភេទផ្សេងគ្នា និងផ្ទៀងផ្ទាត់ផ្លូវដែល Router ជ្រើសរើស!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. **Multi-Hop:** ឯកសារស្ពានកណ្តាល ($B$) ជារឿយៗគ្មានពាក្យ ឬភាពជិតគ្នាខាង Vector ជាមួយសំណួរដែលសួរតែពី $A$ និង $C$ ទេ ដូច្នេះ Top-$k$ Vector Search ទាញមិនបាន $B$។ **Global Sensemaking:** Top-$k$ Vector Search មើលឃើញតែកំណាត់ឯកសារប៉ុន្មានសន្លឹក មិនអាចសំយោគគំនិតរួមនៃឯកសារទាំង $1,000$ បានទេ។
2. **Entity Resolution (Canonicalization)** គឺជាការបង្រួមឈ្មោះហៅផ្សេងៗគ្នានៃវត្ថុតែមួយ (ឧ. `"AlphaAI Inc."` និង `"AlphaAI"`) ឱ្យទៅជា Node តែមួយ។ បើមិនធ្វើទេ ក្រាហ្វនឹងមាន Nodes ដាច់ពីគ្នា ធ្វើឱ្យ BFS/Shortest Path មិនអាចដើរឆ្លងកាត់ពីឯកសារទី ១ ទៅឯកសារទី ២ បានឡើយ។
3. **Local GraphRAG** សមស្របសម្រាប់សំណួរជាក់លាក់ និង Multi-Hop ដោយទាញ $k$-Hop Subgraph ជុំវិញ Seed Entities (Latency មធ្យម, Cost ទាប–មធ្យម)។ **Global GraphRAG (Map-Reduce)** សមស្របសម្រាប់សំណួរទិដ្ឋភាពរួម Corpus-Wide ដោយរត់ Map លើគ្រប់ Community Summaries ស្របគ្នា រួច Reduce សំយោគចម្លើយ (Latency ខ្ពស់ និង Token Cost ខ្ពស់ជាងច្រើន)។
4. ការបង្ហាប់អត្ថបទទៅជា Triples $(h, r, t)$ អាចបាត់បង់ព័ត៌មានលម្អិត លក្ខខណ្ឌលើកលែង ឬតួលេខស្មុគស្មាញ។ **Hybrid Vector + GraphRAG** រក្សាបានទាំង **រចនាសម្ព័ន្ធស្ពាន Multi-Hop ពី Graph** និង **អត្ថបទលម្អិតដើមពី Vector Chunks**!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Super-Node Explosion):** វិធានការការពារ $3$ យ៉ាង៖ (១) កំណត់ **`max_edges` / Token Budget** ដាច់ខាតក្នុង Subgraph Traversal, (២) **Semantic Edge Reranking** (ដាក់ពិន្ទុភាពពាក់ព័ន្ធនៃ Edge/Triple ធៀបនឹងសំណួរ ហើយទាញតែ Top-$m$ Edges មិនមែនទាញទាំង $15,000$ ទេ!) និង (៣) **Degree Penalty / Personalized PageRank (PPR)** (បន្ថយទម្ងន់នៃ Hub Nodes ទូទៅដូច `"Cambodia"` ឬ `"Company"` ពេលដើរលើក្រាហ្វ)។
2. **ករណីទី ២ (GraphRAG Indexing Cost):** (១) ប្រើ **Small/Fast Model** (ឬ Local Open-Weight 8B Model / Traditional NER + RE) សម្រាប់ Extraction ជំនួស Frontier Reasoning Model (ថោកជាង $15\times$–$30\times$!), (២) ប្រើ **Incremental Graph Updating** (ដំណើរការតែឯកសារថ្មីៗ មិន Rebuild ទាំង $50,000$ Chunks ឡើងវិញទេ) និង (៣) ប្រើ GraphRAG តែលើ **សំណុំឯកសារដែលពិតជាត្រូវការ Multi-Hop/Global Reasoning** (ដូចជារបាយការណ៍ហិរញ្ញវត្ថុ/ច្បាប់) មិនមែនលើ Logs ទូទៅទេ!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
# --- ដំណោះស្រាយលំហាត់ទី ១៖ Query-Ranked Subgraph Pruning (ការពារ Super-Node Explosion) ---
def get_relevant_k_hop_triples(
    graph: InMemoryKnowledgeGraph,
    query: str,
    seed_entities: list[str],
    k: int = 2,
    max_edges: int = 2,
) -> list[tuple[float, RelationTriple]]:
    candidates = graph.get_k_hop_subgraph(seed_entities, k=k, max_edges=50)
    q_toks = {w for w in re.findall(r"[\w-]+", query.lower()) if len(w) > 2}

    scored: list[tuple[float, RelationTriple]] = []
    for tr in candidates:
        tr_text = f"{tr.head} {tr.relation} {tr.tail} {tr.evidence}".lower()
        tr_toks = set(re.findall(r"[\w-]+", tr_text))
        rel_score = len(q_toks & tr_toks) / max(1, len(q_toks))
        scored.append((rel_score, tr))

    scored.sort(key=lambda x: x[0], reverse=True)
    return scored[:max_edges]

q_pruned = "What supply chain risk affects NovaChip and Project-Falcon?"
top_triples = get_relevant_k_hop_triples(kg, q_pruned, seed_entities=["NovaChip", "Project-Falcon"], k=2, max_edges=2)
print("=== Lab 1: Query-Ranked Subgraph Pruning (max_edges=2) ===")
for sc, tr in top_triples:
    print(f"  Score={sc:.2f} | ({tr.head}) --[{tr.relation}]--> ({tr.tail}) [{tr.source_doc}]")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Dynamic GraphRAG Mode Router ---
def route_graphrag_mode(query: str, graph: InMemoryKnowledgeGraph) -> str:
    q_low = query.lower()
    if any(kw in q_low for kw in ("overall", "main themes", "across all", "summarize all", "main risks")):
        return "global_map_reduce"

    matched_ents = [e for e in graph.entities if e.lower() in q_low]
    if len(matched_ents) >= 2 or (len(matched_ents) == 1 and any(r in q_low for r in ("affect", "connect", "depends", "risk", "supplier"))):
        return "local_hybrid_graph"
    return "vector_rag"

print("\n=== Lab 2: Dynamic GraphRAG Query Router ===")
for q_test in [
    "Summarize all main risks across all company projects",
    "How does AlphaAI acquisition affect Dara?",
    "How do I reset my office Wi-Fi password?",
]:
    print(f"  Query: '{q_test:52}' -> Mode: {route_graphrag_mode(q_test, kg)}")
```