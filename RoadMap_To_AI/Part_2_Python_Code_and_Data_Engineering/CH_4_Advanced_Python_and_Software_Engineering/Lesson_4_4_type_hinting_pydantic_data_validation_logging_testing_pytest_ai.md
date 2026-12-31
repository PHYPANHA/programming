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

### មេរៀនទី ៤.៤៖ Type Hinting, Pydantic Data Validation, Logging និង Testing (`pytest`) សម្រាប់ប្រព័ន្ធ AI កម្រិតឧស្សាហកម្ម
*(Type Hinting, Pydantic Data Validation, Structured Logging, and Automated Testing with `pytest`)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, `typing`, `logging`, `unittest.mock`, **Pydantic v2**, **`pytest`**, `mypy`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **សរសេរ Type Hints កម្រិតខ្ពស់** (`|`, `Literal`, `TypedDict`, `Protocol`, `Callable`) និងយល់ដឹងពីភាពខុសគ្នារវាង **Static Type Checking (`mypy`)** និង **Runtime Validation** ដើម្បីកាត់បន្ថយកំហុសកូដមុនពេលដាក់ដំណើរការ។
2. **ប្រើប្រាស់ Pydantic v2 (`BaseModel`, `Field`, `@field_validator`)** ដើម្បីផ្ទៀងផ្ទាត់ទិន្នន័យបញ្ចូល/បញ្ចេញ បង្កើត **JSON Schema** សម្រាប់ **Structured LLM Outputs & Tool Calling** និងគ្រប់គ្រងអថេរបរិស្ថាន (API Keys / Configs) ដោយសុវត្ថិភាព។
3. **ជំនួសការប្រើ `print()` ដោយប្រព័ន្ធ Structured Logging (`logging`)** ប្រកបដោយវិជ្ជាជីវៈ (Log Levels, Handlers, Formatters) ដើម្បីតាមដានល្បឿន ការប្រើប្រាស់ Tokens និងកំហុសនៃប្រព័ន្ធ AI Agent ក្នុង Production។
4. **រចនា និងសរសេរ Unit Tests ដោយស្វ័យប្រវត្តិជាមួយ `pytest`** (`fixtures`, `@pytest.mark.parametrize`, និង **Mocking LLM APIs**) ដើម្បីធានាថាការកែប្រែកូដ AI មានភាពត្រឹមត្រូវ លឿន មិនពឹងផ្អែកលើអ៊ីនធឺណិត និងមិនចំណាយថ្លៃ API ពេលធ្វើតេស្ត។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

ប្រព័ន្ធ AI ទំនើបមានលក្ខណៈពិសេសមួយដែលខុសពីកម្មវិធី Software ប្រពៃណី៖ **ទិន្នន័យបញ្ចេញនៃម៉ូដែល LLM មានភាពមិនប្រាកដប្រជា (Non-Deterministic)**។ ឧទាហរណ៍ យើងស្នើឱ្យ LLM ឆ្លើយជាទម្រង់ JSON ប៉ុន្តែជួនកាលវាអាចបំភ្លេចវាល (Field) មួយ ឬដាក់តម្លៃជាអក្សរ `"85%"` ជំនួសឱ្យលេខ `0.85` ដែលធ្វើឱ្យប្រព័ន្ធ AI Agent គាំងទាំងស្រុង។ ដើម្បីកសាងប្រព័ន្ធ AI កម្រិតឧស្សាហកម្មដែលអាចទុកចិត្តបាន (Production-Grade Reliability) វិស្វករត្រូវពឹងផ្អែកលើសសរស្តម្ភវិស្វកម្មទាំង $4$ ខាងក្រោម។

---

### ២.១ Type Hinting និង Static Type Checking (`typing` & `mypy`)

Python គឺជាភាសា **Dynamically Typed** (ពិនិត្យប្រភេទទិន្នន័យតែពេលកំពុងរត់ Runtime)។ ការបន្ថែម **Type Hints** (PEP 484+) ជួយឱ្យ IDE (VS Code / PyCharm), អ្នកសហការក្រុម និងឧបករណ៍វិភាគកូដស្វ័យប្រវត្តិ (**`mypy` / `pyright`**) អាចរកឃើញកំហុសប្រភេទទិន្នន័យ **មុនពេលរត់កូដ**។

> **ចំណាំដ៏សំខាន់បំផុត៖** Python Interpreter **មិនអនុវត្តការបង្ខំ (Enforce) Type Hints នៅពេល Runtime ទេ!** ឧទាហរណ៍ ប្រសិនបើអ្នកសរសេរ `def add(a: int, b: int) -> int:` ហើយហៅ `add("hello", " world")` កម្មវិធី Python នឹងនៅតែរត់ដោយមិនបោះ `TypeError` ឡើយ។ ដើម្បីត្រួតពិនិត្យនៅពេល Runtime យើងត្រូវប្រើ **Pydantic**។

