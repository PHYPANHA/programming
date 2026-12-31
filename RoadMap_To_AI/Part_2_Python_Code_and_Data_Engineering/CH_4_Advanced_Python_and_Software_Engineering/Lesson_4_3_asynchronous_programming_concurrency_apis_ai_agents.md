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

### មេរៀនទី ៤.៣៖ ការសរសេរកម្មវិធីបែប Asynchronous (`asyncio`), Concurrency និងការហៅ APIs សម្រាប់ AI Agents
*(Asynchronous Programming, Concurrency, and API Integration for AI Agents)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, Standard Library (`asyncio`, `concurrent.futures`, `time`), `httpx` (Async HTTP Client)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **បែងចែកឱ្យបានច្បាស់លាស់** រវាង **Concurrency** និង **Parallelism** ព្រមទាំងប្រភេទការងារ **I/O-Bound** និង **CPU-Bound** និងពន្យល់ពីឥទ្ធិពលនៃ **Global Interpreter Lock (GIL)** ក្នុង Python។
2. **ជ្រើសរើស និងប្រើប្រាស់យន្តការដំណើរការស្របគ្នាបានត្រឹមត្រូវ** រវាង **`asyncio`**, **`ThreadPoolExecutor`** និង **`ProcessPoolExecutor`** សម្រាប់ដោះស្រាយបញ្ហា Data Preprocessing និង AI Agent Execution។
3. **សរសេរកម្មវិធី Asynchronous ប្រកបដោយវិជ្ជាជីវៈ** ដោយប្រើប្រាស់ `async` / `await`, **Event Loop**, `asyncio.gather()`, **Rate Limiting (`asyncio.Semaphore`)**, **Timeouts (`asyncio.wait_for`)** និង **Async Generators (`async for`)** សម្រាប់ LLM Token Streaming។
4. **រចនា និងអនុវត្តការហៅ REST / LLM APIs បែប Asynchronous** (តាមស្តង់ដារ `httpx.AsyncClient` និង Retry/Timeout Handling) ដើម្បីឱ្យ AI Agent អាចហៅប្រើប្រាស់ឧបករណ៍ (Tools) និងស្វែងរកទិន្នន័យច្រើនក្នុងពេលតែមួយបានយ៉ាងលឿន។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងប្រព័ន្ធ **AI Agent** និង **RAG** ទំនើប សកម្មភាពភាគច្រើនមិនមែនជាការគណនាគណិតវិទ្យាលើ CPU ផ្ទាល់ទេ ប៉ុន្តែជា **ការរង់ចាំការឆ្លើយតបពីបណ្តាញ (Network I/O)** ដូចជា ការហៅ LLM APIs (Gemini, OpenAI, Anthropic), ការស្វែងរកក្នុង Vector Database, ការហៅ Web Search API ឬការអានឯកសារពី Cloud Storage។

ឧបមាថា AI Agent ត្រូវហៅ Tool ចំនួន $5$ ផ្សេងគ្នា ដែល Tool នីមួយៗចំណាយពេលរង់ចាំ $1.0\text{ s}$៖
* **ការហៅជាលំដាប់ (Sequential / Synchronous)៖** $T_{\text{seq}} = \sum_{i=1}^{5} t_i = 5.0\text{ s}$។
* **ការហៅស្របគ្នា (Asynchronous / Concurrent)៖** $T_{\text{async}} \approx \max_{1 \le i \le 5} t_i = 1.0\text{ s}$ (**លឿនជាង $5$ ដង!**)។

---

### ២.១ Concurrency vs. Parallelism, I/O-Bound vs. CPU-Bound និង Python GIL

#### ១. ភាពខុសគ្នារវាង Concurrency និង Parallelism
* **Concurrency (ការគ្រប់គ្រងការងារច្រើនក្នុងពេលតែមួយ)៖** ជាសមត្ថភាពក្នុងការដោះស្រាយភារកិច្ចច្រើនដោយឆ្លាស់គ្នា (Interleaving) លើ CPU Core តែ $1$។ នៅពេលការងារទី $1$ កំពុងរង់ចាំទិន្នន័យពីអ៊ីនធឺណិត កម្មវិធីប្តូរទៅធ្វើការងារទី $2$ ភ្លាមៗដោយមិនទុក CPU ឱ្យទំនេរ។
* **Parallelism (ការអនុវត្តការងារច្រើនដំណាលគ្នាពិតប្រាកដ)៖** ជាការរត់ការងារច្រើនក្នុងវិនាទីតែមួយបេះបិទ នៅលើ **CPU Cores ច្រើន** ផ្សេងគ្នា (Multi-core Execution)។

