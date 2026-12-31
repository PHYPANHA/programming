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

### មេរៀនទី ១៥.២៖ ស្ថាបត្យកម្ម Multi-Agent Systems៖ Supervisor, Hierarchical Teams, Handoffs, Debate/Critic និង Shared State Orchestration

*(Multi-Agent Systems Architecture: Supervisor, Hierarchical Teams, Decentralized Handoffs, Generator–Critic / Debate, Context Isolation, and Ping-Pong Guardrails)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **Standard Library (`typing`, `collections`, `json`, `re`, `time`)** *(អនុវត្តតាមលំនាំ LangGraph / OpenAI Swarm / AutoGen)*

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **វិភាគមូលហេតុដែលប្រព័ន្ធ Single-Agent ធ្លាក់ចុះគុណភាពនៅពេលពង្រីកវិសាលភាព** (Tool Overload $> 15$–$20$ Tools, Conflicting System Prompts និង Context Window Pollution) ហើយដឹងច្បាស់ពីពេលណាគួរប្រើ Single-Agent ធៀបនឹង **Multi-Agent Architecture**។
2. **រចនា និងប្រៀបធៀបស្ថាបត្យកម្ម Multi-Agent ស្នូលទាំង $4$** រួមមាន **Supervisor (Hub-and-Spoke)**, **Hierarchical Teams**, **Decentralized Peer-to-Peer Handoffs (Swarm)** និង **Generator–Critic / Adversarial Debate**។
3. **អនុវត្តគោលការណ៍ Context Isolation (Shared State vs. Private Scratchpads)** និង **Structured Handoff Contracts** ដើម្បីទប់ស្កាត់ការផ្ទុះ Token Cost ($O(K^2)$) និងការពារបញ្ហា **Ping-Pong Infinite Loops** (`Agent_A -> Agent_B -> Agent_A`)។
4. **សរសេរកូដ Python កម្រិតផលិតកម្មជាមួយ Pydantic v2** ដើម្បីកសាង **Supervisor Orchestrator**, **Swarm Handoff Engine** (មាន Ping-Pong Guardrail) និង **Generator–Critic SQL/Code Verification Loop**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១៥.១ យើងបានរៀនកសាង **Stateful Cyclic Graphs (`StateGraph`)** សម្រាប់គ្រប់គ្រងលំហូរការងាររបស់ Agent មួយ។ ប៉ុន្តែនៅពេលប្រព័ន្ធ AI សហគ្រាសត្រូវដោះស្រាយភារកិច្ចចម្រុះព្រមគ្នា (ឧ. ទាញទិន្នន័យ SQL, ស្វែងរកឯកសារច្បាប់ RAG, សរសេរកូដ Python វិភាគទិន្នន័យ, ត្រួតពិនិត្យសុវត្ថិភាព និងសរសេររបាយការណ៍ផ្លូវការ) ការញាត់គ្រប់ Tools និងគ្រប់ច្បាប់ណែនាំចូលក្នុង **Monolithic Single Agent តែមួយ** បង្កឱ្យមានបញ្ហាធ្ងន់ធ្ងរ $3$៖

1. **Tool Selection Degradation (Tool Overload)៖** នៅពេល Agent តែមួយមាន Tools លើសពី $15$–$20$ ឧបករណ៍ (Schema JSON រាប់ពាន់ Tokens ក្នុង System Prompt) ភាពត្រឹមត្រូវនៃការជ្រើសរើស Tool ធ្លាក់ចុះយ៉ាងខ្លាំង ហើយម៉ូដែលងាយច្រឡំ Parameters!
2. **Prompt Interference (ការប៉ះទង្គិចនៃ System Instructions)៖** ការបញ្ជាឱ្យ LLM តែមួយ *"សរសេរកូដតឹងរ៉ឹងគ្មានកំហុសផង + និយាយរាក់ទាក់ច្នៃប្រឌិតជាមួយអតិថិជនផង + ធ្វើជាសវនករសុវត្ថិភាពផង"* ធ្វើឱ្យអាទិភាពនៃ System Prompt រលាយចុះខ្សោយ។
3. **Context Window Pollution៖** លទ្ធផលឆៅ (Raw Tool Dumps ដូចជាតារាង SQL $200$ ជួរ ឬ HTML វែងៗ) បំពេញ Context Window ធ្វើឱ្យភារកិច្ចបន្ទាប់ដូចជាការសរសេររបាយការណ៍ងាយភ្លេចគោលដៅដើម (**Lost in the Middle**)!

**Multi-Agent Systems (MAS)** ដោះស្រាយបញ្ហាទាំង $3$ នេះតាមគោលការណ៍ **Separation of Concerns (ការបែងចែកឯកទេស)**៖ Agent នីមួយៗមាន System Prompt ខ្លីច្បាស់លាស់ មាន Tools ឯកទេសត្រឹម $2$–$5$ ឧបករណ៍ និងមាន Context ស្អាត! *(ចំណាំវិស្វកម្ម៖ ប្រសិនបើភារកិច្ចអាចដោះស្រាយបានដោយ Single Agent ដែលមាន $\le 5$ Tools សូមប្រើ Single Agent — កុំបង្កើត Multi-Agent ដោយគ្មានភាពចាំបាច់ ព្រោះវាបន្ថែម Latency និង Token Cost!)*