#### ឧបករណ៍ Type Hinting សំខាន់ៗសម្រាប់វិស្វកម្ម AI (Python 3.10+)
* **Union & Optional (`X | Y`, `X | None`)៖** បង្ហាញថាអថេរអាចជាប្រភេទណាមួយក្នុងចំណោមនោះ (ជំនួស `Union[X, Y]` និង `Optional[X]` ចាស់)។
* **`Literal["user", "assistant", "system"]`៖** កំណត់តម្លៃថេរជាក់លាក់ដែលអនុញ្ញាត (ល្អឥតខ្ចោះសម្រាប់ Role នៃសារ Chat ឬឈ្មោះម៉ូដែល AI)។
* **`TypedDict`៖** កំណត់រចនាសម្ព័ន្ធ Key និងប្រភេទ Value នៃ `dict` (ប្រើញឹកញាប់បំផុតក្នុង **LangGraph Agent State** និង JSON Payloads)។
* **`Protocol` (Structural Subtyping / Duck Typing)៖** កំណត់ Interface ដោយមិនចាំបាច់ឱ្យថ្នាក់កូនស្នងមរតក (Inherit) ផ្ទាល់ពី `ABC` ទេ ពោលគឺឱ្យតែថ្នាក់ណាមួយមាន Method ដូចគ្នា (ឧ. `def embed(self, text: str) -> list[float]:`) គឺអាចប្រើជំនួសគ្នាបានភ្លាម។

---

### ២.២ ការផ្ទៀងផ្ទាត់ទិន្នន័យនៅពេល Runtime ជាមួយ Pydantic v2

**Pydantic** (ស្នូលនៃ FastAPI, LangChain, OpenAI SDK, Anthropic SDK និង Google GenAI SDK) ប្រើប្រាស់ Python Type Hints ដើម្បីធ្វើ **Runtime Data Validation**, **Serialization/Deserialization (JSON $\leftrightarrow$ Python Object)** និង **JSON Schema Generation** ដោយមានល្បឿនលឿនបំផុតព្រោះស្នូលរបស់ Pydantic v2 (`pydantic-core`) ត្រូវបានសរសេរជាភាសា **Rust**។

#### តួនាទីស្នូលទាំង ៣ របស់ Pydantic ក្នុងប្រព័ន្ធ AI Agent
1. **Structured LLM Outputs & Tool Calling៖**
   តាមរយៈ Method `MyModel.model_json_schema()` យើងបម្លែងថ្នាក់ Pydantic ទៅជា **JSON Schema** រួចផ្ញើទៅ LLM API (ឧ. Gemini `response_schema` ឬ OpenAI Structured Outputs) ដើម្បីបង្ខំឱ្យ LLM ឆ្លើយត្រឡប់មកវិញជា JSON ត្រឹមត្រូវតាមទម្រង់។ បន្ទាប់មកយើងប្រើ `MyModel.model_validate_json(raw_json)` ដើម្បីផ្ទៀងផ្ទាត់ និងបម្លែងចម្លើយ LLM ទៅជា Python Object ភ្លាមៗ។
2. **Constraint Validation (`Field` & `@field_validator`)៖**
   កំណត់លក្ខខណ្ឌតឹងរ៉ឹងលើតម្លៃ ដូចជា `confidence: float = Field(ge=0.0, le=1.0)` (ត្រូវស្ថិតក្នុង $[0, 1]$), `min_length=1` ឬការផ្ទៀងផ្ទាត់តក្កវិជ្ជាផ្ទាល់ខ្លួនដោយ `@field_validator` និង `@model_validator`។
3. **ការគ្រប់គ្រងការកំណត់រចនាសម្ព័ន្ធ (`pydantic-settings`)៖**
   ផ្ទុកអថេរបរិស្ថាន (`.env` ដូចជា `API_KEY`, `MODEL_NAME`, `TIMEOUT_SEC`) ដោយស្វ័យប្រវត្តិ និងផ្ទៀងផ្ទាត់ភ្លាមៗពេលកម្មវិធីចាប់ផ្តើម (Fail-Fast Principle) ព្រមទាំងប្រើ **`SecretStr`** ដើម្បីការពារកុំឱ្យ API Key លេចធ្លាយក្នុង Logs។

#### តារាងប្រៀបធៀប `@dataclass` ធៀបនឹង `pydantic.BaseModel`

| លក្ខណៈវិនិច្ឆ័យ | `dataclasses.dataclass` | `pydantic.BaseModel` (v2) |
| :--- | :---: | :---: |
| **ការតំឡើង** | Standard Library (ស្រាប់ក្នុង Python) | External Library (`pip install pydantic`) |
| **Runtime Type Validation** | **ទេ** (មិនត្រួតពិនិត្យប្រភេទពេលរត់ទេ) | **បាទ/ចាស** (ត្រួតពិនិត្យ និងបោះ `ValidationError`) |
| **Automatic Type Coercion** | ទេ | បាទ/ចាស (ឧ. `"0.85"` $\to$ `0.85` ឬបិទបានដោយ `strict=True`) |
| **JSON Schema Generation** | ទេ | **បាទ/ចាស** (`.model_json_schema()` សម្រាប់ LLM Tools) |
| **ល្បឿនបង្កើត Object** | លឿនបំផុត | លឿនខ្លាំង (ស្នូលភាសា Rust) |
| **ពេលណាគួរប្រើ?** | ទិន្នន័យផ្ទៃក្នុងដែលទុកចិត្តបាន (Internal State) | ព្រំដែនទិន្នន័យខាងក្រៅ (APIs, User Inputs, LLM Outputs) |

