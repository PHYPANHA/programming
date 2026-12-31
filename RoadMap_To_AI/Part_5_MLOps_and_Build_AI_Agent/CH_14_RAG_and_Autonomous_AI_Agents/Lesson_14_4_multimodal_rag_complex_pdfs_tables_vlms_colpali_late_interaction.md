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

## ជំពូកទី ១៤៖ ស្ថាបត្យកម្ម RAG កម្រិតខ្ពស់៖ Query Transformation, Agentic RAG, GraphRAG និង Multimodal RAG (៣៥ ម៉ោង)

### មេរៀនទី ១៤.៤៖ Multimodal RAG៖ ការដំណើរការ PDFs ស្មុគស្មាញ តារាង រូបភាព, Vision-Language Models និង ColPali / Late Interaction

*(Multimodal RAG: Complex PDF & Table Parsing, Multi-Vector Visual Summarization, CLIP/SigLIP Shared Embeddings, and ColPali / Late Interaction MaxSim)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning & AI Agent
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x**, **Pydantic v2**, **NumPy**, **Scikit-Learn** *(និងគោលការណ៍ Docling / Unstructured / ColPali / VLMs)*

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **វិភាគមូលហេតុដែល Text-Only RAG បរាជ័យលើឯកសារសហគ្រាសពិតប្រាកដ** ដូចជារបាយការណ៍ PDF មាន $2$ ជួរឈរ (Multi-Column Layouts), តារាងហិរញ្ញវត្ថុស្មុគស្មាញ (Merged-Cell Tables), ក្រាហ្វទិន្នន័យ (Charts/Plots) និងឯកសារស្កេន (Scanned PDFs)។
2. **រចនា និងប្រៀបធៀបស្ថាបត្យកម្ម Multimodal RAG ស្នូលទាំង ៣** គឺ **(១) Layout-Aware Parsing + VLM Multi-Vector Summarization**, **(២) Shared Multimodal Embedding Space (CLIP / SigLIP)** និង **(៣) Vision-First Document Retrieval (ColPali / Late Interaction)**។
3. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Late Interaction (`MaxSim`)** ($S_{\text{MaxSim}}(Q, D) = \sum_{i} \max_{j} \cos(\mathbf{q}_i, \mathbf{d}_j)$) និងការប្រើប្រាស់ **Binary Quantization ($1$-bit)** ដើម្បីកាត់បន្ថយទំហំអង្គចងចាំ RAM/Disk នៃ Multi-Vector Index ដល់ $32\times$។
4. **សរសេរកូដ Python និង PyTorch អនុវត្តជាក់ស្តែង** ដើម្បីកសាង Multi-Vector Parent–Child Multimodal Store, គណនា Vectorized `MaxSim` ធៀបនឹង Single-Vector Mean Pooling, អនុវត្ត Binary Quantization និងបង្កើត Grounded Multimodal Prompt ជាមួយ Page-Level Citations។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១៤.១–១៤.៣ ទិន្នន័យទាំងអស់ដែលយើងបានបញ្ចូលទៅក្នុង RAG សុទ្ធតែជា **អត្ថបទស្អាត (Clean Plain Text)**។ ប៉ុន្តែនៅក្នុងពិភពអាជីវកម្មពិតប្រាកដ ជាង $70\%$ នៃចំណេះដឹងស្ថាប័ន (របាយការណ៍ហិរញ្ញវត្ថុ, វិក្កយបត្រ, ប្លង់វិស្វកម្ម, Slide បទបង្ហាញ, ឯកសារវេជ្ជសាស្ត្រ) គឺជា **ឯកសារពហុទម្រង់ (Multimodal Documents)** ក្នុងទម្រង់ **PDF** ដែលផ្ទុកទាំងអត្ថបទ តារាង ក្រាហ្វ និងរូបភាពលាយបញ្ចូលគ្នា។

### ២.១ ចំណុចបរាជ័យទាំង ៤ នៃ Text-Only PDF RAG (`pypdf` ធម្មតា)

នៅពេលវិស្វករប្រើឧបករណ៍ទាញអត្ថបទសាមញ្ញ (ដូចជា `pypdf` ឬ `pdftotext`) លើឯកសារ PDF ស្មុគស្មាញ បញ្ហាធ្ងន់ធ្ងរ $4$ កើតឡើងភ្លាមៗ៖

1. **Multi-Column Reading Order Scrambling៖** ទំព័រ PDF មាន $2$ ជួរឈរ (ឆ្វេង-ស្តាំ ដូចអត្ថបទស្រាវជ្រាវ) ត្រូវបានអានផ្ដេកឆ្លងជួរឈរ ធ្វើឱ្យប្រយោគជួរឈរឆ្វេងលាយច្របល់នឹងប្រយោគជួរឈរស្តាំបាត់ន័យទាំងស្រុង!
2. **Table Structure Destruction (ការបំផ្លាញរចនាសម្ព័ន្ធតារាង)៖** តារាងហិរញ្ញវត្ថុដែលមានក្បាលជួរឈរ (`2024 | 2025 | 2026`) និងជួរដេក (`Revenue`, `Net Profit`) ត្រូវបានកិនរាបជាខ្សែតួលេខដាច់ពីក្បាលតារាង (`"Revenue 12.5 18.2 24.0 Net Profit 2.1 3.4 5.0"`) ហើយបើ Chunk កាត់ចំកណ្តាលតារាង នោះ Chunk ខាងក្រោមនឹង **បាត់ក្បាលតារាង (Header Loss)** ធ្វើឱ្យ LLM ទាយលេខខុសឆ្នាំ!
3. **Visual Blindness (មើលមិនឃើញក្រាហ្វ និងដ្យាក្រាម)៖** ក្រាហ្វបង្ហាញនិន្នាការ (Bar/Line Charts), ដ្យាក្រាមស្ថាបត្យកម្មប្រព័ន្ធ និងរូបភាពផលិតផលត្រូវបាន **រំលងចោលទាំងស្រុង** ($0$ Tokens ត្រូវបានទាញយក!)។
4. **Scanned / Non-Unicode PDFs (ជាពិសេសឯកសារស្កេនភាសាខ្មែរ)៖** ឯកសារ PDF ដែលជាច្បាប់ស្កេនរូបភាព ឬប្រើពុម្ពអក្សរ Legacy (Limon/ABC) មិនអាចទាញអត្ថបទបានទេបើគ្មាន **OCR** ឬ **Vision-Language Model (VLM)**!

