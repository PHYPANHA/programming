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

# ផ្នែកទី ៣៖ Machine Learning ក្លាស៊ីក (១០០ ម៉ោង)

## ជំពូកទី ៩៖ ការរៀនគ្មានអ្នកណែនាំ៖ Clustering, Dimensionality Reduction និង Anomaly Detection (៣០ ម៉ោង)

### មេរៀនទី ៩.៤៖ ការរកឃើញភាពមិនប្រក្រតី៖ Isolation Forest, Local Outlier Factor (LOF) និង One-Class SVM

*(Anomaly Detection: Isolation Forest, Local Outlier Factor — LOF, and One-Class SVM)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn** (`IsolationForest`, `LocalOutlierFactor`, `OneClassSVM`), **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **បែងចែកប្រភេទនៃភាពមិនប្រក្រតី (Point, Contextual, Collective Anomalies)** និងភាពខុសគ្នាស្នូលរវាង **Outlier Detection (Unsupervised)** និង **Novelty Detection (Semi-Supervised)** ក្នុងប្រព័ន្ធ AI ពិតប្រាកដ។
2. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Isolation Forest** (គោលការណ៍ *"Few and Different"*, Average Path Length $\mathbb{E}[h(\mathbf{x})]$, Anomaly Score $s(\mathbf{x}, n) = 2^{-\mathbb{E}[h(\mathbf{x})]/c(n)}$ និងតួនាទីនៃ Subsampling $\psi = 256$ ក្នុងការដោះស្រាយបញ្ហា Swamping & Masking)។
3. **ពន្យល់ពីគោលការណ៍ Local Density នៃ Local Outlier Factor (LOF)** ($\text{reach-dist}_k$, $\text{LRD}_k$, $\text{LOF}_k \gg 1$) សម្រាប់ចាប់ **Local Anomalies** និង **One-Class SVM** (RBF Kernel Boundary & Hyperparameter $\nu$) សម្រាប់ **Novelty Detection**។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`IsolationForest`, `LocalOutlierFactor`, `OneClassSVM`)** ដោយគ្រប់គ្រងអនុសញ្ញាសញ្ញា (`-1` vs `+1` និងការដាក់សញ្ញាដកលើ `decision_function`) និងវាយតម្លៃប្រសិទ្ធភាពតាម **PR-AUC** និង **Precision@k**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងប្រព័ន្ធសុវត្ថិភាពព័ត៌មាន (Cybersecurity Intrusion Detection), ប្រតិបត្តិការធនាគារ (Zero-Day Fraud), ការតាមដានម៉ាស៊ីនរោងចក្រ (Predictive Maintenance) និងការត្រួតពិនិត្យ **AI Agent / LLM Prompt Injection** យើងជារឿយៗ **គ្មានស្លាកគំរូក្លែងបន្លំគ្រប់គ្រាន់ទេ** ឬការវាយប្រហារថ្មីៗមានលំនាំប្លែកពីអ្វីដែលធ្លាប់កើតមានពីមុន! **Anomaly Detection (ការរកឃើញភាពមិនប្រក្រតី)** រៀនស្គាល់លំនាំនៃទិន្នន័យធម្មតា (Inliers) ដើម្បីចាប់យកចំណុចដែលខុសប្រក្រតីខ្លាំង (Outliers / Anomalies)។

### ២.១ ប្រភេទនៃ Anomalies និង Outlier Detection ធៀបនឹង Novelty Detection

#### ១. ប្រភេទទាំង ៣ នៃភាពមិនប្រក្រតី
1. **Point (Global) Anomalies៖** ចំណុចទោលដែលឃ្លាតឆ្ងាយពីទិន្នន័យទាំងមូល (ឧ. ការចាយកាតធនាគារ $\$25,000$ ខណៈធម្មតាចាយ $\$20$–$\$200$)។
2. **Contextual (Conditional) Anomalies៖** តម្លៃដែលមើលទៅធម្មតាជាទូទៅ ប៉ុន្តែមិនប្រក្រតីក្នុង **បរិបទជាក់លាក់** (ឧ. សីតុណ្ហភាព $28^\circ\text{C}$ នៅម៉ោង ២ ទៀបភ្លឺក្នុងរដូវរងា, ឬប្រតិបត្តិការចេញពីប្រទេសផ្សេងនៅម៉ោង ៣ ទៀបភ្លឺ)។
3. **Collective Anomalies៖** ក្រុមនៃចំណុចជាប់ៗគ្នាដែលមើលមួយៗធម្មតា ប៉ុន្តែលំនាំរួមគ្នាមិនប្រក្រតី (ឧ. ការបាញ់ API Request ដដែលៗ $500$ ដងក្នុង $1$ វិនាទី — DDoS Attack)។

#### ២. Outlier Detection ធៀបនឹង Novelty Detection (សំខាន់ខ្លាំងក្នុង Scikit-Learn!)
* **Outlier Detection (Unsupervised)៖** សំណុំទិន្នន័យហ្វឹកហាត់ (`X_train`) **មានលាយឡំ Anomalies រួចស្រាប់** (កំណត់សមាមាត្រប្រហាក់ប្រហែលតាមប៉ារ៉ាម៉ែត្រ `contamination` ឧ. `0.02` = $2\%$)។ គោលដៅគឺចម្រាញ់ចាប់ Anomalies ចេញពីទិន្នន័យនោះ។
* **Novelty Detection (Semi-Supervised)៖** សំណុំទិន្នន័យហ្វឹកហាត់ (`X_train`) **ស្អាត $100\%$ (មានតែទិន្នន័យធម្មតាសុទ្ធ — Clean Inliers)**។ ម៉ូដែលរៀនព្រំដែននៃទិន្នន័យធម្មតា រួចពិនិត្យថាទិន្នន័យថ្មី (`X_new`) ជាទិន្នន័យធម្មតា ឬជាភាពមិនប្រក្រតីថ្មី (**Novelty**)!

