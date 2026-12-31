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

### មេរៀនទី ៩.៣៖ ការកាត់បន្ថយវិមាត្រទិន្នន័យ៖ PCA, Kernel PCA, t-SNE និង UMAP សម្រាប់ ML និង Vector Embeddings

*(Dimensionality Reduction: PCA, Kernel PCA, t-SNE, and UMAP for Machine Learning and Vector Embeddings)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn** (`PCA`, `KernelPCA`, `TSNE`, `trustworthiness`), **UMAP (`umap-learn`)**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីបញ្ហា Curse of Dimensionality**, **សម្មតិកម្ម Manifold (Manifold Hypothesis)** និងភាពខុសគ្នារវាង **Feature Selection** ធៀបនឹង **Feature Extraction (Dimensionality Reduction)**។
2. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ PCA (Principal Component Analysis)** តាមរយៈការបង្កើនវ៉ារ្យង់អតិបរមា ($\max_{\Vert\mathbf{v}\Vert_2=1} \mathbf{v}^T\mathbf{\Sigma}\mathbf{v}$), ការគណនាតាម **SVD**, **Explained Variance Ratio**, ការបង្កើតទិន្នន័យឡើងវិញ (**Reconstruction Error**) និង **Kernel PCA** សម្រាប់ទិន្នន័យមិនមែនលីនែអ៊ែរ។
3. **វិភាគគោលការណ៍ Non-Linear Manifold Learning នៃ t-SNE និង UMAP** (Student-$t$ Heavy Tail ដោះស្រាយ Crowding Problem, `perplexity`, `n_neighbors`, `min_dist`) ព្រមទាំងដឹងពីដែនកំណត់ការបកស្រាយ និងភាពខុសគ្នារវាង **Transductive (t-SNE)** និង **Inductive (PCA / UMAP)**។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`PCA`, `KernelPCA`, `TSNE`, `Pipeline`) និង `umap-learn`** ដើម្បីកាត់បន្ថយវិមាត្រដោយគ្មាន Data Leakage, បង្កើនល្បឿនម៉ូដែល ML និងវាស់គុណភាពការរក្សារចនាសម្ព័ន្ធអ្នកជិតខាងតាម **`trustworthiness`**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងវិស្វកម្ម AI ទំនើប ទិន្នន័យច្រើនតែមានវិមាត្រខ្ពស់ខ្លាំង ($d \gg 100$) — ឧទាហរណ៍ រូបភាព Grayscale $64 \times 64$ មាន $4,096$ Features, ទិន្នន័យហ្សែនមាន $20,000+$ Features ហើយ **Vector Embeddings នៃម៉ូដែល LLMs / RAG** មាន $768$ ដល់ $3,072$ វិមាត្រ! ការដំណើរការផ្ទាល់លើលំហវិមាត្រខ្ពស់បង្កជា **Curse of Dimensionality** (ទិន្នន័យរង្វើលខ្លាំង, ចម្ងាយ Euclidean បាត់ន័យ, ស៊ី RAM ច្រើន និងងាយ Overfit)។

### ២.១ សម្មតិកម្ម Manifold និង Feature Selection ធៀបនឹង Feature Extraction

* **សម្មតិកម្ម Manifold (The Manifold Hypothesis)៖** ទោះបីទិន្នន័យពិភពពិតស្ថិតក្នុងលំហវិមាត្រខ្ពស់ $\mathbb{R}^d$ ក៏ដោយ ប៉ុន្តែព័ត៌មានពិតប្រាកដរបស់វាច្រើនតែប្រមូលផ្តុំលើផ្ទៃរលោងដែលមាន **វិមាត្រផ្ទៃក្នុងទាបជាងឆ្ងាយ (Low-Dimensional Manifold** $\mathbb{R}^k, \; k \ll d$**)** *(ឧទាហរណ៍៖ ក្រដាសរមូលរាង Swiss Roll ស្ថិតក្នុងលំហ $3\text{D}$ ប៉ុន្តែផ្ទៃពិតរបស់វាជាក្រដាស $2\text{D}$ ប៉ុណ្ណោះ)*។
* **Feature Selection ធៀបនឹង Feature Extraction (Dimensionality Reduction)៖**
  * **Feature Selection** (ឧ. Lasso $L_1$, Permutation Importance)៖ ជ្រើសរើសរក្សាទុកតែជួរឈរដើមខ្លះ ហើយលុបជួរឈរផ្សេងចោល (**រក្សាឈ្មោះដើម ងាយបកស្រាយ**)។
  * **Feature Extraction / Projection** (PCA, Kernel PCA, t-SNE, UMAP)៖ បង្កើតជួរឈរថ្មីចំនួន $k$ ($k \ll d$) ដោយបូកផ្សំ ឬទម្លាក់ចំណោលព័ត៌មានពីគ្រប់ជួរឈរដើមទាំងអស់ (**រក្សាព័ត៌មានបានច្រើនជាង តែអ័ក្សថ្មីពិបាកបកស្រាយផ្ទាល់**)។

---

### ២.២ Principal Component Analysis (PCA) និង Kernel PCA

#### ១. គណិតវិទ្យានៃ PCA (Maximum Variance Formulation)