---

### ២.២ ស្ថាបត្យកម្ម Multimodal RAG ស្នូលទាំង ៣ ជំនាន់

ដើម្បីដោះស្រាយបញ្ហាទាំង $4$ ខាងលើ ឧស្សាហកម្ម AI ប្រើប្រាស់ស្ថាបត្យកម្ម Multimodal RAG ចំនួន $3$ ប្រភេទ៖

#### ជម្រើសទី ១៖ Layout-Aware Parsing + Multi-Vector VLM Summarization (Parent–Child Multimodal)

```
  Complex PDF Page
        │
        ▼  [1. Layout Analysis & OCR: Docling / Unstructured / Marker]
        ├──► Text Blocks      ──► Markdown Chunks
        ├──► Tables           ──► Structured Markdown / HTML Tables (+ Keep Table Header!)
        └──► Charts / Images  ──► Raw Cropped Image (PNG)
                                        │
                                        ▼  [2. Offline VLM Summarizer (Gemini / GPT-4o)]
                                   Detailed Text Caption + Key Data Points
                                        │
        ┌───────────────────────────────┴───────────────────────────────┐
        ▼                                                               ▼
  [Vector DB + BM25 Index]                                      [Raw Asset Store (DocStore)]
  • Index Text, Table Summary & Image Caption                   • Store Original Image PNG & Full HTML Table
  • Link via `asset_id`                                         • Pass RAW Image + Text to Multimodal VLM at Query Time!
```

* **ចំណុចឆ្លាតវៃបំផុត (Decoupling Retrieval from Generation)៖** យើង Index **សេចក្តីសង្ខេបអត្ថបទ (Text Summary)** របស់រូបភាព និងតារាង ដើម្បីឱ្យ Hybrid Search (Dense + BM25) រកឃើញបានយ៉ាងងាយស្រួល។ ប៉ុន្តែនៅពេលរកឃើញ យើងទាញយក **រូបភាពដើម (Raw PNG) និងតារាងពេញលេញ** ពី DocStore បញ្ជូនផ្ទាល់ទៅ **Multimodal VLM** ដើម្បីអានតួលេខ និងព័ត៌មានលម្អិតដោយផ្ទាល់ភ្នែក (មិនពឹងតែលើសេចក្តីសង្ខេបខ្លីឡើយ)!

#### ជម្រើសទី ២៖ Shared Multimodal Embedding Space (CLIP / SigLIP / Multimodal Embeddings)

ប្រើម៉ូដែល Dual-Encoder (ដូចជា **CLIP**, **SigLIP** ឬ **Gemini Multimodal Embeddings**) ដែលត្រូវបានហ្វឹកហាត់ដោយ **Contrastive Loss (InfoNCE)** ដើម្បីបម្លែងទាំង **រូបភាព** និង **អត្ថបទ** ចូលទៅក្នុង **លំហវ៉ិចទ័ររួមតែមួយ ($\mathbb{R}^d$)**៖

$$
\mathcal{L}_{\text{CLIP}} = -\frac{1}{B} \sum_{i=1}^{B} \ln \frac{\exp\!\left(\cos(\mathbf{v}_i, \mathbf{t}_i) / \tau\right)}{\sum_{j=1}^{B} \exp\!\left(\cos(\mathbf{v}_i, \mathbf{t}_j) / \tau\right)}
$$

* **គុណសម្បត្តិ៖** លឿនបំផុត! អាចស្វែងរករូបភាពដោយវាយអត្ថបទ (Text-to-Image) ឬស្វែងរកដោយរូបភាព (Image-to-Image) ដោយមិនបាច់ហៅ VLM សរសេរ Caption មុនទេ។
* **ដែនកំណត់ធ្ងន់ធ្ងរលើឯកសារ PDF៖** CLIP បង្ហាប់រូបភាពទាំងមូល (ឧ. ទំព័រ PDF មាន $800$ ពាក្យ និង $2$ តារាង) ចូលទៅក្នុង **វ៉ិចទ័រតែ $1$ គត់** ($\mathbf{v} \in \mathbb{R}^{512}$)។ ការបង្ហាប់ហួសហេតុនេះធ្វើឱ្យ **បាត់បង់ព័ត៌មានលម្អិតតួលេខ និងអក្សរតូចៗក្នុងតារាង**!

#### ជម្រើសទី ៣៖ Vision-First Document Retrieval — ColPali & Late Interaction (`MaxSim`)

**ColPali** (Faysse et al., 2024 — *PaliGemma + ColBERT Late Interaction*) បង្កើតរបត់ថ្មីទាំងស្រុងសម្រាប់ Enterprise Document RAG ដោយ **លុបចោល Pipeline ស្មុគស្មាញនៃ OCR, Layout Detection និង Table Parsing ចោលទាំងស្រុង!**