---

### ២.២ Isolation Forest (Liu et al., 2008) — ស្តង់ដារឧស្សាហកម្មលេខ ១

ខុសពីវិធីចាស់ៗដែលព្យាយាមគណនាចម្ងាយ ឬដង់ស៊ីតេនៃចំណុចធម្មតាជាមុន, **Isolation Forest** ផ្អែកលើគោលការណ៍ដ៏ឆ្លាតវៃថា៖ **Anomalies មានចំនួនតិច និងមានតម្លៃខុសគេ ("Few and Different") ដូច្នេះវាងាយស្រួលត្រូវបានកាត់ផ្តាច់ (Isolate) ឱ្យនៅតែឯងជាងចំណុចធម្មតា!**

```
  [ចំណុចធម្មតា x_norm (នៅក្នុងចង្កោមណែន)]      [ចំណុចមិនប្រក្រតី x_anom (នៅដាច់ឆ្ងាយ)]
     ត្រូវការកាត់ Random Splits ច្រើនដង!            ត្រូវការកាត់ Random Splits តែ 1-2 ដង!
     ==> Path Length វែង: h(x_norm) = 9             ==> Path Length ខ្លី: h(x_anom) = 2
```

#### ១. ដំណើរការគណិតវិទ្យា និង Anomaly Score $s(\mathbf{x}, n)$
1. **ការសាងសង់ Isolation Trees (`iTrees` ចំនួន $t$ ដើម, ឧ. $t = 100$–$300$)៖**
   * សម្រាប់ដើមឈើនីមួយៗ ទាញសំណាករងចៃដន្យទំហំតូច $\psi$ (`max_samples = 256` ជាលំនាំដើម!)។
   * នៅរាល់ថ្នាំងបំបែក **ជ្រើសរើស Feature $j$ ដោយចៃដន្យ** និង **ជ្រើសរើស Threshold $p \sim \mathcal{U}(\min x_j, \max x_j)$ ដោយចៃដន្យ** ដើម្បីកាត់ទិន្នន័យរហូតដល់ចំណុចនីមួយៗនៅតែឯងក្នុងស្លឹក (ឬដល់ជម្រៅអតិបរមា $\lceil \log_2 \psi \rceil$)។
2. **ការគណនា Anomaly Score៖**
   តាង $\mathbb{E}[h(\mathbf{x})]$ ជាប្រវែងផ្លូវមធ្យម (Average Path Length) ពី Root ទៅ Leaf នៃចំណុច $\mathbf{x}$ ឆ្លងកាត់គ្រប់ដើមឈើទាំង $t$ និង $c(\psi)$ ជាប្រវែងផ្លូវមធ្យមទ្រឹស្តីនៃ Binary Search Tree ទំហំ $\psi$៖
   $$c(\psi) = 2H(\psi - 1) - \frac{2(\psi - 1)}{\psi}, \qquad \text{ដែល } H(i) \approx \ln(i) + 0.57721566 \text{ (Harmonic Number)}$$
   ពិន្ទុ Anomaly Score ត្រូវបានធ្វើណម៉ាល់ក្នុងចន្លោះ $(0, 1]$៖
   $$s(\mathbf{x}, \psi) = 2^{-\frac{\mathbb{E}[h(\mathbf{x})]}{c(\psi)}}$$
   * បើ $\mathbb{E}[h(\mathbf{x})] \ll c(\psi)$ (ផ្លូវខ្លីខ្លាំង) $\implies s \to \mathbf{1.0}$ (**ច្បាស់ជា Anomaly!**)
   * បើ $\mathbb{E}[h(\mathbf{x})] \gg c(\psi)$ (ផ្លូវវែង) $\implies s < \mathbf{0.5}$ (**ចំណុចធម្មតា / Inlier**)
   * បើគ្រប់ចំណុចទាំងអស់មាន $s \approx 0.5$ $\implies$ ទិន្នន័យគ្មាន Anomaly ច្បាស់លាស់ទេ។

* **ហេតុអ្វី Subsampling តូច (`max_samples = 256`) ល្អជាងការប្រើទិន្នន័យទាំងអស់ ($N = 100,000$)?**
  1. **ល្បឿនលឿនបំផុត៖** ភាពស្មុគស្មាញហ្វឹកហាត់គឺ $O(t \cdot \psi \log \psi)$ (ថេរមិនកើនតាម $N$!) និង Inference ត្រឹម $O(t \log \psi)$។
  2. **ដោះស្រាយបញ្ហា Swamping & Masking៖** ការទាញសំណាកតូច $\psi = 256$ កាត់បន្ថយចំនួនចំណុចធម្មតាដែលរុំជិត Anomaly (Swamping) និងបំបែកក្រុម Outliers ដែលប្រមូលផ្តុំគ្នា (Masking) ឱ្យកាន់តែងាយ Isolate!
  3. **Scale-Invariant (មិនត្រូវការ `StandardScaler`)** និងដំណើរការល្អក្នុងវិមាត្រខ្ពស់។

---

### ២.៣ Local Outlier Factor (LOF — Breunig et al., 2000)

