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

### មេរៀនទី ១៣.៣៖ ប្រព័ន្ធ AI Agents៖ Tool Calling, ReAct Pattern, Memory និង Multi-Agent Orchestration

*(AI Agent Systems: Function/Tool Calling, ReAct Reasoning Loop, Short/Long-Term Memory, Safety Guardrails, and Multi-Agent Orchestration)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Pydantic v2**, **Standard Library (`collections`, `asyncio`, `json`)**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីភាពខុសគ្នារវាង LLM Chatbot ធម្មតា, Workflow ឋិតិវន្ត និង Autonomous AI Agent** ព្រមទាំងសមាសធាតុស្នូលទាំង $4$ (**Brain/LLM**, **Tools**, **Memory** និង **Planning/Loop**)។
2. **រចនា និងអនុវត្ត Function / Tool Calling** ដោយប្រើប្រាស់ **Pydantic v2** ដើម្បីបង្កើត JSON Schema, ផ្ទៀងផ្ទាត់ Arguments និងដោះស្រាយកំហុស Tool Execution ដោយសុវត្ថិភាព។
3. **សរសេររង្វិលជុំ ReAct (Reason + Act)** (`Thought` $\to$ `Action` $\to$ `Observation` $\to$ `Final Answer`) ដែលមានការកំណត់ **`max_steps`** (ការពារ Infinite Loop) និងការគ្រប់គ្រង **Short-Term & Long-Term Memory**។
4. **បែងចែកលំនាំ Multi-Agent Orchestration** (Supervisor/Router, Sequential Pipeline, Debate/Critic) និងអនុវត្ត **Human-in-the-Loop (HITL)** សម្រាប់សកម្មភាពដែលមានហានិភ័យខ្ពស់។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

### ២.១ ពី LLM Chatbot ទៅជា Autonomous AI Agent

| ប្រព័ន្ធ | លក្ខណៈដំណើរការ | ឧទាហរណ៍ជាក់ស្តែង |
| :--- | :--- | :--- |
| **Simple LLM Call** | បញ្ចូល Prompt $\to$ បញ្ចេញចម្លើយ ($1$ ជុំ) | សង្ខេបអត្ថបទ, បកប្រែភាសា |
| **Fixed Workflow (Chain)** | ជំហានកំណត់ជាមុនដោយកូដ Python (`A -> B -> C`) | Extract JSON $\to$ Save to SQL |
| **Autonomous AI Agent** | **LLM ជាអ្នកសម្រេចចិត្តជំហានបន្ទាប់** (Loop + Tools + Memory) រហូតសម្រេចគោលដៅ | ស្វែងរកទិន្នន័យ, សរសេរកូដ, កែ Bug, ផ្ញើរបាយការណ៍ |

### ២.២ ស្ថាបត្យកម្ម ReAct Pattern (Yao et al., 2022)

**ReAct (Reasoning and Acting)** រួមបញ្ចូលគ្នារវាង **Chain-of-Thought Reasoning** និង **Action Execution** ក្នុងរង្វិលជុំដដែលៗ៖

```
  User Goal
      │
      ▼
  ┌──────────────────────────────────────────────────────────────────┐
  │ 1. THOUGHT: LLM វិភាគគោលដៅ និងព័ត៌មានដែលមានបច្ចុប្បន្ន          │
  │ 2. ACTION:  ជ្រើសរើស Tool + Arguments (JSON) ឬ Final Answer      │
  │ 3. EXECUTE: ប្រព័ន្ធ Python ដំណើរការ Tool ដោយសុវត្ថិភាព           │
  │ 4. OBSERVATION: បញ្ជូនលទ្ធផល Tool ត្រឡប់ចូល Context របស់ LLM    │
  └──────────────────────────┬───────────────────────────────────────┘
                             │ (Loop រហូតដល់ Final Answer ឬ max_steps)
                             ▼
                       Final Answer
```

* **វិធានសុវត្ថិភាពចាំបាច់៖** ត្រូវតែមាន **`max_steps`** (ឧ. $5$–$10$ ជំហាន) ជានិច្ច ដើម្បីការពារកុំឱ្យ Agent ជាប់ក្នុង **Infinite Loop** និងចំណាយថ្លៃ API Tokens អស់រលីង!

### ២.៣ ប្រភេទនៃ Memory ក្នុង AI Agents

