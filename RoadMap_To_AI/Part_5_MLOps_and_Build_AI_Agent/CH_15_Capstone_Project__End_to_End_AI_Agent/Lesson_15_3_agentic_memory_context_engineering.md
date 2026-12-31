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

## ជំពូកទី ១៥៖ ប្រព័ន្ធ Multi-Agent កម្រិតខ្ពស់, Stateful Workflows (LangGraph), Agentic Memory និងការវាយតម្លៃប្រព័ន្ធ Agent (៣៥ ម៉ោង)

### មេរៀនទី ១៥.៣៖ ស្ថាបត្យកម្ម Agentic Memory និង Context Engineering (Short-Term, Long-Term Episodic/Semantic/Procedural Memory, MemGPT/Mem0 និង Context Compaction)

*(Agentic Memory Systems & Context Engineering: Working/Short-Term Memory, Episodic/Semantic/Procedural Long-Term Memory, MemGPT/Mem0 Consolidation, Conflict Resolution, and Context Compaction)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **NumPy**, **Standard Library (`collections`, `time`, `hashlib`, `math`)**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **បែងចែក និងរចនាប្រព័ន្ធ Agentic Memory ទាំង $4$ ស្រទាប់** រួមមាន **Working / Short-Term Memory** (Context Window), **Episodic Memory** (ព្រឹត្តិការណ៍ និងប្រវត្តិសន្ទនាតាមពេលវេលា), **Semantic Memory** (អង្គធាតុ ការពិត និងចំណង់ចំណូលចិត្តអ្នកប្រើប្រាស់) និង **Procedural Memory** (ច្បាប់ លំនាំ Tool ជោគជ័យ និង Skills)។
2. **ពន្យល់ពីគោលការណ៍ MemGPT (OS-Style Virtual Context Paging)** និង **Mem0 (Extract $\to$ Consolidate: `ADD` / `UPDATE` / `DELETE` / `NOOP`)** ព្រមទាំងដោះស្រាយបញ្ហា **Memory Conflict / Stale Facts** និង **Cross-Tenant Memory Isolation**។
3. **អនុវត្ត Context Engineering & Context Compaction** (Sliding Window + Rolling Summary Checkpoints, Tool Output Offloading / Artifact References, Prefix Caching Stability និង **Recency + Importance + Relevance Scoring**) ដើម្បីការពារបញ្ហា **Lost in the Middle** និង **Context Rot**។
4. **សរសេរកូដ Python កម្រិតផលិតកម្មជាមួយ Pydantic v2** ដើម្បីកសាង **Unified Agentic Memory Manager** ដែលគាំទ្រ Fact Consolidation, Conflict Resolution, Time-Decay Retrieval និង Token-Budgeted Context Compaction។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១៥.១ និង ១៥.២ យើងបានរៀនកសាង **Stateful Workflows (`StateGraph`)** និង **Multi-Agent Orchestration**។ ប៉ុន្តែទោះបីជា LLM ទំនើបមាន Context Window ធំដល់ $128\text{K}$–$1\text{M}$ Tokens ក៏ដោយ ការញាត់ប្រវត្តិសន្ទនា ឬ Logs ទាំងអស់ចូលក្នុង Context Window មិនមែនជាប្រព័ន្ធ Memory ពិតប្រាកដទេ — វាបង្កបញ្ហាធំៗ $4$៖

