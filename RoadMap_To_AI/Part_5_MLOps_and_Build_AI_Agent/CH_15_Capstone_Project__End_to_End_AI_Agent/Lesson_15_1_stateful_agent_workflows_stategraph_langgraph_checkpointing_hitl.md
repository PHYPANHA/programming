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

### មេរៀនទី ១៥.១៖ ស្ថាបត្យកម្ម Stateful Agent Workflows ជាមួយក្រាហ្វស្ថានភាព (StateGraph / LangGraph៖ Nodes, Conditional Edges, Checkpointing និង Human-in-the-Loop Interrupts)

*(Stateful Agent Workflows with Cyclic State Graphs: State Reducers, Nodes, Conditional Edges, Durable Checkpointing, Time-Travel, and Human-in-the-Loop Interrupt/Resume)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **SQLite (`sqlite3`)**, **Standard Library (`typing`, `json`, `copy`)** *(និងគំរូ API ផ្លូវការនៃ **LangGraph**)*

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីមូលហេតុដែល Linear Chains (DAGs) និង Unconstrained `while` Loops មិនគ្រប់គ្រាន់** សម្រាប់ប្រព័ន្ធ Enterprise AI Agents និងមូលហេតុដែល **Cyclic State Graphs (LangGraph Paradigm)** ក្លាយជាស្តង់ដារឧស្សាហកម្មសម្រាប់ការគ្រប់គ្រងលំហូរការងារស្មុគស្មាញ។
2. **រចនាសមាសធាតុស្នូលទាំង $4$ នៃ Stateful Agent Graph** រួមមាន **Shared Typed State & Reducers** (`Annotated[list, operator.add]`), **Nodes** (Pure/Async State Updates), **Normal & Conditional Edges** និង **Cycle Guardrails (`recursion_limit`)**។
3. **អនុវត្ត Durable Execution ដោយប្រើ Checkpointing (`thread_id` + SQLite/Postgres Persistence)** ដើម្បីគាំទ្រការស្តារប្រព័ន្ធឡើងវិញពេលដាច់ភ្លើង (**Fault Recovery**), ការបង្វិលពេលវេលាជួសជុលកំហុស (**Time-Travel Debugging**) និង **Human-in-the-Loop (HITL) Interrupt-and-Resume**។
4. **សរសេរកូដ Python កម្រិតផលិតកម្ម** ដើម្បីកសាង **Mini Stateful Graph Engine (`MiniStateGraph` + `SQLiteCheckpointer`)** ដែលដំណើរការដូច LangGraph ពិតប្រាកដ ព្រមទាំងអនុវត្តលំហូរការងារ **Enterprise Expense Approval Agent** ដែលមាន Self-Correction Loop និង HITL Pause/Resume។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងជំពូកទី ១៣ និង ១៤ យើងបានកសាង ReAct Agent ដោយប្រើ `for step in range(max_steps):` និងបំពង់ Advanced RAG។ ប៉ុន្តែនៅពេលវិស្វករត្រូវកសាងប្រព័ន្ធ AI Agent កម្រិតសហគ្រាសពិតប្រាកដ (ដូចជា ប្រព័ន្ធអនុម័តការចំណាយហិរញ្ញវត្ថុ, Coding Agent ដែលសរសេរកូដ $\to$ រត់ `pytest` $\to$ កែ Bug វិលជុំ, ឬ Customer Support Agent ដែលត្រូវផ្អាករង់ចាំមនុស្សអនុម័ត $2$ ម៉ោងក្រោយ) យើងជួបបញ្ហាស្ថាបត្យកម្មធំៗចំនួន $3$៖

1. **Linear Chains (DAGs — Directed Acyclic Graphs) គ្មានរង្វិលជុំ៖** លំហូរ `A -> B -> C` មិនអាចត្រឡប់ក្រោយទៅកែលម្អកូដ ឬស្វែងរកទិន្នន័យបន្ថែមពេលលទ្ធផលមិនទាន់គ្រប់គ្រាន់បានទេ។
2. **Pure Autonomous `while` Loops ពិបាកគ្រប់គ្រង (Unpredictable)៖** ការប្រគល់សិទ្ធិ $100\%$ ឱ្យ LLM រត់ក្នុង Loop ធម្មតាងាយបាត់បង់ការគ្រប់គ្រង ពិបាកសរសេរ Unit Tests និងពិបាកផ្អាករង់ចាំការអនុម័តពីមនុស្ស។
3. **Ephemeral In-Memory State (ងាយបាត់ស្ថានភាពពេល Server Restart)៖** ប្រសិនបើ Agent ត្រូវរង់ចាំប្រធានផ្នែកចុចអនុម័តការផ្ទេរប្រាក់នៅថ្ងៃស្អែក ហើយ Server Restart នៅពាក់កណ្តាលអធ្រាត្រ នោះអថេរក្នុង RAM ទាំងអស់នឹងបាត់បង់អស់រលីង!

**Stateful Cyclic Graphs (ដូចជា LangGraph)** ដោះស្រាយបញ្ហាទាំង $3$ នេះដោយបំប្លែង AI Agent ទៅជា **Finite State Machine (FSM) ដែលមានអង្គចងចាំស្ថិតស្ថេរលើ Database (Durable Checkpointed Graph)**!

