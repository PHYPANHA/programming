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

## ជំពូកទី ៨៖ ក្បួនដោះស្រាយ Ensemble Learning៖ Bagging, Random Forest និង Gradient Boosting (៣៥ ម៉ោង)

### មេរៀនទី ៨.៣៖ ម៉ូដែល Gradient Boosting កម្រិតឧស្សាហកម្ម៖ XGBoost, LightGBM និង CatBoost

*(Industrial-Grade Gradient Boosted Decision Trees: XGBoost, LightGBM, and CatBoost)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)

* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning

* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **XGBoost**, **LightGBM**, **CatBoost**, **Scikit-Learn**, **NumPy**, **Pandas**

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ XGBoost** តាមរយៈការពន្លាត Taylor លំដាប់ទី ២ (Gradient $g_i$ និង Hessian $h_i$), រូបមន្តទម្ងន់ស្លឹកល្អបំផុត ($w_j^* = -\frac{\sum g_i}{\sum h_i + \lambda}$), រូបមន្ត Split Gain ជាមួយ $\gamma$ Pruning និង Sparsity-Aware Split Finding សម្រាប់ `NaN`។

2. **ពន្យល់ពីបច្ចេកទេសបង្កើនល្បឿនរបស់ LightGBM** រួមមាន **Leaf-wise (Best-First) Tree Growth** ធៀបនឹង Level-wise, **GOSS** (Gradient-Based One-Side Sampling), **EFB** (Exclusive Feature Bundling) និងការគ្រប់គ្រង Overfitting តាម `num_leaves` និង `min_child_samples`។

3. **ពន្យល់ពីស្ថាបត្យកម្មពិសេសរបស់ CatBoost** រួមមាន **Oblivious Trees (Symmetric Trees)** និង **Ordered Target Statistics / Ordered Boosting** ដើម្បីដោះស្រាយបញ្ហា Prediction Shift / Target Leakage លើជួរឈរ Categorical ដែលមាន Cardinality ខ្ពស់។

4. **សរសេរកូដ Python កម្រិតឧស្សាហកម្ម** ដោយប្រើ **XGBoost**, **LightGBM** និង **CatBoost** ជាមួយ Native Categorical Support, Native `NaN` Handling, Early Stopping (គ្មាន Test Leakage) និង `scale_pos_weight` សម្រាប់ទិន្នន័យ Imbalanced។

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងឧស្សាហកម្ម Machine Learning បច្ចុប្បន្ន ខណៈដែល **Deep Learning / Transformers** គ្រប់គ្រងលើទិន្នន័យគ្មានរចនាសម្ព័ន្ធ (រូបភាព អត្ថបទ សំឡេង) នោះ **ម៉ូដែល GBDT (Gradient Boosted Decision Trees) ទំនើបទាំង ៣ គឺ XGBoost, LightGBM និង CatBoost** គឺជា "ស្តេចនៃទិន្នន័យតារាង (Tabular Data)" ដែលតែងតែឈ្នះការប្រកួត Kaggle និងត្រូវបានប្រើប្រាស់ទូលំទូលាយក្នុងធនាគារ ការព្យាករណ៍ហានិភ័យ (Credit/Fraud) និងប្រព័ន្ធណែនាំ (Ranking)។

### ២.១ XGBoost (eXtreme Gradient Boosting — Chen & Guestrin, 2016)

ខុសពី Standard GBM (មេរៀនទី ៨.២) ដែលប្រើតែដេរីវេលំដាប់ទី ១ (Pseudo-Residuals) និងគ្មានតួ Regularization ក្នុងរូបមន្តបំបែកដើមឈើ, **XGBoost** កែលម្អយ៉ាងស៊ីជម្រៅលើ $3$ ចំណុចស្នូល៖

#### ១. ការពន្លាត Taylor លំដាប់ទី ២ (Second-Order Objective) និង $L_2$ Leaf Regularization

នៅជុំទី $t$ យើងចង់បន្ថែមដើមឈើថ្មី $f_t(\mathbf{x})$ ទៅលើការទស្សន៍ទាយមុន $\hat{y}_i^{(t-1)}$ ដោយបង្រួមអនុគមន៍គោលដៅដែលមានតួ Regularization $\Omega(f_t)$៖

$$
\mathcal{L}^{(t)} = \sum_{i=1}^{N} L\!\left(y_i, \, \hat{y}_i^{(t-1)} + f_t(\mathbf{x}_i)\right) + \Omega(f_t), \qquad \Omega(f_t) = \gamma T + \frac{1}{2}\lambda \sum_{j=1}^{T} w_j^2
$$

ដែល $T$ ជាចំនួនស្លឹកសរុប, $w_j$ ជាតម្លៃទម្ងន់ក្នុងស្លឹកទី $j$, $\gamma$ (`gamma` / `min_split_loss`) ជាពិន័យលើការបង្កើតស្លឹកថ្មី និង $\lambda$ (`reg_lambda`) ជាមេគុណ $L_2$ Regularization លើទម្ងន់ស្លឹក។

ដោយអនុវត្ត **Taylor Expansion លំដាប់ទី ២** ជាមួយ **Gradient (**$g_i$**)** និង **Hessian (**$h_i$**)**៖

$$
g_i = \frac{\partial L\big(y_i, \hat{y}_i^{(t-1)}\big)}{\partial \hat{y}_i^{(t-1)}}, \qquad h_i = \frac{\partial^2 L\big(y_i, \hat{y}_i^{(t-1)}\big)}{\partial \big(\hat{y}_i^{(t-1)}\big)^2}
$$