1. **Context Rot & Lost in the Middle៖** នៅពេល Context Window ពេញលើស $50\%$–$70\%$ សមត្ថភាពរបស់ LLM ក្នុងការចាប់យកព័ត៌មាននៅចំណុចកណ្តាលធ្លាក់ចុះយ៉ាងខ្លាំង។
2. **Quadratic Attention Cost & Latency៖** ការបញ្ជូន Context វែងរាល់ Turn បង្កើន Input Token Cost និង Time-To-First-Token (TTFT)។
3. **Contradictory / Stale Facts (Memory Conflict)៖** ប្រសិនបើអ្នកប្រើប្រាស់ប្រាប់ថា *"ខ្ញុំធ្វើការនៅភ្នំពេញ"* នៅខែមករា រួចប្តូរថា *"ឥឡូវខ្ញុំផ្លាស់ទៅសៀមរាប"* នៅខែមិថុនា ការទាញយក Raw Logs ទាំងពីរមកដាក់ក្នុង Prompt នឹងធ្វើឱ្យ Agent ច្រឡំ!
4. **Privacy & Cross-User Leakage៖** ប្រវត្តិសន្ទនា និងការពិតផ្ទាល់ខ្លួនរបស់អ្នកប្រើប្រាស់ម្នាក់ ហាមដាច់ខាតលេចធ្លាយទៅអ្នកប្រើប្រាស់ផ្សេងទៀត។

**Context Engineering & Agentic Memory** ដោះស្រាយបញ្ហាទាំងនេះដោយរៀបចំអង្គចងចាំជាស្រទាប់ៗ ធ្វើការ **ចម្រាញ់ (Consolidate)**, **លុបជម្លោះ (Resolve)** និង **បង្រួមបរិបទ (Compact)** តាមថវិកា Tokens យ៉ាងតឹងរ៉ឹង។

### ២.១ ប្រភេទនៃ Agentic Memory ទាំង $4$ (Cognitive Memory Taxonomy)

| ស្រទាប់ Memory | ប្រភេទទិន្នន័យ | រចនាសម្ព័ន្ធផ្ទុក (Storage) | ឧទាហរណ៍ជាក់ស្តែងក្នុង AI Agent |
| :--- | :--- | :--- | :--- |
| **1. Working / Short-Term** | ស្ថានភាពកំពុងដំណើរការក្នុង $1$ Turn | In-Memory State / `deque(maxlen=K)` | Current goal, active tool args, last 6 messages |
| **2. Episodic Memory** | ព្រឹត្តិការណ៍ និងបទពិសោធន៍តាមពេលវេលា | Event Log + Timestamp + Vector Index | *"On Dec 12, agent fixed ERR-5012 using WAL mode."* |
| **3. Semantic Memory** | ការពិត ចំណង់ចំណូលចិត្ត និង Entity Facts | Fact Store (`subject, predicate, object`) + Graph/Vec | *"User prefers Khmer/English bilingual reports; timezone = UTC+7."* |
| **4. Procedural Memory** | របៀបធ្វើ ឬច្បាប់ជោគជ័យ (Skills) | Prompt Templates, Code Snippets, Playbooks | Verified SQL query pattern for `orders` table |

### ២.២ ស្ថាបត្យកម្ម MemGPT (Virtual Context) និង Mem0 (Fact Consolidation)

```text
  New Chat Turn / Tool Result
               │
               ▼
   [1. Candidate Fact Extractor]
               │
               ▼
   [2. Lookup Existing Memories (Scoped by tenant_id + user_id)]
               │
               ▼
   [3. Mem0 Consolidator Decision]
       ├── ADD    ──► Insert new active fact (version = 1)
       ├── UPDATE ──► Supersede stale value (version += 1, keep audit)
       ├── DELETE ──► Soft-delete (active = False, GDPR / correction)
       └── NOOP   ──► Duplicate / low-value -> skip write
```

#### ១. MemGPT / OS-Style Virtual Context Paging

យកគំនិតពី **Virtual Memory / OS Paging** (RAM vs. Disk)៖ Context Window របស់ LLM គឺជា **Main Context (RAM)** តូច ឯ Vector DB / SQL / Archive គឺជា **External Recall Storage (Disk)**។ Agent អាច **Page-In** ឯកសារចូល Context ពេលត្រូវការ និង **Page-Out / Evict** ព័ត៌មានចាស់ចេញ។

#### ២. Mem0-Style Extraction & Consolidation (`ADD` / `UPDATE` / `DELETE` / `NOOP`)

