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

### មេរៀនទី ៦.១៖ ការវិភាគទិន្នន័យបឋមជាប្រព័ន្ធ (EDA) និងការបង្ហាញទិន្នន័យជាក្រាហ្វជាមួយ Matplotlib និង Seaborn
*(Systematic Exploratory Data Analysis and Scientific Data Visualization with Matplotlib & Seaborn)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Matplotlib** (Object-Oriented API), **Seaborn**, Pandas, NumPy, SciPy

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **អនុវត្តក្របខ័ណ្ឌវិភាគទិន្នន័យបឋមជាប្រព័ន្ធ (Systematic EDA Checklist)** ដើម្បីត្រួតពិនិត្យរចនាសម្ព័ន្ធទិន្នន័យ អត្រាទិន្នន័យបាត់បង់ ភាពមិនស្មើគ្នានៃថ្នាក់ (**Class Imbalance**), លំនាំមិនមែនលីនែអ៊ែរ និងហានិភ័យ **Data Leakage / Target Drift** មុននឹងហ្វឹកហាត់ម៉ូដែល AI។
2. **ពន្យល់ពីបាតុភូត Anscombe's Quartet** និងជ្រើសរើសប្រភេទក្រាហ្វសមស្របតាមប្រភេទអថេរ (**Univariate, Bivariate, Multivariate**) ព្រមទាំងគោរពគោលការណ៍រចនាក្រាហ្វវិទ្យាសាស្ត្រ (Colorblind-Safe Palettes, Data-Ink Ratio, ជៀសវាង Truncated Y-Axis)។
3. **សរសេរកូដ Matplotlib តាមស្តង់ដារ Object-Oriented API (`fig, ax = plt.subplots(...)`)** ដើម្បីគ្រប់គ្រងក្រាហ្វច្រើនផ្ទាំង (Multi-Panel Figures), អ័ក្សកូអរដោនេ, កំណត់ចំណាំ (Annotations) និងការរក្សាទុករូបភាពគុណភាពបោះពុម្ព (`dpi=300`, `bbox_inches="tight"`)។
4. **ប្រើប្រាស់ Seaborn និង Matplotlib ដើម្បីបង្កើតក្រាហ្វវិនិច្ឆ័យម៉ូដែល AI (ML Diagnostic Plots)** រួមមាន Correlation Heatmaps, Violin/Box Plots, Pair Plots, **Training vs. Validation Loss Curves**, **Confusion Matrix** និង **ROC Curve**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

តួលេខស្ថិតិសង្ខេបតែមួយមុខ (Mean, Variance, Correlation) អាចបំភ័ន្តភ្នែកវិស្វករទិន្នន័យបានយ៉ាងងាយ។ ឧទាហរណ៍ដ៏ល្បីល្បាញក្នុងប្រវត្តិសាស្ត្រស្ថិតិគឺ **Anscombe's Quartet (១៩៧៣)** ដែលបង្ហាញពីសំណុំទិន្នន័យចំនួន $4$ ផ្សេងគ្នាដែលមាន៖
* មធ្យមភាគដូចគ្នាបេះបិទ ($\bar{x} = 9.0, \; \bar{y} = 7.50$)
* វ៉ារ្យង់ដូចគ្នាបេះបិទ ($s_x^2 = 11.0, \; s_y^2 = 4.12$)
* មេគុណកូរ៉េឡាស្យុង Pearson ដូចគ្នាបេះបិទ ($r = 0.816$)
* បន្ទាត់តម្រែតម្រង់លីនែអ៊ែរដូចគ្នាបេះបិទ ($\hat{y} = 3.00 + 0.50x$)

ប៉ុន្តែនៅពេលយើង **គូសក្រាហ្វ (Visualize)** សំណុំទិន្នន័យទាំង $4$ នេះមានរូបរាងខុសគ្នាស្រឡះ៖ ទី $1$ ជាបន្ទាត់ត្រង់ធម្មតា, ទី $2$ ជាខ្សែកោងប៉ារ៉ាបូលមិនមែនលីនែអ៊ែរ, ទី $3$ មាន Outlier ធ្ងន់ធ្ងរ $1$ ចំណុច និងទី $4$ ជាចំណុចបញ្ឈរដែល Outlier $1$ ចំណុចទាញបន្ទាត់ទាំងមូល! នេះបញ្ជាក់ថា **ការវិភាគទិន្នន័យបឋម (EDA) និងការបង្ហាញទិន្នន័យជាក្រាហ្វ** គឺជាជំហានមិនអាចរំលងបានមុនពេលបង្កើតម៉ូដែល AI។

---

### ២.១ ក្របខ័ណ្ឌវិភាគទិន្នន័យបឋមជាប្រព័ន្ធ (Systematic EDA Workflow for ML)

វិស្វករ Machine Learning មិនគូសក្រាហ្វដោយគ្មានទិសដៅទេ ពោលគឺត្រូវអនុវត្តតាមជំហានទាំង $5$៖