* *ករណី Regression (Squared Error $L = \frac{1}{2}(y_i - \hat{y}_i)^2$)៖* $g_i = \hat{y}_i - y_i$, $h_i = 1$។
* *ករណី Binary Classification (Log-Loss ជាមួយ $\hat{p}_i = \sigma(\hat{y}_i)$)៖* $g_i = \hat{p}_i - y_i$, $h_i = \hat{p}_i(1 - \hat{p}_i)$។

ជំនួសចូលសមីការខាងលើ ហើយដាក់ដេរីវេធៀបនឹង $w_j$ ស្មើ $0$ យើងទទួលបាន **ទម្ងន់ស្លឹកល្អបំផុត ($w_j^*$)** និង **រូបមន្ត Split Gain** ដ៏ល្បីល្បាញរបស់ XGBoost (តាង $G_j = \sum_{i \in I_j} g_i$ និង $H_j = \sum_{i \in I_j} h_i$)៖

$$
w_j^* = -\frac{G_j}{H_j + \lambda}, \qquad \text{Gain} = \frac{1}{2}\left[ \frac{G_L^2}{H_L + \lambda} + \frac{G_R^2}{H_R + \lambda} - \frac{(G_L + G_R)^2}{H_L + H_R + \lambda} \right] - \gamma
$$

* **អត្ថន័យនៃ $\gamma$ និង $\lambda$៖** ប្រសិនបើ $\text{Gain} \le 0$ (កំណើនគុណភាពតិចជាងតម្លៃពិន័យ $\gamma$) XGBoost នឹង **កាត់មែកនោះចោល (Pruning)** ដោយស្វ័យប្រវត្តិ! ចំណែក $\lambda$ បង្រួមទម្ងន់ស្លឹក $w_j^*$ ឱ្យតូចជាងមុន (ពិសេសលើស្លឹកដែលមានទិន្នន័យតិច ឬ $H_j$ តូច)។

#### ២. លក្ខណៈវិស្វកម្មពិសេសរបស់ XGBoost

1. **Sparsity-Aware Split Finding៖** ដោះស្រាយតម្លៃ `NaN` និង Sparse Matrix ដោយស្វ័យប្រវត្តិ (រៀន Default Direction ឆ្វេង ឬស្តាំល្អបំផុតនៅរាល់ថ្នាំងបំបែក)។
2. **Column Subsampling (`colsample_bytree`, `colsample_bylevel`)៖** យកគំនិត Feature Subsampling ពី Random Forest មកប្រើដើម្បីកាត់បន្ថយ Overfitting និងបង្កើនល្បឿន។
3. **Histogram Tree Method (`tree_method="hist"` — លំនាំដើមក្នុង XGBoost 2.0+)៖** លឿនខ្លាំងលើទាំង CPU និង GPU (`device="cuda"`) ព្រមទាំងគាំទ្រ Native Categorical (`enable_categorical=True`)។

### ២.២ LightGBM (Light Gradient Boosting Machine — Microsoft, 2017)

**LightGBM** ត្រូវបានរចនាឡើងជាពិសេសសម្រាប់ **ល្បឿនលឿនបំផុត និងសន្សំ RAM** លើសំណុំទិន្នន័យខ្នាតធំ (រាប់លានជួរដេក) តាមរយៈនវានុវត្តន៍ស្នូល $3$៖

#### ១. Leaf-wise (Best-First) ធៀបនឹង Level-wise (Depth-wise) Tree Growth

```
  LEVEL-WISE (XGBoost Default):              LEAF-WISE (LightGBM):
          [ Root ]                                   [ Root ]
         /        \                                 /        \
       (L)        (R)                             (L)        (R)
      /   \      /   \                                      /   \
    (LL) (LR)  (RL) (RR)                                  (RL) (RR)
   (បំបែកស្មើគ្នាគ្រប់ជាន់ -> មានតុល្យភាព)                     /   \
                                                         (RLL) (RLR)
                                             (បំបែកតែស្លឹកណាដែលកាត់ Loss បានច្រើនជាងគេ!)

```

* **Level-wise (Depth-wise)៖** បំបែកគ្រប់ថ្នាំងនៅជាន់តែមួយព្រមគ្នា ធ្វើឱ្យដើមឈើមានតុល្យភាព (Balanced) និងធន់នឹង Overfitting។
* **Leaf-wise (Best-First)៖** ជ្រើសរើសបំបែកតែ **ស្លឹកតែមួយណាដែលផ្តល់ $\Delta\text{Loss}$ ធំជាងគេបំផុត** ។ ក្នុងចំនួនស្លឹកដូចគ្នា Leaf-wise កាត់បន្ថយ Training Loss បានលឿនជាង Level-wise ច្រើន!
* **ការព្រមានសំខាន់បំផុតក្នុង LightGBM៖** នៅលើទិន្នន័យតូច ($N < 10,000$), Leaf-wise ងាយបង្កើតដើមឈើជ្រៅចង្អៀត (**Overfitting!**)។ ដូច្នេះត្រូវកំណត់ **`num_leaves` ឱ្យតូចជាង $2^{\text{max\_depth}}$** (ឧ. បើ `max_depth=6` គួរដាក់ `num_leaves=31` ឬ `20`) និងបង្កើន `min_child_samples`!

#### ២. GOSS និង EFB

