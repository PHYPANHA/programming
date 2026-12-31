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
## ជំពូកទី ៤៖ ការសរសេរកូដ Python កម្រិតខ្ពស់ និងរចនាសម្ព័ន្ធទិន្នន័យសម្រាប់ AI (៣០ ម៉ោង)

### មេរៀនទី ៤.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៤៖ ការរៀបចំគម្រោង Python និងការកសាង Mini Async AI Agent Framework
*(Chapter 4 Capstone Lab: Modern Python Project Packaging, Git/uv Workflow, and Building a Mini Async AI Agent Framework)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មគម្រោង ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៤.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, `pyproject.toml`, `uv` / `venv`, `git`, `ruff`, `mypy`, `asyncio`, **Pydantic v2**, **`pytest`**, `logging`, `collections`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៤ នេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **រៀបចំរចនាសម្ព័ន្ធគម្រោង Python តាមស្តង់ដារឧស្សាហកម្ម (`src/` Layout)** ដោយប្រើប្រាស់ **`pyproject.toml`**, បរិស្ថាននិម្មិត (**Virtual Environments / `uv`**), Lockfiles និង **`.gitignore`** ដើម្បីធានាភាពដំណើរការដូចគ្នាលើគ្រប់ម៉ាស៊ីន (**Reproducibility**)។
2. **អនុវត្តលំហូរការងារ Git និងឧបករណ៍ត្រួតពិនិត្យគុណភាពកូដស្វ័យប្រវត្តិ** (Branching, `.env` Secret Safety, **`ruff`** Linter/Formatter និង **`mypy`** Static Type Checker)។
3. **សំយោគចំណេះដឹងទាំងអស់នៃជំពូកទី ៤ (មេរៀន ៤.១–៤.៤)** ដើម្បីកសាង **Mini Async AI Agent Framework** ពីសូន្យ ដែលរួមបញ្ចូល៖
   * `OrderedDict` LRU Cache ($O(1)$) និង `deque` Sliding Window Memory ($O(1)$)
   * ស្ថាបត្យកម្ម OOP (`ABC`, Composition, `@dataclass`, Async Retry Decorator)
   * ការហៅ Tools ស្របគ្នាដោយ `asyncio.gather()`, `asyncio.Semaphore()` និង `asyncio.wait_for()`
   * ការផ្ទៀងផ្ទាត់ទិន្នន័យដោយ **Pydantic v2** និង **Structured JSON Logging**
4. **សរសេរ Automated Unit Tests ជាមួយ `pytest` និង Mocking** ដើម្បីផ្ទៀងផ្ទាត់ដំណើរការ Cache, Memory, Parallel Tool Execution, Timeout និង Error Handling នៃ AI Agent Framework។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មគម្រោង Python ទំនើប (Modern Python Packaging & Architecture) — ១.៥ ម៉ោង

ការសរសេរកូដ AI ល្អក្នុងឯកសារតែមួយ (`script.py`) មិនទាន់គ្រប់គ្រាន់សម្រាប់ការងារជាក្រុម ឬការដាក់ឱ្យដំណើរការក្នុង Production ឡើយ។ វិស្វករ AI ត្រូវចេះវេចខ្ចប់កូដឱ្យមានស្តង់ដារ ងាយតំឡើង គ្មានជម្លោះកំណែបណ្ណាល័យ (Dependency Hell) និងគ្មានការលេចធ្លាយព័ត៌មានសម្ងាត់ (API Keys)។

---

### ២.១ រចនាសម្ព័ន្ធគម្រោងស្តង់ដារឧស្សាហកម្ម (`src/` Layout)

ស្តង់ដារអន្តរជាតិ (PyPA — Python Packaging Authority) ណែនាំឱ្យប្រើ **`src/` Layout** ដើម្បីញែកកូដប្រភពចេញពីឯកសារកំណត់រចនាសម្ព័ន្ធ និងឯកសារតេស្ត (ជៀសវាងការ Import កូដច្រឡំពី Root Directory ពេលរត់ `pytest`)៖

```text
mini-ai-agent/
├── pyproject.toml              # ឯកសារកំណត់រចនាសម្ព័ន្ធគម្រោងតែមួយគត់ (Dependencies, Ruff, Mypy, Pytest)
├── uv.lock                     # ឯកសារចាក់សោកំណែបណ្ណាល័យជាក់លាក់ (Exact Reproducibility)
├── .env                        # ផ្ទុក API Keys ពិត (ហាម Commit ចូល Git ជាដាច់ខាត!)
├── .env.example                # គំរូឈ្មោះអថេរបរិស្ថានគ្មានតម្លៃសម្ងាត់ (Commit ចូល Git)
├── .gitignore                  # បញ្ជីឯកសារដែល Git ត្រូវរំលង (.venv/, .env, __pycache__/, *.pt)
├── README.md                   # ឯកសារណែនាំគម្រោង និងរបៀបតំឡើង
├── src/
│   └── mini_agent/
│       ├── __init__.py
│       ├── schemas.py          # Pydantic v2 Models (Structured LLM Output, ToolResult)
│       ├── memory.py           # deque Sliding Window Memory & OrderedDict LRU Cache
│       ├── tools.py            # ABC BaseAsyncTool & Concrete Tools
│       ├── logging_config.py   # Structured JSON Logger
│       └── agent.py            # AsyncAgent Orchestrator (Semaphore, wait_for, gather)
└── tests/
    ├── test_memory.py          # Unit Tests សម្រាប់ LRU Cache & Sliding Window
    └── test_agent.py           # Unit Tests + Mocking LLM & Tools
```