---

### ២.៣ ការកត់ត្រាប្រព័ន្ធប្រកបដោយវិជ្ជាជីវៈ (Structured Logging & Observability)

ក្នុងកម្មវិធី Production ការប្រើ `print()` គឺជាកំហុសវិស្វកម្ម ព្រោះវាគ្មានកាលបរិច្ឆេទ (Timestamp), គ្មានកម្រិតភាពធ្ងន់ធ្ងរ (Severity Level), មិនអាចបិទ/បើកតាមបរិស្ថាន (Dev vs. Prod) និងមិនអាចបញ្ជូនទៅកាន់ប្រព័ន្ធតាមដាន (File / CloudWatch / Datadog) បានឡើយ។

#### កម្រិតសំខាន់ៗទាំង ៥ នៃម៉ូឌុល `logging` ក្នុង Python

| កម្រិត (Level) | តម្លៃលេខ | ពេលណាត្រូវប្រើក្នុងប្រព័ន្ធ AI / Agent? |
| :--- | :---: | :--- |
| **`DEBUG`** | $10$ | ព័ត៌មានលម្អិតសម្រាប់ជួសជុលកំហុស (ឧ. Raw Prompt ទាំងមូល, Vector scores លម្អិត) |
| **`INFO`** | $20$ | ដំណើរការធម្មតាសំខាន់ៗ (ឧ. `Agent started`, `LLM latency=420ms, tokens=350`) |
| **`WARNING`** | $30$ | ព្រឹត្តិការណ៍មិនប្រក្រតីតែកម្មវិធីនៅបន្តបាន (ឧ. `HTTP 429 Retry 1/3`, `Fallback to Cache`) |
| **`ERROR`** | $40$ | កំហុសដែលធ្វើឱ្យភារកិច្ចមួយបរាជ័យ (ឧ. `Tool execution failed`, `ValidationError on LLM JSON`) |
| **`CRITICAL`** | $50$ | កំហុសធ្ងន់ធ្ងរដែលធ្វើឱ្យប្រព័ន្ធទាំងមូលឈប់ដំណើរការ (ឧ. `Database unreachable`, `GPU OOM`) |

* **វិធានសុវត្ថិភាព Logging (Security & Performance)៖**
  1. ប្រើ `logger = logging.getLogger(__name__)` ក្នុងរាល់ឯកសារ Python (ជៀសវាងការហៅ Root Logger ផ្ទាល់)។
  2. **ហាម Log ព័ត៌មានសម្ងាត់ (PII / API Keys / Passwords)** ជាដាច់ខាត!
  3. ក្នុង Production និយមប្រើ **Structured JSON Logging** (កត់ត្រាជា JSON មួយជួរក្នុង ១ Event) ដើម្បីឱ្យប្រព័ន្ធត្រួតពិនិត្យអាចស្វែងរក (Query) និងបង្កើត Dashboard វាស់ Latency / Token Cost ដោយស្វ័យប្រវត្តិ។

---

### ២.៤ ការធ្វើតេស្តស្វ័យប្រវត្តិសម្រាប់ប្រព័ន្ធ AI ជាមួយ `pytest`

ការសរសេរតេស្តស្វ័យប្រវត្តិ (**Unit Testing & Integration Testing**) ធានាថាការកែសម្រួលកូដថ្មីមិនធ្វើឱ្យខូចមុខងារចាស់ (**Regression Prevention**)។

#### ១. លំនាំសរសេរតេស្តស្តង់ដារ (AAA Pattern)
1. **Arrange (រៀបចំ)៖** បង្កើតទិន្នន័យសាកល្បង និង Mock Objects។
2. **Act (អនុវត្ត)៖** ហៅអនុគមន៍ ឬ Method ដែលចង់ធ្វើតេស្ត។
3. **Assert (ផ្ទៀងផ្ទាត់)៖** ពិនិត្យលទ្ធផលដោយប្រើ `assert` ឬ `pytest.raises(ExpectedError)`។

#### ២. លក្ខណៈពិសេសស្នូលទាំង ៣ នៃ `pytest`
* **`@pytest.fixture`៖** បង្កើតធនធាន ឬទិន្នន័យតេស្តដែលអាចប្រើឡើងវិញបានគ្រប់ Test Functions (ជៀសវាងការសរសេរកូដរៀបចំដដែលៗ)។
* **`@pytest.mark.parametrize`៖** រត់តេស្តអនុគមន៍តែ $1$ លើករណីបញ្ចូលខុសៗគ្នាច្រើន (Edge Cases ដូចជា អត្ថបទទទេ, អត្ថបទវែង, តម្លៃអវិជ្ជមាន)។
* **Mocking (`unittest.mock.MagicMock` / `AsyncMock` / `monkeypatch`)៖** ក្នុង Unit Tests យើង **មិនត្រូវហៅ LLM API ពិតប្រាកដទេ** ព្រោះវា៖ (១) ចំណាយលុយ, (២) យឺត, (៣) ត្រូវការអ៊ីនធឺណិត និង (៤) ឆ្លើយមិនដូចគ្នាទាំងស្រុងរៀងរាល់លើក (Flaky Tests)។ ជំនួសមកវិញ យើងប្រើ **Mock** ដើម្បីក្លែងធ្វើចម្លើយពី LLM API ឱ្យលឿន ($<1\text{ ms}$) និងមានលទ្ធផលថេរ ($100\%$ Deterministic)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install pydantic pytest`)*

### ៣.១ Type Hinting (`Protocol`, `Literal`) និង Pydantic v2 Structured Output សម្រាប់ AI Agent

ឧទាហរណ៍ខាងក្រោមបង្ហាញពីរបៀបកំណត់ Schema នៃការសម្រេចចិត្តរបស់ AI Agent ដោយប្រើ Pydantic v2 បង្កើត JSON Schema ផ្ញើទៅ LLM និងផ្ទៀងផ្ទាត់ចម្លើយ JSON ត្រឡប់មកវិញ៖

```python
import json
from typing import Literal, Protocol
from pydantic import BaseModel, Field, SecretStr, ValidationError, field_validator

