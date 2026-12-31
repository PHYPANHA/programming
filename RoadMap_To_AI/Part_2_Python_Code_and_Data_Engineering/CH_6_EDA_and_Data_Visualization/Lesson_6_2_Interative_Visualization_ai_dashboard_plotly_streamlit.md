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
## ជំពូកទី ៦៖ ការវិភាគទិន្នន័យបឋម (EDA), ការបង្ហាញទិន្នន័យជាក្រាហ្វ និងមូលដ្ឋានទិន្នន័យ SQL/Vector DBs (៣៥ ម៉ោង)

### មេរៀនទី ៦.២៖ ការបង្ហាញទិន្នន័យបែបអន្តរកម្ម (Interactive Visualization) និងការកសាង AI Analytics Dashboard ជាមួយ Plotly និង Streamlit
*(Interactive Data Visualization and Building AI Analytics Dashboards with Plotly & Streamlit)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Plotly** (`plotly.express`, `plotly.graph_objects`), **Streamlit**, Pandas, NumPy, Scikit-Learn

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **បែងចែក និងជ្រើសរើសឧបករណ៍បង្ហាញទិន្នន័យបានត្រឹមត្រូវ** រវាងក្រាហ្វឋិតិវន្ត (**Static: Matplotlib/Seaborn**) និងក្រាហ្វអន្តរកម្ម (**Interactive: Plotly**) ព្រមទាំងយល់ដឹងពីការបង្កើនល្បឿនលើ Browser ដោយប្រើ **WebGL (`render_mode="webgl"` / `Scattergl`)** សម្រាប់ទិន្នន័យខ្នាតធំ ($> 50,000$ ចំណុច)។
2. **សរសេរកូដ Plotly ទាំង ២ កម្រិត** គឺ **`plotly.express` (`px`)** សម្រាប់ការបង្កើតក្រាហ្វ EDA & $2\text{D}/3\text{D}$ Vector Embeddings Explorer យ៉ាងរហ័ស និង **`plotly.graph_objects` (`go`)** សម្រាប់ក្រាហ្វពហុផ្ទាំងស្មុគស្មាញ និងការនាំចេញជាឯកសារ HTML ឯករាជ្យ (`.write_html()`)។
3. **ពន្យល់ពីស្ថាបត្យកម្មដំណើរការរបស់ Streamlit (Top-to-Bottom Reactive Rerun Model)** និងប្រើប្រាស់យន្តការស្នូលទាំង $3$ ឱ្យបានត្រឹមត្រូវ៖ **`@st.cache_data`** (សម្រាប់ DataFrames), **`@st.cache_resource`** (សម្រាប់ម៉ូដែល AI / DB Connections) និង **`st.session_state`** (សម្រាប់រក្សាស្ថានភាព និងប្រវត្តិសន្ទនា AI Agent)។
4. **រចនា និងកសាង AI Analytics & Model Evaluation Dashboard ពេញលេញ** ដោយផ្សំ **Streamlit + Plotly** ដែលអនុញ្ញាតឱ្យអ្នកប្រើប្រាស់ចម្រាញ់ទិន្នន័យ កែសម្រួល Classification Decision Threshold ផ្ទាល់ (Live Precision/Recall & Confusion Matrix) និងសន្ទនាជាមួយ AI Chat Interface។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៦.១ យើងបានប្រើ **Matplotlib** និង **Seaborn** ដើម្បីបង្កើតរូបភាពឋិតិវន្ត (Static PNG/PDF) ដែលល្អឥតខ្ចោះសម្រាប់របាយការណ៍វិទ្យាសាស្ត្រ ឬការបោះពុម្ព។ ប៉ុន្តែនៅពេលវិស្វករ AI ត្រូវបង្ហាញលទ្ធផលដល់អ្នកគ្រប់គ្រង (Stakeholders), ត្រួតពិនិត្យចង្កោម Vector Embeddings រាប់ម៉ឺនចំណុច (Hover ដើម្បីអានអត្ថបទដើមនៃចំណុចនីមួយៗ), ឬបង្កើតកម្មវិធីសាកល្បងម៉ូដែល AI និង **AI Agent UI** ឱ្យអ្នកប្រើប្រាស់ចុចសាកល្បងផ្ទាល់ យើងត្រូវការ **Interactive Visualization (Plotly)** និង **Python Data App Framework (Streamlit)**។

---

### ២.១ Static Visualization ធៀបនឹង Interactive Visualization (និង WebGL)

| លក្ខណៈវិនិច្ឆ័យ | Matplotlib / Seaborn (Static) | Plotly (Interactive Web-Based) |
| :--- | :--- | :--- |
| **ទម្រង់ទិន្នផល** | រូបភាពឋិតិវន្ត (`PNG`, `PDF`, `SVG`) | ក្រាហ្វ JavaScript (`Plotly.js`) អន្តរកម្មក្នុង Browser / HTML |
| **សមត្ថភាពអន្តរកម្ម** | គ្មាន (មិនអាច Zoom, Pan ឬ Hover មើលតម្លៃ) | **ពេញលេញ** (Hover Tooltips, Zoom, Pan, Toggle Legend, Export PNG) |
| **ការមើលទិន្នន័យពហុវិមាត្រ** | លំបាកបង្វិលក្រាហ្វ $3\text{D}$ | បង្វិលក្រាហ្វ $3\text{D}$ Embedding Clusters បានយ៉ាងរលូន |
| **ការគាំទ្រទិន្នន័យធំ ($>10^5$ pts)** | លឿនពេល Render ជា Raster PNG (`hexbin`) | **ត្រូវប្រើ WebGL** (`render_mode="webgl"` ឬ `go.Scattergl`) ជំនួស SVG |
| **ការប្រើប្រាស់ស្នូល** | និក្ខេបបទ, Research Papers, Batch Reports | **BI Dashboards, RAG Embedding Inspection, Streamlit AI Apps** |

