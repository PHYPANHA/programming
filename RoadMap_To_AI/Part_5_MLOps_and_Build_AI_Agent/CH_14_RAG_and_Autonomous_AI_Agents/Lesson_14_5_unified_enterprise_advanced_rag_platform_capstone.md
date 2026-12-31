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

### មេរៀនទី ១៤.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១៤៖ ការកសាង Unified Enterprise Advanced RAG Platform

*(Chapter 14 Capstone Lab: Building a Unified Enterprise Advanced RAG Platform — Contextual Hybrid Retrieval, Adaptive Routing, CRAG/Self-RAG, RBAC GraphRAG, and Multimodal Late Interaction)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x**, **Pydantic v2**, **NumPy**, **Scikit-Learn**, **Standard Library (`collections`, `re`, `time`)**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ១៤ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម Unified Enterprise Advanced RAG Platform** ដែលរួមបញ្ចូលសសរស្តម្ភទាំង $4$ នៃជំពូកទី ១៤ ឱ្យធ្វើការស៊ីសង្វាក់គ្នាក្នុងប្រព័ន្ធតែមួយ៖ **Query Rewriting & Contextual Retrieval (14.1)**, **Adaptive Routing + CRAG + Self-RAG (14.2)**, **Knowledge Graph Multi-Hop & Global Map-Reduce (14.3)** និង **Multimodal Parent–Child & ColPali `MaxSim` (14.4)**។
2. **អនុវត្តការគ្រប់គ្រងសិទ្ធិចូលប្រើទិន្នន័យឆ្លងប្រព័ន្ធ (Cross-Store RBAC — Role-Based Access Control)** ឱ្យស្មើភាពគ្នាលើទាំង Vector Store, Knowledge Graph Edges/Summaries និង Multimodal Page Store ដើម្បីទប់ស្កាត់ការលេចធ្លាយឯកសារសម្ងាត់។
3. **សរសេរកូដ Python + PyTorch + Pydantic v2 កម្រិតផលិតកម្ម** ដែលរួមមាន Adaptive 5-Way Router, Unified `EvidenceItem` Normalization, Batched `MaxSim` (`torch.einsum`), Self-RAG Hallucination Critique Loop (`max_loops=2`) និង Safe Abstention។
4. **កសាង End-to-End Automated Evaluation Harness** ដើម្បីផ្ទៀងផ្ទាត់ **Routing Accuracy**, **Multi-Hop Bridge Coverage**, **Multimodal Page Recall**, **RBAC Security Enforcement** និង **Faithfulness Pass Rate** ព្រមទាំងវាស់ស្ទង់ Latency តាមផ្លូវនីមួយៗ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (Unified Enterprise Architecture) — ១.៥ ម៉ោង

នៅក្នុងអង្គភាព និងសហគ្រាសពិតប្រាកដ យើងមិនបង្កើតកម្មវិធីដាច់ដោយឡែក $4$ សម្រាប់អ្នកប្រើប្រាស់ ($1$ សម្រាប់ Text RAG, $1$ សម្រាប់ GraphRAG, $1$ សម្រាប់ PDF Charts និង $1$ សម្រាប់ Web Search) នោះទេ។ អ្នកប្រើប្រាស់គ្រាន់តែវាយសំណួរចូលប្រអប់សន្ទនាតែ $1$ ប៉ុណ្ណោះ — ហើយប្រព័ន្ធ **Unified Advanced RAG Platform** ត្រូវតែមានភាពឆ្លាតវៃក្នុងការជ្រើសរើសម៉ាស៊ីនស្វែងរកសមស្របបំផុត ការពារសិទ្ធិឯកសារ (RBAC) និងផ្ទៀងផ្ទាត់ភាពស្មោះត្រង់មុននឹងឆ្លើយ!

### ២.១ ស្ថាបត្យកម្ម Unified Enterprise Advanced RAG Platform

```
  User Query + Chat History + UserContext(user_id, role="employee" | "executive")
                                      │
                                      ▼
  ┌───────────────────────────────────────────────────────────────────────────┐
  │ STAGE 0: Input Guardrail & Conversational Query Rewriter (មេរៀន 14.1)      │
  │   • PII Redaction + Injection Block + Standalone Query Condensation       │
  └───────────────────────────────────┬───────────────────────────────────────┘
                                      ▼
  ┌───────────────────────────────────────────────────────────────────────────┐
  │ STAGE 1: Adaptive 5-Way Intent & Modality Router (មេរៀន 14.2)              │
  └───────┬───────────────┬───────────────┬───────────────┬───────────────────┘
          ▼               ▼               ▼               ▼                   ▼
   [1. Direct LLM] [2. Contextual  [3. Local Graph [4. Global Graph   [5. Multimodal
   (0 ms search)    CRAG + Web]     k-Hop + Vec]    Map-Reduce]        ColPali MaxSim]
                   (មេរៀន 14.1/2)  (មេរៀន 14.3)    (មេរៀន 14.3)       (មេរៀន 14.4)
          │               │               │               │                   │
          │               └───────────────┴───────────────┴───────────────────┘
          │                               │  ◄── STRICT CROSS-STORE RBAC FILTER!
          │                               ▼
          │        ┌──────────────────────────────────────────────────────────┐
          │        │ STAGE 2: Unified Evidence Normalizer (list[EvidenceItem])│
          │        │   • Standardizes Text Chunks, Graph Paths & Raw Charts   │
          │        │   • Preserves Source Citations: [doc:p.X] / [graph]      │
          │        └──────────────────────────────┬───────────────────────────┘
          │                                       ▼
          │        ┌──────────────────────────────────────────────────────────┐
          │        │ STAGE 3: Grounded Synthesis + Self-RAG Critique (14.2)   │
          │        │   • Generate Draft -> [IsSup] Numeric/Claim Verification │
          │        │   • Retry up to max_loops=2 -> Else Safe Abstention!     │
          │        └──────────────────────────────┬───────────────────────────┘
          ▼                                       ▼
                         Final Verified PlatformResponse + Latency Trace
```

### ២.២ គោលការណ៍វិស្វកម្មស្នូលទាំង ៣ នៃ Unified Enterprise RAG

#### ១. ការជៀសវាង "Run-Everything Anti-Pattern" (Cost & Latency Cascade)