### ២.១ ស្ថាបត្យកម្ម StateGraph៖ State, Reducers, Nodes និង Conditional Edges

```text
                            +-----------+
                            |   START   |
                            +-----+-----+
                                  |
                                  v
                         [Node 1: parse_request]
                                  |
                                  v
                         [Node 2: check_policy]
                                  |
                         (Conditional Edge Router)
                 +----------------+----------------+
                 v (needs_fix)    v (auto_ok)      v (high_value >= $500)
          [Node 3: fix_draft]     |       ===========================
                 |                |       |   HITL INTERRUPT PAUSE! |
                 +--(Cycle Back)--+       | Save State to SQLite DB |
                                  |       =============+=============
                                  |                    | (Resume after Human Approval!)
                                  v                    v
                         [Node 4: execute_payout] <----+
                                  |
                                  v
                            +-----------+
                            |    END    |
                            +-----------+
```

#### សមាសធាតុគ្រឹះទាំង $4$ នៃ StateGraph

1. **Shared Typed State ($\mathcal{S}$)៖** ជារចនាសម្ព័ន្ធទិន្នន័យកណ្តាល (`TypedDict` ឬ `Pydantic BaseModel`) ដែលហូរឆ្លងកាត់គ្រប់ Nodes ទាំងអស់។ Node នីមួយៗអានស្ថានភាពបច្ចុប្បន្ន $s_t \in \mathcal{S}$ រួចត្រឡប់តែ **Partial Update ($\Delta s_t$)** ប៉ុណ្ណោះ!
2. **State Reducers (ច្បាប់បូកបញ្ចូលស្ថានភាព — ការពារការសរសេរជាន់!)៖**
   នៅពេល Node ត្រឡប់ Partial Update $\Delta s_t$ ប្រព័ន្ធត្រូវដឹងថាត្រូវ **ជំនួសតម្លៃចាស់ (Overwrite)** ឬ **បន្ថែមបន្តពីក្រោយ (Append)**៖
   * *Default (Overwrite):* សម្រាប់វាលស្កាលែ ដូចជា `status = "APPROVED"`, `retry_count = 2` $\implies s_{t+1}[k] = \Delta s_t[k]$។
   * *List Append Reducer (`Annotated[list[str], operator.add]`):* សម្រាប់ប្រវត្តិសារ `messages` ឬ `audit_logs` $\implies s_{t+1}[k] = s_t[k] + \Delta s_t[k]$!
3. **Nodes ($V$)៖** អនុគមន៍ Python (Synchronous ឬ Async) ដែលធ្វើភារកិច្ចឯកទេសតែ $1$ (ឧ. ហៅ LLM, ហៅ RAG Tool, ផ្ទៀងផ្ទាត់គោលការណ៍ ឬសរសេរចូល SQL)។
4. **Edges & Conditional Edges ($E$)៖**
   * **Normal Edge ($u \to v$)៖** បន្តពី Node $u$ ទៅ Node $v$ ជានិច្ច។
   * **Conditional Edge ($u \xrightarrow{r(s)} \{v_1, v_2, \dots\}$)៖** ហៅ Router Function $r(s)$ ដើម្បីសម្រេចចិត្តថាជំហានបន្ទាប់ត្រូវដើរទៅ Node ណា (រួមទាំងការវិលជុំត្រឡប់ក្រោយ **Cycle** ដើម្បីកែកំហុស ឬបញ្ចប់ត្រង់ `END`)!
   * **Cycle Guardrail (`recursion_limit`)៖** កំណត់ចំនួន Supersteps អតិបរមា (ឧ. `recursion_limit = 10` ដល់ $25$) ដើម្បីការពារ **Infinite Graph Cycles**។

### ២.២ Durable Execution៖ Checkpointing (`thread_id`), Time-Travel និង HITL Interrupts

លក្ខណៈពិសេសដ៏មានអានុភាពបំផុតនៃ Stateful Graph (LangGraph) លើសពី Python Loop ធម្មតា គឺ **Persistence Layer (Checkpointer)**៖

1. **Superstep Checkpointing តាម `thread_id`៖**
   រៀងរាល់ពេល Node មួយដំណើរការចប់ ប្រព័ន្ធរក្សាទុក **State Snapshot (`checkpoint_id`, `thread_id`, `step_num`, `next_node`, `state_json`)** ចូលក្នុងមូលដ្ឋានទិន្នន័យ (SQLite / PostgreSQL / Redis)។
2. **Fault Recovery (ការស្តារប្រព័ន្ធពេលគាំង)៖**
   ប្រសិនបើដាច់អ៊ីនធឺណិត ឬ LLM API ជួប Error នៅជំហានទី $4$ ក្នុងចំណោម $5$ ជំហាន ប្រព័ន្ធអាច **Resume ពី Checkpoint ទី $3$** ដោយមិនបាច់រត់ជំហានទី $1$–$3$ ឡើងវិញ (សន្សំទាំងលុយ និងពេលវេលា!)។