---

### ២.២ ការគ្រប់គ្រងបរិស្ថាន និងកញ្ចប់កម្មវិធី (`venv`, `uv` និង `pyproject.toml`)

1. **បរិស្ថាននិម្មិត (Virtual Environment)៖**
   គម្រោង AI នីមួយៗត្រូវតែមានបរិស្ថាន Python ដាច់ដោយឡែកពីគ្នា (ឧ. គម្រោង A ប្រើ `pydantic==2.10` និង `torch==2.5` ចំណែកគម្រោង B ប្រើកំណែផ្សេង) ដើម្បីការពារការប៉ះទង្គិចកំណែបណ្ណាល័យក្នុងប្រព័ន្ធមេ (Global Python)។
   * **វិធីស្តង់ដារ Python (`venv`)៖** `python -m venv .venv` រួច Activate (`source .venv/bin/activate` លើ Linux/macOS ឬ `.venv\Scripts\activate` លើ Windows)។
   * **ស្តង់ដារឧស្សាហកម្មទំនើប (`uv` — សរសេរជាភាសា Rust លឿនជាង `pip` ១០–១០០ ដង)៖**
     * `uv init mini-ai-agent` $\to$ បង្កើតគម្រោង និង `pyproject.toml` ដោយស្វ័យប្រវត្តិ។
     * `uv add pydantic httpx` $\to$ បន្ថែមបណ្ណាល័យ និងបង្កើត `uv.lock` ស្វ័យប្រវត្តិ។
     * `uv add --dev pytest mypy ruff` $\to$ បន្ថែមឧបករណ៍សម្រាប់តែពេលអភិវឌ្ឍន៍ (Dev Dependencies)។
     * `uv run pytest` $\to$ រត់តេស្តក្នុងបរិស្ថានគម្រោងដោយស្វ័យប្រវត្តិ។
2. **`pyproject.toml` (PEP 621)៖**
   ជំនួសឯកសារចាស់ៗជាច្រើន (`setup.py`, `requirements.txt`, `.flake8`, `pytest.ini`) ដោយប្រមូលផ្តុំ Metadata គម្រោង បញ្ជី Dependencies និងការកំណត់ `ruff` / `mypy` / `pytest` ក្នុងឯកសារតែមួយ។
3. **ការចាក់សោកំណែបណ្ណាល័យ (Dependency Pinning & Lockfiles)៖**
   ការសរសេរ `pydantic` ដោយគ្មានលេខកំណែ ឬគ្មាន Lockfile (`uv.lock`) អាចធ្វើឱ្យកូដដែលដើរល្អថ្ងៃនេះ **គាំងនៅខែក្រោយ** ពេលបណ្ណាល័យចេញកំណែថ្មីដែលផ្លាស់ប្តូរ API (Breaking Changes)។

---

### ២.៣ លំហូរការងារ Git និងឧបករណ៍ធានាគុណភាពកូដ (Git, Ruff & Mypy)

| ឧបករណ៍ / ការអនុវត្ត | តួនាទីស្នូលក្នុងគម្រោង AI កម្រិតឧស្សាហកម្ម |
| :--- | :--- |
| **Git Feature Branching** | ហាមសរសេរកូដផ្ទាល់លើ `main`៖ បង្កើត Branch ថ្មី (`git checkout -b feat/add-rag-tool`) រួចបើក Pull Request ដើម្បីត្រួតពិនិត្យកូដ (Code Review)។ |
| **`.gitignore` & `.env`** | ការពារកុំឱ្យឯកសារសម្ងាត់ (`.env` API Keys), ទិន្នន័យធំៗ (`*.csv`, `*.parquet`), ទម្ងន់ម៉ូដែល (`*.pt`, `*.safetensors`) និង `.venv/` ត្រូវបាន Push ចូល GitHub។ |
| **`ruff` (Linter & Formatter)** | ត្រួតពិនិត្យកំហុសកូដ (Unused imports, Mutable defaults, Style PEP 8) និងរៀបចំទម្រង់កូដដោយស្វ័យប្រវត្តិក្នុងពេលប៉ុន្មានមិល្លីវិនាទី (`ruff check .` និង `ruff format .`)។ |
| **`mypy` (Static Type Checker)** | ត្រួតពិនិត្យភាពស៊ីសង្វាក់គ្នានៃ Type Hints ទូទាំងគម្រោងមុនពេលដាក់ដំណើរការ (`mypy src/`)។ |

---

### ២.៤ ស្ថាបត្យកម្មនៃ Mini Async AI Agent Framework (សំយោគជំពូកទី ៤ ទាំងមូល)

ដើម្បីភ្ជាប់គ្រប់មេរៀនទាំង $4$ មុនចូលជាប្រព័ន្ធតែមួយ យើងរចនាស្ថាបត្យកម្ម Modular ដូចខាងក្រោម៖