> **ចំណុចបច្ចេកទេសសំខាន់ (SVG ធៀបនឹង WebGL ក្នុង Plotly)៖**
> តាមលំនាំដើម Plotly គូសចំណុចនីមួយៗជាធាតុ **SVG (DOM Nodes)** ក្នុង Browser។ ប្រសិនបើអ្នកគូសចំណុច $100,000$ ក្នុង SVG នោះ Browser ត្រូវបង្កើត DOM Elements ចំនួន $100,000$ ដែលធ្វើឱ្យ **Browser គាំង (Freeze)** ភ្លាមៗ! ដើម្បីដោះស្រាយ ត្រូវបើក **`render_mode="webgl"`** (ក្នុង `px.scatter`) ឬប្រើ **`go.Scattergl`** ដែលប្រើ **GPU របស់ Browser** ដើម្បីគូសចំណុចរាប់សែនបានយ៉ាងរលូន ($60\text{ FPS}$)!

---

### ២.២ ស្ថាបត្យកម្ម Plotly៖ `plotly.express` (`px`) ធៀបនឹង `plotly.graph_objects` (`go`)

គ្រប់ក្រាហ្វ Plotly ទាំងអស់នៅខាងក្នុងគឺជារចនាសម្ព័ន្ធ **JSON Tree (`Figure`)** ដែលផ្សំឡើងពីសមាសធាតុស្នូល $2$៖
1. **`data` (Traces)៖** បញ្ជីនៃទិន្នន័យ និងប្រភេទក្រាហ្វ (ឧ. Scatter, Bar, Heatmap)។
2. **`layout`៖** ការរចនាផ្ទាំងក្រាហ្វ (ចំណងជើង, អ័ក្ស X/Y, Template, ពណ៌, Annotations, Hovermode)។

Plotly ផ្តល់ API ចំនួន $2$ កម្រិត (ស្រដៀងទំនាក់ទំនង Seaborn និង Matplotlib)៖
* **`plotly.express` (`px`) — High-Level API៖** សរសេរតែ $1$ បន្ទាត់កូដ ភ្ជាប់ផ្ទាល់ជាមួយ Pandas/Polars DataFrame (ឧ. `px.scatter(df, x="pca1", y="pca2", color="cluster", hover_data=["text"])`)។ ល្អបំផុតសម្រាប់ $85\%$ នៃការងារប្រចាំថ្ងៃ។
* **`plotly.graph_objects` (`go`) — Low-Level API៖** ផ្តល់ការគ្រប់គ្រងលម្អិត $100\%$ សម្រាប់បង្កើតក្រាហ្វពហុផ្ទាំង (`make_subplots`), ក្រាហ្វផ្សំគ្នា (Dual-Axis: Bar + Line), ឬបន្ថែមបន្ទាត់/ចំណាំពិសេស (`fig.add_trace(...)`, `fig.update_layout(...)`)។
* **លក្ខណៈពិសេស៖** ក្រាហ្វដែលបង្កើតដោយ `px` ក៏ត្រឡប់ `go.Figure` ដូចគ្នា ដូច្នេះយើងអាចបង្កើតដោយ `px` រួចកែលម្អលម្អិតដោយ `fig.update_layout(...)` និង `fig.add_hline(...)` ឬរក្សាទុកជាឯកសារ HTML ឯករាជ្យ (`fig.write_html("report.html")`) ដែលផ្ញើឱ្យអ្នកដទៃបើកមើលអន្តរកម្មបានដោយមិនបាច់តំឡើង Python ឡើយ!

---

### ២.៣ ស្ថាបត្យកម្ម Streamlit សម្រាប់កម្មវិធី AI និង Data Apps

**Streamlit** អនុញ្ញាតឱ្យវិស្វករ Python/ML បង្កើត Web Applications និង **AI Agent Dashboards** ដោយប្រើតែកូដ **Python សុទ្ធសាធ** (មិនបាច់សរសេរ HTML, CSS, ឬ React/JavaScript ឡើយ)។

#### ១. គំរូដំណើរការប្រតិកម្មពីលើចុះក្រោម (Top-to-Bottom Reactive Rerun Model)
នេះជាគោលការណ៍ស្នូលបំផុតដែលត្រូវយល់ឱ្យច្បាស់៖
> **រៀងរាល់ពេលអ្នកប្រើប្រាស់ចុចប៊ូតុង អូស Slider ឬវាយអក្សរចូល Widget ណាមួយ Streamlit នឹងរត់ឯកសារ `app.py` ទាំងមូលឡើងវិញពីបន្ទាត់ទី ១ ដល់បន្ទាត់ចុងក្រោយ!**

```
  User drags Slider / clicks Button
                │
                ▼
  Streamlit Reruns ENTIRE `app.py` (Line 1 -> End)
      ├── @st.cache_data     ──► [Skip recomputation! Return cached DataFrame]
      ├── @st.cache_resource ──► [Skip reloading! Return same ML Model / DB Conn]
      ├── st.session_state   ──► [Persist variables across reruns (e.g. Chat History)]
      └── Render updated Plotly Charts & KPI Metrics to Browser
```