* **GOSS (Gradient-Based One-Side Sampling)៖** គំរូណាដែលមាន $\vert g_i \vert$ ធំ (ម៉ូដែលនៅទស្សន៍ទាយខុសច្រើន) មានព័ត៌មានសំខាន់ជាងគំរូដែលមាន $\vert g_i \vert$ ជិតសូន្យ។ GOSS រក្សាទុកគំរូកំពូល $a\%$ ដែលមាន $\vert g_i \vert$ ធំទាំងអស់ ហើយទាញសំណាកចៃដន្យតែ $b\%$ ពីក្រុម $\vert g_i \vert$ តូច (ដោយគុណទម្ងន់ $\frac{1-a}{b}$ ដើម្បីកុំឱ្យលម្អៀងរបាយទិន្នន័យ) $\implies$ លឿនជាងមុនច្រើនដោយរក្សាភាពសុក្រឹតដដែល!
* **EFB (Exclusive Feature Bundling)៖** ក្នុងទិន្នន័យ Sparse (ឧ. One-Hot Encoded Columns) ជួរឈរជាច្រើនមិនដែលមានតម្លៃមិនសូន្យព្រមគ្នាទេ។ EFB ចងផ្គុំជួរឈរទាំងនោះចូលជាជួរឈរតែ $1$ (Bundle) ដើម្បីកាត់បន្ថយចំនួន Features និងសន្សំ RAM។
* **Native Categorical Optimal Partitioning៖** តម្រៀបប្រភេទ (Categories) តាមតម្លៃ $\frac{\sum g_i}{\sum h_i + \lambda}$ រួចរកចំណុចបំបែកល្អបំផុតក្នុង $O(K \log K)$ ដោយមិនបាច់ធ្វើ One-Hot Encoding!

### ២.៣ CatBoost (Categorical Boosting — Yandex, 2018)

**CatBoost** ត្រូវបានបង្កើតឡើងដើម្បីដោះស្រាយបញ្ហាធំៗ $2$ នៃ GBDT ទូទៅ៖ **(១) ជួរឈរ Categorical ដែលមាន Cardinality ខ្ពស់** និង **(២) Prediction Shift (Target Leakage ក្នុង Boosting)**។

#### ១. Oblivious Trees (Symmetric Trees — ដើមឈើស៊ីមេទ្រី)

```
  OBLIVIOUS / SYMMETRIC TREE (CatBoost):
                 [ Depth 0: age <= 30 ]
                /                      \
     [ Depth 1: income <= 5000 ]    [ Depth 1: income <= 5000 ]  <-- លក្ខខណ្ឌដូចគ្នាបេះបិទទាំងជាន់!
       /         \                    /         \
    (w_0)       (w_1)              (w_2)       (w_3)

```

* នៅគ្រប់ថ្នាំងទាំងអស់ក្នុង **ជម្រៅ (Depth) តែមួយ**, CatBoost ប្រើ **Feature ដូចគ្នា និង Threshold ដូចគ្នាបេះបិទ!**
* **អត្ថប្រយោជន៍ដ៏អស្ចារ្យទាំង ៣៖**
  1. **Built-in Structural Regularization៖** ទប់ស្កាត់ Overfitting បានល្អបំផុត (CatBoost ច្រើនតែផ្តល់លទ្ធផលល្អឥតខ្ចោះ **តាំងពី Default Hyperparameters** ដោយមិនបាច់ Tune ច្រើន!)។
  2. **Ultra-Fast Inference (Bitwise Table Lookup)៖** ដើមឈើជម្រៅ $d$ គ្រាន់តែពិនិត្យលក្ខខណ្ឌ $d$ ដង បង្កើតជាលេខ Binary ប្រវែង $d$-bit (ឧ. `101` $\to$ Leaf `#5`) ធ្វើឱ្យការទស្សន៍ទាយក្នុង Production API **លឿនជាង XGBoost/LightGBM ដល់ $10\times$–$30\times$!**
  3. ការពារកុំឱ្យដើមឈើជ្រៅចង្អៀតលើទិន្នន័យតូច។

#### ២. Ordered Target Statistics (ដោះស្រាយ Target Leakage លើ Categorical Features)

ជំនួសឱ្យការប្រើ Target Encoding ធម្មតា (ដែលយកមធ្យមភាគនៃ $y$ លើគ្រប់ជួរដេក ធ្វើឱ្យកើត Target Leakage) CatBoost បង្កើតលំដាប់ឆ្លាស់ចៃដន្យ (Random Permutation $\sigma$) រួចគណនាតម្លៃកូដសម្រាប់ជួរដេកទី $k$ ដោយប្រើ **តែទិន្នន័យដែលនៅពីមុខវា ($\sigma(j) < \sigma(k)$)** ប៉ុណ្ណោះ៖

$$
\hat{x}_{k}^{i} = \frac{\sum_{j:\, \sigma(j) < \sigma(k)} \mathbb{I}(x_j^i = x_k^i)\cdot y_j + a \cdot P}{\sum_{j:\, \sigma(j) < \sigma(k)} \mathbb{I}(x_j^i = x_k^i) + a}
$$

ដែល $P$ ជាមធ្យមភាគសកល (Prior) និង $a > 0$ ជាទម្ងន់ Smoothing។ លើសពីនេះ CatBoost ក៏បង្កើត **Categorical Feature Combinations** ដោយស្វ័យប្រវត្តិ (ឧ. ផ្សំ `province + merchant_type`)!