#### ២. ប្រភេទភារកិច្ចទាំង ២ ក្នុងវិស្វកម្ម AI
* **I/O-Bound Tasks៖** ការងារដែលចំណាយពេលភាគច្រើន ($>95\%$) រង់ចាំប្រព័ន្ធខាងក្រៅ (Network APIs, Database Queries, Disk Read/Write)។
  * *ឧទាហរណ៍ AI៖* ការហៅ LLM APIs, ការបាញ់សំណើ Batch Embeddings, ការទាញយកឯកសារ Web Scraping សម្រាប់ RAG។
* **CPU-Bound Tasks៖** ការងារដែលប្រើប្រាស់ថាមពលគណនារបស់ CPU ពេញ $100\%$ ឥតឈប់ឈរ។
  * *ឧទាហរណ៍ AI៖* ការបម្លែងរូបភាព/វីដេអូរាប់ម៉ឺនសន្លឹក, ការធ្វើ Tokenization អត្ថបទរាប់ Gigabyte, ការគណនា Feature Engineering ស្មុគស្មាញក្នុង Python។

#### ៣. Global Interpreter Lock (GIL) ក្នុង CPython
នៅក្នុង Python ស្តង់ដារ (CPython) មានសោការពារអង្គចងចាំមួយឈ្មោះថា **GIL (Global Interpreter Lock)** ដែលអនុញ្ញាតឱ្យ **Thread តែ $1$ គត់** ដំណើរការកូដ Python Bytecode ក្នុងពេលតែមួយក្នុង Process តែមួយ។
* **ផលវិបាកនៃ GIL៖**
  * ការប្រើ `threading` លើ **CPU-Bound Python code** នឹង **មិនបង្កើនល្បឿនឡើយ** (ជួនកាលយឺតជាងដើមដោយសារការដណ្តើមសោ GIL)។
  * ប៉ុន្តែ GIL ត្រូវបាន **ដោះលែង (Released)** នៅពេលធ្វើប្រមាណវិធី I/O (ដូចជា Network/Disk) និងនៅក្នុងបណ្ណាល័យ C/C++ ដូចជា **NumPy** និង **PyTorch**។
  * ដើម្បីទទួលបាន **True Multi-Core Parallelism** សម្រាប់កូដ Python CPU-Bound យើងត្រូវប្រើ **`multiprocessing`** (ព្រោះ Process នីមួយៗមាន Python Interpreter និង GIL ដាច់ដោយឡែកពីគ្នា)។ *(ចំណាំ៖ ចាប់ពី Python 3.13/3.14+ មានជម្រើសពិសោធន៍ Free-Threaded Python គ្មាន GIL ប៉ុន្តែក្នុងផលិតកម្មស្តង់ដារ ការយល់ដឹងពី GIL និង `multiprocessing` នៅតែជាកត្តាចាំបាច់)*។

#### តារាងមគ្គុទ្ទេសក៍ជ្រើសរើសយន្តការ Concurrency ក្នុង Python

| យន្តការ | ប្រភេទការងារសមស្រប | រងផលប៉ះពាល់ GIL? | ទំហំ RAM Overhead | ឧទាហរណ៍ប្រើប្រាស់ក្នុង AI / ML |
| :--- | :---: | :---: | :---: | :--- |
| **`asyncio`** (Single Thread, Event Loop) | **I/O-Bound (សំណើច្រើនរាប់រយ-ពាន់)** | ទេ (រត់លើ $1$ Thread) | **ទាបបំផុត** | Parallel LLM API Calls, AI Agent Tool Calling, Streaming SSE |
| **`threading`** (`ThreadPoolExecutor`) | I/O-Bound (ជាមួយបណ្ណាល័យ Synchronous ចាស់ៗ) | បាទ/ចាស (លើ Python CPU) | មធ្យម | ការប្រើបណ្ណាល័យដែលមិនគាំទ្រ `async` (ឧ. `requests`, `sqlite3`) |
| **`multiprocessing`** (`ProcessPoolExecutor`) | **CPU-Bound (គណនាធ្ងន់លើ CPU)** | **ទេ (Process ដាច់គ្នា)** | ខ្ពស់ (ចម្លង Memory) | Parallel Text Tokenization, Image Resizing, Feature Extraction |

---

### ២.២ ស្ថាបត្យកម្ម Asynchronous Programming (`asyncio`)

`asyncio` ប្រើប្រាស់ **Cooperative Multitasking** ដែលដំណើរការលើ Thread តែ $1$ ប៉ុណ្ណោះ តាមរយៈសមាសភាគស្នូលទាំង $4$៖

```
                  +---------------------------------------+
                  |           asyncio Event Loop          |
                  +---------------------------------------+
                     ^            ^            ^
         (await I/O) |            | (await)    | (ready!)
                     v            v            v
               [Task 1: LLM]  [Task 2: RAG]  [Task 3: WebSearch]
```