1. **Short-Term / Working Memory:** រក្សាទុកប្រវត្តិសន្ទនា និង Tool Observations ក្នុងវគ្គបច្ចុប្បន្ន (ប្រើ `deque(maxlen=K)` ដើម្បីកុំឱ្យលើស Context Window)។
2. **Long-Term / Episodic & Semantic Memory:** រក្សាទុកចំណេះដឹង ឬចំណង់ចំណូលចិត្តអ្នកប្រើប្រាស់ឆ្លងកាត់វគ្គសន្ទនា (ប្រើ **Vector Database** សម្រាប់ស្វែងរកតាមអត្ថន័យ + **SQL Database** សម្រាប់ទិន្នន័យរចនាសម្ព័ន្ធ)។

### ២.៤ Multi-Agent Orchestration Patterns

* **Router / Supervisor Pattern:** Agent មេ ($1$) ទទួលសំណួរ ហើយបញ្ជូនបន្តទៅ **Specialist Agents** (ឧ. `SQLAgent`, `RAGAgent`, `CodeAgent`) រួចសំយោគចម្លើយចុងក្រោយ។
* **Sequential Pipeline:** Output នៃ `ResearcherAgent` $\to$ `WriterAgent` $\to$ `ReviewerAgent`។
* **Human-in-the-Loop (HITL) Guardrail:** សម្រាប់ Tool ដែលកែប្រែ/លុបទិន្នន័យ ឬផ្ញើប្រាក់ (`send_email`, `refund_payment`, `delete_row`) ប្រព័ន្ធ **ត្រូវតែផ្អាក** សុំការអនុញ្ញាតពីមនុស្សជាមុន!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ReAct AI Agent ពេញលេញជាមួយ Pydantic v2 Tool Calling & `max_steps` Guardrail