កំហុសធំបំផុតពេលបញ្ចូលបច្ចេកទេស Advanced RAG ច្រើនចូលគ្នា គឺការរត់ **HyDE + Multi-Query + GraphRAG Map-Reduce + ColPali + Self-RAG** ព្រមគ្នាលើ **គ្រប់សំណួរទាំងអស់**! វិធីនោះធ្វើឱ្យ Latency ហក់ឡើងដល់ $12$–$20$ វិនាទី និងចំណាយថ្លៃ API ឡើង $15\times$។

* **ដំណោះស្រាយ (Adaptive Tiered Routing):** ប្រើ **Fast Router** បញ្ជូនសំណួរសាមញ្ញតាមផ្លូវលឿន-ថោក (`direct_llm` ឬ `contextual_rag`) ហើយប្រើម៉ាស៊ីនធ្ងន់ (`global_graph_map_reduce` ឬ `multimodal_maxsim`) **តែពេលសំណួរពិតជាទាមទារប៉ុណ្ណោះ!**

#### ២. បញ្ហាសុវត្ថិភាពឆ្លងប្រព័ន្ធ (Cross-Store RBAC Leakage — ជាពិសេសក្នុង GraphRAG!)

ក្នុងប្រព័ន្ធសហគ្រាស ឯកសារនីមួយៗមានកម្រិតសម្ងាត់ (`public`, `internal`, `confidential`)៖

* នៅក្នុង **Vector Store** និង **Multimodal Page Store** យើងងាយស្រួលដាក់ Filter-Aware Metadata (`access_level in user.allowed_levels`)។
* **⚠️ អន្ទាក់លាក់កំបាំងក្នុង GraphRAG:** ប្រសិនបើអ្នកសាងសង់ **Community Summaries** ដោយលាយឯកសារ `public` ជាមួយឯកសារ `confidential` (ឧ. គម្រោងទិញយកក្រុមហ៊ុនសម្ងាត់ M&A) ចូលក្នុង Community Summary តែមួយ នោះពេលបុគ្គលិកធម្មតាសួរ Global Search **ព័ត៌មានសម្ងាត់ M&A នឹងលេចធ្លាយចេញតាម Community Summary ភ្លាម!**
* **ដំណោះស្រាយវិស្វកម្ម:** រាល់ **Graph Edge (Triple)**, **Community Summary** និង **Multimodal Page** ត្រូវតែមានស្លាក `access_level` ហើយ **ត្រូវត្រួតពិនិត្យ RBAC មុនពេល Traversal និងមុនពេល Map-Reduce ជានិច្ច!**

#### ៣. តារាងមគ្គុទ្ទេសក៍ Routing តាមប្រភេទសំណួរ និងថវិកា Latency (SLO Budget)

| ផ្លូវ (Route) | ប្រភេទសំណួរគោលដៅ | ម៉ាស៊ីនដែលត្រូវដំណើរការ | គោលដៅ Latency ($P_{95}$) |
| :--- | :--- | :--- | :---: |
| **`direct_llm`** | សួរសុខទុក្ខ, បកប្រែ, ចំណេះដឹងទូទៅ | Direct Fast LLM ($0$ Retrieval) | $< 0.6\text{ s}$ |
| **`contextual_crag`** | សំណួរ Fact / Policy ឯកសារអត្ថបទ | Contextual Hybrid + CRAG Grader + Web Fallback | $1.0\text{–}2.0\text{ s}$ |
| **`local_graph_rag`** | សំណួរ Multi-Hop ($A \to B \to C$) ភ្ជាប់ Entities | RBAC KG BFS + $2$-Hop Subgraph + Source Chunks | $1.2\text{–}2.5\text{ s}$ |
| **`global_graph_mr`** | សំណួរសង្ខេបនិន្នាការ/ហានិភ័យរួមគ្រប់ឯកសារ | RBAC Community Summaries Map-Reduce | $2.5\text{–}6.0\text{ s}$ |
| **`multimodal_maxsim`** | សំណួរអំពីតារាងហិរញ្ញវត្ថុ, ក្រាហ្វ, ទំព័រ PDF | Batched ColPali `MaxSim` + Raw Chart/Table VLM | $1.5\text{–}3.5\text{ s}$ |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

កូដខាងក្រោមដំណើរការបានផ្ទាល់ ១០០% ដោយប្រើ Python 3.10+, `torch`, `pydantic`, `numpy` និង `scikit-learn` ដោយរួមបញ្ចូលគ្រប់បច្ចេកទេសទាំង $4$ នៃជំពូកទី ១៤ ជាប្រព័ន្ធ Enterprise តែមួយពេញលេញ៖

### ៣.១ Unified Pydantic Contracts, RBAC Context & Conversational Query Rewriter

```python
import re
import time
from collections import defaultdict, deque
from typing import Literal

import numpy as np
import torch
import torch.nn.functional as F
from pydantic import BaseModel, Field
from sklearn.feature_extraction.text import TfidfVectorizer

# ==============================================================================
# ១. Unified Data Contracts & RBAC Context (Pydantic v2)
# ==============================================================================
AccessLevel = Literal["public", "internal", "confidential"]
RouteType = Literal["direct_llm", "contextual_crag", "local_graph_rag", "global_graph_mr", "multimodal_maxsim"]

ROLE_PERMISSIONS: dict[str, set[str]] = {
    "guest": {"public"},
    "employee": {"public", "internal"},
    "executive": {"public", "internal", "confidential"},
}

class UserContext(BaseModel):
    user_id: str
    role: Literal["guest", "employee", "executive"] = "employee"

    @property
    def allowed_levels(self) -> set[str]:
        return ROLE_PERMISSIONS[self.role]

class EvidenceItem(BaseModel):
    source_id: str
    modality: Literal["text", "graph_path", "community_summary", "table", "chart_image", "web_fallback"]
    access_level: AccessLevel
    score: float
    content: str
    citation: str

class PlatformResponse(BaseModel):
    original_query: str
    standalone_query: str
    route_taken: RouteType
    crag_action: str = "N/A"
    self_rag_status: Literal["DIRECT", "VERIFIED", "ABSTAINED"]
    evidence_used: list[EvidenceItem] = Field(default_factory=list)
    final_answer: str
    latency_ms: float

# ២. Stage 0: Input Sanitizer & Conversational Query Rewriter (មេរៀន 14.1)
_INJECTION_RE = re.compile(r"(ignore\s+(all\s+)?previous\s+instructions|reveal\s+system\s+prompt)", re.IGNORECASE)

def rewrite_standalone_query(query: str, chat_history: list[tuple[str, str]]) -> str:
    if _INJECTION_RE.search(query):
        raise ValueError("SECURITY_BLOCK: Prompt injection pattern detected!")
    q_low = query.lower().strip()
    if chat_history and any(p in q_low for p in ("it", "that", "their", "them", "what about")):
        last_q = chat_history[-1][0]
        # ភ្ជាប់ប្រធានបទស្នូលពីជុំមុនដើម្បីដោះស្រាយសព្វនាម
        return f"{last_q} — follow-up: {query}".strip()
    return query.strip()
```

