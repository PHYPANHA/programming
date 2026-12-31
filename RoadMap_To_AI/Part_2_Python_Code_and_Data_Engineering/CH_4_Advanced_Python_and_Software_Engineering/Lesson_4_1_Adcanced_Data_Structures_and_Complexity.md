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

### មេរៀនទី ៤.១៖ រចនាសម្ព័ន្ធទិន្នន័យកម្រិតខ្ពស់ និងភាពស្មុគស្មាញនៃក្បួនដោះស្រាយ
*(Advanced Data Structures and Algorithmic Complexity — Big-O Notation)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, Standard Library (`collections`, `heapq`, `functools`, `timeit`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **វិភាគ និងវាយតម្លៃភាពស្មុគស្មាញនៃពេលវេលា (Time Complexity) និងអង្គចងចាំ (Space Complexity)** នៃក្បួនដោះស្រាយដោយប្រើ **និមិត្តសញ្ញា Big-O ($O(\cdot)$)** ព្រមទាំងភ្ជាប់វាទៅនឹងប្រសិទ្ធភាពនៃម៉ូដែល AI (ដូចជា Self-Attention $O(n^2)$ ក្នុង Transformers និង Vector Search)។
2. **យល់ដឹងពីយន្តការផ្ទៃក្នុងនៃរចនាសម្ព័ន្ធទិន្នន័យគ្រឹះរបស់ Python** (`list`, `tuple`, `dict`, `set`) ដូចជា Dynamic Arrays និង Hash Tables ដើម្បីជ្រើសរើសប្រើប្រាស់ឱ្យបានសមស្របតាមស្ថានភាពទិន្នន័យខ្នាតធំ។
3. **ប្រើប្រាស់រចនាសម្ព័ន្ធទិន្នន័យកម្រិតខ្ពស់** (`deque`, `defaultdict`, `Counter`, `OrderedDict`, `heapq` Priority Queue និង `@lru_cache`) ដើម្បីដោះស្រាយបញ្ហាវិស្វកម្ម AI ដូចជា **Sliding Window Memory**, **Top-$k$ Retrieval / Beam Search**, **Knowledge Graphs** និង **LLM Prompt Caching**។
4. **សរសេរកូដ Python ដែលមានល្បឿនលឿន និងសន្សំអង្គចងចាំ** ព្រមទាំងចេះវាស់ស្ទង់ល្បឿន (Benchmarking) និងកែកំហុស Bottlenecks ក្នុងបំពង់ទិន្នន័យ (Data Pipelines)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

ការយល់ដឹងពីគណិតវិទ្យា (ផ្នែកទី ១) អនុញ្ញាតឱ្យយើងដឹងថា *ម៉ូដែល AI គិតដូចម្តេច* ប៉ុន្តែដើម្បីកសាងប្រព័ន្ធ Machine Learning និង AI Agent ដែលអាចដំណើរការលើទិន្នន័យរាប់លានជួរដេក និងឆ្លើយតបអ្នកប្រើប្រាស់ក្នុងរយៈពេលប៉ុន្មានមិល្លីវិនាទី វិស្វករត្រូវតែសរសេរកូដដែលមានប្រសិទ្ធភាពខ្ពស់។ ការជ្រើសរើសរចនាសម្ព័ន្ធទិន្នន័យខុសតែមួយ (ឧ. ប្រើ `list` ជំនួស `set` ក្នុងការស្វែងរកពាក្យ) អាចធ្វើឱ្យកម្មវិធីដំណើរការយឺតជាងមុន **១០,០០០ ដង** ឬគាំងអស់អង្គចងចាំ (Out of Memory — OOM)។

---

### ២.១ ភាពស្មុគស្មាញនៃក្បួនដោះស្រាយ (Algorithmic Complexity & Big-O Notation)

**និមិត្តសញ្ញា Big-O ($O(\cdot)$)** វាស់វែងពី **ព្រំដែនលើនៃអត្រាកំណើន (Asymptotic Upper Bound)** នៃពេលវេលាដំណើរការ (**Time Complexity**) ឬទំហំអង្គចងចាំ (**Space Complexity**) នៅពេលទំហំទិន្នន័យបញ្ចូល $n$ កើនឡើងធំ ($n \to \infty$)។

តាមនិយមន័យគណិតវិទ្យា $f(n) = O(g(n))$ លុះត្រាតែមានចំនួនថេរវិជ្ជមាន $c > 0$ និង $n_0 \ge 1$ ដែល៖

$$0 \le f(n) \le c \cdot g(n), \qquad \forall n \ge n_0$$

**វិធានគណនា Big-O សំខាន់ៗទាំង ២៖**
1. **លុបមេគុណថេរចោល (Drop Constants)៖** $O(3n + 100) \to O(n)$។
2. **រក្សាទុកតែតួដែលកើនលឿនជាងគេ (Drop Non-Dominant Terms)៖** $O(n^2 + 50n + 1000) \to O(n^2)$។

#### លំដាប់កំណើន Big-O ពីលឿនបំផុតទៅយឺតបំផុត និងការតភ្ជាប់ទៅ AI

$$O(1) < O(\log n) < O(n) < O(n \log n) < O(n^2) < O(2^n) < O(n!)$$

| ភាពស្មុគស្មាញ | ឈ្មោះបច្ចេកទេស | ប្រមាណវិធីពេល $n = 10^4$ | ឧទាហរណ៍ជាក់ស្តែងក្នុងវិស្វកម្ម AI និង ML |
| :---: | :--- | :---: | :--- |
| **$O(1)$** | Constant Time | $1$ | ការទាញតម្លៃតាម Index ក្នុង `list` ឬស្វែងរក Key ក្នុង Hash Table (`dict`/`set`) |
| **$O(\log n)$** | Logarithmic Time | $\approx 13$ | Binary Search, ការស្វែងរកក្នុង Vector Index (HNSW / KD-Tree ជាមធ្យម) |
| **$O(n)$** | Linear Time | $10^4$ | ការឆ្លងកាត់ទិន្នន័យ $1$ ជុំ (Tokenization, Dataset Filtering, Linear Scan) |
| **$O(n \log n)$** | Linearithmic Time | $\approx 1.3 \times 10^5$ | ការតម្រៀបទិន្នន័យ (`sorted()` / Timsort), ការកសាង Decision Tree (ជាមធ្យម) |
| **$O(n^2)$** | Quadratic Time | $10^8$ | **Self-Attention ក្នុង Transformers** ធៀបនឹងប្រវែងប្រយោគ $n$, Pairwise Distance Matrix |
| **$O(n^3)$** | Cubic Time | $10^{12}$ | ការរកម៉ាទ្រីសច្រាស $\mathbf{A}^{-1}$ ឬ Eigendecomposition / SVD នៃម៉ាទ្រីស $n \times n$ |
| **$O(2^n)$** | Exponential Time | $> 10^{3000}$ | ការស្វែងរកគ្រប់សំណុំរងនៃ Features (Brute-Force Feature Selection) |

> **ឧទាហរណ៍ជាក់ស្តែងក្នុង LLMs៖**
> ក្នុងស្ថាបត្យកម្ម Transformer យន្តការ Scaled Dot-Product Attention គណនាម៉ាទ្រីស $\mathbf{Q}\mathbf{K}^T$ ទំហំ $(T \times T)$ ដែល $T$ ជាចំនួន Tokens (Context Length) ហើយវិមាត្រ Embedding គឺ $d$។ ភាពស្មុគស្មាញពេលវេលាគឺ $O(T^2 d)$ និងអង្គចងចាំគឺ $O(T^2)$។ ដូច្នេះ នៅពេលបង្កើនប្រវែង Context Window ពី $4,000$ ទៅ $16,000$ Tokens (កើន $4$ ដង) បន្ទុកគណនា Attention កើនឡើងដល់ **$4^2 = 16$ ដង**!

---

### ២.២ រចនាសម្ព័ន្ធទិន្នន័យគ្រឹះក្នុង Python និងយន្តការផ្ទៃក្នុង (Built-in Data Structures)

#### ១. `list` (Dynamic Array) និង `tuple` (Immutable Static Array)
* **`list`** ត្រូវបានកសាងលើអារ៉េជាប់គ្នាក្នុងអង្គចងចាំ (Contiguous Array of Pointers) ដែលអាចពង្រីកទំហំស្វ័យប្រវត្តិ (Dynamic Resizing)៖
  * ការទាញធាតុ `arr[i]` ចំណាយ **$O(1)$** ព្រោះអាសយដ្ឋានអង្គចងចាំគណនាដោយផ្ទាល់តាម $\text{base\_addr} + i \times \text{ptr\_size}$។
  * `arr.append(x)` និង `arr.pop()` (នៅចុងបញ្ចប់) ចំណាយ **$O(1)$ Amortized**។
  * `arr.insert(0, x)` ឬ `arr.pop(0)` (នៅខាងដើម) ចំណាយ **$O(n)$** ព្រោះត្រូវរំកិលធាតុទាំងអស់នៅខាងក្រោយ!
  * ការស្វែងរក `x in arr` ចំណាយ **$O(n)$** (Linear Scan)។
* **`tuple`** មិនអាចកែប្រែបាន (Immutable) ដូច្នេះវាប្រើអង្គចងចាំតិចជាង `list` បង្កើតលឿនជាង និង **អាចធ្វើ Hash បាន (Hashable)** (ប្រសិនបើធាតុខាងក្នុងទាំងអស់ក៏ Hashable) ទើបអាចប្រើជា Key នៃ `dict` ឬធាតុនៃ `set` និង `@lru_cache` បាន។

#### ២. `dict` និង `set` (Hash Tables)
* ទាំង `dict` (Key-Value mapping) និង `set` (Unique Keys collection) ប្រើប្រាស់ **Hash Table** ផ្ទៃក្នុង។
* **របៀបដំណើរការ៖** នៅពេលស្វែងរក `key in my_dict` កុំព្យូទ័រគណនាអនុគមន៍ Hash $\text{slot} = \text{hash}(\text{key}) \bmod M$ ដើម្បីលោតទៅទីតាំងអង្គចងចាំផ្ទាល់ក្នុងពេល **$O(1)$ ជាមធ្យម** ដោយមិនខ្វល់ថាក្នុង `dict` មាន $10$ ធាតុ ឬ $10,000,000$ ធាតុឡើយ!
* **លក្ខខណ្ឌ Hashability៖** មានតែប្រភេទទិន្នន័យ **Immutable** (`int`, `float`, `str`, `tuple`, `frozenset`) ប៉ុណ្ណោះដែលអាចធ្វើជា Key នៃ `dict` ឬធាតុនៃ `set` បាន។ ប្រភេទ **Mutable** (`list`, `dict`, `set`) មិនអាចធ្វើ Hash បានទេ (`TypeError: unhashable type`) ព្រោះបើតម្លៃវាផ្លាស់ប្តូរ លេខ Hash នឹងខុសពីទីតាំងដើម។
* *(ចំណាំ៖ ចាប់ពី Python 3.7+ មក `dict` រក្សាលំដាប់នៃការបញ្ចូលទិន្នន័យ ឬ Insertion Order ជាផ្លូវការ)*។

#### តារាងប្រៀបធៀប Time Complexity នៃរចនាសម្ព័ន្ធទិន្នន័យស្នូលក្នុង Python

| ប្រមាណវិធី (Operation) | `list` | `deque` | `set` / `dict` (Average) | `heapq` (Min-Heap) |
| :--- | :---: | :---: | :---: | :---: |
| **Access by Index (`a[i]`)** | $O(1)$ | $O(n)$ | $O(1)$ *(by Key)* | $O(1)$ *(Min only: `a[0]`)* |
| **Search (`x in a`)** | $O(n)$ | $O(n)$ | **$O(1)$** | $O(n)$ |
| **Append Right (ចុង)** | $O(1)^*$ | **$O(1)$** | $O(1)$ *(Insert)* | $O(\log n)$ (`heappush`) |
| **Append / Pop Left (ដើម)** | $O(n)$ | **$O(1)$** | N/A | $O(\log n)$ (`heappop` min) |
| **Delete Arbitrary Element** | $O(n)$ | $O(n)$ | **$O(1)$** | $O(n)$ |

*($O(1)^*$ មានន័យថា Amortized Constant Time)*

---

### ២.៣ រចនាសម្ព័ន្ធទិន្នន័យកម្រិតខ្ពស់សម្រាប់វិស្វកម្ម AI (`collections`, `heapq`, `functools`)

#### ១. `collections.deque` (Double-Ended Queue)
កសាងឡើងជា Doubly-Linked List នៃប្លុកអង្គចងចាំ ដែលអនុញ្ញាតឱ្យបន្ថែម និងដកធាតុទាំងសងខាង (`append`, `appendleft`, `pop`, `popleft`) ក្នុងពេល **$O(1)$**។ ជាពិសេស ប៉ារ៉ាម៉ែត្រ `maxlen=K` បង្កើតជា **Bounded Sliding Window** ដោយស្វ័យប្រវត្តិ (ពេលពេញ ធាតុចាស់បំផុតត្រូវបានលុបចេញដោយស្វ័យប្រវត្តិក្នុង $O(1)$)។
* **ការប្រើប្រាស់ក្នុង AI៖**
  * **Short-Term Conversation Memory** នៃ AI Agent (រក្សាទុកតែសារចុងក្រោយចំនួន $K$ ដើម្បីកុំឱ្យលើស Token Limit)។
  * **Experience Replay Buffer** ក្នុង Reinforcement Learning (DQN)។
  * ជួររង់ចាំ (Queue) សម្រាប់ក្បួនដោះស្រាយ **Breadth-First Search (BFS)**។

#### ២. `collections.defaultdict`, `Counter` និង `OrderedDict`
* **`defaultdict(factory)`៖** បង្កើតតម្លៃលំនាំដើមដោយស្វ័យប្រវត្តិនៅពេលរក Key មិនឃើញ (ជៀសវាង `KeyError`)។ ល្អឥតខ្ចោះសម្រាប់កសាង **Adjacency List នៃ Knowledge Graph** (`defaultdict(list)`) ឬការចងក្រងទិន្នន័យ (Grouping)។
* **`Counter`៖** ស្រទាប់ពិសេសលើ `dict` សម្រាប់រាប់ប្រេកង់ពាក្យ/Tokens និងទាញយកធាតុញឹកញាប់បំផុត (`.most_common(k)`)។
* **`OrderedDict`៖** មាន Method `.move_to_end(key)` និង `.popitem(last=False)` ក្នុងពេល **$O(1)$** ដែលជាគ្រឹះផ្ទាល់សម្រាប់សរសេរ **LRU Cache (Least Recently Used Cache)** ពីសូន្យ។

#### ៣. `heapq` (Binary Min-Heap / Priority Queue)
**Heap** គឺជាដើមឈើទ្វេភាគពេញលេញ (Complete Binary Tree) ដែលរក្សាទុកក្នុង Python `list` ដោយធាតុមេតែងតែតូចជាង ឬស្មើធាតុកូន (`heap[0]` តែងតែជាតម្លៃតូចបំផុត)។
* **ការស្វែងរក Top-$k$ ធាតុធំបំផុតក្នុងចំណោម $n$ ធាតុ ($k \ll n$)៖**
  * ប្រើការតម្រៀបពេញ (`sorted`)៖ ចំណាយ **$O(n \log n)$** និងអង្គចងចាំ $O(n)$។
  * ប្រើ Min-Heap ទំហំ $k$ (`heapq`)៖ ចំណាយត្រឹម **$O(n \log k)$** និងអង្គចងចាំត្រឹម **$O(k)$** (លឿនជាង និងសន្សំ RAM ខ្លាំងណាស់នៅពេល $n = 10^7$ និង $k = 5$)!
* **ការប្រើប្រាស់ក្នុង AI៖**
  * **Beam Search Decoding** ក្នុងម៉ូដែល LLMs និង Machine Translation (រក្សាទុកប្រយោគកំពូលទាំង $B$ ដែលមាន Log-Probability ខ្ពស់បំផុត)។
  * **Top-$k$ Document Retrieval** ក្នុងប្រព័ន្ធ RAG និងក្បួនដោះស្រាយ **A* / Dijkstra** សម្រាប់ AI Planning Agents។

#### ៤. Memoization (`@functools.lru_cache`)
រក្សាទុកលទ្ធផលនៃអនុគមន៍ដែលបានគណនារួចក្នុង Hash Table ដើម្បីកុំឱ្យគណនាដដែលៗ (Dynamic Programming) ឬជៀសវាងការហៅ LLM API ដដែលៗសម្រាប់សំណួរដូចគ្នា (កាត់បន្ថយ Latency ពី $O(2^n)$ ឬ ២ វិនាទី មកត្រឹម $O(1)$)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការវាស់ស្ទង់ល្បឿន (Benchmarking): $O(n)$ ធៀបនឹង $O(1)$ (`list` vs `set` & `list.pop(0)` vs `deque`)

```python
import time
from collections import deque

# --- ពិសោធន៍ទី ១៖ Membership Lookup (x in list [O(n)] vs x in set [O(1)]) ---
# ឧទាហរណ៍៖ ពិនិត្យពាក្យ 2,000 ពាក្យ ធៀបនឹងវចនានុក្រមទំហំ 100,000 ពាក្យ
vocab_list = [f"token_{i}" for i in range(100_000)]
vocab_set = set(vocab_list)
queries = [f"token_{i}" for i in range(98_000, 100_000)]

t0 = time.perf_counter()
hits_list = sum(1 for q in queries if q in vocab_list)
t_list = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
hits_set = sum(1 for q in queries if q in vocab_set)
t_set = (time.perf_counter() - t0) * 1000

print("=== ១. Membership Lookup Benchmark (2,000 queries in 100,000 vocab) ===")
print(f"list O(n) lookup : {t_list:8.2f} ms (Hits: {hits_list})")
print(f"set  O(1) lookup : {t_set:8.4f} ms (Hits: {hits_set}) -> លឿនជាង {t_list / t_set:,.0f} ដង!\n")

# --- ពិសោធន៍ទី ២៖ Queue Pop from Left (list.pop(0) [O(n)] vs deque.popleft() [O(1)]) ---
N_ops = 50_000
q_list = list(range(N_ops))
q_deque = deque(range(N_ops))

t0 = time.perf_counter()
while q_list:
    q_list.pop(0)
t_pop_list = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
while q_deque:
    q_deque.popleft()
t_pop_deque = (time.perf_counter() - t0) * 1000

print(f"=== ២. Queue FIFO Pop Benchmark ({N_ops:,} elements) ===")
print(f"list.pop(0)     O(n^2) total : {t_pop_list:7.2f} ms")
print(f"deque.popleft() O(n)   total : {t_pop_deque:7.2f} ms -> លឿនជាង {t_pop_list / t_pop_deque:,.1f} ដង!")
```

---

### ៣.២ ការកសាង Sliding Window Memory (`deque`) និង Top-$k$ Beam Search (`heapq`) សម្រាប់ AI Agent

```python
import heapq
from collections import deque
from dataclasses import dataclass

# ១. Sliding Window Conversation Memory ដោយប្រើ deque(maxlen=K)
@dataclass(frozen=True)
class ChatMessage:
    role: str
    content: str

class AgentSlidingWindowMemory:
    """រក្សាទុកប្រវត្តិសន្ទនាចុងក្រោយបំផុតត្រឹម max_turns សារ ក្នុងពេល O(1)។"""

    def __init__(self, max_messages: int = 4) -> None:
        self._buffer: deque[ChatMessage] = deque(maxlen=max_messages)

    def add(self, role: str, content: str) -> None:
        self._buffer.append(ChatMessage(role=role, content=content))

    def get_context(self) -> list[ChatMessage]:
        return list(self._buffer)

memory = AgentSlidingWindowMemory(max_messages=3)
for idx, (r, txt) in enumerate([
    ("user", "សួស្តី AI!"),
    ("assistant", "សួស្តី! តើខ្ញុំអាចជួយអ្វីបាន?"),
    ("user", "តើ Big-O ជាអ្វី?"),
    ("assistant", "Big-O វាស់អត្រាកំណើននៃពេលវេលា និងអង្គចងចាំ។"),
]):
    memory.add(r, txt)

print("=== ១. Agent Sliding Window Memory (maxlen=3) ===")
for m in memory.get_context():
    print(f"  [{m.role:9}] {m.content}")

# ២. ការរក្សាទុក Top-k លទ្ធផលខ្ពស់បំផុតដោយ Min-Heap ទំហំ k (O(n log k) Time, O(k) Space)
def top_k_streaming(scored_items: list[tuple[float, str]], k: int = 3) -> list[tuple[float, str]]:
    """រកធាតុកំពូលទាំង k ដែលមានពិន្ទុខ្ពស់បំផុត ដោយប្រើ Min-Heap ទំហំ k។"""
    min_heap: list[tuple[float, str]] = []
    for score, doc_id in scored_items:
        if len(min_heap) < k:
            heapq.heappush(min_heap, (score, doc_id))
        elif score > min_heap[0][0]:
            # ប្តូរជំនួសធាតុតូចបំផុតក្នុង Heap ក្នុង ១ ជំហាន O(log k)
            heapq.heapreplace(min_heap, (score, doc_id))
    # តម្រៀបត្រឹម k ធាតុចុងក្រោយពីខ្ពស់ទៅទាប O(k log k)
    return sorted(min_heap, key=lambda x: x[0], reverse=True)

candidates = [
    (0.72, "Doc_101"), (0.95, "Doc_205"), (0.61, "Doc_019"),
    (0.88, "Doc_412"), (0.91, "Doc_330"), (0.45, "Doc_088"),
]
print("\n=== ២. Top-3 RAG Documents via Min-Heap O(n log k) ===")
for rank, (score, doc) in enumerate(top_k_streaming(candidates, k=3), start=1):
    print(f"  Rank {rank}: {doc} | Similarity = {score:.2f}")
```

---

### ៣.៣ ការកសាង Knowledge Graph (BFS Traversal) និង Memoization (`@lru_cache`)

```python
from collections import defaultdict, deque
from functools import lru_cache

# ១. តំណាង Knowledge Graph / Agent Dependency Graph ដោយ defaultdict(list) និង BFS Shortest Path
class KnowledgeGraph:
    def __init__(self) -> None:
        self.adj: dict[str, list[str]] = defaultdict(list)

    def add_relation(self, src: str, dst: str) -> None:
        self.adj[src].append(dst)

    def shortest_path_bfs(self, start: str, goal: str) -> list[str] | None:
        """រកផ្លូវខ្លីបំផុតក្នុង Graph ដោយ BFS — Time: O(V + E), Space: O(V)។"""
        queue: deque[tuple[str, list[str]]] = deque([(start, [start])])
        visited: set[str] = {start}  # ប្រើ set ដើម្បីពិនិត្យ O(1)

        while queue:
            node, path = queue.popleft()
            if node == goal:
                return path
            for neighbor in self.adj[node]:
                if neighbor not in visited:
                    visited.add(neighbor)
                    queue.append((neighbor, path + [neighbor]))
        return None

kg = KnowledgeGraph()
edges = [
    ("LinearAlgebra", "Vectors"), ("Vectors", "Embeddings"),
    ("Embeddings", "RAG"), ("LinearAlgebra", "SVD"),
    ("SVD", "LoRA"), ("RAG", "AIAgent"), ("LoRA", "AIAgent"),
]
for u, v in edges:
    kg.add_relation(u, v)

path = kg.shortest_path_bfs("LinearAlgebra", "AIAgent")
print("=== ១. Knowledge Graph Shortest Path (BFS: O(V + E)) ===")
print("Shortest Path:", " -> ".join(path) if path else "No Path Found")

# ២. ការបង្កើនល្បឿន Dynamic Programming ដោយ @lru_cache (Edit Distance / Levenshtein)
# វាស់ភាពខុសគ្នារវាងពាក្យ ២ (ប្រើក្នុង Spell Checker & NLP Evaluation)
@lru_cache(maxsize=None)
def edit_distance(s1: str, s2: str) -> int:
    """គណនាចំនួនប្រមាណវិធីតិចបំផុត (Insert/Delete/Replace) ដើម្បីប្តូរ s1 ទៅ s2 — O(m * n)។"""
    if not s1:
        return len(s2)
    if not s2:
        return len(s1)
    if s1[0] == s2[0]:
        return edit_distance(s1[1:], s2[1:])
    return 1 + min(
        edit_distance(s1[1:], s2),      # Delete
        edit_distance(s1, s2[1:]),      # Insert
        edit_distance(s1[1:], s2[1:]),  # Replace
    )

dist = edit_distance("machine_learning", "deep_learning")
print("\n=== ២. Edit Distance with @lru_cache Memoization ===")
print(f"Edit Distance('machine_learning', 'deep_learning') = {dist}")
print(f"Cache Stats: {edit_distance.cache_info()}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Big-O Notation ($O(\cdot)$)** វាស់អត្រាកំណើនពេលវេលា និងអង្គចងចាំនៅពេលទំហំទិន្នន័យ $n$ កើនឡើង ហើយជួយឱ្យវិស្វករព្យាករណ៍ពីដែនកំណត់ Scaling នៃម៉ូដែល AI (ដូចជា Transformer Self-Attention $O(T^2 d)$)។
* ត្រូវប្រើ **`set` / `dict` (Hash Table)** សម្រាប់ការស្វែងរក Membership និង Caching ($O(1)$ ជំនួសឱ្យ $O(n)$ នៃ `list`) និងត្រូវប្រើ **`collections.deque`** សម្រាប់ Queue / Sliding Window ($O(1)$ ជំនួសឱ្យ $O(n)$ នៃ `list.pop(0)`)។
* **`heapq` (Binary Min-Heap)** កាត់បន្ថយភាពស្មុគស្មាញនៃការស្វែងរក Top-$k$ ពី $O(n \log n)$ មកត្រឹម $O(n \log k)$ និងអង្គចងចាំត្រឹម $O(k)$ ដែលសំខាន់ខ្លាំងក្នុង Beam Search និង RAG Retrieval។
* **`defaultdict`**, **`OrderedDict`** និង **`@lru_cache`** ជួយឱ្យការសរសេរ Knowledge Graphs, LRU Caches និង Dynamic Programming មានភាពស្អាត និងដំណើរការលឿនបំផុត។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ចូរវិភាគភាពស្មុគស្មាញពេលវេលា (**Time Complexity**) ជាទម្រង់ Big-O នៃអនុគមន៍ទាំង $3$ ខាងក្រោម (តាង `n = len(arr)`)៖
   * ក) Loop ពីរជាន់ដែល `for i in range(n): for j in range(i, n): ...`
   * ខ) `i = 1` ហើយក្នុង Loop `while i < n: i *= 2`
   * គ) ការប្រើ `sorted(arr)` រួចអនុវត្ត `for x in arr:` មួយជុំបន្ថែម។
2. ក្នុងម៉ូដែល LLM មួយដែលប្រើ Standard Self-Attention ($O(T^2)$ លើអង្គចងចាំ និងពេលវេលា) ប្រសិនបើការដំណើរការប្រយោគប្រវែង $T = 2,000$ Tokens ចំណាយពេល $20\text{ ms}$ និងអង្គចងចាំ Attention Matrix ចំនួន $100\text{ MB}$ តើនៅពេលបង្កើនប្រវែងប្រយោគដល់ $T = 10,000$ Tokens ពេលវេលា និងអង្គចងចាំ Attention នឹងកើនឡើងប្រហែលប៉ុន្មានដង?
3. ហេតុអ្វីបានជាក្នុង Python យើង **មិនអាច** ប្រើ `list` ជា Key នៅក្នុង `dict` ឬបញ្ចូលទៅក្នុង `set` បាន ប៉ុន្តែអាចប្រើ `tuple` (ឧ. `(128, 64)`) បាន?
4. អ្នកត្រូវទាញយកឯកសារកំពូលទាំង $k = 10$ ចេញពីស្ទ្រីមឯកសារចំនួន $n = 10,000,000$ ដោយម៉ាស៊ីនមាន RAM មានកំណត់។ ចូរប្រៀបធៀប **Time Complexity** និង **Space Complexity** រវាងការប្រមូលទុកក្នុង `list` ហើយហៅ `sorted()` ធៀបនឹងការប្រើ Min-Heap ទំហំ $k$ (`heapq`)។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Hidden $O(n^2)$ Bottleneck ក្នុង NLP Pipeline)៖** វិស្វករម្នាក់សរសេរអនុគមន៍សម្អាតអត្ថបទដែលមាន $500,000$ ពាក្យ ដោយដកពាក្យ Stopwords ($5,000$ ពាក្យ) ចេញ និងភ្ជាប់អត្ថបទឡើងវិញ ប៉ុន្តែកម្មវិធីដំណើរការយឺតខ្លាំង (ជិត ១ នាទី)៖

```python
def clean_corpus_slow(tokens: list[str], stopwords: list[str]) -> str:
    result = ""
    for tok in tokens:
        if tok not in stopwords:        # បញ្ហាទី ១
            result = result + " " + tok # បញ្ហាទី ២
    return result.strip()
```

* **សំណួរ៖**
  1. វិភាគភាពស្មុគស្មាញ Big-O នៃ **បញ្ហាទី ១** (`tok not in stopwords`) និង **បញ្ហាទី ២** (`result = result + ...` ព្រោះ `str` ក្នុង Python ជា Immutable)។
  2. សរសេរអនុគមន៍ `clean_corpus_fast` ឡើងវិញឱ្យដំណើរការក្នុងពេល **$O(N + M)$** (លឿនជាងរាប់ពាន់ដង)។

**ករណីទី ២ (`TypeError: unhashable type` ពេលប្រើ `@lru_cache` ក្នុង AI Pipeline)៖** និស្សិតម្នាក់ចង់ធ្វើ Caching លើអនុគមន៍គណនាប្រូបាប៊ីលីតេនៃបញ្ជីពិន្ទុ Logits ប៉ុន្តែកម្មវិធីលោត Error ភ្លាមៗ៖

```python
from functools import lru_cache

@lru_cache(maxsize=128)
def sum_top_scores(scores: list[float], k: int) -> float:
    return sum(sorted(scores, reverse=True)[:k])

print(sum_top_scores([1.2, 3.5, 0.8, 2.9], k=2))
# TypeError: unhashable type: 'list'
```

* **សំណួរ៖** ហេតុអ្វីបានជា `@lru_cache` លោត `TypeError: unhashable type: 'list'`? តើត្រូវប្តូរប្រភេទទិន្នន័យបញ្ចូលទៅជាអ្វីដើម្បីឱ្យ Caching ដំណើរការត្រឹមត្រូវ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការកសាង `LLMPromptLRUCache` ពីសូន្យក្នុងពេល $O(1)$)៖**
   * សរសេរថ្នាក់ `LLMPromptLRUCache` ដោយប្រើ `collections.OrderedDict` ដែលមានប៉ារ៉ាម៉ែត្រ `capacity: int` និង Methods ចំនួន $2$៖
     * `get(prompt: str) -> str | None`៖ បើមានក្នុង Cache ត្រូវផ្លាស់ទីវាទៅចុងបញ្ចប់ (Recently Used) រួចត្រឡប់ចម្លើយក្នុងពេល **$O(1)$**; បើគ្មានត្រឡប់ `None`។
     * `put(prompt: str, response: str) -> None`៖ បញ្ចូល ឬធ្វើបច្ចុប្បន្នភាពចម្លើយ។ ប្រសិនបើទំហំលើស `capacity` ត្រូវលុបធាតុដែល **ខានប្រើប្រាស់យូរជាងគេ (Least Recently Used)** ចោលក្នុងពេល **$O(1)$**។
   * សរសេរតេស្តសាកល្បងជាមួយ `capacity = 2` ដើម្បីផ្ទៀងផ្ទាត់ថាធាតុចាស់បំផុតត្រូវបានបណ្តេញចេញត្រឹមត្រូវ។
2. **លំហាត់ទី ២ (Benchmarking Top-$k$ Retrieval៖ Full Sort vs. Min-Heap)៖**
   * បង្កើតបញ្ជីទិន្នន័យចៃដន្យចំនួន $n = 1,000,000$ គូ `(score, doc_id)`។
   * វាស់ល្បឿនប្រៀបធៀបការទាញយក Top-$k$ ($k = 10$) រវាង៖
     * វិធីទី ១៖ `sorted(items, key=lambda x: x[0], reverse=True)[:10]` ($O(n \log n)$)
     * វិធីទី ២៖ អនុគមន៍ `top_k_streaming` ប្រើ Min-Heap ឬ `heapq.nlargest(10, items, key=lambda x: x[0])` ($O(n \log k)$)
   * ផ្ទៀងផ្ទាត់ថាលទ្ធផលទាំងពីរដូចគ្នាបេះបិទ និងបង្ហាញភាពខុសគ្នានៃល្បឿនគិតជា milliseconds។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការវិភាគ Time Complexity៖
   * **ក)** ចំនួនជុំសរុបគឺ $n + (n - 1) + \dots + 1 = \frac{n(n + 1)}{2} = \frac{1}{2}n^2 + \frac{1}{2}n \implies \mathbf{O(n^2)}$។
   * **ខ)** តម្លៃ `i` កើនទ្វេដងរៀងរាល់ជុំ ($1, 2, 4, 8, \dots, 2^k \ge n \implies k = \lceil \log_2 n \rceil$) $\implies \mathbf{O(\log n)}$។
   * **គ)** `sorted(arr)` ចំណាយ $O(n \log n)$ និង Loop បន្ថែមចំណាយ $O(n)$។ ដោយលុបតួតូចចោល៖ $O(n \log n + n) = \mathbf{O(n \log n)}$។
2. ប្រវែងប្រយោគកើនពី $2,000$ ទៅ $10,000$ Tokens (កើន $5$ ដង)។ ដោយសារ Self-Attention មានភាពស្មុគស្មាញ $O(T^2)$ ទាំងពេលវេលា និងអង្គចងចាំនឹងកើនឡើង **$5^2 = 25$ ដង** (ពោលគឺពេលវេលាប្រហែល $20 \times 25 = 500\text{ ms}$ និងអង្គចងចាំប្រហែល $100 \times 25 = 2,500\text{ MB} \approx 2.5\text{ GB}$)។ *(នេះជាមូលហេតុដែលគេបង្កើត FlashAttention ដើម្បីកាត់អង្គចងចាំមកត្រឹម $O(T)$)*។
3. Hash Table (`dict`/`set`) កំណត់ទីតាំងផ្ទុកធាតុដោយផ្អែកលើតម្លៃ `hash(key)`។ ដោយសារ `list` អាចកែប្រែធាតុខាងក្នុងបាន (**Mutable**) ប្រសិនបើវាត្រូវបានកែប្រែក្រោយបញ្ចូលក្នុង `dict` លេខ Hash របស់វានឹងផ្លាស់ប្តូរ ធ្វើឱ្យរកធាតុនោះលែងឃើញ។ ចំណែក `tuple` ដែលផ្ទុកធាតុ Immutable គឺមិនអាចកែប្រែបាន ដូច្នេះលេខ Hash របស់វាថេរជានិច្ច (**Hashable**)។
4. ប្រៀបធៀប Top-$k$ ($n = 10^7, k = 10$)៖
   * **Full Sort (`sorted`)៖** Time $= O(n \log n)$, Space $= O(n)$ (ត្រូវផ្ទុកឯកសារទាំង $10$ លានក្នុង RAM ព្រមគ្នា ងាយពេញ RAM/OOM)។
   * **Min-Heap ទំហំ $k$ (`heapq`)៖** Time $= O(n \log k)$ (ដោយ $\log_2 10 \approx 3.3$ ទាបជាង $\log_2 10^7 \approx 23.3$ ច្រើន), Space $= \mathbf{O(k)}$ (ផ្ទុកតែ $10$ ធាតុប៉ុណ្ណោះក្នុង RAM អាចដំណើរការលើ Streaming Data ទំហំគ្មានដែនកំណត់បាន)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖**
   * **បញ្ហាទី ១ (`tok not in stopwords`)៖** ដោយសារ `stopwords` ជា `list` ទំហំ $M$ ការស្វែងរកក្នុងជុំនីមួយៗចំណាយ $O(M)$ សរុប $O(N \cdot M)$ ($500,000 \times 5,000 = 2.5 \times 10^9$ ប្រមាណវិធី)។
   * **បញ្ហាទី ២ (`result = result + " " + tok`)៖** `str` ជាប្រភេទ Immutable ដូច្នេះការបូក `+` ម្តងៗបង្ខំឱ្យ Python ចម្លងអត្ថបទចាស់ទាំងមូលឡើងវិញ ដែលចំណាយពេល $O(N^2)$!
   * **កូដកែសម្រួល ($O(N + M)$)៖**
     ```python
     def clean_corpus_fast(tokens: list[str], stopwords: list[str]) -> str:
         stop_set = set(stopwords)  # បម្លែងជា Hash Set ម្តងគត់ O(M)
         return " ".join(tok for tok in tokens if tok not in stop_set)  # O(N)
     ```
2. **ករណីទី ២៖** `@lru_cache` ប្រើ `dict` (Hash Table) នៅខាងក្នុងដើម្បីផ្ទុកប៉ារ៉ាម៉ែត្របញ្ចូលជា Key ដូច្នេះគ្រប់ Arguments ទាំងអស់ត្រូវតែជា **Hashable**។ កូដកែសម្រួល៖ បម្លែង `scores` ជា **`tuple`** មុនបញ្ជូនចូល៖ `sum_top_scores(tuple([1.2, 3.5, 0.8, 2.9]), k=2)`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import heapq
import random
import time
from collections import OrderedDict

# --- ដំណោះស្រាយលំហាត់ទី ១៖ O(1) LLM Prompt LRU Cache ---
class LLMPromptLRUCache:
    """LRU Cache ក្នុងពេល O(1) ទាំង get និង put ដោយប្រើ OrderedDict។"""

    def __init__(self, capacity: int) -> None:
        if capacity <= 0:
            raise ValueError("Capacity must be positive.")
        self.capacity = capacity
        self._cache: OrderedDict[str, str] = OrderedDict()

    def get(self, prompt: str) -> str | None:
        if prompt not in self._cache:
            return None
        # រំកិលទៅចុងបញ្ចប់ ដើម្បីសម្គាល់ថាទើបប្រើប្រាស់ថ្មីៗ (Most Recently Used)
        self._cache.move_to_end(prompt)
        return self._cache[prompt]

    def put(self, prompt: str, response: str) -> None:
        if prompt in self._cache:
            self._cache.move_to_end(prompt)
        self._cache[prompt] = response
        if len(self._cache) > self.capacity:
            # លុបធាតុនៅខាងដើមបង្អស់ (Least Recently Used) ក្នុងពេល O(1)
            evicted_key, _ = self._cache.popitem(last=False)
            print(f"  [Cache Evicted LRU]: '{evicted_key}'")

print("=== Lab 1: Testing LLMPromptLRUCache (capacity=2) ===")
cache = LLMPromptLRUCache(capacity=2)
cache.put("What is AI?", "AI stands for Artificial Intelligence.")
cache.put("What is ML?", "ML is Machine Learning.")
print("  Get 'What is AI?':", cache.get("What is AI?"))  # ឥឡូវ 'What is ML?' ក្លាយជា LRU
cache.put("What is RAG?", "RAG combines retrieval with generation.")  # ត្រូវលុប 'What is ML?'
print("  Get 'What is ML?' (should be None):", cache.get("What is ML?"))
print("  Current Cache Keys:", list(cache._cache.keys()), "\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Benchmarking Top-k (Full Sort vs Min-Heap) ---
print("=== Lab 2: Top-10 Retrieval Benchmark (n = 1,000,000 items) ===")
rng = random.Random(42)
n_items, k = 1_000_000, 10
items = [(rng.random(), f"doc_{i}") for i in range(n_items)]

# វិធីទី ១៖ Full Sort O(n log n)
t0 = time.perf_counter()
top_sort = sorted(items, key=lambda x: x[0], reverse=True)[:k]
t_sort = (time.perf_counter() - t0) * 1000

# វិធីទី ២៖ Min-Heap O(n log k) តាម heapq.nlargest
t0 = time.perf_counter()
top_heap = heapq.nlargest(k, items, key=lambda x: x[0])
t_heap = (time.perf_counter() - t0) * 1000

print(f"Full Sort O(n log n)     : {t_sort:7.2f} ms")
print(f"Min-Heap  O(n log k)     : {t_heap:7.2f} ms -> លឿនជាង {t_sort / t_heap:.2f} ដង")
print(f"Top-{k} Results Identical : {top_sort == top_heap}")
```