```
  [OFFLINE INDEXING — NO OCR NEEDED!]
    PDF Page k ──► Render as Image (e.g., 448x448)
                      │
                      ▼  Vision-Language Encoder (ViT Patches -> Linear Proj to d = 128)
                 Multi-Vector Page Representation D_k = {d_1, d_2, ..., d_M}  (M ≈ 1024 Patch Vectors!)

  [ONLINE QUERY — LATE INTERACTION MaxSim]
    User Query Q ──► Text Token Embeddings Q = {q_1, q_2, ..., q_L}  (L Query Token Vectors, d = 128)
                      │
                      ▼  Compute Pairwise Cosine Matrix (L x M) -> Max over Patches -> Sum over Query Tokens!
                 Retrieve Top-k Full Page Images ──► Send Page Images Directly to VLM (Gemini / GPT-4o)!
```

---

### ២.៣ គណិតវិទ្យានៃ Late Interaction (`MaxSim`) និង Binary Quantization ($32\times$ Savings)

#### ១. រូបមន្ត Late Interaction (`MaxSim` Score — Khattab & Zaharia, ColBERT; ColPali)

ជំនួសឱ្យការបង្ហាប់ឯកសារទាំងមូលជាវ៉ិចទ័រតែ $1$ (Single-Vector Mean Pooling) ដែលធ្វើឱ្យតារាងតូចមួយនៅជ្រុងទំព័រត្រូវលិចបាត់ក្នុងមធ្យមភាគនៃអត្ថបទជុំវិញ, **Late Interaction** រក្សាទុកវ៉ិចទ័រច្រើនសម្រាប់ទំព័រនីមួយៗ ($\mathbf{D} \in \mathbb{R}^{M \times d}$) និងវ៉ិចទ័រច្រើនសម្រាប់សំណួរ ($\mathbf{Q} \in \mathbb{R}^{L \times d}$, ទាំងអស់ $L_2$-Normalized)។

ពិន្ទុភាពពាក់ព័ន្ធរវាងសំណួរ $Q$ និងទំព័រឯកសារ $D$ កំណត់ដោយផលបូកនៃ **ភាពស្រដៀងគ្នាអតិបរមា (`MaxSim`)** នៃ Query Token នីមួយៗធៀបនឹង Patch ល្អបំផុតលើទំព័រនោះ៖

$$
S_{\text{MaxSim}}(Q, D) = \sum_{i=1}^{L} \max_{j=1}^{M} \left( \hat{\mathbf{q}}_i \cdot \hat{\mathbf{d}}_j \right)
$$

* **ហេតុអ្វី `MaxSim` ខ្លាំងលើទំព័រ PDF ស្មុគស្មាញ?**
  ឧបមាថាទំព័រ PDF មាន $1,024$ Patches ហើយមានតែ $12$ Patches ប៉ុណ្ណោះដែលបង្ហាញតារាងអំពី `"Q3 Operating Margin"` ចំណែក $1,012$ Patches ទៀតនិយាយអំពីប្រធានបទផ្សេង។
  * ក្នុង **Single-Vector Mean Pooling**៖ តារាងតូចនោះត្រូវបានពនឺដោយ $1,012$ Patches ផ្សេងទៀត ធ្វើឱ្យ Cosine Similarity ធ្លាក់ទាប!
  * ក្នុង **`MaxSim`**៖ ប្រមាណវិធី $\max_{j=1}^{M}$ ចាប់យកផ្ទាល់នូវ $12$ Patches នៃតារាងនោះ (ដូចជា Fine-Grained Visual Attention លើទំព័រ!) ដោយមិនរងការរំខានពី Patches ផ្សេងទៀតឡើយ!

#### ២. បញ្ហាអង្គចងចាំនៃ Multi-Vector Index និងដំណោះស្រាយ Binary Quantization ($1$-bit)

* **បញ្ហា RAM / Disk Storage:** បើទំព័រ $1$ មាន $M = 1,024$ Patches និងវិមាត្រ $d = 128$ ជា `float32` ($4\text{ bytes}$):
  $$\text{Memory per Page (FP32)} = 1,024 \times 128 \times 4\text{ bytes} = 524,288\text{ bytes} = \mathbf{512\text{ KB / page}}$$
  សម្រាប់ឯកសារ $1,000,000$ ទំព័រ ត្រូវការ RAM ដល់ទៅ $\mathbf{512\text{ GB}}$!
* **ដំណោះស្រាយ — Binary Quantization ($1$-bit per Dimension) + Rescoring:**
  បម្លែងធាតុនីមួយៗ $x \in \mathbb{R}$ ទៅជា $1\text{ bit}$ ($\text{sign}(x) \in \{0, 1\}$, ពោលគឺ $128\text{ dims} = 16\text{ bytes}$ ជំនួសឱ្យ $512\text{ bytes}$!):
  * ទំហំអង្គចងចាំថយចុះ **$32\times$** (ពី $512\text{ KB/page}$ មកត្រឹម **$16\text{ KB/page}$** — $1,000,000$ ទំព័រប្រើ RAM ត្រឹម $16\text{ GB}$!)។
  * ការគណនាភាពជិតគ្នាប្រើ CPU/SIMD **XOR + POPCNT (Hamming Distance)** ដែលលឿនជាង Floating-Point Dot Product រាប់សិបដង (រក្សា Recall ជាង $95\%$ ហើយអាចធ្វើ Rescoring លើ Top-$50$ ដោយប្រើ FP16/BF16 Vectors ពី Disk ដើម្បីបាន Recall ជិត $100\%$!)។

---

### ២.៤ តារាងប្រៀបធៀបស្ថាបត្យកម្ម Multimodal RAG ទាំង ៤