```text
  User Query
      │
      ▼
┌─────────────────────────────────────────────────────────────────┐
│                    MiniAsyncAgent Orchestrator                  │
│  1. Check LRU Cache (OrderedDict, O(1)) ───► [Cache Hit -> Return]
│  2. Append to Sliding Window Memory (deque, O(1))               │
│  3. Ask LLM Client (Protocol) ──► Validate via Pydantic v2      │
│  4. Dispatch Tools Concurrently (asyncio.gather + Semaphore     │
│     + asyncio.wait_for + return_exceptions=True)                │
│  5. Log Latency & Status (Structured JSON Logger)               │
│  6. Store Final Answer in LRU Cache & Memory                    │
└─────────────────────────────────────────────────────────────────┘
```

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ៣ ម៉ោង

### ៣.១ គំរូឯកសារ `pyproject.toml` និង `.gitignore` ស្តង់ដារសម្រាប់គម្រោង AI

```toml
# ឯកសារ៖ pyproject.toml
[project]
name = "mini-ai-agent"
version = "0.1.0"
description = "Production-style Mini Async AI Agent Framework"
readme = "README.md"
requires-python = ">=3.10"
dependencies = [
    "pydantic>=2.9.0,<3.0.0",
    "httpx>=0.27.0,<1.0.0",
]

[dependency-groups]
dev = [
    "pytest>=8.3.0",
    "pytest-asyncio>=0.24.0",
    "mypy>=1.11.0",
    "ruff>=0.6.0",
]

[tool.ruff]
line-length = 100
target-version = "py310"

[tool.ruff.lint]
select = ["E", "F", "I", "B", "UP"]  # Pycodestyle, Pyflakes, Isort, Bugbear, Pyupgrade

[tool.mypy]
python_version = "3.10"
strict = true

[tool.pytest.ini_options]
pythonpath = ["src"]
testpaths = ["tests"]
```

```gitignore
# ឯកសារ៖ .gitignore (សំខាន់បំផុតសម្រាប់គម្រោង AI/ML)
.venv/
__pycache__/
*.pyc
.pytest_cache/
.mypy_cache/
.ruff_cache/

# ព័ត៌មានសម្ងាត់ (ហាមដាច់ខាត Push ចូល Git!)
.env
*.pem
*secret*

# ឯកសារទិន្នន័យ និងទម្ងន់ម៉ូដែល AI ទំហំធំ
data/raw/
*.pt
*.pth
*.onnx
*.safetensors
*.gguf
```

---

### ៣.២ ការកសាង **Mini Async AI Agent Framework** ពេញលេញ

កូដខាងក្រោមអាចដំណើរការបានផ្ទាល់ដោយប្រើ Python 3.10+ និង `pydantic` (`pip install pydantic`) ដោយរួមបញ្ចូលរាល់គោលការណ៍វិស្វកម្មទាំងអស់នៃជំពូកទី ៤៖