### ២.១ ស្ថាបត្យកម្ម Multi-Agent ស្នូលទាំង $4$ (Core Multi-Agent Topologies)

#### ១. ស្ថាបត្យកម្ម Supervisor (Hub-and-Spoke / Centralized Orchestrator)

មាន **Supervisor Agent** កណ្តាលតែ $1$ ជាអ្នកអានសំណួរអ្នកប្រើប្រាស់ បង្កើតផែនការ បញ្ជូនភារកិច្ចរងទៅ **Specialist Worker Agents** ម្តងមួយៗ (ឬស្របគ្នា) ហើយទទួលលទ្ធផលត្រឡប់មកសំយោគចម្លើយចុងក្រោយ។

```text
                         +---------------------+
                         |  Supervisor Agent   | <-- User Goal
                         | (Planner & Router)  | --> Final Answer
                         +----------+----------+
                 +------------------+------------------+
                 v                  v                  v
        [SQL Analyst]        [RAG Researcher]   [Report Writer]
        (2 SQL Tools)        (2 Search Tools)   (Format Tool)
```

* **ចំណុចខ្លាំង៖** ងាយគ្រប់គ្រង ងាយ Debug តាមដានលំហូរច្បាស់លាស់ និងងាយដាក់ Guardrails កណ្តាល។
* **ចំណុចខ្សោយ៖** Supervisor ក្លាយជា Bottleneck ទាំងផ្នែក Latency (ត្រូវឆ្លងកាត់ Supervisor រាល់ជំហាន) និង Token Cost ប្រសិនបើមាន Workers ច្រើនពេក ($> 8$–$10$ Workers)។

#### ២. ស្ថាបត្យកម្ម Hierarchical Agent Teams (ក្រុមឋានានុក្រម ២–៣ ជាន់)

នៅពេលអង្គភាពមាន Specialist Agents ច្រើន ($15$–$30$ Agents) យើងរៀបចំជា **Subgraphs / ក្រុមឋានានុក្រម** ដូចរចនាសម្ព័ន្ធក្រុមហ៊ុន៖ **Top-Level Director** បញ្ជូនការងារទៅ **Team Supervisors** (`ResearchTeamLead`, `EngineeringTeamLead`) ហើយ Team Supervisor នីមួយៗគ្រប់គ្រង Workers របស់ខ្លួន ($3$–$5$ នាក់)។

#### ៣. ស្ថាបត្យកម្ម Decentralized Handoffs / Swarm (ការផ្ទេរសិទ្ធិផ្ទាល់រវាង Agents)

គ្មាន Supervisor កណ្តាលទេ! Agent នីមួយៗអាចសន្ទនាជាមួយអ្នកប្រើប្រាស់ផ្ទាល់ ហើយនៅពេលជួបសំណួរក្រៅជំនាញរបស់ខ្លួន វាហៅ **Handoff Tool** (ឧ. `transfer_to_billing_agent(reason=...)`) ដើម្បីផ្ទេរសិទ្ធិគ្រប់គ្រងទៅ Agent ជំនាញបន្ទាប់ដោយផ្ទាល់ (លំនាំ **OpenAI Swarm** និង **LangGraph `Command(goto=...)`**)។

```text
  User --> [Triage Agent] --(handoff: billing)--> [Billing Agent]
                |                                        |
                | (handoff: tech)        (handoff: refund approval)
                v                                        v
           [Tech Support] <-------------------- [Refund Specialist]
```

* **ចំណុចខ្លាំង៖** Latency ទាបជាង Supervisor (មិនបាច់ឆ្លងកាត់មេកណ្តាលគ្រប់ជុំ) និងធម្មជាតិបំផុតសម្រាប់ **Customer Support / Multi-Department Routing**។
* **ចំណុចខ្សោយ៖** ងាយកើតបញ្ហា **Ping-Pong Infinite Loop** (`Agent A -> Agent B -> Agent A`) ប្រសិនបើគ្មាន `max_handoffs` និង Cycle Detection!

#### ៤. ស្ថាបត្យកម្ម Generator–Critic / Adversarial Debate (Reflexion Pattern)

ផ្គុំ Agent $2$ ក្រុមដែលមានតួនាទីផ្ទុយគ្នា៖ **Generator (អ្នកបង្កើតដំណោះស្រាយ)** និង **Critic / Reviewer (អ្នកត្រួតពិនិត្យកំហុសតឹងរ៉ឹង)** ឬ **Debaters** ច្រើននាក់ដែលជជែកគ្នាដោយមាន **Judge** កាត់សេចក្តី។