**PCA** គឺជាបច្ចេកទេសកាត់វិមាត្របែប **លីនែអ៊ែរ (Linear)** ដែលស្វែងរកសំណុំអ័ក្សកូអរដោនេថ្មីកែងគ្នា (**Orthonormal Principal Components** $\mathbf{v}_1, \mathbf{v}_2, \dots, \mathbf{v}_k \in \mathbb{R}^d$) ដែលរក្សា **វ៉ារ្យង់នៃទិន្នន័យបានខ្ពស់បំផុត** (សមមូលគណិតវិទ្យាទាំងស្រុងនឹងការបង្រួម **Reconstruction Error** $\Vert\tilde{\mathbf{X}} - \tilde{\mathbf{X}}\mathbf{V}_k\mathbf{V}_k^T\Vert_F^2$ ឱ្យតូចបំផុត!)។

តាង $\tilde{\mathbf{X}} \in \mathbb{R}^{N \times d}$ ជាម៉ាទ្រីសទិន្នន័យដែលបាន **Standardize** (Mean $= 0$, Std $= 1$) និង $\mathbf{\Sigma} = \frac{1}{N-1}\tilde{\mathbf{X}}^T\tilde{\mathbf{X}}$ ជាម៉ាទ្រីសកូវ៉ារ្យង់។ ដើម្បីរកអ័ក្សទី $1$ ($\mathbf{v}_1$) ដែលធ្វើឱ្យវ៉ារ្យង់នៃចំណោល $\tilde{\mathbf{X}}\mathbf{v}_1$ ធំបំផុតក្រោមលក្ខខណ្ឌ $\Vert\mathbf{v}_1\Vert_2^2 = 1$ យើងបង្កើតអនុគមន៍ Lagrangian៖

$$\mathcal{L}(\mathbf{v}_1, \lambda_1) = \mathbf{v}_1^T \mathbf{\Sigma} \mathbf{v}_1 - \lambda_1 (\mathbf{v}_1^T \mathbf{v}_1 - 1)$$

ដាក់ក្រាដ្យង់ធៀបនឹង $\mathbf{v}_1$ ស្មើសូន្យ ($\nabla_{\mathbf{v}_1}\mathcal{L} = \mathbf{0}$) យើងទទួលបានសមីការ Eigenvalue៖

$$\mathbf{\Sigma} \mathbf{v}_1 = \lambda_1 \mathbf{v}_1 \implies \text{Var}(\tilde{\mathbf{X}}\mathbf{v}_1) = \mathbf{v}_1^T \mathbf{\Sigma} \mathbf{v}_1 = \lambda_1$$

* **ទំនាក់ទំនងជាមួយ SVD (វិធីដែល Scikit-Learn ប្រើផ្ទៃក្នុង)៖** ជំនួសឱ្យការគណនា $\mathbf{\Sigma}$ ដោយផ្ទាល់ Scikit-Learn អនុវត្ត **SVD** លើ $\tilde{\mathbf{X}} = \mathbf{U}\mathbf{S}\mathbf{V}^T$ ដែលជួរឈរនៃ $\mathbf{V}$ គឺជា Principal Axes ហើយ $\lambda_j = \frac{s_j^2}{N - 1}$។
* **ការទម្លាក់ចំណោល និងការបង្កើតឡើងវិញ (Projection & Reconstruction)៖**
  $$\mathbf{Z} = \tilde{\mathbf{X}} \mathbf{V}_k \in \mathbb{R}^{N \times k}, \qquad \hat{\mathbf{X}} = \mathbf{Z}\mathbf{V}_k^T + \bar{\mathbf{x}}$$
* **Explained Variance Ratio (EVR)៖** ភាគរយនៃព័ត៌មានដែល Principal Component ទី $j$ រក្សាបាន៖
  $$\text{EVR}_j = \frac{\lambda_j}{\sum_{m=1}^{d} \lambda_m}$$
  *(ក្នុង Scikit-Learn យើងអាចកំណត់ **`PCA(n_components=0.95)`** ដើម្បីឱ្យវាជ្រើសរើសចំនួន Components តិចបំផុត $k$ ដែលរក្សាវ៉ារ្យង់សរុបបានយ៉ាងតិច $95\%$ ដោយស្វ័យប្រវត្តិ!)*

> **វិធានដាច់ខាតទាំង ២ ពេលប្រើ PCA៖**
> 1. **ត្រូវតែប្រើ `StandardScaler()` មុន PCA ជានិច្ច!** ព្រោះ PCA បង្កើនវ៉ារ្យង់អតិបរមា ដូច្នេះជួរឈរណាមានខ្នាតធំ (ឧ. ប្រាក់ចំណូល $\$10^5$) នឹងមានវ៉ារ្យង់ធំជាងជួរឈរខ្នាតតូច (ឧ. អាយុ) រាប់លានដង ហើយដណ្តើមយក `PC1` ទាំងស្រុង!
> 2. **ហាម `fit()` PCA លើទិន្នន័យ Test Set!** ត្រូវដាក់ `StandardScaler()` និង `PCA()` នៅក្នុង `Pipeline` ដើម្បីការពារ Data Leakage។

#### ២. Kernel PCA (Non-Linear PCA ដោយប្រើ Kernel Trick)