#### ២. ភាពខុសគ្នាដ៏សំខាន់បំផុតរវាង `@st.cache_data` និង `@st.cache_resource`

| Decorator | ប្រភេទទិន្នន័យដែលត្រូវប្រើ | របៀបរក្សាទុកក្នុង RAM | ឧទាហរណ៍ជាក់ស្តែងក្នុង AI / ML |
| :--- | :--- | :--- | :--- |
| **`@st.cache_data`** | **Serializable Data** (DataFrames, NumPy Arrays, Lists, API JSON Responses) | បង្កើត **Copy ថ្មី** រៀងរាល់ពេលហៅ (ការពារ Mutation រវាងអ្នកប្រើប្រាស់ផ្សេងគ្នា) | ការអានឯកសារ Parquet/CSV, ការដំណើរការ SQL Query, ការគណនា PCA |
| **`@st.cache_resource`** | **Global Non-Serializable Resources** (Singleton ប្រើរួមគ្នាគ្រប់ Sessions) | ត្រឡប់ **Reference ដើមតែមួយ** ដោយមិនចម្លងឡើយ | ការផ្ទុក **PyTorch/Scikit-Learn Model**, Embedding Model, Database Connection Pool |

#### ៣. `st.session_state` និង Chat UI Components សម្រាប់ AI Agents
* **`st.session_state`៖** គឺជាវចនានុក្រមពិសេសដែល **មិនត្រូវបានលុបចោល** នៅពេល Streamlit Rerun ឡើយ (ដាច់ដោយឡែកសម្រាប់អ្នកប្រើប្រាស់ម្នាក់ៗក្នុង Browser Tab នីមួយៗ)។ វាជាកន្លែងតែមួយគត់សម្រាប់រក្សាទុកប្រវត្តិសន្ទនា (`st.session_state["messages"]`) ឬចំនួនដងចុចប៊ូតុង។
* **AI Chat Components (ស្រាប់ក្នុង Streamlit)៖**
  * `st.chat_message("user" / "assistant")`៖ បង្ហាញប្រអប់សារសន្ទនាស្អាតដូច ChatGPT/Gemini។
  * `st.chat_input("សួរសំណួរទៅកាន់ AI...")`៖ ប្រអប់វាយសំណួរនៅបាតអេក្រង់។
  * `st.write_stream(token_generator)`៖ បង្ហាញអក្សរ Streaming ម្តងមួយ Token យ៉ាងរលូនពី Generator!

---

### ២.៤ គោលការណ៍រចនា AI Analytics Dashboard កម្រិតវិជ្ជាជីវៈ

Dashboard ល្អមួយមិនមែនជាការញាត់ក្រាហ្វ ២០ ផ្ទាំងលើអេក្រង់តែមួយទេ ពោលគឺត្រូវរៀបចំតាមលំដាប់ព័ត៌មាន (**Visual Hierarchy**)៖
1. **Controls នៅខាងឆ្វេង (`st.sidebar`)៖** ដាក់ Filters (កាលបរិច្ឆេទ, ខេត្ត, ប្រភេទ) និង Sliders (ឧ. Decision Threshold $\tau \in [0.05, 0.95]$)។
2. **Executive KPI Row នៅផ្នែកខាងលើ (`st.columns` + `st.metric`)៖** បង្ហាញតួលេខសំខាន់បំផុត $3$–$4$ ខ្ទង់ (ឧ. Total Transactions, Precision, Recall, F1-Score ជាមួយសញ្ញា Delta $\Delta$)។
3. **Interactive Visuals ក្នុងផ្ទាំងបែងចែក (`st.tabs`)៖** បំបែកទិដ្ឋភាពផ្សេងៗគ្នា (ឧ. *Tab 1: EDA & Drift*, *Tab 2: Model Threshold Lab*, *Tab 3: AI Assistant*) ដើម្បីកុំឱ្យអេក្រង់រញ៉េរញ៉ៃ។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install plotly streamlit pandas numpy scikit-learn`)*

### ៣.១ Interactive Embedding Cluster Explorer និង WebGL ជាមួយ `plotly.express`

កូដខាងក្រោមដំណើរការបានផ្ទាល់ក្នុង Python script (មិនបាច់ប្រើ Streamlit) ដើម្បីបង្កើតក្រាហ្វអន្តរកម្ម $2\text{D}$ Document Embedding Explorer រួចនាំចេញជាឯកសារ HTML ដែលអ្នកអាចបើកមើលក្នុង Browser បានភ្លាមៗ៖

```python
import numpy as np
import pandas as pd
import plotly.express as px

# ១. បង្កើតទិន្នន័យ 2D Embeddings សប្បនិម្មិតនៃឯកសារ RAG 3 ប្រធានបទ
rng = np.random.default_rng(42)
topics = ["Linear Algebra", "Data Engineering", "AI Agents"]
centers = [(-3.0, -2.0), (0.0, 3.0), (3.5, -1.5)]

records = []
for topic, (cx, cy) in zip(topics, centers):
    x_pts = rng.normal(cx, 0.9, size=80)
    y_pts = rng.normal(cy, 0.9, size=80)
    scores = np.clip(rng.normal(0.85, 0.08, size=80), 0.5, 0.99)
    for i in range(80):
        records.append({
            "umap_1": x_pts[i],
            "umap_2": y_pts[i],
            "topic": topic,
            "doc_id": f"{topic[:3].upper()}-{i:03d}",
            "relevance_score": round(float(scores[i]), 3),
            "snippet": f"Sample chunk #{i} discussing core concepts of {topic}...",
        })