**ដែនកំណត់នៃ Isolation Forest និង Global Methods៖** ស្រមៃថាសំណុំទិន្នន័យមានចង្កោម $C_1$ ណែនខ្លាំង ($\sigma = 0.2$) និងចង្កោម $C_2$ រង្វើលខ្លាំង ($\sigma = 2.0$)។ ចំណុច $\mathbf{p}$ ដែលនៅចម្ងាយ $1.0$ ពីចង្កោមណែន $C_1$ គឺជា **Local Outlier** យ៉ាងច្បាស់ ប៉ុន្តែវាមានដង់ស៊ីតេខ្ពស់ជាងចំណុចធម្មតាក្នុងចង្កោមរង្វើល $C_2$ ទៅទៀត! វិធី Global នឹងខកខានចាប់ $\mathbf{p}$។

**Local Outlier Factor (LOF)** ដោះស្រាយបញ្ហានេះដោយប្រៀបធៀប **ដង់ស៊ីតេក្នុងតំបន់ (Local Density)** នៃចំណុច $\mathbf{x}$ ធៀបនឹងដង់ស៊ីតេក្នុងតំបន់នៃ **អ្នកជិតខាងទាំង $k$ ($N_k(\mathbf{x})$)** របស់វា៖

1. **Reachability Distance (ធ្វើឱ្យចម្ងាយរលូន)៖** $\text{reach-dist}_k(\mathbf{x}, \mathbf{o}) = \max\big(k\text{-dist}(\mathbf{o}), \; d(\mathbf{x}, \mathbf{o})\big)$
2. **Local Reachability Density (LRD — ច្រាសនឹងចម្ងាយមធ្យមទៅអ្នកជិតខាង)៖**
   $$\text{LRD}_k(\mathbf{x}) = \left( \frac{1}{\vert N_k(\mathbf{x}) \vert} \sum_{\mathbf{o} \in N_k(\mathbf{x})} \text{reach-dist}_k(\mathbf{x}, \mathbf{o}) \right)^{-1}$$
3. **Local Outlier Factor (LOF Score)៖** សមាមាត្រមធ្យមរវាងដង់ស៊ីតេអ្នកជិតខាង និងដង់ស៊ីតេខ្លួនឯង៖
   $$\text{LOF}_k(\mathbf{x}) = \frac{1}{\vert N_k(\mathbf{x}) \vert} \sum_{\mathbf{o} \in N_k(\mathbf{x})} \frac{\text{LRD}_k(\mathbf{o})}{\text{LRD}_k(\mathbf{x})}$$
   * $\text{LOF}_k(\mathbf{x}) \approx 1$៖ ដង់ស៊ីតេប្រហាក់ប្រហែលអ្នកជិតខាង $\implies$ **ចំណុចធម្មតា (Inlier)**។
   * $\text{LOF}_k(\mathbf{x}) \gg 1$ (ឧ. $> 1.5$–$2.0$)៖ ដង់ស៊ីតេទាបជាងអ្នកជិតខាងឆ្ងាយ $\implies$ **Local Outlier!**

* **ចំណាំបច្ចេកទេសសំខាន់ក្នុង Scikit-Learn៖**
  * LOF ផ្អែកលើចម្ងាយ kNN ដូច្នេះ **ត្រូវតែប្រើ `StandardScaler()` ជាកំហិត!**
  * តាមលំនាំដើម `LocalOutlierFactor(novelty=False)` ប្រើសម្រាប់តែ Outlier Detection (មានតែ `.fit_predict(X)` **គ្មាន `.predict(X_new)`** ទេ!)។ ដើម្បីទស្សន៍ទាយលើទិន្នន័យថ្មី ត្រូវកំណត់ **`novelty=True`** ហើយ `fit()` តែលើទិន្នន័យធម្មតាស្អាត!

---

### ២.៤ One-Class SVM (Schölkopf et al., 2001)

**One-Class SVM** គឺជាការពង្រីក SVM (មេរៀនទី ៧.៣) សម្រាប់ **Novelty Detection**។ ដោយប្រើ **RBF Kernel** វាបញ្ជូនទិន្នន័យធម្មតាទាំងអស់ទៅលំហវិមាត្រខ្ពស់ $\phi(\mathbf{x})$ រួចស្វែងរកប្លង់ Maximum-Margin ដែល **បំបែកទិន្នន័យធម្មតាឱ្យនៅឆ្ងាយបំផុតពីចំណុចគល់កូអរដោនេ ($\mathbf{0}$)** (ឬបង្កើតស្វ៊ែរតូចបំផុតព័ទ្ធជុំវិញទិន្នន័យធម្មតា — SVDD)។

* **Hyperparameters ស្នូលទាំង ២៖**
  * **`nu` ($\nu \in (0, 1]$, ឧ. `0.05`)៖** ជាព្រំដែនលើនៃភាគរយ Training Outliers ដែលអនុញ្ញាតឱ្យនៅក្រៅព្រំដែន និងជាព្រំដែនក្រោមនៃភាគរយ Support Vectors។
  * **`gamma` ($\gamma$)៖** កាំឥទ្ធិពលនៃ RBF Kernel ($\gamma$ ធំពេក $\implies$ ព្រំដែនរឹតត្បិតជ្រុលលើ Train / Overfitting, False Positives ខ្ពស់)។
* **ដែនកំណត់៖** ត្រូវការ **`StandardScaler()`** ជាកំហិត និងយឺតខ្លាំងលើទិន្នន័យធំ ($O(N^2)$–$O(N^3)$, មិនគួរប្រើពេល $N > 20,000$)។

---

### ២.៥ តារាងប្រៀបធៀប និងអនុសញ្ញាសញ្ញាដ៏សំខាន់ក្នុង Scikit-Learn