PCA ធម្មតាអាចរកបានតែផ្ទៃរាបលីនែអ៊ែរ (Linear Subspace) ដូច្នេះវាបរាជ័យលើទិន្នន័យរាងរង្វង់ត្រួតគ្នា (`make_circles`) ឬរាងកោង។ **Kernel PCA (`sklearn.decomposition.KernelPCA`)** ប្រើ **Kernel Trick** (មេរៀនទី ៧.៣៖ `kernel="rbf"`, `"poly"`, `"cosine"`) ដើម្បីអនុវត្ត PCA នៅក្នុងលំហវិមាត្រខ្ពស់ $\phi(\mathbf{x})$ ធ្វើឱ្យចង្កោមរង្វង់ត្រួតគ្នាអាចបំបែកដាច់ដោយបន្ទាត់ត្រង់ក្នុងលំហថ្មី! *(ដែនកំណត់៖ ត្រូវបង្កើត Kernel Matrix ទំហំ $N \times N \implies$ Space Complexity $O(N^2)$ ដូច្នេះសមស្របតែលើទិន្នន័យតូច–មធ្យម $N < 15,000$)*។

---

### ២.៣ Non-Linear Manifold Learning សម្រាប់ Visualization & Embeddings: t-SNE និង UMAP

សម្រាប់ទិន្នន័យស្មុគស្មាញខ្លាំង (រូបភាព MNIST, Document Embeddings $768\text{D}$–$1536\text{D}$) ការបង្រួមមក $2\text{D}/3\text{D}$ ដោយ PCA ច្រើនតែធ្វើឱ្យចង្កោមត្រួតស៊ីគ្នា។ យើងប្រើក្បួនដោះស្រាយ **Manifold Learning** ចំនួន $2$ ដែលផ្តោតលើការរក្សា **រចនាសម្ព័ន្ធអ្នកជិតខាងក្នុងតំបន់ (Local Neighborhood Structure)**៖

#### ១. t-SNE (t-Distributed Stochastic Neighbor Embedding — van der Maaten & Hinton, 2008)

1. **ក្នុងលំហដើមវិមាត្រខ្ពស់ ($\mathbb{R}^d$)៖** បម្លែងចម្ងាយ Euclidean រវាងគូចំណុច $(\mathbf{x}_i, \mathbf{x}_j)$ ទៅជាប្រូបាប៊ីលីតេភាពស្រដៀងគ្នា $p_{ij}$ ដោយប្រើ **របាយ Gaussian** (កំណត់ទទឹង $\sigma_i$ តាមប៉ារ៉ាម៉ែត្រ **`perplexity`** ឧ. $5$–$50$ ដែលតំណាងឱ្យចំនួនអ្នកជិតខាងប្រហាក់ប្រហែល)។
2. **ក្នុងលំហទាប $2\text{D}/3\text{D}$ ($\mathbb{R}^2$)៖** បម្លែងចម្ងាយរវាងចំណុចថ្មី $(\mathbf{y}_i, \mathbf{y}_j)$ ទៅជាប្រូបាប៊ីលីតេ $q_{ij}$ ដោយប្រើ **របាយ Student-$t$ មាន $1$ Degree of Freedom (Cauchy Distribution — Heavy-Tailed!)**៖
   $$q_{ij} = \frac{(1 + \Vert\mathbf{y}_i - \mathbf{y}_j\Vert_2^2)^{-1}}{\sum_{k \neq l} (1 + \Vert\mathbf{y}_k - \mathbf{y}_l\Vert_2^2)^{-1}}$$
   *ហេតុអ្វីប្រើ Student-$t$ ជំនួស Gaussian ក្នុងលំហទាប?* ដើម្បីដោះស្រាយ **The Crowding Problem** — កន្ទុយធ្ងន់ (Heavy Tail) នៃ Student-$t$ រុញចំណុចដែលមិនស្រដៀងគ្នាឱ្យឃ្លាតឆ្ងាយពីគ្នាក្នុង $2\text{D}$ ដោយមិនឱ្យចង្កោមនានាត្រួតជាន់គ្នាណែនត្រង់ចំណុចកណ្តាល!
3. **Optimization៖** បង្រួម **KL Divergence** រវាង $P$ និង $Q$ តាម Gradient Descent៖
   $$\min_{\mathbf{Y}} \; D_{\text{KL}}(P \parallel Q) = \sum_{i \neq j} p_{ij} \ln\frac{p_{ij}}{q_{ij}}$$

> **ការព្រមានដ៏សំខាន់ទាំង ៣ អំពី t-SNE (អន្ទាក់ដែលអ្នកវិទ្យាសាស្ត្រទិន្នន័យត្រូវដឹង!)៖**
> 1. **ប្រើសម្រាប់តែ Visualization ប៉ុណ្ណោះ — ហាមប្រើជា Preprocessing ក្នុង Supervised ML!** ព្រោះ t-SNE ជា **Transductive Algorithm** (គ្មាន Method `.transform(X_new)` សម្រាប់ទិន្នន័យ Test ថ្មីទេ)។
> 2. **ទំហំចង្កោម និងចម្ងាយរវាងចង្កោមឆ្ងាយៗក្នុង t-SNE មិនមានន័យប្រាកដប្រជាទេ!** (ព្រោះ KL Divergence បង្ខំឱ្យរក្សាតែចំណុចជិតខាងគ្នា Local Structure មិនសូវខ្វល់ពី Global Distance)។
> 3. **យឺតលើទិន្នន័យធំ៖** ចំណាយ $O(N \log N)$ (Barnes-Hut) និងគួរប្រើ PCA បង្រួមពី $1536\text{D} \to 50\text{D}$ ជាមុនសិនមុនរត់ t-SNE!