# ១. ប្រើ Protocol (Structural Subtyping) កំណត់ Interface សម្រាប់ LLM Client ណាមួយក៏បាន
class LLMClientProtocol(Protocol):
    def generate_json(self, prompt: str, schema: dict) -> str: ...

# ២. កំណត់ Structured Output Model ដោយ Pydantic v2
class AgentDecision(BaseModel):
    """រចនាសម្ព័ន្ធចម្លើយដែលបង្ខំឱ្យ AI Agent ត្រឡប់មកវិញយ៉ាងត្រឹមត្រូវ។"""
    intent: Literal["search_docs", "run_sql", "direct_answer"]
    confidence: float = Field(..., ge=0.0, le=1.0, description="កម្រិតទំនុកចិត្តចន្លោះ 0.0 ដល់ 1.0")
    reasoning: str = Field(..., min_length=5, description="ហេតុផលសង្ខេបនៃការសម្រេចចិត្ត")
    keywords: list[str] = Field(default_factory=list, max_length=5)

    @field_validator("keywords")
    @classmethod
    def clean_keywords(cls, v: list[str]) -> list[str]:
        """សម្អាតដកឃ្លា និងបម្លែងពាក្យគន្លឹះទៅអក្សរតូចដោយស្វ័យប្រវត្តិ។"""
        return [kw.strip().lower() for kw in v if kw.strip()]

# ៣. ការការពារ API Key ដោយ SecretStr (មិនបង្ហាញតម្លៃពិតពេល print ឬ Log)
class AgentConfig(BaseModel):
    model_name: str = "gemini-2.5-flash"
    api_key: SecretStr
    timeout_sec: float = Field(default=15.0, gt=0.0)

if __name__ == "__main__":
    # បង្ហាញ JSON Schema ដែលត្រូវផ្ញើទៅ LLM API
    schema = AgentDecision.model_json_schema()
    print("=== ១. Generated JSON Schema (Keys) ===")
    print("  Properties:", list(schema["properties"].keys()))

    # ផ្ទៀងផ្ទាត់ចម្លើយ JSON ត្រឹមត្រូវពី LLM
    valid_llm_json = json.dumps({
        "intent": "search_docs",
        "confidence": 0.92,
        "reasoning": "អ្នកប្រើប្រាស់សួរអំពីគោលការណ៍ផ្ទៃក្នុងក្រុមហ៊ុន",
        "keywords": ["  HR Policy ", "Leave ", ""]
    })
    decision = AgentDecision.model_validate_json(valid_llm_json)
    print("\n=== ២. Validated Pydantic Object ===")
    print(" ", decision)

    # សាកល្បងចម្លើយខុសពី LLM (confidence > 1.0 និង intent ខុសពី Literal)
    bad_llm_json = '{"intent": "hack_db", "confidence": 1.5, "reasoning": "ok"}'
    print("\n=== ៣. Catching Invalid LLM Output ===")
    try:
        AgentDecision.model_validate_json(bad_llm_json)
    except ValidationError as exc:
        print(f"  ចាប់បានកំហុសចំនួន {exc.error_count()} ចំណុច៖")
        for err in exc.errors():
            print(f"   - Field '{err['loc'][0]}': {err['msg']}")

    # ពិនិត្យសុវត្ថិភាព SecretStr
    cfg = AgentConfig(api_key="AIzaSySuperSecretKey12345")
    print("\n=== ៤. Safe Config Logging (SecretStr) ===")
    print("  Config repr:", cfg)  # បង្ហាញ SecretStr('**********') ជំនួសតម្លៃពិត!
```

---

### ៣.២ ការរៀបចំ Structured JSON Logging សម្រាប់តាមដាន AI Agent

```python
import json
import logging
import sys
from datetime import datetime, timezone

class JsonLogFormatter(logging.Formatter):
    """បម្លែង Log Record នីមួយៗទៅជា JSON ១ ជួរ (ស្តង់ដារ Production Observability)។"""

    def format(self, record: logging.LogRecord) -> str:
        log_payload: dict[str, object] = {
            "timestamp": datetime.now(timezone.utc).isoformat(),
            "level": record.levelname,
            "logger": record.name,
            "message": record.getMessage(),
        }
        # បន្ថែមវាលពិសេស (Extra context ដូចជា latency_ms, tokens, request_id)
        for key in ("request_id", "latency_ms", "tokens_used", "tool_name"):
            if hasattr(record, key):
                log_payload[key] = getattr(record, key)
        if record.exc_info:
            log_payload["exception"] = self.formatException(record.exc_info)
        return json.dumps(log_payload, ensure_ascii=False)