```python
import asyncio
import json
import logging
import sys
import time
from abc import ABC, abstractmethod
from collections import OrderedDict, deque
from datetime import datetime, timezone
from functools import wraps
from typing import Any, Callable, Coroutine, Literal, Protocol, TypeVar

from pydantic import BaseModel, Field, ValidationError

# ==============================================================================
# ១. Structured JSON Logging (មេរៀន ៤.៤)
# ==============================================================================
class JsonFormatter(logging.Formatter):
    def format(self, record: logging.LogRecord) -> str:
        payload: dict[str, Any] = {
            "ts": datetime.now(timezone.utc).isoformat(),
            "level": record.levelname,
            "logger": record.name,
            "msg": record.getMessage(),
        }
        for key in ("query", "cache_hit", "latency_ms", "tools_run", "status"):
            if hasattr(record, key):
                payload[key] = getattr(record, key)
        return json.dumps(payload, ensure_ascii=False)

def get_agent_logger(name: str = "mini_agent") -> logging.Logger:
    logger = logging.getLogger(name)
    logger.setLevel(logging.INFO)
    if not logger.handlers:
        handler = logging.StreamHandler(sys.stdout)
        handler.setFormatter(JsonFormatter())
        logger.addHandler(handler)
    return logger

# ==============================================================================
# ២. Pydantic v2 Schemas & Protocol Interface (មេរៀន ៤.៤)
# ==============================================================================
class ToolCallSpec(BaseModel):
    tool_name: str = Field(..., min_length=1)
    argument: str = Field(..., min_length=1)

class AgentPlan(BaseModel):
    """Structured Output ដែលផ្ទៀងផ្ទាត់ផែនការពី LLM នៅពេល Runtime។"""
    reasoning: str = Field(..., min_length=3)
    tool_calls: list[ToolCallSpec] = Field(default_factory=list, max_length=5)

class ToolExecutionResult(BaseModel):
    tool_name: str
    status: Literal["OK", "TIMEOUT", "ERROR", "NOT_FOUND"]
    output: str

class AgentResponse(BaseModel):
    query: str
    from_cache: bool
    reasoning: str
    tool_results: list[ToolExecutionResult]
    final_answer: str
    latency_ms: float

class AsyncLLMProtocol(Protocol):
    async def plan_json(self, query: str, context: list[dict[str, str]], schema: dict[str, Any]) -> str: ...

# ==============================================================================
# ៣. រចនាសម្ព័ន្ធទិន្នន័យ O(1): LRU Cache & Sliding Window Memory (មេរៀន ៤.១)
# ==============================================================================
class ResponseLRUCache:
    """LRU Cache ក្នុងពេល O(1) ដោយប្រើ OrderedDict។"""
    def __init__(self, capacity: int = 128) -> None:
        self._capacity = capacity
        self._store: OrderedDict[str, AgentResponse] = OrderedDict()

    def get(self, key: str) -> AgentResponse | None:
        if key not in self._store:
            return None
        self._store.move_to_end(key)
        return self._store[key]

    def put(self, key: str, value: AgentResponse) -> None:
        if key in self._store:
            self._store.move_to_end(key)
        self._store[key] = value
        if len(self._store) > self._capacity:
            self._store.popitem(last=False)

class SlidingWindowMemory:
    """Short-term Conversation Memory ក្នុងពេល O(1) ដោយប្រើ deque(maxlen=K)។"""
    def __init__(self, max_messages: int = 6) -> None:
        self._messages: deque[dict[str, str]] = deque(maxlen=max_messages)

    def add(self, role: Literal["user", "assistant"], content: str) -> None:
        self._messages.append({"role": role, "content": content})

    def get_context(self) -> list[dict[str, str]]:
        return list(self._messages)

# ==============================================================================
# ៤. OOP Async Tools & Async Retry Decorator (មេរៀន ៤.២ & ៤.៣)
# ==============================================================================
T = TypeVar("T")

def async_retry(max_attempts: int = 2, base_delay: float = 0.05):
    """Parameterized Async Decorator សម្រាប់សាកល្បងឡើងវិញពេលជួបកំហុសបណ្តោះអាសន្ន។"""
    def decorator(func: Callable[..., Coroutine[Any, Any, T]]) -> Callable[..., Coroutine[Any, Any, T]]:
        @wraps(func)
        async def wrapper(*args: Any, **kwargs: Any) -> T:
            for attempt in range(1, max_attempts + 1):
                try:
                    return await func(*args, **kwargs)
                except RuntimeError:
                    if attempt == max_attempts:
                        raise
                    await asyncio.sleep(base_delay * (2 ** (attempt - 1)))
            raise AssertionError("Unreachable")
        return wrapper
    return decorator

class BaseAsyncTool(ABC):
    name: str
    description: str

    @abstractmethod
    async def execute(self, argument: str) -> str: ...

class DocsSearchTool(BaseAsyncTool):
    name = "search_docs"
    description = "ស្វែងរកឯកសារមេរៀនក្នុងប្រព័ន្ធ RAG"

    @async_retry(max_attempts=2, base_delay=0.02)
    async def execute(self, argument: str) -> str:
        await asyncio.sleep(0.12)  # ក្លែងធ្វើ Vector DB I/O
        return f"រកឃើញឯកសារពាក់ព័ន្ធនឹង '{argument}' ចំនួន ៣ ឯកសារ"

class MetricsSQLTool(BaseAsyncTool):
    name = "query_metrics"
    description = "ទាញយកទិន្នន័យស្ថិតិប្រព័ន្ធពី Database"

    async def execute(self, argument: str) -> str:
        await asyncio.sleep(0.15)  # ក្លែងធ្វើ SQL I/O
        return f"ស្ថិតិ '{argument}': Latency មធ្យម 145ms, Uptime 99.95%"

# ==============================================================================
# ៥. MiniAsyncAgent Orchestrator (Composition + Semaphore + wait_for + gather)
# ==============================================================================
class MiniAsyncAgent:
    def __init__(
        self,
        llm: AsyncLLMProtocol,
        tools: list[BaseAsyncTool],
        max_concurrency: int = 3,
        tool_timeout_sec: float = 0.5,
        cache_capacity: int = 64,
        memory_window: int = 6,
    ) -> None:
        self.llm = llm
        self.tools: dict[str, BaseAsyncTool] = {t.name: t for t in tools}
        self._semaphore = asyncio.Semaphore(max_concurrency)
        self.tool_timeout_sec = tool_timeout_sec
        self.cache = ResponseLRUCache(capacity=cache_capacity)
        self.memory = SlidingWindowMemory(max_messages=memory_window)
        self.logger = get_agent_logger("mini_agent")

    async def _run_single_tool(self, spec: ToolCallSpec) -> ToolExecutionResult:
        tool = self.tools.get(spec.tool_name)
        if tool is None:
            return ToolExecutionResult(
                tool_name=spec.tool_name, status="NOT_FOUND", output="រកមិនឃើញ Tool នេះទេ"
            )
        async with self._semaphore:
            try:
                out = await asyncio.wait_for(tool.execute(spec.argument), timeout=self.tool_timeout_sec)
                return ToolExecutionResult(tool_name=spec.tool_name, status="OK", output=out)
            except asyncio.TimeoutError:
                return ToolExecutionResult(
                    tool_name=spec.tool_name,
                    status="TIMEOUT",
                    output=f"លើសពេលកំណត់ {self.tool_timeout_sec}s",
                )
            except Exception as exc:
                return ToolExecutionResult(tool_name=spec.tool_name, status="ERROR", output=str(exc))

    async def ask(self, query: str) -> AgentResponse:
        clean_query = query.strip()
        if not clean_query:
            raise ValueError("សំណួរមិនអាចទទេបានទេ!")

        t0 = time.perf_counter()

        # ជំហាន ១៖ ពិនិត្យ LRU Cache O(1)
        cached = self.cache.get(clean_query)
        if cached is not None:
            elapsed = (time.perf_counter() - t0) * 1000.0
            self.logger.info("Served from LRU cache", extra={"query": clean_query, "cache_hit": True, "latency_ms": round(elapsed, 2)})
            return cached.model_copy(update={"from_cache": True, "latency_ms": round(elapsed, 2)})

        # ជំហាន ២៖ ទាញបរិបទ Memory និងសុំផែនការ JSON ពី LLM រួចផ្ទៀងផ្ទាត់ដោយ Pydantic v2
        context = self.memory.get_context()
        raw_plan = await self.llm.plan_json(clean_query, context, AgentPlan.model_json_schema())
        try:
            plan = AgentPlan.model_validate_json(raw_plan)
        except ValidationError as exc:
            self.logger.error(f"Invalid LLM JSON plan: {exc}", extra={"query": clean_query, "status": "VALIDATION_ERROR"})
            raise

        # ជំហាន ៣៖ រត់ Tools ទាំងអស់ស្របគ្នា (Parallel Async Execution)
        tool_results = list(await asyncio.gather(*(self._run_single_tool(tc) for tc in plan.tool_calls)))

        # ជំហាន ៤៖ សំយោគចម្លើយចុងក្រោយ ធ្វើបច្ចុប្បន្នភាព Memory & Cache និង Log Metrics
        summary_lines = [f"[{r.tool_name}: {r.status}] {r.output}" for r in tool_results]
        final_answer = " | ".join(summary_lines) if summary_lines else plan.reasoning
        elapsed = (time.perf_counter() - t0) * 1000.0

        response = AgentResponse(
            query=clean_query,
            from_cache=False,
            reasoning=plan.reasoning,
            tool_results=tool_results,
            final_answer=final_answer,
            latency_ms=round(elapsed, 2),
        )
        self.memory.add("user", clean_query)
        self.memory.add("assistant", final_answer)
        self.cache.put(clean_query, response)

        self.logger.info(
            "Agent execution completed",
            extra={"query": clean_query, "cache_hit": False, "tools_run": len(tool_results), "latency_ms": round(elapsed, 2)},
        )
        return response

# ==============================================================================
# ៦. Mock LLM & Demonstration
# ==============================================================================
class DemoMockLLM:
    async def plan_json(self, query: str, context: list[dict[str, str]], schema: dict[str, Any]) -> str:
        await asyncio.sleep(0.05)
        return json.dumps({
            "reasoning": "ត្រូវការស្វែងរកឯកសារ RAG និងទាញស្ថិតិប្រព័ន្ធព្រមគ្នា",
            "tool_calls": [
                {"tool_name": "search_docs", "argument": query},
                {"tool_name": "query_metrics", "argument": "rag_service"},
            ],
        })

async def main() -> None:
    agent = MiniAsyncAgent(
        llm=DemoMockLLM(),
        tools=[DocsSearchTool(), MetricsSQLTool()],
        max_concurrency=3,
        tool_timeout_sec=0.5,
    )
    print("--- សំណួរទី ១ (Cache Miss -> រត់ 2 Tools ស្របគ្នា) ---")
    r1 = await agent.ask("How does asyncio Semaphore work?")
    print(f"Answer: {r1.final_answer} (Latency: {r1.latency_ms} ms, Cache: {r1.from_cache})\n")

    print("--- សំណួរទី ២ ដដែល (Cache Hit -> O(1) ភ្លាមៗ!) ---")
    r2 = await agent.ask("How does asyncio Semaphore work?")
    print(f"Answer: {r2.final_answer} (Latency: {r2.latency_ms} ms, Cache: {r2.from_cache})")

if __name__ == "__main__":
    asyncio.run(main())
```