#### ២. UMAP (Uniform Manifold Approximation and Projection — McInnes et al., 2018)

**UMAP** ត្រូវបានកសាងឡើងលើទ្រឹស្ដីធរណីមាត្រ Riemannian និង **Fuzzy Topological Graphs** ដោយបង្រួម **Fuzzy Set Cross-Entropy** រវាងក្រាហ្វអ្នកជិតខាងក្នុងលំហខ្ពស់ និងលំហទាប។

* **Hyperparameters សំខាន់ៗទាំង $2$ នៃ UMAP៖**
  1. **`n_neighbors` (លំនាំដើម `15`)៖** តុល្យភាពរវាង **Local vs. Global Structure** (តម្លៃតូច `5`–`10` ផ្តោតលើព័ត៌មានលម្អិតតូចៗ; តម្លៃធំ `30`–`100` រក្សារូបភាពរួម Global Structure ល្អជាង)។
  2. **`min_dist` (លំនាំដើម `0.1`, ចន្លោះ $[0.0, 0.99]$)៖** កំណត់ភាពណែននៃចំណុចក្នុង $2\text{D}$ (`0.0` បង្កើតចង្កោមណែនខ្លាំងល្អសម្រាប់ **HDBSCAN / BERTopic**; `0.5` រាយចំណុចទូលាយល្អសម្រាប់មើលរចនាសម្ព័ន្ធទូទៅ)។
* **ហេតុអ្វី UMAP ក្លាយជាស្តង់ដារថ្មីសម្រាប់ AI / Vector Embeddings?**
  1. **លឿនជាង t-SNE ពី $10\times$ ដល់ $50\times$** លើទិន្នន័យធំ។
  2. **រក្សា Global Structure ល្អជាង t-SNE** និងគាំទ្រ `metric="cosine"` ដោយផ្ទាល់សម្រាប់ Text/RAG Embeddings។
  3. **គាំទ្រ `.transform(X_new)` (Inductive!)** — អាចប្រើក្នុង Pipeline បង្រួម Vector Embeddings (ឧ. $1536\text{D} \to 10\text{D}$) មុនបញ្ជូនចូល **HDBSCAN** (ដូចក្នុងស្ថាបត្យកម្ម **BERTopic**)!

---

### ២.៤ តារាងប្រៀបធៀបសង្ខេប៖ PCA, Kernel PCA, t-SNE និង UMAP

| លក្ខណៈវិនិច្ឆ័យ | PCA | Kernel PCA | t-SNE | UMAP |
| :--- | :---: | :---: | :---: | :---: |
| **ប្រភេទបម្លែង** | Linear | Non-Linear (Kernel) | Non-Linear (Manifold) | Non-Linear (Manifold) |
| **រក្សា Global Structure?** | **ល្អបំផុត (Linear)** | ល្អ | ខ្សោយ | **ល្អ (ល្អជាង t-SNE)** |
| **រក្សា Local Clusters?** | មធ្យម | ល្អ | **ល្អបំផុត** | **ល្អបំផុត** |
| **មាន `.transform(X_new)`?** | **បាទ/ចាស** | **បាទ/ចាស** | **ទេ (Transductive)** | **បាទ/ចាស** |
| **ល្បឿនលើ $N = 100,000$** | **លឿនបំផុត** | យឺតខ្លាំង ($O(N^2)$ RAM) | យឺត | **លឿន** |
| **ប្រើសម្រាប់ ML Preprocessing?** | **បាទ/ចាស** | បាទ/ចាស (ពេល $N$ តូច) | **ទេ (ហាមប្រើ!)** | **បាទ/ចាស (ឧ. +HDBSCAN)** |
| **គាំទ្រ `inverse_transform`?** | **បាទ/ចាស (Exact)** | ប្រហាក់ប្រហែល | ទេ | ប្រហាក់ប្រហែល |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ PCA: Automatic Variance Retention (`n_components=0.95`), Reconstruction Error & Leak-Free ML Pipeline