| លក្ខណៈវិនិច្ឆ័យ | Text-Only OCR RAG | Layout Parse + VLM Caption RAG | CLIP / SigLIP Single-Vector | ColPali (Vision-First MaxSim) |
| :--- | :--- | :--- | :--- | :--- |
| **ការដំណើរការតារាង និងក្រាហ្វ** | **បរាជ័យ** | **ល្អខ្លាំង** (រក្សា Markdown + Raw PNG) | ខ្សោយ (បង្ហាប់សល់ $1$ វ៉ិចទ័រ) | **ល្អបំផុត (មើលទំព័រទាំងមូល!)** |
| **ភាពស្មុគស្មាញ Ingestion Pipeline** | ទាប | **ខ្ពស់** (OCR + Layout + VLM) | ទាប | **ទាបបំផុត (Render PDF $\to$ Image)** |
| **ឯកសារស្កេន / ភាសាខ្មែរចម្រុះ** | ខ្សោយខ្លាំង | ល្អ (អាស្រ័យ OCR/VLM) | ខ្សោយលើអក្សរ | **ល្អបំផុត (End-to-End Vision)** |
| **Index Storage / ទំព័រ** | តូចបំផុត ($\sim 4\text{ KB}$) | តូច ($\sim 8\text{ KB}$) | តូច ($\sim 2\text{ KB}$) | ធំ ($\sim 16\text{ KB}$ ជា Binary / $512\text{ KB}$ FP32) |
| **តម្រូវការ Generator Model** | Text LLM ធម្មតា | **Multimodal VLM** | **Multimodal VLM** | **Multimodal VLM** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Pattern 1: Multi-Vector Multimodal Parent–Child Store (Tables + Charts + Text -> Raw Assets)

```python
from typing import Literal
import numpy as np
from pydantic import BaseModel, Field
from sklearn.feature_extraction.text import TfidfVectorizer

# ១. Schema សម្រាប់ Multimodal Raw Assets (រក្សាទុកក្នុង DocStore) និង Indexable Summaries
class RawMultimodalAsset(BaseModel):
    asset_id: str
    doc_name: str
    page_num: int = Field(..., ge=1)
    modality: Literal["text", "table", "chart_image"]
    raw_content: str            # Markdown Table ពេញលេញ ឬ Image URI/Base64 សម្រាប់បញ្ជូនឱ្យ VLM
    indexed_summary: str        # Text Summary / VLM Caption សម្រាប់ដាក់ក្នុង Hybrid Search Index!

class MultiVectorMultimodalRAG:
    """Decoupled Pattern: ស្វែងរកលើ Text Summaries/Captions -> ទាញ Raw Table/Image ដើមបញ្ជូនឱ្យ VLM!"""

    def __init__(self, assets: list[RawMultimodalAsset]) -> None:
        self.assets = assets
        self.docstore: dict[str, RawMultimodalAsset] = {a.asset_id: a for a in assets}
        self.vec = TfidfVectorizer(lowercase=True, token_pattern=r"(?u)\b[\w-]+\b")
        # Index តែ indexed_summary ប៉ុណ្ណោះ (មិនមែន raw_content Base64 ទេ!)
        self.mat = self.vec.fit_transform([a.indexed_summary for a in assets]).toarray()

    def retrieve_raw_assets(self, query: str, top_k: int = 2) -> list[tuple[float, RawMultimodalAsset]]:
        q_v = self.vec.transform([query]).toarray()[0]
        scores = self.mat @ q_v
        top_idx = np.argsort(scores)[::-1][:top_k]
        return [(float(scores[i]), self.assets[i]) for i in top_idx]

    @staticmethod
    def build_vlm_multimodal_payload(query: str, retrieved: list[tuple[float, RawMultimodalAsset]]) -> list[dict[str, str]]:
        """រៀបចំ Multimodal Prompt Payload (Text + Image URI + Page Citations) សម្រាប់បញ្ជូនទៅ VLM API។"""
        parts: list[dict[str, str]] = [
            {
                "type": "text",
                "content": (
                    "ឆ្លើយសំណួរផ្អែកតែលើភស្តុតាងតារាង និងរូបភាពខាងក្រោម ហើយដាក់ Citation ទម្រង់ [doc_name:p.X] ជានិច្ច!\n"
                    f"<user_query>{query}</user_query>"
                ),
            }
        ]
        for _, asset in retrieved:
            cite = f"[{asset.doc_name}:p.{asset.page_num}]"
            if asset.modality == "chart_image":
                parts.append({"type": "image_uri", "content": asset.raw_content, "citation": cite})
            else:
                parts.append({"type": "text", "content": f"{cite}\n{asset.raw_content}"})
        return parts

# សាកល្បងជាមួយរបាយការណ៍ PDF ស្មុគស្មាញដែលមាន Text, Markdown Table និង Chart Image
multimodal_assets = [
    RawMultimodalAsset(
        asset_id="a1", doc_name="annual_report_2026.pdf", page_num=4, modality="table",
        indexed_summary="Financial revenue breakdown table by quarter Q1 Q2 Q3 Q4 2025 vs 2026 operating margin USD millions",
        raw_content="| Quarter | 2025 Rev ($M) | 2026 Rev ($M) | Margin |\n|---|---|---|---|\n| Q1 | 12.0 | 18.5 | 24% |\n| Q2 | 14.2 | 22.1 | 27% |",
    ),
    RawMultimodalAsset(
        asset_id="a2", doc_name="annual_report_2026.pdf", page_num=7, modality="chart_image",
        indexed_summary="Bar chart showing GPU inference latency reduction milliseconds comparing FP32 vs BF16 vs INT8 quantization",
        raw_content="s3://enterprise-assets/annual_report_2026_p7_latency_chart.png",
    ),
    RawMultimodalAsset(
        asset_id="a3", doc_name="annual_report_2026.pdf", page_num=2, modality="text",
        indexed_summary="Executive letter overview of company mission and 2026 AI strategy in Southeast Asia",
        raw_content="In 2026, we expanded our AI agent infrastructure across Phnom Penh and Singapore.",
    ),
]

mm_rag = MultiVectorMultimodalRAG(multimodal_assets)
q_chart = "How much did BF16 and INT8 reduce GPU inference latency?"
hits = mm_rag.retrieve_raw_assets(q_chart, top_k=1)
vlm_payload = mm_rag.build_vlm_multimodal_payload(q_chart, hits)

print("=== ១. Multi-Vector Parent–Child Multimodal RAG (Summary Search -> Raw VLM Asset) ===")
print(f"Query     : '{q_chart}'")
print(f"Top Hit   : {hits[0][1].asset_id} ({hits[0][1].modality}) | Source: [{hits[0][1].doc_name}:p.{hits[0][1].page_num}]")
print(f"VLM Input : {vlm_payload[1]}")
```