1. **Event Loop៖** ជាអ្នកសម្របសម្រួលកណ្តាល (Scheduler) ដែលគ្រប់គ្រង និងឆ្លាស់វេនដំណើរការ Tasks ទាំងអស់។ យើងចាប់ផ្តើម Event Loop ដោយប្រើ `asyncio.run(main())`។
2. **Coroutine (`async def`)៖** អនុគមន៍ដែលអាចផ្អាកការដំណើរការជាបណ្តោះអាសន្នត្រង់ពាក្យគន្លឹះ **`await`** ដើម្បីប្រគល់សិទ្ធិគ្រប់គ្រងត្រឡប់ទៅ Event Loop ឱ្យរត់ការងារផ្សេងសិន។
   * *ប្រយ័ត្ន៖* ការហៅ `my_coro()` ដោយគ្មាន `await` មិនបានដំណើរការកូដទេ វាគ្រាន់តែបង្កើត Coroutine Object ប៉ុណ្ណោះ។
3. **Tasks និង `asyncio.gather()`៖** ដើម្បីឱ្យ Coroutines ច្រើនរត់ **ស្របគ្នា (Concurrently)** យើងត្រូវរុំវាជា Tasks (`asyncio.create_task()`) ឬប្រើ `await asyncio.gather(coro1(), coro2(), ...)` (ឬ `asyncio.TaskGroup()` ក្នុង Python 3.11+ ដែលមានសុវត្ថិភាពខ្ពស់ចំពោះការលុបចោល Tasks ពេលមាន Error)។
4. **ការគ្រប់គ្រងសុវត្ថិភាពក្នុង Production (Rate Limiting & Timeouts)៖**
   * **`asyncio.Semaphore(max_concurrent)`៖** កំណត់ចំនួនសំណើអតិបរមាដែលអាចរត់ក្នុងពេលតែមួយ (ឧ. មិនលើស $5$ សំណើព្រមគ្នា) ដើម្បីការពារកុំឱ្យ LLM API បិទសិទ្ធិ (**HTTP 429 Too Many Requests**)។
   * **`asyncio.wait_for(coro, timeout=5.0)`៖** កំណត់ពេលវេលារង់ចាំអតិបរមា បើលើសកំណត់វានឹងបោះ `asyncio.TimeoutError` ដើម្បីកុំឱ្យ AI Agent គាំងរង់ចាំជារៀងរហូត។
   * **`asyncio.to_thread(blocking_func, *args)`៖** ប្រសិនបើត្រូវហៅអនុគមន៍ Synchronous/Blocking នៅខាងក្នុង `async def` ត្រូវរុញវាទៅរត់ក្នុង Thread Pool ដើម្បីកុំឱ្យវាបិទគាំង (Block) Event Loop ទាំងមូល។

---

### ២.៣ ការហៅ REST / LLM APIs និង Token Streaming សម្រាប់ AI Agents

ក្នុងប្រព័ន្ធ AI ទំនើប ការប្រើបណ្ណាល័យ `requests` នៅខាងក្នុង `async def` គឺជាកំហុសធ្ងន់ធ្ងរ ព្រោះ `requests` ជា **Synchronous/Blocking**។ ស្តង់ដារឧស្សាហកម្មសម្រាប់ Async Python គឺបណ្ណាល័យ **`httpx`** (`httpx.AsyncClient`) ឬ **`aiohttp`**៖
* **Connection Pooling៖** ការបង្កើត `async with httpx.AsyncClient() as client:` តែម្តង ហើយប្រើឡើងវិញសម្រាប់សំណើរាប់រយ ជួយសន្សំពេលវេលា TCP/TLS Handshake បានយ៉ាងច្រើន។
* **Server-Sent Events (SSE) & Async Generators (`async for`)៖** ជំនួសឱ្យការឱ្យអ្នកប្រើប្រាស់រង់ចាំ $10$ វិនាទីទម្រាំ LLM សរសេរចប់ទាំងស្រុង APIs ទំនើបបញ្ជូនពាក្យម្តង $1$ Token តាមរយៈ Streaming ដែលត្រូវបានអានដោយ **`async for token in stream:`** ដើម្បីបង្ហាញលើអេក្រង់ភ្លាមៗ (កាត់បន្ថយ Time-To-First-Token — TTFT)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ Sequential vs. `asyncio.gather` និង Rate Limiting (`asyncio.Semaphore`) សម្រាប់ AI Agent Tools

កូដខាងក្រោមដំណើរការបានផ្ទាល់ដោយប្រើ Python Standard Library ដើម្បីប្រៀបធៀបល្បឿនរវាងការហៅ Tools ជាលំដាប់ ការហៅស្របគ្នា និងការកំណត់ព្រំដែនសំណើ៖