3. **Human-in-the-Loop (HITL) Interrupt-and-Resume (`interrupt_before`)៖**
   * វិស្វករកំណត់ `interrupt_before=["execute_payout"]`។
   * នៅពេលក្រាហ្វដើរមកដល់មាត់ទ្វារ `execute_payout` ប្រព័ន្ធ **ផ្អាកដំណើរការដោយស្វ័យប្រវត្តិ (`PAUSED_HITL`)**, រក្សាទុក State ចូល SQLite/Postgres ហើយដោះលែង CPU/RAM ទាំងស្រុង!
   * រយៈពេល $5$ នាទី ឬ $2$ ថ្ងៃក្រោយ នៅពេលអ្នកគ្រប់គ្រងពិនិត្យមើល State ហើយចុច **"Approve"** (ឬកែតួលេខក្នុង State ជាមុន!) ប្រព័ន្ធផ្ទុក Checkpoint តាម `thread_id` មកវិញ ហើយ **បន្តដំណើរការ (Resume)** ពី Node `execute_payout` ភ្លាមៗ!
4. **Time-Travel Debugging (Branching History)៖**
   ដោយសារគ្រប់ជំហានត្រូវបានកត់ត្រាជា Immutable Checkpoints វិស្វករអាច **ត្រឡប់ទៅ `checkpoint_id` ចាស់ណាមួយ**, កែប្រែ State ឬ Prompt រួចរត់សាកល្បងផ្លូវថ្មី (Fork) ដើម្បី Debug កំហុស Agent ដោយមិនចាំបាច់ចាប់ផ្តើមពីសូន្យ!

### ២.៣ តារាងប្រៀបធៀបស្ថាបត្យកម្ម Orchestration ទាំង $3$

| លក្ខណៈវិនិច្ឆ័យ | Linear Chain (DAG) | Raw ReAct `while` Loop | Stateful Cyclic Graph (LangGraph) |
| :--- | :--- | :--- | :--- |
| **គាំទ្ររង្វិលជុំកែលម្អខ្លួនឯង (Cycles)** | ទេ | បាទ/ចាស | **បាទ/ចាស (មាន `recursion_limit`)** |
| **ការគ្រប់គ្រងផ្លូវលំហូរ (Determinism)** | ខ្ពស់ ($100\%$ ថេរ) | ទាប (LLM គ្រប់គ្រងទាំងស្រុង) | **ខ្ពស់ + បត់បែន (Hybrid Control)** |
| **Durable Checkpointing & Crash Recovery** | ពិបាកសរសេរដោយដៃ | ពិបាកខ្លាំង | **ស្រាប់ក្នុងស្ថាបត្យកម្ម (`thread_id`)** |
| **Async HITL Pause / Resume (រង់ចាំច្រើនម៉ោង)** | ទេ | ទេ (Block Process) | **បាទ/ចាស (`interrupt_before`)** |
| **Time-Travel Debugging** | ទេ | ទេ | **បាទ/ចាស (Replay ពី Checkpoint ណាក៏បាន)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការកសាង `SQLiteCheckpointer` និង `MiniStateGraph` Engine (ស្តង់ដារ LangGraph ពីសូន្យ!)

កូដខាងក្រោមដំណើរការបានផ្ទាល់ $100\%$ ដោយប្រើ Python 3.10+, `sqlite3` និង `pydantic` ដោយអនុវត្តគ្រប់យន្តការស្នូលរបស់ LangGraph (**State Reducers**, **Conditional Edges**, **`recursion_limit`**, **SQLite Persistence**, **HITL `interrupt_before` / `resume`** និង **Time-Travel History**)៖