```python
import json
from collections import deque
from typing import Any, Callable, Literal
from pydantic import BaseModel, Field

# ១. កំណត់ Structured Output សម្រាប់ជំហាន ReAct នីមួយៗ
class AgentStep(BaseModel):
    thought: str = Field(..., min_length=3)
    action_type: Literal["tool_call", "final_answer"]
    tool_name: str | None = None
    tool_args: dict[str, Any] = Field(default_factory=dict)
    final_answer: str | None = None

# ២. បង្កើត Tools ដោយសុវត្ថិភាព
def tool_search_kb(query: str) -> str:
    if "leave" in query.lower():
        return "Annual leave policy 2026: 18 paid vacation days per year."
    if "err-5012" in query.lower():
        return "ERR-5012 fix: Enable SQLite WAL mode or use read-only URI connections."
    return "No matching document found."

def tool_calc_days(used_days: int, total_days: int = 18) -> str:
    remaining = total_days - used_days
    return f"Remaining leave days: {remaining} (out of {total_days})"

TOOL_REGISTRY: dict[str, Callable[..., str]] = {
    "search_kb": tool_search_kb,
    "calc_days": tool_calc_days,
}

# ៣. ក្លែងធ្វើ LLM Brain ដែលដំណើរការតាមលំនាំ ReAct ២ ជំហាន
def mock_react_llm(goal: str, observations: list[str], step_idx: int) -> str:
    if step_idx == 1:
        return json.dumps({
            "thought": "ខ្ញុំត្រូវស្វែងរកគោលការណ៍ឈប់សម្រាកឆ្នាំ ២០២៦ ពី Knowledge Base ជាមុនសិន។",
            "action_type": "tool_call",
            "tool_name": "search_kb",
            "tool_args": {"query": "annual leave policy 2026"},
        }, ensure_ascii=False)
    if step_idx == 2:
        return json.dumps({
            "thought": "ខ្ញុំដឹងថាបុគ្គលិកមាន ១៨ ថ្ងៃ។ ឥឡូវត្រូវគណនាថ្ងៃនៅសល់បើប្រើអស់ ៥ ថ្ងៃ។",
            "action_type": "tool_call",
            "tool_name": "calc_days",
            "tool_args": {"used_days": 5, "total_days": 18},
        }, ensure_ascii=False)
    return json.dumps({
        "thought": "ខ្ញុំមានព័ត៌មានគ្រប់គ្រាន់ពី Tool ទាំងពីរហើយ ដូច្នេះអាចឆ្លើយចម្លើយចុងក្រោយបាន។",
        "action_type": "final_answer",
        "final_answer": "តាមគោលការណ៍ឆ្នាំ ២០២៦ អ្នកមាន ១៨ ថ្ងៃ។ ប្រើអស់ ៥ ថ្ងៃ ដូច្នេះនៅសល់ **១៣ ថ្ងៃ**។",
    }, ensure_ascii=False)

# ៤. ReAct Agent Loop ជាមួយ Short-Term Sliding Memory & max_steps Guardrail
class ReActAgent:
    def __init__(self, tools: dict[str, Callable[..., str]], max_steps: int = 5, memory_size: int = 6) -> None:
        self.tools = tools
        self.max_steps = max_steps
        self.memory: deque[str] = deque(maxlen=memory_size)

    def run(self, user_goal: str) -> str:
        observations: list[str] = []
        for step_num in range(1, self.max_steps + 1):
            raw = mock_react_llm(user_goal, observations, step_num)
            decision = AgentStep.model_validate_json(raw)
            print(f"[Step {step_num}] THOUGHT: {decision.thought}")

            if decision.action_type == "final_answer":
                answer = decision.final_answer or ""
                self.memory.append(f"User: {user_goal} | Agent: {answer}")
                return answer

            # Tool Execution ជាមួយការចាប់កំហុស (Graceful Error Handling)
            tool_fn = self.tools.get(decision.tool_name or "")
            if tool_fn is None:
                obs = f"ERROR: Unknown tool '{decision.tool_name}'"
            else:
                try:
                    obs = tool_fn(**decision.tool_args)
                except Exception as exc:
                    obs = f"ERROR executing {decision.tool_name}: {exc}"

            print(f"         ACTION: {decision.tool_name}({decision.tool_args}) -> OBS: {obs}")
            observations.append(obs)

        return "Agent stopped: reached max_steps safety limit."

agent = ReActAgent(tools=TOOL_REGISTRY, max_steps=5)
final_ans = agent.run("ខ្ញុំបានប្រើថ្ងៃឈប់សម្រាកអស់ ៥ ថ្ងៃ តើខ្ញុំនៅសល់ប៉ុន្មានថ្ងៃ?")
print(f"\n=== Final Answer ===\n{final_ans}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **AI Agent** ផ្សំ **LLM (Brain)** + **Tools** + **Memory** + **ReAct Loop** (`Thought -> Action -> Observation -> Final Answer`) ដើម្បីដោះស្រាយភារកិច្ចពហុជំហានដោយស្វ័យប្រវត្តិ។
* ត្រូវកំណត់ **`max_steps`** និង **Pydantic Validation** លើរាល់ Tool Call ដើម្បីការពារ Infinite Loop និងកំហុស Arguments។
* **Multi-Agent Orchestration** (Supervisor/Router, Sequential Pipeline) និង **Human-in-the-Loop (HITL)** ធានាទាំងសមត្ថភាព និងសុវត្ថិភាពលើប្រព័ន្ធ AI កម្រិតផលិតកម្ម។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី
1. ពន្យល់ពីភាពខុសគ្នារវាង **Fixed Workflow** និង **Autonomous ReAct Agent**។ តើពេលណាដែលវិស្វករគួរជ្រើសរើសប្រើ Fixed Workflow ជំនួសឱ្យ Agent?
2. ហេតុអ្វីបានជាការកំណត់ **`max_steps`** នៅក្នុង `ReActAgent.run()` មានភាពចាំបាច់បំផុតក្នុង Production?
3. លើកឧទាហរណ៍ Tool ចំនួន $2$ ដែល **ត្រូវតែមាន Human-in-the-Loop (HITL)** មុនពេល Agent អាចដំណើរការបាន។

### ខ. លំហាត់ប្រតិបត្តិ
1. បន្ថែម Tool ថ្មីឈ្មោះ `tool_fix_error(code: str)` ទៅក្នុង `TOOL_REGISTRY` រួចបង្កើតមុខងារ `confirm_if_sensitive(tool_name)` ដែលផ្អាកសុំការបញ្ជាក់ `[y/n]` បើ `tool_name` ស្ថិតក្នុងបញ្ជី `{"delete_record", "send_refund"}`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

1. **Fixed Workflow** ដើរតាមជំហានកំណត់ជាមុន ($100\%$ Predictable, លឿន និងចំណាយតិច) ចំណែក **ReAct Agent** ឱ្យ LLM សម្រេចចិត្តជំហានបន្ទាប់ដោយថាមវន្ត។ គួរប្រើ Fixed Workflow ពេលលំហូរការងារច្បាស់លាស់ និងមិនប្រែប្រួល។
2. ការកំណត់ **`max_steps`** ការពារកុំឱ្យ Agent ជាប់ក្នុង **Infinite Loop** (ឧ. ហៅ Tool ដដែលៗពេលជួប Error) ដែលធ្វើឱ្យ Latency យូរ និងអស់ថវិកា API Tokens។
3. ឧទាហរណ៍ Tools ដែលត្រូវការ HITL៖ `issue_bank_refund(user_id, amount)` និង `delete_customer_account(user_id)` ព្រោះជាសកម្មភាពដែលមិនអាចត្រឡប់ក្រោយបាន (Irreversible Side Effects)។