1. **ជំហានទី ១ — ត្រួតពិនិត្យរចនាសម្ព័ន្ធ និងគុណភាពទិន្នន័យ (Structural & Data Integrity Audit)៖**
   * ពិនិត្យ `shape`, `dtypes`, ជួរដេកស្ទួន (`duplicated`), ចំនួនតម្លៃប្លែកគ្នា (`nunique` — រក IDs ឬ Zero-Variance Columns) និងគំរូទិន្នន័យបាត់បង់ (**Missingness Map** ដើម្បីមើលថាជា MCAR, MAR ឬ MNAR)។
2. **ជំហានទី ២ — ការវិភាគអថេរទោល (Univariate Analysis)៖**
   * *អថេរលេខ៖* ពិនិត្យរូបរាងរបាយ (Gaussian, Bimodal, Right-Skewed), វត្តមាន Outliers និងតម្រូវការបម្លែង `log1p`។
   * *អថេរប្រភេទ និង Target $y$៖* ពិនិត្យ **Class Imbalance** (ឧ. Fraud $2\%$ ធៀបនឹង Normal $98\%$) និងប្រភេទកម្រ (Rare Categories)។
3. **ជំហានទី ៣ — ការវិភាគអថេរគូ (Bivariate Analysis — Feature vs. Target)៖**
   * តើ Feature ណាខ្លះមានកម្លាំងបែងចែក Target $y$ ខ្លាំង? តើទំនាក់ទំនងជាលីនែអ៊ែរ ឬមិនមែនលីនែអ៊ែរ?
4. **ជំហានទី ៤ — ការវិភាគពហុអថេរ (Multivariate Analysis)៖**
   * ស្វែងរក **Multicollinearity** រវាង Features (តាម Correlation Heatmap), ទំនាក់ទំនងអន្តរកម្ម (Feature Interactions) និងការបំបែកក្រុមតាមក្រុមរង (`hue` / Faceting)។
5. **ជំហានទី ៥ — ការត្រួតពិនិត្យ Train vs. Test Distribution Shift (Covariate Shift)៖**
   * គូស KDE/Histogram ប្រៀបធៀបរបាយនៃ Features សំខាន់ៗរវាង **Training Set** និង **Test/Production Set** ដើម្បីរកមើលបញ្ហា **Data Drift** មុនពេលដាក់ម៉ូដែលឱ្យប្រើប្រាស់។

---

### ២.២ មគ្គុទ្ទេសក៍ជ្រើសរើសប្រភេទក្រាហ្វ (Chart Selection Matrix)

| ប្រភេទការវិភាគ | ប្រភេទអថេរ | ក្រាហ្វណែនាំ (Matplotlib / Seaborn) | សំណួរវិទ្យាសាស្ត្រដែលក្រាហ្វឆ្លើយបាន |
| :--- | :--- | :--- | :--- |
| **Univariate** | ១ អថេរលេខ (Continuous) | `histplot` + KDE, `boxplot`, `violinplot`, `ecdfplot` | របាយមានរាងបែបណា? មាន Skewness ឬ Outliers ទេ? |
| **Univariate** | ១ អថេរប្រភេទ (Categorical) | `countplot` (Horizontal Bar Chart) | តើមាន Class Imbalance ឬប្រភេទកម្រដែរឬទេ? |
| **Bivariate** | លេខ vs លេខ | `scatterplot` (បូក `regplot` ឬ `hexbin` ពេលទិន្នន័យច្រើន) | ទំនាក់ទំនងលីនែអ៊ែរ ឬកោង? មានចង្កោម (Clusters) ទេ? |
| **Bivariate** | ប្រភេទ vs លេខ | `boxplot`, `violinplot`, `stripplot` | តើរបាយតម្លៃលេខខុសគ្នាខ្លាំងរវាងក្រុម (ឧ. Fraud vs Normal) ទេ? |
| **Bivariate** | ពេលវេលា vs លេខ | `lineplot` (បូក Rolling Mean / Confidence Band) | មាននិន្នាការ (Trend), រដូវកាល (Seasonality) ឬ Drift ទេ? |
| **Multivariate** | អថេរលេខច្រើន | Correlation `heatmap` (Lower Triangle), `pairplot` | តើ Features ណាខ្លះមាន Multicollinearity ($\vert r \vert > 0.85$)? |
| **ML Diagnostics** | ការវាយតម្លៃម៉ូដែល AI | Loss Curves, Confusion Matrix, ROC / PR Curves, Feature Importance | ម៉ូដែលកំពុង Overfit ឬ Underfit? ថ្នាក់ណាច្រឡំគ្នាច្រើនជាងគេ? |

---

### ២.៣ ស្ថាបត្យកម្ម Matplotlib៖ Object-Oriented API ធៀបនឹង `pyplot` State-Machine API