```python
import copy
import json
import sqlite3
from typing import Any, Callable, Literal
from pydantic import BaseModel

START = "__start__"
END = "__end__"


# ==============================================================================
# ១. SQLite Durable Checkpointer (រក្សាទុក State Snapshots តាម thread_id & step)
# ==============================================================================
class CheckpointRecord(BaseModel):
    checkpoint_id: int
    thread_id: str
    step_num: int
    next_node: str
    status: Literal["RUNNING", "PAUSED_HITL", "COMPLETED"]
    state: dict[str, Any]


class SQLiteCheckpointer:
    def __init__(self, db_path: str = ":memory:") -> None:
        self.conn = sqlite3.connect(db_path)
        with self.conn:
            self.conn.execute("""
                CREATE TABLE IF NOT EXISTS checkpoints (
                    checkpoint_id INTEGER PRIMARY KEY AUTOINCREMENT,
                    thread_id TEXT NOT NULL,
                    step_num INTEGER NOT NULL,
                    next_node TEXT NOT NULL,
                    status TEXT NOT NULL,
                    state_json TEXT NOT NULL
                )
            """)

    def save(self, thread_id: str, step_num: int, next_node: str, status: str, state: dict[str, Any]) -> int:
        with self.conn:
            cur = self.conn.execute(
                "INSERT INTO checkpoints (thread_id, step_num, next_node, status, state_json) VALUES (?, ?, ?, ?, ?)",
                (thread_id, step_num, next_node, status, json.dumps(state, ensure_ascii=False)),
            )
            return int(cur.lastrowid)

    def get_latest(self, thread_id: str) -> CheckpointRecord | None:
        row = self.conn.execute(
            "SELECT checkpoint_id, thread_id, step_num, next_node, status, state_json "
            "FROM checkpoints WHERE thread_id = ? ORDER BY checkpoint_id DESC LIMIT 1",
            (thread_id,),
        ).fetchone()
        if row is None:
            return None
        return CheckpointRecord(
            checkpoint_id=row[0], thread_id=row[1], step_num=row[2],
            next_node=row[3], status=row[4], state=json.loads(row[5]),
        )

    def get_history(self, thread_id: str) -> list[CheckpointRecord]:
        rows = self.conn.execute(
            "SELECT checkpoint_id, thread_id, step_num, next_node, status, state_json "
            "FROM checkpoints WHERE thread_id = ? ORDER BY checkpoint_id ASC",
            (thread_id,),
        ).fetchall()
        return [
            CheckpointRecord(
                checkpoint_id=r[0], thread_id=r[1], step_num=r[2],
                next_node=r[3], status=r[4], state=json.loads(r[5]),
            )
            for r in rows
        ]


# ==============================================================================
# ២. MiniStateGraph Engine (Nodes, Edges, Conditional Edges, Reducers & HITL)
# ==============================================================================
class MiniStateGraph:
    def __init__(self, append_fields: set[str] | None = None) -> None:
        # append_fields ដើរតួជា State Reducer (ឧ. operator.add សម្រាប់ messages / logs)
        self.append_fields: set[str] = append_fields or set()
        self.nodes: dict[str, Callable[[dict[str, Any]], dict[str, Any]]] = {}
        self.edges: dict[str, str] = {}
        self.cond_edges: dict[str, tuple[Callable[[dict[str, Any]], str], dict[str, str]]] = {}

    def add_node(self, name: str, fn: Callable[[dict[str, Any]], dict[str, Any]]) -> None:
        self.nodes[name] = fn

    def add_edge(self, src: str, dst: str) -> None:
        self.edges[src] = dst

    def add_conditional_edges(
        self, src: str, router_fn: Callable[[dict[str, Any]], str], path_map: dict[str, str]
    ) -> None:
        self.cond_edges[src] = (router_fn, path_map)

    def _merge_state(self, current: dict[str, Any], delta: dict[str, Any]) -> dict[str, Any]:
        merged = copy.deepcopy(current)
        for k, v in delta.items():
            if k in self.append_fields and isinstance(merged.get(k), list) and isinstance(v, list):
                merged[k] = merged[k] + v  # Reducer: Append មិនសរសេរជាន់ប្រវត្តិចាស់!
            else:
                merged[k] = v              # Default: Overwrite
        return merged

    def compile(
        self,
        checkpointer: SQLiteCheckpointer,
        interrupt_before: list[str] | None = None,
        recursion_limit: int = 10,
    ) -> "CompiledGraph":
        return CompiledGraph(self, checkpointer, set(interrupt_before or []), recursion_limit)


class CompiledGraph:
    def __init__(
        self,
        graph: MiniStateGraph,
        checkpointer: SQLiteCheckpointer,
        interrupt_before: set[str],
        recursion_limit: int,
    ) -> None:
        self.g = graph
        self.cp = checkpointer
        self.interrupt_before = interrupt_before
        self.recursion_limit = recursion_limit

    def _next_node(self, curr: str, state: dict[str, Any]) -> str:
        if curr in self.g.cond_edges:
            router_fn, path_map = self.g.cond_edges[curr]
            branch_key = router_fn(state)
            if branch_key not in path_map:
                raise KeyError(f"Router returned unknown branch '{branch_key}' from node '{curr}'")
            return path_map[branch_key]
        return self.g.edges.get(curr, END)

    def _run_loop(
        self,
        thread_id: str,
        state: dict[str, Any],
        next_node: str,
        start_step: int,
        skip_interrupt_once: bool = False,
    ) -> CheckpointRecord:
        curr_node = next_node
        step = start_step
        first_iter = True

        while curr_node != END:
            if step >= self.recursion_limit:
                raise RecursionError(f"Graph exceeded recursion_limit={self.recursion_limit} on thread '{thread_id}'!")

            # ត្រួតពិនិត្យ HITL Interrupt មុនពេលដំណើរការ Sensitive Node!
            if curr_node in self.interrupt_before and not (first_iter and skip_interrupt_once):
                self.cp.save(thread_id, step, curr_node, "PAUSED_HITL", state)
                latest = self.cp.get_latest(thread_id)
                assert latest is not None
                return latest  # ផ្អាករង់ចាំការអនុម័តពីមនុស្ស!

            first_iter = False
            delta = self.g.nodes[curr_node](state)
            state = self.g._merge_state(state, delta)
            step += 1
            curr_node = self._next_node(curr_node, state)
            status = "COMPLETED" if curr_node == END else "RUNNING"
            self.cp.save(thread_id, step, curr_node, status, state)

        latest = self.cp.get_latest(thread_id)
        assert latest is not None
        return latest

    def invoke(self, initial_state: dict[str, Any], thread_id: str) -> CheckpointRecord:
        entry = self.g.edges[START]
        self.cp.save(thread_id, 0, entry, "RUNNING", initial_state)
        return self._run_loop(thread_id, initial_state, entry, start_step=0)

    def resume(self, thread_id: str, state_patch: dict[str, Any] | None = None) -> CheckpointRecord:
        """បន្តដំណើរការក្រាហ្វពី Checkpoint ដែលបានផ្អាក (HITL Approval / State Edit)។"""
        latest = self.cp.get_latest(thread_id)
        if latest is None or latest.status != "PAUSED_HITL":
            raise ValueError(f"Thread '{thread_id}' is not paused for HITL.")
        updated_state = self.g._merge_state(latest.state, state_patch or {})
        return self._run_loop(thread_id, updated_state, latest.next_node, latest.step_num, skip_interrupt_once=True)
```