def setup_agent_logger(name: str = "ai_agent", level: int = logging.INFO) -> logging.Logger:
    logger = logging.getLogger(name)
    logger.setLevel(level)
    if not logger.handlers:
        handler = logging.StreamHandler(sys.stdout)
        handler.setFormatter(JsonLogFormatter())
        logger.addHandler(handler)
    return logger

if __name__ == "__main__":
    logger = setup_agent_logger("rag_agent", level=logging.INFO)
    logger.info("LLM call completed", extra={"request_id": "req-001", "latency_ms": 342.5, "tokens_used": 412})
    logger.warning("Rate limit approached, backing off", extra={"request_id": "req-001", "tool_name": "WebSearch"})
```

---

### ៣.៣ ការសរសេរ Unit Tests និង Mocking LLM APIs ជាមួយ `pytest`

ឧបមាថាយើងមានមុខងារ `route_user_query(query, llm_client)` ដែលប្រើ `AgentDecision` ពីផ្នែក ៣.១។ យើងសរសេរឯកសារតេស្ត (ឧ. `test_agent_router.py`) ដោយប្រើ **`pytest`** និង **`MagicMock`** ដើម្បីតេស្តគ្រប់ករណីទាំងអស់ដោយ **មិនបាច់ភ្ជាប់អ៊ីនធឺណិត ឬចំណាយលុយហៅ API ពិតឡើយ** (ដំណើរការដោយពាក្យបញ្ជា `pytest -v test_agent_router.py`)៖

```python
import json
import pytest
from unittest.mock import MagicMock
from pydantic import ValidationError

# --- កូដគោលដែលត្រូវធ្វើតេស្ត (System Under Test) ---
def route_user_query(query: str, llm_client: LLMClientProtocol) -> AgentDecision:
    if not query.strip():
        raise ValueError("សំណួរមិនអាចទទេបានទេ!")
    schema = AgentDecision.model_json_schema()
    raw_json = llm_client.generate_json(prompt=query.strip(), schema=schema)
    return AgentDecision.model_validate_json(raw_json)

# --- ឯកសារ Unit Tests ជាមួយ pytest ---
@pytest.fixture
def mock_llm() -> MagicMock:
    """Fixture បង្កើត Mock LLM Client ដែលត្រឡប់ចម្លើយ JSON ស្តង់ដារដោយមិនហៅ API ពិត។"""
    client = MagicMock()
    client.generate_json.return_value = json.dumps({
        "intent": "search_docs",
        "confidence": 0.95,
        "reasoning": "ត្រូវការស្វែងរកក្នុងឯកសារមេរៀន",
        "keywords": ["PyTest", "Mocking"]
    })
    return client

def test_route_valid_query_success(mock_llm: MagicMock) -> None:
    # Arrange & Act
    result = route_user_query("  How to use pytest?  ", mock_llm)

    # Assert
    assert result.intent == "search_docs"
    assert result.confidence == 0.95
    assert result.keywords == ["pytest", "mocking"]  # ផ្ទៀងផ្ទាត់ validator សម្អាតអក្សរតូច
    mock_llm.generate_json.assert_called_once()      # ផ្ទៀងផ្ទាត់ថា LLM ត្រូវបានហៅតែ ១ ដងគត់

@pytest.mark.parametrize("bad_query", ["", "   ", "\n\t"])
def test_route_empty_query_raises_value_error(bad_query: str, mock_llm: MagicMock) -> None:
    with pytest.raises(ValueError, match="មិនអាចទទេ"):
        route_user_query(bad_query, mock_llm)
    mock_llm.generate_json.assert_not_called()       # ធានាថាមិនខ្ជះខ្ជាយការហៅ LLM API ពេលសំណួរទទេ!