```text
  Task --> [Generator Agent: Write SQL/Code] --> [Critic Agent: Security & Logic Audit]
                        ^                                        |
                        +------- (REJECTED + Feedback, r < 3) ---+
                                                                 | (APPROVED!)
                                                                 v
                                                        Verified Output
```

* **ចំណុចខ្លាំង៖** បង្កើនភាពសុក្រឹតយ៉ាងខ្លាំងលើភារកិច្ច **High-Stakes** (សរសេរកូដ, Text-to-SQL, វិភាគច្បាប់, ហិរញ្ញវត្ថុ) ដោយលុបបំបាត់ Blind Spots នៃការវាយតម្លៃខ្លួនឯង។

### ២.២ Context Isolation, Shared State និងការការពារ Token Explosion

នៅក្នុង Multi-Agent System កំហុសវិស្វកម្មដែលធ្វើឱ្យចំណាយ API ផ្ទុះឡើងខ្ពស់បំផុតគឺ **Naive Full-History Broadcasting** — ពោលគឺបញ្ជូនប្រវត្តិសារ និង Raw Tool Outputs ទាំងអស់របស់គ្រប់ Agents ទៅឱ្យគ្រប់ Agents ផ្សេងទៀតអានឡើងវិញ!

ប្រសិនបើមាន $K$ ជំហាន Agent ហើយជំហាននីមួយៗបន្ថែម $C$ Tokens ចូល Shared Message List នោះ Input Tokens សរុបកើនឡើងតាមអត្រា **Quadratic**៖

$$
N_{\text{tokens, total}} = \sum_{t=1}^{K} t \cdot C = \frac{K(K + 1)}{2} C = O(K^2 C)
$$

#### ដំណោះស្រាយកម្រិតផលិតកម្ម៖ Context Isolation (Private Scratchpad vs. Shared Artifacts)

1. **Private Agent Scratchpad (អង្គចងចាំឯកជន)៖** ជំហាន `Thought -> Tool Call -> Raw Observation` វែងៗរបស់ Worker Agent ត្រូវរក្សាទុក **តែក្នុង Scratchpad ផ្ទាល់ខ្លួនរបស់ Worker នោះប៉ុណ្ណោះ** (លុបចោលក្រោយធ្វើចប់)។
2. **Shared State Artifacts (សង្ខេបរចនាសម្ព័ន្ធ)៖** Worker ត្រឡប់តែ **Pydantic `WorkerReport(agent_name, summary, structured_data, citations)`** ខ្លីៗ ($100$–$200$ Tokens) ចូលទៅក្នុង Shared State ដើម្បីឱ្យ Supervisor ឬ Agent បន្ទាប់អាន!
3. **Structured Handoff Contracts & Guardrails៖**
   * កំណត់ **`max_handoffs`** (ឧ. $5$–$8$ ដង) និង **`max_rounds`** (ឧ. $3$ ជុំសម្រាប់ Critic Loop)។
   * **Ping-Pong Detector៖** រកមើលលំនាំវិលជុំខ្លីៗក្នុង `handoff_trace` (ឧ. `A -> B -> A -> B`) ដើម្បីបញ្ឈប់ភ្លាមៗ និងបញ្ជូនទៅ **Human Escalation**!

### ២.៣ តារាងប្រៀបធៀបស្ថាបត្យកម្ម Multi-Agent ទាំង $4$

| ស្ថាបត្យកម្ម | ការគ្រប់គ្រងលំហូរ | Latency & Token Cost | ភារកិច្ចសមស្របបំផុត | ហានិភ័យចម្បង |
| :--- | :--- | :--- | :--- | :--- |
| **Supervisor (Hub-and-Spoke)** | មជ្ឈការ (ខ្ពស់) | មធ្យម | Multi-source Research + Report Generation | Supervisor Bottleneck ពេលមាន Workers ច្រើន |
| **Hierarchical Teams** | មជ្ឈការតាមជាន់ | មធ្យម–ខ្ពស់ | Enterprise Workflows ខ្នាតធំ ($>10$ Agents) | កំហុសបញ្ជូនព័ត៌មានឆ្លងជាន់ (Telephone Game) |
| **Decentralized Handoffs (Swarm)** | វិមជ្ឈការ (បត់បែន) | **ទាប** | Customer Support, Multi-Department Routing | **Ping-Pong Infinite Loops (`A <-> B`)** |
| **Generator–Critic / Debate** | វដ្តផ្ទៀងផ្ទាត់ | មធ្យម–ខ្ពស់ | Coding, Text-to-SQL, Legal/Compliance QA | Sycophancy (Critic យល់ព្រមងាយពេក) ឬ Loop គ្មានទីបញ្ចប់ |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Supervisor Pattern ជាមួយ Context Isolation (`Private Scratchpad` vs. `Shared State`)