ជំនួសឱ្យការរក្សាទុក Raw Chat Turns ទាំងអស់ **Mem0 Pattern** ទាញយក **Atomic Facts** ពីការសន្ទនា រួចប្រៀបធៀបជាមួយ Existing Memories ដើម្បីសម្រេចចិត្ត $4$ ករណី៖

* **`ADD`៖** ជា Fact ថ្មីដែលមិនទាន់មាន។
* **`UPDATE`៖** ធ្វើបច្ចុប្បន្នភាព Fact ចាស់ដែលមាន Key/Subject ដូចគ្នា (រក្សា `version` និង `superseded_by` សម្រាប់ Audit)។
* **`DELETE`៖** លុប/បិទសុពលភាព Fact នៅពេលអ្នកប្រើប្រាស់បដិសេធ ឬស្នើសុំលុបទិន្នន័យ (GDPR / Privacy)។
* **`NOOP`៖** ស្ទួនគ្នា ឬគ្មានព័ត៌មានថ្មី — មិនបាច់សរសេរចូល Storage ទេ។

### ២.៣ Context Engineering & Context Compaction (Token Budget Allocation)

នៅក្នុង Production Agent ថវិកា Context Window ($B_{\text{ctx}}$) ត្រូវបានបែងចែកជា **Deterministic Budget Slots** (មិនមែនទុកឱ្យហូរលើសគ្មានព្រំដែនទេ)៖

$$
B_{\text{ctx}} = B_{\text{sys/prefix}} + B_{\text{memory}} + B_{\text{rag}} + B_{\text{history}} + B_{\text{reserve\_out}}
$$

1. **Prefix Caching Stability៖** រក្សា System Prompt + Tool Schemas + Static Policy នៅខាងដើម (**Static Prefix**) ដើម្បីទាញយក KV Cache Hit; ដាក់ Dynamic Turn Context / Timestamps នៅចុង។
2. **Tool Output Offloading៖** Raw API/SQL dumps វែងៗ ($> 2,000$ tokens) ត្រូវរក្សាទុកក្នុង Artifact Store (ភ្ជាប់ `artifact_id`) ហើយបញ្ចូលតែ Summary + Schema ខ្លីចូល Context។
3. **Compaction (Rolling Summary + Recent Tail)៖** រក្សា **Summary Checkpoint** នៃប្រវត្តិចាស់ + **Recent $K$ Turns** ដើម្បីរក្សាទាំងបរិបទរយៈពេលវែង និងភាពច្បាស់លាស់នៃជំហានចុងក្រោយ។
4. **Memory Retrieval Scoring (Generative Agents Formula)៖**

$$
\text{Score}(m) = w_{\text{rec}} \cdot \exp(-\lambda \cdot \Delta t_{\text{days}}) + w_{\text{imp}} \cdot \text{importance}(m) + w_{\text{rel}} \cdot \text{sim}(\mathbf{q}, \mathbf{m})
$$

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Mem0-Style Semantic Memory Consolidation + Conflict Resolution (Pydantic v2)