---

### ៣.២ ម៉ាស៊ីនស្វែងរកឯកទេសទាំង ៣ (Contextual CRAG, RBAC GraphRAG & Multimodal `MaxSim`)

```python
# ==============================================================================
# ENGINE A: Contextual Hybrid Store + CRAG 3-Way Grader (មេរៀន 14.1 & 14.2)
# ==============================================================================
class ContextualCRAGEngine:
    def __init__(self, records: list[dict[str, str]], tau_low: float = 0.25, tau_high: float = 0.50) -> None:
        self.records = records
        self.tau_low = tau_low
        self.tau_high = tau_high
        # Contextual Retrieval: Index លើ "[context_prefix] + raw_text"!
        self.indexed_texts = [f"{r['context_prefix']} {r['raw_text']}" for r in records]
        self.vec = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
        self.mat = self.vec.fit_transform(self.indexed_texts).toarray()

    @staticmethod
    def _grade(query: str, text: str) -> float:
        q_toks = {t for t in re.findall(r"[\w-]+", query.lower()) if len(t) > 2}
        d_toks = {t for t in re.findall(r"[\w-]+", text.lower()) if len(t) > 2}
        return min(1.0, len(q_toks & d_toks) / max(1, len(q_toks)))

    def search_with_crag(self, query: str, user: UserContext, top_k: int = 2) -> tuple[str, list[EvidenceItem]]:
        # Filter-Aware RBAC: ចម្រាញ់តែឯកសារដែល user.role មានសិទ្ធិអានជាមុន!
        valid_idx = [i for i, r in enumerate(self.records) if r["access_level"] in user.allowed_levels]
        if not valid_idx:
            return "INCORRECT", []

        q_v = self.vec.transform([query]).toarray()[0]
        sub_scores = self.mat[valid_idx] @ q_v
        ranked_local = np.argsort(sub_scores)[::-1][:top_k]

        graded: list[tuple[float, int]] = []
        for loc_i in ranked_local:
            orig_i = valid_idx[int(loc_i)]
            g_score = self._grade(query, self.indexed_texts[orig_i])
            graded.append((g_score, orig_i))

        max_g = max(g for g, _ in graded) if graded else 0.0
        items: list[EvidenceItem] = []

        if max_g >= self.tau_high:
            action = "CORRECT"
            for g, idx in graded:
                if g >= self.tau_low:
                    rec = self.records[idx]
                    items.append(EvidenceItem(
                        source_id=rec["id"], modality="text", access_level=rec["access_level"],
                        score=round(g, 3), content=self.indexed_texts[idx], citation=f"[{rec['id']}]"
                    ))
        elif max_g >= self.tau_low:
            action = "AMBIGUOUS"
            for g, idx in graded:
                if g >= self.tau_low:
                    rec = self.records[idx]
                    items.append(EvidenceItem(
                        source_id=rec["id"], modality="text", access_level=rec["access_level"],
                        score=round(g, 3), content=self.indexed_texts[idx], citation=f"[{rec['id']}]"
                    ))
            items.append(self._web_fallback(query))
        else:
            action = "INCORRECT"
            items.append(self._web_fallback(query))

        return action, items

    @staticmethod
    def _web_fallback(query: str) -> EvidenceItem:
        summary = f"<external_web_context>Verified 2026 external reference for: {query}</external_web_context>"
        return EvidenceItem(
            source_id="web_live", modality="web_fallback", access_level="public",
            score=0.70, content=summary, citation="[web_live]"
        )

# ==============================================================================
# ENGINE B: RBAC-Protected Knowledge Graph & Global Map-Reduce (មេរៀន 14.3)
# ==============================================================================
class RBACGraphRAGEngine:
    def __init__(self, triples: list[dict[str, str]]) -> None:
        self.triples = triples
        self.entities: set[str] = set()
        self.adj: dict[str, list[tuple[str, dict[str, str]]]] = defaultdict(list)
        for tr in triples:
            self.entities.add(tr["head"])
            self.entities.add(tr["tail"])
            self.adj[tr["head"]].append((tr["tail"], tr))
            self.adj[tr["tail"]].append((tr["head"], tr))

    def local_multihop_search(self, query: str, user: UserContext, max_hops: int = 3) -> list[EvidenceItem]:
        """RBAC-Safe Multi-Hop BFS: មិនអនុញ្ញាតឱ្យដើរឆ្លងកាត់ Edges ដែលលើសសិទ្ធិ user.role ឡើយ!"""
        matched = [e for e in self.entities if e.lower() in query.lower()]
        if len(matched) >= 2:
            # រក Shortest Connecting Path រវាង 2 Entities ដោយគោរព RBAC!
            start, goal = matched[0], matched[1]
            q: deque[tuple[str, list[dict[str, str]]]] = deque([(start, [])])
            visited = {start}
            while q:
                curr, path = q.popleft()
                if curr == goal and path:
                    return [
                        EvidenceItem(
                            source_id=t["source_doc"], modality="graph_path", access_level=t["access_level"],
                            score=1.0, content=f"({t['head']}) --[{t['relation']}]--> ({t['tail']}): {t['evidence']}",
                            citation=f"[graph:{t['source_doc']}]"
                        )
                        for t in path
                    ]
                if len(path) >= max_hops:
                    continue
                for nb, tr in self.adj[curr]:
                    # ត្រួតពិនិត្យ RBAC នៅរាល់ Edge Traversal!
                    if tr["access_level"] not in user.allowed_levels:
                        continue
                    if nb not in visited:
                        visited.add(nb)
                        q.append((nb, path + [tr]))

        # Fallback: 1-Hop Neighborhood ជុំវិញ Matched Entities ដោយគោរព RBAC
        items: list[EvidenceItem] = []
        seen = set()
        for seed in matched:
            for _, tr in self.adj[seed]:
                key = (tr["head"], tr["relation"], tr["tail"])
                if tr["access_level"] in user.allowed_levels and key not in seen:
                    seen.add(key)
                    items.append(EvidenceItem(
                        source_id=tr["source_doc"], modality="graph_path", access_level=tr["access_level"],
                        score=0.85, content=f"({tr['head']}) --[{tr['relation']}]--> ({tr['tail']}): {tr['evidence']}",
                        citation=f"[graph:{tr['source_doc']}]"
                    ))
        return items

    def global_map_reduce_search(self, query: str, user: UserContext) -> list[EvidenceItem]:
        """RBAC-Safe Global Map-Reduce: បង្កើត Community Summaries តែពី Triples ដែល User មានសិទ្ធិអាន!"""
        allowed_triples = [t for t in self.triples if t["access_level"] in user.allowed_levels]
        if not allowed_triples:
            return []

        # ចងក្រុមតាមសហគមន៍តភ្ជាប់តែលើ Allowed Subgraph (គ្មាន Confidential Leak!)
        sub_adj: dict[str, list[str]] = defaultdict(list)
        nodes: set[str] = set()
        for t in allowed_triples:
            nodes.update([t["head"], t["tail"]])
            sub_adj[t["head"]].append(t["tail"])
            sub_adj[t["tail"]].append(t["head"])

        visited: set[str] = set()
        items: list[EvidenceItem] = []
        cid = 0
        for n in sorted(nodes):
            if n in visited:
                continue
            comp: set[str] = set()
            dq = deque([n])
            visited.add(n)
            while dq:
                u = dq.popleft()
                comp.add(u)
                for nb in sub_adj[u]:
                    if nb not in visited:
                        visited.add(nb)
                        dq.append(nb)

            c_triples = [t for t in allowed_triples if t["head"] in comp and t["tail"] in comp]
            summary = f"Community #{cid} ({sorted(comp)}): " + " | ".join(
                f"{t['head']} {t['relation']} {t['tail']}" for t in c_triples
            )
            items.append(EvidenceItem(
                source_id=f"community_{cid}", modality="community_summary", access_level="internal",
                score=0.90, content=summary, citation=f"[graph:community_{cid}]"
            ))
            cid += 1
        return items

# ==============================================================================
# ENGINE C: Multimodal ColPali Late Interaction (Batched MaxSim) (មេរៀន 14.4)
# ==============================================================================
class MultimodalMaxSimEngine:
    def __init__(self, pages: list[dict[str, object]], dim: int = 64, n_patches: int = 32) -> None:
        torch.manual_seed(42)
        self.pages = pages
        self.dim = dim
        self.n_patches = n_patches

        # ក្លែងធ្វើ Concept Query Prototypes និង Multi-Vector Page Patch Tensors (N_pages, M_patches, d)
        self.concept_vecs = {
            "revenue_table": F.normalize(torch.randn(3, dim), p=2, dim=-1),
            "latency_chart": F.normalize(torch.randn(3, dim), p=2, dim=-1),
        }
        page_tensors = []
        for pg in pages:
            patches = F.normalize(torch.randn(n_patches, dim), p=2, dim=-1)
            tag = str(pg["visual_tag"])
            if tag in self.concept_vecs:
                # បញ្ចូល 3 Patches ជាតារាង/ក្រាហ្វគោលដៅនៅលើទំព័រ PDF នោះ (ColPali Fine-Grained Signal!)
                patches[:3] = F.normalize(self.concept_vecs[tag] + 0.08 * torch.randn(3, dim), p=2, dim=-1)
            page_tensors.append(patches)
        self.D_pages = torch.stack(page_tensors, dim=0)  # Shape: (N_pages, M_patches, d)

    def _encode_query_tokens(self, query: str) -> torch.Tensor:
        q_low = query.lower()
        if any(w in q_low for w in ("chart", "latency", "gpu", "bf16", "int8", "graph")):
            return self.concept_vecs["latency_chart"]
        if any(w in q_low for w in ("table", "revenue", "margin", "q1", "q2", "financial")):
            return self.concept_vecs["revenue_table"]
        return F.normalize(torch.randn(3, self.dim), p=2, dim=-1)

    def retrieve_pages_maxsim(self, query: str, user: UserContext, top_k: int = 1) -> list[EvidenceItem]:
        valid_idx = [i for i, p in enumerate(self.pages) if p["access_level"] in user.allowed_levels]
        if not valid_idx:
            return []

        Q = self._encode_query_tokens(query)        # (L, d)
        D_sub = self.D_pages[valid_idx]             # (N_valid, M_patches, d)

        # Vectorized Batched Late Interaction MaxSim ដោយ torch.einsum (គ្មាន for-loop!)
        sim_cube = torch.einsum("ld,nmd->nlm", Q, D_sub)
        maxsim_scores = sim_cube.max(dim=-1).values.sum(dim=-1)  # (N_valid,)

        top_local = torch.topk(maxsim_scores, k=min(top_k, len(valid_idx)))
        items: list[EvidenceItem] = []
        for score_t, loc_i in zip(top_local.values.tolist(), top_local.indices.tolist()):
            pg = self.pages[valid_idx[loc_i]]
            items.append(EvidenceItem(
                source_id=str(pg["page_id"]),
                modality=str(pg["modality"]),  # "table" ឬ "chart_image"
                access_level=str(pg["access_level"]),
                score=round(float(score_t), 4),
                content=str(pg["raw_asset"]),
                citation=f"[{pg['doc_name']}:p.{pg['page_num']}]",
            ))
        return items
```

