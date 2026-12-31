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

### មេរៀនទី ៩.២៖ ការបែងចែកចង្កោមតាមដង់ស៊ីតេ និងប្រូបាប៊ីលីតេ៖ DBSCAN, HDBSCAN និង Gaussian Mixture Models (GMM)

*(Density-Based and Probabilistic Clustering: DBSCAN, HDBSCAN, and Gaussian Mixture Models with the EM Algorithm)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn** (`DBSCAN`, `HDBSCAN`, `GaussianMixture`, `NearestNeighbors`), **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីគោលការណ៍នៃ Density-Based Clustering (DBSCAN)** តាមរយៈប៉ារ៉ាម៉ែត្រ $(\varepsilon, \text{min\_samples})$ និងការបែងចែកចំណុចទាំង $3$ ប្រភេទ (**Core Point**, **Border Point** និង **Noise / Outlier Point** ស្លាក `-1`) ព្រមទាំងវិធីជ្រើសរើស $\varepsilon$ តាម **k-Distance Graph**។
2. **វិភាគដែនកំណត់របស់ DBSCAN លើចង្កោមដែលមានដង់ស៊ីតេខុសគ្នា (Varying Densities)** និងពន្យល់ពីរបៀបដែល **HDBSCAN** (Hierarchical DBSCAN) ដោះស្រាយបញ្ហានេះដោយស្វ័យប្រវត្តិដោយមិនចាំបាច់លៃតម្រូវ $\varepsilon$។
3. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Gaussian Mixture Models (GMM)** ($p(\mathbf{x}) = \sum_{k=1}^{K} \pi_k \mathcal{N}(\mathbf{x} \mid \boldsymbol{\mu}_k, \mathbf{\Sigma}_k)$), ដំណើរការ **Expectation-Maximization (EM) Algorithm** (E-Step Responsibilities និង M-Step Parameter Updates), ប្រភេទ Covariance (`full`, `tied`, `diag`, `spherical`) និងការជ្រើសរើស $K$ តាម **AIC / BIC**។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`DBSCAN`, `HDBSCAN`, `GaussianMixture`)** ដើម្បីបែងចែកចង្កោមរាងស្មុគស្មាញ (`make_moons`, Anisotropic Ellipses), រក Outliers ដោយស្វ័យប្រវត្តិ, ធ្វើ Soft Clustering និងបង្កើតទិន្នន័យសប្បនិម្មិតថ្មី (**Generative Sampling**)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ៩.១ យើងបានឃើញដែនកំណត់ធ្ងន់ធ្ងរទាំង $3$ របស់ **K-Means**៖ (១) ត្រូវកំណត់ចំនួនចង្កោម $K$ ជាមុន, (២) បង្ខំឱ្យចង្កោមមានរាងស្វ៊ែរទំហំស្មើគ្នា (បរាជ័យលើរាងអឌ្ឍចន្ទ ឬរាងពងក្រពើទ្រវែង) និង (៣) បង្ខំចំណុច Outlier គ្រប់ចំណុចឱ្យចូលចង្កោមណាមួយ។ មេរៀននេះណែនាំគ្រួសារក្បួនដោះស្រាយដ៏មានឥទ្ធិពល $2$ ដែលដោះស្រាយដែនកំណត់ទាំងនេះទាំងស្រុងគឺ **Density-Based Clustering (DBSCAN / HDBSCAN)** និង **Probabilistic Clustering (GMM)**។

---

### ២.១ DBSCAN (Density-Based Spatial Clustering of Applications with Noise)

**DBSCAN** (Ester et al., 1996) មិនស្វែងរកចំណុចកណ្តាល (Centroid) ទេ ពោលគឺវាកំណត់និយមន័យចង្កោមថាជា **តំបន់ជាប់គ្នាដែលមានដង់ស៊ីតេចំណុចខ្ពស់ (High-Density Regions)** ខណ្ឌចែកពីគ្នាដោយតំបន់ដែលមានដង់ស៊ីតេទាប។ វាពឹងផ្អែកលើ Hyperparameters តែ $2$ គត់៖

* $\varepsilon$ (`eps`)៖ **កាំរង្វង់ជិតខាង (Neighborhood Radius)**។ សំណុំចំណុចក្នុងកាំ $\varepsilon$ ជុំវិញ $\mathbf{x}_i$ គឺ $N_\varepsilon(\mathbf{x}_i) = \{\mathbf{x}_j \in \mathcal{D} : d(\mathbf{x}_i, \mathbf{x}_j) \le \varepsilon\}$។
* `min_samples` ($m_{\text{pts}}$)៖ ចំនួនចំណុចអប្បបរមា (រាប់ទាំង $\mathbf{x}_i$ ខ្លួនឯង) ដែលត្រូវមានក្នុងកាំ $\varepsilon$ ដើម្បីចាត់ទុកថាជាតំបន់ណែន។

#### ១. ប្រភេទចំណុចទាំង ៣ ក្នុង DBSCAN

1. **Core Point (ចំណុចស្នូល)៖** ចំណុច $\mathbf{x}_i$ ដែលមានចំណុចជិតខាងយ៉ាងតិច `min_samples` ក្នុងកាំ $\varepsilon$ ពោលគឺ $\vert N_\varepsilon(\mathbf{x}_i) \vert \ge m_{\text{pts}}$។
2. **Border Point (ចំណុចជាយដែន)៖** មិនមែនជា Core Point ទេ ($\vert N_\varepsilon(\mathbf{x}_i) \vert < m_{\text{pts}}$) ប៉ុន្តែស្ថិតនៅក្នុងកាំ $\varepsilon$ នៃ Core Point ណាមួយ។
3. **Noise / Outlier Point (ចំណុចសំឡេងរំខាន — ស្លាក `-1`)៖** មិនមែនជា Core Point និងមិនស្ថិតក្នុងកាំ $\varepsilon$ នៃ Core Point ណាទាំងអស់!