```python
import asyncio
import time

async def call_ai_tool(tool_name: str, latency_sec: float) -> dict[str, str]:
    """ក្លែងធ្វើការហៅ External API / AI Tool ដែលត្រូវការពេលរង់ចាំ Network I/O។"""
    await asyncio.sleep(latency_sec)  # Non-blocking sleep (ប្រគល់សិទ្ធិឱ្យ Event Loop)
    return {"tool": tool_name, "status": "ok", "data": f"Result from {tool_name}"}

async def call_with_rate_limit(
    sem: asyncio.Semaphore,
    tool_name: str,
    latency_sec: float
) -> dict[str, str]:
    """ការពារ HTTP 429 Rate Limit ដោយអនុញ្ញាតឱ្យរត់ស្របគ្នាត្រឹមចំនួនកំណត់នៃ Semaphore។"""
    async with sem:
        return await call_ai_tool(tool_name, latency_sec)

async def main() -> None:
    tools = [
        ("WebSearch", 0.30),
        ("VectorDB_RAG", 0.25),
        ("WeatherAPI", 0.20),
        ("SQLDatabase", 0.35),
        ("StockPriceAPI", 0.25),
    ]

    # ១. ការហៅជាលំដាប់ (Sequential) -> ចំណាយពេលស្មើផលបូកសរុប (~1.35s)
    t0 = time.perf_counter()
    seq_results = [await call_ai_tool(name, lat) for name, lat in tools]
    t_seq = time.perf_counter() - t0

    # ២. ការហៅស្របគ្នាទាំងអស់ (Concurrent via asyncio.gather) -> ចំណាយពេលស្មើ max (~0.35s)
    t0 = time.perf_counter()
    conc_results = await asyncio.gather(*(call_ai_tool(name, lat) for name, lat in tools))
    t_conc = time.perf_counter() - t0

    # ៣. ការហៅស្របគ្នាដោយកំណត់ព្រំដែនអតិបរមា 2 សំណើក្នុងពេលតែមួយ (Semaphore(2))
    sem = asyncio.Semaphore(2)
    t0 = time.perf_counter()
    limited_results = await asyncio.gather(*(call_with_rate_limit(sem, name, lat) for name, lat in tools))
    t_lim = time.perf_counter() - t0

    print("=== ប្រៀបធៀបល្បឿនហៅ 5 AI Agent Tools ===")
    print(f"  1. Sequential (ម្តង ១)             : {t_seq:.3f} s  (Results: {len(seq_results)})")
    print(f"  2. Async Concurrent (asyncio.gather): {t_conc:.3f} s  (លឿនជាង {t_seq / t_conc:.1f} ដង!)")
    print(f"  3. Rate-Limited (Semaphore=2)       : {t_lim:.3f} s  (Results: {len(limited_results)})")

if __name__ == "__main__":
    asyncio.run(main())
```

---

### ៣.២ LLM Token Streaming (`async for`), Timeout និង Production Async API Client Pattern

```python
import asyncio
from typing import AsyncIterator

# ១. Async Generator សម្រាប់ក្លែងធ្វើការបាញ់ Tokens ម្តងមួយៗពី LLM (Streaming)
async def stream_llm_tokens(prompt: str) -> AsyncIterator[str]:
    """ផលិត Tokens ជាបន្តបន្ទាប់តាមបែប Asynchronous Streaming (កាត់បន្ថយ TTFT)។"""
    tokens = ["Async", " Python", " makes", " AI", " Agents", " fast", " and", " responsive!"]
    for tok in tokens:
        await asyncio.sleep(0.03)  # ក្លែងធ្វើពេលវេលាបង្កើត ១ Token
        yield tok

# ២. ការដោះស្រាយ Timeout និងការហៅ API ដោយមាន Fallback
async def fetch_slow_api(delay: float) -> str:
    await asyncio.sleep(delay)
    return "Fresh API Data"

async def safe_fetch_with_timeout(delay: float, timeout: float = 0.2) -> str:
    try:
        return await asyncio.wait_for(fetch_slow_api(delay), timeout=timeout)
    except asyncio.TimeoutError:
        return "[FALLBACK] API ឆ្លើយតបយឺតលើសកំណត់ -> ប្រើទិន្នន័យ Cache ជំនួស"

async def demo_streaming_and_timeout() -> None:
    print("=== ១. LLM Token Streaming (async for) ===")
    print("  Assistant: ", end="", flush=True)
    async for token in stream_llm_tokens("Why use asyncio?"):
        print(token, end="", flush=True)
    print("\n")

    print("=== ២. Timeout Handling (asyncio.wait_for) ===")
    fast_res = await safe_fetch_with_timeout(delay=0.05, timeout=0.2)
    slow_res = await safe_fetch_with_timeout(delay=0.50, timeout=0.2)
    print(f"  Fast Call (0.05s): {fast_res}")
    print(f"  Slow Call (0.50s): {slow_res}")

if __name__ == "__main__":
    asyncio.run(demo_streaming_and_timeout())
```

*គំរូស្តង់ដារសម្រាប់ការហៅ REST / LLM API ពិតប្រាកដដោយប្រើបណ្ណាល័យ `httpx` (តំឡើងតាម `pip install httpx`)៖*