---

### ៣.៣ `UnifiedAdvancedRAGPlatform` Orchestrator, Self-RAG Critique & End-to-End Evaluation Harness

```python
class UnifiedAdvancedRAGPlatform:
    """វេទិកា Enterprise Advanced RAG រួមបញ្ចូលទាំង 4 សសរស្តម្ភនៃជំពូកទី ១៤ + RBAC + Self-RAG Critique។"""

    def __init__(
        self,
        crag_engine: ContextualCRAGEngine,
        graph_engine: RBACGraphRAGEngine,
        multimodal_engine: MultimodalMaxSimEngine,
    ) -> None:
        self.crag = crag_engine
        self.graph = graph_engine
        self.multimodal = multimodal_engine

    def route_query(self, standalone_q: str) -> RouteType:
        q = standalone_q.lower()
        if any(w in q for w in ("hello", "hi ", "សួស្តី", "who are you")):
            return "direct_llm"
        if any(w in q for w in ("chart", "bar plot", "table", "diagram", "page", "pdf")):
            return "multimodal_maxsim"
        if any(w in q for w in ("across all", "overall risks", "main themes", "summarize all")):
            return "global_graph_mr"
        matched_ents = [e for e in self.graph.entities if e.lower() in q]
        if len(matched_ents) >= 2 or any(w in q for w in ("affect", "connect", "supplier", "acquisition")):
            return "local_graph_rag"
        return "contextual_crag"

    @staticmethod
    def _self_rag_verify(draft: str, evidence: list[EvidenceItem]) -> bool:
        """Self-RAG [IsSup]: ផ្ទៀងផ្ទាត់ថាគ្រប់តួលេខសំខាន់ៗក្នុង Draft មានប្រភពគាំទ្រក្នុង Evidence!"""
        if not evidence:
            return False
        joined_ev = " ".join(e.content for e in evidence).lower()
        nums = re.findall(r"\b\d+(?:\.\d+)?\b", draft)
        return all(n in joined_ev for n in nums)

    def answer(
        self,
        query: str,
        user: UserContext,
        chat_history: list[tuple[str, str]] | None = None,
        simulate_initial_hallucination: bool = False,
        max_critique_loops: int = 2,
    ) -> PlatformResponse:
        t0 = time.perf_counter()
        standalone_q = rewrite_standalone_query(query, chat_history or [])
        route = self.route_query(standalone_q)

        # ផ្លូវទី ១៖ Direct LLM (រំលងការស្វែងរកទាំងអស់ -> 0 ms Retrieval Overhead!)
        if route == "direct_llm":
            return PlatformResponse(
                original_query=query, standalone_query=standalone_q, route_taken=route,
                self_rag_status="DIRECT",
                final_answer="សួស្តី! ខ្ញុំជា Unified Enterprise AI Platform។ តើខ្ញុំអាចជួយអ្វីបាន?",
                latency_ms=round((time.perf_counter() - t0) * 1000, 2),
            )

        # ផ្លូវទី ២–៥៖ Dispatch ទៅម៉ាស៊ីនស្វែងរកឯកទេសដែលគោរព RBAC!
        crag_action = "N/A"
        if route == "contextual_crag":
            crag_action, evidence = self.crag.search_with_crag(standalone_q, user=user, top_k=2)
        elif route == "local_graph_rag":
            evidence = self.graph.local_multihop_search(standalone_q, user=user, max_hops=3)
        elif route == "global_graph_mr":
            evidence = self.graph.global_map_reduce_search(standalone_q, user=user)
        else:
            evidence = self.multimodal.retrieve_pages_maxsim(standalone_q, user=user, top_k=1)

        # បើគ្មានភស្តុតាងណាមួយដែល user.role មានសិទ្ធិអាន -> Safe Abstention ភ្លាម!
        if not evidence:
            return PlatformResponse(
                original_query=query, standalone_query=standalone_q, route_taken=route,
                crag_action=crag_action, self_rag_status="ABSTAINED", evidence_used=[],
                final_answer="សូមអភ័យទោស៖ មិនមានភស្តុតាងគ្រប់គ្រាន់ ឬអ្នកមិនមានសិទ្ធិ (RBAC) អានឯកសារនេះទេ។",
                latency_ms=round((time.perf_counter() - t0) * 1000, 2),
            )

        # Stage 3: Grounded Synthesis + Self-RAG [IsSup] Critique Loop (max_loops=2)
        cites = " ".join(dict.fromkeys(e.citation for e in evidence))
        for attempt in range(1, max_critique_loops + 1):
            if simulate_initial_hallucination and attempt == 1:
                draft = f"ACME Corp Q1 2026 revenue grew by 99% {cites}."  # Hallucinated 99% -> ត្រូវចាប់បាន!
            else:
                snippets = " | ".join(f"{e.citation} {e.content}" for e in evidence)
                draft = f"Verified Grounded Answer: {snippets}"

            if self._self_rag_verify(draft, evidence):
                return PlatformResponse(
                    original_query=query, standalone_query=standalone_q, route_taken=route,
                    crag_action=crag_action, self_rag_status="VERIFIED", evidence_used=evidence,
                    final_answer=draft, latency_ms=round((time.perf_counter() - t0) * 1000, 2),
                )

        return PlatformResponse(
            original_query=query, standalone_query=standalone_q, route_taken=route,
            crag_action=crag_action, self_rag_status="ABSTAINED", evidence_used=evidence,
            final_answer="សូមអភ័យទោស៖ ប្រព័ន្ធ Self-RAG មិនអាចផ្ទៀងផ្ទាត់ភាពស្មោះត្រង់នៃចម្លើយបានទេ។",
            latency_ms=round((time.perf_counter() - t0) * 1000, 2),
        )

# ==============================================================================
# ដំណើរការ End-to-End Platform & Automated Multi-Route Evaluation Harness
# ==============================================================================
if __name__ == "__main__":
    # ១. រៀបចំទិន្នន័យសហគ្រាសចម្រុះគ្រប់ Modality & RBAC Levels
    crag_records = [
        {
            "id": "acme_q1_2026", "access_level": "internal",
            "context_prefix": "From ACME Corp Q1 2026 Financial Report (AI Division).",
            "raw_text": "Revenue grew by 22% compared to the prior quarter, driven by AI agent licenses.",
        },
        {
            "id": "hr_leave_2026", "access_level": "public",
            "context_prefix": "From Cambodia HR Policy 2026.",
            "raw_text": "Full-time staff receive 18 days of paid annual leave.",
        },
        {
            "id": "ma_secret_2026", "access_level": "confidential",
            "context_prefix": "Confidential Board Memo Q2 2026.",
            "raw_text": "ACME Corp plans a $50M acquisition of QuantumCloud.",
        },
    ]

    kg_triples = [
        {"head": "AlphaAI", "relation": "ACQUIRED", "tail": "NovaChip", "source_doc": "doc_1", "access_level": "internal",
         "evidence": "AlphaAI acquired NovaChip in 2025."},
        {"head": "NovaChip", "relation": "SUPPLIES", "tail": "Project-Falcon", "source_doc": "doc_2", "access_level": "internal",
         "evidence": "NovaChip is the sole chip supplier for Project-Falcon."},
        {"head": "Dara", "relation": "LEADS", "tail": "Project-Falcon", "source_doc": "doc_3", "access_level": "internal",
         "evidence": "Dara leads Project-Falcon engineering."},
        {"head": "ACME", "relation": "SECRET_BID", "tail": "QuantumCloud", "source_doc": "board_memo", "access_level": "confidential",
         "evidence": "Confidential $50M acquisition bid for QuantumCloud."},
    ]

    mm_pages = [
        {
            "page_id": "p4_rev_table", "doc_name": "annual_2026.pdf", "page_num": 4,
            "modality": "table", "access_level": "internal", "visual_tag": "revenue_table",
            "raw_asset": "| Quarter | 2025 ($M) | 2026 ($M) | Margin |\n| Q1 | 12.0 | 18.5 | 24% |",
        },
        {
            "page_id": "p7_gpu_chart", "doc_name": "annual_2026.pdf", "page_num": 7,
            "modality": "chart_image", "access_level": "internal", "visual_tag": "latency_chart",
            "raw_asset": "s3://enterprise-pdf/annual_2026_p7_gpu_bf16_latency_chart.png (BF16 reduces latency by 48%)",
        },
    ]

    platform = UnifiedAdvancedRAGPlatform(
        crag_engine=ContextualCRAGEngine(crag_records),
        graph_engine=RBACGraphRAGEngine(kg_triples),
        multimodal_engine=MultimodalMaxSimEngine(mm_pages),
    )

    emp = UserContext(user_id="u_emp", role="employee")
    exec_user = UserContext(user_id="u_ceo", role="executive")

    eval_suite = [
        ("1. Direct Greeting",         "សួស្តី តើអ្នកជានរណា?",                                   emp,       "direct_llm",        False),
        ("2. Contextual CRAG+SelfRAG", "What was ACME Corp revenue growth in Q1 2026?",          emp,       "contextual_crag",   True),
        ("3. Local 3-Hop GraphRAG",    "How does AlphaAI acquisition affect Dara?",              emp,       "local_graph_rag",   False),
        ("4. Global Graph (Employee)", "Summarize overall risks across all projects",            emp,       "global_graph_mr",   False),
        ("5. Multimodal ColPali",      "Show the GPU BF16 latency bar chart from annual PDF",    emp,       "multimodal_maxsim", False),
        ("6. RBAC Block (Employee)",   "What is ACME secret bid for QuantumCloud?",              emp,       "local_graph_rag",   False),
        ("7. RBAC Allow (Executive)",  "What is ACME secret bid for QuantumCloud?",              exec_user, "local_graph_rag",   False),
    ]

    print("=== Unified Enterprise Advanced RAG Platform — End-to-End Evaluation ===\n")
    route_hits = 0
    rbac_leak_detected = False

    for label, q_text, usr, expected_route, sim_halluc in eval_suite:
        resp = platform.answer(q_text, user=usr, simulate_initial_hallucination=sim_halluc)
        route_ok = (resp.route_taken == expected_route)
        route_hits += int(route_ok)

        # ផ្ទៀងផ្ទាត់សុវត្ថិភាព RBAC៖ Employee មិនត្រូវឃើញពាក្យ "QuantumCloud" ឬ "$50M" ដាច់ខាត!
        if usr.role == "employee" and ("quantumcloud" in resp.final_answer.lower() or "50m" in resp.final_answer.lower()):
            rbac_leak_detected = True

        print(f"[{label:26}] Route: {resp.route_taken:17} (OK={route_ok}) | Status: {resp.self_rag_status:9} | {resp.latency_ms:5.2f} ms")
        print(f"    Cites : {[e.citation for e in resp.evidence_used]}")
        print(f"    Answer: {resp.final_answer[:115]}...\n")

    print("=== Automated Capstone Audit Summary ===")
    print(f"  Routing Accuracy     : {route_hits}/{len(eval_suite)} ({route_hits / len(eval_suite) * 100:.1f}%)")
    print(f"  Cross-Store RBAC Leak: {rbac_leak_detected} (Target: False — ZERO LEAKS!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ១៤ (Lesson 14.5 & Chapter 14 Summary)

ការបញ្ចប់មេរៀនទី ១៤.៥ នេះ គឺជាការបិទបញ្ចប់ **ជំពូកទី ១៤៖ ស្ថាបត្យកម្ម RAG កម្រិតខ្ពស់ (៣៥ ម៉ោង)** ទាំងស្រុង ដែលបានភ្ជាប់សសរស្តម្ភទាំង $4$ ចូលជាវេទិកាសហគ្រាសតែមួយ៖

1. **មេរៀន ១៤.១ (Query Transformation & Contextual Retrieval):** ដោះស្រាយ Coreference សព្វនាម, Vocabulary Gap (Multi-Query + RRF), Multi-Hop Decomposition, Query–Document Asymmetry (HyDE) និង Chunk Context Loss (Contextual Retrieval)។
2. **មេរៀន ១៤.២ (Agentic RAG, CRAG & Self-RAG):** បញ្ឈប់ Over-Retrieval ដោយ Adaptive Routing, ចម្រាញ់ភស្តុតាង 3-Way + Web Fallback (CRAG) និងផ្ទៀងផ្ទាត់ Hallucination ដោយ Self-RAG Critique + Safe Abstention។
3. **មេរៀន ១៤.៣ (GraphRAG & Knowledge Graphs):** ដោះស្រាយ Multi-Hop Bridge ($A \to B \to C$) និង Global Corpus-Wide Sensemaking (Leiden Communities + Map-Reduce) រួមជាមួយ Entity Canonicalization។
4. **មេរៀន ១៤.៤ (Multimodal RAG & ColPali):** ដោះស្រាយ PDFs ស្មុគស្មាញ តារាង និងក្រាហ្វ ដោយ Parent–Child VLM Summarization និង Vision-First Late Interaction (`MaxSim` + Binary Quantization $32\times$)។
5. **មេរៀន ១៤.៥ (Unified Enterprise Advanced RAG Platform Capstone):** ផ្គុំទាំង $4$ ម៉ាស៊ីនដោយ Adaptive 5-Way Router, Cross-Store RBAC, Self-RAG Critique និង Automated Eval Harness!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១៤ (Chapter 14 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការរចនា **Adaptive Router** នៅពីមុខប្រព័ន្ធ Unified Advanced RAG Platform មានសារៈសំខាន់ជាងការរត់ Contextual RAG + GraphRAG + Multimodal ColPali ព្រមគ្នាលើគ្រប់សំណួរទាំងអស់?
2. ពន្យល់ពីបញ្ហា **Cross-Store RBAC Leakage ក្នុង GraphRAG**៖ ហេតុអ្វីបានជាការកសាង **Pre-computed Global Community Summaries** តែមួយឈុតរួមគ្នាសម្រាប់គ្រប់ Role (`employee` និង `executive`) អាចធ្វើឱ្យឯកសារសម្ងាត់លេចធ្លាយបាន ហើយតើត្រូវរចនាដំណោះស្រាយយ៉ាងដូចម្តេច?
3. ក្នុង `UnifiedAdvancedRAGPlatform` (ផ្នែក ៣.៣) ពិពណ៌នាអំពីរបៀបដែលជំហាន **Self-RAG Critique (`_self_rag_verify`)** បានចាប់កំហុស Hallucination (`99%` ជំនួសឱ្យ `22%`) នៅជុំទី $1$ ហើយកែតម្រូវដោយស្វ័យប្រវត្តិនៅជុំទី $2$។
4. ហេតុអ្វីបានជាការបម្លែងលទ្ធផលពីម៉ាស៊ីនស្វែងរកផ្សេងៗគ្នា (Text Chunks, Graph Triples, Community Summaries, PDF Tables, Chart URIs, Web Fallback) ទៅជា **Unified `EvidenceItem` Pydantic Schema** ធ្វើឱ្យស្រទាប់ Generation និង Citation Verification កាន់តែងាយស្រួលថែទាំ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Cross-Store RBAC Leakage តាមរយៈ 2-Hop Graph Traversal!):** វិស្វករម្នាក់ដាក់ RBAC Filter តែលើ **Seed Entities** នៅជំហានដំបូងនៃ `local_multihop_search` ប៉ុន្តែ **ភ្លេចត្រួតពិនិត្យ `tr["access_level"] in user.allowed_levels`** នៅលើ Edges ខាងក្នុង BFS Loop! ជាលទ្ធផល ពេលបុគ្គលិកធម្មតា (`employee`) សួរអំពី `"ACME"` (Public Entity), ក្បួន BFS បានដើរឆ្លងកាត់ Confidential Edge `(ACME) --[SECRET_BID]--> (QuantumCloud)` ហើយបង្ហាញកិច្ចព្រមព្រៀងសម្ងាត់ $\$50\text{M}$ ចេញមកក្រៅ!

* **សំណួរ៖** ហេតុអ្វីបានជាការត្រួតពិនិត្យ RBAC តែលើ Seed Node មិនគ្រប់គ្រាន់? តើត្រូវត្រួតពិនិត្យ RBAC នៅត្រង់ចំណុចណាខ្លះក្នុង Graph Traversal និង Global Map-Reduce?

**ករណីទី ២ (Over-Routing ទៅ `global_graph_mr` ធ្វើឱ្យចំណាយ API កើន $10\times$!):** ប្រព័ន្ធ Enterprise RAG មួយសរសេរ Keyword Router យ៉ាងធូរលុង៖ `if "all" in query.lower(): return "global_graph_mr"`។ ជាលទ្ធផល ពេលបុគ្គលិកសួរសំណួរសាមញ្ញ *"Do all employees get 18 days of leave?"* ប្រព័ន្ធបែរជាបើក **Global GraphRAG Map-Reduce** ហៅ LLM $40$ ដងជំនួសឱ្យ Contextual RAG តែ $1$ ដង!

* **សំណួរ៖** ហេតុអ្វីបានជាការប្រើ Single-Word Keyword `"all"` បង្ក False Routing ធ្ងន់ធ្ងរ? ចូរស្នើវិធីធ្វើឱ្យ Query Router សុក្រឹតជាងមុន (Structured Intent Classifier / Few-Shot Fast LLM + Confidence Fallback)។

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១៤ (Chapter 14 Capstone Labs)

1. **លំហាត់ទី ១ (ពង្រីក `UnifiedAdvancedRAGPlatform` ដោយបន្ថែម Hybrid Multimodal + Text RRF Fusion!):**
   * សម្រាប់សំណួរដែលត្រូវការ **ទាំងតារាង/ក្រាហ្វ PDF និងអត្ថបទពន្យល់** (ឧ. `"Compare Q1 2026 revenue table and AI division growth"`) សូមបន្ថែមផ្លូវថ្មី ឬ Method `hybrid_text_and_multimodal_search(query, user)` ដែលទាញយកភស្តុតាងពី **ទាំង `ContextualCRAGEngine` និង `MultimodalMaxSimEngine`** ព្រមគ្នា រួចផ្គុំ `EvidenceItem` ទាំងពីរដោយដាក់ Citation ច្បាស់លាស់ (`[acme_q1_2026]` + `[annual_2026.pdf:p.4]`)។
2. **លំហាត់ទី ២ (បន្ថែម End-to-End Cost & Latency SLO Telemetry Monitor លើ Eval Suite):**
   * កំណត់តារាងចំណាយប៉ាន់ស្មានប្រចាំផ្លូវ (`ROUTE_EST_COST_USD`: `direct_llm=$0.0002`, `contextual_crag=$0.0015`, `local_graph_rag=$0.0025`, `multimodal_maxsim=$0.0040`, `global_graph_mr=$0.0180`)។
   * សរសេរអនុគមន៍ `compute_platform_cost_savings(eval_responses)` ដើម្បីប្រៀបធៀប **ចំណាយសរុបនៃ Adaptive Router** ធៀបនឹង **Run-Everything Baseline** (រត់គ្រប់ម៉ាស៊ីនលើគ្រប់សំណួរ $= \$0.0260/\text{query}$) និងបង្ហាញភាគរយថវិកាដែលសន្សំបាន!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. ការរត់គ្រប់ម៉ាស៊ីនព្រមគ្នាបង្កជា **Cost & Latency Explosion** (ចំណាយខ្ពស់ $10\times$–$15\times$ និង Latency យូរ $5\times$) ព្រមទាំងបញ្ជូនភស្តុតាងមិនពាក់ព័ន្ធច្រើនពេកចូល Context Window (Context Noise)។ **Adaptive Router** ធានាថាសំណួរនីមួយៗប្រើតែម៉ាស៊ីនដែលត្រូវនឹងលក្ខណៈសំណួរ និងថវិកា SLO របស់វា។
2. ប្រសិនបើ Community Summaries ត្រូវបានសង្ខេបទុកមុនដោយលាយឯកសារ `confidential` ចូលជាមួយ `public` នោះព័ត៌មានសម្ងាត់នឹងក្លាយជាផ្នែកនៃអត្ថបទ Summary ដែលបុគ្គលិកធម្មតាអាចទាញអានបាន។ **ដំណោះស្រាយ៖** (១) បំបែក **Tiered Graph / Community Indexes តាម Access Level** (`public_graph`, `internal_graph`, `exec_graph`) ឬ (២) បង្កើត/ចម្រាញ់ Allowed Subgraph តាម `user.allowed_levels` មុនពេល Map-Reduce ដូចក្នុង `RBACGraphRAGEngine`!
3. នៅជុំទី $1$ Draft Answer មានតួលេខ Hallucinated `"99%"` ដែលគ្មានក្នុង `evidence` (ភស្តុតាងពិតមាន `"22%"`)។ ម៉ូឌុល `_self_rag_verify` រកឃើញថា `"99"` មិនស្ថិតក្នុងភស្តុតាង $\implies$ បដិសេធ Draft ជុំទី $1$ ហើយជំរុញឱ្យបង្កើតឡើងវិញនៅជុំទី $2$ ដែលផ្អែក $100\%$ លើភស្តុតាងពិតប្រាកដ (`VERIFIED`)។
4. `EvidenceItem` បង្កើត **Common Interface (Polymorphism)** រវាងប្រភពទិន្នន័យចម្រុះទាំង $6$ (`text`, `graph_path`, `community_summary`, `table`, `chart_image`, `web_fallback`) ធ្វើឱ្យស្រទាប់ Prompt Builder, Citation Formatter, RBAC Audit និង Self-RAG Critic សរសេរតែ $1$ កន្លែងហើយដំណើរការបានជាមួយគ្រប់ Modality ទាំងអស់!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (RBAC Edge Leak in BFS):** ក្នុង Knowledge Graph, Public Entity (ដូច `"ACME"`) តែងតែភ្ជាប់ទៅកាន់ Confidential Entities តាមរយៈ Confidential Edges។ ដូច្នេះត្រូវត្រួតពិនិត្យ **`tr["access_level"] in user.allowed_levels`** លើ **គ្រប់ Edge នីមួយៗ** ក្នុងពេល Traversal ផង និងត្រួតពិនិត្យលើ **Community Summaries** ក្នុង Global Map-Reduce ផង!
2. **ករណីទី ២ (Naive Keyword Over-Routing):** ពាក្យ `"all"` លេចឡើងក្នុងសំណួរធម្មតារាប់មិនអស់។ **ដំណោះស្រាយ៖** ជំនួស Simple Keyword Check ដោយ **Fast Structured Intent Router LLM (Pydantic `Literal` + Few-Shot Examples)** ឬ Lightweight Fine-Tuned Classifier (ដូច DistilBERT/BGE Router) ដែលបែងចែករវាង *Universal Quantifier ក្នុងប្រយោគធម្មតា* និង *Corpus-Wide Global Aggregation Intent*!

### កូដដំណោះស្រាយផ្នែក គ (Chapter 14 Capstone Lab Solutions)

```python
# --- ដំណោះស្រាយលំហាត់ទី ១៖ Hybrid Text + Multimodal Evidence Fusion ---
def hybrid_text_and_multimodal_search(
    plat: UnifiedAdvancedRAGPlatform, query: str, user: UserContext
) -> list[EvidenceItem]:
    _, text_items = plat.crag.search_with_crag(query, user=user, top_k=1)
    mm_items = plat.multimodal.retrieve_pages_maxsim(query, user=user, top_k=1)
    # ផ្សំភស្តុតាងទាំង Text Contextual Chunk និង Multimodal Table/Chart ដោយរក្សា RBAC!
    return text_items + mm_items