```python
import time
import numpy as np
from sklearn.datasets import load_digits
from sklearn.decomposition import PCA
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ១. ទិន្នន័យរូបភាពលេខសរសេរដោយដៃ 8x8 (64 Features, 10 ថ្នាក់: 0..9)
digits = load_digits()
X_tr, X_te, y_tr, y_te = train_test_split(
    digits.data, digits.target, test_size=0.25, stratify=digits.target, random_state=42
)

# ២. ប្រៀបធៀប Pipeline គ្មាន PCA (64 dims) ធៀបនឹង Pipeline មាន PCA (រក្សា 95% Variance)
pipe_full = Pipeline([
    ("scaler", StandardScaler()),
    ("clf", LogisticRegression(max_iter=500, random_state=42)),
])
pipe_pca95 = Pipeline([
    ("scaler", StandardScaler()),
    ("pca", PCA(n_components=0.95, random_state=42)),  # រើសចំនួន k ស្វ័យប្រវត្តិឱ្យបាន >= 95% Variance!
    ("clf", LogisticRegression(max_iter=500, random_state=42)),
])

print("=== ១. Leak-Free Supervised Pipeline: Full 64D vs PCA (95% Variance) ===")
for name, pipe in [("Full 64 Features", pipe_full), ("PCA (95% Var)   ", pipe_pca95)]:
    t0 = time.perf_counter()
    pipe.fit(X_tr, y_tr)
    fit_ms = (time.perf_counter() - t0) * 1000
    acc = accuracy_score(y_te, pipe.predict(X_te))
    dim_used = pipe.named_steps["pca"].n_components_ if "pca" in pipe.named_steps else X_tr.shape[1]
    print(f"  {name} | Dims Used: {dim_used:2d}/64 | Test Acc: {acc*100:5.2f}% | Fit Time: {fit_ms:5.1f} ms")

# ៣. ពិនិត្យ Reconstruction Error របស់ PCA តាមចំនួន Components k
scaler_only = StandardScaler().fit(X_tr)
X_tr_s, X_te_s = scaler_only.transform(X_tr), scaler_only.transform(X_te)

print("\n=== ២. PCA Compression & Reconstruction RMSE on Test Set ===")
for k in [2, 10, 25, 40]:
    pca_k = PCA(n_components=k, random_state=42).fit(X_tr_s)
    Z_te = pca_k.transform(X_te_s)
    X_te_rec = pca_k.inverse_transform(Z_te)
    rec_rmse = float(np.sqrt(np.mean((X_te_s - X_te_rec) ** 2)))
    evr_sum = float(np.sum(pca_k.explained_variance_ratio_) * 100)
    print(f"  k={k:2d} | Explained Variance: {evr_sum:5.2f}% | Test Reconstruction RMSE: {rec_rmse:.4f}")
```

---

### ៣.២ Linear PCA ធៀបនឹង RBF Kernel PCA លើទិន្នន័យមិនមែនលីនែអ៊ែរ (`make_circles`)

```python
from sklearn.datasets import make_circles
from sklearn.decomposition import KernelPCA, PCA
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ទិន្នន័យរាងរង្វង់ត្រួតគ្នា 2 ជាន់ (Linearly Inseparable ក្នុង 2D!)
X_cir, y_cir = make_circles(n_samples=600, noise=0.06, factor=0.45, random_state=42)
X_tr, X_te, y_tr, y_te = train_test_split(X_cir, y_cir, test_size=0.30, stratify=y_cir, random_state=42)

pipe_linear_pca = Pipeline([
    ("scaler", StandardScaler()),
    ("pca", PCA(n_components=2)),
    ("clf", LogisticRegression()),
]).fit(X_tr, y_tr)

pipe_kernel_pca = Pipeline([
    ("scaler", StandardScaler()),
    ("kpca", KernelPCA(n_components=2, kernel="rbf", gamma=1.5, random_state=42)),
    ("clf", LogisticRegression()),
]).fit(X_tr, y_tr)

print("=== Linear PCA vs RBF Kernel PCA + LogisticRegression on make_circles ===")
print(f"  Linear PCA (2D) + LogReg     | Test Acc: {accuracy_score(y_te, pipe_linear_pca.predict(X_te))*100:5.2f}% (បរាជ័យ!)")
print(f"  RBF Kernel PCA (2D) + LogReg | Test Acc: {accuracy_score(y_te, pipe_kernel_pca.predict(X_te))*100:5.2f}% (បំបែកដាច់ 100%!)")
```

---

### ៣.៣ ការប្រៀបធៀប PCA, t-SNE និង UMAP លើ High-Dimensional Embeddings (`load_digits`) + `trustworthiness`

រង្វាស់ **`sklearn.manifold.trustworthiness(X_high, X_low, n_neighbors=15)`** ($\in [0, 1]$, កាន់តែជិត $1$ កាន់តែល្អ) វាស់ជាបរិមាណថា តើវិធីកាត់វិមាត្រនីមួយៗរក្សាចំណុចជិតខាងដើម (Local Neighborhood) ក្នុង $2\text{D}$ បានល្អប៉ុណ្ណា!

