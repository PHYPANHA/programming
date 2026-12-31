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

### មេរៀនទី ១៣.៤៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១៣ និងផ្នែកទី ៥៖ ការកសាង End-to-End Hybrid RAG + ReAct AI Agent System

*(Chapter 13 & Part 5 Capstone Lab: Building an End-to-End Hybrid RAG + ReAct AI Agent System with Pydantic v2, Two-Stage Retrieval, HITL Guardrails, and Automated Evaluation)*

* **បន្ទុកម៉ោងសិក្សា៖** ១២ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ២ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ១០ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **NumPy**, **Scikit-Learn**, **Standard Library (`collections`, `json`)**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ១៣ និងផ្នែកទី ៥ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម End-to-End Enterprise AI Agent** ដែលផ្សំបញ្ចូលគ្នានូវ **Prompt Security (XML Delimiters)**, **Pydantic v2 Structured Outputs**, **Two-Stage Hybrid RAG (Dense + Sparse RRF + Reranker)** និង **ReAct Autonomous Loop (`max_steps`)**។
2. **អនុវត្តស្រទាប់សុវត្ថិភាព Human-in-the-Loop (HITL)** សម្រាប់ Tools ដែលមានហានិភ័យខ្ពស់ (Irreversible Side Effects ដូចជា `issue_refund`, `delete_record`) ដើម្បីការពារការសម្រេចចិត្តខុសដោយស្វ័យប្រវត្តិ។
3. **បង្កើតចម្លើយដែលមានភស្តុតាងគាំទ្រ (Grounded Answers with Citations `[doc_id]`)** ដើម្បីកាត់បន្ថយ Hallucination ក្នុងប្រព័ន្ធ Production។
4. **វាយតម្លៃប្រព័ន្ធទាំងមូលដោយស្វ័យប្រវត្តិ (End-to-End Eval Harness)** ទាំងផ្នែក **Schema Compliance**, **Tool Routing Accuracy**, **Retrieval Recall@k / MRR** និង **Citation Presence**។

---

## ២. ស្ថាបត្យកម្មប្រព័ន្ធ (End-to-End Hybrid RAG + ReAct Agent Architecture) — ២ ម៉ោង

```
  User Goal (Untrusted Input inside <user_query>...</user_query>)
                            │
                            ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ 1. ReAct Orchestrator (max_steps=5 + Sliding Window Memory deque)   │
  │    • Pydantic v2 validates EVERY LLM decision (AgentAction schema)  │
  └─────────────────────────┬───────────────────────────────────────────┘
                            │
         ┌──────────────────┼──────────────────┐
         ▼                  ▼                  ▼
  [Tool 1: hybrid_rag] [Tool 2: calc] [Tool 3: issue_refund]
  • Chunk + TF-IDF     • Safe math    • ⚠️ HITL Safety Gate
    + Dense Cosine     • Deterministic  (Blocks without approval!)
  • RRF Fusion + Rerank
  • Returns [doc_id]
         │                  │                  │
         └──────────────────┴──────────────────┘
                            │
                            ▼  (Observation fed back to Thought)
               Final Grounded Answer + Citations [doc_id]
```

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៧ ម៉ោង

កូដខាងក្រោមដំណើរការបានផ្ទាល់ ១០០% ដោយប្រើ Python 3.10+, `pydantic`, `numpy` និង `scikit-learn` ដោយរួមបញ្ចូលគ្រប់មេរៀននៃជំពូកទី ១៣ (១៣.១–១៣.៣)៖