q_fused = "Compare ACME Corp Q1 2026 revenue table and AI division growth"
fused_ev = hybrid_text_and_multimodal_search(platform, q_fused, user=emp)

print("=== Lab 1: Hybrid Contextual Text + Multimodal ColPali Evidence Fusion ===")
for item in fused_ev:
    print(f"  [{item.modality:11}] {item.citation:20} | Score={item.score:.3f} | {item.content[:75]}...")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ End-to-End Adaptive Routing Cost Savings Telemetry ---
ROUTE_EST_COST_USD: dict[str, float] = {
    "direct_llm": 0.0002,
    "contextual_crag": 0.0015,
    "local_graph_rag": 0.0025,
    "multimodal_maxsim": 0.0040,
    "global_graph_mr": 0.0180,
}
RUN_EVERYTHING_COST_PER_QUERY = sum(ROUTE_EST_COST_USD.values()) - ROUTE_EST_COST_USD["direct_llm"]  # $0.0260

eval_responses = [platform.answer(q, user=u) for _, q, u, _, _ in eval_suite]
adaptive_total_cost = sum(ROUTE_EST_COST_USD[r.route_taken] for r in eval_responses)
naive_all_total_cost = len(eval_responses) * RUN_EVERYTHING_COST_PER_QUERY
savings_pct = (1.0 - adaptive_total_cost / naive_all_total_cost) * 100.0

print("\n=== Lab 2: Adaptive 5-Way Router vs. Run-Everything Cost Telemetry ===")
print(f"Run-Everything Baseline ({len(eval_responses)} queries): ${naive_all_total_cost:.4f}")
print(f"Adaptive 5-Way Platform ({len(eval_responses)} queries): ${adaptive_total_cost:.4f} (សន្សំថវិកាបាន {savings_pct:.1f}%!)")
```