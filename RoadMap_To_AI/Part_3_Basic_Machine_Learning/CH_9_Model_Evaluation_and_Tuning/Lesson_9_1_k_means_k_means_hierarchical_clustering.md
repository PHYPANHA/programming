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

### មេរៀនទី ៩.១៖ ការបែងចែកចង្កោមទិន្នន័យ៖ K-Means, K-Means++, Hierarchical Clustering និងការវាយតម្លៃចង្កោម

*(Unsupervised Clustering: K-Means, K-Means++, Hierarchical Agglomerative Clustering, and Cluster Evaluation Metrics)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **SciPy (`scipy.cluster.hierarchy`)**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីគោលការណ៍នៃការរៀនគ្មានអ្នកណែនាំ (Unsupervised Learning)** និងក្បួនដោះស្រាយ **K-Means (Lloyd's Algorithm)** តាមរយៈអនុគមន៍គោលដៅ **WCSS / Inertia** ($J = \sum_{k=1}^{K}\sum_{\mathbf{x}_i \in C_k} \Vert\mathbf{x}_i - \boldsymbol{\mu}_k\Vert_2^2$) ព្រមទាំងយន្តការ **K-Means++ Initialization** ($P(\mathbf{x}) \propto D(\mathbf{x})^2$) ដើម្បីគេចពី Local Minima អន់ៗ។
2. **វិភាគដែនកំណត់ធរណីមាត្ររបស់ K-Means** (សម្មតិកម្មចង្កោមរាងស្វ៊ែរ វ៉ារ្យង់ស្មើគ្នា ភាពរសើបនឹង Outliers និងភាពចាំបាច់នៃ Feature Scaling) និងដឹងពីពេលណាត្រូវប្រើ **Mini-Batch K-Means** សម្រាប់ទិន្នន័យខ្នាតធំ។
3. **ពន្យល់ និងប្រៀបធៀប Hierarchical Agglomerative Clustering (HAC)** តាមរយៈដ្យាក្រាម **Dendrogram** និងលក្ខណៈវិនិច្ឆ័យតភ្ជាប់ទាំង $4$ (**Single**, **Complete**, **Average** និង **Ward's Linkage**)។
4. **វាយតម្លៃគុណភាពចង្កោមដោយគ្មានស្លាកគោលដៅ** ដោយប្រើ **Elbow Method**, **Silhouette Score** ($s(i) \in [-1, +1]$), **Davies-Bouldin Index (DBI)** និង **Adjusted Rand Index (ARI)** ព្រមទាំងអនុវត្តកូដជាក់ស្តែងសម្រាប់ Customer Segmentation (RFM) និង Vector Quantization។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងជំពូកទី ៧ និងទី ៨ យើងបានហ្វឹកហាត់ម៉ូដែល **Supervised Learning** ដែលមានស្លាកចម្លើយ $y_i$ ស្រាប់។ ប៉ុន្តែក្នុងពិភពពិត ទិន្នន័យជាង $80\%$ **គ្មានស្លាកគោលដៅទេ** ($\mathcal{D} = \{\mathbf{x}_1, \mathbf{x}_2, \dots, \mathbf{x}_N\}$)។ **ការបែងចែកចង្កោម (Clustering)** គឺជាភារកិច្ចស្នូលមួយនៃ **Unsupervised Learning** ដែលស្វែងរករចនាសម្ព័ន្ធក្រុមលាក់កំបាំង ដោយដាក់គំរូដែលស្រដៀងគ្នាឱ្យស្ថិតក្នុងចង្កោមតែមួយ (High Intra-Cluster Similarity) និងគំរូដែលខុសគ្នាឱ្យស្ថិតនៅចង្កោមផ្សេងគ្នា (Low Inter-Cluster Similarity) — ឧទាហរណ៍៖ ការបែងចែកក្រុមអតិថិជន (Customer Segmentation), ការបង្កើត Topic Clusters លើ Document Embeddings ក្នុងប្រព័ន្ធ RAG និងការបង្កើត IVF Centroids ក្នុង FAISS (មេរៀនទី ៦.៤)។

### ២.១ ក្បួនដោះស្រាយ K-Means (Lloyd's Algorithm) និងអនុគមន៍ Inertia

**K-Means** បែងចែកទិន្នន័យ $N$ ចំណុចក្នុងលំហ $\mathbb{R}^d$ ទៅជា $K$ ចង្កោមដាច់ដោយឡែកពីគ្នា $\{C_1, C_2, \dots, C_K\}$ ដែលចង្កោមនីមួយៗតំណាងដោយចំណុចកណ្តាល (**Centroid**) $\boldsymbol{\mu}_k \in \mathbb{R}^d$។

#### ១. អនុគមន៍គោលដៅ (Within-Cluster Sum of Squares — WCSS / Inertia)

K-Means ព្យាយាមបង្រួមផលបូកការ៉េចម្ងាយ Euclidean រវាងចំណុចនីមួយៗ និង Centroid នៃចង្កោមរបស់វា៖

$$J(C, \boldsymbol{\mu}) = \sum_{k=1}^{K} \sum_{\mathbf{x}_i \in C_k} \Vert \mathbf{x}_i - \boldsymbol{\mu}_k \Vert_2^2$$

#### ២. ដំណើរការវិលជុំ ២ ជំហាន (Lloyd's Alternating Minimization)

ដោយសារការរក Global Minimum នៃ $J$ គឺជាបញ្ហា **NP-Hard** ក្បួន Lloyd's Algorithm ដោះស្រាយជាជំហានឆ្លាស់គ្នា៖

1. **Initialization៖** ជ្រើសរើសចំណុចកណ្តាលដំបូង $\boldsymbol{\mu}_1, \dots, \boldsymbol{\mu}_K$។
2. **ជំហានទី ១ — Assignment Step (E-like Step)៖** ភ្ជាប់ចំណុច $\mathbf{x}_i$ នីមួយៗទៅកាន់ Centroid ដែលនៅជិតបំផុត (បង្កើតជាតំបន់ **Voronoi Cells**)៖
   $$c_i = \arg\min_{k \in \{1, \dots, K\}} \Vert \mathbf{x}_i - \boldsymbol{\mu}_k \Vert_2^2$$
3. **ជំហានទី ២ — Update Step (M-like Step)៖** គណនាទីតាំង Centroid ថ្មីជាមធ្យមភាគនព្វន្តនៃគ្រប់ចំណុចក្នុងចង្កោម $C_k$៖
   $$\boldsymbol{\mu}_k = \frac{1}{\vert C_k \vert} \sum_{\mathbf{x}_i \in C_k} \mathbf{x}_i$$
4. **Convergence៖** ធ្វើឡើងវិញជំហានទី $1$ និងទី $2$ រហូតដល់ Centroids លែងផ្លាស់ទី ($\Vert\boldsymbol{\mu}_k^{(t)} - \boldsymbol{\mu}_k^{(t-1)}\Vert_2 < \text{tol}$)។

* **ភាពស្មុគស្មាញគណនា៖** $O(I \cdot N \cdot K \cdot d)$ ដែល $I$ ជាចំនួនជុំវិល (លឿនជាលីនែអ៊ែរតាម $N$)។ សម្រាប់ទិន្នន័យធំមហាសាល ($N > 10^5$) គេប្រើ **`MiniBatchKMeans`** ដែលកែសម្រួល Centroids ដោយប្រើ Mini-batches ចៃដន្យ លឿនជាង $5\times$–$20\times$ និងស៊ី RAM តិចជាងឆ្ងាយ។

### ២.២ ការជ្រើសរើសចំណុចកណ្តាលដំបូង K-Means++ និងដែនកំណត់របស់ K-Means

#### ១. ហេតុអ្វី K-Means++ (`init="k-means++"`) ប្រសើរជាង Random Initialization?

អនុគមន៍ $J$ នៃ K-Means ជាអនុគមន៍ **Non-Convex** ដូច្នេះប្រសិនបើចាប់ផ្តើម Centroids ដោយចៃដន្យសុទ្ធសាធ (`init="random"`) ចំណុចកណ្តាល $2$ អាចធ្លាក់នៅជិតគ្នាក្នុងចង្កោមតែមួយ ធ្វើឱ្យជាប់គាំងក្នុង **Local Minimum អន់**។

**K-Means++ (Arthur & Vassilvitskii, 2007)** ដោះស្រាយបញ្ហានេះដោយជ្រើសរើស Centroids ដំបូងឱ្យ **នៅឆ្ងាយពីគ្នាបំផុតតាមប្រូបាប៊ីលីតេ**៖

1. ជ្រើសរើស $\boldsymbol{\mu}_1$ ដោយចៃដន្យស្មើភាពពីទិន្នន័យ។
2. សម្រាប់ចំណុច $\mathbf{x}_i$ នីមួយៗ គណនាចម្ងាយខ្លីបំផុត $D(\mathbf{x}_i) = \min_{j} \Vert \mathbf{x}_i - \boldsymbol{\mu}_j \Vert_2$ ទៅកាន់ Centroid ដែលបានជ្រើសរួច។
3. ជ្រើសរើស Centroid បន្ទាប់ដោយប្រូបាប៊ីលីតេសមាមាត្រនឹង **ការ៉េនៃចម្ងាយ**៖
   $$P(\mathbf{x}_i) = \frac{D(\mathbf{x}_i)^2}{\sum_{m=1}^{N} D(\mathbf{x}_m)^2}$$
4. ធ្វើឡើងវិញរហូតគ្រប់ $K$ Centroids (ហើយ Scikit-Learn ក៏រត់ `n_init` ដងពីចំណុចចាប់ផ្តើមផ្សេងៗ រួចយកលទ្ធផលដែលមាន Inertia ទាបបំផុត!)។

#### ២. ដែនកំណត់ធរណីមាត្រទាំង ៤ របស់ K-Means

1. **ត្រូវកំណត់ $K$ ជាមុន៖** ក្បួនដោះស្រាយមិនអាចរកចំនួនចង្កោម $K$ ដោយស្វ័យប្រវត្តិទេ។
2. **សម្មតិកម្មចង្កោមរាងស្វ៊ែរ (Spherical / Isotropic) និងទំហំប្រហាក់ប្រហែលគ្នា៖** K-Means បរាជ័យលើចង្កោមរាងអឌ្ឍចន្ទ (`make_moons`), រាងរង្វង់ត្រួតគ្នា (`make_circles`) ឬរាងពងក្រពើទ្រវែងខ្លាំង (Anisotropic)។
3. **រសើបខ្លាំងចំពោះ Outliers៖** ដោយសារប្រើមធ្យមភាគ ($\boldsymbol{\mu}_k$) និងការ៉េចម្ងាយ Euclidean, Outlier តែ $1$ ចំណុចអាចទាញ Centroid ឱ្យឃ្លាតឆ្ងាយពីចំណុចកណ្តាលពិត។
4. **ត្រូវការ Feature Scaling ជាកំហិត (`StandardScaler` / `RobustScaler`)៖** ជួរឈរដែលមានខ្នាតធំ (ឧ. ប្រាក់ចំណូល $\$100,000$) នឹងគ្របដណ្តប់លើជួរឈរខ្នាតតូច (ឧ. អាយុ $30$) ក្នុងការគណនាចម្ងាយ Euclidean!

### ២.៣ Hierarchical Agglomerative Clustering (HAC) និង Dendrograms

ខុសពី K-Means ដែលត្រូវបញ្ជាក់ $K$ តាំងពីដំបូង, **Hierarchical Agglomerative Clustering (Bottom-Up)** បង្កើតដើមឈើឋានានុក្រមនៃចង្កោម (**Dendrogram**) ដោយ៖

1. ចាប់ផ្តើមដោយចាត់ទុកចំណុចនីមួយៗជាចង្កោមដាច់ដោយឡែក ($N$ ចង្កោម)។
2. នៅរាល់ជំហាន ច្របាច់បញ្ចូល (Merge) គូចង្កោម $2$ ដែល **ជិតគ្នាបំផុត** តាមលក្ខណៈវិនិច្ឆ័យតភ្ជាប់ (**Linkage Criterion**)។
3. បន្តច្របាច់បញ្ចូលរហូតសល់តែ $1$ ចង្កោមធំតែមួយ — រួចយើងអាច **កាត់ Dendrogram** ត្រង់កម្ពស់ណាមួយដើម្បីបានចំនួនចង្កោម $K$ ដែលចង់បាន!

```
  Distance (Height)
    8.0 |                 ┌──────────────┴──────────────┐
    5.0 |                 │                             │  <-- កាត់ត្រង់នេះ (Height=4.5) => K = 2 ចង្កោម!
    3.0 |        ┌────────┴────────┐                    │
    1.0 |     ┌──┴──┐           ┌──┴──┐              ┌──┴──┐
    0.0 |    x1     x2         x3     x4            x5     x6
```

#### លក្ខណៈវិនិច្ឆ័យតភ្ជាប់ទាំង ៤ (Linkage Criteria)

| ប្រភេទ Linkage | និយមន័យចម្ងាយរវាងចង្កោម $A$ និង $B$ | ចំណុចខ្លាំង និងចំណុចខ្សោយ |
| :--- | :--- | :--- |
| **Single Linkage** | $\min_{\mathbf{x}\in A, \mathbf{y}\in B} d(\mathbf{x}, \mathbf{y})$ (គូជិតបំផុត) | អាចចាប់ចង្កោមរាងកោង/វែង (`make_moons`) ប៉ុន្តែងាយរង **Chaining Effect** ពេលមាន Noise |
| **Complete Linkage** | $\max_{\mathbf{x}\in A, \mathbf{y}\in B} d(\mathbf{x}, \mathbf{y})$ (គូឆ្ងាយបំផុត) | បង្កើតចង្កោមតូចណែន (Compact) គ្មាន Chaining ប៉ុន្តែរសើបនឹង Outliers |
| **Average Linkage** | $\frac{1}{\vert A\vert \vert B\vert}\sum_{\mathbf{x}\in A}\sum_{\mathbf{y}\in B} d(\mathbf{x}, \mathbf{y})$ | តុល្យភាពល្អរវាង Single និង Complete (គាំទ្រ Cosine Distance) |
| **Ward's Linkage** *(Default)* | ការកើនឡើងនៃ **WCSS / Inertia** ពេលផ្សំ $A \cup B$ | **ល្អបំផុតសម្រាប់ចង្កោមរាងស្វ៊ែរទូទៅ** (ទាមទារ Euclidean Distance ប៉ុណ្ណោះ) |

* **ដែនកំណត់ Scalability នៃ HAC៖** ដោយសារត្រូវគណនា និងរក្សាទុកម៉ាទ្រីសចម្ងាយគូ (Pairwise Distance Matrix) ទំហំ $N \times N$, Hierarchical Clustering មាន Space Complexity $O(N^2)$ និង Time Complexity $O(N^2 \log N)$ ដល់ $O(N^3)$ $\implies$ **មិនសមស្របសម្រាប់ទិន្នន័យធំ ($N > 20,000$)** ឡើយ!

### ២.៤ រង្វាស់វាយតម្លៃគុណភាពចង្កោម (Cluster Evaluation Metrics)

ដោយសារគ្មានស្លាក $y$ ពិតប្រាកដ យើងប្រើ **Internal Validation Metrics** ដើម្បីជ្រើសរើស $K$ ល្អបំផុត៖

1. **Elbow Method (តាម Inertia / WCSS)៖** គូសក្រាហ្វ $J(K)$ ធៀបនឹង $K = 1, 2, \dots, 10$។ ត្រូវចងចាំថា **$J(K)$ តែងតែថយចុះជាលំដាប់រហូតដល់ $0$ នៅពេល $K = N$!** ដូច្នេះយើងមិនយក $K$ ដែលធ្វើឱ្យ Inertia តូចបំផុតទេ គឺយកត្រង់ **"ចំណុចកែងដៃ (Elbow)"** ដែលអត្រាថយចុះចាប់ផ្តើមរាបស្មើ។
2. **Silhouette Score ($s(i) \in [-1, +1]$ — កាន់តែខ្ពស់ កាន់តែល្អ!)៖**
   សម្រាប់ចំណុច $\mathbf{x}_i$ នីមួយៗ តាង៖
   * $a(i)$៖ ចម្ងាយមធ្យមពី $\mathbf{x}_i$ ទៅគ្រប់ចំណុចផ្សេងទៀតក្នុង **ចង្កោមដូចគ្នា** (Intra-cluster cohesion)។
   * $b(i)$៖ ចម្ងាយមធ្យមពី $\mathbf{x}_i$ ទៅគ្រប់ចំណុចនៃ **ចង្កោមជិតខាងបំផុត** (Nearest-cluster separation)។
   $$s(i) = \frac{b(i) - a(i)}{\max\big(a(i), \; b(i)\big)}$$
   * $s(i) \approx +1$៖ ចំណុចស្ថិតនៅចំចង្កោមត្រឹមត្រូវ និងដាច់ឆ្ងាយពីចង្កោមដទៃ។
   * $s(i) \approx 0$៖ ចំណុចស្ថិតនៅជាប់ព្រំដែនរវាងចង្កោម $2$។
   * $s(i) < 0$៖ ចំណុចទំនងជាត្រូវបានដាក់ចូល **ចង្កោមខុស!**
3. **Davies-Bouldin Index (DBI — កាន់តែទាប កាន់តែល្អ, ល្អបំផុត $= 0$)៖** វាស់សមាមាត្ររវាងទំហំផ្ទៃក្នុងចង្កោម និងចម្ងាយរវាងចង្កោម (លឿនជាង Silhouette ច្រើនព្រោះមិនបាច់គណនា $O(N^2)$ Pairwise Distances!)។
4. **Adjusted Rand Index (ARI $\in [-1, +1]$ — External Metric)៖** ប្រើតែក្នុងការពិសោធន៍/Benchmark ពេលយើងមាន Ground-Truth Labels ដើម្បីវាស់ភាពស្របគ្នារវាងចង្កោមដែលរកឃើញ និងស្លាកពិត (កែតម្រូវភាពចៃដន្យ៖ $0$ = ចៃដន្យ, $1$ = ត្រូវ $100\%$)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ K-Means++ Customer Segmentation (RFM), Scaling Impact, Elbow & Silhouette Selection

```python
import numpy as np
import pandas as pd
from sklearn.cluster import KMeans
from sklearn.metrics import davies_bouldin_score, silhouette_score
from sklearn.preprocessing import StandardScaler

# ១. បង្កើតទិន្នន័យអតិថិជន RFM (Recency=ថ្ងៃ, Frequency=ដង, Monetary=ដុល្លារ — ខ្នាតខុសគ្នាខ្លាំង!)
rng = np.random.default_rng(42)
# ក្រុម ៣៖ VIP (ទិញញឹក-ចំណាយធំ), Regular (មធ្យម), At-Risk/Inactive (ខានទិញយូរ-ចំណាយតិច)
vip = np.column_stack([rng.normal(8, 4, 120), rng.normal(25, 5, 120), rng.normal(3500, 600, 120)])
reg = np.column_stack([rng.normal(35, 10, 200), rng.normal(10, 3, 200), rng.normal(900, 220, 200)])
churn = np.column_stack([rng.normal(140, 25, 180), rng.normal(2, 1, 180), rng.normal(150, 50, 180)])

rfm_raw = np.clip(np.vstack([vip, reg, churn]), a_min=1.0, a_max=None)
df_rfm = pd.DataFrame(rfm_raw, columns=["recency_days", "frequency", "monetary_usd"])

# ២. ត្រូវតែធ្វើ Feature Scaling មុន K-Means!
scaler = StandardScaler()
X_scaled = scaler.fit_transform(df_rfm)

# ៣. ស្វែងរក K ល្អបំផុត (K = 2..7) ដោយផ្សំ Elbow (Inertia) + Silhouette + Davies-Bouldin
print("=== ១. Optimal K Selection on Scaled RFM Customer Data ===")
print(f"{'K':>3} | {'Inertia (WCSS)':>14} | {'Silhouette (↑)':>14} | {'Davies-Bouldin (↓)':>18}")
print("-" * 58)
best_k, best_sil = 2, -1.0
for k in range(2, 8):
    km = KMeans(n_clusters=k, init="k-means++", n_init=10, random_state=42)
    labels = km.fit_predict(X_scaled)
    sil = float(silhouette_score(X_scaled, labels))
    dbi = float(davies_bouldin_score(X_scaled, labels))
    print(f"{k:3d} | {km.inertia_:14.1f} | {sil:14.4f} | {dbi:18.4f}")
    if sil > best_sil:
        best_sil, best_k = sil, k

# ៤. ហ្វឹកហាត់ម៉ូដែលចុងក្រោយត្រង់ K* និងបកស្រាយប្រវត្តិរូបចង្កោមក្នុងខ្នាតដើម (Cluster Profiling)
final_km = KMeans(n_clusters=best_k, init="k-means++", n_init=10, random_state=42)
df_rfm["cluster"] = final_km.fit_predict(X_scaled)

print(f"\n=== ២. Cluster Business Profiles at Optimal K = {best_k} (Original Scale Means) ===")
print(df_rfm.groupby("cluster").agg(["count", "mean"]).round(1))
```

---

### ៣.២ Hierarchical Agglomerative Clustering: Linkage Comparison (`make_blobs` vs `make_moons`) & SciPy Dendrogram Linkage Matrix

```python
import numpy as np
from scipy.cluster.hierarchy import fcluster, linkage
from sklearn.cluster import AgglomerativeClustering, KMeans
from sklearn.datasets import make_moons
from sklearn.metrics import adjusted_rand_score
from sklearn.preprocessing import StandardScaler

# ១. សាកល្បងលើទិន្នន័យរាងអឌ្ឍចន្ទ (Non-Spherical: make_moons) ដើម្បីប្រៀបធៀប K-Means vs HAC Linkages
X_moons, y_true = make_moons(n_samples=400, noise=0.06, random_state=42)
X_moons_s = StandardScaler().fit_transform(X_moons)

print("=== ១. Non-Spherical Clustering (make_moons): K-Means vs HAC Linkages (ARI ↑) ===")
km_labels = KMeans(n_clusters=2, init="k-means++", n_init=10, random_state=42).fit_predict(X_moons_s)
print(f"  K-Means (Spherical)       | ARI vs Ground Truth: {adjusted_rand_score(y_true, km_labels):.4f}")

for link_method in ["ward", "complete", "average", "single"]:
    hac = AgglomerativeClustering(n_clusters=2, linkage=link_method)
    hac_labels = hac.fit_predict(X_moons_s)
    ari = adjusted_rand_score(y_true, hac_labels)
    print(f"  HAC (linkage={link_method:8})    | ARI vs Ground Truth: {ari:.4f}")

# ២. ប្រើ SciPy linkage() ដើម្បីគណនា Dendrogram Merge History និងកាត់ចង្កោមតាមកម្ពស់ (Height Cut)
Z = linkage(X_scaled[:100], method="ward")  # Z មានទម្រង់ (N-1, 4): [cluster_1, cluster_2, distance, sample_count]
cut_labels = fcluster(Z, t=10.0, criterion="distance")
print(f"\n=== ២. SciPy Ward Linkage Matrix (First 100 RFM Customers) ===")
print(f"  Linkage Matrix Shape : {Z.shape} (99 merges for 100 points)")
print(f"  Last 3 Merge Heights : {np.round(Z[-3:, 2], 2).tolist()}")
print(f"  Clusters at cut t=10 : {len(np.unique(cut_labels))} clusters found")
```

* **ការសង្កេតដ៏សំខាន់៖** លើទិន្នន័យរាងអឌ្ឍចន្ទ `make_moons`, **K-Means** និង **Ward Linkage** បរាជ័យ ($\text{ARI} \approx 0.45$–$0.50$) ព្រោះពួកវាសន្មតចង្កោមរាងស្វ៊ែរ! ចំណែក **Single Linkage** ចាប់រាងកោងនៃ `make_moons` បានល្អឥតខ្ចោះ ($\text{ARI} = 1.0000$) នៅពេល Noise ទាប!

---

### ៣.៣ ការប្រៀបធៀបល្បឿន៖ Standard K-Means ធៀបនឹង `MiniBatchKMeans` លើទិន្នន័យធំ

```python
import time
import numpy as np
from sklearn.cluster import KMeans, MiniBatchKMeans
from sklearn.datasets import make_blobs

X_big, _ = make_blobs(n_samples=80_000, n_features=20, centers=10, cluster_std=1.5, random_state=42)

t0 = time.perf_counter()
km_full = KMeans(n_clusters=10, init="k-means++", n_init=3, random_state=42).fit(X_big)
t_full = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
km_mini = MiniBatchKMeans(n_clusters=10, init="k-means++", batch_size=2048, n_init=3, random_state=42).fit(X_big)
t_mini = (time.perf_counter() - t0) * 1000

print("=== Speed Benchmark (N = 80,000, d = 20, K = 10) ===")
print(f"Full K-Means       | Fit Time: {t_full:7.1f} ms | Inertia: {km_full.inertia_:,.0f}")
print(f"MiniBatch K-Means  | Fit Time: {t_mini:7.1f} ms | Inertia: {km_mini.inertia_:,.0f} (លឿនជាង {t_full / t_mini:.1f}x!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **K-Means** បង្រួម **Inertia (WCSS)** តាមរយៈជំហានឆ្លាស់គ្នា Assignment–Update (Lloyd's Algorithm) ហើយប្រើ **`init="k-means++"`** ដើម្បីចែកចាយ Centroids ដំបូងឱ្យឆ្ងាយពីគ្នា។ វា **ត្រូវការ Feature Scaling ជាកំហិត** ហើយប្រើ **`MiniBatchKMeans`** ពេល $N$ ធំខ្លាំង។
* **Hierarchical Agglomerative Clustering (HAC)** បង្កើតដើមឈើ **Dendrogram** ពីក្រោមឡើងលើ (មិនបាច់កំណត់ $K$ ជាមុន) ដោយជ្រើសរើស **Ward Linkage** សម្រាប់ចង្កោមស្វ៊ែរ ឬ **Average/Single Linkage** សម្រាប់រាងពិសេស ប៉ុន្តែវាមានដែនកំណត់ $O(N^2)$ ក្នុង RAM។
* ដើម្បីជ្រើសរើស $K$ ដ៏ល្អបំផុត ត្រូវផ្សំ **Elbow Method (Inertia)**, **Silhouette Score** ($\in [-1, +1]$, កាន់តែខ្ពស់កាន់តែល្អ) និង **Davies-Bouldin Index** (កាន់តែទាបកាន់តែល្អ) ជាមួយការបកស្រាយអាជីវកម្ម (Cluster Profiling)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ឧបមាថាចំណុច $\mathbf{x}_i$ មួយមានចម្ងាយមធ្យមទៅកាន់ចំណុចផ្សេងទៀតក្នុងចង្កោមរបស់វា $a(i) = 1.5$ និងចម្ងាយមធ្យមទៅកាន់ចង្កោមជិតខាងបំផុត $b(i) = 6.0$៖
   * ក) គណនាដោយដៃនូវ **Silhouette Score** $s(i)$ នៃចំណុចនេះ។
   * ខ) តើចំណុចមួយផ្សេងទៀតដែលមាន $a(j) = 4.0$ និង $b(j) = 2.0$ មាន $s(j)$ ស្មើប៉ុន្មាន ហើយតម្លៃនោះបង្ហាញពីអ្វី?
2. ពន្យល់ពីរបៀបដែល **K-Means++** ជ្រើសរើស Centroids ដំបូង ($P(\mathbf{x}_i) \propto D(\mathbf{x}_i)^2$) និងមូលហេតុដែលវាប្រសើរជាងការជ្រើសរើសដោយចៃដន្យសុទ្ធ (`init="random"`)។
3. ហេតុអ្វីបានជា **Hierarchical Agglomerative Clustering** មិនអាចដំណើរការបានដោយផ្ទាល់លើទិន្នន័យ $N = 1,000,000$ ជួរដេកលើម៉ាស៊ីន RAM $16\text{ GB}$? ចូរប៉ាន់ស្មានទំហំ RAM នៃ Pairwise Distance Matrix ទំហំ $N \times N$ ជា `float64` ($8\text{ bytes}$)។
4. ហេតុអ្វីបានជា **Ward's Linkage** ទាមទារឱ្យប្រើ **Euclidean Distance** តែមួយគត់ មិនអាចប្រើជាមួយ Cosine Distance ឬ Manhattan Distance បានទេ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Inertia Monotonic Decrease Trap)៖** និស្សិតម្នាក់សរសេរកូដស្វែងរក $K$ ល្អបំផុតដោយរើសយក $K$ ដែលធ្វើឱ្យ `km.inertia_` **តូចជាងគេបំផុត** ក្នុងចំណោម $K \in \{2, 3, \dots, 50\}$ ហើយកម្មវិធីតែងតែរើសយក $K = 50$ ជានិច្ច!
* **សំណួរ៖** ហេតុអ្វីបានជា `km.inertia_` តែងតែតូចបំផុតត្រង់ $K$ ធំបំផុត? តើរង្វាស់ណាមួយដែលគួរប្រើដើម្បីស្វែងរក $K^*$ ដោយស្វ័យប្រវត្តិជំនួសឱ្យ $\arg\min_K \text{Inertia}(K)$?

**ករណីទី ២ (K-Means បរាជ័យដោយសារភ្លេច Feature Scaling)៖** វិស្វករម្នាក់បែងចែកក្រុមអតិថិជនលើតារាង RFM (`recency_days` $[1, 180]$, `frequency` $[1, 30]$, `monetary_usd` $[100, 5000]$) ដោយហៅ `KMeans(n_clusters=3).fit(df_rfm)` ផ្ទាល់ដោយមិនប្រើ `StandardScaler`។ លទ្ធផលបង្ហាញថាចង្កោមទាំង $3$ ត្រូវបានបែងចែក **តាមតែជួរឈរ `monetary_usd` តែមួយមុខគត់** ដោយព្រងើយកន្តើយទាំងស្រុងចំពោះ `recency_days` និង `frequency`!
* **សំណួរ៖** ពន្យល់តាមរូបមន្តចម្ងាយ Euclidean ពីមូលហេតុដែល `monetary_usd` គ្របដណ្តប់លើជួរឈរទាំងពីរផ្សេងទៀត និងបង្ហាញវិធីកែសម្រួលត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរក្បួនដោះស្រាយ K-Means — Lloyd's Algorithm ពីសូន្យដោយ NumPy)៖**
   * សរសេរថ្នាក់ `MiniKMeans(n_clusters=3, max_iter=100, tol=1e-4, random_state=42)` ដោយប្រើតែ **NumPy Vectorization** (គ្មាន `for` loop លើជួរដេក $N$ ទេ — ប្រើ Broadcasting ដើម្បីគណនាចម្ងាយពីគ្រប់ចំណុចទៅគ្រប់ Centroids ក្នុងពេលតែមួយ!)។
   * ផ្ទៀងផ្ទាត់លើ `make_blobs(n_samples=600, centers=3, random_state=42)` ដោយប្រៀបធៀប **Inertia** និង **ARI** ធៀបនឹង `sklearn.cluster.KMeans`។
2. **លំហាត់ទី ២ (ការប្រៀបធៀបគុណភាពចង្កោមពេលគ្មាន Scaling ធៀបនឹងពេលមាន Scaling លើទិន្នន័យ `load_wine()`)៖**
   * ប្រើសំណុំទិន្នន័យពិត `load_wine()` ($3$ ប្រភេទស្រា, Features មានខ្នាតខុសគ្នាដល់ $1,000\times$)។
   * ហ្វឹកហាត់ `KMeans(n_clusters=3)` និង `AgglomerativeClustering(n_clusters=3, linkage="ward")` ទាំងលើទិន្នន័យឆៅ (Raw) និងទិន្នន័យ Standardized (`StandardScaler`) រួចប្រៀបធៀប **Adjusted Rand Index (ARI)** ធៀបនឹងស្លាកពិត `data.target`!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា Silhouette Score ដោយដៃ៖
   * **ក)** $s(i) = \frac{b(i) - a(i)}{\max(a(i), b(i))} = \frac{6.0 - 1.5}{\max(1.5, 6.0)} = \frac{4.5}{6.0} = \mathbf{+0.75}$ (ល្អខ្លាំង — ចំណុចស្ថិតនៅយ៉ាងច្បាស់ក្នុងចង្កោមត្រឹមត្រូវ)។
   * **ខ)** $s(j) = \frac{2.0 - 4.0}{\max(4.0, 2.0)} = \frac{-2.0}{4.0} = \mathbf{-0.50}$ (អវិជ្ជមាន — ចំណុច $\mathbf{x}_j$ នៅជិតចង្កោមដទៃជាងចង្កោមខ្លួនឯង ពោលគឺត្រូវបានចាត់ចូល **ចង្កោមខុស!**)។
2. **K-Means++** ជ្រើសរើស Centroid បន្ទាប់ដោយប្រូបាប៊ីលីតេ $P(\mathbf{x}_i) \propto D(\mathbf{x}_i)^2$ ដែលផ្តល់ឱកាសខ្ពស់បំផុតដល់ចំណុចដែលស្ថិតនៅ **ឆ្ងាយពី Centroids ដែលមានស្រាប់**។ វិធីនេះធានាថា Centroids ដំបូងរាយប៉ាយគ្របដណ្តប់គ្រប់ចង្កោមធម្មជាតិ ជួយឱ្យ K-Means រួមគ្នាលឿនជាង និងទទួលបាន Inertia ទាបជាង `init="random"` យ៉ាងជាប់លាប់។
3. Pairwise Distance Matrix សម្រាប់ $N = 10^6$ មានធាតុ $N^2 = 10^{12}$ ធាតុ។ ជា `float64` ($8\text{ bytes}$) វាត្រូវការ RAM៖
   $$\text{RAM} = \frac{10^{12} \times 8}{1024^4} \approx \mathbf{7.28\text{ TB}}$$
   (ធំហួសម៉ាស៊ីន RAM $16\text{ GB}$ រាប់រយដង!)។
4. **Ward's Linkage** បង្រួមការកើនឡើងនៃផលបូកការ៉េចម្ងាយពីចំណុចកណ្តាល (Within-Cluster Variance / WCSS) ដែលតាមពិជគណិតត្រូវបានកំណត់ដោយផ្អែកលើ **Squared Euclidean Distance** ប៉ុណ្ណោះ។ សម្រាប់ Cosine ឬ Manhattan Distance ត្រូវប្រើ `average` ឬ `complete` linkage ជំនួសវិញ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Inertia Trap)៖** ការបន្ថែម Centroid ថ្មីតែងតែបង្រួមចម្ងាយទៅកាន់ Centroid ជិតបំផុត ដូច្នេះ Inertia ថយចុះជាលំដាប់រហូតដល់ $0$ នៅពេល $K = N$។ ដើម្បីជ្រើសរើស $K^*$ ដោយស្វ័យប្រវត្តិ ត្រូវប្រើ **$\arg\max_K \text{Silhouette}(K)$** ឬ **$\arg\min_K \text{Davies-Bouldin}(K)$** (រួមផ្សំជាមួយ Elbow Plot)។
2. **ករណីទី ២ (Unscaled K-Means)៖** ក្នុងរូបមន្តការ៉េចម្ងាយ Euclidean $(\Delta \text{monetary})^2 \sim (1000)^2 = 10^6$ ខណៈ $(\Delta \text{frequency})^2 \sim (10)^2 = 100$ (ខុសគ្នា $10,000$ ដង!)។ ដំណោះស្រាយ៖ ប្រើ `Pipeline([("scaler", StandardScaler()), ("km", KMeans(n_clusters=3, init="k-means++", n_init=10, random_state=42))])` (ឬប្រើ `log1p` + `RobustScaler` បើមាន Outliers ធ្ងន់ធ្ងរ)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.cluster import AgglomerativeClustering, KMeans
from sklearn.datasets import load_wine, make_blobs
from sklearn.metrics import adjusted_rand_score
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Vectorized K-Means (Lloyd's Algorithm) ពីសូន្យដោយ NumPy ---
class MiniKMeans:
    def __init__(self, n_clusters: int = 3, max_iter: int = 100, tol: float = 1e-4, random_state: int = 42) -> None:
        self.n_clusters = n_clusters
        self.max_iter = max_iter
        self.tol = tol
        self.random_state = random_state
        self.cluster_centers_: np.ndarray | None = None
        self.labels_: np.ndarray | None = None
        self.inertia_: float = 0.0

    def fit(self, X: np.ndarray) -> "MiniKMeans":
        rng = np.random.default_rng(self.random_state)
        # ចាប់ផ្តើមដោយជ្រើសរើស K ចំណុចប្លែកគ្នាពីទិន្នន័យ
        init_idx = rng.choice(len(X), size=self.n_clusters, replace=False)
        centers = X[init_idx].astype(np.float64).copy()

        for _ in range(self.max_iter):
            # ជំហាន ១ (Assignment): Broadcasting (N, 1, d) - (1, K, d) -> (N, K)
            sq_dists = np.sum((X[:, np.newaxis, :] - centers[np.newaxis, :, :]) ** 2, axis=2)
            labels = np.argmin(sq_dists, axis=1)

            # ជំហាន ២ (Update): គណនាមធ្យមភាគថ្មីសម្រាប់ចង្កោមនីមួយៗ
            new_centers = np.array([
                X[labels == k].mean(axis=0) if np.any(labels == k) else centers[k]
                for k in range(self.n_clusters)
            ])
            shift = float(np.linalg.norm(new_centers - centers))
            centers = new_centers
            if shift < self.tol:
                break

        final_sq_dists = np.sum((X[:, np.newaxis, :] - centers[np.newaxis, :, :]) ** 2, axis=2)
        self.cluster_centers_ = centers
        self.labels_ = np.argmin(final_sq_dists, axis=1)
        self.inertia_ = float(np.sum(np.min(final_sq_dists, axis=1)))
        return self

X_b, y_b = make_blobs(n_samples=600, centers=3, cluster_std=1.2, random_state=42)
my_km = MiniKMeans(n_clusters=3, random_state=42).fit(X_b)
sk_km = KMeans(n_clusters=3, init="k-means++", n_init=10, random_state=42).fit(X_b)

print("=== Lab 1: From-Scratch Vectorized MiniKMeans vs Scikit-Learn ===")
print(f"MiniKMeans   -> Inertia: {my_km.inertia_:8.2f} | ARI vs True: {adjusted_rand_score(y_b, my_km.labels_):.4f}")
print(f"Scikit-Learn -> Inertia: {sk_km.inertia_:8.2f} | ARI vs True: {adjusted_rand_score(y_b, sk_km.labels_):.4f}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ផលប៉ះពាល់នៃ Scaling លើ K-Means & Ward HAC (Wine Dataset) ---
wine = load_wine()
X_w_raw, y_w = wine.data, wine.target
X_w_scaled = StandardScaler().fit_transform(X_w_raw)

print("=== Lab 2: Impact of StandardScaler on Wine Clustering (Adjusted Rand Index ↑) ===")
for prep_name, X_data in [("Raw (Unscaled)", X_w_raw), ("StandardScaled", X_w_scaled)]:
    km_ari = adjusted_rand_score(y_w, KMeans(n_clusters=3, init="k-means++", n_init=10, random_state=42).fit_predict(X_data))
    hac_ari = adjusted_rand_score(y_w, AgglomerativeClustering(n_clusters=3, linkage="ward").fit_predict(X_data))
    print(f"  {prep_name:15} | K-Means ARI: {km_ari:.4f} | Ward HAC ARI: {hac_ari:.4f}")
```