Matplotlib មានរបៀបសរសេរកូដចំនួន $2$៖
1. **State-Machine API (`plt.plot(...)`, `plt.title(...)`)៖** ងាយសរសេរសម្រាប់ក្រាហ្វតែ $1$ ផ្ទាំងរហ័ស ប៉ុន្តែងាយច្រឡំអ័ក្ស និងពិបាកគ្រប់គ្រងនៅពេលមានក្រាហ្វច្រើនផ្ទាំង ឬនៅពេលសរសេរអនុគមន៍ Reusable ក្នុងគម្រោង AI។
2. **Object-Oriented (OO) API (`fig, ax = plt.subplots(...)`) — ស្តង់ដារវិស្វកម្ម៖** គ្រប់គ្រងដោយផ្ទាល់លើ **Figure (`fig`)** (ក្រដាសផ្ទាំងធំទាំងមូល) និង **Axes (`ax`)** (ប្រអប់ក្រាហ្វនីមួយៗដែលមានអ័ក្ស X/Y, ទិន្នន័យ, ចំណងជើង និង Legend)។

```
  ┌─────────────────────────── Figure (fig) ───────────────────────────┐
  │  fig.suptitle("Overall Dashboard Title")                           │
  │  ┌─────── Axes (axes[0]) ───────┐ ┌─────── Axes (axes[1]) ───────┐ │
  │  │ ax.set_title("Loss Curve")   │ │ ax.set_title("ROC Curve")    │ │
  │  │ ax.plot(...)                 │ │ ax.plot(...)                 │ │
  │  │ ax.set_xlabel / set_ylabel   │ │ ax.legend() / ax.grid()      │ │
  │  └──────────────────────────────┘ └──────────────────────────────┘ │
  └────────────────────────────────────────────────────────────────────┘
```

* **ទំនាក់ទំនងរវាង Seaborn និង Matplotlib៖** **Seaborn** ត្រូវបានកសាងនៅលើ Matplotlib ដើម្បីផ្តល់ក្រាហ្វស្ថិតិស្អាតៗក្នុង $1$ បន្ទាត់កូដ ហើយវាគាំទ្រ OO API ពេញលេញតាមរយៈប៉ារ៉ាម៉ែត្រ **`ax=ax`** (ឧ. `sns.histplot(data=df, x="amount", hue="is_fraud", ax=axes[0])`) ដែលអនុញ្ញាតឱ្យយើងកែលម្អលម្អិតបន្ថែមដោយ Matplotlib!

---

### ២.៤ គោលការណ៍រចនាក្រាហ្វវិទ្យាសាស្ត្រ (Best Practices & Avoiding Misleading Charts)

1. **បង្កើន Data-Ink Ratio (Edward Tufte)៖** លុបបន្ទាត់ស៊ុមមិនចាំបាច់ (`sns.despine()`), ប្រើ Gridlines ស្រាលៗ (`alpha=0.3`), និងដាក់ចំណងជើងដែលប្រាប់ពី **សេចក្តីសន្និដ្ឋាន (Actionable Title)** ជំនួសឱ្យគ្រាន់តែដាក់ឈ្មោះអថេរ។
2. **ក្ដារពណ៌ដែលមានសុវត្ថិភាពសម្រាប់អ្នកងងឹតពណ៌ (Colorblind-Safe Palettes)៖** ជៀសវាងការប្រើក្ដារពណ៌ `jet` ឬ `rainbow` ដែលបំភ្លៃការយល់ដឹងពីតម្លៃលេខ។ ប្រើ **Perceptually Uniform Colormaps** ដូចជា `"viridis"`, `"cividis"`, `"magma"` សម្រាប់ទិន្នន័យជាប់, `"coolwarm"` / `"RdBu_r"` (Diverging) សម្រាប់ Correlation $[-1, +1]$ និង `"colorblind"` / `"Set2"` សម្រាប់ប្រភេទក្រុម។
3. **ការជៀសវាងក្រាហ្វបំភ្លៃការពិត៖**
   * **Bar Chart ត្រូវចាប់ផ្តើមអ័ក្ស Y ពី $0$ ជានិច្ច** (ការកាត់អ័ក្ស Y ពី $0.88$ ដល់ $0.91$ ធ្វើឱ្យភាពខុសគ្នាតែ $1\%$ មើលទៅហាក់ដូចធំជាង $3$ ដង!)។
   * **ដោះស្រាយ Overplotting ពេលទិន្នន័យច្រើន ($N > 10,000$)៖** ប្រសិនបើគូស `scatterplot` ធម្មតា ចំណុចនឹងត្រួតស៊ីគ្នាក្លាយជាដុំពណ៌ខ្មៅ។ ត្រូវប្រើ `alpha=0.15, s=8` ឬប្តូរទៅប្រើ **2D Histogram / Hexbin Plot (`ax.hexbin`)** ឬ **KDE Contour Plot**។