def test_route_invalid_llm_output_raises_validation_error() -> None:
    broken_llm = MagicMock()
    broken_llm.generate_json.return_value = '{"intent": "unknown_tool", "confidence": 2.5, "reasoning": "bad"}'

    with pytest.raises(ValidationError):
        route_user_query("What is the weather?", broken_llm)
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Type Hinting** (`|`, `Literal`, `TypedDict`, `Protocol`) ជួយឱ្យកូដស្អាត និងអាចត្រួតពិនិត្យកំហុសមុនពេលរត់តាមរយៈ **`mypy`** ប៉ុន្តែ Python មិនបង្ខំប្រភេទទិន្នន័យនៅពេល Runtime ទេ។
* **Pydantic v2** ជាស្តង់ដារឧស្សាហកម្មសម្រាប់ **Runtime Data Validation**, ការបង្កើត **JSON Schema** សម្រាប់ **Structured LLM Outputs / Tool Calling** និងការការពារ API Keys តាមរយៈ **`SecretStr`**។
* **Structured JSON Logging (`logging`)** ជំនួស `print()` ដើម្បីផ្តល់ Timestamp, Severity Levels និង Context Metrics (Latency, Tokens) ដោយមិនបញ្ចេញទិន្នន័យសម្ងាត់។
* **`pytest`** រួមជាមួយ **`@pytest.fixture`**, **`@pytest.mark.parametrize`** និង **Mocking (`MagicMock` / `AsyncMock`)** ធានាថាប្រព័ន្ធ AI Agent ត្រូវបានធ្វើតេស្តយ៉ាងហ្មត់ចត់ លឿន មានភាពប្រាកដប្រជា ($100\%$ Deterministic) និងមិនចំណាយថ្លៃ API ពេលតេស្ត។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការសរសេរ Type Hints (`def compute_loss(y_true: float, y_pred: float) -> float:`) តែមួយមុខ **មិនអាចការពារ** កម្មវិធី Python ពីការទទួលយកតម្លៃខុសប្រភេទ (ឧ. `str`) នៅពេល Runtime បានទេ? តើត្រូវប្រើឧបករណ៍ណាដើម្បីពិនិត្យមុន Runtime (Static) និងឧបករណ៍ណាដើម្បីពិនិត្យនៅពេល Runtime?
2. ពន្យល់ពីអត្ថប្រយោជន៍នៃ **Pydantic v2** ក្នុងការដោះស្រាយបញ្ហា **Non-Deterministic Outputs** នៃម៉ូដែល LLMs នៅពេលកសាងប្រព័ន្ធ AI Agent Tool Calling។
3. ហេតុអ្វីបានជាវិស្វករ AI ត្រូវប្រើ **Mocking (`MagicMock` / `AsyncMock`)** ជំនួសឱ្យការហៅ LLM API ពិតប្រាកដនៅក្នុង **Unit Tests**? ចូររៀបរាប់ហេតុផលយ៉ាងតិច $3$ ចំណុច។
4. តើកម្រិត Log Level ណាមួយ (`DEBUG`, `INFO`, `WARNING`, `ERROR`, `CRITICAL`) ដែលសមស្របបំផុតសម្រាប់ព្រឹត្តិការណ៍នីមួយៗខាងក្រោម?
   * ក) ការហៅ LLM API បរាជ័យលើកទី $1$ ដោយសារ HTTP 429 ហើយប្រព័ន្ធកំពុងព្យាយាម Retry លើកទី $2$។
   * ខ) ចម្លើយ JSON ពី LLM មិនត្រឹមត្រូវតាម Pydantic Schema ធ្វើឱ្យសំណើរបស់អ្នកប្រើប្រាស់នោះបរាជ័យ។
   * គ) បង្ហាញវ៉ិចទ័រ Embedding ទាំង $768$ តួលេខដើម្បីពិនិត្យកំហុសពេលអភិវឌ្ឍន៍។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Pydantic Type Coercion ដោយមិនដឹងខ្លួន និង Mutable Default ក្នុង Pydantic vs Dataclass)៖** វិស្វករម្នាក់បង្កើតម៉ូដែល Pydantic `EvaluationScore(score: int)` ដើម្បីទទួលតែចំនួនគត់ $1$ ដល់ $5$ ប៉ុន្តែនៅពេលបញ្ចូលតម្លៃជាអក្សរ `"5"` កម្មវិធីមិនបោះ Error ទេ ផ្ទុយទៅវិញវាបម្លែង `"5"` ទៅជា `5` ដោយស្វ័យប្រវត្តិ៖

```python
from pydantic import BaseModel

class EvaluationScore(BaseModel):
    score: int

item = EvaluationScore(score="5")  # មិនបោះ ValidationError ទេ!
print(item.score, type(item.score))  # Output: 5 <class 'int'>
```

* **សំណួរ៖** ហេតុអ្វីបានជា Pydantic v2 ទទួលយក `"5"` ដោយមិនបោះ `ValidationError`? ប្រសិនបើប្រព័ន្ធទាមទារភាពតឹងរ៉ឹងមិនឱ្យបម្លែងប្រភេទស្វ័យប្រវត្តិ (Strict Mode) តើត្រូវកែសម្រួលថ្នាក់ `EvaluationScore` យ៉ាងដូចម្តេច?

**ករណីទី ២ (កំហុសបញ្ជូនព័ត៌មានសម្ងាត់ចូល Log និង Duplicate Log Handlers)៖** និស្សិតម្នាក់សរសេរអនុគមន៍បង្កើត Logger ហើយហៅវា $3$ ដង ធ្វើឱ្យសារ Log នីមួយៗបោះពុម្ពស្ទួនគ្នា $3$ ដង ព្រមទាំងបង្ហាញ API Key ជាអក្សរចំហក្នុង Log៖

```python
import logging

def get_logger():
    log = logging.getLogger("my_ai")
    log.setLevel(logging.INFO)
    log.addHandler(logging.StreamHandler())  # កំហុសទី ១
    return log

api_key = "sk-live-999999"
for _ in range(3):
    logger = get_logger()
logger.info(f"Connected using key={api_key}")  # កំហុសទី ២
```