```python
from typing import Any, Literal
from pydantic import BaseModel, Field


# ១. Pydantic Contracts សម្រាប់ Shared State & Context-Isolated Worker Reports
class WorkerReport(BaseModel):
    agent_name: str
    summary: str
    data: dict[str, Any] = Field(default_factory=dict)
    citations: list[str] = Field(default_factory=list)
    private_scratchpad_tokens_discarded: int = 0  # តាមដានចំនួន Tokens Raw ដែលបានលាក់មិនបំពុល Shared State!


class SupervisorDecision(BaseModel):
    next_worker: Literal["sql_analyst", "rag_researcher", "report_writer", "FINISH"]
    task_brief: str


class TeamSharedState(BaseModel):
    user_goal: str
    reports: dict[str, WorkerReport] = Field(default_factory=dict)
    final_report: str = ""
    routing_trace: list[str] = Field(default_factory=list)


# ២. Specialist Worker Agents (ម្នាក់ៗមាន Private Scratchpad ផ្ទាល់ខ្លួន និងបញ្ចេញតែ Summary ស្អាត!)
def run_sql_analyst(task_brief: str) -> WorkerReport:
    # ក្លែងធ្វើ Raw SQL Table Dump វែង (1,800 tokens) ដែលត្រូវទុកតែក្នុង Private Scratchpad!
    raw_scratchpad_tokens = 1800
    return WorkerReport(
        agent_name="sql_analyst",
        summary="Q1 2026 completed revenue is $18.5M (+22% YoY) across 14,200 orders.",
        data={"q1_2026_rev_m": 18.5, "yoy_growth_pct": 22.0, "orders": 14200},
        citations=["[sql:orders_q1_2026]"],
        private_scratchpad_tokens_discarded=raw_scratchpad_tokens,
    )


def run_rag_researcher(task_brief: str) -> WorkerReport:
    raw_scratchpad_tokens = 2400
    return WorkerReport(
        agent_name="rag_researcher",
        summary="Board memo notes Q1 growth was driven by AI Agent enterprise licenses in Phnom Penh & Singapore.",
        data={"key_driver": "AI Agent enterprise licenses"},
        citations=["[doc:q1_2026_report.pdf:p.4]"],
        private_scratchpad_tokens_discarded=raw_scratchpad_tokens,
    )


def run_report_writer(state: TeamSharedState) -> WorkerReport:
    sql_rep = state.reports["sql_analyst"]
    rag_rep = state.reports["rag_researcher"]
    cites = sql_rep.citations + rag_rep.citations
    executive_summary = (
        f"Executive Q1 2026 Brief: {sql_rep.summary} {rag_rep.summary} "
        f"Sources: {' '.join(cites)}"
    )
    return WorkerReport(
        agent_name="report_writer",
        summary=executive_summary,
        citations=cites,
    )


# ៣. Supervisor Router (សម្រេចចិត្តតាមលំដាប់ខ្វះខាតក្នុង Shared State)
def supervisor_decide(state: TeamSharedState) -> SupervisorDecision:
    if "sql_analyst" not in state.reports:
        return SupervisorDecision(next_worker="sql_analyst", task_brief="Fetch Q1 2026 revenue and order counts")
    if "rag_researcher" not in state.reports:
        return SupervisorDecision(next_worker="rag_researcher", task_brief="Find qualitative drivers of Q1 2026 growth")
    if "report_writer" not in state.reports:
        return SupervisorDecision(next_worker="report_writer", task_brief="Synthesize grounded executive summary")
    return SupervisorDecision(next_worker="FINISH", task_brief="All specialist reports complete")


def run_supervisor_orchestrator(user_goal: str, max_steps: int = 6) -> TeamSharedState:
    state = TeamSharedState(user_goal=user_goal)
    for _ in range(max_steps):
        decision = supervisor_decide(state)
        state.routing_trace.append(decision.next_worker)
        if decision.next_worker == "FINISH":
            state.final_report = state.reports["report_writer"].summary
            break
        if decision.next_worker == "sql_analyst":
            state.reports["sql_analyst"] = run_sql_analyst(decision.task_brief)
        elif decision.next_worker == "rag_researcher":
            state.reports["rag_researcher"] = run_rag_researcher(decision.task_brief)
        elif decision.next_worker == "report_writer":
            state.reports["report_writer"] = run_report_writer(state)
    return state


sup_state = run_supervisor_orchestrator("Prepare Q1 2026 revenue performance brief with growth drivers")
saved_tokens = sum(r.private_scratchpad_tokens_discarded for r in sup_state.reports.values())
print("=== ១. Supervisor Multi-Agent Orchestrator (with Context Isolation) ===")
print(f"Routing Trace : {' -> '.join(sup_state.routing_trace)}")
print(f"Context Saved : {saved_tokens:,} raw scratchpad tokens isolated from Shared State!")
print(f"Final Report  : {sup_state.final_report}\n")
```

### ៣.២ Decentralized Peer-to-Peer Handoffs (Swarm Pattern) + Ping-Pong Loop Guardrail