4. **ការការពារ Memory Leak ក្នុង Server / Batch Scripts៖** នៅពេលបង្កើតក្រាហ្វច្រើនក្នុង Loop ឬលើម៉ាស៊ីនមេគ្មានអេក្រង់ (Headless Server) ត្រូវប្រើ Backend `matplotlib.use("Agg")` និងហៅ **`plt.close(fig)`** រៀងរាល់ពេលរក្សាទុករូបភាពរួច ដើម្បីកុំឱ្យ RAM កើនឡើងឥតឈប់ឈរ!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install matplotlib seaborn pandas numpy scipy scikit-learn`)*

### ៣.១ ការផ្ទៀងផ្ទាត់ Anscombe's Quartet និង Multi-Panel Matplotlib OO API

កូដខាងក្រោមប្រើ Backend `"Agg"` (អាចដំណើរការបានទាំងលើ Server/CLI និង Jupyter Notebook) ដើម្បីបង្ហាញថាទោះស្ថិតិដូចគ្នាបេះបិទ ក៏រូបរាងក្រាហ្វខុសគ្នាស្រឡះដែរ៖

```python
import matplotlib
matplotlib.use("Agg")  # សុវត្ថិភាពសម្រាប់រត់លើ Server/Script គ្មាន GUI (ដកចេញបើចង់បង្ហាញ plt.show() ក្នុង Desktop)
import matplotlib.pyplot as plt
import numpy as np
import seaborn as sns

# ទិន្នន័យផ្លូវការ Anscombe's Quartet (៤ ក្រុមដែលមាន Mean, Var, r និង Regression ដូចគ្នាបេះបិទ!)
anscombe = {
    "I (Linear)": (
        np.array([10, 8, 13, 9, 11, 14, 6, 4, 12, 7, 5], dtype=float),
        np.array([8.04, 6.95, 7.58, 8.81, 8.33, 9.96, 7.24, 4.26, 10.84, 4.82, 5.68]),
    ),
    "II (Non-Linear)": (
        np.array([10, 8, 13, 9, 11, 14, 6, 4, 12, 7, 5], dtype=float),
        np.array([9.14, 8.14, 8.74, 8.77, 9.26, 8.10, 6.13, 3.10, 9.13, 7.26, 4.74]),
    ),
    "III (Y-Outlier)": (
        np.array([10, 8, 13, 9, 11, 14, 6, 4, 12, 7, 5], dtype=float),
        np.array([7.46, 6.77, 12.74, 7.11, 7.81, 8.84, 6.08, 5.39, 8.15, 6.42, 5.73]),
    ),
    "IV (High-Leverage X)": (
        np.array([8, 8, 8, 8, 8, 8, 8, 19, 8, 8, 8], dtype=float),
        np.array([6.58, 5.76, 7.71, 8.84, 8.47, 7.04, 5.25, 12.50, 5.56, 7.91, 6.89]),
    ),
}

sns.set_theme(style="whitegrid", context="notebook")
fig, axes = plt.subplots(nrows=2, ncols=2, figsize=(10, 7), sharex=True, sharey=True)

for ax, (title, (x, y)) in zip(axes.ravel(), anscombe.items()):
    slope, intercept = np.polyfit(x, y, 1)
    r_val = float(np.corrcoef(x, y)[0, 1])

    ax.scatter(x, y, s=55, color="#2563EB", edgecolor="white", linewidth=0.8, zorder=3)
    x_line = np.linspace(3, 20, 50)
    ax.plot(x_line, slope * x_line + intercept, color="#DC2626", linestyle="--", linewidth=1.8)
    ax.set_title(f"Dataset {title}\nmean_y={y.mean():.2f}, r={r_val:.3f}", fontsize=10, fontweight="bold")
    ax.set_xlim(3, 20)
    ax.set_ylim(2, 14)

fig.suptitle("Anscombe's Quartet: Identical Summary Statistics, Completely Different Patterns", fontsize=12, fontweight="bold")
sns.despine(fig=fig)
fig.tight_layout()
fig.savefig("anscombe_quartet.png", dpi=200, bbox_inches="tight")
plt.close(fig)  # ការពារ Memory Leak ជានិច្ច!
print("Saved 'anscombe_quartet.png' successfully.")
```

---

### ៣.២ Systematic EDA Dashboard ជាមួយ Seaborn (Distribution, Log-Scale, Violin & Triangle Heatmap)

```python
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import seaborn as sns

# ១. បង្កើតទិន្នន័យអតិថិជន និងហានិភ័យកម្ចី (Credit Risk Dataset)
rng = np.random.default_rng(42)
N = 1_500
income = rng.lognormal(mean=8.0, sigma=0.75, size=N)
debt_ratio = np.clip(rng.beta(2, 5, size=N), 0.01, 0.99)
age = rng.integers(21, 65, size=N).astype(float)
credit_score = np.clip(720 - 220 * debt_ratio + 0.01 * income + rng.normal(0, 35, size=N), 300, 850)

logits = 3.2 * debt_ratio - 0.008 * credit_score + 3.0
defaulted = (rng.random(N) < (1.0 / (1.0 + np.exp(-logits)))).astype(int)

df = pd.DataFrame({
    "income": income,
    "log_income": np.log1p(income),
    "debt_ratio": debt_ratio,
    "age": age,
    "credit_score": credit_score,
    "defaulted": defaulted,
})

# ២. បោះពុម្ពរបាយការណ៍ Systematic EDA Audit
print("=== Systematic EDA Structural Audit ===")
print(f"Shape: {df.shape} | Duplicates: {df.duplicated().sum()}")
print(f"Target Class Balance (defaulted):\n{df['defaulted'].value_counts(normalize=True).mul(100).round(2).to_string()}\n")