```python
import time
import numpy as np
from sklearn.datasets import load_digits
from sklearn.manifold import TSNE, trustworthiness
from sklearn.decomposition import PCA
from sklearn.preprocessing import StandardScaler

# ប្រើទិន្នន័យ 64D ចំនួន 1,000 គំរូ (តំណាង High-Dimensional Embeddings)
digits = load_digits()
X_hd = StandardScaler().fit_transform(digits.data[:1000])

print("=== 2D Projection Benchmark on 64D Data (N = 1,000): Speed & Local Trustworthiness (↑) ===")

# ១. Linear PCA -> 2D
t0 = time.perf_counter()
X_pca_2d = PCA(n_components=2, random_state=42).fit_transform(X_hd)
t_pca = (time.perf_counter() - t0) * 1000
tw_pca = trustworthiness(X_hd, X_pca_2d, n_neighbors=15)
print(f"  1. PCA  (Linear)       | Time: {t_pca:7.1f} ms | Trustworthiness@15: {tw_pca:.4f}")

# ២. t-SNE -> 2D (init="pca" ជួយឱ្យស្ថិរភាព Global Structure ល្អជាង init="random"!)
t0 = time.perf_counter()
X_tsne_2d = TSNE(n_components=2, perplexity=30.0, init="pca", learning_rate="auto", random_state=42).fit_transform(X_hd)
t_tsne = (time.perf_counter() - t0) * 1000
tw_tsne = trustworthiness(X_hd, X_tsne_2d, n_neighbors=15)
print(f"  2. t-SNE (perp=30)     | Time: {t_tsne:7.1f} ms | Trustworthiness@15: {tw_tsne:.4f}")

# ៣. UMAP -> 2D (លឿន រក្សាទាំង Local/Global និងគាំទ្រ .transform(X_new)!)
try:
    import umap

    t0 = time.perf_counter()
    reducer = umap.UMAP(n_components=2, n_neighbors=15, min_dist=0.1, metric="euclidean", random_state=42)
    X_umap_2d = reducer.fit_transform(X_hd)
    t_umap = (time.perf_counter() - t0) * 1000
    tw_umap = trustworthiness(X_hd, X_umap_2d, n_neighbors=15)
    print(f"  3. UMAP (n_neigh=15)   | Time: {t_umap:7.1f} ms | Trustworthiness@15: {tw_umap:.4f}")
except ImportError:
    print("  3. UMAP                | (សូមតំឡើង: pip install umap-learn ដើម្បីដំណើរការ UMAP)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **PCA** កាត់វិមាត្របែប **លីនែអ៊ែរ** ដោយបង្កើនវ៉ារ្យង់អតិបរមា (គណនាតាម **SVD**) ហើយ **ត្រូវតែភ្ជាប់ `StandardScaler` ក្នុង `Pipeline` ជានិច្ច** ដើម្បីការពារ Scale Dominance និង Data Leakage។
* **Kernel PCA** ប្រើ Kernel Trick (`rbf`, `poly`) ដើម្បីបំបែករចនាសម្ព័ន្ធមិនមែនលីនែអ៊ែរ (តែស៊ី RAM $O(N^2)$)។
* **t-SNE** ប្រើរបាយ **Student-$t$** ក្នុងលំហទាបដើម្បីដោះស្រាយ **Crowding Problem** និងបង្រួម KL Divergence ប៉ុន្តែវាជា **Transductive** (គ្មាន `.transform(X_new)`) ដូច្នេះប្រើសម្រាប់តែ **Visualization** ប៉ុណ្ណោះ។
* **UMAP** លឿនជាង t-SNE ច្រើន រក្សា Global Structure ល្អជាង គាំទ្រ `metric="cosine"` និងមាន `.transform(X_new)` ដែលធ្វើឱ្យវាក្លាយជាស្តង់ដារឧស្សាហកម្មសម្រាប់ **Vector Embeddings Visualization & Clustering (UMAP + HDBSCAN)**!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការអនុវត្ត **PCA** ដោយមិនបានធ្វើ `StandardScaler` ជាមុន លើតារាងទិន្នន័យដែលមានជួរឈរ `annual_income_usd` ($[5000, 150000]$) និង `num_children` ($[0, 5]$) បង្កឱ្យលទ្ធផល `PC1` បាត់បង់ន័យ?
2. ពន្យល់ពីបញ្ហា **Crowding Problem** និងមូលហេតុដែល **t-SNE** ជ្រើសរើសប្រើ **របាយ Student-$t$ ($df = 1$)** ក្នុងលំហទាប $2\text{D}$ ជំនួសឱ្យរបាយ Gaussian ដូចក្នុងលំហខ្ពស់។
3. ហេតុអ្វីបានជាវិស្វករ ML **មិនអាច** ប្រើ `TSNE(n_components=2)` ជាជំហាន Preprocessing នៅខាងក្នុង `sklearn.pipeline.Pipeline` សម្រាប់ម៉ូដែល Production API បាន? តើត្រូវប្រើក្បួនណាខ្លះជំនួសវិញ?
4. នៅក្នុង **UMAP** ពន្យល់ពីឥទ្ធិពលនៃ Hyperparameters ទាំង $2$ គឺ **`n_neighbors`** និង **`min_dist`** ទៅលើរូបរាងចង្កោម។ បើអ្នកចង់ប្រើ UMAP កាត់វិមាត្រ Document Embeddings មុនបញ្ជូនចូល **HDBSCAN** (ដូច BERTopic) តើអ្នកគួរកំណត់ `min_dist` ធំ (`0.8`) ឬតូច (`0.0`)? ហេតុអ្វី?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (PCA Data Leakage មុនបំបែក Train/Test!)៖** និស្សិតម្នាក់អនុវត្ត `PCA(n_components=10).fit_transform(X_all)` លើទិន្នន័យទាំងមូលមុននឹងបំបែក `train_test_split` រួចបញ្ជូនទៅហ្វឹកហាត់ `LogisticRegression`។
* **សំណួរ៖** ហេតុអ្វីបានជាទោះ PCA ជា Unsupervised Algorithm (មិនប្រើស្លាក $y$) ក៏ការ `fit` PCA លើ `X_all` នៅតែជា **Data Leakage** ដែរ? ចូរសរសេរកូដកែសម្រួលដោយប្រើ `Pipeline`។

**ករណីទី ២ (ការបកស្រាយខុសលើក្រាហ្វ t-SNE!)៖** ក្រោយគូសក្រាហ្វ $2\text{D}$ ដោយ `TSNE(perplexity=30)` លើទិន្នន័យអតិថិជន អ្នកវិភាគម្នាក់សន្និដ្ឋានប្រាប់នាយកក្រុមហ៊ុនថា៖ *"ចង្កោម A មានទំហំធំជាងចង្កោម B ដល់ ៣ ដង ដូច្នេះអតិថិជនក្នុងក្រុម A មានភាពចម្រុះ/វ៉ារ្យង់ធំជាងក្រុម B ខ្លាំង ហើយចង្កោម A នៅជិតចង្កោម C ជាងចង្កោម B!"*
* **សំណួរ៖** ហេតុអ្វីបានជាសេចក្តីសន្និដ្ឋានទាំង $2$ នេះ (អំពីទំហំចង្កោម និងចម្ងាយរវាងចង្កោមឆ្ងាយៗ) **មិនត្រឹមត្រូវ** សម្រាប់ក្រាហ្វ t-SNE?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ PCA ពីសូន្យដោយ NumPy SVD និងផ្ទៀងផ្ទាត់ជាមួយ Scikit-Learn)៖**
   * សរសេរថ្នាក់ `MiniPCA(n_components=k)` ដោយប្រើតែ **NumPy** (`np.linalg.svd`) ដែលមាន Methods៖
     1. `fit(X)`៖ គណនា `self.mean_`, ដកមធ្យមភាគ $\tilde{\mathbf{X}}$, រត់ SVD និងរក្សាទុក `self.components_` ($k \times d$) និង `self.explained_variance_ratio_`។
     2. `transform(X)`៖ ទម្លាក់ចំណោល $(X - \text{mean}) \cdot \mathbf{V}_k$។
     3. `inverse_transform(Z)`៖ បង្កើតទិន្នន័យឡើងវិញ $Z \cdot \mathbf{V}_k^T + \text{mean}$។
   * ផ្ទៀងផ្ទាត់លើ `load_digits()` ថា `explained_variance_ratio_` និង **Reconstruction RMSE** ស្មើនឹង `sklearn.decomposition.PCA` បេះបិទ!
2. **លំហាត់ទី ២ (PCA ជា Preprocessing មុន Clustering លើទិន្នន័យ 64D `load_digits`)៖**
   * លើទិន្នន័យ `load_digits()` ($64\text{D}$, $10$ ថ្នាក់ពិត) ប្រៀបធៀប **Adjusted Rand Index (ARI)** និង **Fit Time** នៃ `KMeans(n_clusters=10, n_init=10)` និង `HDBSCAN(min_cluster_size=25)` លើ៖
     1. ទិន្នន័យ Standardized $64\text{D}$ ដើម (គ្មាន PCA)
     2. ទិន្នន័យក្រោយកាត់វិមាត្រដោយ `PCA(n_components=10)` (រក្សាតែ $10\text{D}$ ដើម្បីកាត់បន្ថយ Curse of Dimensionality និង Noise!)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. វ៉ារ្យង់នៃ `annual_income_usd` មានទំហំប្រហែល $10^9$ ចំណែកវ៉ារ្យង់នៃ `num_children` មានត្រឹម $\approx 2$។ ដោយសារ PCA ស្វែងរកទិសដៅដែលមានវ៉ារ្យង់ខ្ពស់បំផុត នោះ `PC1` នឹងចង្អុលស្ទើរតែ $100\%$ តាមអ័ក្ស `annual_income_usd` តែមួយមុខ ដោយព្រងើយកន្តើយទាំងស្រុងចំពោះ `num_children`។
2. ក្នុងលំហវិមាត្រខ្ពស់ $\mathbb{R}^{100}$ មានទីធ្លាច្រើនណាស់សម្រាប់ដាក់ចំណុចដែលនៅចម្ងាយមធ្យមពីគ្នា ប៉ុន្តែក្នុងលំហ $2\text{D}$ ផ្ទៃក្រឡាមានកំណត់ខ្លាំង (**Crowding Problem**) ធ្វើឱ្យចំណុចទាំងនោះត្រូវបង្ខំឱ្យគរណែនលើគ្នាបើប្រើ Gaussian។ របាយ **Student-$t$ ($df=1$)** មានកន្ទុយធ្ងន់ជាង Gaussian ខ្លាំង ដូច្នេះដើម្បីឱ្យ $q_{ij}$ ស្មើ $p_{ij}$ តូចៗ វាបង្ខំឱ្យចំណុចដែលមិនស្រដៀងគ្នារុញចេញឱ្យឆ្ងាយពីគ្នាក្នុង $2\text{D}$ បង្កើតជាចង្កោមដាច់ៗស្អាត!
3. `TSNE` មិនរៀនអនុគមន៍បម្លែង Parametric ទេ ពោលគឺវារៀបចំទីតាំងចំណុច $N$ ដោយផ្ទាល់តាម Gradient Descent ដូច្នេះ **គ្មាន Method `.transform(X_new)`** សម្រាប់បំប្លែងទិន្នន័យ Production ថ្មីឡើយ! ដើម្បីប្រើក្នុង Supervised/Production Pipeline ត្រូវជំនួសដោយ **`PCA`**, **`KernelPCA`** ឬ **`UMAP`**។
4. **`n_neighbors`** គ្រប់គ្រងតុល្យភាព Local vs. Global Structure; **`min_dist`** គ្រប់គ្រងភាពណែននៃចំណុចក្នុងលំហទាប។ សម្រាប់ **UMAP + HDBSCAN** គួរកំណត់ **`min_dist = 0.0`** ដើម្បីបង្ហាប់ចំណុចក្នុងចង្កោមតែមួយឱ្យកាន់តែណែនជិតគ្នា ធ្វើឱ្យ HDBSCAN (Density-Based) ចាប់បំបែកចង្កោមបានច្បាស់ និងសុក្រឹតបំផុត!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (PCA Data Leakage)៖** ការ `fit` PCA លើ `X_all` ប្រើមធ្យមភាគ និងម៉ាទ្រីសកូវ៉ារ្យង់នៃ **Test Set** ដើម្បីកំណត់ទិសដៅអ័ក្ស Principal Axes ($\mathbf{V}_k$) ដែលជាការលេចធ្លាយព័ត៌មានរបាយទិន្នន័យ Test ចូលដំណាក់កាលហ្វឹកហាត់។ **កូដកែសម្រួល៖**
   ```python
   pipe = Pipeline([
       ("scaler", StandardScaler()),
       ("pca", PCA(n_components=10)),
       ("clf", LogisticRegression()),
   ])
   pipe.fit(X_train, y_train)
   ```
2. **ករណីទី ២ (t-SNE Misinterpretation)៖**
   * **ទំហំចង្កោម៖** ដោយសារ t-SNE លៃតម្រូវ $\sigma_i$ ដាច់ដោយឡែកសម្រាប់ចំណុចនីមួយៗឱ្យត្រូវនឹង `perplexity` ដូចគ្នា វានឹង **ពង្រីកចង្កោមណែនឱ្យធំ និងបង្រួមចង្កោមរង្វើលឱ្យតូច** ធ្វើឱ្យទំហំចង្កោមក្នុង $2\text{D}$ លែងឆ្លុះបញ្ចាំងពីវ៉ារ្យង់ដើម!
   * **ចម្ងាយរវាងចង្កោមឆ្ងាយៗ៖** ដោយសារ KL Divergence ដាក់ទម្ងន់ធ្ងន់លើតែគូចំណុចជិតគ្នា ($p_{ij}$ ធំ) ហើយព្រងើយកន្តើយចំពោះគូចំណុចឆ្ងាយគ្នា ($p_{ij} \approx 0$) ចម្ងាយរវាងចង្កោមដាច់ឆ្ងាយក្នុង t-SNE អាចប្រែប្រួលតាម `random_state` និង `perplexity`!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import time
import numpy as np
from sklearn.cluster import HDBSCAN, KMeans
from sklearn.datasets import load_digits
from sklearn.decomposition import PCA
from sklearn.metrics import adjusted_rand_score
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ MiniPCA ពីសូន្យដោយ NumPy SVD vs Scikit-Learn ---
class MiniPCA:
    def __init__(self, n_components: int = 10) -> None:
        self.n_components = n_components
        self.mean_: np.ndarray | None = None
        self.components_: np.ndarray | None = None
        self.explained_variance_ratio_: np.ndarray | None = None

    def fit(self, X: np.ndarray) -> "MiniPCA":
        self.mean_ = np.mean(X, axis=0)
        X_centered = X - self.mean_
        _, S, Vt = np.linalg.svd(X_centered, full_matrices=False)
        explained_vars = (S ** 2) / (len(X) - 1)
        total_var = float(np.sum(explained_vars))

        self.components_ = Vt[: self.n_components]
        self.explained_variance_ratio_ = explained_vars[: self.n_components] / total_var
        return self

    def transform(self, X: np.ndarray) -> np.ndarray:
        return (X - self.mean_) @ self.components_.T

    def inverse_transform(self, Z: np.ndarray) -> np.ndarray:
        return Z @ self.components_ + self.mean_

digits = load_digits()
X_s = StandardScaler().fit_transform(digits.data)

my_pca = MiniPCA(n_components=10).fit(X_s)
sk_pca = PCA(n_components=10, random_state=42).fit(X_s)

rec_my = my_pca.inverse_transform(my_pca.transform(X_s))
rec_sk = sk_pca.inverse_transform(sk_pca.transform(X_s))

print("=== Lab 1: From-Scratch NumPy SVD MiniPCA vs Scikit-Learn PCA ===")
print(f"EVR Exact Match             : {np.allclose(my_pca.explained_variance_ratio_, sk_pca.explained_variance_ratio_)}")
print(f"Reconstruction Exact Match  : {np.allclose(rec_my, rec_sk)}")
print(f"Top-10 Cumulative Variance  : {np.sum(my_pca.explained_variance_ratio_)*100:.2f}%\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Clustering លើ 64D ដើម ធៀបនឹងក្រោយកាត់វិមាត្រដោយ PCA(10D) ---
X_10d = sk_pca.transform(X_s)

print("=== Lab 2: Clustering Quality (ARI ↑) — Raw 64D vs PCA 10D (load_digits) ===")
for space_name, X_mat in [("Original 64D", X_s), ("PCA 10D     ", X_10d)]:
    t0 = time.perf_counter()
    km_lab = KMeans(n_clusters=10, init="k-means++", n_init=10, random_state=42).fit_predict(X_mat)
    t_km = (time.perf_counter() - t0) * 1000

    t0 = time.perf_counter()
    hdb_lab = HDBSCAN(min_cluster_size=25).fit_predict(X_mat)
    t_hdb = (time.perf_counter() - t0) * 1000

    print(
        f"  {space_name} | K-Means ARI: {adjusted_rand_score(digits.target, km_lab):.4f} ({t_km:5.1f}ms) | "
        f"HDBSCAN ARI: {adjusted_rand_score(digits.target, hdb_lab):.4f} (Noise: {np.sum(hdb_lab==-1):3d}, {t_hdb:5.1f}ms)"
    )
```