---

### ៣.៣ ការសរសេរ Automated Tests សម្រាប់ Framework (`tests/test_agent.py`)

```python
import asyncio
import json
import pytest
from unittest.mock import AsyncMock

# ឧបមាថា Import ពី src/mini_agent/
# from mini_agent.agent import MiniAsyncAgent, BaseAsyncTool, DocsSearchTool

class SlowTimeoutTool(BaseAsyncTool):
    name = "slow_tool"
    description = "Tool យឺតសម្រាប់តេស្ត Timeout"
    async def execute(self, argument: str) -> str:
        await asyncio.sleep(1.0)
        return "Too late"

def test_agent_handles_tool_timeout_and_caching() -> None:
    """ផ្ទៀងផ្ទាត់ថា Agent ចាប់យក Timeout ដោយមិនគាំង និងប្រើ LRU Cache ត្រឹមត្រូវ។"""
    mock_llm = AsyncMock()
    mock_llm.plan_json.return_value = json.dumps({
        "reasoning": "សាកល្បងរត់ Tool លឿន និង Tool យឺតព្រមគ្នា",
        "tool_calls": [
            {"tool_name": "search_docs", "argument": "pytest"},
            {"tool_name": "slow_tool", "argument": "report"},
        ],
    })

    agent = MiniAsyncAgent(
        llm=mock_llm,
        tools=[DocsSearchTool(), SlowTimeoutTool()],
        tool_timeout_sec=0.2,
    )

    # រត់លើកទី ១៖ ត្រូវហៅ LLM ១ ដង, DocsSearchTool -> OK, SlowTimeoutTool -> TIMEOUT
    res1 = asyncio.run(agent.ask("Test resilience"))
    statuses = {r.tool_name: r.status for r in res1.tool_results}
    assert res1.from_cache is False
    assert statuses["search_docs"] == "OK"
    assert statuses["slow_tool"] == "TIMEOUT"
    assert mock_llm.plan_json.await_count == 1

    # រត់លើកទី ២ សំណួរដដែល៖ ត្រូវបានពី Cache ដោយមិនហៅ LLM ម្តងទៀតទេ!
    res2 = asyncio.run(agent.ask("Test resilience"))
    assert res2.from_cache is True
    assert mock_llm.plan_json.await_count == 1
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ៤ (Lesson 4.5 & Chapter 4 Summary)

* **រចនាសម្ព័ន្ធគម្រោងស្តង់ដារ (`src/` Layout + `pyproject.toml` + `uv.lock` + `.gitignore`)** ធានាថាគម្រោង AI អាចដំណើរការដូចគ្នា $100\%$ លើម៉ាស៊ីនសមាជិកក្រុម និងម៉ាស៊ីនមេ Production ដោយគ្មានការលេចធ្លាយ API Keys។
* **ឧបករណ៍ធានាគុណភាពកូដ (`ruff`, `mypy`, `pytest`)** ជួយចាប់កំហុសកូដ កំហុសប្រភេទទិន្នន័យ និង Regression ដោយស្វ័យប្រវត្តិមុនពេលដាក់ដំណើរការ។
* **ការសំយោគជំពូកទី ៤ ទាំងមូល (៣០ ម៉ោង)៖**
  * *មេរៀន ៤.១ (Data Structures & Big-O)* $\to$ `OrderedDict` LRU Cache ($O(1)$) និង `deque` Sliding Window Memory ($O(1)$)។
  * *មេរៀន ៤.២ (OOP, Decorators, Generators)* $\to$ `ABC` Tools, Composition, `@async_retry` និង Streaming Pipelines។
  * *មេរៀន ៤.៣ (Asyncio & Concurrency)* $\to$ ការហៅ Tools ស្របគ្នា (`gather`), Rate Limiting (`Semaphore`) និង `wait_for` Timeout។
  * *មេរៀន ៤.៤ & ៤.៥ (Pydantic, Logging, Testing & Packaging)* $\to$ Structured LLM Outputs, JSON Observability, Mocking Tests និង `pyproject.toml` Packaging។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៤ (Chapter 4 Capstone Assessment) — ១.៥ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការដាក់កូដប្រភពក្នុងថត **`src/<package_name>/`** (`src/` Layout) ល្អជាងការដាក់ឯកសារ Python នៅ Root Directory ផ្ទាល់ ជាពិសេសនៅពេលដំណើរការតេស្តជាមួយ `pytest`?
2. ពន្យល់ពីភាពខុសគ្នារវាង **`pyproject.toml`** និង **Lockfile (`uv.lock` / `poetry.lock`)**។ ហេតុអ្វីបានជាគម្រោង Production ត្រូវការទាំងពីរ?
3. ក្នុង `MiniAsyncAgent` (ផ្នែក ៣.២) ប្រសិនបើអ្នកប្រើប្រាស់សួរសំណួរដដែលជាលើកទី $2$ តើ Time Complexity នៃការឆ្លើយតបគឺជាអ្វី? ហើយហេតុអ្វីបានជាយើងត្រូវប្រើ `cached.model_copy(update=...)` ជំនួសឱ្យការកែប្រែ `cached.from_cache = True` ដោយផ្ទាល់លើ Object ក្នុង Cache?
4. ហេតុអ្វីបានជាគម្រោង AI ត្រូវដាក់ឯកសារ `.env`, `*.pt` និង `.venv/` ចូលក្នុង **`.gitignore`**? តើត្រូវផ្តល់ព័ត៌មានអំពីអថេរបរិស្ថានទៅមិត្តរួមក្រុមយ៉ាងដូចម្តេចប្រសិនបើ `.env` មិនត្រូវបាន Push ចូល Git?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (ការលេចធ្លាយ API Key ចូល Git Repository)៖** និស្សិតម្នាក់បាន Commit ឯកសារ `.env` ដែលមាន `GEMINI_API_KEY=AIzaSyRealSecret999` ចូលទៅក្នុង Public GitHub Repository ដោយចៃដន្យ។ បន្ទាប់មកគាត់បានបន្ថែម `.env` ទៅក្នុង `.gitignore` ហើយធ្វើ Commit ថ្មីមួយទៀត ដោយគិតថា API Key នោះមានសុវត្ថិភាពវិញហើយ។
* **សំណួរ៖**
  1. ហេតុអ្វីបានជាការបន្ថែម `.env` ចូល `.gitignore` ក្រោយពេល Commit រួច **មិនអាច** លុប API Key ចេញពី Git History ឬការពារសុវត្ថិភាពបានឡើយ?
  2. តើជំហានបន្ទាន់ទី $1$ ដែលវិស្វករត្រូវធ្វើភ្លាមៗគឺជាអ្វី? និងត្រូវប្រើពាក្យបញ្ជា Git អ្វីដើម្បីឈប់តាមដាន `.env` ពី Index (`git rm --cached .env`)?

**ករណីទី ២ (Dependency Version Conflict & "Works on My Machine")៖** វិស្វករម្នាក់សរសេរឯកសារ `requirements.txt` ដែលមានតែឈ្មោះបណ្ណាល័យគ្មានលេខកំណែ៖
```text
pydantic
httpx
pytest
```
៦ ខែក្រោយមក ពេលដាក់កូដលើម៉ាស៊ីនមេថ្មី (CI/CD Server) កម្មវិធីគាំងទាំងស្រុងដោយសារកំណែថ្មីនៃបណ្ណាល័យបានប្តូរឈ្មោះ Method។
* **សំណួរ៖** តើត្រូវកែសម្រួលការគ្រប់គ្រង Dependencies ក្នុង `pyproject.toml` និងប្រើ Lockfile យ៉ាងដូចម្តេចដើម្បីបញ្ចប់បញ្ហា *"Works on my machine"* នេះជារៀងរហូត?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៤ (Chapter 4 Capstone Labs)

1. **លំហាត់ទី ១ (ពង្រីក MiniAsyncAgent ដោយបន្ថែម `SafeCalculatorTool` និង Unit Tests)៖**
   * បង្កើតថ្នាក់កូនថ្មីឈ្មោះ `SafeCalculatorTool(BaseAsyncTool)` (`name = "calculator"`) ដែលគាំទ្រការគណនាប្រមាណវិធីសាមញ្ញ (`+`, `-`, `*`, `/`) ដោយសុវត្ថិភាព (ហាមប្រើ `eval()` ដោយផ្ទាល់លើអក្សរណាក៏បាន — ត្រូវប្រើ `ast.parse` ឬពិនិត្យតួអក្សរអនុញ្ញាតត្រឹម `0123456789+-*/(). ` និងការពារ `ZeroDivisionError`)។
   * ចុះឈ្មោះ Tool នេះចូលក្នុង `MiniAsyncAgent` រួចសរសេរ Unit Tests យ៉ាងតិច $2$ ករណី (ករណីគណនាត្រឹមត្រូវ `"12 * 5 + 8"` និងករណីគ្រោះថ្នាក់/ខុស `"__import__('os').system('ls')"` ឬ `"10 / 0"`) ដើម្បីផ្ទៀងផ្ទាត់ថា Agent ចាប់កំហុសជា `status="ERROR"` ដោយមិនគាំងកម្មវិធី។
2. **លំហាត់ទី ២ (ការបន្ថែម Async Streaming Method `ask_stream` ដល់ `MiniAsyncAgent`)៖**
   * បន្ថែម Method `async def ask_stream(self, query: str) -> AsyncIterator[str]:` ទៅក្នុង `MiniAsyncAgent` ដែលហៅ `await self.ask(query)` រួច `yield` ពាក្យនីមួយៗនៃ `final_answer` ម្តងមួយៗជាមួយ `await asyncio.sleep(0.02)` ដើម្បីក្លែងធ្វើ Token Streaming ដល់អ្នកប្រើប្រាស់។
   * សរសេរកូដសាកល្បងអានលទ្ធផលដោយប្រើ `async for chunk in agent.ask_stream("..."):`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការប្រើ **`src/` Layout** បង្ខំឱ្យ `pytest` និងអ្នកអភិវឌ្ឍន៍ Import កញ្ចប់កូដដែលបានតំឡើងត្រឹមត្រូវ (`editable install: uv pip install -e .`) ជំនួសឱ្យការ Import ឯកសារចៃដន្យពី Current Working Directory។ វាជួយរកឃើញកំហុស Packaging (ដូចជា ភ្លេច `__init__.py` ឬភ្លេចបញ្ចូលឯកសារទិន្នន័យ) មុនពេលចែកចាយកម្មវិធី។
2. **`pyproject.toml`** កំណត់កម្រិតកំណែអប្បបរមា/អតិបរមាដែលគម្រោងគាំទ្រ (ឧ. `pydantic>=2.9,<3.0` — Abstract Dependencies) ចំណែក **Lockfile (`uv.lock`)** កត់ត្រាលេខកំណែជាក់លាក់បេះបិទ និង Cryptographic Hash នៃគ្រប់បណ្ណាល័យមេ និងបណ្ណាល័យរងទាំងអស់ (Transitive Dependencies) ដើម្បីធានាថាគ្រប់ម៉ាស៊ីន និង Production Container តំឡើងកូដដូចគ្នា $100\%$។
3. ពេល Cache Hit ការទាញយកចម្លើយពី `OrderedDict` ចំណាយពេល **$O(1)$**។ យើងប្រើ `cached.model_copy(update=...)` ដើម្បីបង្កើត Object ថ្មី (Immutability) ជៀសវាងការកែប្រែ Object ដើមក្នុង Cache ដោយផ្ទាល់ (Side Effect) ដែលអាចធ្វើឱ្យតម្លៃ `latency_ms` ឬស្ថានភាពផ្សេងទៀតច្របូកច្របល់នៅពេលមាន Concurrent Requests ច្រើនចូលប្រើព្រមគ្នា។
4. `.env` ផ្ទុក API Keys សម្ងាត់, `*.pt` មានទំហំធំរាប់ GB (មិនសមស្របនឹង Git) និង `.venv/` អាស្រ័យលើ OS/ម៉ាស៊ីននីមួយៗ។ ដើម្បីប្រាប់មិត្តរួមក្រុមពីអថេរបរិស្ថានដែលត្រូវការ យើងបង្កើតឯកសារ **`.env.example`** ដែលមានតែឈ្មោះ Keys គ្មានតម្លៃពិត (ឧ. `GEMINI_API_KEY=your_api_key_here`) រួច Commit `.env.example` ចូល Git។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Leaked API Key in Git)៖**
   * `.gitignore` អនុវត្តបានតែលើឯកសារថ្មីដែលមិនទាន់ Track ប៉ុណ្ណោះ។ Commit ចាស់ៗនៅក្នុង Git History នៅតែរក្សាទុក `.env` ជារៀងរហូត ហើយ Bots លើអ៊ីនធឺណិតអាចស្កេនយក API Key ពី Public Repo ក្នុងរយៈពេលប៉ុន្មានវិនាទី។
   * **ជំហានបន្ទាន់ទី ១ (សំខាន់បំផុត)៖** ត្រូវចូលទៅ **លុបចោល/ប្តូរ API Key នោះភ្លាមៗ (Revoke & Rotate Key)** នៅលើ Dashboard របស់អ្នកផ្តល់សេវា! បន្ទាប់មកទើបប្រើ `git rm --cached .env` (និងសម្អាត History ដោយ `git filter-repo` បើចាំបាច់)។
2. **ករណីទី ២ (Dependency Pinning)៖**
   * ក្នុង `pyproject.toml` ត្រូវកំណត់ Upper & Lower Bounds (ឧ. `pydantic>=2.9.0,<3.0.0`, `httpx>=0.27.0,<1.0.0`) និងប្រើ `uv lock` (ឬ `uv sync --frozen` ក្នុង CI/CD/Docker) ដើម្បីបង្កើត និងប្រើប្រាស់ Lockfile ជាកំហិត។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 4 Capstone Lab Solutions)

```python
import ast
import asyncio
import json
import operator
from typing import AsyncIterator
from unittest.mock import AsyncMock