# ៣. បង្កើត 2x2 EDA Diagnostic Dashboard ដោយផ្សំ Matplotlib OO API + Seaborn
sns.set_theme(style="whitegrid", palette="colorblind")
fig, axes = plt.subplots(2, 2, figsize=(13, 9))

# ផ្ទាំងទី ១៖ Raw Skewed Income vs Log-Transformed Income
sns.histplot(data=df, x="income", bins=40, kde=True, ax=axes[0, 0], color="#3B82F6")
axes[0, 0].set_title("1. Raw Income (Highly Right-Skewed -> Needs log1p)", fontweight="bold")

# ផ្ទាំងទី ២៖ Log-Income ប្រៀបធៀបតាម Target Class (defaulted)
sns.histplot(data=df, x="log_income", hue="defaulted", kde=True, stat="density", common_norm=False, ax=axes[0, 1])
axes[0, 1].set_title("2. log1p(Income) Density by Target Class", fontweight="bold")

# ផ្ទាំងទី ៣៖ Violin + Box Plot សម្រាប់ Credit Score តាមថ្នាក់ Defaulted
sns.violinplot(data=df, x="defaulted", y="credit_score", inner="box", ax=axes[1, 0])
axes[1, 0].set_title("3. Credit Score Distribution by Default Status", fontweight="bold")
axes[1, 0].set_xticks([0, 1])
axes[1, 0].set_xticklabels(["Paid (0)", "Defaulted (1)"])

# ផ្ទាំងទី ៤៖ Lower-Triangle Correlation Heatmap (លុបផ្នែកស្ទួនត្រីកោណលើ)
corr = df[["log_income", "debt_ratio", "age", "credit_score", "defaulted"]].corr()
upper_mask = np.triu(np.ones_like(corr, dtype=bool))
sns.heatmap(
    corr,
    mask=upper_mask,
    annot=True,
    fmt=".2f",
    cmap="RdBu_r",
    vmin=-1.0,
    vmax=1.0,
    center=0.0,
    square=True,
    linewidths=0.6,
    ax=axes[1, 1],
)
axes[1, 1].set_title("4. Feature Correlation Matrix (Lower Triangle)", fontweight="bold")

fig.suptitle("Systematic EDA Dashboard: Credit Risk Dataset", fontsize=14, fontweight="bold")
sns.despine(fig=fig)
fig.tight_layout()
fig.savefig("eda_dashboard.png", dpi=200, bbox_inches="tight")
plt.close(fig)
print("Saved 'eda_dashboard.png' successfully.")
```

---

### ៣.៣ ក្រាហ្វវិនិច្ឆ័យម៉ូដែល AI (ML Diagnostic Plots: Learning Curves, Confusion Matrix & ROC Curve)

```python
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import seaborn as sns
from sklearn.metrics import auc, confusion_matrix, roc_curve

rng = np.random.default_rng(42)

# ១. ទិន្នន័យសប្បនិម្មិតសម្រាប់ Training vs Validation Loss (បង្ហាញចំណុច Overfitting ត្រង់ Epoch 12)
epochs = np.arange(1, 26)
train_loss = 0.85 * np.exp(-0.18 * epochs) + 0.08 + rng.normal(0, 0.01, len(epochs))
val_loss = 0.85 * np.exp(-0.16 * epochs) + 0.14 + 0.0022 * np.maximum(epochs - 12, 0) ** 2

# ២. ទិន្នន័យគោលដៅពិត និងប្រូបាប៊ីលីតេទស្សន៍ទាយនៃម៉ូដែល Classification
y_true = rng.integers(0, 2, size=500)
y_prob = np.clip(np.where(y_true == 1, rng.normal(0.72, 0.22, 500), rng.normal(0.28, 0.22, 500)), 0.0, 1.0)
y_pred = (y_prob >= 0.5).astype(int)

cm = confusion_matrix(y_true, y_pred)
fpr, tpr, _ = roc_curve(y_true, y_prob)
roc_auc = auc(fpr, tpr)

# ៣. គូស 1x3 ML Diagnostic Figure
sns.set_theme(style="whitegrid")
fig, axes = plt.subplots(1, 3, figsize=(16, 4.8))

# ផ្ទាំង ១៖ Training vs Validation Loss Curve (ជាមួយ Annotation ចំណុច Best Epoch)
best_epoch = int(epochs[np.argmin(val_loss)])
best_val = float(np.min(val_loss))
axes[0].plot(epochs, train_loss, label="Train Loss", linewidth=2.2, color="#2563EB")
axes[0].plot(epochs, val_loss, label="Validation Loss", linewidth=2.2, color="#EA580C")
axes[0].axvline(best_epoch, color="gray", linestyle="--", alpha=0.8)
axes[0].annotate(
    f"Early Stop\n(Epoch {best_epoch})",
    xy=(best_epoch, best_val),
    xytext=(best_epoch + 3, best_val + 0.15),
    arrowprops={"arrowstyle": "->", "color": "black"},
    fontsize=9,
)
axes[0].set_title("1. Learning Curve (Overfitting Detection)", fontweight="bold")
axes[0].set_xlabel("Epoch")
axes[0].set_ylabel("Cross-Entropy Loss")
axes[0].legend()