emb_df = pd.DataFrame(records)

# ២. បង្កើត Interactive Scatter Plot ដោយប្រើ Plotly Express + WebGL
fig = px.scatter(
    emb_df,
    x="umap_1",
    y="umap_2",
    color="topic",
    size="relevance_score",
    hover_name="doc_id",
    hover_data={"snippet": True, "relevance_score": ":.3f", "umap_1": ":.2f", "umap_2": ":.2f"},
    title="Interactive RAG Document Embedding Explorer (Hover to Inspect Chunks)",
    template="plotly_white",
    render_mode="webgl",  # ប្រើ GPU WebGL ដើម្បីរលូនទោះមានទិន្នន័យរាប់សែនចំណុច!
)
fig.update_layout(legend_title_text="Topic Cluster", height=550)

# ៣. រក្សាទុកជាឯកសារ HTML ឯករាជ្យ (អាចបើកដោយ Chrome/Safari ផ្ទាល់!)
fig.write_html("embedding_explorer.html", include_plotlyjs="cdn")
print("Saved interactive chart to 'embedding_explorer.html' successfully.")
```

---

### ៣.២ Multi-Panel ML Diagnostic Chart ជាមួយ `plotly.graph_objects` (`make_subplots`)

```python
import numpy as np
import plotly.graph_objects as go
from plotly.subplots import make_subplots
from sklearn.metrics import auc, precision_recall_curve, roc_curve

rng = np.random.default_rng(42)
y_true = rng.integers(0, 2, size=800)
y_prob = np.clip(np.where(y_true == 1, rng.normal(0.70, 0.22, 800), rng.normal(0.30, 0.22, 800)), 0.0, 1.0)

fpr, tpr, roc_th = roc_curve(y_true, y_prob)
roc_auc = auc(fpr, tpr)
prec, rec, _ = precision_recall_curve(y_true, y_prob)
pr_auc = auc(rec, prec)

# បង្កើត 1x2 Subplots ជាមួយ plotly.graph_objects
fig = make_subplots(
    rows=1, cols=2,
    subplot_titles=(f"ROC Curve (AUC = {roc_auc:.3f})", f"Precision-Recall Curve (AUC = {pr_auc:.3f})"),
)

# ផ្ទាំង ១៖ ROC Curve + Random Baseline
fig.add_trace(
    go.Scatter(
        x=fpr, y=tpr, mode="lines", name="ROC",
        line={"color": "#2563EB", "width": 2.5},
        customdata=roc_th,
        hovertemplate="FPR: %{x:.3f}<br>TPR: %{y:.3f}<br>Threshold: %{customdata:.3f}<extra></extra>",
    ),
    row=1, col=1,
)
fig.add_trace(
    go.Scatter(x=[0, 1], y=[0, 1], mode="lines", name="Random", line={"color": "gray", "dash": "dash"}),
    row=1, col=1,
)

# ផ្ទាំង ២៖ Precision-Recall Curve
fig.add_trace(
    go.Scatter(
        x=rec, y=prec, mode="lines", name="PR Curve",
        line={"color": "#16A34A", "width": 2.5},
        fill="tozeroy", fillcolor="rgba(22, 163, 74, 0.12)",
    ),
    row=1, col=2,
)

fig.update_xaxes(title_text="False Positive Rate", row=1, col=1)
fig.update_yaxes(title_text="True Positive Rate", row=1, col=1)
fig.update_xaxes(title_text="Recall", row=1, col=2)
fig.update_yaxes(title_text="Precision", row=1, col=2)
fig.update_layout(title="Interactive ML Model Diagnostics", template="plotly_white", height=450, showlegend=False)

fig.write_html("ml_interactive_diagnostics.html", include_plotlyjs="cdn")
print("Saved 'ml_interactive_diagnostics.html' successfully.")
```

---

### ៣.៣ ការកសាង AI Analytics & Model Evaluation Dashboard ពេញលេញជាមួយ Streamlit (`app.py`)

រក្សាទុកកូដខាងក្រោមជាឯកសារ `app.py` រួចដំណើរការក្នុង Terminal ដោយពាក្យបញ្ជា៖ **`streamlit run app.py`**

```python
# ឯកសារ៖ app.py — ដំណើរការដោយ: streamlit run app.py
import time
import numpy as np
import pandas as pd
import plotly.express as px
import streamlit as st
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import confusion_matrix, f1_score, precision_score, recall_score, roc_auc_score

# ១. ការកំណត់រចនាសម្ព័ន្ធទំព័រ (ត្រូវហៅជាបន្ទាត់ Streamlit ដំបូងគេបង្អស់!)
st.set_page_config(page_title="AI Fraud Analytics Dashboard", page_icon="📊", layout="wide")

# ២. @st.cache_data សម្រាប់ទិន្នន័យតារាង (មិនបង្កើតទិន្នន័យឡើងវិញរៀងរាល់ពេលចុច Slider!)
@st.cache_data
def load_dataset(n_rows: int = 2_000) -> pd.DataFrame:
    rng = np.random.default_rng(42)
    amount = rng.lognormal(mean=4.2, sigma=0.85, size=n_rows)
    device_risk = rng.beta(2, 5, size=n_rows)
    region = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"], size=n_rows)
    logits = 0.004 * np.clip(amount, 0, 1500) + 3.5 * device_risk - 2.6
    is_fraud = (rng.random(n_rows) < (1.0 / (1.0 + np.exp(-logits)))).astype(int)
    return pd.DataFrame({
        "amount": np.round(amount, 2),
        "device_risk": np.round(device_risk, 4),
        "region": region,
        "is_fraud": is_fraud,
    })