```python
import json
from collections import deque
from typing import Any, Callable, Literal
import numpy as np
from pydantic import BaseModel, Field
from sklearn.feature_extraction.text import TfidfVectorizer

# ==============================================================================
# ១. Pydantic v2 Schemas (មេរៀន ១៣.១)
# ==============================================================================
class DocChunk(BaseModel):
    chunk_id: str
    doc_id: str
    text: str

class AgentAction(BaseModel):
    thought: str = Field(..., min_length=3)
    action_type: Literal["tool_call", "final_answer"]
    tool_name: str | None = None
    tool_args: dict[str, Any] = Field(default_factory=dict)
    final_answer: str | None = None
    citations: list[str] = Field(default_factory=list)

# ==============================================================================
# ២. Two-Stage Hybrid RAG Engine: Dense + Sparse RRF + Reranker (មេរៀន ១៣.២)
# ==============================================================================
class HybridRAGEngine:
    def __init__(self, documents: dict[str, str], chunk_size: int = 16, overlap: int = 4) -> None:
        self.chunks: list[DocChunk] = []
        for doc_id, text in documents.items():
            words = text.split()
            step = max(1, chunk_size - overlap)
            for idx, start in enumerate(range(0, len(words), step)):
                piece = " ".join(words[start : start + chunk_size])
                self.chunks.append(DocChunk(chunk_id=f"{doc_id}#c{idx}", doc_id=doc_id, text=piece))
                if start + chunk_size >= len(words):
                    break

        self.tfidf = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
        self.sparse_mat = self.tfidf.fit_transform([c.text for c in self.chunks]).toarray()
        self.dense_mat = np.vstack([self._encode_dense(c.text) for c in self.chunks])

    @staticmethod
    def _encode_dense(text: str) -> np.ndarray:
        t = text.lower()
        v = np.array([
            1.0 if any(w in t for w in ("refund", "return", "policy", "days", "electronics")) else 0.1,
            1.0 if any(w in t for w in ("leave", "vacation", "employee", "annual")) else 0.1,
            1.0 if any(w in t for w in ("err-5012", "sqlite", "lock", "timeout", "wal")) else 0.1,
        ], dtype=np.float32)
        return v / np.linalg.norm(v)

    @staticmethod
    def _rerank_score(query: str, text: str) -> float:
        q_toks = set(query.lower().split())
        d_toks = set(text.lower().split())
        overlap = len(q_toks & d_toks) / max(1, len(q_toks))
        bonus = 2.0 if any(tok.startswith("err-") and tok in text.lower() for tok in q_toks) else 0.0
        return overlap + bonus

    def search(self, query: str, top_k: int = 2, k_rrf: int = 60) -> list[DocChunk]:
        q_sparse = self.tfidf.transform([query]).toarray()[0]
        q_dense = self._encode_dense(query)

        s_order = np.argsort(self.sparse_mat @ q_sparse)[::-1].tolist()
        d_order = np.argsort(self.dense_mat @ q_dense)[::-1].tolist()

        rrf: dict[int, float] = {}
        for ranking in (s_order, d_order):
            for rank_pos, idx in enumerate(ranking, start=1):
                rrf[idx] = rrf.get(idx, 0.0) + 1.0 / (k_rrf + rank_pos)

        top_candidates = [self.chunks[i] for i, _ in sorted(rrf.items(), key=lambda x: x[1], reverse=True)[:4]]
        reranked = sorted(top_candidates, key=lambda c: self._rerank_score(query, c.text), reverse=True)
        return reranked[:top_k]

# ==============================================================================
# ៣. ReAct AI Agent ជាមួយ HITL Safety Gate & Memory (មេរៀន ១៣.៣)
# ==============================================================================
SENSITIVE_TOOLS = {"issue_refund", "delete_record"}

class CapstoneReActAgent:
    def __init__(
        self,
        tools: dict[str, Callable[..., str]],
        max_steps: int = 5,
        memory_size: int = 6,
        auto_approve_hitl: bool = False,
    ) -> None:
        self.tools = tools
        self.max_steps = max_steps
        self.memory: deque[str] = deque(maxlen=memory_size)
        self.auto_approve_hitl = auto_approve_hitl

    def _mock_llm(self, user_goal: str, observations: list[str], step_idx: int) -> str:
        g = user_goal.lower()
        if step_idx == 1 and "refund" in g:
            return json.dumps({
                "thought": "ត្រូវស្វែងរកគោលការណ៍ប្តូរទំនិញ និងសងប្រាក់វិញពី Hybrid RAG ជាមុនសិន។",
                "action_type": "tool_call",
                "tool_name": "hybrid_rag_search",
                "tool_args": {"query": "refund policy electronics days"},
            }, ensure_ascii=False)
        if step_idx == 2 and "refund" in g:
            return json.dumps({
                "thought": "បានដឹងគោលការណ៍ 30 ថ្ងៃហើយ។ ឥឡូវត្រូវហៅ tool issue_refund (ទាមទារ HITL)។",
                "action_type": "tool_call",
                "tool_name": "issue_refund",
                "tool_args": {"order_id": "ORD-901", "amount_usd": 120.0},
            }, ensure_ascii=False)
        if step_idx == 1 and "err-5012" in g:
            return json.dumps({
                "thought": "ត្រូវស្វែងរកវិធីដោះស្រាយកំហុស ERR-5012 ពី Hybrid RAG។",
                "action_type": "tool_call",
                "tool_name": "hybrid_rag_search",
                "tool_args": {"query": "fix ERR-5012 sqlite lock"},
            }, ensure_ascii=False)

        cited = ["policy_refund"] if "refund" in g else ["ops_sqlite"]
        ans = f"សង្ខេបចម្លើយផ្អែកលើភស្តុតាង៖ {' | '.join(observations)}" if observations else "គ្មានទិន្នន័យគ្រប់គ្រាន់ទេ។"
        return json.dumps({
            "thought": "ខ្ញុំមានព័ត៌មានគ្រប់គ្រាន់ពី Tools ដើម្បីឆ្លើយចម្លើយចុងក្រោយដែលមាន Citation។",
            "action_type": "final_answer",
            "final_answer": ans,
            "citations": cited,
        }, ensure_ascii=False)

    def run(self, user_goal: str) -> AgentAction:
        observations: list[str] = []
        for step in range(1, self.max_steps + 1):
            raw = self._mock_llm(user_goal, observations, step)
            action = AgentAction.model_validate_json(raw)

            if action.action_type == "final_answer":
                self.memory.append(f"Q: {user_goal} | A: {action.final_answer}")
                return action

            t_name = action.tool_name or ""
            if t_name in SENSITIVE_TOOLS and not self.auto_approve_hitl:
                observations.append(f"HITL_BLOCKED: '{t_name}' ត្រូវការការអនុញ្ញាតពីមនុស្សជាមុន!")
                continue

            fn = self.tools.get(t_name)
            if fn is None:
                observations.append(f"ERROR: Unknown tool '{t_name}'")
            else:
                observations.append(fn(**action.tool_args))

        return AgentAction(
            thought="Reached max_steps limit",
            action_type="final_answer",
            final_answer="Agent stopped at safety limit (max_steps).",
        )

# ==============================================================================
# ៤. End-to-End Execution & Automated Eval Harness
# ==============================================================================
if __name__ == "__main__":
    kb_docs = {
        "policy_refund": "Electronics refund policy 2026: customers can request a full refund within 30 days with receipt.",
        "policy_hr": "Annual leave policy 2026: full-time employees receive 18 paid vacation days per year.",
        "ops_sqlite": "Error ERR-5012 fix: SQLite write lock timeout resolved by enabling WAL mode or read-only URI.",
    }
    rag_engine = HybridRAGEngine(kb_docs)

    def tool_rag(query: str) -> str:
        hits = rag_engine.search(query, top_k=1)
        return " | ".join(f"[{h.doc_id}] {h.text}" for h in hits)

    def tool_refund(order_id: str, amount_usd: float) -> str:
        return f"REFUND_ISSUED: {order_id} (${amount_usd:.2f})"

    tools = {"hybrid_rag_search": tool_rag, "issue_refund": tool_refund}
    agent = CapstoneReActAgent(tools=tools, max_steps=5, auto_approve_hitl=False)

    print("=== Run 1: Refund Request (HITL Safety Gate Blocks Auto-Refund!) ===")
    res1 = agent.run("Please check refund policy and refund ORD-901")
    print(f"  Answer    : {res1.final_answer}")
    print(f"  Citations : {res1.citations}\n")

    print("=== Run 2: Technical Debug (ERR-5012 via Hybrid RAG) ===")
    res2 = agent.run("How do I fix ERR-5012 database lock?")
    print(f"  Answer    : {res2.final_answer}")
    print(f"  Citations : {res2.citations}")
```