| លក្ខណៈវិនិច្ឆ័យ | Isolation Forest | Local Outlier Factor (LOF) | One-Class SVM |
| :--- | :---: | :---: | :---: |
| **គោលការណ៍ស្នូល** | Random Tree Isolation (Path Length) | Local Density Ratio (kNN) | Kernel Boundary ($\nu$-Margin) |
| **ត្រូវការ Feature Scaling?** | **ទេ (Scale-Invariant!)** | **ចាំបាច់បំផុត!** | **ចាំបាច់បំផុត!** |
| **ចាប់ Global Anomalies** | **ល្អបំផុត** | ល្អ | ល្អ |
| **ចាប់ Local Anomalies (ដង់ស៊ីតេខុសគ្នា)** | មធ្យម | **ល្អបំផុត** | មធ្យម |
| **ល្បឿនលើ $N = 500,000$** | **លឿនបំផុត ($O(t \psi \log \psi)$)** | យឺត ($O(N^2)$ ក្នុង $d$ ខ្ពស់) | យឺតខ្លាំង ($O(N^2)$–$O(N^3)$) |
| **ប្រសិទ្ធភាពក្នុង $d$ ខ្ពស់ ($d \ge 50$)** | **ល្អ** | ខ្សោយ (Curse of Dim.) | មធ្យម |
| **គាំទ្រ Novelty (`.predict(X_new)`)?** | **បាទ/ចាស** | ទាល់តែដាក់ `novelty=True` | **បាទ/ចាស (ល្អបំផុតលើ Clean Train)** |

> **ការព្រមានអំពីអនុសញ្ញាសញ្ញាក្នុង Scikit-Learn (កំហុសដែលវិស្វករច្រឡំញឹកញាប់បំផុត!)៖**
> 1. **`.predict(X)` / `.fit_predict(X)`៖** ត្រឡប់ **`-1` សម្រាប់ Anomaly (Outlier)** និង **`+1` សម្រាប់ Normal (Inlier)** (មិនមែន `1`/`0` ដូច Supervised Classification ទេ!)។
> 2. **`.decision_function(X)` / `.score_samples(X)`៖** តម្លៃ **កាន់តែទាប (អវិជ្ជមានខ្លាំង) = កាន់តែមិនប្រក្រតី (More Anomalous)**។ ដូច្នេះដើម្បីគណនា `roc_auc_score(y_is_anom, score)` ឬ `average_precision_score(y_is_anom, score)` ដែល `y_is_anom == 1` ជា Anomaly យើង **ត្រូវតែដាក់សញ្ញាដក (`-`) ពីមុខជានិច្ច៖**
>    ```python
>    anomaly_score = -model.decision_function(X)   # ឬ -model.negative_outlier_factor_ សម្រាប់ LOF(novelty=False)
>    ```

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការប្រៀបធៀប Isolation Forest, LOF និង One-Class SVM លើ Global + Local Anomalies

```python
import time
import numpy as np
from sklearn.datasets import make_blobs
from sklearn.ensemble import IsolationForest
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.neighbors import LocalOutlierFactor
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import OneClassSVM

# ១. បង្កើតទិន្នន័យធម្មតា ២ ចង្កោមដែលមានដង់ស៊ីតេខុសគ្នាខ្លាំង (Dense std=0.25 vs Sparse std=1.6)
rng = np.random.default_rng(42)
X_dense, _ = make_blobs(n_samples=600, centers=[[-4.0, -4.0]], cluster_std=0.25, random_state=42)
X_sparse, _ = make_blobs(n_samples=600, centers=[[4.0, 4.0]], cluster_std=1.60, random_state=42)

# បញ្ចូល Global Anomalies (20 ចំណុចឆ្ងាយដាច់គេ) + Local Anomalies (20 ចំណុចនៅជិតចង្កោមណែន X_dense!)
global_anoms = rng.uniform(low=[-11, 5], high=[-6, 10], size=(20, 2))
angles = rng.uniform(0, 2 * np.pi, size=20)
radii = rng.uniform(1.1, 1.5, size=20)
local_anoms = np.column_stack([-4.0 + radii * np.cos(angles), -4.0 + radii * np.sin(angles)])

X_all = np.vstack([X_dense, X_sparse, global_anoms, local_anoms])
# ស្លាកពិតប្រើសម្រាប់តែវាយតម្លៃប៉ុណ្ណោះ (Unsupervised Models មិនឃើញ y ទេ!): 1 = Anomaly, 0 = Normal
y_is_anom = np.array([0] * 1200 + [1] * 40)
y_is_local = np.array([0] * 1220 + [1] * 20)
contamination_rate = 40 / len(X_all)

# ២. ដំណើរការម៉ូដែលទាំង ៣ (កុំភ្លេច StandardScaler សម្រាប់ LOF & OneClassSVM និងដាក់សញ្ញាដក `-` លើ scores!)
X_scaled = StandardScaler().fit_transform(X_all)

# (ក) Isolation Forest (មិនត្រូវការ Scaling!)
t0 = time.perf_counter()
iso = IsolationForest(n_estimators=200, max_samples=256, contamination=contamination_rate, random_state=42)
iso.fit(X_all)
t_iso = (time.perf_counter() - t0) * 1000
scores_iso = -iso.decision_function(X_all)  # ដាក់សញ្ញាដក: កាន់តែខ្ពស់ => កាន់តែ Anomaly!

# (ខ) Local Outlier Factor (Unsupervised Outlier Detection: novelty=False)
t0 = time.perf_counter()
lof = LocalOutlierFactor(n_neighbors=25, contamination=contamination_rate, novelty=False)
lof.fit_predict(X_scaled)
t_lof = (time.perf_counter() - t0) * 1000
scores_lof = -lof.negative_outlier_factor_  # ដាក់សញ្ញាដក => ស្មើ LOF Score វិជ្ជមាន (>= 1)!

# (គ) One-Class SVM
t0 = time.perf_counter()
ocsvm = OneClassSVM(kernel="rbf", nu=contamination_rate, gamma="scale")
ocsvm.fit(X_scaled)
t_svm = (time.perf_counter() - t0) * 1000
scores_svm = -ocsvm.decision_function(X_scaled)

def precision_at_k(y_true: np.ndarray, anom_scores: np.ndarray, k: int = 40) -> float:
    top_k_idx = np.argsort(anom_scores)[::-1][:k]
    return float(np.mean(y_true[top_k_idx]))

print("=== Unsupervised Anomaly Detection Benchmark (1,200 Normal + 20 Global + 20 Local Anomalies) ===")
print(f"{'Model':20} | {'All ROC-AUC':>11} | {'All PR-AUC':>10} | {'Prec@40':>7} | {'Local PR-AUC':>12} | {'ms':>6}")
print("-" * 82)
for name, sc, ms in [
    ("Isolation Forest", scores_iso, t_iso),
    ("LOF (k=25)",       scores_lof, t_lof),
    ("One-Class SVM",    scores_svm, t_svm),
]:
    print(
        f"{name:20} | {roc_auc_score(y_is_anom, sc):11.4f} | "
        f"{average_precision_score(y_is_anom, sc):10.4f} | "
        f"{precision_at_k(y_is_anom, sc, k=40):7.3f} | "
        f"{average_precision_score(y_is_local, sc):12.4f} | {ms:6.1f}"
    )
```