* **សំណួរ៖**
  1. ហេតុអ្វីបានជាសារ Log ត្រូវបានបោះពុម្ពស្ទួនគ្នា $3$ ដង? តើត្រូវការពារយ៉ាងដូចម្តេច?
  2. តើត្រូវដោះស្រាយបញ្ហាសុវត្ថិភាពនៃការ Log `api_key` យ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការកសាង Pydantic Model សម្រាប់ RAG Search Result និង Cross-Field Validator)៖**
   * បង្កើតថ្នាក់ Pydantic v2 ឈ្មោះ `RAGRetrievalRequest` ដែលមានវាល៖
     * `query: str` (ប្រវែងយ៉ាងតិច $3$ តួអក្សរ និងត្រូវសម្អាតដកឃ្លាមុខក្រោយ)
     * `top_k: int` (តម្លៃចន្លោះ $1$ ដល់ $20$ លំនាំដើម $5$)
     * `min_score: float` (តម្លៃចន្លោះ $0.0$ ដល់ $1.0$ លំនាំដើម $0.5$)
     * `max_score: float` (តម្លៃចន្លោះ $0.0$ ដល់ $1.0$ លំនាំដើម $1.0$)
   * បន្ថែម **`@model_validator(mode="after")`** ដើម្បីផ្ទៀងផ្ទាត់លក្ខខណ្ឌឆ្លងវាលថា `min_score <= max_score` (បើខុសត្រូវបោះ `ValueError`)។
   * សាកល្បងជាមួយករណីត្រឹមត្រូវ និងករណីខុស ($2$ ករណី)។
2. **លំហាត់ទី ២ (ការសរសេរ `pytest` Unit Tests សម្រាប់ `RAGRetrievalRequest` និង Mocked Async Retriever)៖**
   * សរសេរអនុគមន៍តេស្តដោយប្រើ `@pytest.mark.parametrize` ដើម្បីតេស្ត `RAGRetrievalRequest` លើករណីព្រំដែន (Edge Cases ដូចជា `top_k=0`, `top_k=25`, `min_score=0.9, max_score=0.5`, `query="hi"`)។
   * សរសេរអនុគមន៍ `retrieve_context(req: RAGRetrievalRequest, db_client) -> list[str]` ដែលហៅ `db_client.search(req.query, req.top_k)` រួចចម្រាញ់យកតែឯកសារដែលមានពិន្ទុក្នុងចន្លោះ `[req.min_score, req.max_score]`។
   * សរសេរ Unit Test ជាមួយ `MagicMock` ដើម្បីផ្ទៀងផ្ទាត់ថាអនុគមន៍ចម្រាញ់ពិន្ទុដំណើរការត្រឹមត្រូវដោយមិនបាច់មាន Vector Database ពិតប្រាកដ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. Python Interpreter ចាត់ទុក Type Hints ត្រឹមតែជា Metadata (`__annotations__`) ដើម្បីកុំឱ្យប៉ះពាល់ល្បឿនដំណើរការ (Zero Runtime Overhead)។ ដើម្បីពិនិត្យមុនពេលរត់ (Static Type Checking) ត្រូវប្រើ **`mypy`** ឬ **`pyright`**; ចំណែកដើម្បីពិនិត្យ និងផ្ទៀងផ្ទាត់ទិន្នន័យនៅពេល Runtime ត្រូវប្រើ **Pydantic**។
2. Pydantic ផ្តល់យន្តការ $2$ ជាន់៖ (១) ជាន់មុនហៅ LLM វាបង្កើត **JSON Schema** (`.model_json_schema()`) ដើម្បីណែនាំ/បង្ខំទម្រង់ចម្លើយរបស់ LLM និង (២) ជាន់ក្រោយទទួលចម្លើយ វាប្រើ `.model_validate_json()` ដើម្បីផ្ទៀងផ្ទាត់ប្រភេទទិន្នន័យ ព្រំដែនតម្លៃ និងចាប់យក `ValidationError` ភ្លាមៗ (ដែលអាចឱ្យ Agent ស្នើសុំឱ្យ LLM កែចម្លើយឡើងវិញ ឬប្រើ Fallback)។
3. ហេតុផលសំខាន់ៗនៃការប្រើ Mocking ក្នុង Unit Tests៖
   * **ល្បឿន (Speed)៖** Unit Tests រត់ចប់ក្នុងប៉ុន្មានមិល្លីវិនាទី ជំនួសឱ្យការរង់ចាំ Network រាប់វិនាទី។
   * **ភាពប្រាកដប្រជា (Determinism)៖** លទ្ធផលថេរ $100\%$ រាល់ពេលរត់តេស្ត (គ្មាន Flaky Tests ពីភាពចៃដន្យនៃ LLM)។
   * **សន្សំចំណាយ និងភាពឯករាជ្យ (Zero Cost & Offline)៖** មិនអស់លុយថ្លៃ Tokens និងអាចរត់ក្នុង CI/CD Pipeline ដោយគ្មាន API Keys ឬអ៊ីនធឺណិត។