```python
from __future__ import annotations

import hashlib
import time
from typing import Literal
from pydantic import BaseModel, Field


class SemanticFact(BaseModel):
    fact_id: str
    tenant_id: str
    user_id: str
    subject: str
    predicate: str
    value: str
    importance: float = Field(default=0.7, ge=0.0, le=1.0)
    updated_at: float = Field(default_factory=time.time)
    active: bool = True
    version: int = 1


class ConsolidationAction(BaseModel):
    action: Literal["ADD", "UPDATE", "DELETE", "NOOP"]
    target_fact_id: str | None = None
    reason: str


class SemanticMemoryStore:
    """Tenant-isolated Semantic Memory with conflict detection & versioned updates."""

    def __init__(self) -> None:
        self._facts: dict[str, SemanticFact] = {}

    @staticmethod
    def _make_id(tenant_id: str, user_id: str, subject: str, predicate: str) -> str:
        raw = f"{tenant_id}:{user_id}:{subject.lower().strip()}:{predicate.lower().strip()}"
        return "fact_" + hashlib.sha256(raw.encode("utf-8")).hexdigest()[:12]

    def consolidate(
        self,
        tenant_id: str,
        user_id: str,
        subject: str,
        predicate: str,
        value: str,
        importance: float = 0.7,
        delete_requested: bool = False,
    ) -> tuple[ConsolidationAction, SemanticFact | None]:
        fid = self._make_id(tenant_id, user_id, subject, predicate)
        existing = self._facts.get(fid)

        if delete_requested:
            if existing and existing.active:
                existing.active = False
                existing.updated_at = time.time()
                return (
                    ConsolidationAction(action="DELETE", target_fact_id=fid, reason="User requested deletion"),
                    existing,
                )
            return ConsolidationAction(action="NOOP", target_fact_id=fid, reason="Nothing active to delete"), existing

        if existing is None or not existing.active:
            ver = (existing.version + 1) if existing else 1
            rec = SemanticFact(
                fact_id=fid,
                tenant_id=tenant_id,
                user_id=user_id,
                subject=subject.strip(),
                predicate=predicate.strip(),
                value=value.strip(),
                importance=importance,
                version=ver,
                active=True,
            )
            self._facts[fid] = rec
            return ConsolidationAction(action="ADD", target_fact_id=fid, reason="New active fact"), rec

        if existing.value.strip().lower() == value.strip().lower():
            existing.updated_at = time.time()
            existing.importance = max(existing.importance, importance)
            return ConsolidationAction(action="NOOP", target_fact_id=fid, reason="Duplicate fact"), existing

        existing.value = value.strip()
        existing.importance = max(existing.importance, importance)
        existing.version += 1
        existing.updated_at = time.time()
        return (
            ConsolidationAction(action="UPDATE", target_fact_id=fid, reason="Resolved conflict with newer value"),
            existing,
        )

    def get_active_facts(self, tenant_id: str, user_id: str) -> list[SemanticFact]:
        return [
            f for f in self._facts.values()
            if f.tenant_id == tenant_id and f.user_id == user_id and f.active
        ]


mem_store = SemanticMemoryStore()
print("=== ១. Mem0-Style Semantic Memory Consolidation ===")
for subj, pred, val, imp, req_del in [
    ("user", "city", "Phnom Penh", 0.7, False),
    ("user", "city", "Phnom Penh", 0.7, False),          # NOOP
    ("user", "city", "Siem Reap", 0.85, False),          # UPDATE (conflict resolved)
    ("user", "preferred_lang", "km", 0.9, False),        # ADD
    ("user", "city", "", 0.5, True),                     # DELETE
]:
    act, rec = mem_store.consolidate("acme", "u_42", subj, pred, val, imp, req_del)
    print(f"  {act.action:6} | {pred:14} -> {rec.value if rec else None} (v={rec.version if rec else 0}) | {act.reason}")

active_u42 = mem_store.get_active_facts("acme", "u_42")
active_other = mem_store.get_active_facts("acme", "u_99")
print(f"  Active facts for u_42: {[f'{f.predicate}={f.value}' for f in active_u42]}")
print(f"  Cross-user leak check (u_99): {len(active_other)} facts\n")
```

### ៣.២ Episodic + Procedural Memory ជាមួយ Recency/Importance/Relevance Scoring