# ផ្ទាំង ២៖ Confusion Matrix Heatmap
sns.heatmap(
    cm, annot=True, fmt="d", cmap="Blues", cbar=False,
    xticklabels=["Pred 0", "Pred 1"], yticklabels=["True 0", "True 1"],
    ax=axes[1],
)
axes[1].set_title("2. Confusion Matrix (Threshold = 0.5)", fontweight="bold")
axes[1].set_xlabel("Predicted Label")
axes[1].set_ylabel("True Label")

# ផ្ទាំង ៣៖ ROC Curve + Diagonal Random Baseline
axes[2].plot(fpr, tpr, color="#16A34A", linewidth=2.2, label=f"Model (AUC = {roc_auc:.3f})")
axes[2].plot([0, 1], [0, 1], color="gray", linestyle="--", label="Random Guess (AUC = 0.500)")
axes[2].set_title("3. ROC Curve", fontweight="bold")
axes[2].set_xlabel("False Positive Rate (FPR)")
axes[2].set_ylabel("True Positive Rate (TPR)")
axes[2].legend(loc="lower right")

fig.tight_layout()
fig.savefig("ml_diagnostics.png", dpi=200, bbox_inches="tight")
plt.close(fig)
print(f"Saved 'ml_diagnostics.png' | Best Epoch: {best_epoch} | ROC-AUC: {roc_auc:.3f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Anscombe's Quartet** បង្ហាញថា តួលេខស្ថិតិសង្ខេបតែមួយមុខមិនគ្រប់គ្រាន់ទេ វិស្វករត្រូវតែធ្វើ **Systematic EDA** និងគូសក្រាហ្វដើម្បីមើលឃើញលំនាំមិនមែនលីនែអ៊ែរ, Outliers, Class Imbalance និង Data Drift។
* ត្រូវប្រើ **Matplotlib Object-Oriented API (`fig, ax = plt.subplots(...)`)** រួមជាមួយ **Seaborn (`ax=ax`)** ជានិច្ចសម្រាប់កូដ Modular, Multi-Panel Figures និងហៅ **`plt.close(fig)`** ដើម្បីការពារ Memory Leak។
* គោរពគោលការណ៍រចនាក្រាហ្វវិទ្យាសាស្ត្រ៖ **Colorblind-Safe Palettes** (`viridis`, `RdBu_r`), អ័ក្ស Y ចាប់ផ្តើមពី $0$ សម្រាប់ Bar Chart, ដោះស្រាយ Overplotting ដោយ `alpha`/`hexbin` និងគូស **ML Diagnostic Plots** (Learning Curves, Confusion Matrix, ROC) ដើម្បីវិភាគម៉ូដែល AI។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. តើមេរៀនដ៏សំខាន់បំផុតពី **Anscombe's Quartet** សម្រាប់វិស្វករ Machine Learning គឺជាអ្វី?
2. ប្រៀបធៀប **Histogram + KDE**, **Box Plot** និង **Violin Plot**។ ក្នុងករណីដែលទិន្នន័យមួយមានកំពូល $2$ (**Bimodal Distribution**) តើក្រាហ្វមួយណាក្នុងចំណោម Box Plot និង Violin Plot ដែលអាចមើលឃើញកំពូលទាំង $2$ នោះបានច្បាស់ ហើយហេតុអ្វី?
3. ហេតុអ្វីបានជាការប្រើ **`sns.histplot(..., hue="is_fraud", stat="density", common_norm=False)`** ល្អជាងការប្រើ `stat="count"` ធម្មតានៅពេលវិភាគទិន្នន័យ **Imbalanced Dataset** (ឧ. Fraud $1\%$ ធៀបនឹង Normal $99\%$)?
4. ហេតុអ្វីបានជានៅក្នុង Correlation Heatmap យើងគួរប្រើ Diverging Colormap (`cmap="RdBu_r"`) ជាមួយ `vmin=-1, vmax=1, center=0` និងបំបាំងត្រីកោណលើ (`mask=np.triu(...)`)?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Matplotlib Memory Leak ក្នុង Batch Script / Production Pipeline)៖** វិស្វករម្នាក់សរសេររង្វិលជុំបង្កើត និងរក្សាទុកក្រាហ្វ EDA ចំនួន $500$ ផ្ទាំងសម្រាប់ Features ទាំង $500$ នៃគម្រោង ប៉ុន្តែក្រោយរត់ដល់ក្រាហ្វទី $200$ កម្មវិធីលោត `RuntimeWarning: More than 20 figures have been opened` ហើយម៉ាស៊ីនមេគាំងអស់ RAM (OOM)៖

```python
import matplotlib.pyplot as plt
import numpy as np

for i in range(500):
    fig, ax = plt.subplots()
    ax.hist(np.random.randn(10_000), bins=30)
    fig.savefig(f"feature_{i}.png")
    # ភ្លេចបិទ Figure!
```