4. កម្រិត Log Levels សមស្រប៖
   * **ក)** `WARNING` (កំហុសបណ្តោះអាសន្ន តែប្រព័ន្ធកំពុងព្យាយាមដោះស្រាយដោយ Retry)។
   * **ខ)** `ERROR` (ភារកិច្ច/សំណើរបស់អ្នកប្រើប្រាស់បរាជ័យ)។
   * **គ)** `DEBUG` (ព័ត៌មានលម្អិតជ្រៅសម្រាប់តែអ្នកអភិវឌ្ឍន៍ពេលជួសជុលកំហុស)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Pydantic Coercion & Strict Mode)៖** តាមលំនាំដើម Pydantic ប្រើ **Lax Mode** (ព្យាយាមបម្លែងប្រភេទទិន្នន័យដែលអាចបម្លែងបាន ដូចជា `"5"` $\to$ `5`) ដើម្បីងាយស្រួលទទួលទិន្នន័យពី Query Params ឬ JSON។ ដើម្បីបិទការបម្លែងស្វ័យប្រវត្តិ ត្រូវប្រើ `ConfigDict(strict=True)` ឬ `StrictInt`៖
   ```python
   from pydantic import BaseModel, ConfigDict

   class EvaluationScore(BaseModel):
       model_config = ConfigDict(strict=True)
       score: int
   ```
2. **ករណីទី ២ (Duplicate Handlers & Secret Leak)៖**
   * `logging.getLogger("my_ai")` ត្រឡប់ **Logger Object តែមួយដដែល** (Singleton) រាល់ពេលហៅ។ ការហៅ `log.addHandler(...)` ចំនួន $3$ ដង បន្ថែម StreamHandler ដល់ $3$ លើ Logger តែមួយ ធ្វើឱ្យសារបោះពុម្ពស្ទួន $3$ ដង។ ត្រូវពិនិត្យ `if not log.handlers:` មុននឹងបន្ថែម Handler។
   * **ហាម Log API Key ជាអក្សរចំហ!** ត្រូវប្រើ `pydantic.SecretStr` ឬលុប/បិទបាំងតួអក្សរសម្ងាត់ (Redaction ឧ. `sk-live-****`) មុននឹងបញ្ចូលក្នុង Log។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import pytest
from unittest.mock import MagicMock
from pydantic import BaseModel, Field, ValidationError, field_validator, model_validator

# --- ដំណោះស្រាយលំហាត់ទី ១៖ RAGRetrievalRequest ជាមួយ Cross-Field Validator ---
class RAGRetrievalRequest(BaseModel):
    query: str = Field(..., min_length=3)
    top_k: int = Field(default=5, ge=1, le=20)
    min_score: float = Field(default=0.5, ge=0.0, le=1.0)
    max_score: float = Field(default=1.0, ge=0.0, le=1.0)

    @field_validator("query", mode="before")
    @classmethod
    def strip_query(cls, v: object) -> object:
        return v.strip() if isinstance(v, str) else v

    @model_validator(mode="after")
    def check_score_range(self) -> "RAGRetrievalRequest":
        if self.min_score > self.max_score:
            raise ValueError(f"min_score ({self.min_score}) មិនអាចធំជាង max_score ({self.max_score}) បានទេ!")
        return self

def retrieve_context(req: RAGRetrievalRequest, db_client) -> list[str]:
    """ហៅ Vector DB និងចម្រាញ់ឯកសារតាមចន្លោះពិន្ទុ [min_score, max_score]។"""
    raw_hits: list[tuple[float, str]] = db_client.search(req.query, req.top_k)
    return [doc for score, doc in raw_hits if req.min_score <= score <= req.max_score]

# --- ដំណោះស្រាយលំហាត់ទី ២៖ pytest Unit Tests & Mocking ---
@pytest.mark.parametrize(
    "kwargs",
    [
        {"query": "hi"},                                    # ខ្លីជាង 3 តួអក្សរ
        {"query": "   ab   "},                              # ក្រោយ strip នៅសល់តែ 2 តួអក្សរ
        {"query": "valid query", "top_k": 0},               # top_k < 1
        {"query": "valid query", "top_k": 25},              # top_k > 20
        {"query": "valid query", "min_score": 0.9, "max_score": 0.5},  # min > max
    ],
)
def test_rag_request_validation_errors(kwargs: dict) -> None:
    with pytest.raises(ValidationError):
        RAGRetrievalRequest(**kwargs)

def test_retrieve_context_filters_scores_with_mock() -> None:
    # Arrange
    req = RAGRetrievalRequest(query="  PyTorch Autograd  ", top_k=3, min_score=0.7, max_score=0.95)
    mock_db = MagicMock()
    mock_db.search.return_value = [
        (0.98, "Too High / Duplicate"),
        (0.89, "Relevant Doc A"),
        (0.75, "Relevant Doc B"),
        (0.40, "Irrelevant Doc C"),
    ]

    # Act
    docs = retrieve_context(req, mock_db)

    # Assert
    assert req.query == "PyTorch Autograd"
    assert docs == ["Relevant Doc A", "Relevant Doc B"]
    mock_db.search.assert_called_once_with("PyTorch Autograd", 3)

if __name__ == "__main__":
    # សាកល្បងរត់ដោយផ្ទាល់ដោយមិនបាច់ប្រើ CLI pytest
    test_retrieve_context_filters_with_mock()
    print("Manual assertion check PASSED! (រត់ `pytest -v` ដើម្បីដំណើរការតេស្តពេញលេញ)")
```