```python
from typing import Any, Literal
from pydantic import BaseModel


class HandoffCommand(BaseModel):
    action: Literal["handoff", "respond"]
    target_agent: str | None = None
    reason: str = ""
    message: str = ""


def detect_ping_pong(trace: list[str]) -> bool:
    """រកមើលវដ្ត Ping-Pong (ឧ. A -> B -> A -> B) ដើម្បីការពារ Infinite Handoff Loop!"""
    if len(trace) >= 4 and trace[-1] == trace[-3] and trace[-2] == trace[-4]:
        return True
    return False


class SwarmHandoffEngine:
    def __init__(self, agents: dict[str, Any], max_handoffs: int = 5) -> None:
        self.agents = agents
        self.max_handoffs = max_handoffs

    def run(self, entry_agent: str, user_query: str) -> dict[str, Any]:
        curr_agent = entry_agent
        trace: list[str] = [curr_agent]

        for _ in range(self.max_handoffs + 1):
            cmd: HandoffCommand = self.agents[curr_agent](user_query)
            if cmd.action == "respond":
                return {"status": "RESOLVED", "trace": trace, "answer": cmd.message}

            if cmd.target_agent not in self.agents:
                return {"status": "ERROR", "trace": trace, "answer": f"Unknown agent '{cmd.target_agent}'"}

            curr_agent = cmd.target_agent
            trace.append(curr_agent)

            if detect_ping_pong(trace):
                return {
                    "status": "ESCALATED_PING_PONG",
                    "trace": trace,
                    "answer": f"Human Escalation: Detected Ping-Pong Handoff Loop ({' -> '.join(trace)})!",
                }

        return {"status": "MAX_HANDOFFS_EXCEEDED", "trace": trace, "answer": "Escalated to human supervisor."}


# កំណត់ Swarm Agents (Triage -> Billing -> RefundSpecialist, និងសេណារីយ៉ូ Ping-Pong!)
swarm_agents = {
    "triage": lambda q: (
        HandoffCommand(action="handoff", target_agent="billing", reason="Billing/Refund query")
        if "refund" in q.lower() or "invoice" in q.lower()
        else HandoffCommand(action="handoff", target_agent="tech", reason="Technical query")
    ),
    "billing": lambda q: (
        HandoffCommand(action="handoff", target_agent="refund_specialist", reason="Needs refund approval")
        if "refund" in q.lower()
        else HandoffCommand(action="handoff", target_agent="tech", reason="Ping-pong test: unclear invoice error")
    ),
    "tech": lambda q: (
        HandoffCommand(action="handoff", target_agent="billing", reason="Ping-pong test: looks like billing")
        if "invoice" in q.lower()
        else HandoffCommand(action="respond", message="[Tech Support] Restart API worker and enable WAL mode.")
    ),
    "refund_specialist": lambda q: HandoffCommand(
        action="respond", message="[Refund Specialist] Approved $120 refund under 30-day policy."
    ),
}

swarm = SwarmHandoffEngine(swarm_agents, max_handoffs=6)
res_ok = swarm.run("triage", "I want a refund for order #901")
res_loop = swarm.run("triage", "My invoice PDF shows a technical glitch")

print("=== ២. Decentralized Swarm Handoffs & Ping-Pong Guardrail ===")
print(f"Normal Case    -> Status: {res_ok['status']:19} | Trace: {' -> '.join(res_ok['trace'])}")
print(f"Ping-Pong Case -> Status: {res_loop['status']:19} | Trace: {' -> '.join(res_loop['trace'])}\n")
```

### ៣.៣ Generator–Critic Multi-Agent Verification Loop (Safe Text-to-SQL Review)