```
          (o) <--- Noise Point (label = -1)
                                            
      [B]---[C]---[C]---[B]      [B]---[C]---[C]
            | \   / |                  |     |
           [C]-[C]-[B]                [C]---[B]
        Cluster 0 (Dense)          Cluster 1 (Dense)
  (C = Core Point, B = Border Point, o = Noise/Outlier)
```

#### ២. ចំណុចខ្លាំង វិធីជ្រើសរើស $(\varepsilon, \text{min\_samples})$ និងដែនកំណត់

* **ចំណុចខ្លាំង៖** (១) **មិនបាច់កំណត់ $K$ ជាមុន**, (២) ចាប់បានចង្កោម **គ្រប់រូបរាងមិនមែនស្វ៊ែរ** (រាងអឌ្ឍចន្ទ, រាងរង្វង់, រាងអក្សរ S) និង (៣) **ចាប់យក Outliers ដោយស្វ័យប្រវត្តិ (ស្លាក `-1`)**។
* **វិធីជ្រើសរើស Hyperparameters៖**
  * `min_samples`៖ តាមក្បួនទូទៅកំណត់ $\ge d + 1$ ឬ $2d$ (សម្រាប់ទិន្នន័យ $2\text{D}$ ប្រើ `4`–`5`; សម្រាប់ទិន្នន័យមាន Noise ច្រើន ឬវិមាត្រខ្ពស់ បង្កើន `min_samples` ឱ្យធំជាងនេះ)។
  * `eps` ($\varepsilon$)៖ ប្រើ **k-Distance Graph Heuristic** (ដោយ $k = \text{min\_samples}$)៖ គណនាចម្ងាយទៅកាន់អ្នកជិតខាងទី $k$ នៃគ្រប់ចំណុចទាំងអស់ តម្រៀបពីតូចទៅធំ រួចជ្រើសយកតម្លៃ $\varepsilon$ ត្រង់ **"ចំណុចកែងដៃ (Elbow / Knee)"** ដែលចម្ងាយហក់ឡើងខ្លាំង!
* **ដែនកំណត់ធំៗទាំង ៣ របស់ DBSCAN៖**
  1. **បរាជ័យលើចង្កោមដែលមានដង់ស៊ីតេខុសគ្នាខ្លាំង (Varying Densities)៖** ដោយសារប្រើកាំ $\varepsilon$ ថេរតែ $1$ សម្រាប់ទិន្នន័យទាំងមូល (បើ $\varepsilon$ តូច ចង្កោមរង្វើលក្លាយជា Noise; បើ $\varepsilon$ ធំ ចង្កោមណែន $2$ រលាយចូលគ្នាជា $1$!)។
  2. **ត្រូវការ Feature Scaling ជាកំហិត** (ដូច K-Means) និងចុះខ្សោយក្នុងវិមាត្រខ្ពស់ខ្លាំង (Curse of Dimensionality)។
  3. **គ្មាន Method `.predict(X_new)`** ដោយផ្ទាល់សម្រាប់ចំណុចថ្មីទេ (ជា Transductive Algorithm)។

---

### ២.២ HDBSCAN (Hierarchical DBSCAN — ដំណោះស្រាយសម្រាប់ដង់ស៊ីតេខុសគ្នា)

**HDBSCAN** (Campello et al., 2013; មានស្រាប់ក្នុង `sklearn.cluster.HDBSCAN` ចាប់ពី Scikit-Learn 1.3+) ផ្សំគំនិតនៃ **DBSCAN** និង **Hierarchical Clustering** ដើម្បី **លុបបំបាត់ប៉ារ៉ាម៉ែត្រ $\varepsilon$ ចោលទាំងស្រុង!**

1. បម្លែងចម្ងាយដើមទៅជា **Mutual Reachability Distance** ដែលរុញចំណុចនៅតំបន់រង្វើលឱ្យឃ្លាតឆ្ងាយពីគ្នាបន្ថែម៖
   $$d_{\text{mreach-}k}(\mathbf{a}, \mathbf{b}) = \max\Big(\text{core}_k(\mathbf{a}), \; \text{core}_k(\mathbf{b}), \; d(\mathbf{a}, \mathbf{b})\Big)$$
2. សាងសង់ **Minimum Spanning Tree (MST)** និងដើមឈើឋានានុក្រមចង្កោមលើគ្រប់កម្រិត $\varepsilon$ ទាំងអស់។
3. ទាញយកចង្កោមដែលមាន **ស្ថិរភាពយូរអង្វែងបំផុត (Excess of Mass / Cluster Stability)** ឆ្លងកាត់ការផ្លាស់ប្តូរ $\varepsilon$!

* **គុណសម្បត្តិដ៏អស្ចារ្យ៖** គ្រាន់តែកំណត់ `min_cluster_size` (ទំហំតូចបំផុតនៃក្រុមដែលអ្នកចង់បាន ឧ. `15` ឬ `50`) នោះ HDBSCAN អាចរកឃើញចង្កោមដែលមាន **ដង់ស៊ីតេខុសគ្នាខ្លាំង** និងរូបរាងស្មុគស្មាញព្រមគ្នាបានយ៉ាងល្អឥតខ្ចោះ *(ត្រូវបានប្រើញឹកញាប់បំផុតក្នុង **BERTopic** សម្រាប់បែងចែកប្រធានបទ Document Embeddings!)*។