# --- ដំណោះស្រាយលំហាត់ទី ១៖ SafeCalculatorTool (ប្រើ AST គ្មាន eval() គ្រោះថ្នាក់) ---
_ALLOWED_OPS = {
    ast.Add: operator.add,
    ast.Sub: operator.sub,
    ast.Mult: operator.mul,
    ast.Div: operator.truediv,
    ast.USub: operator.neg,
}

def _safe_eval_node(node: ast.AST) -> float:
    if isinstance(node, ast.Constant) and isinstance(node.value, (int, float)):
        return float(node.value)
    if isinstance(node, ast.UnaryOp) and type(node.op) in _ALLOWED_OPS:
        return _ALLOWED_OPS[type(node.op)](_safe_eval_node(node.operand))
    if isinstance(node, ast.BinOp) and type(node.op) in _ALLOWED_OPS:
        left = _safe_eval_node(node.left)
        right = _safe_eval_node(node.right)
        return _ALLOWED_OPS[type(node.op)](left, right)
    raise ValueError("កន្សោមគណិតវិទ្យាមិនត្រូវបានអនុញ្ញាត (Unsafe Expression)!")

class SafeCalculatorTool(BaseAsyncTool):
    name = "calculator"
    description = "គណនាប្រមាណវិធីនព្វន្ត (+, -, *, /) ដោយសុវត្ថិភាព"

    async def execute(self, argument: str) -> str:
        await asyncio.sleep(0.01)
        tree = ast.parse(argument.strip(), mode="eval")
        result = _safe_eval_node(tree.body)
        return f"{argument.strip()} = {result:g}"

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ពង្រីក MiniAsyncAgent ដោយបន្ថែម ask_stream ---
class StreamingMiniAsyncAgent(MiniAsyncAgent):
    async def ask_stream(self, query: str) -> AsyncIterator[str]:
        response = await self.ask(query)
        for word in response.final_answer.split():
            await asyncio.sleep(0.02)
            yield word + " "