---

### ៣.២ Pattern 3: From-Scratch ColPali Late Interaction (`MaxSim`) ធៀបនឹង Single-Vector Mean Pooling & Binary Quantization ($32\times$ Savings)

ពិសោធន៍ខាងក្រោមបង្ហាញផ្ទាល់ភ្នែកពីមូលហេតុដែល **Late Interaction (`MaxSim`)** ឈ្នះដាច់ **Single-Vector Mean Pooling** នៅលើទំព័រ PDF ធំដែលមាន $64$ Patches ហើយមានតែ **$3$ Patches** ប៉ុណ្ណោះដែលផ្ទុកតារាងចម្លើយគោលដៅ!

```python
import torch
import torch.nn.functional as F

torch.manual_seed(42)
d_emb = 128
n_patches = 64  # ក្លែងធ្វើ 8x8 Vision Patches លើទំព័រ PDF ១ ទំព័រ (ក្នុង ColPali ពិត M ≈ 1024)

# ១. បង្កើតសំណួរ Query ប្រវែង L = 4 Tokens (Normalized លើប្រធានបទពិសេស "Q3 Margin Table")
q_tokens = F.normalize(torch.randn(4, d_emb), p=2, dim=-1)

# ២. បង្កើតទំព័រ PDF ចំនួន ២៖
#    - Page_Target: 61 Patches ជានិយាយរឿងផ្សេង (Noise) ប៉ុន្តែ 3 Patches មានតារាង "Q3 Margin" ត្រូវចំ 100%!
#    - Page_Distractor: 64 Patches មានពាក្យទូទៅប្រហាក់ប្រហែលតិចៗគ្រប់កន្លែង តែគ្មានតារាងចម្លើយពិតទេ!
page_target = F.normalize(torch.randn(n_patches, d_emb), p=2, dim=-1)
page_target[:3] = F.normalize(q_tokens[:3] + 0.10 * torch.randn(3, d_emb), p=2, dim=-1)  # 3 Patches ត្រូវចំគោលដៅ!

avg_q_dir = F.normalize(q_tokens.mean(dim=0, keepdim=True), p=2, dim=-1)
page_distractor = F.normalize(0.28 * avg_q_dir + 0.96 * F.normalize(torch.randn(n_patches, d_emb), p=2, dim=-1), p=2, dim=-1)

# ៣. ប្រៀបធៀប Single-Vector Mean Pooling (CLIP-style) vs. Multi-Vector Late Interaction (ColPali MaxSim)
def single_vector_score(Q: torch.Tensor, D: torch.Tensor) -> float:
    q_mean = F.normalize(Q.mean(dim=0), p=2, dim=-1)
    d_mean = F.normalize(D.mean(dim=0), p=2, dim=-1)
    return float(torch.dot(q_mean, d_mean).item())

def maxsim_score(Q: torch.Tensor, D: torch.Tensor) -> float:
    """ColBERT / ColPali Late Interaction: sum_i max_j (q_i . d_j)។"""
    sim_matrix = Q @ D.T              # Shape: (L, M)
    max_per_q_token = sim_matrix.max(dim=-1).values  # (L,)
    return float(max_per_q_token.sum().item())

sv_target = single_vector_score(q_tokens, page_target)
sv_dist = single_vector_score(q_tokens, page_distractor)

ms_target = maxsim_score(q_tokens, page_target)
ms_dist = maxsim_score(q_tokens, page_distractor)

print("\n=== ២. Single-Vector Mean Pooling vs. ColPali Late Interaction (MaxSim) ===")
print(f"Single-Vector (CLIP) -> Target Page: {sv_target:+.4f} vs Distractor: {sv_dist:+.4f} | Winner: {'Target (OK)' if sv_target > sv_dist else 'Distractor (FAILED!)'}")
print(f"Late Inter. (MaxSim) -> Target Page: {ms_target:+.4f} vs Distractor: {ms_dist:+.4f} | Winner: {'Target (WON!)' if ms_target > ms_dist else 'Distractor'}")

# ៤. Binary Quantization (1-bit per Dim -> 32x Storage Compression!) លើ Patch Vectors
def binary_quantize_pack(vecs: torch.Tensor) -> torch.Tensor:
    """បំប្លែង FP32 Tensor (N, d) -> 1-bit Binary Packed uint8 (N, d // 8) (សន្សំ RAM 32x!)។"""
    bits = (vecs >= 0).to(torch.uint8)                  # 0 ឬ 1
    reshaped = bits.view(vecs.size(0), -1, 8)           # ចងជាក្រុម 8 bits = 1 byte
    powers = (1 << torch.arange(7, -1, -1, dtype=torch.uint8))
    return (reshaped * powers).sum(dim=-1).to(torch.uint8)

def binary_maxsim_score(Q_fp32: torch.Tensor, D_fp32: torch.Tensor) -> float:
    """គណនា Binary MaxSim ដោយប្រើ {-1, +1} 1-bit Sign Quantization (សមមូល Hamming Similarity)។"""
    q_bin = torch.where(Q_fp32 >= 0, 1.0, -1.0)
    d_bin = torch.where(D_fp32 >= 0, 1.0, -1.0)
    return float(((q_bin @ d_bin.T) / Q_fp32.size(-1)).max(dim=-1).values.sum().item())

packed_target = binary_quantize_pack(page_target)
fp32_bytes = page_target.numel() * 4
bin_bytes = packed_target.numel() * 1

print("\n=== ៣. Binary Quantization (1-bit) Storage Compression & Retrieval Quality ===")
print(f"Page FP32 Storage   : {fp32_bytes:,} bytes | Packed 1-bit Storage: {bin_bytes:,} bytes (Compressed {fp32_bytes // bin_bytes}x!)")
print(f"Binary MaxSim Score -> Target Page: {binary_maxsim_score(q_tokens, page_target):+.4f} vs Distractor: {binary_maxsim_score(q_tokens, page_distractor):+.4f} (Target Still Wins!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Text-Only PDF RAG** បរាជ័យលើឯកសារសហគ្រាសដោយសារ **Multi-Column Scrambling**, **Table Header Loss**, **Visual Blindness** (មើលមិនឃើញក្រាហ្វ/ដ្យាក្រាម) និង **Scanned PDFs**។
* **Pattern 1 (Layout Parse + Multi-Vector VLM Summarization):** Index Text Summaries/Captions ដើម្បីស្វែងរកសុក្រឹត រួចទាញយក **Raw Image PNG & Full Markdown/HTML Table** បញ្ជូនផ្ទាល់ទៅ **Multimodal VLM** (Parent–Child Decoupling)។
* **Pattern 2 (CLIP / SigLIP Shared Space):** លឿនសម្រាប់រូបភាពធម្មជាតិ ប៉ុន្តែបាត់ព័ត៌មានលម្អិតអក្សរ/តារាងពេលបង្ហាប់ទំព័រ PDF ទាំងមូលជាវ៉ិចទ័រតែ $1$។
* **Pattern 3 (ColPali / Late Interaction `MaxSim`):** Render ទំព័រ PDF ជារូបភាព (គ្មាន OCR Pipeline ស្មុគស្មាញ!) រក្សា $M$ Patch Vectors និងគណនា $S_{\text{MaxSim}}(Q, D) = \sum_i \max_j (\hat{\mathbf{q}}_i \cdot \hat{\mathbf{d}}_j)$ រួមជាមួយ **Binary Quantization ($32\times$ RAM Savings)** ដើម្បីស្វែងរកតារាង និងក្រាហ្វតូចៗលើទំព័រ PDF បានយ៉ាងសុក្រឹត!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីមូលហេតុដែលការប្រើ `pypdf` + Fixed-Size Chunking ធម្មតាលើរបាយការណ៍ហិរញ្ញវត្ថុ PDF ដែលមានតារាងច្រើនទំព័រ បណ្តាលឱ្យ LLM ឆ្លើយតួលេខខុសជួរឈរ ឬខុសឆ្នាំ។
2. នៅក្នុង **Pattern 1 (Multi-Vector Parent–Child Multimodal RAG)** ហេតុអ្វីបានជាយើង Index **VLM Text Summary** នៃក្រាហ្វរូបភាព ប៉ុន្តែនៅពេល Generation យើងបញ្ជូន **រូបភាព PNG ដើម** ទៅឱ្យ VLM ជំនួសឱ្យការបញ្ជូនតែ Text Summary?
3. ឱ្យសំណួរ $Q$ មាន $2$ Tokens ($\hat{\mathbf{q}}_1 = [1, 0]$, $\hat{\mathbf{q}}_2 = [0, 1]$) និងទំព័រ PDF $D$ មាន $3$ Patches ($\hat{\mathbf{d}}_1 = [0.8, 0.6]$, $\hat{\mathbf{d}}_2 = [0.0, 1.0]$, $\hat{\mathbf{d}}_3 = [-0.6, 0.8]$)។ ចូរគណនាដោយដៃនូវពិន្ទុ **Late Interaction `MaxSim`** $S_{\text{MaxSim}}(Q, D)$!
4. ប្រព័ន្ធ ColPali មួយរក្សាទុកឯកសារ $100,000$ ទំព័រ PDF ដោយទំព័រនីមួយៗមាន $M = 1,024$ Patch Vectors វិមាត្រ $d = 128$។ ចូរគណនាទំហំអង្គចងចាំសរុប (គិតជា **GB**, $1\text{ GB} = 1024^3\text{ bytes}$) ប្រសិនបើផ្ទុកជា **(ក) `FP32` ($4\text{ bytes}$)** ធៀបនឹង **(ខ) Binary Quantized `1-bit` ($1/8\text{ byte}$)**!

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (CLIP Single-Vector បរាជ័យលើការស្វែងរកតារាងតូចក្នុងរបាយការណ៍ PDF!):** វិស្វករម្នាក់បង្កើត Multimodal RAG សម្រាប់ឯកសារវិក្កយបត្រ និងរបាយការណ៍ហិរញ្ញវត្ថុ PDF ដោយប្រើ **CLIP (`ViT-B/32`)** បម្លែងទំព័រ PDF នីមួយៗទៅជាវ៉ិចទ័រតែ $1$ ទំហំ $512\text{D}$។ ជាលទ្ធផល ពេលអ្នកប្រើសួរ *"តើប្រាក់ចំណេញសុទ្ធ Q3 របស់ផ្នែក Cloud ប៉ុន្មាន?"*, Recall@5 ទទួលបានត្រឹម $18\%$!

* **សំណួរ៖** ហេតុអ្វីបានជា CLIP Single-Vector បរាជ័យលើទំព័រ PDF ដែលសម្បូរអក្សរ និងតារាង? តើត្រូវប្តូរទៅស្ថាបត្យកម្មណាមួយក្នុងចំណោម $2$ ជម្រើស (Pattern 1 ឬ Pattern 3) ដើម្បីដោះស្រាយបញ្ហានេះ?

**ករណីទី ២ (ColPali Index ផ្ទុះ RAM អស់ $500\text{ GB}$ លើឯកសារ $1,000,000$ ទំព័រ!):** ក្រុមហ៊ុនមួយចង់ដាក់ **ColPali** លើទំព័រ PDF ចំនួន $1,000,000$ ទំព័រ ដោយផ្ទុក Patch Embeddings ជា `float32` ពេញលេញក្នុង RAM ធ្វើឱ្យថ្លៃ Cloud Server ហក់ឡើងខ្ពស់ហួសថវិកា។

* **សំណួរ៖** ចូររចនាស្ថាបត្យកម្ម **Two-Stage Quantized ColPali Retrieval** (ប្រើ Binary Quantization + Disk-Based FP16 Rescoring ឬ Token Pooling) ដើម្បីកាត់បន្ថយតម្រូវការ RAM ចុះ $> 95\%$ ដោយរក្សាភាពសុក្រឹតដូចដើម!

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Vectorized Batched `MaxSim` ដោយ `torch.einsum` សម្រាប់ស្វែងរកលើ $N$ ទំព័រព្រមគ្នា!):**
   * សរសេរអនុគមន៍ `batched_maxsim(Q: torch.Tensor, D_pages: torch.Tensor) -> torch.Tensor` ដែលទទួល `Q` ទំហំ `(L, d)` និង `D_pages` ទំហំ `(N_pages, M_patches, d)` (ទាំងអស់ $L_2$-Normalized) រួចគណនាវ៉ិចទ័រពិន្ទុ MaxSim ទំហំ `(N_pages,)` ក្នុង **$1$ ប្រតិបត្តិការ Vectorized (`torch.einsum("ld,nmd->nlm", Q, D_pages)`)** ដោយគ្មាន `for` loop!
   * ផ្ទៀងផ្ទាត់លើ `N_pages = 50, M_patches = 64, L = 6, d = 128` ថាវាត្រឡប់ពិន្ទុស្មើនឹង `maxsim_score` (ផ្នែក ៣.២) ១០០%!
2. **លំហាត់ទី ២ (Multimodal Hybrid Fusion: ផ្សំ Text BM25/TF-IDF + Visual ColPali `MaxSim` តាម RRF!):**
   * ឧបមាថាប្រព័ន្ធមានទំព័រ PDF ចំនួន $4$ ដែលមានទាំង Text Index (សម្រាប់លេខកូដ `INV-2026-99`) និង Visual Patch Index (សម្រាប់ Chart/Diagram)។
   * សរសេរអនុគមន៍ `multimodal_hybrid_rrf(text_scores, maxsim_scores, k_rrf=60)` ដើម្បីផ្សំលំដាប់ពីប្រព័ន្ធទាំងពីរ និងផ្ទៀងផ្ទាត់ថាទំព័រដែលមានទាំងលេខកូដ និងក្រាហ្វពាក់ព័ន្ធជាប់ចំណាត់ថ្នាក់លេខ $1$!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. `pypdf` ទាញយកអត្ថបទឆៅដោយមិនរក្សារចនាសម្ព័ន្ធក្រឡាចត្រង្គ (Rows/Columns) នៃតារាងឡើយ ធ្វើឱ្យតួលេខត្រូវបានកិនរាបលាយគ្នា ហើយ Fixed-Size Chunking កាត់ផ្តាច់ក្បាលតារាង (Headers) ចេញពីជួរដេកតួលេខខាងក្រោម ធ្វើឱ្យ LLM មិនដឹងថាតួលេខនីមួយៗជារបស់ឆ្នាំណា ឬជួរឈរណា។
2. VLM Text Summary ខ្លីអាចបាត់បង់តួលេខលម្អិតតូចៗ (ឧ. តម្លៃខែមីនា ឬចំណុចកាត់គ្នាលើក្រាហ្វ)។ ការ Index Summary ជួយឱ្យការស្វែងរក (Retrieval) មានភាពសុក្រឹតខ្ពស់ ហើយការបញ្ជូន **Raw PNG Image** ផ្ទាល់ទៅឱ្យ Multimodal VLM ពេល Generation អនុញ្ញាតឱ្យ VLM មើលឃើញ និងអានតួលេខពិតប្រាកដគ្រប់ចំណុចដោយផ្ទាល់!
3. ការគណនា `MaxSim` ដោយដៃ៖
   * សម្រាប់ $\hat{\mathbf{q}}_1 = [1, 0]$: Dot products ជាមួយ $\hat{\mathbf{d}}_1, \hat{\mathbf{d}}_2, \hat{\mathbf{d}}_3$ គឺ $\{0.8, \; 0.0, \; -0.6\} \implies \max = \mathbf{0.8}$។
   * សម្រាប់ $\hat{\mathbf{q}}_2 = [0, 1]$: Dot products ជាមួយ $\hat{\mathbf{d}}_1, \hat{\mathbf{d}}_2, \hat{\mathbf{d}}_3$ គឺ $\{0.6, \; 1.0, \; 0.8\} \implies \max = \mathbf{1.0}$។
   * **ផលបូកសរុប៖** $S_{\text{MaxSim}}(Q, D) = 0.8 + 1.0 = \mathbf{1.80}$។
4. ការគណនាអង្គចងចាំ ($N = 100,000, \; M = 1,024, \; d = 128$)៖
   * **(ក) `FP32` ($4\text{ bytes}$):** $\frac{100,000 \times 1,024 \times 128 \times 4}{1024^3} = \frac{52,428,800,000}{1,073,741,824} \approx \mathbf{48.83\text{ GB}}$។
   * **(ខ) Binary `1-bit` ($1/8\text{ byte}$, តូចជាង $32\times$):** $\frac{48.83}{32} \approx \mathbf{1.53\text{ GB}}$!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (CLIP Failure on Dense PDFs):** CLIP ត្រូវបានហ្វឹកហាត់លើរូបថតធម្មជាតិជាមួយ Caption ខ្លីៗ (មិនមែន OCR លើតារាងលេខទេ) ហើយវាបង្ហាប់ទំព័រទាំងមូលទៅជាវ៉ិចទ័រតែ $1$ ធ្វើឱ្យតួលេខក្នុងតារាងតូចៗបាត់បង់ទាំងស្រុង។ **ដំណោះស្រាយ៖** ប្តូរទៅ **ColPali (Late Interaction Multi-Vector)** ឬ **Layout-Aware Table Parsing (Docling $\to$ Markdown Tables) + Hybrid BM25/Dense RAG**។
2. **ករណីទី ២ (ColPali RAM Explosion):** ប្រើស្ថាបត្យកម្ម **Two-Stage Quantized Retrieval**:
   * **Stage 1 (In-RAM Binary Index):** រក្សាទុកតែ **Binary Quantized ($1$-bit)** Patch Vectors ក្នុង RAM (កាត់ RAM ពី $512\text{ GB}$ មកត្រឹម $\sim 16\text{ GB}$ — ឬបន្ថែម Hierarchical Patch Pooling $2\times$ មកសល់ $\sim 8\text{ GB}$!) ដើម្បីទាញយក Top-$50$ Candidate Pages យ៉ាងលឿន។
   * **Stage 2 (On-Disk FP16/BF16 Rescoring):** អាន Full-Precision Vectors ពី NVMe SSD សម្រាប់តែ Top-$50$ ទំព័រនោះ រួចគណនា Exact `MaxSim` ដើម្បីជ្រើស Top-$5$ ចុងក្រោយ!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch
import torch.nn.functional as F

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Vectorized Batched MaxSim ដោយ torch.einsum ---
def batched_maxsim(Q: torch.Tensor, D_pages: torch.Tensor) -> torch.Tensor:
    """
    Q       : (L, d) Normalized Query Token Embeddings
    D_pages : (N_pages, M_patches, d) Normalized Document Page Patch Embeddings
    Returns : (N_pages,) Exact ColPali MaxSim Scores ដោយគ្មាន for-loop!
    """
    # Pairwise cosine matrix: (N_pages, L, M_patches)
    sim_cube = torch.einsum("ld,nmd->nlm", Q, D_pages)
    # Max over patches (dim=-1), then Sum over query tokens (dim=-1) -> (N_pages,)
    return sim_cube.max(dim=-1).values.sum(dim=-1)

torch.manual_seed(42)
Q_lab = F.normalize(torch.randn(6, 128), p=2, dim=-1)
D_lab = F.normalize(torch.randn(50, 64, 128), p=2, dim=-1)

vec_scores = batched_maxsim(Q_lab, D_lab)
loop_scores = torch.tensor([maxsim_score(Q_lab, D_lab[i]) for i in range(50)])

print("=== Lab 1: Vectorized Batched MaxSim (torch.einsum) Verification ===")
print(f"Output Shape      : {tuple(vec_scores.shape)} | Top-3 Page IDs: {torch.topk(vec_scores, 3).indices.tolist()}")
print(f"Exact Match Loop  : {torch.allclose(vec_scores, loop_scores, atol=1e-5)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Multimodal Hybrid RRF (Text BM25/TF-IDF + Visual MaxSim) ---
def multimodal_hybrid_rrf(
    text_scores: np.ndarray, maxsim_scores: np.ndarray, k_rrf: int = 60
) -> list[tuple[int, float]]:
    text_order = np.argsort(text_scores)[::-1].tolist()
    vis_order = np.argsort(maxsim_scores)[::-1].tolist()

    rrf: dict[int, float] = {}
    for ranking in (text_order, vis_order):
        for r_pos, pid in enumerate(ranking, start=1):
            rrf[pid] = rrf.get(pid, 0.0) + 1.0 / (k_rrf + r_pos)
    return sorted(rrf.items(), key=lambda x: x[1], reverse=True)

# Page 0: ពិន្ទុ Text ខ្ពស់ (0.90) តែគ្មានក្រាហ្វ (Visual 0.40)
# Page 1: ពិន្ទុ Visual ខ្ពស់ (3.80) តែគ្មានលេខកូដ Text (0.10)
# Page 2: មានទាំងលេខកូដ Text ល្អ (0.85) និងក្រាហ្វល្អ (3.65) -> ត្រូវឈ្នះលេខ ១!
# Page 3: មិនពាក់ព័ន្ធទាំងពីរ
txt_s = np.array([0.90, 0.10, 0.85, 0.05])
vis_s = np.array([0.40, 3.80, 3.65, 0.20])

fused_pages = multimodal_hybrid_rrf(txt_s, vis_s, k_rrf=60)
print("=== Lab 2: Multimodal Hybrid RRF (Text Sparse + Visual ColPali MaxSim) ===")
for rank, (pid, sc) in enumerate(fused_pages, start=1):
    print(f"  Rank {rank}: Page #{pid} | RRF Score = {sc:.5f} (Text={txt_s[pid]:.2f}, Visual={vis_s[pid]:.2f})")
```