### ២.៤ តារាងប្រៀបធៀបសង្ខេប៖ XGBoost ធៀបនឹង LightGBM និង CatBoost

| លក្ខណៈវិនិច្ឆ័យ | XGBoost | LightGBM | CatBoost |
| :--- | :---: | :---: | :---: |
| **របៀបលូតលាស់ដើមឈើ** | Level-wise (`depthwise`) / `lossguide` | **Leaf-wise (Best-First)** | **Oblivious (Symmetric Trees)** |
| **ល្បឿនហ្វឹកហាត់ ($N > 10^6$)** | លឿន (`tree_method="hist"`) | **លឿនបំផុត + ស៊ី RAM តិចបំផុត** | មធ្យម (លឿនខ្លាំងលើ GPU) |
| **ល្បឿន Inference (Production)** | លឿន | លឿន | **លឿនបំផុត (Bitwise Lookup)** |
| **ជួរឈរ Categorical ឆៅ** | គាំទ្រ (`enable_categorical=True`) | ល្អ (`category` dtype) | **ល្អឥតខ្ចោះបំផុត (`cat_features`)** |
| **គាំទ្រ `NaN` ដោយផ្ទាល់?** | បាទ/ចាស (Sparsity-Aware) | បាទ/ចាស | បាទ/ចាស |
| **គុណភាព Default Params** | ល្អ | មធ្យម (ត្រូវ Tune លើទិន្នន័យតូច) | **ល្អបំផុត (Out-of-the-Box)** |
| **Imbalanced Data Weight** | `scale_pos_weight = N_neg / N_pos` | `scale_pos_weight` ឬ `is_unbalance=True` | `auto_class_weights="Balanced"` |
| **ពេលណាគួរជ្រើសរើស?** | ទិន្នន័យតារាងទូទៅ, សហគមន៍ធំបំផុត | **ទិន្នន័យធំមហាសាល ($N > 10^5$–$10^7$)** | **មាន Categorical ច្រើន, ទិន្នន័យតូច–មធ្យម, ត្រូវការ Inference លឿនបំផុត** |

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install xgboost lightgbm catboost scikit-learn pandas numpy`)*

### ៣.១ ការប្រៀបធៀប XGBoost, LightGBM និង CatBoost លើទិន្នន័យតារាងចម្រុះ (Native Categoricals + `NaN` + Early Stopping)

```python
import time
import warnings
import numpy as np
import pandas as pd
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.model_selection import train_test_split

warnings.filterwarnings("ignore")

# ១. បង្កើតទិន្នន័យតារាងចម្រុះប្រហាក់ប្រហែលពិត (N=12,000, Imbalanced ~12%, មាន Categorical & 8% NaN)
rng = np.random.default_rng(42)
N = 12_000

regions = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang", "Takeo"], size=N)
merchants = rng.choice([f"M_{i:03d}" for i in range(60)], size=N)  # High-Cardinality (60 ប្រភេទ!)
amount = rng.lognormal(mean=4.0, sigma=0.85, size=N)
device_score = rng.uniform(0.0, 1.0, size=N)
hour = rng.integers(0, 24, size=N)

# បញ្ចូល Missing Values 8% លើជួរឈរលេខ
amount_obs = amount.copy()
amount_obs[rng.random(N) < 0.08] = np.nan

# បង្កើតស្លាក Fraud ដែលមានអន្តរកម្ម Non-Linear រវាង Categorical (merchants, regions) និង Numerical
risky_merchants = {f"M_{i:03d}" for i in range(10)}
is_risky_m = np.isin(merchants, list(risky_merchants)).astype(float)
logits = (
    0.003 * np.clip(amount, 0, 1500)
    + 1.6 * is_risky_m
    - 2.4 * device_score
    + 0.8 * ((hour >= 23) | (hour <= 4)).astype(float)
    + np.where(regions == "Phnom Penh", 0.3, -0.1)
    - 2.2
)
y = (rng.random(N) < 1.0 / (1.0 + np.exp(-logits))).astype(int)

df = pd.DataFrame({
    "region": pd.Categorical(regions),
    "merchant": pd.Categorical(merchants),
    "amount": amount_obs.astype(np.float32),
    "device_score": device_score.astype(np.float32),
    "hour": hour.astype(np.int16),
})

# បំបែកជា 3 ផ្នែកដាច់ដោយឡែក៖ Train (60%), Val (20% សម្រាប់ Early Stopping!), Test (20% Hold-out)
X_tr, X_tmp, y_tr, y_tmp = train_test_split(df, y, test_size=0.40, stratify=y, random_state=42)
X_val, X_te, y_val, y_te = train_test_split(X_tmp, y_tmp, test_size=0.50, stratify=y_tmp, random_state=42)

# គណនា scale_pos_weight = N_neg / N_pos ពី Training Set ប៉ុណ្ណោះ
spw = float(np.sum(y_tr == 0) / np.sum(y_tr == 1))
print(f"Dataset: N={N:,} | Train Fraud Rate: {y_tr.mean()*100:.2f}% | scale_pos_weight: {spw:.2f}\n")
print(f"{'Model':22} | {'Test ROC-AUC':>12} | {'Test PR-AUC':>11} | {'Fit ms':>8} | {'Best Iter':>9}")
print("-" * 74)