---

### ២.៣ Gaussian Mixture Models (GMM) និងក្បួនដោះស្រាយ EM (Expectation-Maximization)

ខណៈ K-Means ធ្វើ **Hard Clustering** (ចំណុចមួយត្រូវតែនៅចង្កោម $A$ $100\%$ ឬចង្កោម $B$ $100\%$) និងសន្មតចង្កោមរាងស្វ៊ែរ, **Gaussian Mixture Model (GMM)** គឺជា **Generative Probabilistic Model** ដែលធ្វើ **Soft Clustering** ដោយសន្មតថាទិន្នន័យត្រូវបានបង្កើតចេញពីការលាយបញ្ចូលគ្នានៃរបាយ **Multivariate Gaussian ចំនួន $K$**៖

$$p(\mathbf{x} \mid \boldsymbol{\Theta}) = \sum_{k=1}^{K} \pi_k \, \mathcal{N}(\mathbf{x} \mid \boldsymbol{\mu}_k, \mathbf{\Sigma}_k)$$

ដែលប៉ារ៉ាម៉ែត្រ $\boldsymbol{\Theta} = \{\pi_k, \boldsymbol{\mu}_k, \mathbf{\Sigma}_k\}_{k=1}^{K}$ រួមមាន៖
* $\pi_k \in [0, 1]$ (**Mixing Weights**): ប្រូបាប៊ីលីតេ Prior នៃចង្កោមទី $k$ ($\sum_{k=1}^{K} \pi_k = 1$)។
* $\boldsymbol{\mu}_k \in \mathbb{R}^d$: វ៉ិចទ័រមធ្យមភាគ (ចំណុចកណ្តាល) នៃចង្កោមទី $k$។
* $\mathbf{\Sigma}_k \in \mathbb{R}^{d \times d}$: ម៉ាទ្រីសកូវ៉ារ្យង់ ដែលកំណត់ **រូបរាង ទំហំ និងទិសដៅបង្វិល (Ellipsoid Orientation)** នៃចង្កោមទី $k$!

#### ១. ក្បួនដោះស្រាយ Expectation-Maximization (EM Algorithm)