### ៣.២ ការអនុវត្តជាក់ស្តែង៖ Enterprise Expense Approval Agent (Self-Correction Cycle + SQLite HITL Pause/Resume)

```python
# ==============================================================================
# ៣. កំណត់ Nodes & Conditional Routers សម្រាប់ Enterprise Expense Agent
# ==============================================================================
def node_validate_receipt(state: dict[str, Any]) -> dict[str, Any]:
    """ផ្ទៀងផ្ទាត់វិក្កយបត្រ៖ បើគ្មាន receipt_code ត្រូវចូល Cycle កែសម្រួលដោយស្វ័យប្រវត្តិ។"""
    if not state.get("receipt_code"):
        return {
            "is_valid": False,
            "audit_logs": [f"validate_receipt: Missing receipt_code (attempt {state['fix_attempts'] + 1})"],
        }
    return {
        "is_valid": True,
        "audit_logs": [f"validate_receipt: Verified receipt '{state['receipt_code']}' for ${state['amount_usd']:.2f}"],
    }


def node_auto_enrich_receipt(state: dict[str, Any]) -> dict[str, Any]:
    """Self-Correction Node: ទាញលេខវិក្កយបត្រពី ERP ដោយស្វ័យប្រវត្តិ រួចវិលត្រឡប់ទៅផ្ទៀងផ្ទាត់ម្តងទៀត!"""
    return {
        "receipt_code": f"RCP-2026-{state['employee_id']}",
        "fix_attempts": state["fix_attempts"] + 1,
        "audit_logs": ["auto_enrich_receipt: Fetched missing receipt_code from ERP system"],
    }


def node_execute_payout(state: dict[str, Any]) -> dict[str, Any]:
    """Sensitive Node (ត្រូវការ HITL Interrupt បើ amount_usd >= $500 ឬមិនទាន់មាន approval)!"""
    if state.get("manager_approved") is False:
        return {
            "payout_status": "REJECTED_BY_MANAGER",
            "audit_logs": ["execute_payout: Payout cancelled by manager decision"],
        }
    return {
        "payout_status": "PAID",
        "audit_logs": [f"execute_payout: Transferred ${state['amount_usd']:.2f} to {state['employee_id']}"],
    }


def route_after_validation(state: dict[str, Any]) -> str:
    if not state["is_valid"]:
        return "enrich" if state["fix_attempts"] < 2 else "reject"
    return "payout"


# ៤. ផ្គុំក្រាហ្វ និង Compile ជាមួយ SQLiteCheckpointer + HITL interrupt_before=["execute_payout"]
builder = MiniStateGraph(append_fields={"audit_logs"})
builder.add_node("validate_receipt", node_validate_receipt)
builder.add_node("auto_enrich_receipt", node_auto_enrich_receipt)
builder.add_node("execute_payout", node_execute_payout)

builder.add_edge(START, "validate_receipt")
builder.add_conditional_edges(
    "validate_receipt",
    route_after_validation,
    {"enrich": "auto_enrich_receipt", "payout": "execute_payout", "reject": END},
)
builder.add_edge("auto_enrich_receipt", "validate_receipt")  # Cyclic Self-Correction Edge!
builder.add_edge("execute_payout", END)

checkpointer = SQLiteCheckpointer(":memory:")
app = builder.compile(checkpointer=checkpointer, interrupt_before=["execute_payout"], recursion_limit=10)

# --- ដំណើរការករណីជាក់ស្តែង (Thread 'exp-001': គ្មាន receipt_code + ចំណាយ $850 -> Auto-Fix Cycle -> Pause HITL!) ---
init_state = {
    "employee_id": "EMP-42",
    "amount_usd": 850.0,
    "receipt_code": "",
    "fix_attempts": 0,
    "is_valid": False,
    "manager_approved": None,
    "payout_status": "PENDING",
    "audit_logs": ["START: Expense request submitted"],
}

print("=== ដំណាក់កាលទី ១៖ Invoke Graph (Self-Correction Cycle -> Pauses at HITL!) ===")
paused_ckpt = app.invoke(init_state, thread_id="exp-001")
print(f"  Status    : {paused_ckpt.status} | Paused Before Node: '{paused_ckpt.next_node}' (Step {paused_ckpt.step_num})")
print(f"  State Now : receipt_code='{paused_ckpt.state['receipt_code']}', payout_status='{paused_ckpt.state['payout_status']}'")

print("\n=== ដំណាក់កាលទី ២៖ Human Manager Approves -> Resume Thread 'exp-001' ===")
final_ckpt = app.resume(thread_id="exp-001", state_patch={"manager_approved": True})
print(f"  Status    : {final_ckpt.status} | Payout: {final_ckpt.state['payout_status']}")
print("  Audit Trail (Accumulated via State Reducer):")
for log in final_ckpt.state["audit_logs"]:
    print(f"    - {log}")

print("\n=== ដំណាក់កាលទី ៣៖ Durable SQLite Checkpoints History (Time-Travel Audit) ===")
for rec in checkpointer.get_history("exp-001"):
    print(f"  ckpt#{rec.checkpoint_id} | step={rec.step_num} | status={rec.status:11} | next={rec.next_node}")
```