# ២. XGBoost (Histogram + Native Categorical + Early Stopping)
try:
    import xgboost as xgb

    xgb_clf = xgb.XGBClassifier(
        n_estimators=1000,
        learning_rate=0.05,
        max_depth=5,
        subsample=0.8,
        colsample_bytree=0.8,
        reg_lambda=2.0,
        scale_pos_weight=spw,
        tree_method="hist",
        enable_categorical=True,       # គាំទ្រ pandas Categorical ដោយផ្ទាល់!
        early_stopping_rounds=30,
        eval_metric="aucpr",
        random_state=42,
        n_jobs=-1,
    )
    t0 = time.perf_counter()
    xgb_clf.fit(X_tr, y_tr, eval_set=[(X_val, y_val)], verbose=False)
    ms = (time.perf_counter() - t0) * 1000
    p_te = xgb_clf.predict_proba(X_te)[:, 1]
    print(f"{'1. XGBoost (Hist)':22} | {roc_auc_score(y_te, p_te):12.4f} | {average_precision_score(y_te, p_te):11.4f} | {ms:8.1f} | {xgb_clf.best_iteration:9d}")
except ImportError:
    print("1. XGBoost             | (សូមតំឡើង: pip install xgboost)")

# ៣. LightGBM (Leaf-wise + Native Categorical + Early Stopping Callback)
try:
    import lightgbm as lgb

    lgb_clf = lgb.LGBMClassifier(
        n_estimators=1000,
        learning_rate=0.05,
        num_leaves=31,
        max_depth=6,
        min_child_samples=30,          # ការពារ Overfitting នៃ Leaf-wise!
        subsample=0.8,
        subsample_freq=1,
        colsample_bytree=0.8,
        reg_lambda=2.0,
        scale_pos_weight=spw,
        random_state=42,
        n_jobs=-1,
        verbose=-1,
    )
    t0 = time.perf_counter()
    lgb_clf.fit(
        X_tr, y_tr,
        eval_set=[(X_val, y_val)],
        eval_metric="average_precision",
        callbacks=[lgb.early_stopping(stopping_rounds=30, verbose=False)],
    )
    ms = (time.perf_counter() - t0) * 1000
    p_te = lgb_clf.predict_proba(X_te)[:, 1]
    print(f"{'2. LightGBM':22} | {roc_auc_score(y_te, p_te):12.4f} | {average_precision_score(y_te, p_te):11.4f} | {ms:8.1f} | {lgb_clf.best_iteration_:9d}")
except ImportError:
    print("2. LightGBM            | (សូមតំឡើង: pip install lightgbm)")

# ៤. CatBoost (Oblivious Trees + Ordered Target Statistics + Early Stopping)
try:
    from catboost import CatBoostClassifier

    # CatBoost ទទួលជួរឈរ Categorical ជាអក្សរ/Categorical ដោយបញ្ជាក់ cat_features
    cat_cols = ["region", "merchant"]
    X_tr_cb = X_tr.astype({c: str for c in cat_cols})
    X_val_cb = X_val.astype({c: str for c in cat_cols})
    X_te_cb = X_te.astype({c: str for c in cat_cols})

    cb_clf = CatBoostClassifier(
        iterations=1000,
        learning_rate=0.05,
        depth=6,
        l2_leaf_reg=3.0,
        auto_class_weights="Balanced",
        eval_metric="PRAUC",
        early_stopping_rounds=30,
        random_seed=42,
        verbose=False,
    )
    t0 = time.perf_counter()
    cb_clf.fit(X_tr_cb, y_tr, cat_features=cat_cols, eval_set=(X_val_cb, y_val), use_best_model=True)
    ms = (time.perf_counter() - t0) * 1000
    p_te = cb_clf.predict_proba(X_te_cb)[:, 1]
    print(f"{'3. CatBoost':22} | {roc_auc_score(y_te, p_te):12.4f} | {average_precision_score(y_te, p_te):11.4f} | {ms:8.1f} | {cb_clf.get_best_iteration():9d}")
except ImportError:
    print("3. CatBoost            | (សូមតំឡើង: pip install catboost)")
```

### ៣.២ ការផ្ទៀងផ្ទាត់រូបមន្ត XGBoost Optimal Leaf Weight ($w_j^*$) និង Split Gain ពីសូន្យ

កូដខាងក្រោមផ្ទៀងផ្ទាត់គណិតវិទ្យាផ្ទៃក្នុងនៃ XGBoost សម្រាប់ Binary Log-Loss ដោយគ្មានការពឹងផ្អែកលើបណ្ណាល័យខាងក្រៅ៖

```python
import numpy as np

def xgb_leaf_weight_and_gain(
    y_true: np.ndarray,
    p_prev: np.ndarray,
    left_mask: np.ndarray,
    reg_lambda: float = 1.0,
    gamma: float = 0.0,
) -> dict[str, float]:
    """គណនា Gradient g_i, Hessian h_i, ទម្ងន់ស្លឹកល្អបំផុត w_L*, w_R* និង Split Gain នៃ XGBoost។"""
    # សម្រាប់ Binary Log-Loss: g_i = p_i - y_i, h_i = p_i * (1 - p_i)
    g = p_prev - y_true
    h = p_prev * (1.0 - p_prev)

    G_L, H_L = float(np.sum(g[left_mask])), float(np.sum(h[left_mask]))
    G_R, H_R = float(np.sum(g[~left_mask])), float(np.sum(h[~left_mask]))
    G_tot, H_tot = G_L + G_R, H_L + H_R

    w_L = -G_L / (H_L + reg_lambda)
    w_R = -G_R / (H_R + reg_lambda)
    gain = 0.5 * (
        (G_L**2) / (H_L + reg_lambda)
        + (G_R**2) / (H_R + reg_lambda)
        - (G_tot**2) / (H_tot + reg_lambda)
    ) - gamma

    return {"w_left": w_L, "w_right": w_R, "split_gain": gain, "should_split": float(gain > 0)}