```python
# គំរូស្តង់ដារ Production សម្រាប់ហៅ REST / LLM API ជាមួយ httpx.AsyncClient
# import httpx
#
# async def query_llm_endpoint(client: httpx.AsyncClient, prompt: str, api_key: str) -> dict:
#     response = await client.post(
#         "https://api.example-llm.com/v1/chat/completions",
#         headers={"Authorization": f"Bearer {api_key}"},
#         json={"model": "gemini-pro", "messages": [{"role": "user", "content": prompt}]},
#         timeout=15.0,
#     )
#     response.raise_for_status()  # បោះ HTTPStatusError បើ Status >= 400 (ឧ. 429, 500)
#     return response.json()
#
# async def batch_query(prompts: list[str], api_key: str) -> list[dict]:
#     async with httpx.AsyncClient() as client:  # ប្រើ Connection Pool រួមគ្នា
#         tasks = [query_llm_endpoint(client, p, api_key) for p in prompts]
#         return await asyncio.gather(*tasks)
```

---

### ៣.៣ CPU-Bound Parallelism: `ThreadPoolExecutor` ធៀបនឹង `ProcessPoolExecutor` (GIL Impact)

```python
import time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor

def heavy_cpu_task(n: int) -> int:
    """ភារកិច្ច CPU-Bound សុទ្ធក្នុង Python (ឧ. ការគណនាស្មុគស្មាញ ឬ Custom Preprocessing)។"""
    total = 0
    for i in range(n):
        total += i * i
    return total

if __name__ == "__main__":
    # កំណត់ចំណាំ៖ ត្រូវដាក់កូដ ProcessPoolExecutor ក្នុង if __name__ == "__main__": ជានិច្ច
    # ដើម្បីការពារការបង្កើត Process វិលជុំគ្មានទីបញ្ចប់លើ Windows និង macOS!
    workloads = [1_500_000] * 4

    # ១. Sequential
    t0 = time.perf_counter()
    res_seq = [heavy_cpu_task(w) for w in workloads]
    t_seq = time.perf_counter() - t0

    # ២. ThreadPoolExecutor (រងឥទ្ធិពល GIL ដូច្នេះមិនលឿនជាង Sequential ទេ!)
    t0 = time.perf_counter()
    with ThreadPoolExecutor(max_workers=4) as executor:
        res_thread = list(executor.map(heavy_cpu_task, workloads))
    t_thread = time.perf_counter() - t0

    # ៣. ProcessPoolExecutor (គេចផុតពី GIL ដោយរត់លើ 4 CPU Cores ដំណាលគ្នា!)
    t0 = time.perf_counter()
    with ProcessPoolExecutor(max_workers=4) as executor:
        res_proc = list(executor.map(heavy_cpu_task, workloads))
    t_proc = time.perf_counter() - t0

    print("=== CPU-Bound Benchmark (4 Tasks x 1.5M iterations) ===")
    print(f"  Sequential          : {t_seq:.3f} s")
    print(f"  ThreadPoolExecutor  : {t_thread:.3f} s (ជាប់ GIL)")
    print(f"  ProcessPoolExecutor : {t_proc:.3f} s (Multi-core Parallelism!)")
    print(f"  Results Identical   : {res_seq == res_thread == res_proc}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* ត្រូវបែងចែកប្រភេទភារកិច្ចមុនជ្រើសរើសឧបករណ៍៖ ប្រើ **`asyncio`** សម្រាប់ **I/O-Bound** (ការហៅ LLM APIs, RAG Vector Search, Web Tools), ប្រើ **`ThreadPoolExecutor`** សម្រាប់ I/O-Bound ជាមួយបណ្ណាល័យ Synchronous ចាស់ៗ និងប្រើ **`ProcessPoolExecutor`** សម្រាប់ **CPU-Bound** ដើម្បីគេចផុតពី **Python GIL**។
* ក្នុង `asyncio` ត្រូវប្រើ `asyncio.gather()` ដើម្បីរត់ Coroutines ស្របគ្នា, `asyncio.Semaphore()` ដើម្បីគ្រប់គ្រង Rate Limits (ការពារ HTTP 429), `asyncio.wait_for()` ដើម្បីកំណត់ Timeout និង `async for` សម្រាប់ **LLM Token Streaming**។
* ហាមប្រើប្រតិបត្តិការ Blocking (ដូចជា `time.sleep()` ឬ `requests.get()`) ដោយផ្ទាល់នៅខាងក្នុង `async def` ព្រោះវានឹងបង្កក Event Loop ទាំងមូល (ប្រើ `await asyncio.sleep()`, `httpx.AsyncClient` ឬ `await asyncio.to_thread()` ជំនួសវិញ)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង **Concurrency** និង **Parallelism**។ ហេតុអ្វីបានជា `asyncio` ដែលរត់លើ CPU Thread តែ **$1$** អាចបង្កើនល្បឿនការហៅ LLM API ចំនួន $20$ ដងបានលឿនជាងមុនជិត $20$ ដង?
2. តើ **GIL (Global Interpreter Lock)** ក្នុង CPython គឺជាអ្វី? ហេតុអ្វីបានជា `ThreadPoolExecutor` មិនជួយបង្កើនល្បឿនសម្រាប់ Loop គណនាគណិតវិទ្យាសុទ្ធក្នុង Python ប៉ុន្តែ `ProcessPoolExecutor` អាចបង្កើនល្បឿនបាន?
3. ក្នុងការបង្កើតប្រព័ន្ធ RAG ដែលត្រូវបាញ់សំណើបង្កើត Embeddings សម្រាប់ឯកសារចំនួន $500$ ទៅកាន់ API ដែលកំណត់ត្រឹម $10$ សំណើក្នុងពេលតែមួយ តើឧបករណ៍ណាមួយនៃ `asyncio` ដែលអ្នកត្រូវប្រើ ហើយវាជួយការពារកំហុស HTTP Status Code អ្វី?
4. ហេតុអ្វីបានជាការប្រើ **`if __name__ == "__main__":`** មានភាពចាំបាច់បំផុតនៅពេលប្រើ `ProcessPoolExecutor` ឬ `multiprocessing` លើប្រព័ន្ធប្រតិបត្តិការ Windows និង macOS?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Blocking the Event Loop ដោយប្រើ `time.sleep` ក្នុង `async def`)៖** វិស្វករម្នាក់សរសេរកូដ `asyncio.gather` ដើម្បីហៅ API ចំនួន $3$ ព្រមគ្នា (ក្នុង $1$ សំណើចំណាយ $1.0\text{ s}$) ដោយរំពឹងថាចំណាយពេលសរុប $1.0\text{ s}$ ប៉ុន្តែកម្មវិធីបែរជាចំណាយពេល $3.0\text{ s}$ ដូចរត់ជាលំដាប់៖

```python
import asyncio
import time