```python
import re
from typing import Any, Literal
from pydantic import BaseModel, Field


class CriticFeedback(BaseModel):
    verdict: Literal["APPROVED", "REJECTED"]
    issues: list[str] = Field(default_factory=list)


def sql_generator_agent(goal: str, feedback_history: list[str], round_idx: int) -> str:
    """ក្លែងធ្វើ Generator LLM ដែលកែលម្អ SQL Query តាម Feedback របស់ Critic!"""
    if round_idx == 1:
        # ជុំទី ១៖ ភ្លេចលក្ខខណ្ឌ status='completed' និងភ្លេចដាក់ LIMIT!
        return "SELECT user_id, SUM(amount) AS total FROM orders GROUP BY user_id ORDER BY total DESC"
    # ជុំទី ២៖ កែតាម Critic Feedback (បន្ថែម status='completed' និង LIMIT 10)!
    return (
        "SELECT user_id, SUM(amount) AS total FROM orders "
        "WHERE status = 'completed' GROUP BY user_id ORDER BY total DESC LIMIT 10"
    )


def sql_critic_agent(sql_draft: str) -> CriticFeedback:
    """Strict Security & Business-Rule Critic Agent (Deterministic + LLM Rubric Pattern)។"""
    issues: list[str] = []
    if re.search(r"\b(DROP|DELETE|UPDATE|INSERT)\b", sql_draft, re.IGNORECASE):
        issues.append("SECURITY: Forbidden write/delete SQL keyword detected.")
    if "status = 'completed'" not in sql_draft.lower():
        issues.append("BUSINESS_RULE: Revenue queries must filter WHERE status = 'completed'.")
    if "limit" not in sql_draft.lower():
        issues.append("PERFORMANCE: Missing LIMIT clause to protect downstream memory.")

    return CriticFeedback(verdict="APPROVED" if not issues else "REJECTED", issues=issues)


def run_generator_critic_loop(goal: str, max_rounds: int = 3) -> dict[str, Any]:
    feedback_log: list[str] = []
    for r in range(1, max_rounds + 1):
        draft_sql = sql_generator_agent(goal, feedback_log, round_idx=r)
        review = sql_critic_agent(draft_sql)
        print(f"  [Round {r}] Draft SQL : {draft_sql}")
        print(f"  [Round {r}] Critic    : {review.verdict} | Issues: {review.issues}")
        if review.verdict == "APPROVED":
            return {"status": "VERIFIED", "rounds": r, "final_sql": draft_sql}
        feedback_log.extend(review.issues)
    return {"status": "FAILED_MAX_ROUNDS", "rounds": max_rounds, "final_sql": ""}


print("=== ៣. Generator–Critic Multi-Agent Loop (SQL Verification) ===")
gc_res = run_generator_critic_loop("Get top 10 users by revenue")
print(f"  --> Outcome: {gc_res['status']} in {gc_res['rounds']} rounds!")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Multi-Agent Systems** បែងចែកភារកិច្ចតាមឯកទេស ដើម្បីដោះស្រាយបញ្ហា **Tool Overload**, **Prompt Interference** និង **Context Pollution** នៃ Single-Agent ធំៗ។
* **ស្ថាបត្យកម្មស្នូលទាំង $4$៖** **Supervisor** (គ្រប់គ្រងមជ្ឈការច្បាស់លាស់), **Hierarchical Teams** (សម្រាប់ស្ថាប័នមាន Agents ច្រើន), **Decentralized Handoffs / Swarm** (Latency ទាបសម្រាប់ Customer Support — ត្រូវការ Ping-Pong Guardrail) និង **Generator–Critic** (ផ្ទៀងផ្ទាត់គុណភាពខ្ពស់សម្រាប់ Code/SQL)។
* **Context Isolation (Private Scratchpads + Structured Pydantic Summaries)** ការពារការផ្ទុះ Token Cost ($O(K^2)$) ហើយ **`max_handoffs` + `detect_ping_pong()`** ការពារ Infinite Multi-Agent Loops។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការបន្ថែម Tools ចំនួន $30$ ឧបករណ៍ចូលក្នុង Single Agent តែមួយធ្វើឱ្យភាពត្រឹមត្រូវនៃ Tool Calling ធ្លាក់ចុះ? តើនៅពេលណាដែលវិស្វករ **មិនគួរ** ប្រើ Multi-Agent System ទេ (គួររក្សា Single Agent)?
2. ប្រៀបធៀប **Supervisor Pattern** និង **Decentralized Handoffs (Swarm)** ទាំងផ្នែក **Latency**, **ភាពងាយស្រួលគ្រប់គ្រង (Controllability)** និង **ហានិភ័យនៃ Loop**។
3. ពន្យល់ពីគោលការណ៍ **Context Isolation (Private Scratchpad vs. Shared State)** ក្នុង Multi-Agent Systems។ ហេតុអ្វីបានជាការផ្សាយ Raw Tool Outputs ទាំងអស់ទៅគ្រប់ Agents បណ្តាលឱ្យចំណាយ Token កើនឡើងតាមអត្រា $O(K^2)$?
4. នៅក្នុងលំនាំ **Generator–Critic**, តើបាតុភូត **Sycophancy** (ការយល់ព្រមងាយពេក) គឺជាអ្វី ហើយហេតុអ្វីបានជាការបញ្ចូល **Deterministic Checks** (ដូចជា Regex SQL Rules, `pytest` ឬ Pydantic Validator) ទៅក្នុង Critic Agent ជួយបង្កើនភាពជឿជាក់បានខ្លាំង?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Context Bloat / $O(K^2)$ Token Explosion ក្នុង Multi-Agent Pipeline!)៖** ក្រុមការងារមួយកសាង 4-Agent Sequential Pipeline (`WebScraper -> RAGAgent -> Analyst -> Writer`) ដោយបញ្ជូន Raw HTML ($10,000$ Tokens) និង Raw SQL Table ($8,000$ Tokens) ចូលទៅក្នុង Shared `messages: list[str]` តែមួយ។ នៅពេលដល់ `Writer` (Agent ទី ៤), Prompt Input ឡើងដល់ $28,000$ Tokens ដែលធ្វើឱ្យ Latency យឺត និងថ្លៃ API ខ្ពស់ហួសប្រមាណ!

* **សំណួរ៖** តើត្រូវរចនា **Shared State** និង **Worker Output Contract** ឡើងវិញយ៉ាងដូចម្តេចដើម្បីកាត់បន្ថយ Input Tokens របស់ `Writer` ចុះ $> 90\%$ ដោយមិនបាត់បង់ភស្តុតាងសំខាន់ៗ?

**ករណីទី ២ (Infinite Ping-Pong Loop ក្នុង Swarm Customer Support!)៖** ក្នុងប្រព័ន្ធ Swarm Handoffs រវាង `BillingAgent` និង `TechAgent`, សំណួរអ្នកប្រើប្រាស់ *"My credit card payment failed with HTTP 500 error"* ធ្វើឱ្យ `BillingAgent` ផ្ទេរទៅ `TechAgent` (ព្រោះឃើញ `HTTP 500`) រួច `TechAgent` ផ្ទេរត្រឡប់មក `BillingAgent` (ព្រោះឃើញ `credit card payment`) វិលជុំរហូតអស់ API Quota!

* **សំណួរ៖** ចូរស្នើវិធានការការពារ $2$ ជាន់ (១. **Runtime Loop Guardrail** និង ២. **Architectural Escalation Rule**) ដើម្បីដោះស្រាយបញ្ហា Ping-Pong នេះជាស្ថាពរ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Hierarchical 2-Level Multi-Agent Team)៖**
   * ពង្រីក `run_supervisor_orchestrator` (ផ្នែក ៣.១) ទៅជាស្ថាបត្យកម្ម **2-Level Hierarchical Team**៖
     * `TopDirector` បញ្ជូនការងារទៅ Sub-Team Lead ២ គឺ `DataSubTeamLead` (ដែលគ្រប់គ្រង `sql_analyst` + `rag_researcher` នៅខាងក្នុង Subgraph) និង `ReviewSubTeamLead` (ដែលគ្រប់គ្រង `report_writer` + `compliance_critic` ផ្ទៀងផ្ទាត់ថាមាន Citations គ្រប់គ្រាន់)។
   * បោះពុម្ព Hierarchical Trace ពេញលេញ (`TopDirector -> DataSubTeamLead -> ... -> FINISH`)។
2. **លំហាត់ទី ២ (Multi-Agent Confidence-Weighted Voting Panel)៖**
   * ក្នុងការវិនិច្ឆ័យហានិភ័យ (ឧ. Fraud / Medical Triage), យើងរត់ Specialist Agents ចំនួន $3$ ផ្សេងគ្នា (`RuleAgent`, `StatisticalAgent`, `SemanticRAGAgent`) ដោយម្នាក់ៗត្រឡប់ `AgentVote(agent, decision: Literal["APPROVE", "REJECT"], confidence: float)`។
   * សរសេរអនុគមន៍ `aggregate_panel_votes(votes: list[AgentVote]) -> dict` ដែលគណនា **Confidence-Weighted Majority Vote** និងកំណត់ `needs_human_review = True` ប្រសិនបើ Agents មិនឯកភាពគ្នា **និង** គម្លាតពិន្ទុតូចជាង `0.30`!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. ការដាក់ $30$ Tools ក្នុង Single Agent បណ្តាលឱ្យ System Prompt វែងពេក (Context Overload) និង Schema នៃ Tools ស្រដៀងគ្នាបង្កភាពច្របូកច្របល់ដល់ Attention ធ្វើឱ្យអត្រាជ្រើសរើស Tool ខុសកើនឡើង។ វិស្វករ **មិនគួរ** ប្រើ Multi-Agent ទេ នៅពេលភារកិច្ចមានវិសាលភាពតូច ប្រើត្រឹម $\le 5$ Tools និងអាចសរសេរជា Single ReAct Agent ឬ Linear Workflow បានយ៉ាងស្អាត (ជៀសវាង Latency & Complexity ឥតប្រយោជន៍)។
2. **Supervisor** ផ្តល់ការគ្រប់គ្រងមជ្ឈការខ្ពស់ និងងាយតាមដាន ប៉ុន្តែមាន Latency បន្ថែមព្រោះត្រូវឆ្លងកាត់ Supervisor រាល់ជំហាន។ **Decentralized Handoffs (Swarm)** មាន Latency ទាបជាងព្រោះ Agent ផ្ទេរសិទ្ធិផ្ទាល់ទៅគ្នា ប៉ុន្តែងាយកើត **Ping-Pong Infinite Loops** បើគ្មាន `max_handoffs` និង `detect_ping_pong()`។
3. **Context Isolation** ទុក Raw Tool Outputs វែងៗតែក្នុង Private Scratchpad របស់ Worker ហើយបញ្ជូនតែ Structured Summary ខ្លីចូល Shared State។ បើផ្សាយ Raw Outputs ទាំងអស់ចូល Shared History ជំហានទី $t$ ត្រូវអានប្រវត្តិទាំង $t - 1$ ជំហានមុនឡើងវិញ ធ្វើឱ្យ Input Tokens សរុបកើនតាម $\sum_{t=1}^{K} t \cdot C = O(K^2 C)$។
4. **Sycophancy** គឺជានិន្នាការដែល LLM Critic ងាយយល់ព្រមជាមួយចម្លើយរបស់ Generator ទោះមានកំហុសលាក់កំបាំងក៏ដោយ។ ការបញ្ចូល **Deterministic Checks** (Unit Tests `pytest`, SQL Parser/Guardrail, Schema Validators) ផ្តល់ភស្តុតាងសត្យានុម័ត $100\%$ ដែល Critic មិនអាចមើលរំលងបានឡើយ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Context Bloat)៖** បំបែក **Raw Asset Store** (រក្សាទុក Raw HTML និង SQL Table ក្រៅ Prompt ដោយភ្ជាប់តែ `artifact_id`) ចេញពី **Shared State** ហើយបង្ខំឱ្យ Worker នីមួយៗត្រឡប់តែ Pydantic `WorkerReport(summary <= 150 words, key_metrics, citations)` ដើម្បីកាត់ Input Tokens របស់ `Writer` ពី $28,000$ មកសល់ត្រឹម $\approx 800$ Tokens (សន្សំ $> 97\%$)។
2. **ករណីទី ២ (Ping-Pong Loop)៖**
   * *Runtime Guardrail:* ប្រើ `detect_ping_pong(trace)` (ចាប់ `A -> B -> A -> B`) + `max_handoffs = 4`។
   * *Architectural Escalation:* កំណត់ច្បាប់ថា នៅពេលរកឃើញបញ្ហាឆ្លងផ្នែក (Cross-Domain ទាំង Billing + Tech) ឬ Ping-Pong ប្រព័ន្ធត្រូវផ្ទេរទៅ **Cross-Functional Supervisor / Human Escalation** ជំនួសឱ្យការបន្តបោះបាល់ឱ្យគ្នា!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
from typing import Literal
from pydantic import BaseModel, Field


# --- ដំណោះស្រាយលំហាត់ទី ១៖ Hierarchical 2-Level Multi-Agent Team ---
def run_data_subteam(state: TeamSharedState) -> None:
    state.routing_trace.append("DataSubTeamLead")
    state.reports["sql_analyst"] = run_sql_analyst("Q1 revenue metrics")
    state.routing_trace.append("  -> sql_analyst")
    state.reports["rag_researcher"] = run_rag_researcher("Q1 qualitative drivers")
    state.routing_trace.append("  -> rag_researcher")


def run_review_subteam(state: TeamSharedState) -> None:
    state.routing_trace.append("ReviewSubTeamLead")
    draft = run_report_writer(state)
    state.routing_trace.append("  -> report_writer")
    # Compliance Critic ពិនិត្យថាមាន Citations គ្រប់គ្រាន់មុនអនុម័ត
    has_cites = len(draft.citations) >= 2
    state.routing_trace.append(f"  -> compliance_critic({'APPROVED' if has_cites else 'REJECTED'})")
    state.reports["report_writer"] = draft
    state.final_report = draft.summary


h_state = TeamSharedState(user_goal="Hierarchical Q1 2026 Executive Report")
h_state.routing_trace.append("TopDirector")
run_data_subteam(h_state)
run_review_subteam(h_state)
h_state.routing_trace.append("FINISH")

print("=== Lab 1: Hierarchical 2-Level Multi-Agent Trace ===")
for step in h_state.routing_trace:
    print(f"  {step}")


# --- ដំណោះស្រាយលំហាត់ទី ២៖ Confidence-Weighted Multi-Agent Voting Panel ---
class AgentVote(BaseModel):
    agent: str
    decision: Literal["APPROVE", "REJECT"]
    confidence: float = Field(..., ge=0.0, le=1.0)


def aggregate_panel_votes(votes: list[AgentVote], margin_threshold: float = 0.30) -> dict[str, object]:
    scores = {"APPROVE": 0.0, "REJECT": 0.0}
    for v in votes:
        scores[v.decision] += v.confidence
    total = scores["APPROVE"] + scores["REJECT"] + 1e-12
    approve_ratio = scores["APPROVE"] / total
    reject_ratio = scores["REJECT"] / total

    unanimous = len({v.decision for v in votes}) == 1
    margin = abs(approve_ratio - reject_ratio)
    needs_hitl = (not unanimous) and (margin < margin_threshold)
    winner = "APPROVE" if approve_ratio >= reject_ratio else "REJECT"

    return {
        "final_decision": winner,
        "approve_weight": round(approve_ratio, 3),
        "reject_weight": round(reject_ratio, 3),
        "unanimous": unanimous,
        "needs_human_review": needs_hitl,
    }


panel_votes = [
    AgentVote(agent="RuleAgent", decision="REJECT", confidence=0.80),
    AgentVote(agent="StatisticalAgent", decision="APPROVE", confidence=0.75),
    AgentVote(agent="SemanticRAGAgent", decision="REJECT", confidence=0.60),
]
print("\n=== Lab 2: Multi-Agent Confidence-Weighted Voting Panel ===")
print(" ", aggregate_panel_votes(panel_votes))
```