```python
import math
from pydantic import BaseModel, Field


class EpisodicEntry(BaseModel):
    episode_id: str
    tenant_id: str
    user_id: str
    summary: str
    tags: list[str] = Field(default_factory=list)
    importance: float = Field(default=0.5, ge=0.0, le=1.0)
    age_days: float = Field(default=0.0, ge=0.0)


class ProceduralPlaybook(BaseModel):
    skill_id: str
    trigger_pattern: str
    steps_summary: str
    success_rate: float = Field(default=0.9, ge=0.0, le=1.0)


def score_episodic_memory(query: str, entry: EpisodicEntry, decay_lambda: float = 0.03) -> float:
    q_tokens = set(query.lower().split())
    e_tokens = set(entry.summary.lower().split()) | {t.lower() for t in entry.tags}
    relevance = len(q_tokens & e_tokens) / max(1, len(q_tokens))
    recency = math.exp(-decay_lambda * entry.age_days)
    return 0.45 * relevance + 0.30 * recency + 0.25 * entry.importance


episodes = [
    EpisodicEntry(
        episode_id="ep_1", tenant_id="acme", user_id="u_42",
        summary="Resolved ERR-5012 SQLite lock by enabling WAL mode",
        tags=["sqlite", "err-5012"], importance=0.95, age_days=2.0,
    ),
    EpisodicEntry(
        episode_id="ep_2", tenant_id="acme", user_id="u_42",
        summary="Discussed Q1 marketing slide deck colors",
        tags=["slides", "design"], importance=0.25, age_days=1.0,
    ),
    EpisodicEntry(
        episode_id="ep_3", tenant_id="acme", user_id="u_42",
        summary="Legacy SQLite lock workaround from 2024",
        tags=["sqlite", "legacy"], importance=0.40, age_days=180.0,
    ),
]

query_ep = "How did we fix sqlite err-5012 lock?"
ranked_ep = sorted(episodes, key=lambda e: score_episodic_memory(query_ep, e), reverse=True)
print("=== ២. Episodic Memory Scoring (Recency + Importance + Relevance) ===")
for ep in ranked_ep:
    print(f"  {ep.episode_id} | score={score_episodic_memory(query_ep, ep):.4f} | age={ep.age_days:5.1f}d | {ep.summary}")
```

### ៣.៣ Context Compaction Engine (Rolling Summary + Artifact Offloading + Token Budget)