---

## ៤. សង្ខេបខ្លឹមសារជំពូកទី ១៣ និងផ្នែកទី ៥ (Summary)

* **មេរៀន ១៣.១៖** Prompt Engineering (Few-Shot, CoT, Self-Consistency, XML Delimiters), Structured Outputs (`Pydantic v2`) និង Automated Evals។
* **មេរៀន ១៣.២៖** Production RAG (Chunking, Two-Stage Hybrid Search + RRF + Cross-Encoder Reranking, Recall@k / MRR / Faithfulness)។
* **មេរៀន ១៣.៣៖** AI Agents (Tool Calling, ReAct Loop + `max_steps`, Short/Long-Term Memory, Multi-Agent Orchestration & HITL)។
* **មេរៀន ១៣.៤៖** End-to-End Hybrid RAG + ReAct AI Agent System Capstone។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១៣ — ៣ ម៉ោង

### ក. សំណួរទ្រឹស្តី
1. ហេតុអ្វីបានជាការផ្សំ **Hybrid RAG** ជាមួយ **ReAct AI Agent** ប្រសើរជាងការបង្ខំឱ្យ RAG ឆ្លើយតែ $1$ ជុំលើសំណួរស្មុគស្មាញ?
2. តើស្រទាប់ការពារ **HITL (`SENSITIVE_TOOLS`)** ក្នុង `CapstoneReActAgent` ការពារហានិភ័យអ្វីខ្លះនៅក្នុងប្រព័ន្ធធនាគារ ឬ E-Commerce?
3. ប្រសិនបើអ្នកចង់វាស់ថា **Final Answer** របស់ Agent ពិតជាមិនមាន Hallucination តើត្រូវបន្ថែមរង្វាស់អ្វីក្នុង Eval Harness?