async def fetch_agent_tool(name: str) -> str:
    time.sleep(1.0)  # កំហុសធ្ងន់ធ្ងរ!
    return f"Done: {name}"

async def main():
    t0 = time.perf_counter()
    await asyncio.gather(fetch_agent_tool("A"), fetch_agent_tool("B"), fetch_agent_tool("C"))
    print(f"Total time: {time.perf_counter() - t0:.2f} s")  # Output: ~3.00 s!

asyncio.run(main())
```

* **សំណួរ៖** ហេតុអ្វីបានជា `asyncio.gather` ចំណាយពេល $3.00\text{ s}$ ជំនួសឱ្យ $1.00\text{ s}$? ចូរបង្ហាញវិធីកែសម្រួល $2$ យ៉ាង (១. ករណីសរសេរ Async ផ្ទាល់ និង ២. ករណីដែលត្រូវហៅអនុគមន៍ Blocking របស់បណ្ណាល័យខាងក្រៅដែលមិនអាចកែប្រែបាន)។

**ករណីទី ២ (ភ្លេច `await` លើ Coroutine និងមិនចាប់ Exception ក្នុង `asyncio.gather`)៖** និស្សិតម្នាក់ហៅ Coroutine ដោយភ្លេច `await` ហើយនៅពេលប្រើ `asyncio.gather` លើ Tools ចំនួន $3$ ប្រសិនបើ Tool ទី $2$ បោះកំហុស `ValueError` នោះលទ្ធផលល្អពី Tool ទី $1$ និងទី $3$ ត្រូវបាត់បង់ទាំងអស់៖

```python
import asyncio

async def get_data():
    await asyncio.sleep(0.1)
    return "OK"

async def main():
    res = get_data()  # កំហុសទី ១: ភ្លេច await!
    print(res)        # Output: <coroutine object get_data at 0x...> + RuntimeWarning!