### ៣.៣ គំរូ API ផ្លូវការនៃ LangGraph ក្នុង Production (`pip install langgraph`)

កូដ `MiniStateGraph` ខាងលើគឺជាការបកស្រាយផ្ទៃក្នុងនៃ API ផ្លូវការរបស់ **LangGraph**៖

```python
# គំរូកូដ LangGraph ផ្លូវការ (ស៊ីគ្នា ១០០% ជាមួយ MiniStateGraph ខាងលើ!)
# import operator
# from typing import Annotated, TypedDict
# from langgraph.graph import StateGraph, START, END
# from langgraph.checkpoint.memory import MemorySaver  # ឬ SqliteSaver / PostgresSaver
#
# class ExpenseState(TypedDict):
#     employee_id: str
#     amount_usd: float
#     audit_logs: Annotated[list[str], operator.add]   # State Reducer (Append!)
#
# graph = StateGraph(ExpenseState)
# graph.add_node("validate_receipt", node_validate_receipt)
# graph.add_node("execute_payout", node_execute_payout)
# graph.add_edge(START, "validate_receipt")
# graph.add_edge("validate_receipt", "execute_payout")
# graph.add_edge("execute_payout", END)
#
# app = graph.compile(checkpointer=MemorySaver(), interrupt_before=["execute_payout"])
# config = {"configurable": {"thread_id": "exp-001"}}
# app.invoke(init_state, config=config)     # ផ្អាកមុន execute_payout!
# app.invoke(None, config=config)           # បន្តដំណើរការក្រោយមនុស្សអនុម័ត!
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Stateful Cyclic Graphs (StateGraph / LangGraph)** រួមបញ្ចូលភាពប្រាកដប្រជានៃ Workflows ជាមួយភាពបត់បែននៃ Autonomous Agents (Cycles + Conditional Routing + `recursion_limit`)។
* **State Reducers** (`Annotated[list, operator.add]`) ការពារកុំឱ្យ Node ថ្មីសរសេរជាន់លុបប្រវត្តិសារ (`messages`) ឬ `audit_logs` ចាស់ចោល។
* **Checkpointing (`thread_id` + SQLite/Postgres)** ផ្តល់ **Durable Execution** ដែលអនុញ្ញាតឱ្យប្រព័ន្ធស្តារឡើងវិញក្រោយគាំង (**Fault Recovery**), បង្វិលប្រវត្តិ (**Time-Travel Debugging**) និងផ្អាករង់ចាំមនុស្សអនុម័ត (**HITL `interrupt_before` / `resume`**) ដោយមិនបិទគាំង Server Process ឡើយ!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង **DAG (Directed Acyclic Graph)** និង **Cyclic StateGraph**។ លើកឧទាហរណ៍លំហូរការងារ AI Agent ចំនួន $2$ ដែលទាមទារ **Cycle** (មិនអាចសរសេរជា DAG បានទេ)។
2. តើ **State Reducer** (ឧ. `Annotated[list[str], operator.add]` ក្នុង LangGraph ឬ `append_fields` ក្នុង `MiniStateGraph`) មានតួនាទីអ្វី? តើនឹងមានអ្វីកើតឡើងចំពោះប្រវត្តិសន្ទនា `messages` ប្រសិនបើភ្លេចកំណត់ Reducer?
3. ហេតុអ្វីបានជាការប្រើ **`interrupt_before` + Database Checkpointer (`SQLite`/`Postgres`)** ប្រសើរជាងការប្រើ Python `input("Approve? [y/n]: ")` នៅក្នុង Production Web Server / API?
4. តើ **Time-Travel Debugging** ក្នុង LangGraph ដំណើរការយ៉ាងដូចម្តេច ហើយវាជួយវិស្វករ AI ជួសជុលកំហុស Multi-Step Agent បានលឿនជាងមុនដោយរបៀបណា?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Missing State Reducer លុបប្រវត្តិសន្ទនាចាស់ចោល!)៖** និស្សិតម្នាក់បង្កើត `MiniStateGraph()` ដោយ **ភ្លេចដាក់ `append_fields={"audit_logs"}`** (ឬក្នុង LangGraph សរសេរ `messages: list[str]` ដោយគ្មាន `Annotated[list[str], operator.add]`)។ នៅពេល Node ទី $3$ ត្រឡប់ `{"audit_logs": ["Step 3 done"]}` នោះប្រវត្តិពី Step 1 និង Step 2 បាត់អស់រលីង សល់តែ `["Step 3 done"]`!

* **សំណួរ៖** ហេតុអ្វីបានជាប្រវត្តិ Step 1 និង Step 2 ត្រូវបានលុបបាត់? ចូរបង្ហាញវិធីកែសម្រួលទាំងក្នុង `MiniStateGraph` និងក្នុង `LangGraph` (`TypedDict`)។

**ករណីទី ២ (Infinite Cycle Crash ដោយសារលក្ខខណ្ឌចេញមិនគ្រប់គ្រាន់!)៖** វិស្វករម្នាក់សរសេរ Conditional Router ក្នុង Coding Agent Graph៖ `return "fix_code" if not state["tests_passed"] else "done"` ដោយ **ភ្លេចត្រួតពិនិត្យ `state["retry_count"] < 3`**។ នៅពេល Bug មួយពិបាកពេកដែល LLM កែមិនត្រូវ ក្រាហ្វវិលជុំគ្មានទីបញ្ចប់រហូតលោត `RecursionError` (និងចំណាយ API Tokens អស់ច្រើន)!

* **សំណួរ៖** តើត្រូវការពារបញ្ហា Infinite Cycle នៅកម្រិត $2$ ជាន់ (**Router Level** និង **Graph Compile Level**) យ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Conditional HITL៖ អនុម័តស្វ័យប្រវត្តិបើ $< \$500$ និង Pause HITL តែបើ $\ge \$500$!)៖**
   * កែសម្រួល Expense Graph (ផ្នែក ៣.២) ដោយបន្ថែម Node ថ្មីឈ្មោះ `auto_payout` (សម្រាប់ចំណាយតូច $< \$500$ មិនបាច់រង់ចាំមនុស្ស!) និងទុក `execute_payout` (មាន `interrupt_before=["execute_payout"]`) សម្រាប់តែចំណាយធំ $\ge \$500$។
   * កែសម្រួល `route_after_validation` ឱ្យបញ្ជូនទៅ `"auto_payout"` បើ `amount_usd < 500` និង `"hitl_payout"` បើ `amount_usd >= 500` រួចសាកល្បងលើ Thread ២ (`exp-small` $\$120 \to$ `COMPLETED` ភ្លាមៗ និង `exp-large` $\$900 \to$ `PAUSED_HITL`)!
2. **លំហាត់ទី ២ (Time-Travel Forking ពី `SQLiteCheckpointer`)៖**
   * បន្ថែម Method `fork_from_checkpoint(self, source_ckpt_id: int, new_thread_id: str, state_patch: dict) -> CheckpointRecord` ទៅក្នុង `CompiledGraph` ដែលផ្ទុក State ពី `checkpoint_id` ចាស់ណាមួយ កែប្រែតម្លៃ (ឧ. ប្តូរ `manager_approved=False` ដើម្បីសាកល្បងសេណារីយ៉ូប្រធានបដិសេធ!) រួចរត់បន្តក្រោម `new_thread_id` ថ្មី ដោយមិនបំផ្លាញប្រវត្តិនៃ Thread ដើម!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. **DAG** អនុញ្ញាតឱ្យលំហូរដើរទៅមុខតែម្ខាង (គ្មានវដ្តត្រឡប់ក្រោយ) ចំណែក **Cyclic StateGraph** អនុញ្ញាតឱ្យមានរង្វិលជុំត្រឡប់ក្រោយតាមលក្ខខណ្ឌ។ ឧទាហរណ៍ $2$៖ (១) **Coding Agent** (`write_code -> run_pytest -> [fail] -> fix_code -> run_pytest`) និង (២) **Self-RAG** (`retrieve -> generate -> hallucination_check -> [fail] -> rewrite_query -> retrieve`)។
2. **State Reducer** កំណត់របៀបបូកបញ្ចូល Partial Update ថ្មីចូល State ចាស់ (ឧ. Append បន្តពីក្រោយជំនួសឱ្យ Overwrite)។ បើភ្លេច Reducer ប្រព័ន្ធនឹងប្រើ Default Overwrite ធ្វើឱ្យរាល់ Node ថ្មីសរសេរជាន់លុបប្រវត្តិសន្ទនាចាស់ៗចោលទាំងអស់។
3. `input()` បិទគាំង (Block) Python Worker Process និងរក្សា State តែក្នុង RAM — បើអ្នកប្រើប្រាស់ $1,000$ នាក់រង់ចាំការអនុម័តព្រមគ្នា ឬ Server Restart កម្មវិធីនឹងគាំងនិងបាត់ទិន្នន័យទាំងអស់! ផ្ទុយទៅវិញ **`interrupt_before` + Database Checkpointer** រក្សាទុក State លើ Disk/SQL ហើយដោះលែង Worker ភ្លាមៗ រហូតដល់មាន Webhook/API Call មក Resume (ទោះរយៈពេលប៉ុន្មានថ្ងៃក្រោយក៏ដោយ)។
4. ដោយសារ Checkpointer រក្សាទុក Snapshot នៃគ្រប់ជំហាន វិស្វករអាចផ្ទុក State ត្រង់ Step ទី $3$ (មុនជំហានដែល Agent ធ្វើខុស) កែ Prompt ឬ Tool Output ហើយរត់សាកល្បងឡើងវិញពី Step ទី $3$ ដោយមិនចាំបាច់រត់ Step ទី $1$–$2$ ឡើងវិញទេ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Missing Reducer)៖** តាមលំនាំដើម Key ក្នុង Dictionary ត្រូវបាន Overwrite។
   * ក្នុង `MiniStateGraph`: `MiniStateGraph(append_fields={"audit_logs"})`
   * ក្នុង `LangGraph`: `audit_logs: Annotated[list[str], operator.add]`
2. **ករណីទី ២ (Infinite Cycle Protection)៖** ត្រូវការពារ $2$ ជាន់៖
   * *Router Level (Graceful Exit):* ពិនិត្យ `if state["retry_count"] >= 3: return "escalate_to_human"` ដើម្បីចាកចេញពី Cycle ដោយសុវត្ថិភាព។
   * *Graph Compile Level (Hard Safety Net):* កំណត់ `recursion_limit=10` ក្នុង `graph.compile(recursion_limit=10)` ដើម្បីបង្ខំឈប់ប្រសិនបើមាន Logic Bug ក្នុង Router!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
# --- ដំណោះស្រាយលំហាត់ទី ១៖ Conditional HITL (< $500 Auto-Payout vs >= $500 HITL Pause) ---
def node_auto_payout(state: dict[str, Any]) -> dict[str, Any]:
    return {
        "payout_status": "AUTO_PAID",
        "audit_logs": [f"auto_payout: Instant transfer ${state['amount_usd']:.2f} (< $500 policy)"],
    }


def route_smart_payout(state: dict[str, Any]) -> str:
    if not state["is_valid"]:
        return "enrich" if state["fix_attempts"] < 2 else "reject"
    return "auto_payout" if state["amount_usd"] < 500.0 else "hitl_payout"


b_smart = MiniStateGraph(append_fields={"audit_logs"})
b_smart.add_node("validate_receipt", node_validate_receipt)
b_smart.add_node("auto_enrich_receipt", node_auto_enrich_receipt)
b_smart.add_node("auto_payout", node_auto_payout)
b_smart.add_node("execute_payout", node_execute_payout)

b_smart.add_edge(START, "validate_receipt")
b_smart.add_conditional_edges(
    "validate_receipt",
    route_smart_payout,
    {"enrich": "auto_enrich_receipt", "auto_payout": "auto_payout", "hitl_payout": "execute_payout", "reject": END},
)
b_smart.add_edge("auto_enrich_receipt", "validate_receipt")
b_smart.add_edge("auto_payout", END)
b_smart.add_edge("execute_payout", END)

cp_lab = SQLiteCheckpointer(":memory:")
smart_app = b_smart.compile(checkpointer=cp_lab, interrupt_before=["execute_payout"], recursion_limit=10)

small_res = smart_app.invoke({**init_state, "amount_usd": 120.0, "receipt_code": "RCP-100"}, thread_id="exp-small")
large_res = smart_app.invoke({**init_state, "amount_usd": 900.0, "receipt_code": "RCP-200"}, thread_id="exp-large")

print("=== Lab 1: Conditional HITL Routing ===")
print(f"Small ($120) -> Status: {small_res.status:11} | Payout: {small_res.state['payout_status']}")
print(f"Large ($900) -> Status: {large_res.status:11} | Paused Before: '{large_res.next_node}'\n")


# --- ដំណោះស្រាយលំហាត់ទី ២៖ Time-Travel Forking ពី SQLite Checkpoint ចាស់ ---
def fork_from_checkpoint(
    compiled: CompiledGraph, source_ckpt_id: int, new_thread_id: str, state_patch: dict[str, Any]
) -> CheckpointRecord:
    row = compiled.cp.conn.execute(
        "SELECT step_num, next_node, state_json FROM checkpoints WHERE checkpoint_id = ?",
        (source_ckpt_id,),
    ).fetchone()
    if row is None:
        raise KeyError(f"Checkpoint #{source_ckpt_id} not found!")
    step_num, next_node, raw_state = row[0], row[1], json.loads(row[2])
    forked_state = compiled.g._merge_state(raw_state, state_patch)
    return compiled._run_loop(new_thread_id, forked_state, next_node, step_num, skip_interrupt_once=True)


# ត្រឡប់ទៅ Checkpoint ដែលផ្អាកនៃ 'exp-large' រួច Fork សាកល្បងករណីប្រធានបដិសេធ (manager_approved=False)!
rejected_fork = fork_from_checkpoint(
    smart_app,
    source_ckpt_id=large_res.checkpoint_id,
    new_thread_id="exp-large-fork-reject",
    state_patch={"manager_approved": False},
)
print("=== Lab 2: Time-Travel Forking (Simulate Manager Rejection on New Branch) ===")
orig_latest = cp_lab.get_latest("exp-large")
print(f"Original Thread 'exp-large' Still Paused? : {orig_latest is not None and orig_latest.status == 'PAUSED_HITL'}")
print(f"Forked Thread Status & Payout             : {rejected_fork.status} | {rejected_fork.state['payout_status']}")
```