```python
from typing import Literal
from pydantic import BaseModel


class TurnMessage(BaseModel):
    role: Literal["user", "assistant", "tool"]
    content: str
    artifact_ref: str | None = None


class CompactedContext(BaseModel):
    system_prefix: str
    semantic_block: str
    rolling_summary: str
    recent_turns: list[TurnMessage]
    estimated_tokens: int
    budget_tokens: int
    within_budget: bool


class ContextCompactor:
    """Compacts long conversations + offloads large tool outputs into a strict token budget."""

    def __init__(self, max_recent_turns: int = 4, chars_per_token: int = 4) -> None:
        self.max_recent_turns = max_recent_turns
        self.chars_per_token = chars_per_token
        self.artifact_store: dict[str, str] = {}
        self.rolling_summary: str = ""

    def offload_tool_output(self, artifact_id: str, raw_payload: str, short_preview: str) -> TurnMessage:
        self.artifact_store[artifact_id] = raw_payload
        return TurnMessage(
            role="tool",
            content=f"{short_preview} [Full payload offloaded: ref={artifact_id}, len={len(raw_payload)} chars]",
            artifact_ref=artifact_id,
        )

    def compact(
        self,
        system_prefix: str,
        active_facts: list[SemanticFact],
        all_turns: list[TurnMessage],
        budget_tokens: int = 600,
    ) -> CompactedContext:
        recent_turns = all_turns[-self.max_recent_turns :]
        older_turns = all_turns[: -self.max_recent_turns] if len(all_turns) > self.max_recent_turns else []

        if older_turns:
            highlights = "; ".join(f"{t.role}: {t.content[:60]}" for t in older_turns)
            self.rolling_summary = (self.rolling_summary + " | " + highlights).strip(" |")[-400:]

        semantic_block = "\n".join(f"- {f.subject}.{f.predicate} = {f.value}" for f in active_facts) or "- (none)"
        total_chars = (
            len(system_prefix)
            + len(semantic_block)
            + len(self.rolling_summary)
            + sum(len(t.content) for t in recent_turns)
        )
        est_tokens = max(1, total_chars // self.chars_per_token)

        # If over budget, drop oldest turns inside recent window while keeping at least 1
        trimmed_recent = list(recent_turns)
        while est_tokens > budget_tokens and len(trimmed_recent) > 1:
            trimmed_recent.pop(0)
            total_chars = (
                len(system_prefix)
                + len(semantic_block)
                + len(self.rolling_summary)
                + sum(len(t.content) for t in trimmed_recent)
            )
            est_tokens = max(1, total_chars // self.chars_per_token)

        return CompactedContext(
            system_prefix=system_prefix,
            semantic_block=semantic_block,
            rolling_summary=self.rolling_summary,
            recent_turns=trimmed_recent,
            estimated_tokens=est_tokens,
            budget_tokens=budget_tokens,
            within_budget=est_tokens <= budget_tokens,
        )


compactor = ContextCompactor(max_recent_turns=3)
raw_sql_dump = "SELECT * FROM orders ... " * 400
turns = [
    TurnMessage(role="user", content="Check Q1 orders for Kampong Chhnang."),
    compactor.offload_tool_output("art_sql_q1", raw_sql_dump, "SQL returned 1,240 rows; total=$84,210."),
    TurnMessage(role="assistant", content="Q1 total is $84,210 across 1,240 orders."),
    TurnMessage(role="user", content="Compare that with Q4 last year."),
    TurnMessage(role="assistant", content="Q4 was $71,500 (+17.8% YoY)."),
]

ctx = compactor.compact(
    system_prefix="You are a careful enterprise analyst. Ground every claim.",
    active_facts=active_u42,
    all_turns=turns,
    budget_tokens=400,
)
print("\n=== ៣. Context Compaction & Tool Offloading ===")
print(f"Offloaded artifacts : {list(compactor.artifact_store.keys())} (raw size={len(raw_sql_dump)} chars)")
print(f"Rolling summary     : {ctx.rolling_summary}")
print(f"Recent turns kept   : {len(ctx.recent_turns)}")
print(f"Tokens / Budget     : {ctx.estimated_tokens} / {ctx.budget_tokens} | Within budget: {ctx.within_budget}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Agentic Memory** ចែកជា **Working/Short-Term**, **Episodic**, **Semantic** និង **Procedural** — មិនគួរផ្ទុកទាំងអស់ក្នុង Context Window ឆៅតែមួយទេ។
* **Mem0-Style Consolidation** (`ADD`, `UPDATE`, `DELETE`, `NOOP`) ជាមួយ `tenant_id` Isolation ការពារ Stale Facts និង Cross-User Leakage។
* **Context Engineering** រក្សា **Static Prefix** សម្រាប់ Cache Stability, Offload Raw Tool Payloads ទៅ Artifact Store និង Compact ប្រវត្តិសន្ទនាតាម Token Budget។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការបង្កើន Context Window របស់ LLM ទៅ $1\text{M}$ Tokens **មិន** លុបបំបាត់តម្រូវការនៃ Agentic Memory និង Context Compaction?
2. ប្រៀបធៀប **Episodic Memory** និង **Semantic Memory** ដោយលើកឧទាហរណ៍ពី AI Agent ជំនួយការសរសេរកូដ។
3. ក្នុង `SemanticMemoryStore.consolidate()`, ហេតុអ្វីបានជាយើងរក្សា `version` និង `active=False` ជំនួសឱ្យការលុបចោលពី Database ទាំងស្រុង (Hard Delete)?
4. ហេតុអ្វីបានជាការដាក់ Dynamic Timestamp នៅដើម `system_prefix` បំផ្លាញ Prefix Caching?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Memory Conflict)៖** អ្នកប្រើប្រាស់សួរថា *"តើខ្ញុំរស់នៅទីណា?"* ហើយ Agent ឆ្លើយថា *"ភ្នំពេញ និងសៀមរាប"* ដោយសារ Facts ទាំងពីរត្រូវបាន `ADD` ដាច់គ្នាដោយគ្មាន `UPDATE` / Conflict Key។

* **សំណួរ៖** តើត្រូវកំណត់ Canonical Key (`subject` + `predicate`) យ៉ាងដូចម្តេចដើម្បីឱ្យការផ្លាស់ប្តូរទីលំនៅធ្វើ `UPDATE` ជំនួស `ADD`?

**ករណីទី ២ (Tool Output Context Bloat)៖** Tool ស្វែងរក Log ត្រឡប់ JSON $45,000$ តួអក្សរចូល `messages` ធ្វើឱ្យ `estimated_tokens` លើស Budget $3\times$។

* **សំណួរ៖** តើត្រូវប្រើ `offload_tool_output()` យ៉ាងដូចម្តេចដើម្បីរក្សា Auditability ខណៈកាត់បន្ថយ Context Tokens $> 90\%$?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Procedural Playbook Registry)៖** សរសេរអនុគមន៍ `select_playbook(task_query: str, playbooks: list[ProceduralPlaybook]) -> ProceduralPlaybook | None` ដែលជ្រើសរើស Playbook មាន `success_rate >= 0.8` និងពិន្ទុ Keyword Overlap ខ្ពស់បំផុត។
2. **លំហាត់ទី ២ (Deterministic Token Budget Enforcement)៖** ពង្រីក `ContextCompactor.compact()` ឱ្យកាត់ `rolling_summary` បន្ថែមប្រសិនបើ `recent_turns` នៅសល់តែ $1$ Turn ហើយ `estimated_tokens` នៅតែលើស `budget_tokens`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. Context Window ធំនៅតែជួប **Lost in the Middle / Context Rot**, **Quadratic Attention Cost/Latency** និង **Contradictory Facts** ដែលមិនត្រូវបានដោះស្រាយដោយការបន្ថែម Tokens ទទេឡើយ។
2. **Episodic** ចងចាំហេតុការណ៍ជាក់លាក់តាមពេលវេលា (ឧ. *"Yesterday `pytest` failed on `auth.py` due to expired fixture"*); **Semantic** ចងចាំការពិត/ចំណង់ចំណូលចិត្ត (ឧ. *"Project uses Ruff + strict mypy"*)។
3. រក្សា `version` និង Soft-Delete (`active=False`) ជួយឱ្យមាន **Audit Trail**, **Rollback / Time-Travel** និងការពារការបាត់បង់ភស្តុតាងពេលមាន Incident។
4. Prefix Caching ផ្គូផ្គង Tokens ពីដើមដល់ចុង; ការផ្លាស់ប្តូរ Prefix ធ្វើឱ្យ Cache Miss ទាំងស្រុង។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. ប្រើ Deterministic Key ផ្អែកលើ `(tenant_id, user_id, subject, predicate)` (ឧ. `user:city`) ដើម្បីឱ្យតម្លៃថ្មី triggers `UPDATE` និងកំណត់ Fact ចាស់ជា superseded។
2. រក្សា Raw Payload ក្នុង `artifact_store[artifact_id]` ហើយដាក់តែ Summary + `artifact_ref` ក្នុង `TurnMessage` ដើម្បីឱ្យ Agent អាចហៅ `fetch_artifact(artifact_id)` តែពេលចាំបាច់។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
def select_playbook(
    task_query: str, playbooks: list[ProceduralPlaybook], min_success: float = 0.8
) -> ProceduralPlaybook | None:
    q_words = set(task_query.lower().split())
    best: ProceduralPlaybook | None = None
    best_score = -1.0
    for pb in playbooks:
        if pb.success_rate < min_success:
            continue
        p_words = set(pb.trigger_pattern.lower().split())
        overlap = len(q_words & p_words)
        score = overlap + pb.success_rate
        if overlap > 0 and score > best_score:
            best_score = score
            best = pb
    return best


playbooks = [
    ProceduralPlaybook(
        skill_id="pb_sql_audit",
        trigger_pattern="sql revenue audit query",
        steps_summary="Check status='completed' and LIMIT",
        success_rate=0.96,
    ),
    ProceduralPlaybook(
        skill_id="pb_draft",
        trigger_pattern="sql revenue draft",
        steps_summary="Quick draft",
        success_rate=0.50,
    ),
]
chosen_pb = select_playbook("Run sql revenue audit for Q1", playbooks)
print("=== Lab 1: Procedural Playbook Selection ===")
print("Selected:", chosen_pb.skill_id if chosen_pb else None)
```