# ៣. @st.cache_resource សម្រាប់ម៉ូដែល AI (Singleton ហ្វឹកហាត់/ផ្ទុកតែម្តងគត់ក្នុង RAM!)
@st.cache_resource
def train_fraud_model(df: pd.DataFrame) -> LogisticRegression:
    X = df[["amount", "device_risk"]].to_numpy()
    y = df["is_fraud"].to_numpy()
    model = LogisticRegression(class_weight="balanced", random_state=42)
    model.fit(X, y)
    return model

# ផ្ទុកទិន្នន័យ និងម៉ូដែលពី Cache
raw_df = load_dataset()
model = train_fraud_model(raw_df)

# ៤. Sidebar Controls (Filters & Interactive Decision Threshold)
st.sidebar.header("⚙️ Dashboard Controls")
selected_regions = st.sidebar.multiselect(
    "ជ្រើសរើសខេត្ត/រាជធានី (Region):",
    options=sorted(raw_df["region"].unique()),
    default=sorted(raw_df["region"].unique()),
)
threshold = st.sidebar.slider(
    "កម្រិតសម្រេចចិត្ត (Decision Threshold τ):",
    min_value=0.05, max_value=0.95, value=0.50, step=0.05,
)

filtered_df = raw_df[raw_df["region"].isin(selected_regions)].copy()
if filtered_df.empty:
    st.warning("សូមជ្រើសរើសយ៉ាងតិច ១ ខេត្ត/រាជធានី!")
    st.stop()

# គណនាការទស្សន៍ទាយផ្ទាល់តាម Threshold ដែលអ្នកប្រើប្រាស់កំពុងអូស
probs = model.predict_proba(filtered_df[["amount", "device_risk"]].to_numpy())[:, 1]
preds = (probs >= threshold).astype(int)
y_true = filtered_df["is_fraud"].to_numpy()
filtered_df["fraud_prob"] = probs

# ៥. ចំណងជើង និង Executive KPI Row
st.title("📊 AI Fraud Detection & Interactive Analytics Dashboard")
k1, k2, k3, k4 = st.columns(4)
k1.metric("ប្រតិបត្តិការសរុប", f"{len(filtered_df):,}")
k2.metric("Precision", f"{precision_score(y_true, preds, zero_division=0):.3f}")
k3.metric("Recall", f"{recall_score(y_true, preds, zero_division=0):.3f}")
k4.metric("F1-Score (AUC: {:.3f})".format(roc_auc_score(y_true, probs)), f"{f1_score(y_true, preds, zero_division=0):.3f}")

# ៦. Tabs បែងចែកទិដ្ឋភាព៖ EDA | Threshold Lab | AI Assistant Chat
tab_eda, tab_eval, tab_chat = st.tabs(["🔍 Interactive EDA", "🎯 Threshold & Confusion Matrix", "🤖 AI Analyst Chat"])

with tab_eda:
    col_l, col_r = st.columns(2)
    with col_l:
        fig_hist = px.histogram(
            filtered_df, x="amount", color="is_fraud", nbins=40, barmode="overlay",
            title="Transaction Amount Distribution by Fraud Status", template="plotly_white",
        )
        st.plotly_chart(fig_hist, use_container_width=True)
    with col_r:
        fig_scat = px.scatter(
            filtered_df, x="amount", y="device_risk", color="fraud_prob",
            color_continuous_scale="RdYlBu_r", render_mode="webgl",
            title="Predicted Fraud Probability Surface (WebGL)", template="plotly_white",
        )
        st.plotly_chart(fig_scat, use_container_width=True)

with tab_eval:
    cm = confusion_matrix(y_true, preds)
    fig_cm = px.imshow(
        cm, text_auto=True, color_continuous_scale="Blues",
        x=["Pred Normal (0)", "Pred Fraud (1)"], y=["True Normal (0)", "True Fraud (1)"],
        title=f"Live Confusion Matrix at Threshold τ = {threshold:.2f}",
    )
    st.plotly_chart(fig_cm, use_container_width=True)