* **សំណួរ៖** ហេតុអ្វីបានជា Matplotlib មិនលុប `fig` ចេញពី RAM ដោយស្វ័យប្រវត្តិក្រោយចប់ជុំនីមួយៗ? តើត្រូវបន្ថែមបន្ទាត់កូដអ្វីដើម្បីដោះស្រាយ Memory Leak នេះ?

**ករណីទី ២ (Overplotting & Misleading Bar Chart)៖** និស្សិតម្នាក់គូស Scatter Plot លើទិន្នន័យ $100,000$ ចំណុចដោយប្រើ `ax.scatter(x, y)` (Default `alpha=1.0`) ធ្វើឱ្យក្រាហ្វមើលឃើញតែដុំពណ៌ខៀវក្រាស់មើលមិនដឹងតំបន់ណាមានដង់ស៊ីតេខ្ពស់។ ទន្ទឹមនឹងនេះ គាត់គូស Bar Chart ប្រៀបធៀប Accuracy នៃ Model A (`91.0%`) និង Model B (`92.0%`) ដោយកំណត់ `ax.set_ylim(90.5, 92.5)` ធ្វើឱ្យ Model B មើលទៅហាក់ដូចខ្ពស់ជាង Model A ដល់ $3$ ដង!

* **សំណួរ៖** តើត្រូវកែសម្រួលបច្ចេកទេសគូសក្រាហ្វទាំងពីរនេះយ៉ាងដូចម្តេចដើម្បីឱ្យមានភាពស្មោះត្រង់ និងច្បាស់លាស់តាមស្តង់ដារវិទ្យាសាស្ត្រ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការវិភាគ Overplotting ដោយ `ax.hexbin` លើទិន្នន័យ $100,000$ ចំណុច)៖**
   * បង្កើតទិន្នន័យ $2\text{D}$ ចំនួន $100,000$ ចំណុច ដែលកើតពីការផ្សំរបាយ Gaussian ចំនួន $2$ ក្រុម (Bimodal Clusters)។
   * បង្កើតក្រាហ្វ $1 \times 2$ (`fig, axes = plt.subplots(1, 2, figsize=(11, 4.5))`)៖ ផ្ទាំងឆ្វេងគូស `scatter` ធម្មតា (ដើម្បីឃើញបញ្ហា Overplotting) និងផ្ទាំងស្តាំគូស **`axes[1].hexbin(x, y, gridsize=40, cmap="viridis", mincnt=1)`** បូក `fig.colorbar(...)` រួចរក្សាទុកជា `overplotting_vs_hexbin.png`។
2. **លំហាត់ទី ២ (Covariate Shift / Data Drift Diagnostic Plot: Train vs. Production)៖**
   * បង្កើតជួរឈរ `age` និង `amount` សម្រាប់ Training Set ($N=2000$) និង Production Set ($N=2000$) ដោយឱ្យ `age` មានរបាយដូចគ្នា (No Drift) ប៉ុន្តែ `amount` ក្នុង Production កើនឡើងខ្ពស់ជាង Training Set (Data Drift ពិតប្រាកដ)។
   * សរសេរអនុគមន៍ `plot_drift_comparison(train_df, prod_df, cols, out_path)` ដែលគូស **Overlaid KDE Plots** (`Train` vs `Production`) សម្រាប់ជួរឈរនីមួយៗ ព្រមទាំងគណនា និងបង្ហាញ **KS-Test Statistic និង $p$-value (`scipy.stats.ks_2samp`)** នៅលើចំណងជើងក្រាហ្វនីមួយៗ!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **មេរៀនពី Anscombe's Quartet៖** ស្ថិតិសង្ខេប ($1\text{D}$ summary numbers ដូចជា Mean, Std, Pearson $r$) បំផ្លាញព័ត៌មានរចនាសម្ព័ន្ធធរណីមាត្រនៃទិន្នន័យ។ វិស្វករ ML ត្រូវតែគូសក្រាហ្វមើលទិន្នន័យជានិច្ចដើម្បីរកឃើញទំនាក់ទំនងមិនមែនលីនែអ៊ែរ, Outliers និង High-Leverage Points។
