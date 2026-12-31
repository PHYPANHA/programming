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

### មេរៀនទី ៤.២៖ ការសរសេរកម្មវិធីតម្រង់ទិសវត្ថុ (OOP), Functional Programming, Decorators និង Generators សម្រាប់ AI
*(Object-Oriented Programming, Functional Programming, Decorators, and Generators for AI)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, Standard Library (`abc`, `dataclasses`, `functools`, `contextlib`, `typing`, `sys`, `time`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **រចនាស្ថាបត្យកម្មកូដ AI តាមបែប OOP ប្រកបដោយវិជ្ជាជីវៈ** ដោយប្រើប្រាស់ **Abstract Base Classes (`abc.ABC`)**, **Composition over Inheritance**, **Dataclasses (`@dataclass`)** និង **Magic/Dunder Methods** (`__call__`, `__len__`, `__getitem__`) ដូចស្តង់ដាររបស់ PyTorch (`nn.Module`, `Dataset`) និង AI Agent Frameworks។
2. **អនុវត្តគោលការណ៍ Functional Programming** (Pure Functions, Immutability, `map`, `filter`, `functools.partial`) ដើម្បីកសាងបំពង់បំប្លែងទិន្នន័យ (Data Preprocessing Pipelines) ដែលស្អាត គ្មាន Side Effects និងងាយស្រួលធ្វើតេស្ត។
3. **សរសេរ និងប្រើប្រាស់ Decorators (រួមទាំង Parameterized Decorators) និង Context Managers (`with`)** ដើម្បីដោះស្រាយបញ្ហាវិស្វកម្ម AI ជាក់ស្តែង ដូចជា **API Retry with Exponential Backoff**, **Latency Profiling**, **Logging** និងការគ្រប់គ្រងធនធាន (Resource Management)។
4. **ប្រើប្រាស់ Generators (`yield`) និង Lazy Evaluation** ដើម្បីដំណើរការទិន្នន័យខ្នាតធំ (GBs/TBs នៃអត្ថបទ ឬរូបភាព) ដោយប្រើអង្គចងចាំត្រឹម **$O(1)$** និងជៀសវាងកំហុសអស់អង្គចងចាំ (Out of Memory — OOM)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

ការសរសេរកូដក្នុង Jupyter Notebook ដើម្បីសាកល្បងគំនិត (Prototyping) មានភាពខុសគ្នាឆ្ងាយពីការកសាងប្រព័ន្ធ Machine Learning និង AI Agent កម្រិតឧស្សាហកម្ម (Production)។ Frameworks ទំនើបទាំងអស់ដូចជា **PyTorch**, **Scikit-Learn**, **LangChain** និង **Hugging Face** សុទ្ធតែត្រូវបានកសាងឡើងដោយផ្អែកលើលក្ខណៈពិសេសកម្រិតខ្ពស់របស់ Python ទាំង $4$ គឺ **OOP**, **Functional Programming**, **Decorators/Context Managers** និង **Generators**។

---

### ២.១ ការសរសេរកម្មវិធីតម្រង់ទិសវត្ថុសម្រាប់ប្រព័ន្ធ AI (OOP for AI Architecture)

#### ១. គោលការណ៍ស្នូលទាំង ៤ និង "Composition over Inheritance"
* **Encapsulation (ការវេចខ្ចប់)៖** លាក់ព័ត៌មានផ្ទៃក្នុង (ឧ. `_weights`, `_api_key`) និងបើកឱ្យប្រើតែ Methods សាធារណៈដែលមានសុវត្ថិភាព (`fit`, `predict`, `run`)។
* **Abstraction (អរូបីកម្ម) តាមរយៈ `abc.ABC`៖** កំណត់ "កិច្ចសន្យា" (Interface) ដោយប្រើ `@abstractmethod` ដើម្បីបង្ខំឱ្យគ្រប់ថ្នាក់កូនទាំងអស់ (ឧ. គ្រប់ `AgentTool` ឬ `EmbeddingModel`) ត្រូវតែមាន Method ស្តង់ដារដូចគ្នា។
* **Polymorphism (ពហុទម្រង់)៖** AI Agent អាចហៅ `tool.execute(query)` លើឧបករណ៍ណាមួយក៏បាន (`WebSearchTool`, `CalculatorTool`, `SQLTool`) ដោយមិនបាច់សរសេរ `if/elif` ច្រើនជាន់។
* **Composition over Inheritance៖** ក្នុងវិស្វកម្ម AI ជំនួសឱ្យការបង្កើតមរតកថ្នាក់ជ្រៅពេក (Deep Inheritance Tree) គេនិយមប្រើ **Composition** ("Has-a" relationship) ពោលគឺផ្គុំសមាសភាគឯករាជ្យចូលគ្នា (ឧ. `AIAgent` **មាន** `llm`, `memory` និង `tools` ដែលអាចដោះដូរបានយ៉ាងងាយស្រួល)។

#### ២. Magic / Dunder Methods ដែលប្រើញឹកញាប់បំផុតក្នុង AI
Dunder (Double Underscore) Methods អនុញ្ញាតឱ្យ Object របស់យើងដំណើរការដូចប្រភេទទិន្នន័យដើមរបស់ Python៖

| Dunder Method | របៀបហៅប្រើ | ការប្រើប្រាស់ស្នូលក្នុង PyTorch / ML Frameworks |
| :--- | :--- | :--- |
| `__init__(self, ...)` | `obj = MyModel()` | កំណត់តម្លៃ Hyperparameters និងបង្កើតស្រទាប់ (Layers) |
| `__call__(self, x)` | `y = model(x)` | ធ្វើឱ្យ Object អាចហៅប្រើដូច Function (`nn.Module` ហៅ `forward()` ខាងក្នុង `__call__`) |
| `__len__(self)` | `len(dataset)` | ប្រាប់ `DataLoader` ពីចំនួនគំរូទិន្នន័យសរុបក្នុង `Dataset` |
| `__getitem__(self, i)` | `dataset[i]` | ទាញយកគំរូទិន្នន័យទី $i$ (ឬចំណិត Slice) តាមតម្រូវការ |
| `__repr__(self)` | `print(model)` | បង្ហាញព័ត៌មានរចនាសម្ព័ន្ធច្បាស់លាស់សម្រាប់ Debugging |
| `__enter__` / `__exit__` | `with ctx:` | គ្រប់គ្រងធនធានស្វ័យប្រវត្តិ (ដូច `with torch.no_grad():` ឬការបើក/បិទ Database) |

#### ៣. `@dataclass` សម្រាប់រចនាសម្ព័ន្ធទិន្នន័យស្អាត
`@dataclass` (ពីម៉ូឌុល `dataclasses`) បង្កើត `__init__`, `__repr__` និង `__eq__` ដោយស្វ័យប្រវត្តិ។ ការបន្ថែម `frozen=True` ធ្វើឱ្យ Object ក្លាយជា **Immutable** (មិនអាចកែប្រែបាន និងអាចធ្វើ Hash បាន) ហើយ `slots=True` (Python 3.10+) កាត់បន្ថយការប្រើប្រាស់ RAM បានប្រហែល $40\%$–$50\%$ នៅពេលបង្កើត Object រាប់លាន (ដូចជា Document Chunks ក្នុង RAG)។

---

### ២.២ Functional Programming សម្រាប់បំពង់ទិន្នន័យ (Data Pipelines)

**Functional Programming (FP)** ផ្តោតលើការបំប្លែងទិន្នន័យតាមរយៈខ្សែសង្វាក់នៃអនុគមន៍ ដោយគោរពគោលការណ៍ស្នូល $2$៖
1. **Pure Functions (អនុគមន៍សុទ្ធ)៖** ចំពោះទិន្នន័យបញ្ចូលដូចគ្នា តែងតែផ្តល់លទ្ធផលដូចគ្នាជានិច្ច និង **គ្មាន Side Effects** (មិនកែប្រែអថេរសកល ឬកែប្រែទិន្នន័យដើម In-place)។
2. **Higher-Order Functions៖** អនុគមន៍ដែលអាចទទួលយកអនុគមន៍ផ្សេងជា Parameter ឬត្រឡប់អនុគមន៍ថ្មីមកវិញ៖
   * `map(func, iterable)`៖ អនុវត្ត `func` លើគ្រប់ធាតុទាំងអស់ (Lazy Iterator)។
   * `filter(pred, iterable)`៖ ជ្រើសរើសយកតែធាតុដែល `pred(x)` ជា `True` (Lazy Iterator)។
   * `functools.partial(func, arg=val)`៖ ចាក់សោប៉ារ៉ាម៉ែត្រខ្លះនៃអនុគមន៍មួយ ដើម្បីបង្កើតអនុគមន៍ថ្មីដែលងាយប្រើក្នុង Pipeline ឬ `DataLoader(collate_fn=...)`។

---

### ២.៣ Decorators និង Context Managers (`with`)

#### ១. Decorators (`@decorator`)
**Decorator** គឺជា Higher-Order Function ដែលរុំព័ទ្ធ (Wrap) អនុគមន៍ផ្សេងទៀតដើម្បីបន្ថែមមុខងារថ្មី (ដូចជា Timing, Logging, Caching, Retry, Access Control) **ដោយមិនចាំបាច់កែប្រែកូដខាងក្នុងនៃអនុគមន៍ដើមឡើយ** (គោរពគោលការណ៍ Open/Closed Principle)។
* **ច្បាប់វិស្វកម្មចាំបាច់៖** ត្រូវប្រើ **`@functools.wraps(func)`** លើអនុគមន៍ `wrapper` ខាងក្នុងជានិច្ច ដើម្បីរក្សាឈ្មោះដើម (`__name__`), Docstring (`__doc__`) និង Type Annotations នៃអនុគមន៍ដើម (សំខាន់ខ្លាំងនៅពេល AI Agent អាន Docstring នៃ Tool ដើម្បីដឹងពីរបៀបប្រើវា!)។
* **Parameterized Decorator៖** ដើម្បីបញ្ជូនប៉ារ៉ាម៉ែត្រចូល Decorator (ឧ. `@retry(max_attempts=3, base_delay=1.0)`) យើងត្រូវសរសេរអនុគមន៍ $3$ ជាន់៖ `decorator_factory(params) -> decorator(func) -> wrapper(*args, **kwargs)`។

#### ២. Context Managers (`with ... as ...`)
Context Manager ធានាថាសកម្មភាពបោសសម្អាត (Cleanup ដូចជា ការបិទឯកសារ ការបិទការតភ្ជាប់ Database ឬការបើក `grad` ឡើងវិញក្នុង `torch.no_grad()`) **នឹងតែងតែត្រូវបានអនុវត្តជានិច្ច** ទោះបីជាមានកំហុស (`Exception`) កើតឡើងនៅពាក់កណ្តាលកូដក៏ដោយ។ យើងអាចបង្កើតវាបាន $2$ របៀប៖
1. តាមថ្នាក់ OOP ដោយសរសេរ `__enter__` និង `__exit__`។
2. តាម Decorator `@contextlib.contextmanager` ដោយប្រើ `try ... yield ... finally` (ខ្លី និងស្អាតជាង)។

---

### ២.៤ Generators, Iterators និង Lazy Evaluation

នៅពេលហ្វឹកហាត់ម៉ូដែល AI ឬបង្កើត Index សម្រាប់ប្រព័ន្ធ RAG ឯកសារទិន្នន័យ (ដូចជា JSONL, CSV ឬ Corpus អត្ថបទ) ជារឿយៗមានទំហំធំជាងអង្គចងចាំ RAM ($50\text{ GB}$ ដល់រាប់ $\text{TB}$)។
* **Eager Evaluation (`list` / List Comprehension `[f(x) for x in data]`)៖** គណនា និងផ្ទុកធាតុទាំង $n$ ក្នុង RAM ព្រមគ្នា $\implies$ **Space Complexity $= O(n)$** (ងាយគាំង OOM)។
* **Lazy Evaluation (Generator Function ប្រើ `yield` ឬ Generator Expression `(f(x) for x in data)`)៖** គណនា និងផលិតទិន្នន័យ **ម្តងតែ $1$ ធាតុ** នៅពេលត្រូវការ (`next(gen)` ឬក្នុង `for` loop) រួចបង្កកស្ថានភាពអថេរក្នុងមូលដ្ឋាន (Suspended Frame) រង់ចាំការហៅបន្ទាប់ $\implies$ **Space Complexity $= O(1)$**!

| លក្ខណៈប្រៀបធៀប | List Comprehension (`[... ]`) | Generator Expression (`(... )`) / `yield` |
| :--- | :---: | :---: |
| **របៀបគណនា** | Eager (គណនាទាំងអស់ភ្លាមៗ) | Lazy (គណនាតាមតម្រូវការ On-Demand) |
| **Space Complexity** | $O(n)$ | **$O(1)$** |
| **អាចប្រើ Index (`a[5]`) ឬ `len()`?** | បាទ/ចាស | ទេ |
| **អាចឆ្លងកាត់ Loop ច្រើនដង?** | បាទ/ចាស | **ទេ (អស់តម្លៃក្រោយឆ្លងកាត់ $1$ ជុំ — Single-Use)** |
| **ការប្រើប្រាស់ក្នុង AI** | ទិន្នន័យតូចៗដែលត្រូវការ Random Indexing | Streaming Datasets, Text Chunking, Mini-batch Yielding |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ស្ថាបត្យកម្ម OOP សម្រាប់ AI Agent Tools (`ABC`, `@dataclass`, `__call__`) និង Custom Dataset

```python
from abc import ABC, abstractmethod
from dataclasses import dataclass, field
from typing import Any

# ១. ប្រើ @dataclass(frozen=True, slots=True) ដើម្បីរក្សាលទ្ធផល Tool ឱ្យមានសុវត្ថិភាព និងសន្សំ RAM
@dataclass(frozen=True, slots=True)
class ToolResult:
    tool_name: str
    output: str
    success: bool = True

# ២. កំណត់ Abstract Interface សម្រាប់គ្រប់ AI Agent Tools
class BaseAgentTool(ABC):
    name: str
    description: str

    @abstractmethod
    def run(self, query: str) -> str:
        """គ្រប់ថ្នាក់កូនទាំងអស់ត្រូវតែសរសេរ Method នេះជាកំហិត។"""
        ...

    def __call__(self, query: str) -> ToolResult:
        """អនុញ្ញាតឱ្យហៅ tool('2 + 2') ដោយផ្ទាល់ ព្រមទាំងចាប់ Error ដោយសុវត្ថិភាព។"""
        try:
            res = self.run(query)
            return ToolResult(tool_name=self.name, output=res, success=True)
        except Exception as exc:
            return ToolResult(tool_name=self.name, output=f"Error: {exc}", success=False)

class WordCountTool(BaseAgentTool):
    name = "word_counter"
    description = "រាប់ចំនួនពាក្យក្នុងប្រយោគ"

    def run(self, query: str) -> str:
        return f"ចំនួនពាក្យសរុប៖ {len(query.split())}"

class UpperCaseTool(BaseAgentTool):
    name = "uppercase_converter"
    description = "បម្លែងអក្សរអង់គ្លេសទៅជាអក្សរធំ"

    def run(self, query: str) -> str:
        return query.upper()

# ៣. ប្រើ Composition (Agent "has" a dictionary of tools)
@dataclass
class SimpleAgent:
    agent_name: str
    tools: dict[str, BaseAgentTool] = field(default_factory=dict)

    def register_tool(self, tool: BaseAgentTool) -> None:
        self.tools[tool.name] = tool

    def execute(self, tool_name: str, query: str) -> ToolResult:
        if tool_name not in self.tools:
            return ToolResult(tool_name=tool_name, output="Tool not found", success=False)
        return self.tools[tool_name](query)  # ហៅ __call__ ដោយផ្ទាល់ (Polymorphism)

agent = SimpleAgent(agent_name="KhmerAssistant")
agent.register_tool(WordCountTool())
agent.register_tool(UpperCaseTool())

print("=== ១. OOP AI Agent Tool Execution ===")
print(" ", agent.execute("word_counter", "Python OOP makes AI systems modular"))
print(" ", agent.execute("uppercase_converter", "hello ai agent"))

# ៤. Custom Dataset តាមស្តង់ដារ PyTorch (__len__ និង __getitem__)
class TextClassificationDataset:
    def __init__(self, texts: list[str], labels: list[int]) -> None:
        if len(texts) != len(labels):
            raise ValueError("ចំនួន texts និង labels ត្រូវតែស្មើគ្នា!")
        self._texts = texts
        self._labels = labels

    def __len__(self) -> int:
        return len(self._texts)

    def __getitem__(self, idx: int) -> tuple[str, int]:
        return self._texts[idx], self._labels[idx]

ds = TextClassificationDataset(["AI is great", "Spam offer now", "PyTorch rocks"], [1, 0, 1])
print(f"\n=== ២. Custom Dataset (__len__ & __getitem__) ===")
print(f"  Dataset Length: {len(ds)} | Sample [1]: {ds[1]}")
```

---

### ៣.២ Parameterized Decorator (`@retry_with_backoff`) និង Context Manager (`@contextmanager`) សម្រាប់ LLM APIs

ក្នុងប្រព័ន្ធ AI Production ការហៅ LLM APIs ជារឿយៗអាចជួបកំហុសបណ្តោះអាសន្ន (Rate Limit 429 ឬ Network Timeout)។ Decorator `@retry_with_backoff` ជួយសាកល្បងឡើងវិញដោយស្វ័យប្រវត្តិជាមួយពេលរង់ចាំកើនតាមអិចស្ប៉ូណង់ស្យែល ($t = \text{base} \times 2^{\text{attempt}}$)៖

```python
import time
from contextlib import contextmanager
from functools import wraps
from typing import Callable, Iterator, TypeVar, ParamSpec

P = ParamSpec("P")
R = TypeVar("R")

# ១. Parameterized Decorator: Retry with Exponential Backoff
def retry_with_backoff(max_attempts: int = 3, base_delay: float = 0.05) -> Callable[[Callable[P, R]], Callable[P, R]]:
    def decorator(func: Callable[P, R]) -> Callable[P, R]:
        @wraps(func)  # រក្សា __name__ និង __doc__ នៃអនុគមន៍ដើម
        def wrapper(*args: P.args, **kwargs: P.kwargs) -> R:
            for attempt in range(1, max_attempts + 1):
                try:
                    return func(*args, **kwargs)
                except RuntimeError as err:
                    if attempt == max_attempts:
                        print(f"  [FAILED] '{func.__name__}' បរាជ័យក្រោយ {max_attempts} ដង។")
                        raise
                    delay = base_delay * (2 ** (attempt - 1))
                    print(f"  [RETRY {attempt}/{max_attempts}] ជួបកំហុស ({err}) -> រង់ចាំ {delay:.2f}s...")
                    time.sleep(delay)
            raise AssertionError("Unreachable")
        return wrapper
    return decorator

# ២. Context Manager វាស់ពេលវេលាដំណើរការប្លុកកូដ (Profiling)
@contextmanager
def measure_latency(task_name: str) -> Iterator[None]:
    start = time.perf_counter()
    try:
        yield
    finally:
        elapsed_ms = (time.perf_counter() - start) * 1000.0
        print(f"  [TIMER] '{task_name}' ចំណាយពេលសរុប: {elapsed_ms:.2f} ms")

# សាកល្បងក្លែងធ្វើ LLM API ដែលបរាជ័យ 2 ដងដំបូង រួចជោគជ័យនៅលើកទី 3
call_counter = 0

@retry_with_backoff(max_attempts=4, base_delay=0.02)
def call_llm_api(prompt: str) -> str:
    """ផ្ញើ Prompt ទៅកាន់ LLM API និងទទួលចម្លើយ។"""
    global call_counter
    call_counter += 1
    if call_counter < 3:
        raise RuntimeError("HTTP 429 Rate Limit Exceeded")
    return f"LLM Response to '{prompt}'"

print("=== Decorator (@retry_with_backoff) + Context Manager ===")
with measure_latency("LLM API Call"):
    answer = call_llm_api("Explain Decorators")
print(f"  Result: {answer}")
print(f"  Preserved Function Name: {call_llm_api.__name__} | Doc: {call_llm_api.__doc__}")
```

---

### ៣.៣ បំពង់ទិន្នន័យ Lazy Streaming (`yield` Generators + Functional Pipelines) ក្នុងអង្គចងចាំ $O(1)$

```python
import sys
from functools import partial
from typing import Iterator

# ១. ប្រៀបធៀបទំហំ RAM រវាង List Comprehension [O(n)] និង Generator Expression [O(1)]
N = 500_000
eager_list = [x * x for x in range(N)]
lazy_gen = (x * x for x in range(N))

print("=== ១. Memory Comparison (N = 500,000 elements) ===")
print(f"  List Comprehension RAM : {sys.getsizeof(eager_list):>10,} bytes (~{sys.getsizeof(eager_list)/1e6:.2f} MB)")
print(f"  Generator Express. RAM : {sys.getsizeof(lazy_gen):>10,} bytes (O(1) Constant!)\n")

# ២. ខ្សែសង្វាក់ Lazy Generator Pipeline សម្រាប់ RAG Document Chunking & Batching
def stream_raw_documents(n_docs: int) -> Iterator[str]:
    """ក្លែងធ្វើការអានឯកសារធំៗពី Disk ម្តង ១ ជួរ (O(1) RAM)។"""
    for i in range(n_docs):
        yield f"  Document #{i}:   Python Generators save   MEMORY in AI Pipelines!  "

def normalize_text(text: str, lowercase: bool = True) -> str:
    """Pure Function សម្អាតដកឃ្លាស្ទួន និងបម្លែងអក្សរ។"""
    cleaned = " ".join(text.strip().split())
    return cleaned.lower() if lowercase else cleaned

def batch_generator(stream: Iterator[str], batch_size: int) -> Iterator[list[str]]:
    """ប្រមូលធាតុពីស្ទ្រីមបង្កើតជា Mini-batches ទំហំ batch_size ដោយមិនផ្ទុកទិន្នន័យទាំងអស់ក្នុង RAM។"""
    batch: list[str] = []
    for item in stream:
        batch.append(item)
        if len(batch) == batch_size:
            yield batch
            batch = []
    if batch:
        yield batch

# ផ្គុំ Functional Pipeline ដោយប្រើ partial + map + filter + batch_generator (ទាំងអស់ជា Lazy!)
clean_fn = partial(normalize_text, lowercase=True)
raw_stream = stream_raw_documents(n_docs=5)
cleaned_stream = map(clean_fn, raw_stream)
non_empty_stream = filter(lambda s: len(s) > 10, cleaned_stream)
batches = batch_generator(non_empty_stream, batch_size=2)

print("=== ២. Lazy Streaming Data Pipeline (Batch Size = 2) ===")
for batch_idx, batch in enumerate(batches, start=1):
    print(f"  Batch {batch_idx}: {batch}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **OOP សម្រាប់ AI** ប្រើ `abc.ABC` ដើម្បីកំណត់ Interface ស្តង់ដារ, **Composition** ដើម្បីផ្គុំសមាសភាគ Agent, `@dataclass(frozen=True, slots=True)` ដើម្បីសន្សំ RAM និង **Dunder Methods** (`__call__`, `__len__`, `__getitem__`) ដើម្បីឱ្យកូដដំណើរការរលូនជាមួយ PyTorch។
* **Functional Programming** (Pure Functions, `map`, `filter`, `partial`) ជួយឱ្យការបំប្លែងទិន្នន័យគ្មាន Side Effects និងងាយស្រួលផ្គុំជា Pipeline។
* **Decorators** (ជាមួយ `@functools.wraps`) និង **Context Managers (`with`)** ជួយបំបែកមុខងារបច្ចេកទេសជំនួយ (Retry, Timing, Logging, Resource Cleanup) ចេញពីតក្កវិជ្ជាគោលនៃម៉ូដែល AI។
* **Generators (`yield`)** ផ្តល់ **Lazy Evaluation** ក្នុងអង្គចងចាំ **$O(1)$** ដែលជាបច្ចេកទេសមិនអាចខ្វះបានសម្រាប់ការហ្វឹកហាត់ និងដំណើរការទិន្នន័យខ្នាតធំ (Big Data / LLMs)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីគោលការណ៍ **"Composition over Inheritance"** ដោយលើកឧទាហរណ៍ពីការរចនាថ្នាក់ `AIAgent` ដែលត្រូវការប្តូរម៉ូដែល LLM (ឧ. ពី Gemini ទៅ Llama) និងប្តូរប្រព័ន្ធ Memory (ពី Sliding Window ទៅ Vector Store) ដោយមិនប៉ះពាល់កូដគោល។
2. ហេតុអ្វីបានជាការប្រើប្រាស់ **`@functools.wraps(func)`** នៅខាងក្នុង Decorator មានសារៈសំខាន់ខ្លាំងជាពិសេសសម្រាប់ប្រព័ន្ធ **AI Agents (Tool Calling)**? តើនឹងមានអ្វីកើតឡើងចំពោះ `my_tool.__name__` និង `my_tool.__doc__` បើយើងភ្លេចប្រើ `@wraps`?
3. ប្រៀបធៀប `return` និង `yield` នៅក្នុងអនុគមន៍ Python។ ហេតុអ្វីបានជាយើងត្រូវប្រើ `yield` នៅពេលអានឯកសារទិន្នន័យហ្វឹកហាត់ LLM ទំហំ $100\text{ GB}$ លើម៉ាស៊ីនដែលមាន RAM ត្រឹម $16\text{ GB}$?
4. ហេតុអ្វីបានជាការប្រើ **Context Manager (`with`)** (ដូចជា `with open(...)` ឬ `with torch.no_grad():`) មានសុវត្ថិភាពជាងការបើក និងបិទធនធានដោយដៃ (`f = open(...); ...; f.close()`)?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Mutable Default Argument Bug ក្នុង AI Agent Memory)៖** និស្សិតម្នាក់សរសេរថ្នាក់ `ChatBot` ដែលមានបញ្ជីប្រវត្តិសន្ទនា `history: list = []` ជា Default Argument ប៉ុន្តែនៅពេលបង្កើត Bot ២ ផ្សេងគ្នាសម្រាប់អ្នកប្រើប្រាស់ A និង B ប្រវត្តិសន្ទនារបស់អ្នកប្រើប្រាស់ A បែរជាលេចធ្លាយចូលទៅក្នុង Bot របស់អ្នកប្រើប្រាស់ B!

```python
class ChatBot:
    def __init__(self, user: str, history: list[str] = []) -> None:  # កំហុសធ្ងន់ធ្ងរ!
        self.user = user
        self.history = history

bot_a = ChatBot("Alice")
bot_a.history.append("Secret API key: 12345")

bot_b = ChatBot("Bob")
print("Bob's history:", bot_b.history)  # Output: ['Secret API key: 12345'] — Data Leak!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `bot_b.history` មានផ្ទុកសាររបស់ `bot_a`? ចូរសរសេរកូដកែសម្រួលតាមស្តង់ដារ Python ទាំងសម្រាប់ថ្នាក់ធម្មតា (`None` sentinel) និងសម្រាប់ `@dataclass` (`field(default_factory=list)`)។

**ករណីទី ២ (Exhausted Generator Bug ក្នុង Data Pipeline)៖** វិស្វករម្នាក់បង្កើត Generator `scores` ដើម្បីគណនាមធ្យមភាគ និងតម្លៃអតិបរមានៃពិន្ទុ ប៉ុន្តែបន្ទាត់ទី $2$ លោត `ValueError: max() iterable argument is empty`៖

```python
raw = [0.81, 0.92, 0.76, 0.88]
scores = (x * 100 for x in raw)

avg_score = sum(scores) / len(raw)
max_score = max(scores)  # ValueError: max() iterable argument is empty!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `max(scores)` បង្ហាញថា `scores` ទទេស្អាត ទាំងដែល `sum(scores)` ទើបតែគណនាបានត្រឹមត្រូវ? តើមានវិធីដោះស្រាយយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការសរសេរ Decorator ផ្ទៀងផ្ទាត់ទិន្នន័យបញ្ចូល `@validate_non_empty_prompt`)៖**
   * សរសេរ Decorator ឈ្មោះ `@validate_non_empty_prompt` (ត្រូវប្រើ `@functools.wraps`) ដែលត្រួតពិនិត្យប៉ារ៉ាម៉ែត្រទី ១ (`prompt: str`) មុននឹងអនុញ្ញាតឱ្យហៅអនុគមន៍ LLM។
   * ប្រសិនបើ `prompt` មិនមែនជា `str` ឬមានតែដកឃ្លាទទេ (`prompt.strip() == ""`) ត្រូវបោះ `ValueError("Prompt មិនអាចទទេបានទេ!")`។ ពុំនោះទេ ត្រូវសម្អាតដកឃ្លាមុខក្រោយ (`prompt.strip()`) រួចបញ្ជូនបន្តទៅអនុគមន៍ដើម។
   * សាកល្បង Decorator នេះលើអនុគមន៍ `generate_answer(prompt: str) -> str` ជាមួយករណីត្រឹមត្រូវ និងករណីទទេ។
2. **លំហាត់ទី ២ (Streaming Sliding-Window Text Chunker សម្រាប់ RAG)៖**
   * ក្នុងប្រព័ន្ធ RAG ឯកសារវែងៗត្រូវបានកាត់ជាកំណាត់តូចៗ (Chunks) ដែលមាន **ប្រវែង `chunk_size` ពាក្យ** និង **ត្រួតគ្នា `overlap` ពាក្យ** (ដើម្បីកុំឱ្យដាច់អត្ថន័យនៅចុងកំណាត់)។
   * សរសេរ Generator Function `stream_text_chunks(text: str, chunk_size: int = 5, overlap: int = 2) -> Iterator[str]` ដែល `yield` កំណាត់អត្ថបទម្តងមួយៗ (ដោយមិនបង្កើត List ធំ) ហើយត្រួតពិនិត្យលក្ខខណ្ឌសុវត្ថិភាព `0 <= overlap < chunk_size`។
   * សាកល្បងលើប្រយោគប្រវែង $12$ ពាក្យ ជាមួយ `chunk_size = 5, overlap = 2`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ជាមួយ **Composition** ថ្នាក់ `AIAgent` ទទួលយក `llm: BaseLLM` និង `memory: BaseMemory` តាមរយៈ Constructor (`__init__`) ជំនួសឱ្យការបង្កើតថ្នាក់កូនរាប់សិបដូច `GeminiSlidingWindowAgent`, `LlamaVectorStoreAgent`។ នៅពេលចង់ប្តូរពី Gemini ទៅ Llama ឬប្តូរ Memory យើងគ្រាន់តែបញ្ជូន Object ថ្មីចូល `AIAgent(llm=LlamaLLM(), memory=VectorMemory())` ដោយមិនបាច់កែប្រែកូដរបស់ `AIAgent` ឡើយ។
2. ប្រសិនបើភ្លេចប្រើ `@functools.wraps(func)` នោះឈ្មោះ (`__name__`) និងការពន្យល់ (`__doc__`) នៃអនុគមន៍ដើមនឹងត្រូវជំនួសដោយ `"wrapper"` និង `None`។ ក្នុងប្រព័ន្ធ AI Agent (ដូចជា LangChain / OpenAI Function Calling) ដែលប្រើ Reflection អាន `__name__` និង `__doc__` ដើម្បីបង្កើត JSON Schema ប្រាប់ LLM ពីរបៀបប្រើ Tool ការបាត់បង់ Metadata នេះនឹងធ្វើឱ្យ AI Agent មិនយល់ពីតួនាទីនៃ Tool នោះទេ។
3. `return` បញ្ចប់ការដំណើរការអនុគមន៍ភ្លាមៗ និងបោះចោលអថេរក្នុងមូលដ្ឋានទាំងអស់ ចំណែក `yield` ផ្តល់តម្លៃ $1$ ម្តង រួចបង្កកស្ថានភាពអនុគមន៍ទុកបន្តនៅពេលហៅលើកក្រោយ។ ការអានឯកសារ $100\text{ GB}$ លើម៉ាស៊ីន RAM $16\text{ GB}$ ដោយប្រើ `list` នឹងបង្ក `MemoryError` (OOM) ភ្លាមៗ ប៉ុន្តែការប្រើ `yield` អានម្តង $1$ ជួរ ឬ $1$ Mini-batch ប្រើ RAM ត្រឹមតែប៉ុន្មាន KB/MB ($O(1)$) ប៉ុណ្ណោះ។
4. ប្រសិនបើមានកំហុស (`Exception`) កើតឡើងនៅពាក់កណ្តាលកូដមុនដល់បន្ទាត់ `f.close()` ឯកសារឬការតភ្ជាប់ Database នឹងមិនត្រូវបានបិទទេ (Resource Leak)។ ផ្ទុយទៅវិញ **Context Manager (`with`)** ធានាថា Method `__exit__` (ឬប្លុក `finally`) នឹងតែងតែត្រូវបានដំណើរការជានិច្ច ទោះបីជាមាន Exception កើតឡើងក៏ដោយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Mutable Default Argument)៖** ក្នុង Python តម្លៃ Default Argument (`history=[]`) ត្រូវបានបង្កើត **តែម្តងគត់** នៅពេលកំណត់និយមន័យអនុគមន៍ (`def __init__`) មិនមែនរៀងរាល់ពេលបង្កើត Object ថ្មីទេ។ ដូច្នេះ `bot_a` និង `bot_b` ចង្អុលទៅកាន់ `list` តែមួយក្នុងអង្គចងចាំ!
   * **កូដកែសម្រួល (ថ្នាក់ធម្មតា)៖**
     ```python
     class ChatBot:
         def __init__(self, user: str, history: list[str] | None = None) -> None:
             self.user = user
             self.history = history if history is not None else []
     ```
   * **កូដកែសម្រួល (Dataclass)៖**
     ```python
     from dataclasses import dataclass, field

     @dataclass
     class ChatBot:
         user: str
         history: list[str] = field(default_factory=list)
     ```
2. **ករណីទី ២ (Exhausted Generator)៖** Generator គឺជា Iterator ដែលប្រើបានតែ **$1$ ជុំប៉ុណ្ណោះ (Single-Pass)**។ បន្ទាប់ពី `sum(scores)` ឆ្លងកាត់គ្រប់ធាតុរហូតដល់ចប់ Generator `scores` ក្លាយជាទទេស្អាត ដូច្នេះការហៅ `max(scores)` លើកទី $2$ លោត `ValueError`។
   * **ដំណោះស្រាយ៖** ប្រសិនបើទិន្នន័យតូច ត្រូវបម្លែងជា `list` (`scores = [x * 100 for x in raw]`) ឬប្រសិនបើទិន្នន័យធំ ត្រូវគណនា `total` និង `max_val` ព្រមគ្នាក្នុង **Loop តែ $1$ ជុំ (Single Pass)**។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
from functools import wraps
from typing import Callable, Iterator, ParamSpec, TypeVar

P = ParamSpec("P")
R = TypeVar("R")

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Decorator @validate_non_empty_prompt ---
def validate_non_empty_prompt(func: Callable[..., R]) -> Callable[..., R]:
    @wraps(func)
    def wrapper(prompt: str, *args, **kwargs) -> R:
        if not isinstance(prompt, str) or not prompt.strip():
            raise ValueError("Prompt មិនអាចទទេបានទេ!")
        return func(prompt.strip(), *args, **kwargs)
    return wrapper

@validate_non_empty_prompt
def generate_answer(prompt: str) -> str:
    """បង្កើតចម្លើយពី Prompt ដែលបានផ្ទៀងផ្ទាត់រួច។"""
    return f"Answer for: [{prompt}]"

print("=== Lab 1: @validate_non_empty_prompt ===")
print("  Valid input :", generate_answer("   What is a Python Decorator?   "))
try:
    generate_answer("    ")
except ValueError as e:
    print(f"  Empty input caught -> ValueError: {e}")
print(f"  Preserved metadata -> name='{generate_answer.__name__}'\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Streaming Sliding-Window Text Chunker ---
def stream_text_chunks(text: str, chunk_size: int = 5, overlap: int = 2) -> Iterator[str]:
    """កាត់អត្ថបទជាកំណាត់ត្រួតគ្នា (Overlapping Chunks) តាមបែប Lazy Generator។"""
    if chunk_size <= 0 or not (0 <= overlap < chunk_size):
        raise ValueError("ត្រូវតែគោរពលក្ខខណ្ឌ 0 <= overlap < chunk_size")

    words = text.split()
    step = chunk_size - overlap
    for start in range(0, len(words), step):
        chunk_words = words[start : start + chunk_size]
        yield " ".join(chunk_words)
        if start + chunk_size >= len(words):
            break

sample_text = "one two three four five six seven eight nine ten eleven twelve"
print("=== Lab 2: RAG Overlapping Text Chunker (chunk_size=5, overlap=2) ===")
for idx, chunk in enumerate(stream_text_chunks(sample_text, chunk_size=5, overlap=2), start=1):
    print(f"  Chunk {idx}: '{chunk}'")
```