with tab_chat:
    # ប្រើ st.session_state ដើម្បីរក្សាប្រវត្តិសន្ទនាកុំឱ្យបាត់ពេល Streamlit Rerun!
    if "messages" not in st.session_state:
        st.session_state["messages"] = [
            {"role": "assistant", "content": "សួស្តី! អ្នកអាចសួរអំពីស្ថិតិទិន្នន័យ ឬលទ្ធផលម៉ូដែលបច្ចុប្បន្នបាន។"}
        ]

    for msg in st.session_state["messages"]:
        with st.chat_message(msg["role"]):
            st.markdown(msg["content"])

    if user_prompt := st.chat_input("សួរសំណួរទៅកាន់ AI Analyst..."):
        st.session_state["messages"].append({"role": "user", "content": user_prompt})
        with st.chat_message("user"):
            st.markdown(user_prompt)

        # ក្លែងធ្វើ Streaming Response ពី AI Agent ដោយផ្អែកលើទិន្នន័យកំពុងចម្រាញ់
        reply_text = (
            f"ផ្អែកលើទិន្នន័យចំនួន **{len(filtered_df):,}** ប្រតិបត្តិការ នៅកម្រិត Threshold **τ = {threshold:.2f}**, "
            f"ម៉ូដែលមាន **Recall = {recall_score(y_true, preds, zero_division=0):.2%}** និង "
            f"**Precision = {precision_score(y_true, preds, zero_division=0):.2%}**។"
        )
        def stream_reply():
            for word in reply_text.split(" "):
                yield word + " "
                time.sleep(0.03)

        with st.chat_message("assistant"):
            full_reply = st.write_stream(stream_reply())
        st.session_state["messages"].append({"role": "assistant", "content": full_reply})
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Plotly** ផ្តល់ក្រាហ្វអន្តរកម្ម web-based តាមរយៈ **`plotly.express` (`px`)** (រហ័ស សម្រាប់ DataFrames) និង **`plotly.graph_objects` (`go`)** (គ្រប់គ្រងលម្អិត និង Subplots)។ សម្រាប់ទិន្នន័យធំ ($>50,000$ ចំណុច) ត្រូវបើក **`render_mode="webgl"`** ដើម្បីកុំឱ្យ Browser គាំង។
* **Streamlit** ដំណើរការតាមគំរូ **Top-to-Bottom Reactive Rerun** រៀងរាល់ពេលអ្នកប្រើប្រាស់ធ្វើអន្តរកម្ម។
* ដើម្បីឱ្យកម្មវិធី Streamlit លឿន និងត្រឹមត្រូវ ត្រូវប្រើ **`@st.cache_data`** សម្រាប់ DataFrames/ទិន្នន័យ, **`@st.cache_resource`** សម្រាប់ម៉ូដែល AI/DB Connections និង **`st.session_state`** សម្រាប់រក្សាប្រវត្តិសន្ទនា AI Chat (`st.chat_message`, `st.write_stream`) និងស្ថានភាពអន្តរកម្ម។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នាដ៏សំខាន់បំផុតរវាង **`@st.cache_data`** និង **`@st.cache_resource`** ក្នុង Streamlit។ តើមួយណាត្រូវប្រើសម្រាប់ `pl.read_parquet("data.parquet")` និងមួយណាត្រូវប្រើសម្រាប់ `SentenceTransformer("all-MiniLM-L6-v2")`?
2. ហេតុអ្វីបានជាការគូស Scatter Plot លើទិន្នន័យ $200,000$ ចំណុចក្នុង Plotly ដោយប្រើ SVG Default ធ្វើឱ្យ Browser គាំង ហើយតើប៉ារ៉ាម៉ែត្រណាដែលត្រូវបើកដើម្បីប្រើ GPU របស់ Browser?
3. ពន្យល់ពី **Top-to-Bottom Rerun Model** របស់ Streamlit។ ហេតុអ្វីបានជាអថេរ Python ធម្មតា (`chat_history = []`) មិនអាចរក្សាទុកប្រវត្តិសន្ទនានៃ Chatbot ក្នុង Streamlit បានទេ?
4. ក្នុងការវាយតម្លៃម៉ូដែល Fraud Detection (ផ្នែក ៣.៣) នៅពេលអ្នកប្រើប្រាស់អូស Slider បង្កើន Decision Threshold ពី $\tau = 0.30$ ឡើងដល់ $\tau = 0.85$ តើជាទូទៅ **Precision** និង **Recall** នឹងប្រែប្រួលយ៉ាងដូចម្តេច?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Streamlit App យឺតខ្លាំង និងបាត់ប្រវត្តិសន្ទនារៀងរាល់ពេលវាយសារ)៖** និស្សិតម្នាក់សរសេរកម្មវិធី Streamlit AI Chatbot ខាងក្រោម ប៉ុន្តែរាល់ពេលអ្នកប្រើប្រាស់វាយសំណួរ $1$ កម្មវិធីគាំងរង់ចាំ $15$ វិនាទី (ព្រោះវាផ្ទុកម៉ូដែល AI ទំហំ $2\text{ GB}$ ឡើងវិញ!) ហើយសារចាស់ៗទាំងអស់ត្រូវបានលុបបាត់អស់រលីង៖

```python
import streamlit as st

# កំហុសទី ១៖ គ្មាន Caching -> ផ្ទុកម៉ូដែល 2GB ឡើងវិញរៀងរាល់ពេលចុចប៊ូតុង!
model = load_heavy_2gb_llm()

# កំហុសទី ២៖ ប្រើ Python list ធម្មតា -> កំណត់ជា [] ឡើងវិញរៀងរាល់ Rerun!
messages = []

if prompt := st.chat_input("Ask AI..."):
    messages.append(prompt)
    st.write(messages)
```

* **សំណួរ៖** ពន្យល់ពីមូលហេតុនៃកំហុសទាំង $2$ និងសរសេរកូដកែសម្រួលដោយប្រើ Decorator និងរចនាសម្ព័ន្ធស្ថានភាពត្រឹមត្រូវរបស់ Streamlit។

**ករណីទី ២ (កំហុសដាក់ `st.set_page_config` ខុសទីតាំង និង Mutation លើ `@st.cache_resource`)៖** និស្សិតម្នាក់ដាក់ `st.title("My App")` នៅពីលើ `st.set_page_config(layout="wide")` ធ្វើឱ្យកម្មវិធីលោត `StreamlitAPIException`។ ទន្ទឹមនឹងនេះ គាត់ប្រើ `@st.cache_resource` សម្រាប់ផ្ទុក DataFrame ហើយអ្នកប្រើប្រាស់ A បានកែប្រែជួរឈរក្នុង DataFrame នោះ ធ្វើឱ្យទិន្នន័យលើអេក្រង់អ្នកប្រើប្រាស់ B ប្តូរតាមដែរ!