ដោយសារយើងមិនដឹងថាគំរូ $\mathbf{x}_i$ មកពី Gaussian ទីណា (Latent Variable $z_i$) ការបង្កើន Log-Likelihood $\ell(\boldsymbol{\Theta}) = \sum_{i=1}^N \ln \sum_{k=1}^K \pi_k \mathcal{N}(\mathbf{x}_i \mid \boldsymbol{\mu}_k, \mathbf{\Sigma}_k)$ គ្មានរូបមន្ត Closed-Form ទេ។ ក្បួន **EM Algorithm** ដោះស្រាយដោយវិលជុំ $2$ ជំហានឆ្លាស់គ្នា (ជាទម្រង់ប្រូបាប៊ីលីតេនៃ Lloyd's Algorithm របស់ K-Means!)៖

1. **E-Step (Expectation — គណនា Responsibilities $\gamma_{ik}$)៖** ប្រើទ្រឹស្ដីបទ Bayes ដើម្បីគណនាប្រូបាប៊ីលីតេ Posterior ដែលគំរូ $\mathbf{x}_i$ ជាកម្មសិទ្ធិរបស់ចង្កោមទី $k$៖
   $$\gamma_{ik} = P(z_i = k \mid \mathbf{x}_i) = \frac{\pi_k \, \mathcal{N}(\mathbf{x}_i \mid \boldsymbol{\mu}_k, \mathbf{\Sigma}_k)}{\sum_{j=1}^{K} \pi_j \, \mathcal{N}(\mathbf{x}_i \mid \boldsymbol{\mu}_j, \mathbf{\Sigma}_j)}$$
2. **M-Step (Maximization — កែសម្រួលប៉ារ៉ាម៉ែត្រថ្មី)៖** តាង $N_k = \sum_{i=1}^{N} \gamma_{ik}$ (ចំនួនគំរូទម្ងន់ក្នុងចង្កោមទី $k$) រួចធ្វើបច្ចុប្បន្នភាព៖
   $$\pi_k = \frac{N_k}{N}, \qquad \boldsymbol{\mu}_k = \frac{1}{N_k}\sum_{i=1}^{N} \gamma_{ik}\mathbf{x}_i, \qquad \mathbf{\Sigma}_k = \frac{1}{N_k}\sum_{i=1}^{N} \gamma_{ik}(\mathbf{x}_i - \boldsymbol{\mu}_k)(\mathbf{x}_i - \boldsymbol{\mu}_k)^T$$
3. **Convergence៖** ធ្វើឡើងវិញរហូតដល់ Log-Likelihood លែងកើនឡើង (EM ធានាថា Log-Likelihood មិនដែលថយចុះឡើយ តែអាចជាប់ Local Maximum ដូច្នេះត្រូវដាក់ `n_init=5`–`10`)។

#### ២. ប្រភេទម៉ាទ្រីសកូវ៉ារ្យង់ (`covariance_type`) និងការជ្រើសរើស $K$ តាម AIC / BIC

* **`full` (លំនាំដើម)៖** ចង្កោមនីមួយៗមាន $\mathbf{\Sigma}_k$ ផ្ទាល់ខ្លួន $\implies$ អាចចាប់ចង្កោមរាងពងក្រពើទ្រវែងនិងបង្វិលគ្រប់ទិស (Anisotropic) ប៉ុន្តែមានប៉ារ៉ាម៉ែត្រច្រើន ($O(K d^2)$)។
* **`tied`៖** គ្រប់ចង្កោមប្រើម៉ាទ្រីស $\mathbf{\Sigma}$ រួមគ្នា (រូបរាងនិងទិសដៅដូចគ្នា)។
* **`diag`៖** រាងពងក្រពើស្របតាមអ័ក្សកូអរដោនេ ($O(K d)$ — ល្អសម្រាប់ទិន្នន័យវិមាត្រខ្ពស់)។
* **`spherical`៖** វ៉ារ្យង់ស្កាលែតែ $1$ ក្នុង $1$ ចង្កោម ($\mathbf{\Sigma}_k = \sigma_k^2 \mathbf{I}$ — ជា Soft K-Means)។

**ការជ្រើសរើស $K$ ល្អបំផុតក្នុង GMM (AIC & BIC — កាន់តែទាប កាន់តែល្អ!)៖**
ដូច Inertia ក្នុង K-Means ដែរ, Log-Likelihood នៃ GMM តែងតែកើនឡើងពេលបន្ថែម $K$ ដូច្នេះយើងប្រើលក្ខណៈវិនិច្ឆ័យព័ត៌មានដែលដាក់ពិន័យចំនួនប៉ារ៉ាម៉ែត្រ $p$៖

$$\text{AIC} = 2p - 2\ln(\hat{L}), \qquad \text{BIC} = p \ln(N) - 2\ln(\hat{L})$$

*(BIC ដាក់ពិន័យភាពស្មុគស្មាញធ្ងន់ជាង AIC នៅពេល $N \ge 8$ ដូច្នេះ BIC ច្រើនតែជ្រើសរើស $K$ ដែលសាមញ្ញ និងជិតការពិតជាង!)*

---

### ២.៤ តារាងប្រៀបធៀបសង្ខេប៖ K-Means, DBSCAN, HDBSCAN និង GMM

| លក្ខណៈវិនិច្ឆ័យ | K-Means | DBSCAN | HDBSCAN | GMM (EM) |
| :--- | :---: | :---: | :---: | :---: |
| **ត្រូវកំណត់ $K$ ជាមុន?** | បាទ/ចាស | **ទេ** | **ទេ** | បាទ/ចាស (រើសតាម BIC) |
| **ប្រភេទ Assignment** | Hard | Hard + Noise (`-1`) | Soft/Hard + Noise (`-1`) | **Soft (Probabilities)** |
| **រូបរាងចង្កោម** | ស្វ៊ែរ (Spherical) | **គ្រប់រូបរាង (Arbitrary)** | **គ្រប់រូបរាង (Arbitrary)** | ពងក្រពើទ្រវែង (Ellipsoidal) |
| **ដង់ស៊ីតេចង្កោមខុសគ្នា?** | មធ្យម | **ខ្សោយ** | **ល្អបំផុត** | ល្អ |
| **ចាប់ Outliers ស្វ័យប្រវត្តិ?** | ទេ (រសើបខ្លាំង) | **បាទ/ចាស (`-1`)** | **បាទ/ចាស (`-1`)** | អាច (តាម Low Log-Density) |
| **Generative Sampling (`sample`)?** | ទេ | ទេ | ទេ | **បាទ/ចាស!** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ DBSCAN (k-Distance Heuristic) ធៀបនឹង HDBSCAN លើចង្កោមរាងកោង និងដង់ស៊ីតេខុសគ្នា

```python
import numpy as np
from sklearn.cluster import DBSCAN, HDBSCAN, KMeans
from sklearn.datasets import make_blobs, make_moons
from sklearn.metrics import adjusted_rand_score
from sklearn.neighbors import NearestNeighbors
from sklearn.preprocessing import StandardScaler

# ១. សាកល្បងលើទិន្នន័យរាងអឌ្ឍចន្ទ (make_moons) + បញ្ចូល Outliers 15 ចំណុច!
rng = np.random.default_rng(42)
X_moons, y_moons = make_moons(n_samples=400, noise=0.07, random_state=42)
outliers = rng.uniform(low=[-2.0, -1.5], high=[3.0, 2.0], size=(15, 2))
X_all = StandardScaler().fit_transform(np.vstack([X_moons, outliers]))

# ប្រើ k-Distance Heuristic (k = min_samples = 5) ដើម្បីមើលជួរតម្លៃ eps សមស្រប
nn = NearestNeighbors(n_neighbors=5).fit(X_all)
k_dists = np.sort(nn.kneighbors(X_all)[0][:, -1])
eps_est = float(np.percentile(k_dists, 94))  # ក្បែរចំណុចកែងដៃ (មិនរាប់ 6% Outliers ខាងចុង)

db = DBSCAN(eps=eps_est, min_samples=5).fit(X_all)
hdb = HDBSCAN(min_cluster_size=20).fit(X_all)
km = KMeans(n_clusters=2, init="k-means++", n_init=10, random_state=42).fit(X_all)

print("=== ១. Non-Spherical Data (make_moons + 15 Outliers) ===")
print(f"Estimated eps (94th pct k-dist): {eps_est:.3f}")
for name, labels in [("K-Means (K=2)", km.labels_), ("DBSCAN", db.labels_), ("HDBSCAN", hdb.labels_)]:
    n_clusters = len(set(labels) - {-1})
    n_noise = int(np.sum(labels == -1))
    # គណនា ARI លើចំណុចដើមទាំង 400 (មិនរាប់ Outliers 15 ចំណុច)
    ari = adjusted_rand_score(y_moons, labels[:400])
    print(f"  {name:15} | Clusters: {n_clusters} | Noise (-1): {n_noise:2d} | ARI (400 moons): {ari:.4f}")

# ២. ពិសោធន៍ចង្កោមដែលមានដង់ស៊ីតេខុសគ្នាខ្លាំង (Varying Densities: std=0.2 vs std=1.8)
X_var, y_var = make_blobs(
    n_samples=[250, 250, 250],
    centers=[[-5, -5], [0, 0], [6, 5]],
    cluster_std=[0.25, 0.70, 2.00],
    random_state=42,
)
X_var_s = StandardScaler().fit_transform(X_var)

db_var = DBSCAN(eps=0.25, min_samples=6).fit_predict(X_var_s)
hdb_var = HDBSCAN(min_cluster_size=25).fit_predict(X_var_s)

print("\n=== ២. Varying-Density Clusters (std = 0.25, 0.70, 2.00): DBSCAN vs HDBSCAN ===")
print(f"  DBSCAN (eps=0.25) -> Clusters: {len(set(db_var)-{-1})} | Noise: {np.sum(db_var==-1):3d} | ARI: {adjusted_rand_score(y_var, db_var):.4f}")
print(f"  HDBSCAN (Auto)    -> Clusters: {len(set(hdb_var)-{-1})} | Noise: {np.sum(hdb_var==-1):3d} | ARI: {adjusted_rand_score(y_var, hdb_var):.4f}")
```

---

### ៣.២ Gaussian Mixture Models (GMM): Anisotropic Ellipses, BIC Selection, Soft Clustering & Generative Sampling

```python
import numpy as np
from sklearn.cluster import KMeans
from sklearn.datasets import make_blobs
from sklearn.metrics import adjusted_rand_score
from sklearn.mixture import GaussianMixture

# ១. បង្កើតចង្កោមរាងពងក្រពើទ្រវែងបង្វិល (Anisotropic Ellipses — ជាកន្លែងដែល K-Means បរាជ័យ!)
X_base, y_true = make_blobs(n_samples=600, centers=3, cluster_std=1.0, random_state=170)
stretch_matrix = np.array([[0.6, -0.6], [-0.4, 0.8]])
X_aniso = X_base @ stretch_matrix

km_labels = KMeans(n_clusters=3, init="k-means++", n_init=10, random_state=42).fit_predict(X_aniso)
gmm_full = GaussianMixture(n_components=3, covariance_type="full", n_init=10, random_state=42).fit(X_aniso)
gmm_labels = gmm_full.predict(X_aniso)

print("=== ១. Anisotropic Ellipsoidal Clusters: K-Means vs GMM (covariance_type='full') ===")
print(f"  K-Means (Spherical)   | ARI vs Ground Truth: {adjusted_rand_score(y_true, km_labels):.4f}")
print(f"  GMM (Full Covariance) | ARI vs Ground Truth: {adjusted_rand_score(y_true, gmm_labels):.4f}\n")

# ២. ជ្រើសរើសចំនួនចង្កោម K ល្អបំផុតដោយប្រើ AIC និង BIC (កាន់តែទាប កាន់តែល្អ!)
print("=== ២. Optimal K Selection via AIC & BIC (Ground Truth K = 3) ===")
print(f"{'K':>3} | {'AIC (↓)':>10} | {'BIC (↓)':>10}")
print("-" * 30)
best_k_bic, lowest_bic = 1, float("inf")
for k in range(1, 7):
    gm = GaussianMixture(n_components=k, covariance_type="full", n_init=5, random_state=42).fit(X_aniso)
    aic, bic = gm.aic(X_aniso), gm.bic(X_aniso)
    print(f"{k:3d} | {aic:10.1f} | {bic:10.1f}")
    if bic < lowest_bic:
        lowest_bic, best_k_bic = bic, k
print(f"--> Optimal K selected by BIC: K* = {best_k_bic}\n")

# ៣. Soft Clustering (Responsibilities) + Density-Based Anomaly Detection + Generative Sampling
probs = gmm_full.predict_proba(X_aniso)
# រកចំណុចព្រំដែនដែលម៉ូដែលស្ទាក់ស្ទើរខ្លាំងបំផុត (Max Probability ទាបជាងគេ)
uncertain_idx = int(np.argmin(np.max(probs, axis=1)))
log_densities = gmm_full.score_samples(X_aniso)  # log p(x) នៃគំរូនីមួយៗ
anomaly_threshold = float(np.percentile(log_densities, 2))  # ២% ចុងក្រោយជា Anomalies!
X_generated, y_generated = gmm_full.sample(n_samples=5)

print("=== ៣. Soft Clustering, Log-Density Anomaly Detection & Generative Sampling ===")
print(f"  Most Uncertain Boundary Point #{uncertain_idx} -> Probs: {np.round(probs[uncertain_idx], 3).tolist()}")
print(f"  2% Low-Density Anomaly Threshold (log p(x)): {anomaly_threshold:.3f} | Flagged: {int(np.sum(log_densities < anomaly_threshold))} pts")
print(f"  Generated 5 Synthetic Samples from GMM:\n{np.round(X_generated, 2)}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **DBSCAN** បែងចែកចង្កោមតាមដង់ស៊ីតេដោយប្រើ $(\varepsilon, \text{min\_samples})$៖ មិនបាច់កំណត់ $K$, ចាប់បានគ្រប់រូបរាង និងរកឃើញ Outliers ជាស្លាក `-1` ប៉ុន្តែបរាជ័យលើចង្កោមដែលមានដង់ស៊ីតេខុសគ្នាខ្លាំង។
* **HDBSCAN** ពង្រីក DBSCAN តាមឋានានុក្រម ដោយលុបបំបាត់ប៉ារ៉ាម៉ែត្រ $\varepsilon$ និងអាចរកចង្កោមដែលមានដង់ស៊ីតេខុសគ្នាបានដោយស្វ័យប្រវត្តិ (ប្រើតែ `min_cluster_size`)។
* **GMM** ហ្វឹកហាត់ដោយ **EM Algorithm** (E-Step: Responsibilities $\gamma_{ik}$, M-Step: Update $\pi_k, \boldsymbol{\mu}_k, \mathbf{\Sigma}_k$) ផ្តល់ **Soft Probabilities**, ចាប់ចង្កោមរាងពងក្រពើទ្រវែង (`covariance_type="full"`), ជ្រើសរើស $K$ តាម **BIC/AIC**, រក Outliers តាម `score_samples()` ($\ln p(\mathbf{x})$) និងអាចបង្កើតទិន្នន័យសប្បនិម្មិតថ្មីតាម `.sample()`!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ក្នុងក្បួនដោះស្រាយ **DBSCAN** ពន្យល់ពីភាពខុសគ្នារវាង **Core Point**, **Border Point** និង **Noise Point (`-1`)**។ តើចំណុច $1$ ដែលមានអ្នកជិតខាងត្រឹម $2$ ចំណុចក្នុងកាំ $\varepsilon$ (ខណៈ `min_samples = 5`) អាចក្លាយជាសមាជិកនៃចង្កោមមួយបានដែរឬទេ? ក្រោមលក្ខខណ្ឌអ្វី?
2. ហេតុអ្វីបានជា **DBSCAN** ជួបការលំបាកលើសំណុំទិន្នន័យដែលមានចង្កោមទី ១ ណែនខ្លាំង ($\sigma = 0.2$) និងចង្កោមទី ២ រង្វើលខ្លាំង ($\sigma = 2.5$) ហើយតើ **HDBSCAN** ដោះស្រាយបញ្ហានេះដោយរបៀបណា?
3. ពន្យល់ពីជំហានទាំង $2$ នៃក្បួនដោះស្រាយ **EM Algorithm** ក្នុង GMM (**E-Step** និង **M-Step**) ហើយប្រៀបធៀបវាទៅនឹងជំហាន Assignment និង Update នៃ **K-Means**។ តើនៅក្រោមលក្ខខណ្ឌកំណត់ណាខ្លះដែល GMM ប្រែក្លាយទៅជា Hard K-Means?
4. ហេតុអ្វីបានជាយើងប្រើ **BIC** ឬ **AIC** ដើម្បីជ្រើសរើសចំនួនសមាសធាតុ $K$ ក្នុង GMM ជំនួសឱ្យការជ្រើសរើស $K$ ដែលធ្វើឱ្យ Training Log-Likelihood (`gm.score(X)`) ខ្ពស់បំផុត?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (DBSCAN ចាត់ទុកទិន្នន័យ $99\%$ ជា Noise `-1` ឬដាក់ចូលចង្កោមតែ $1$!)៖** និស្សិតម្នាក់ហៅ `DBSCAN(eps=0.5, min_samples=5).fit(X_raw)` លើទិន្នន័យតារាងដែលមានជួរឈរ `income` ($[500, 10000]$) និង `age` ($[20, 60]$) ដោយមិនបានធ្វើ Feature Scaling។ លទ្ធផលបង្ហាញថា `100%` នៃចំណុចសុទ្ធតែទទួលស្លាក `-1` (Noise)!
* **សំណួរ៖** ហេតុអ្វីបានជា `eps=0.5` បង្កើត Noise $100\%$ លើទិន្នន័យមិនទាន់ Scale? តើត្រូវអនុវត្តជំហានអ្វីខ្លះ (Scaling + k-Distance Heuristic) ដើម្បីឱ្យ DBSCAN ដំណើរការត្រឹមត្រូវ?

**ករណីទី ២ (GMM `LinAlgError` / Singularity Overfitting ក្នុងលំហវិមាត្រខ្ពស់!)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `GaussianMixture(n_components=10, covariance_type="full")` លើទិន្នន័យដែលមានតែ $N = 200$ គំរូ ប៉ុន្តែមាន $d = 50$ Features។ ម៉ូដែល Overfit ធ្ងន់ធ្ងរ (ឬជួបកំហុស Covariance Collapse) ព្រោះចំនួនប៉ារ៉ាម៉ែត្រធំជាងចំនួនទិន្នន័យឆ្ងាយ!
* **សំណួរ៖** គណនាចំនួនប៉ារ៉ាម៉ែត្រប្រហាក់ប្រហែលនៃម៉ាទ្រីស Covariance ទាំង $10$ ពេលប្រើ `covariance_type="full"` ($K \cdot \frac{d(d+1)}{2}$) ធៀបនឹង `covariance_type="diag"` ($K \cdot d$) ហើយណែនាំវិធីកែសម្រួល $2$ យ៉ាង (`covariance_type` និង `reg_covar`)។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ 1D GMM EM Algorithm ពីសូន្យដោយ NumPy)៖**
   * បង្កើតទិន្នន័យ $1\text{D}$ ទំហំ $N = 600$ ដែលកើតពីការផ្សំរបាយ Gaussian $2$ ក្រុម៖ $35\%$ ពី $\mathcal{N}(\mu_1 = -2.0, \sigma_1 = 0.6)$ និង $65\%$ ពី $\mathcal{N}(\mu_2 = 3.0, \sigma_2 = 1.2)$។
   * សរសេរអនុគមន៍ `fit_gmm_1d_em(x, max_iter=50)` ដោយប្រើតែ **NumPy** (E-Step គណនា Responsibilities $\gamma_{ik}$ និង M-Step កែសម្រួល $\pi_k, \mu_k, \sigma_k^2$) រួចផ្ទៀងផ្ទាត់ថាប៉ារ៉ាម៉ែត្រដែលរៀនបានខិតជិតតម្លៃពិត $(\pi_1=0.35, \mu_1=-2.0, \sigma_1=0.6)$ និង $(\pi_2=0.65, \mu_2=3.0, \sigma_2=1.2)$!
2. **លំហាត់ទី ២ (Density-Based Fraud / Anomaly Detection ដោយប្រើ GMM `score_samples`)៖**
   * បង្កើតទិន្នន័យប្រតិបត្តិការធម្មតា $N = 1,000$ ($2$ ចង្កោម Anisotropic) បូកនឹងប្រតិបត្តិការក្លែងបន្លំ (Anomalies) ចំនួន $30$ ចំណុចនៅតំបន់ឆ្ងាយ។
   * ហ្វឹកហាត់ `GaussianMixture(n_components=2, covariance_type="full", n_init=5)` លើទិន្នន័យទាំងអស់ រួចប្រើ **`-gmm.score_samples(X)`** (Negative Log-Likelihood ជា Anomaly Score!) ដើម្បីគណនា **ROC-AUC** និង **PR-AUC** នៃការចាប់យក Anomalies ទាំង $30$ ដោយគ្មានស្លាកហ្វឹកហាត់ (Unsupervised Anomaly Detection)!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Core Point** មាន $\ge \text{min\_samples}$ ក្នុងកាំ $\varepsilon$; **Border Point** មាន $< \text{min\_samples}$ តែស្ថិតក្នុងកាំ $\varepsilon$ នៃ Core Point ណាមួយ; **Noise Point (`-1`)** មិនស្ថិតក្នុងកាំ $\varepsilon$ នៃ Core Point ណាទាំងអស់។ **បាទ/ចាស** ចំណុចដែលមានអ្នកជិតខាងត្រឹម $2$ ចំណុចអាចចូលចង្កោមបានជា **Border Point** លុះត្រាតែយ៉ាងហោចណាស់ $1$ ក្នុងចំណោមអ្នកជិតខាងទាំង $2$ នោះជា **Core Point**។
2. DBSCAN ប្រើកាំ $\varepsilon$ ថេរតែ $1$ ទូទាំងលំហ ដូច្នេះគ្មានតម្លៃ $\varepsilon$ ណាមួយអាចត្រូវនឹងទាំងចង្កោមណែន ($\sigma=0.2$) និងចង្កោមរង្វើល ($\sigma=2.5$) ព្រមគ្នាទេ។ **HDBSCAN** ដោះស្រាយដោយបង្កើតដើមឈើឋានានុក្រមលើគ្រប់កម្រិត $\varepsilon$ ទាំងអស់ (ប្រើ Mutual Reachability Distance) រួចជ្រើសរើសចង្កោមដែលមានស្ថិរភាព (Stability) ខ្ពស់បំផុតតាមកម្រិតដង់ស៊ីតេផ្ទាល់ខ្លួនរបស់ចង្កោមនីមួយៗ។
3. **E-Step** គណនាប្រូបាប៊ីលីតេ Posterior $\gamma_{ik}$ (Soft Assignment) ហើយ **M-Step** កែសម្រួល $\pi_k, \boldsymbol{\mu}_k, \mathbf{\Sigma}_k$ ជាមធ្យមភាគទម្ងន់តាម $\gamma_{ik}$។ **GMM ប្រែក្លាយជា Hard K-Means** នៅពេលយើងដាក់លក្ខខណ្ឌ $\pi_k = \frac{1}{K}$, $\mathbf{\Sigma}_k = \sigma^2 \mathbf{I}$ (Spherical ស្មើគ្នា) ហើយឱ្យ $\sigma^2 \to 0^+$ (ពេលនោះ $\gamma_{ik}$ ក្លាយជា $1$ សម្រាប់ Centroid ជិតបំផុត និង $0$ សម្រាប់ Centroids ផ្សេងទៀត)។
4. ការបន្ថែម $K$ ក្នុង GMM តែងតែធ្វើឱ្យ Training Log-Likelihood កើនឡើងជានិច្ច (រហូតដល់ Overfit ដាក់ $1$ Gaussian លើ $1$ ចំណុច!)។ **AIC** និង **BIC** បូកតួពិន័យចំនួនប៉ារ៉ាម៉ែត្រ ($2p$ ឬ $p\ln N$) ដើម្បីបញ្ឈប់ការបន្ថែម $K$ ហួសហេតុ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Unscaled DBSCAN)៖** ជួរឈរ `income` មានគម្លាតរាប់រយដល់រាប់ពាន់ដុល្លារ ដូច្នេះចម្ងាយ Euclidean រវាងចំណុច $2$ ភាគច្រើនធំជាង `50.0` (គ្មានគូចំណុចណាជិតជាង `eps=0.5` ឡើយ ទើបក្លាយជា Noise $100\%$)។ **ដំណោះស្រាយ៖** ធ្វើ `X_s = StandardScaler().fit_transform(X_raw)` រួចប្រើ `NearestNeighbors(n_neighbors=min_samples)` ដើម្បីរក $\varepsilon$ ត្រង់ចំណុចកែងដៃ (ឬប្រើ `HDBSCAN` លើ `X_s`)។
2. **ករណីទី ២ (High-Dimensional GMM Collapse)៖**
   * សម្រាប់ `full` ($K = 10, d = 50$)៖ ចំនួនប៉ារ៉ាម៉ែត្រ Covariance តែមួយមុខគឺ $10 \times \frac{50 \times 51}{2} = \mathbf{12,750}$ ប៉ារ៉ាម៉ែត្រ (ធំជាង $N = 200$ ដល់ $63$ ដង!)។
   * សម្រាប់ `diag` ($K = 10, d = 50$)៖ ត្រូវការត្រឹម $10 \times 50 = \mathbf{500}$ ប៉ារ៉ាម៉ែត្រ!
   * **ដំណោះស្រាយ៖** ប្តូរទៅ `covariance_type="diag"` (ឬកាត់វិមាត្រដោយ PCA ជាមុន) និងបង្កើន `reg_covar=1e-4` ដើម្បីការពារម៉ាទ្រីស Singular។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import make_blobs
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.mixture import GaussianMixture

# --- ដំណោះស្រាយលំហាត់ទី ១៖ 1D GMM EM Algorithm ពីសូន្យដោយ NumPy ---
rng = np.random.default_rng(42)
n1, n2 = 210, 390  # 35% និង 65% (សរុប 600)
x_1d = np.concatenate([rng.normal(-2.0, 0.6, n1), rng.normal(3.0, 1.2, n2)])

def gaussian_pdf_1d(x: np.ndarray, mu: float, var: float) -> np.ndarray:
    return (1.0 / np.sqrt(2.0 * np.pi * var)) * np.exp(-0.5 * ((x - mu) ** 2) / var)

def fit_gmm_1d_em(x: np.ndarray, max_iter: int = 50, tol: float = 1e-6) -> dict[str, np.ndarray]:
    # ចាប់ផ្តើមប៉ារ៉ាម៉ែត្រដំបូង
    pis = np.array([0.5, 0.5])
    mus = np.array([np.percentile(x, 25), np.percentile(x, 75)])
    vars_ = np.array([np.var(x), np.var(x)])
    prev_ll = -np.inf

    for _ in range(max_iter):
        # E-Step: គណនា Responsibilities gamma_{ik} (N x 2)
        p0 = pis[0] * gaussian_pdf_1d(x, mus[0], vars_[0])
        p1 = pis[1] * gaussian_pdf_1d(x, mus[1], vars_[1])
        denom = p0 + p1 + 1e-12
        gamma = np.column_stack([p0 / denom, p1 / denom])

        # ពិនិត្យ Log-Likelihood Convergence
        ll = float(np.sum(np.log(denom)))
        if abs(ll - prev_ll) < tol:
            break
        prev_ll = ll

        # M-Step: កែសម្រួល pi_k, mu_k, var_k
        nk = np.sum(gamma, axis=0)
        pis = nk / len(x)
        mus = np.sum(gamma * x[:, np.newaxis], axis=0) / nk
        vars_ = np.sum(gamma * (x[:, np.newaxis] - mus[np.newaxis, :]) ** 2, axis=0) / nk + 1e-6

    order = np.argsort(mus)
    return {"pi": pis[order], "mu": mus[order], "sigma": np.sqrt(vars_[order])}

em_params = fit_gmm_1d_em(x_1d)
print("=== Lab 1: From-Scratch 1D GMM EM Algorithm ===")
print(f"Learned pi    : {np.round(em_params['pi'], 3).tolist()}    (True: [0.35, 0.65])")
print(f"Learned mu    : {np.round(em_params['mu'], 3).tolist()}   (True: [-2.0, 3.0])")
print(f"Learned sigma : {np.round(em_params['sigma'], 3).tolist()}   (True: [0.6, 1.2])\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Unsupervised Anomaly Detection ដោយ GMM score_samples() ---
X_norm, _ = make_blobs(n_samples=1_000, centers=[[-2, -2], [3, 3]], cluster_std=0.8, random_state=42)
X_norm = X_norm @ np.array([[0.8, -0.5], [0.2, 0.9]])
X_anom = rng.uniform(low=[-7, -7], high=[8, 8], size=(30, 2))
# រក្សា Anomalies ឱ្យនៅឆ្ងាយពីចំណុចកណ្តាលធម្មតា
X_anom = X_anom + np.sign(X_anom) * 2.5

X_det = np.vstack([X_norm, X_anom])
y_is_anom = np.array([0] * len(X_norm) + [1] * len(X_anom))

gmm_det = GaussianMixture(n_components=2, covariance_type="full", n_init=5, random_state=42).fit(X_det)
# Negative Log-Likelihood (-log p(x)): តម្លៃកាន់តែខ្ពស់ => ដង់ស៊ីតេកាន់តែទាប => កាន់តែទំនងជា Anomaly!
anomaly_scores = -gmm_det.score_samples(X_det)

print("=== Lab 2: Unsupervised Anomaly Detection via GMM (-score_samples) ===")
print(f"ROC-AUC (Anomalies vs Normal): {roc_auc_score(y_is_anom, anomaly_scores):.4f}")
print(f"PR-AUC  (Anomalies vs Normal): {average_precision_score(y_is_anom, anomaly_scores):.4f}")
```