# ឧទាហរណ៍៖ សំណាក 6 គំរូនៅជុំទី 1 (p_prev = 0.5 ទាំងអស់)
y_ex = np.array([1, 1, 1, 0, 0, 0], dtype=np.float64)
p_ex = np.full(6, 0.5, dtype=np.float64)
mask_perfect = np.array([True, True, True, False, False, False])

print("=== XGBoost Second-Order Split Gain & Leaf Weight Calculation ===")
for lam, gam in [(1.0, 0.0), (1.0, 1.5), (5.0, 0.0)]:
    out = xgb_leaf_weight_and_gain(y_ex, p_ex, mask_perfect, reg_lambda=lam, gamma=gam)
    print(
        f"  lambda={lam:.1f}, gamma={gam:.1f} -> w_L={out['w_left']:+.3f}, w_R={out['w_right']:+.3f} | "
        f"Gain={out['split_gain']:+.4f} | Split? {bool(out['should_split'])}"
    )
```

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **XGBoost** ប្រើ **Second-Order Taylor Expansion ($g_i, h_i$)** ជាមួយតួ Regularization ($\lambda$ សម្រាប់ $L_2$ Leaf Weights និង $\gamma$ សម្រាប់ Pruning), Column Subsampling និង Sparsity-Aware `NaN` Handling។
* **LightGBM** បង្កើនល្បឿនលើទិន្នន័យធំៗដោយ **Leaf-wise Growth**, **GOSS** និង **EFB** ប៉ុន្តែត្រូវគ្រប់គ្រង Overfitting ដោយកំណត់ `num_leaves < 2^{max_depth}` និង `min_child_samples`។
* **CatBoost** ប្រើ **Oblivious (Symmetric) Trees** (Inference លឿនបំផុត និង Default ល្អបំផុត) រួមជាមួយ **Ordered Target Statistics** ដែលលុបបំបាត់ Target Leakage លើជួរឈរ Categorical មាន Cardinality ខ្ពស់។
* ក្នុងការប្រើ **Early Stopping** លើម៉ូដែលទាំង $3$ ត្រូវបំបែក **Validation Set ដាច់ដោយឡែកពី Hold-out Test Set** ជានិច្ច ដើម្បីការពារ Test Leakage!

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ក្នុង **XGBoost Regression** ($h_i = 1$) ឧបមាថាស្លឹកមួយមានគំរូ $4$ ដែលមានក្រាដ្យង់ $g_i = \hat{y}_i - y_i = \{-2, -1, -3, -2\}$ (ដូច្នេះ $G_j = -8, H_j = 4$)៖
   * ក) គណនាដោយដៃនូវទម្ងន់ស្លឹកល្អបំផុត $w_j^* = -\frac{G_j}{H_j + \lambda}$ សម្រាប់ $\lambda = 0$ (គ្មាន Regularization) និង $\lambda = 4$។
   * ខ) ពន្យល់ពីរបៀបដែល $\lambda$ កាត់បន្ថយ Overfitting ជាពិសេសលើស្លឹកដែលមានចំនួនគំរូតិច ($H_j$ តូច)។

2. ពន្យល់ពីភាពខុសគ្នារវាង **Level-wise Growth** (XGBoost) និង **Leaf-wise Growth** (LightGBM)។ ហេតុអ្វីបានជាការទុក `num_leaves=31` (Default) ជាមួយ `max_depth=-1` ក្នុង LightGBM លើសំណុំទិន្នន័យតូច ($N = 400$) ងាយបង្ក Overfitting ខ្លាំង?

3. ពន្យល់ពីរបៀបដែល **Oblivious Trees (Symmetric Trees)** និង **Ordered Target Statistics** របស់ **CatBoost** ជួយការពារទាំង Structural Overfitting និង Target Leakage។

4. ក្នុងបញ្ហា Imbalanced Binary Classification ដែល Training Set មាន `9,500` គំរូ Class `0` និង `500` គំរូ Class `1` តើត្រូវកំណត់តម្លៃ **`scale_pos_weight`** ស្មើប៉ុន្មានក្នុង XGBoost / LightGBM?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Early Stopping Test Leakage!)៖** និស្សិតម្នាក់បំបែកទិន្នន័យតែ $2$ ផ្នែក (`X_train`, `X_test`) ហើយបញ្ជូន `X_test` ទៅក្នុង `eval_set` សម្រាប់ Early Stopping របស់ XGBoost រួចរាយការណ៍ពិន្ទុលើ `X_test` ថាជាពិន្ទុចុងក្រោយ៖

```python
xgb_clf = xgb.XGBClassifier(n_estimators=1000, early_stopping_rounds=20)
xgb_clf.fit(X_train, y_train, eval_set=[(X_test, y_test)], verbose=False)  # កំហុសធ្ងន់ធ្ងរ!
print("Final Test AUC:", roc_auc_score(y_test, xgb_clf.predict_proba(X_test)[:, 1]))
```

* **សំណួរ៖** ហេតុអ្វីបានជាការដាក់ `(X_test, y_test)` ក្នុង `eval_set` បង្កឱ្យមាន **Data Leakage** (Optimistic Bias)? តើត្រូវរៀបចំការបំបែកទិន្នន័យយ៉ាងដូចម្តេចឱ្យត្រឹមត្រូវ?

**ករណីទី ២ (LightGBM ជាប់ Underfitting / Warning `No further splits with positive gain` និង Overfitting លើទិន្នន័យតូច)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `LGBMClassifier(max_depth=4, num_leaves=64, min_child_samples=5)` លើទិន្នន័យតូច $500$ ជួរដេក។

* **សំណួរ៖** ហេតុអ្វីបានជាការដាក់ `max_depth=4` ជាមួយ `num_leaves=64` មានភាពផ្ទុយគ្នា (Redundant/Contradictory)? តើចំនួនស្លឹកអតិបរមានៃដើមឈើទ្វេភាគជម្រៅ $4$ មានត្រឹមប៉ុន្មានស្លឹក ហើយគួរកែ `num_leaves` និង `min_child_samples` យ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ពិសោធន៍ `gamma` Pruning និង `reg_lambda` នៃ XGBoost ពីសូន្យ)៖**
   * ប្រើអនុគមន៍ `xgb_leaf_weight_and_gain` ពីផ្នែក ៣.២ ដើម្បីស្វែងរក **តម្លៃអតិបរមានៃ $\gamma$ (`gamma_threshold`)** ដែលធ្វើឱ្យការបំបែក `mask_perfect` ត្រូវបានកាត់ចោល (`Gain <= 0`) នៅពេល $\lambda = 1.0$។
   * ផ្ទៀងផ្ទាត់លទ្ធផលគណនាដោយដៃ និងដោយកូដ Python។

2. **លំហាត់ទី ២ (ការប្រៀបធៀប One-Hot Encoding ធៀបនឹង Native Categorical ក្នុង XGBoost / LightGBM)៖**
   * បង្កើតតារាងទិន្នន័យ $N = 8,000$ ជួរដេកដែលមានជួរឈរ Categorical `store_id` មាន $100$ ប្រភេទ (High Cardinality) រួមជាមួយ $5$ ជួរឈរលេខ។
   * ប្រៀបធៀប **Fit Time (ms)** និង **Test ROC-AUC** រវាង៖
     1. ប្រើ `OneHotEncoder` + `XGBClassifier` (ឬ `HistGradientBoostingClassifier` បើមិនទាន់តំឡើង XGBoost)
     2. ប្រើ **Native Categorical** (`enable_categorical=True` ក្នុង XGBoost ឬ `categorical_features="from_dtype"` ក្នុង HistGBM)។

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. ការគណនាទម្ងន់ស្លឹក XGBoost ($G_j = -8, H_j = 4$)៖
   * **ក)** បើ $\lambda = 0$: $w_j^* = -\frac{-8}{4 + 0} = \mathbf{+2.0}$។ បើ $\lambda = 4$: $w_j^* = -\frac{-8}{4 + 4} = \mathbf{+1.0}$។
   * **ខ)** នៅពេលស្លឹកមួយមានគំរូតិច ($H_j$ តូច ឧ. $H_j = 1$) ការបូក $\lambda = 4$ ក្នុងភាគបែង $\frac{-G_j}{1 + 4}$ បង្រួមទម្ងន់ស្លឹកឱ្យតូចខ្លាំង (Shrinkage) ការពារកុំឱ្យស្លឹកដែលមានទិន្នន័យតិចបង្កើតតម្លៃទស្សន៍ទាយហួសហេតុ (Overfitting លើ Noise)។

2. **Level-wise** បំបែកគ្រប់ថ្នាំងតាមជាន់ស្មើៗគ្នា ចំណែក **Leaf-wise** បំបែកតែស្លឹកណាដែលកាត់ Loss បានច្រើនបំផុត។ លើទិន្នន័យតូច ($N = 400$), `max_depth=-1` និង `num_leaves=31` អនុញ្ញាតឱ្យ LightGBM បន្តបំបែកមែកតែមួយចុះជ្រៅដល់ជម្រៅ $15$–$20$ ដើម្បីទន្ទេញចាំគំរូតូចៗ (Overfit)។ ត្រូវកំណត់ `max_depth=4`, `num_leaves=12` និង `min_child_samples=20`–`30`។

3. **Oblivious Trees** បង្ខំឱ្យគ្រប់ថ្នាំងក្នុងជម្រៅតែមួយប្រើ Feature & Threshold ដូចគ្នា ដែលកាត់បន្ថយ Degrees of Freedom នៃដើមឈើ (Structural Regularization)។ ចំណែក **Ordered Target Statistics** គណនា Target Encoding នៃជួរដេកទី $k$ ដោយប្រើតែជួរដេកពីមុខវាក្នុង Random Permutation ប៉ុណ្ណោះ មិនប្រើតម្លៃ $y_k$ របស់ខ្លួនឯងឡើយ (គ្មាន Target Leakage)។

4. $\text{scale\_pos\_weight} = \frac{N_{\text{neg}}}{N_{\text{pos}}} = \frac{9,500}{500} = \mathbf{19.0}$។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Early Stopping Leakage)៖** Early Stopping ជ្រើសរើស Hyperparameter `best_iteration` ដើម្បីបង្កើនពិន្ទុលើ `eval_set`។ បើបញ្ជូន `X_test` ទៅក្នុង `eval_set` នោះព័ត៌មានពី `X_test` ត្រូវបានប្រើសម្រាប់កំណត់ចំនួនដើមឈើ ធ្វើឱ្យពិន្ទុ Test AUC ខ្ពស់លម្អៀងខុសការពិត!
   * **ដំណោះស្រាយ៖** បំបែកទិន្នន័យជា $3$ ផ្នែក (`Train` / `Validation` / `Test`) ហើយបញ្ជូនតែ `(X_val, y_val)` ចូល `eval_set` រួចវាយតម្លៃចុងក្រោយលើ `(X_test, y_test)` ដែលមិនធ្លាប់ប៉ះពាល់សោះ។

2. **ករណីទី ២ (`max_depth` vs `num_leaves`)៖** ដើមឈើទ្វេភាគជម្រៅ $d = 4$ អាចមានស្លឹកអតិបរមាត្រឹម $2^4 = \mathbf{16}$ **ស្លឹក** ប៉ុណ្ណោះ ដូច្នេះការដាក់ `num_leaves=64` គ្មានន័យទេ (ហើយ `min_child_samples=5` តូចពេកលើ $N = 500$)។ គួរកែជា `max_depth=4, num_leaves=12, min_child_samples=25`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import time
import numpy as np
import pandas as pd
from sklearn.compose import ColumnTransformer
from sklearn.ensemble import HistGradientBoostingClassifier
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import OneHotEncoder

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ស្វែងរក gamma_threshold នៃ XGBoost Split Gain ---
# ក្នុងឧទាហរណ៍ផ្នែក ៣.២៖
# Left (3 positives, p=0.5): G_L = 3*(0.5 - 1) = -1.5, H_L = 3*(0.25) = 0.75
# Right (3 negatives, p=0.5): G_R = 3*(0.5 - 0) = +1.5, H_R = 0.75
# Total: G_tot = 0, H_tot = 1.5
# ជាមួយ lambda = 1.0:
# Gain(gamma=0) = 0.5 * [ (-1.5)^2 / 1.75 + (1.5)^2 / 1.75 - 0 ] = 2.25 / 1.75 = 1.285714
G_L, H_L = -1.5, 0.75
G_R, H_R = 1.5, 0.75
lam = 1.0
gamma_threshold = 0.5 * ((G_L**2) / (H_L + lam) + (G_R**2) / (H_R + lam))

print("=== Lab 1: Exact XGBoost Gamma Pruning Threshold ===")
print(f"Max gamma before split is pruned (lambda=1.0): {gamma_threshold:.6f}")
print(f"If gamma = 1.28 -> Gain = {gamma_threshold - 1.28:+.4f} (SPLIT)")
print(f"If gamma = 1.30 -> Gain = {gamma_threshold - 1.30:+.4f} (PRUNED!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ One-Hot Encoding vs Native Categorical (100 Categories) ---
rng = np.random.default_rng(42)
N = 8_000
stores = rng.choice([f"Store_{i:03d}" for i in range(100)], size=N)
X_num = rng.standard_normal((N, 5)).astype(np.float32)

risky_stores = {f"Store_{i:03d}" for i in range(15)}
logits = 1.8 * np.isin(stores, list(risky_stores)).astype(float) + 0.8 * X_num[:, 0] - 0.6 * X_num[:, 1] - 0.4
y = (rng.random(N) < 1.0 / (1.0 + np.exp(-logits))).astype(int)

df = pd.DataFrame(X_num, columns=[f"f{i}" for i in range(5)])
df["store_id"] = pd.Categorical(stores)

X_tr, X_te, y_tr, y_te = train_test_split(df, y, test_size=0.25, stratify=y, random_state=42)

# ១. One-Hot Encoding + HistGBM (ប្រើ Scikit-Learn ដើម្បីធានាថាដំណើរការបានគ្រប់ម៉ាស៊ីន ទោះគ្មាន xgboost)
ohe_pipe = Pipeline([
    ("prep", ColumnTransformer([
        ("cat", OneHotEncoder(handle_unknown="ignore", sparse_output=False), ["store_id"]),
        ("num", "passthrough", [f"f{i}" for i in range(5)]),
    ])),
    ("clf", HistGradientBoostingClassifier(max_iter=150, learning_rate=0.05, random_state=42)),
])

t0 = time.perf_counter()
ohe_pipe.fit(X_tr, y_tr)
t_ohe = (time.perf_counter() - t0) * 1000
auc_ohe = roc_auc_score(y_te, ohe_pipe.predict_proba(X_te)[:, 1])

# ២. Native Categorical Handling (មិនបាច់ One-Hot Encoding 100 ជួរឈរទេ!)
native_clf = HistGradientBoostingClassifier(
    max_iter=150, learning_rate=0.05, categorical_features="from_dtype", random_state=42
)
t0 = time.perf_counter()
native_clf.fit(X_tr, y_tr)
t_nat = (time.perf_counter() - t0) * 1000
auc_nat = roc_auc_score(y_te, native_clf.predict_proba(X_te)[:, 1])

print("=== Lab 2: One-Hot Encoding vs Native Categorical (100 High-Cardinality Stores) ===")
print(f"1. One-Hot Encoded (105 cols) | Test ROC-AUC: {auc_ohe:.4f} | Fit Time: {t_ohe:6.1f} ms")
print(f"2. Native Categorical (6 cols)| Test ROC-AUC: {auc_nat:.4f} | Fit Time: {t_nat:6.1f} ms (លឿនជាង & សុក្រឹតជាង!)")
```