* **ការសង្កេតដ៏សំខាន់៖** **LOF** ឈ្នះដាច់លើ **Local PR-AUC** ព្រោះវាប្រៀបធៀបដង់ស៊ីតេក្នុងតំបន់ជុំវិញចង្កោមណែន `X_dense`! ចំណែក **Isolation Forest** លឿន និងចាប់ Global Anomalies បានយ៉ាងល្អដោយមិនបាច់ Scaling។

---

### ៣.២ Semi-Supervised Novelty Detection Pipeline (`OneClassSVM` & `LOF(novelty=True)`)

ក្នុងប្រព័ន្ធតាមដាន API / Cybersecurity យើងច្រើនតែមានទិន្នន័យប្រវត្តិធម្មតាស្អាត (`X_clean_train`) រួចត្រូវរកមើលការវាយប្រហារថ្មីៗក្នុងទិន្នន័យផលិតកម្ម (`X_prod_test`)៖

```python
import numpy as np
from sklearn.ensemble import IsolationForest
from sklearn.metrics import average_precision_score, f1_score, roc_auc_score
from sklearn.neighbors import LocalOutlierFactor
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import OneClassSVM

rng = np.random.default_rng(42)

# ១. ទិន្នន័យហ្វឹកហាត់ស្អាត 100% (API Telemetry ធម្មតា: latency_ms, payload_kb, req_per_min)
X_clean_train = np.column_stack([
    rng.normal(120.0, 20.0, size=1_000),
    rng.normal(15.0, 3.5, size=1_000),
    rng.normal(30.0, 6.0, size=1_000),
])

# ២. ទិន្នន័យ Production Test: 400 ធម្មតា + 25 ការវាយប្រហារថ្មីៗ (Novelty / DDoS / Scraping)
X_test_norm = np.column_stack([
    rng.normal(120.0, 20.0, size=400),
    rng.normal(15.0, 3.5, size=400),
    rng.normal(30.0, 6.0, size=400),
])
X_test_attack = np.column_stack([
    rng.normal(450.0, 80.0, size=25),   # Latency ខ្ពស់ខុសធម្មតា
    rng.normal(95.0, 20.0, size=25),    # Payload ធំខុសធម្មតា
    rng.normal(140.0, 30.0, size=25),   # Request Rate ខ្ពស់ខុសធម្មតា
])
X_prod = np.vstack([X_test_norm, X_test_attack])
y_prod_is_attack = np.array([0] * 400 + [1] * 25)

# ៣. ហ្វឹកហាត់ Novelty Detectors តែលើ X_clean_train (Leak-Free Pipeline!)
novelty_models = {
    "IsolationForest (Novelty)": IsolationForest(n_estimators=200, contamination=0.02, random_state=42),
    "LOF (novelty=True)":        Pipeline([("sc", StandardScaler()), ("det", LocalOutlierFactor(n_neighbors=20, novelty=True, contamination=0.02))]),
    "One-Class SVM (nu=0.02)":   Pipeline([("sc", StandardScaler()), ("det", OneClassSVM(kernel="rbf", nu=0.02, gamma="scale"))]),
}

print("=== Semi-Supervised Novelty Detection (Trained ONLY on Clean API Telemetry) ===")
for name, det in novelty_models.items():
    det.fit(X_clean_train)
    # បម្លែងស្លាក Scikit-Learn (-1 = Anomaly, +1 = Normal) -> Binary (1 = Attack, 0 = Normal)
    raw_preds = det.predict(X_prod)
    pred_attack = (raw_preds == -1).astype(int)
    anom_scores = -det.decision_function(X_prod)
    print(
        f"  {name:26} | ROC-AUC: {roc_auc_score(y_prod_is_attack, anom_scores):.4f} | "
        f"PR-AUC: {average_precision_score(y_prod_is_attack, anom_scores):.4f} | "
        f"F1: {f1_score(y_prod_is_attack, pred_attack):.4f}"
    )
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Outlier Detection** ស្វែងរកភាពមិនប្រក្រតីក្នុងទិន្នន័យដែលមានការលាយឡំស្រាប់ ចំណែក **Novelty Detection** ហ្វឹកហាត់តែលើទិន្នន័យធម្មតាស្អាតដើម្បីចាប់ភាពមិនប្រក្រតីថ្មីៗ។
* **Isolation Forest** កាត់ផ្តាច់ចំណុចមិនប្រក្រតីតាម Random Splits ក្នុងផ្លូវខ្លី ($\mathbb{E}[h(\mathbf{x})] \ll c(\psi)$), **Scale-Invariant**, លឿនបំផុតលើ $N$ ធំ និងប្រើ Subsampling $\psi = 256$ ដើម្បីដោះស្រាយ Swamping/Masking។
* **LOF** ប្រៀបធៀប Local Density ជាមួយអ្នកជិតខាងទាំង $k$ ធ្វើឱ្យវាឈ្នះដាច់លើ **Local Anomalies** (ចង្កោមដង់ស៊ីតេខុសគ្នា) ប៉ុន្តែត្រូវការ `StandardScaler` និង `novelty=True` ដើម្បីហៅ `.predict(X_new)`។
* **One-Class SVM** សមស្របសម្រាប់ Semi-Supervised Novelty Detection លើទិន្នន័យតូច–មធ្យម ($N < 20,000$) និងត្រូវការ `StandardScaler` ជាកំហិត។
* **ច្បាប់សញ្ញាក្នុង Scikit-Learn៖** `.predict()` ត្រឡប់ **`-1` = Anomaly** / **`+1` = Normal** ហើយត្រូវប្រើ **`-decision_function(X)`** ដើម្បីគណនា `roc_auc_score` / `average_precision_score`!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ក្នុងក្បួនដោះស្រាយ **Isolation Forest** ឧបមាថាទំហំ Subsample គឺ $\psi = 256$ ដែលផ្តល់ $c(256) \approx 10.24$៖
   * ក) គណនាដោយដៃនូវ Anomaly Score $s(\mathbf{x}, 256) = 2^{-\mathbb{E}[h(\mathbf{x})]/c(256)}$ សម្រាប់ចំណុច $2$៖ ចំណុច $A$ មានប្រវែងផ្លូវមធ្យម $\mathbb{E}[h(A)] = 2.0$ និងចំណុច $B$ មាន $\mathbb{E}[h(B)] = 15.0$។
   * ខ) តើចំណុចណាជា Anomaly និងចំណុចណាជាចំណុចធម្មតា?
2. ពន្យល់ពីបញ្ហា **Swamping** និង **Masking** ក្នុង Anomaly Detection និងមូលហេតុដែលការប្រើ Subsample ទំហំតូច (`max_samples=256`) ក្នុង Isolation Forest ជួយដោះស្រាយបញ្ហាទាំងពីរនេះ។
3. ហេតុអ្វីបានជា **Local Outlier Factor (LOF)** អាចចាប់យក **Local Anomalies** ដែលនៅជិតចង្កោមណែនបានល្អជាង Isolation Forest ឬ Global Z-Score? តើតម្លៃ $\text{LOF}_k(\mathbf{x}) \approx 1.0$ ធៀបនឹង $\text{LOF}_k(\mathbf{x}) = 4.5$ មានអត្ថន័យយ៉ាងដូចម្តេច?
4. ពន្យល់ពីអត្ថន័យនៃប៉ារ៉ាម៉ែត្រ **`nu` ($\nu$)** ក្នុង `OneClassSVM`។ ប្រសិនបើអ្នកដឹងថាទិន្នន័យហ្វឹកហាត់របស់អ្នកស្អាតស្ទើរ $100\%$ (អាចមាន Noise ត្រឹម $1\%$) តើអ្នកគួរកំណត់ `nu = 0.01` ឬ `nu = 0.50`? ហេតុអ្វី?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`ROC-AUC = 0.03` — សញ្ញាបញ្ច្រាសនៃ `decision_function` ក្នុង Scikit-Learn!)៖** និស្សិតម្នាក់ហ្វឹកហាត់ `IsolationForest` លើទិន្នន័យ Fraud ដែលមានស្លាក `y_is_fraud` (`1` = Fraud, `0` = Normal) រួចគណនា `roc_auc_score(y_is_fraud, iso.decision_function(X))` ហើយភ្ញាក់ផ្អើលពេលឃើញ **`ROC-AUC = 0.035`** (ទាបជាង Random Guess `0.50` ឆ្ងាយ!)៖

```python
iso = IsolationForest(random_state=42).fit(X)
auc_wrong = roc_auc_score(y_is_fraud, iso.decision_function(X))  # 0.035 !
```

* **សំណួរ៖** ហេតុអ្វីបានជា `auc_wrong` ចេញ `0.035` ទាំងដែលការពិតម៉ូដែលចាប់ Fraud បានល្អឥតខ្ចោះ ($\text{ROC-AUC} = 1 - 0.035 = 0.965$)? ចូរកែបន្ទាត់កូដនេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (`AttributeError` ពេលហៅ `.predict(X_test)` លើ `LocalOutlierFactor`)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `lof = LocalOutlierFactor(n_neighbors=20).fit(X_clean_train)` រួចព្យាយាមហៅ `lof.predict(X_new)` ក្នុង Production API ប៉ុន្តែកម្មវិធីលោត Error ភ្លាមៗ៖

```python
lof = LocalOutlierFactor(n_neighbors=20).fit(X_clean_train)
preds = lof.predict(X_new)
# AttributeError: predict is not available when novelty=False, use fit_predict if you want to predict on training data.
```

* **សំណួរ៖** ហេតុអ្វីបានជា Scikit-Learn បិទ `.predict()` ជាលំនាំដើមលើ `LocalOutlierFactor` ហើយត្រូវកែសម្រួលប៉ារ៉ាម៉ែត្រអ្វីដើម្បីប្រើសម្រាប់ Novelty Detection លើ `X_new`?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរអនុគមន៍គណនា Isolation Forest Score $s(\mathbf{x}, n)$ & Mini Isolation Tree ពីសូន្យ)៖**
   * សរសេរអនុគមន៍ `c_factor(n: int) -> float` និង `iso_score(avg_path_len: float, n: int) -> float` តាមរូបមន្តផ្លូវការនៃ Isolation Forest។
   * សរសេរអនុគមន៍ `random_isolation_path_length(X: np.ndarray, x_query: np.ndarray, rng) -> int` ដែលអនុវត្ត Random Axis-Aligned Splits រហូតដល់ `x_query` ត្រូវបាន Isolate តែឯង រួចគណនាមធ្យមភាគលើ $100$ Trees ដើម្បីផ្ទៀងផ្ទាត់ថា **Outlier មាន Anomaly Score $s \to 1$** និង **Center Inlier មាន $s < 0.5$**!
2. **លំហាត់ទី ២ (High-Dimensional Anomaly Detection Benchmark: `IsolationForest` vs `LOF` លើ $d = 50$ និង $N = 15,000$)៖**
   * បង្កើតទិន្នន័យវិមាត្រខ្ពស់ ($N = 15,000, \; d = 50$) ដែលមាន $98\%$ Normal ($\mathcal{N}(\mathbf{0}, \mathbf{I})$) និង $2\%$ Anomalies (មានគម្លាតលើ $10$ Features ដំបូង)។
   * ប្រៀបធៀប **PR-AUC**, **ROC-AUC** និង **Fit + Score Time (ms)** រវាង `IsolationForest(n_estimators=150, max_samples=256, n_jobs=-1)` និង `LocalOutlierFactor(n_neighbors=30, n_jobs=-1)` (ជាមួយ `StandardScaler`) ដើម្បីផ្ទៀងផ្ទាត់ភាពលឿន និងភាពធន់នឹងវិមាត្រខ្ពស់នៃ Isolation Forest!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា Isolation Forest Score ($c(256) \approx 10.24$)៖
   * **ក)**
     * ចំណុច $A$ ($\mathbb{E}[h(A)] = 2.0$)៖ $s(A, 256) = 2^{-2.0 / 10.24} = 2^{-0.1953} \approx \mathbf{0.873}$
     * ចំណុច $B$ ($\mathbb{E}[h(B)] = 15.0$)៖ $s(B, 256) = 2^{-15.0 / 10.24} = 2^{-1.4648} \approx \mathbf{0.362}$
   * **ខ)** ចំណុច **$A$** ($s = 0.873$ ជិត $1$) គឺជា **Anomaly** យ៉ាងច្បាស់ ព្រោះត្រូវការកាត់តែ $2$ ដងដើម្បី Isolate វា; ចំណុច **$B$** ($s = 0.362 < 0.5$) គឺជា **ចំណុចធម្មតា (Inlier)**។
2. **Swamping** កើតឡើងពេលចំណុចធម្មតាច្រើនពេកនៅក្បែរ Anomaly ធ្វើឱ្យចំណុចធម្មតាខ្លះត្រូវច្រឡំថាជា Anomaly; **Masking** កើតឡើងពេលមានក្រុម Anomalies ច្រើនផ្តុំគ្នាបង្កើតជាចង្កោមណែនតូចមួយ ធ្វើឱ្យពិបាក Isolate វា។ ការទាញ Subsample តូច ($\psi = 256$) ធ្វើឱ្យក្រុម Anomalies ផ្តុំគ្នាត្រូវបានកាត់បន្ថយសល់ត្រឹម $1$–$2$ ចំណុចក្នុង Subsample នីមួយៗ (បំបែក Masking) និងធ្វើឱ្យតំបន់ធម្មតាដាច់ឆ្ងាយពី Anomaly ច្បាស់ជាងមុន (កាត់បន្ថយ Swamping)។
3. **LOF** មិនប្រើកម្រិតដង់ស៊ីតេថេរសកលទេ ប៉ុន្តែប្រើ **សមាមាត្រ** $\frac{\text{LRD}(\text{neighbors})}{\text{LRD}(\mathbf{x})}$។ ដូច្នេះចំណុចដែលនៅជាប់គែមចង្កោមណែនមានដង់ស៊ីតេទាបជាងអ្នកជិតខាងក្នុងចង្កោមណែនឆ្ងាយ ធ្វើឱ្យ $\text{LOF} \gg 1$ (ឧ. $4.5$ = Local Outlier ច្បាស់!) ចំណែកចំណុចក្នុងចង្កោមរង្វើលមានដង់ស៊ីតេទាបដូចអ្នកជិតខាងរបស់វាដែរ ធ្វើឱ្យ $\text{LOF} \approx 1.0$ (Normal)។
4. **`nu`** កំណត់ព្រំដែនលើនៃភាគរយ Outliers ក្នុង Training Set។ បើទិន្នន័យហ្វឹកហាត់ស្អាត $99\%$ ត្រូវកំណត់ **`nu = 0.01`** (បើកំណត់ `nu = 0.50` ម៉ូដែលនឹងបង្ខំកាត់ទិន្នន័យធម្មតាដល់ $50\%$ ចេញក្រៅព្រំដែន បង្ក False Positives មហាសាល!)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Inverted Score Sign)៖** `iso.decision_function(X)` ផ្តល់តម្លៃ **អវិជ្ជមានសម្រាប់ Fraud/Anomalies** និង **វិជ្ជមានសម្រាប់ Normal** ដែលផ្ទុយពីអនុសញ្ញា `y_is_fraud = 1`។
   * **កូដកែសម្រួល៖** `auc_correct = roc_auc_score(y_is_fraud, -iso.decision_function(X))` (ផ្តល់ `0.965` ត្រឹមត្រូវ!)។
2. **ករណីទី ២ (`LOF` `novelty=False`)៖** តាមលំនាំដើម LOF ត្រូវបានរចនាឡើងសម្រាប់ Unsupervised Outlier Detection លើសំណុំទិន្នន័យតែមួយ (គ្មាន Out-of-Sample Prediction) ដើម្បីការពារការច្រឡំយកទិន្នន័យមាន Contamination ទៅប្រើជា Novelty Detector។
   * **កូដកែសម្រួល៖** `lof = LocalOutlierFactor(n_neighbors=20, novelty=True).fit(X_clean_train)` រួចទើបហៅ `lof.predict(X_new)`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import time
import numpy as np
from sklearn.ensemble import IsolationForest
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.neighbors import LocalOutlierFactor
from sklearn.preprocessing import StandardScaler

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Mini Isolation Forest Path Length & Score s(x, n) ពីសូន្យ ---
def c_factor(n: int) -> float:
    if n <= 1:
        return 0.0
    if n == 2:
        return 1.0
    h_n_minus_1 = np.log(n - 1) + 0.5772156649
    return float(2.0 * h_n_minus_1 - (2.0 * (n - 1) / n))

def iso_score(avg_path_len: float, n: int) -> float:
    return float(2.0 ** (-avg_path_len / c_factor(n)))

def random_isolation_path_length(X_sub: np.ndarray, x_query: np.ndarray, local_rng, max_depth: int = 8) -> float:
    """គណនាប្រវែងផ្លូវ Isolate ចំណុច x_query ក្នុង Random Isolation Tree ១ ដើម។"""
    current = X_sub
    for depth in range(max_depth):
        if len(current) <= 1:
            return float(depth)
        feat = int(local_rng.integers(0, current.shape[1]))
        col_min, col_max = float(current[:, feat].min()), float(current[:, feat].max())
        if col_min == col_max:
            return float(depth + c_factor(len(current)))
        split_val = float(local_rng.uniform(col_min, col_max))
        if x_query[feat] < split_val:
            current = current[current[:, feat] < split_val]
        else:
            current = current[current[:, feat] >= split_val]
    return float(max_depth + c_factor(len(current)))

X_cloud = rng.normal(0.0, 1.0, size=(256, 2))
x_inlier = np.array([0.1, -0.2])
x_outlier = np.array([6.5, 6.0])

inlier_paths = [random_isolation_path_length(X_cloud, x_inlier, rng) for _ in range(100)]
outlier_paths = [random_isolation_path_length(X_cloud, x_outlier, rng) for _ in range(100)]

print("=== Lab 1: From-Scratch Isolation Forest Path Length & Score s(x, 256) ===")
print(f"Center Inlier  [0.1, -0.2] -> Avg Path: {np.mean(inlier_paths):5.2f} | Anomaly Score s: {iso_score(np.mean(inlier_paths), 256):.4f} (< 0.5 Normal)")
print(f"Far Outlier    [6.5,  6.0] -> Avg Path: {np.mean(outlier_paths):5.2f} | Anomaly Score s: {iso_score(np.mean(outlier_paths), 256):.4f} (-> 1.0 Anomaly!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ High-Dimensional Benchmark (N=15,000, d=50): IsolationForest vs LOF ---
N_norm, N_anom, d = 14_700, 300, 50
X_n = rng.standard_normal((N_norm, d))
X_a = rng.standard_normal((N_anom, d))
X_a[:, :10] += 3.0  # Shift លើ 10 Features ដំបូង

X_hd = np.vstack([X_n, X_a])
y_hd = np.array([0] * N_norm + [1] * N_anom)
X_hd_s = StandardScaler().fit_transform(X_hd)

t0 = time.perf_counter()
iso_hd = IsolationForest(n_estimators=150, max_samples=256, contamination=0.02, n_jobs=-1, random_state=42).fit(X_hd)
sc_iso = -iso_hd.decision_function(X_hd)
t_iso_hd = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
lof_hd = LocalOutlierFactor(n_neighbors=30, contamination=0.02, n_jobs=-1)
lof_hd.fit_predict(X_hd_s)
sc_lof = -lof_hd.negative_outlier_factor_
t_lof_hd = (time.perf_counter() - t0) * 1000

print("=== Lab 2: High-Dimensional Anomaly Detection (N=15,000, d=50, 2% Anomalies) ===")
print(f"IsolationForest | ROC-AUC: {roc_auc_score(y_hd, sc_iso):.4f} | PR-AUC: {average_precision_score(y_hd, sc_iso):.4f} | Time: {t_iso_hd:7.1f} ms")
print(f"LOF (k=30)      | ROC-AUC: {roc_auc_score(y_hd, sc_lof):.4f} | PR-AUC: {average_precision_score(y_hd, sc_lof):.4f} | Time: {t_lof_hd:7.1f} ms")
```