* **សំណួរ៖** ហេតុអ្វីបានជាកើតមានកំហុសទាំងពីរនេះ ហើយត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Interactive 3D PCA Embedding Explorer ជាមួយ `plotly.express.scatter_3d`)៖**
   * បង្កើតទិន្នន័យសប្បនិម្មិតទំហំ `(300, 10)` ដែលមាន $3$ ក្រុមផ្សេងគ្នា (`Cluster A`, `Cluster B`, `Cluster C`)។
   * ប្រើ `sklearn.decomposition.PCA(n_components=3)` ដើម្បីបង្រួមពី $10$ វិមាត្រមកត្រឹម $3$ វិមាត្រ (`PC1`, `PC2`, `PC3`)។
   * ប្រើ **`px.scatter_3d`** ដើម្បីគូសក្រាហ្វ $3\text{D}$ អន្តរកម្មដែលបង្ហាញពណ៌តាមក្រុម និងបង្ហាញ `PC1/PC2/PC3` + Explained Variance Ratio លើចំណងជើង រួចរក្សាទុកជា `pca_3d_explorer.html`។
2. **លំហាត់ទី ២ (Streamlit LLM Token Cost & Latency Estimator App)៖**
   * សរសេរឯកសារ Streamlit តូចមួយ (`cost_app.py`) ដែលមាន Sidebar Controls៖
     * `st.selectbox`: ជ្រើសរើសម៉ូដែល (`Gemini 2.5 Flash`, `Gemini 2.5 Pro`, `GPT-4o`) ដែលមានតម្លៃខុសគ្នា ($/1M Input & Output Tokens)។
     * `st.number_input`: ចំនួនសំណើប្រចាំថ្ងៃ (`daily_requests`), ប្រវែង Prompt មធ្យម (`avg_input_tokens`) និងប្រវែងចម្លើយមធ្យម (`avg_output_tokens`)។
   * គណនា និងបង្ហាញ KPI Metrics (ចំណាយប្រចាំថ្ងៃ និងប្រចាំខែ) ព្រមទាំងគូស **Plotly Grouped Bar Chart** ប្រៀបធៀបការចំណាយប្រចាំខែនៃម៉ូដែលទាំង $3$ ព្រមគ្នា។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **`@st.cache_data`** ប្រើសម្រាប់ទិន្នន័យដែលអាច Serialize បាន (DataFrames, Arrays, JSON) ហើយវាត្រឡប់ **Copy ថ្មី** ដើម្បីការពារការកែប្រែច្រឡំរវាងអ្នកប្រើប្រាស់ $\implies$ ប្រើសម្រាប់ `pl.read_parquet("data.parquet")`។ ចំណែក **`@st.cache_resource`** ប្រើសម្រាប់ធនធាន Singleton ធំៗដែលមិនអាច Serialize ឬមិនគួរចម្លង (ML Models, DB Connections) $\implies$ ប្រើសម្រាប់ `SentenceTransformer("all-MiniLM-L6-v2")`។
2. SVG បង្កើត DOM Node ដាច់ដោយឡែកសម្រាប់ចំណុចនីមួយៗ ($200,000$ DOM Nodes ធ្វើឱ្យ JavaScript Engine និង Browser RAM គាំង)។ ត្រូវបើក **`render_mode="webgl"`** (ក្នុង `px.scatter`) ឬប្រើ **`go.Scattergl`** ដើម្បីប្រើ GPU Rendering របស់ Browser។
3. រៀងរាល់ពេលអ្នកប្រើប្រាស់ធ្វើអន្តរកម្ម Streamlit រត់កូដ Python ទាំងមូលឡើងវិញពីលើដល់ក្រោម ដូច្នេះបន្ទាត់ `chat_history = []` នឹងត្រូវបានអនុវត្តឡើងវិញ លុបសារចាស់ៗចោលអស់។ ត្រូវរក្សាទុកក្នុង `st.session_state["chat_history"]` ដែលជាអង្គចងចាំស្ថិតស្ថេរឆ្លងកាត់ Reruns។
4. នៅពេលបង្កើន Threshold $\tau$ ពី $0.30$ ទៅ $0.85$ ម៉ូដែលកាន់តែតឹងរ៉ឹងក្នុងការប្រកាសថាជា Fraud (ទាល់តែប្រាកដខ្លាំងទើបប្រកាស) ដូច្នេះ៖ **Precision ជាទូទៅកើនឡើង** (កាត់បន្ថយ False Positives) ចំណែក **Recall ថយចុះ** (ខកខានចាប់ករណី Fraud ពិតប្រាកដច្រើនជាងមុន — កើន False Negatives)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** រុំការផ្ទុកម៉ូដែលក្នុង `@st.cache_resource` និងរក្សាទុកសារក្នុង `st.session_state`៖
   ```python
   import streamlit as st

   @st.cache_resource
   def get_llm():
       return load_heavy_2gb_llm()

   model = get_llm()
   if "messages" not in st.session_state:
       st.session_state["messages"] = []

   if prompt := st.chat_input("Ask AI..."):
       st.session_state["messages"].append(prompt)
       st.write(st.session_state["messages"])
   ```