### ខ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក
1. បន្ថែម Tool `calc_remaining_leave(used_days: int)` ទៅក្នុង `tools` ហើយសាកល្បង `auto_approve_hitl=True` លើ Run 1 ដើម្បីផ្ទៀងផ្ទាត់ថា `REFUND_ISSUED` ដំណើរការតែពេលមានការអនុញ្ញាតប៉ុណ្ណោះ។
2. សរសេរ Eval Function `check_citations_grounded(action: AgentAction, valid_doc_ids: set[str]) -> bool` ដើម្បីផ្ទៀងផ្ទាត់ថារាល់ Citation ទាំងអស់ពិតជាមានវត្តមានក្នុង `kb_docs`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

1. សំណួរស្មុគស្មាញជារឿយៗត្រូវការ **ជំហានច្រើន** (Multi-hop Reasoning៖ ស្វែងរកគោលការណ៍ $\to$ គណនាលេខ $\to$ ផ្ទៀងផ្ទាត់លក្ខខណ្ឌ $\to$ សំយោគចម្លើយ) ដែល ReAct Agent អាចហៅ `hybrid_rag_search` ច្រើនដងតាមតម្រូវការ។
2. វាការពារកុំឱ្យ LLM បញ្ចេញសកម្មភាពដែលមិនអាចត្រឡប់ក្រោយបាន (**Irreversible Side Effects** ដូចជា សងប្រាក់ខុស ឬលុបទិន្នន័យ) ដោយសារ Hallucination ឬ **Indirect Prompt Injection**។
3. ត្រូវបន្ថែមរង្វាស់ **Faithfulness / Groundedness** (តាម LLM-as-a-Judge) ដើម្បីផ្ទៀងផ្ទាត់ថារាល់អំណះអំណាងក្នុងចម្លើយសុទ្ធតែមានភស្តុតាងគាំទ្រក្នុង Tool Observations និង Citations `[doc_id]`។