```

* **សំណួរ៖**
  1. ហេតុអ្វីបានជា `print(res)` បង្ហាញ `<coroutine object ...>` ជំនួសឱ្យ `"OK"`?
  2. ក្នុង `asyncio.gather(t1(), t2(), t3())` តើត្រូវបន្ថែមប៉ារ៉ាម៉ែត្រអ្វីដើម្បីឱ្យលទ្ធផលពី `t1()` និង `t3()` នៅតែត្រឡប់មកវិញ ទោះបី `t2()` បោះ Exception ក៏ដោយ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Async Parallel AI Agent Tool Dispatcher ជាមួយ Timeout និង Graceful Error Handling)៖**
   * ក្លែងធ្វើ Tools ចំនួន $4$ ដែលមានលក្ខណៈខុសៗគ្នា៖
     * `tool_search`: ចំណាយពេល $0.15\text{ s}$ $\to$ ត្រឡប់ `"3 articles found"`
     * `tool_db`: ចំណាយពេល $0.20\text{ s}$ $\to$ ត្រឡប់ `"User profile loaded"`
     * `tool_broken`: ចំណាយពេល $0.10\text{ s}$ $\to$ បោះ `RuntimeError("API Key Invalid")`
     * `tool_slow`: ចំណាយពេល $1.50\text{ s}$ $\to$ ត្រឡប់ `"Slow report"` (យឺតលើសកំណត់!)
   * សរសេរអនុគមន៍ `dispatch_tools(tool_specs, timeout=0.5)` ដែលរត់ Tools ទាំង $4$ **ស្របគ្នា** ដោយប្រើ `asyncio.wait_for` និង `asyncio.gather(..., return_exceptions=True)` ដើម្បីឱ្យ AI Agent ទទួលបានវចនានុក្រមលទ្ធផលពេញលេញដោយមិនគាំងកម្មវិធី (បង្ហាញ `"OK"`, `"TIMEOUT"`, ឬ `"ERROR"` សម្រាប់ Tool នីមួយៗ)។
2. **លំហាត់ទី ២ (Rate-Limited Async Batch Embedding Processor)៖**
   * សរសេរអនុគមន៍ `process_embedding_batch(texts: list[str], max_concurrency: int = 3)` ដែលក្លែងធ្វើការបាញ់សំណើបង្កើត Embeddings លើអត្ថបទចំនួន $10$ ប្រយោគ (ក្នុង $1$ សំណើចំណាយ `0.1 s`)។
   * ប្រើ `asyncio.Semaphore(max_concurrency)` និងរាប់ចំនួនសំណើកំពុងដំណើរការព្រមគ្នាអតិបរមា (`peak_active`) ដើម្បីផ្ទៀងផ្ទាត់តាមកូដថា `peak_active <= max_concurrency` ជានិច្ច។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Concurrency** គឺជាការឆ្លាស់វេនគ្រប់គ្រងភារកិច្ចច្រើនក្នុងពេលតែមួយ (អាចរត់លើ $1$ CPU Core) ចំណែក **Parallelism** គឺជាការអនុវត្តភារកិច្ចច្រើនដំណាលគ្នាលើ CPU Cores ច្រើន។ ការហៅ LLM API ជាការងារ **I/O-Bound** (ចំណាយពេល $99\%$ រង់ចាំការឆ្លើយតបពី Server របស់ Google/OpenAI) ដូច្នេះ `asyncio` ផ្ញើសំណើទាំង $20$ ចេញព្រមគ្នាក្នុងរយៈពេលប៉ុន្មានមីក្រូវិនាទី រួចរង់ចាំការឆ្លើយតបទាំងអស់ព្រមគ្នា ធ្វើឱ្យពេលវេលាសរុបថយពី $20 \times t$ មកត្រឹម $\approx t$។
2. **GIL** គឺជា Mutex Lock ក្នុង CPython ដែលអនុញ្ញាតឱ្យ Thread តែ $1$ រត់ Python Bytecode ក្នុងពេលតែមួយដើម្បីការពារ Reference Counting នៃអង្គចងចាំ។ ដូច្នេះ Threads ច្រើនក្នុង Process តែមួយត្រូវដណ្តើមវេនគ្នាប្រើ $1$ Core លើកូដ CPU-Bound។ ចំណែក `ProcessPoolExecutor` បង្កើត OS Processes ដាច់ដោយឡែកពីគ្នា ដែល Process នីមួយៗមាន Python Interpreter និង GIL ផ្ទាល់ខ្លួន ទើបអាចប្រើប្រាស់គ្រប់ CPU Cores ដំណាលគ្នាបាន។
3. ត្រូវប្រើ **`asyncio.Semaphore(10)`** ដើម្បីដាក់កំហិតឱ្យមានសំណើកំពុងដំណើរការព្រមគ្នាអតិបរមាត្រឹម $10$។ វាជួយការពារកំហុស **HTTP 429 (Too Many Requests / Rate Limit Exceeded)**។
4. លើប្រព័ន្ធ Windows និង macOS ម៉ូឌុល `multiprocessing` ប្រើវិធីសាស្ត្រ **`spawn`** ដើម្បីបង្កើត Child Processes ថ្មី ដែលវានឹងធ្វើការ `import` ឯកសារ Python មេឡើងវិញពីលើដល់ក្រោម។ ប្រសិនបើមិនដាក់កូដបង្កើត `ProcessPoolExecutor` ក្នុងប្លុក `if __name__ == "__main__":` ទេ Child Process នីមួយៗនឹងបង្កើត Child Processes ថ្មីៗគ្មានទីបញ្ចប់ (Infinite Process Fork Bomb / `RuntimeError`)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Blocking Event Loop)៖** `time.sleep(1.0)` បង្កក (Block) OS Thread ទាំងមូលដែល Event Loop កំពុងរត់ ដូច្នេះ Event Loop មិនអាចប្តូរទៅរត់ Task `"B"` ឬ `"C"` បានទេរហូតដល់ `"A"` ចប់ទាំងស្រុង។
   * **វិធីកែទី ១ (Async ផ្ទាល់)៖** ប្តូរ `time.sleep(1.0)` ទៅជា `await asyncio.sleep(1.0)`។
   * **វិធីកែទី ២ (សម្រាប់អនុគមន៍ Blocking របស់បណ្ណាល័យខាងក្រៅ)៖** ប្រើ `await asyncio.to_thread(time.sleep, 1.0)` ដើម្បីរុញវាទៅរត់ក្នុង Background Thread Pool។
2. **ករណីទី ២៖**
   * ការហៅ Coroutine `get_data()` ដោយគ្មាន `await` គ្រាន់តែបង្កើត Coroutine Object មិនទាន់ដំណើរការទេ ដូច្នេះត្រូវសរសេរ `res = await get_data()`។
   * ដើម្បីការពារកុំឱ្យកំហុសនៃ Task មួយលុបចោលលទ្ធផលនៃ Tasks ផ្សេងទៀត ត្រូវបន្ថែម **`return_exceptions=True`** ក្នុង `asyncio.gather(t1(), t2(), t3(), return_exceptions=True)` (ពេលនោះ Exception នឹងត្រូវត្រឡប់មកជាធាតុក្នុង List លទ្ធផលជំនួសឱ្យការផ្អាកកម្មវិធី)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import asyncio
import time

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Async Parallel AI Agent Tool Dispatcher ---
async def run_mock_tool(name: str, delay: float, should_fail: bool = False) -> str:
    await asyncio.sleep(delay)
    if should_fail:
        raise RuntimeError(f"{name}: API Key Invalid")
    return f"Data from {name}"

async def dispatch_tools(
    tool_specs: list[tuple[str, float, bool]],
    timeout: float = 0.5
) -> dict[str, dict[str, str]]:
    """រត់ AI Agent Tools ទាំងអស់ស្របគ្នា ដោយមាន Timeout និង Graceful Error Handling។"""
    coros = [
        asyncio.wait_for(run_mock_tool(name, delay, fail), timeout=timeout)
        for name, delay, fail in tool_specs
    ]
    raw_results = await asyncio.gather(*coros, return_exceptions=True)

    summary: dict[str, dict[str, str]] = {}
    for (name, _, _), res in zip(tool_specs, raw_results):
        if isinstance(res, asyncio.TimeoutError):
            summary[name] = {"status": "TIMEOUT", "output": f"Exceeded {timeout}s limit"}
        elif isinstance(res, Exception):
            summary[name] = {"status": "ERROR", "output": str(res)}
        else:
            summary[name] = {"status": "OK", "output": res}
    return summary

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Rate-Limited Async Batch Embedding Processor ---
async def process_embedding_batch(texts: list[str], max_concurrency: int = 3) -> tuple[list[list[float]], int]:
    sem = asyncio.Semaphore(max_concurrency)
    active_count = 0
    peak_active = 0

    async def embed_one(idx: int, text: str) -> list[float]:
        nonlocal active_count, peak_active
        async with sem:
            active_count += 1
            peak_active = max(peak_active, active_count)
            try:
                await asyncio.sleep(0.1)  # ក្លែងធ្វើ Embedding API call
                return [float(idx), float(len(text))]
            finally:
                active_count -= 1

    embeddings = await asyncio.gather(*(embed_one(i, t) for i, t in enumerate(texts)))
    return embeddings, peak_active

async def run_labs() -> None:
    print("=== Lab 1: Async AI Agent Tool Dispatcher (timeout=0.5s) ===")
    specs = [
        ("tool_search", 0.15, False),
        ("tool_db",     0.20, False),
        ("tool_broken", 0.10, True),
        ("tool_slow",   1.50, False),
    ]
    t0 = time.perf_counter()
    report = await dispatch_tools(specs, timeout=0.5)
    print(f"Completed in {time.perf_counter() - t0:.2f}s:")
    for name, info in report.items():
        print(f"  - {name:12} | [{info['status']:7}] {info['output']}")

    print("\n=== Lab 2: Rate-Limited Batch Embedding Processor (max_concurrency=3) ===")
    sample_texts = [f"Document chunk number {i}" for i in range(10)]
    t0 = time.perf_counter()
    embs, peak = await process_embedding_batch(sample_texts, max_concurrency=3)
    print(f"Processed {len(embs)} embeddings in {time.perf_counter() - t0:.2f}s | Peak Active: {peak} (Limit: 3)")
    assert peak <= 3, "Exceeded Semaphore concurrency limit!"

if __name__ == "__main__":
    asyncio.run(run_labs())
```