2. **ករណីទី ២៖**
   * `st.set_page_config(...)` ត្រូវតែជាពាក្យបញ្ជា Streamlit **ដំបូងគេបង្អស់** ក្នុងឯកសារ (មុន `st.title`)។
   * `@st.cache_resource` ត្រឡប់ Object Reference តែមួយរួមគ្នាគ្រប់ Sessions ដូច្នេះការកែប្រែ DataFrame In-place ប៉ះពាល់អ្នកប្រើប្រាស់ផ្សេងទៀត! ត្រូវប្តូរទៅប្រើ **`@st.cache_data`** សម្រាប់ DataFrame វិញ។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
# --- ដំណោះស្រាយលំហាត់ទី ១៖ Interactive 3D PCA Embedding Explorer ---
import numpy as np
import pandas as pd
import plotly.express as px
from sklearn.decomposition import PCA

rng = np.random.default_rng(42)
c1 = rng.normal(loc=0.0, scale=1.0, size=(100, 10))
c2 = rng.normal(loc=3.0, scale=1.2, size=(100, 10))
c3 = rng.normal(loc=-2.5, scale=0.9, size=(100, 10))
X_high = np.vstack([c1, c2, c3])
labels = ["Cluster A"] * 100 + ["Cluster B"] * 100 + ["Cluster C"] * 100

pca = PCA(n_components=3, random_state=42)
X_3d = pca.fit_transform(X_high)
var_ratio = pca.explained_variance_ratio_ * 100

df_3d = pd.DataFrame({
    "PC1": X_3d[:, 0],
    "PC2": X_3d[:, 1],
    "PC3": X_3d[:, 2],
    "Cluster": labels,
    "Sample_ID": [f"ID-{i:03d}" for i in range(len(labels))],
})

fig_3d = px.scatter_3d(
    df_3d,
    x="PC1", y="PC2", z="PC3",
    color="Cluster",
    hover_name="Sample_ID",
    title=f"3D PCA Explorer (Total Explained Variance: {var_ratio.sum():.1f}%)",
    labels={
        "PC1": f"PC1 ({var_ratio[0]:.1f}%)",
        "PC2": f"PC2 ({var_ratio[1]:.1f}%)",
        "PC3": f"PC3 ({var_ratio[2]:.1f}%)",
    },
    template="plotly_white",
)
fig_3d.update_traces(marker={"size": 4, "opacity": 0.8})
fig_3d.write_html("pca_3d_explorer.html", include_plotlyjs="cdn")
print("Lab 1 -> Saved 'pca_3d_explorer.html' successfully.")
```

```python
# --- ដំណោះស្រាយលំហាត់ទី ២៖ cost_app.py (រត់ដោយ: streamlit run cost_app.py) ---
import pandas as pd
import plotly.express as px
import streamlit as st

st.set_page_config(page_title="LLM Cost Estimator", layout="wide")
st.title("💰 LLM API Monthly Cost Estimator")

# តម្លៃឧទាហរណ៍ ($ ក្នុង 1,000,000 Tokens)
PRICING_PER_1M = {
    "Gemini 2.5 Flash": {"input": 0.15, "output": 0.60},
    "Gemini 2.5 Pro":   {"input": 1.25, "output": 5.00},
    "GPT-4o":           {"input": 2.50, "output": 10.00},
}

st.sidebar.header("Traffic Parameters")
selected_model = st.sidebar.selectbox("ម៉ូដែលគោលដៅ:", list(PRICING_PER_1M.keys()))
daily_reqs = st.sidebar.number_input("ចំនួនសំណើប្រចាំថ្ងៃ:", min_value=100, value=10_000, step=1_000)
in_tokens = st.sidebar.number_input("Input Tokens / Request:", min_value=10, value=800, step=50)
out_tokens = st.sidebar.number_input("Output Tokens / Request:", min_value=10, value=300, step=50)

rows = []
for m_name, rates in PRICING_PER_1M.items():
    daily_in_cost = (daily_reqs * in_tokens / 1_000_000) * rates["input"]
    daily_out_cost = (daily_reqs * out_tokens / 1_000_000) * rates["output"]
    daily_total = daily_in_cost + daily_out_cost
    rows.append({
        "Model": m_name,
        "Daily Cost ($)": round(daily_total, 2),
        "Monthly Cost ($)": round(daily_total * 30, 2),
        "Input Cost ($/mo)": round(daily_in_cost * 30, 2),
        "Output Cost ($/mo)": round(daily_out_cost * 30, 2),
    })

cost_df = pd.DataFrame(rows)
sel_row = cost_df[cost_df["Model"] == selected_model].iloc[0]

c1, c2 = st.columns(2)
c1.metric(f"ចំណាយប្រចាំថ្ងៃ ({selected_model})", f"${sel_row['Daily Cost ($)']:,.2f}")
c2.metric(f"ចំណាយប្រចាំខែ ({selected_model})", f"${sel_row['Monthly Cost ($)']:,.2f}")

melted = cost_df.melt(
    id_vars="Model", value_vars=["Input Cost ($/mo)", "Output Cost ($/mo)"],
    var_name="Cost Type", value_name="USD per Month",
)
fig = px.bar(
    melted, x="Model", y="USD per Month", color="Cost Type", barmode="group",
    title="Monthly Cost Breakdown Comparison Across LLM Models", template="plotly_white",
)
st.plotly_chart(fig, use_container_width=True)
```