# --- Unit Tests & Verification ---
async def verify_capstone_labs() -> None:
    mock_llm = AsyncMock()
    mock_llm.plan_json.side_effect = [
        json.dumps({
            "reasoning": "គណនាលេខ និងតេស្តករណីគ្រោះថ្នាក់/ចែកនឹងសូន្យ",
            "tool_calls": [
                {"tool_name": "calculator", "argument": "12 * 5 + 8"},
                {"tool_name": "calculator", "argument": "10 / 0"},
                {"tool_name": "calculator", "argument": "__import__('os').system('ls')"},
            ],
        }),
    ]

    agent = StreamingMiniAsyncAgent(llm=mock_llm, tools=[SafeCalculatorTool()])
    res = await agent.ask("Run calculator checks")

    assert res.tool_results[0].status == "OK" and "68" in res.tool_results[0].output
    assert res.tool_results[1].status == "ERROR"  # ZeroDivisionError caught gracefully
    assert res.tool_results[2].status == "ERROR"  # Code injection blocked safely
    print("=== Lab 1 PASSED: SafeCalculatorTool Results ===")
    for r in res.tool_results:
        print(f"  [{r.status:5}] {r.output}")

    print("\n=== Lab 2: Async Token Streaming (ask_stream from Cache) ===")
    print("  Stream: ", end="", flush=True)
    async for chunk in agent.ask_stream("Run calculator checks"):
        print(chunk, end="", flush=True)
    print()

if __name__ == "__main__":
    asyncio.run(verify_capstone_labs())
```