2. **Violin Plot** (និង Histogram + KDE) អាចមើលឃើញកំពូលទាំង $2$ នៃ Bimodal Distribution បានយ៉ាងច្បាស់ព្រោះវាគូសខ្សែកោងដង់ស៊ីតេ KDE ទាំងសងខាង។ ចំណែក **Box Plot** បង្ហាញតែ $Q_1, Q_2, Q_3$ និង Whiskers ដូច្នេះវា **លាក់បាំង** រូបរាង Bimodal ទាំងស្រុង!
3. ក្នុង Imbalanced Dataset ($99\%$ Normal vs $1\%$ Fraud), ប្រសិនបើប្រើ `stat="count"` របារនៃថ្នាក់ Fraud នឹងទាបជាប់បាតក្រាហ្វមើលស្ទើរមិនឃើញ។ ការប្រើ **`stat="density", common_norm=False`** ធ្វើណម៉ាល់ផ្ទៃក្រឡាក្រោមខ្សែកោងនៃថ្នាក់នីមួយៗឱ្យស្មើ $1$ ដាច់ដោយឡែកពីគ្នា ធ្វើឱ្យយើងងាយប្រៀបធៀបរូបរាងរបាយរវាង Fraud និង Normal ដោយស្មើភាព។
4. `cmap="RdBu_r"` ជាមួយ `vmin=-1, vmax=1, center=0` ធានាថា $r = 0$ តែងតែជាពណ៌ស/កណ្តាល ហើយកូរ៉េឡាស្យុងវិជ្ជមាន ($+1$) និងអវិជ្ជមាន ($-1$) មានពណ៌ផ្ទុយគ្នាច្បាស់លាស់។ ការបំបាំងត្រីកោណលើលុបបំបាត់ព័ត៌មានស្ទួន (ព្រោះ Correlation Matrix ស៊ីមេទ្រី) និងបង្កើន Data-Ink Ratio។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Memory Leak)៖** Matplotlib រក្សាទុក Reference ទៅគ្រប់ Figures ដែលបានបង្កើតតាម `plt.subplots()` នៅក្នុង Internal Figure Manager របស់វា ដូច្នេះ Python Garbage Collector មិនអាចលុបវាចេញពី RAM បានទេ។ ត្រូវបន្ថែម **`plt.close(fig)`** ភ្លាមៗបន្ទាប់ពី `fig.savefig(...)`។
2. **ករណីទី ២ (Overplotting & Truncated Y-Axis)៖**
   * សម្រាប់ $100,000$ ចំណុច៖ ប្រើ **`ax.hexbin(x, y, gridsize=40, cmap="viridis")`** ឬ `sns.kdeplot` ឬបន្ថយ `alpha=0.05, s=2`។
   * សម្រាប់ Bar Chart Accuracy៖ ត្រូវកំណត់ `ax.set_ylim(0, 100)` (ចាប់ផ្តើមពី $0$) និងដាក់តម្លៃលេខលើក្បាលរបារនីមួយៗ ឬប្រើ **Dot Plot / Point Plot** ប្រសិនបើចង់ពង្រីកមើលភាពខុសគ្នាតូចតាចជុំវិញ $90\%$–$93\%$។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import seaborn as sns
from scipy import stats

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Overplotting Scatter vs Hexbin (100,000 points) ---
c1 = rng.normal(loc=[-1.5, -1.0], scale=[0.9, 0.9], size=(60_000, 2))
c2 = rng.normal(loc=[1.5, 1.2], scale=[0.7, 0.7], size=(40_000, 2))
pts = np.vstack([c1, c2])

fig, axes = plt.subplots(1, 2, figsize=(11, 4.5), sharex=True, sharey=True)
axes[0].scatter(pts[:, 0], pts[:, 1], color="#2563EB")
axes[0].set_title("Naive Scatter (Severe Overplotting)", fontweight="bold")

hb = axes[1].hexbin(pts[:, 0], pts[:, 1], gridsize=40, cmap="viridis", mincnt=1)
axes[1].set_title("Hexbin Density Plot (Clear Bimodal Clusters)", fontweight="bold")
fig.colorbar(hb, ax=axes[1], label="Point Count")

fig.tight_layout()
fig.savefig("overplotting_vs_hexbin.png", dpi=200, bbox_inches="tight")
plt.close(fig)
print("Lab 1 -> Saved 'overplotting_vs_hexbin.png'")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Covariate Shift / Data Drift Diagnostic Plot ---
def plot_drift_comparison(
    train_df: pd.DataFrame,
    prod_df: pd.DataFrame,
    cols: list[str],
    out_path: str = "data_drift_report.png",
) -> None:
    sns.set_theme(style="whitegrid")
    fig, axes = plt.subplots(1, len(cols), figsize=(6 * len(cols), 4.5))
    if len(cols) == 1:
        axes = [axes]

    for ax, col in zip(axes, cols):
        ks_stat, p_val = stats.ks_2samp(train_df[col], prod_df[col])
        drift_flag = "DRIFT DETECTED!" if p_val < 0.01 else "Stable (No Drift)"

        sns.kdeplot(train_df[col], label="Train", fill=True, alpha=0.35, linewidth=2, ax=ax)
        sns.kdeplot(prod_df[col], label="Production", fill=True, alpha=0.35, linewidth=2, ax=ax)
        ax.set_title(f"Feature: {col}\nKS={ks_stat:.3f}, p={p_val:.2e} ({drift_flag})", fontweight="bold")
        ax.legend()

    sns.despine(fig=fig)
    fig.tight_layout()
    fig.savefig(out_path, dpi=200, bbox_inches="tight")
    plt.close(fig)
    print(f"Lab 2 -> Saved '{out_path}'")

train_data = pd.DataFrame({
    "age": rng.normal(35.0, 8.0, size=2000),
    "amount": rng.lognormal(4.0, 0.5, size=2000),
})
prod_data = pd.DataFrame({
    "age": rng.normal(35.1, 8.0, size=2000),        # គ្មាន Drift
    "amount": rng.lognormal(4.45, 0.55, size=2000), # មាន Covariate Shift / Drift!
})

plot_drift_comparison(train_data, prod_data, cols=["age", "amount"])
```