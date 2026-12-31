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

### មេរៀនទី ៨.២៖ Boosting៖ AdaBoost និង Gradient Boosting Machines (GBM & HistGradientBoosting)

*(Boosting: AdaBoost, Functional Gradient Descent, Gradient Boosting Machines, and Histogram-Based GBM)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)

* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning

* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **បែងចែកឱ្យបានច្បាស់លាស់រវាង Bagging និង Boosting** ទាំងផ្នែកស្ថាបត្យកម្ម (Parallel vs. Sequential), ប្រភេទ Base Learners (Deep Trees vs. Shallow Trees/Stumps) និងគោលដៅកាត់បន្ថយកំហុស (Variance Reduction vs. Bias Reduction)។

2. **ពន្យល់ពីគណិតវិទ្យានៃ AdaBoost (Adaptive Boosting)** តាមរយៈការកែសម្រួលទម្ងន់សំណាក ($w_i$), ទម្ងន់បោះឆ្នោតនៃដើមឈើ ($\alpha_m = \frac{1}{2}\ln\frac{1 - \epsilon_m}{\epsilon_m}$) និងមូលហេតុដែល AdaBoost រសើបខ្លាំងចំពោះ Outliers / Label Noise។

3. **ស្រាយបញ្ជាក់គោលការណ៍ Functional Gradient Descent នៃ Gradient Boosting Machines (GBM)** ($F_m(\mathbf{x}) = F_{m-1}(\mathbf{x}) + \eta h_m(\mathbf{x})$) ដោយប្រើ **Pseudo-Residuals** ($r_{i,m} = -\frac{\partial L(y_i, F(\mathbf{x}_i))}{\partial F(\mathbf{x}_i)}$) សម្រាប់ទាំង Regression (MSE) និង Classification (Log-Loss)។

4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`AdaBoostClassifier`, `GradientBoostingClassifier`, `HistGradientBoostingClassifier`)** ដើម្បីហ្វឹកហាត់ម៉ូដែល ទប់ស្កាត់ Overfitting ដោយ Shrinkage (`learning_rate`), Subsampling និង Early Stopping ព្រមទាំងប្រើប្រាស់ Histogram Binning និង Native `NaN` Handling។

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៨.១ **Bagging និង Random Forest** ហ្វឹកហាត់ដើមឈើជ្រៅៗ ($M$ ដើម) **ស្របគ្នាដោយឯករាជ្យ** ដើម្បីកាត់បន្ថយ **Variance**។ ផ្ទុយមកវិញ **Boosting** ប្រើប្រាស់ទស្សនវិជ្ជាផ្ទុយស្រឡះ៖ ជំនួសឱ្យការបង្កើតដើមឈើឯករាជ្យ វាហ្វឹកហាត់ដើមឈើរាក់ៗ (**Weak Learners** — High Bias, Low Variance) **ជាបន្តបន្ទាប់គ្នា (Sequentially)** ដោយដើមឈើថ្មីនីមួយៗផ្តោតការយកចិត្តទុកដាក់លើការ **កែកំហុសដែលដើមឈើមុនៗបានធ្វើខុស** ដើម្បីកាត់បន្ថយ **Bias** ជាលំដាប់!

### ២.១ Bagging (Random Forest) ធៀបនឹង Boosting

```
  BAGGING (Parallel — កាត់បន្ថយ Variance):
    [Data] ──┬──► Tree 1 (Deep, Independent) ──┐
             ├──► Tree 2 (Deep, Independent) ──┼──► Average / Soft Voting
             └──► Tree M (Deep, Independent) ──┘

  BOOSTING (Sequential — កាត់បន្ថយ Bias):
    [Data] ──► Tree 1 (Shallow) ──► [Errors/Residuals] ──► Tree 2 ──► [Errors] ──► ... ──► Tree M
                  │                                           │                              │
                  └───────────────────────► Weighted Sum (F_0 + η*h_1 + η*h_2 + ... + η*h_M) ◄┘

```

> **ចំណុចខុសគ្នាដ៏គ្រោះថ្នាក់ដែលត្រូវចងចាំ៖**
> ក្នុង **Random Forest** ការបង្កើន `n_estimators` ($M$) មិនធ្វើឱ្យ Overfit ឡើយ។ ប៉ុន្តែក្នុង **Boosting** ដោយសារដើមឈើថ្មីដេញកែកំហុសដើមឈើមុនៗឥតឈប់ឈរ **ការបង្កើន `n_estimators` ធំពេកអាចធ្វើឱ្យម៉ូដែល Overfit ធ្ងន់ធ្ងរ (ទន្ទេញចាំ Noise ក្នុងទិន្នន័យហ្វឹកហាត់)!** ដូច្នេះ Boosting ត្រូវការ **Shrinkage (`learning_rate`)** និង **Early Stopping** ជាកំហិត។

### ២.២ AdaBoost (Adaptive Boosting)

**AdaBoost** (បង្កើតដោយ Yoav Freund និង Robert Schapire ឆ្នាំ ១៩៩៧) ជាក្បួនដោះស្រាយ Boosting ដំបូងគេដែលជោគជ័យខ្លាំង ដោយប្រើ **Decision Stumps** (ដើមឈើជម្រៅ $1$ គឺ `max_depth=1` ដែលមានតែ $1$ Split និង $2$ ស្លឹក) ជា Weak Learners។

#### ក្បួនដំណើរការគណិតវិទ្យានៃ AdaBoost (Binary $y_i \in \{-1, +1\}$)

1. **កំណត់ទម្ងន់ដំបូងស្មើគ្នាសម្រាប់គ្រប់គំរូទិន្នន័យទាំង $N$៖** $w_i^{(1)} = \frac{1}{N}$។

2. **សម្រាប់ជុំនីមួយៗ $m = 1, 2, \dots, M$៖**

   * ហ្វឹកហាត់ Weak Learner $h_m(\mathbf{x}) \in \{-1, +1\}$ ដោយបង្រួម **Weighted Classification Error**៖
     $$
     \epsilon_m = \frac{\sum_{i=1}^{N} w_i^{(m)} \mathbb{I}\big(y_i \neq h_m(\mathbf{x}_i)\big)}{\sum_{i=1}^{N} w_i^{(m)}}
     $$

   * គណនា **ទម្ងន់សំឡេងបោះឆ្នោត (Model Say / Weight)** នៃដើមឈើទី $m$៖
     $$
     \alpha_m = \frac{1}{2} \ln\left(\frac{1 - \epsilon_m}{\epsilon_m}\right)
     $$
     * *សង្កេត៖* បើដើមឈើឆ្លាត ($\epsilon_m \to 0$) $\implies \alpha_m$ ធំវិជ្ជមាន; បើស្មើទស្សន៍ទាយចៃដន្យ ($\epsilon_m = 0.5$) $\implies \alpha_m = 0$ (គ្មានសិទ្ធិបោះឆ្នោត)។

   * **កែសម្រួលទម្ងន់សំណាក (Sample Reweighting)៖** បង្កើនទម្ងន់ដល់គំរូដែល **ទស្សន៍ទាយខុស** (ដើម្បីបង្ខំឱ្យដើមឈើបន្ទាប់យកចិត្តទុកដាក់លើវាខ្លាំងជាងមុន) និងបន្ថយទម្ងន់ដល់គំរូដែលទស្សន៍ទាយត្រូវ រួចធ្វើណម៉ាល់ឱ្យផលបូកស្មើ $1$៖
     $$
     w_i^{(m+1)} \propto w_i^{(m)} \exp\big(-\alpha_m y_i h_m(\mathbf{x}_i)\big)
     $$

3. **ការទស្សន៍ទាយចុងក្រោយ៖**
   $$
   \hat{y}(\mathbf{x}) = \text{sign}\left(\sum_{m=1}^{M} \alpha_m h_m(\mathbf{x})\right)
   $$

* **ដែនកំណត់ស្នូលនៃ AdaBoost៖** តាមគណិតវិទ្យា AdaBoost បង្រួម **Exponential Loss** $L(y, F) = e^{-y F(\mathbf{x})}$ ដែលដាក់ទណ្ឌកម្មអិចស្ប៉ូណង់ស្យែលធ្ងន់ធ្ងរលើកំហុសធំៗ។ ហេតុនេះ ប្រសិនបើទិន្នន័យមាន **Outliers ឬ Label Noise (ស្លាកខុស)** នោះ AdaBoost នឹងបង្កើនទម្ងន់លើ Outliers ទាំងនោះខ្លាំងហួសហេតុ ធ្វើឱ្យម៉ូដែលងាយ **Overfit លើ Noise**!

### ២.៣ Gradient Boosting Machines (GBM): Functional Gradient Descent

**Gradient Boosting** (Jerome Friedman, 2001) ដោះស្រាយដែនកំណត់នៃ AdaBoost ដោយមិនកែប្រែទម្ងន់សំណាក $w_i$ ទេ ហើយក៏មិនជាប់កំហិតតែលើ Exponential Loss ដែរ — វាអនុញ្ញាតឱ្យប្រើ **អនុគមន៍កំហុសដែលមានដេរីវេណាមួយក៏បាន ($L(y, F(\mathbf{x}))$)** ដូចជា MSE, MAE, Huber Loss, Log-Loss ឬ Poisson Loss!

#### គំនិតដ៏អស្ចារ្យ៖ Gradient Descent ក្នុងលំហអនុគមន៍ (Function Space)

* ក្នុង Neural Networks យើងធ្វើ Gradient Descent លើ **វ៉ិចទ័រប៉ារ៉ាម៉ែត្រ $\mathbf{w}$**៖ $\mathbf{w}_m = \mathbf{w}_{m-1} - \eta \nabla_{\mathbf{w}} L$។

* ក្នុង **Gradient Boosting** យើងធ្វើ Gradient Descent ដោយផ្ទាល់លើ **អនុគមន៍ទស្សន៍ទាយ $F(\mathbf{x})$** ដោយបន្ថែមដើមឈើតម្រែតម្រង់ (Regression Tree) $h_m(\mathbf{x})$ ដែលរៀនតាម **ក្រាដ្យង់អវិជ្ជមាន (Pseudo-Residuals)**!

#### ក្បួនដំណើរការគណិតវិទ្យានៃ Gradient Boosting

1. **ចាប់ផ្តើមដោយតម្លៃថេរដំបូង $F_0(\mathbf{x})$៖**
   $$
   F_0(\mathbf{x}) = \arg\min_{\gamma} \sum_{i=1}^{N} L(y_i, \gamma)
   $$
   * *MSE Regression:* $F_0(\mathbf{x}) = \bar{y}$ (មធ្យមភាគនៃ $y$)។
   * *Binary Classification (Log-Loss):* $F_0(\mathbf{x}) = \ln\left(\frac{\bar{p}}{1 - \bar{p}}\right)$ (Log-Odds ដើម)។

2. **សម្រាប់ជុំនីមួយៗ $m = 1, 2, \dots, M$៖**

   * **ជំហាន ក — គណនា Pseudo-Residuals (ក្រាដ្យង់អវិជ្ជមានធៀបនឹងទិន្នផលបច្ចុប្បន្ន)៖**
     $$
     r_{i, m} = -\left[ \frac{\partial L\big(y_i, F(\mathbf{x}_i)\big)}{\partial F(\mathbf{x}_i)} \right]_{F = F_{m-1}}, \qquad i = 1, \dots, N
     $$
     * *ករណី Regression (Squared Error $L = \frac{1}{2}(y_i - F_i)^2$)៖*
       $$
       r_{i, m} = -\big(-(y_i - F_{m-1}(\mathbf{x}_i))\big) = \mathbf{y_i - F_{m-1}(\mathbf{x}_i)} \quad (\text{កំហុស Residual ពិតប្រាកដ!})
       $$
     * *ករណី Binary Classification (Log-Loss ជាមួយ $\hat{p}_{i} = \sigma(F_{m-1}(\mathbf{x}_i))$)៖*
       $$
       r_{i, m} = \mathbf{y_i - \hat{p}_i} \quad (\text{គម្លាតប្រូបាប៊ីលីតេ!})
       $$

   * **ជំហាន ខ — ហ្វឹកហាត់ Regression Tree រាក់មួយ $h_m(\mathbf{x})$** ដើម្បីទស្សន៍ទាយ $r_{i,m}$ ពី $\mathbf{x}_i$ (ទោះជាបញ្ហា Classification ក៏ $h_m$ នៅតែជា **Regression Tree** ព្រោះ $r_{i,m} \in [-1, 1]$ ជាចំនួនពិតជាប់!)។

   * **ជំហាន គ — ធ្វើបច្ចុប្បន្នភាពម៉ូដែលដោយ Shrinkage (Learning Rate $\eta \in (0, 1]$)៖**
     $$
     F_m(\mathbf{x}) = F_{m-1}(\mathbf{x}) + \eta \, h_m(\mathbf{x})
     $$

### ២.៤ Regularization ក្នុង Boosting និង Histogram-Based GBM (`HistGradientBoosting`)

#### ១. បច្ចេកទេស Regularization ទាំង ៤ ដើម្បីទប់ស្កាត់ Overfitting ក្នុង GBM

1. **Shrinkage (`learning_rate` $\eta$) ធៀបនឹង `n_estimators` ($M$)៖** ការប្រើ $\eta$ តូច (ឧ. `0.03`–`0.1`) ជាមួយដើមឈើច្រើន ($M = 200$–$1,000$) ជួយឱ្យម៉ូដែលរៀនយឺតៗតែមានសមត្ថភាព Generalization ល្អជាងការប្រើ $\eta$ ធំជាមួយដើមឈើតិច។

2. **Tree Complexity (`max_depth` / `max_leaf_nodes`)៖** ខុសពី Random Forest ដែលប្រើដើមឈើជ្រៅ, GBM ប្រើ **ដើមឈើរាក់ (`max_depth = 3` ដល់ `8` ឬ `max_leaf_nodes = 31`)**។ `max_depth = d` អនុញ្ញាតឱ្យម៉ូដែលចាប់យក Feature Interactions កម្រិត $d$។

3. **Stochastic Gradient Boosting (`subsample < 1.0`)៖** ហ្វឹកហាត់ដើមឈើនីមួយៗលើសំណុំរងចៃដន្យ (ឧ. `subsample = 0.8`, គ្មាន Replacement) ដើម្បីកាត់បន្ថយ Variance និងបង្កើនល្បឿន (ស្រដៀងគំនិត Bagging!)។

4. **Early Stopping (`early_stopping=True`)៖** តាមដាន Validation Loss រៀងរាល់ជុំ ហើយឈប់ហ្វឹកហាត់ដោយស្វ័យប្រវត្តិនៅពេល Validation Loss ឈប់ថយចុះអស់ចំនួន `n_iter_no_change` ជុំជាប់ៗគ្នា។

#### ២. Histogram-Based Gradient Boosting (`HistGradientBoostingClassifier` / `Regressor`)

`GradientBoostingClassifier` បុរាណក្នុង Scikit-Learn យឺតខ្លាំងនៅពេល $N > 10,000$ ព្រោះវាត្រូវតម្រៀប ($O(N \log N)$) និងស្កេនគ្រប់ចំណុចបំបែកទាំងអស់លើរាល់ Feature។ ដើម្បីដោះស្រាយបញ្ហានេះ Scikit-Learn បានណែនាំ **`HistGradientBoosting`** (យកគំរូតាម **LightGBM**) ដែលមានគុណសម្បត្តិធំៗ $4$៖

1. **Histogram Binning ($255$ Bins)៖** បង្រួមតម្លៃលេខជាប់ទៅជា $255$ ប្រអប់ (Bins) មុនពេលហ្វឹកហាត់ $\implies$ **លឿនជាង GBM បុរាណពី $10\times$ ដល់ $100\times$!**

2. **Native Missing Value (`NaN`) Support៖** មិនចាំបាច់ប្រើ `SimpleImputer` ទេ ព្រោះវារៀនដោយស្វ័យប្រវត្តិថាតើ `NaN` គួរដើរទៅមែកឆ្វេង ឬមែកស្តាំនៅរាល់ Split Node!

3. **Native Categorical Support (`categorical_features="from_dtype"`)៖** អាចដំណើរការជួរឈរ `category` ដោយផ្ទាល់ដោយមិនបាច់ធ្វើ One-Hot Encoding។

4. **Native $L_2$ Leaf Regularization (`l2_regularization`) និង Multi-threading (OpenMP)**។

#### តារាងប្រៀបធៀប៖ Random Forest ធៀបនឹង AdaBoost, Standard GBM និង HistGradientBoosting

| លក្ខណៈវិនិច្ឆ័យ | Random Forest | AdaBoost | Standard GBM | HistGradientBoosting |
| :--- | :---: | :---: | :---: | :---: |
| **របៀបហ្វឹកហាត់** | Parallel (ឯករាជ្យ) | Sequential | Sequential | Sequential (Multi-threaded Bins) |
| **គោលដៅកាត់បន្ថយកំហុស** | **Variance** | **Bias** | **Bias** | **Bias** |
| **ជម្រៅដើមឈើលំនាំដើម** | ជ្រៅ (`None`) | រាក់បំផុត (Stump `1`) | រាក់ (`max_depth=3`) | រាក់ (`max_leaf_nodes=31`) |
| **ហានិភ័យ Overfit ពេល $M$ ធំ** | **គ្មាន** | មធ្យម–ខ្ពស់ (លើ Noise) | **ខ្ពស់ (ត្រូវការ Early Stop)** | **ខ្ពស់ (មាន Early Stop ស្រាប់)** |
| **ភាពធន់នឹង Outliers/Noise** | ខ្ពស់ | **ទាប (Exp Loss)** | ខ្ពស់ (អាចប្តូរ Loss បាន) | ខ្ពស់ |
| **គាំទ្រ `NaN` ដោយផ្ទាល់?** | ទេ | ទេ | ទេ | **បាទ/ចាស (Native!)** |
| **ល្បឿនលើ $N = 100,000$** | មធ្យម–លឿន | យឺត | យឺតខ្លាំង | **លឿនបំផុត ($10\times$–$100\times$)** |

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការប្រៀបធៀប AdaBoost, Standard GBM និង HistGradientBoosting (រួមទាំង Native `NaN`)

```python
import time
import numpy as np
from sklearn.datasets import make_classification
from sklearn.ensemble import (
    AdaBoostClassifier,
    GradientBoostingClassifier,
    HistGradientBoostingClassifier,
    RandomForestClassifier,
)
from sklearn.impute import SimpleImputer
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.tree import DecisionTreeClassifier

# ១. បង្កើតទិន្នន័យ Non-Linear ធំល្មម (N=8,000, 20 Features) និងបញ្ចូល Missing Values 8%
rng = np.random.default_rng(42)
X, y = make_classification(
    n_samples=8_000, n_features=20, n_informative=12, n_redundant=4,
    n_clusters_per_class=2, flip_y=0.05, random_state=42,
)
X[rng.random(X.shape) < 0.08] = np.nan
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

# ម៉ូដែលទូទៅត្រូវការ SimpleImputer ប៉ុន្តែ HistGradientBoosting គាំទ្រ NaN ដោយផ្ទាល់!
models = {
    "1. Random Forest (200)": Pipeline([
        ("imp", SimpleImputer(strategy="median")),
        ("clf", RandomForestClassifier(n_estimators=200, n_jobs=-1, random_state=42)),
    ]),
    "2. AdaBoost (200 Stumps)": Pipeline([
        ("imp", SimpleImputer(strategy="median")),
        ("clf", AdaBoostClassifier(
            estimator=DecisionTreeClassifier(max_depth=1),
            n_estimators=200, learning_rate=0.5, random_state=42,
        )),
    ]),
    "3. Standard GBM (200)": Pipeline([
        ("imp", SimpleImputer(strategy="median")),
        ("clf", GradientBoostingClassifier(
            n_estimators=200, learning_rate=0.1, max_depth=3, subsample=0.8, random_state=42,
        )),
    ]),
    "4. HistGBM (Native NaN)": HistGradientBoostingClassifier(
        max_iter=200, learning_rate=0.1, max_leaf_nodes=31,
        early_stopping=True, random_state=42,
    ),
}

print("=== Boosting Benchmark on N=8,000 (with 8% Missing Values) ===")
print(f"{'Model':26} | {'Test ROC-AUC':>12} | {'Fit Time (ms)':>13}")
print("-" * 58)
for name, clf in models.items():
    t0 = time.perf_counter()
    clf.fit(X_tr, y_tr)
    fit_ms = (time.perf_counter() - t0) * 1000
    te_auc = roc_auc_score(y_te, clf.predict_proba(X_te)[:, 1])
    print(f"{name:26} | {te_auc:12.4f} | {fit_ms:13.1f}")
```

### ៣.២ ពិសោធន៍ Overfitting ក្នុង Boosting (`n_estimators` ធំពេក) ធៀបនឹង Shrinkage + Early Stopping

```python
import numpy as np
from sklearn.datasets import make_classification
from sklearn.ensemble import GradientBoostingClassifier
from sklearn.metrics import log_loss
from sklearn.model_selection import train_test_split

X_s, y_s = make_classification(
    n_samples=1_500, n_features=20, n_informative=8, flip_y=0.12, random_state=42
)
X_tr, X_te, y_tr, y_te = train_test_split(X_s, y_s, test_size=0.30, stratify=y_s, random_state=42)

# ១. ហ្វឹកហាត់ GBM ជាមួយ learning_rate ធំ (0.5) និងដើមឈើ 300 ដើម (គ្មាន Early Stopping)
gbm_fast = GradientBoostingClassifier(
    n_estimators=300, learning_rate=0.5, max_depth=4, random_state=42
).fit(X_tr, y_tr)

# ប្រើ staged_predict_proba ដើម្បីតាមដាន Train/Test Log-Loss នៅរាល់ជំហានដើមឈើ!
tr_losses = [log_loss(y_tr, p) for p in gbm_fast.staged_predict_proba(X_tr)]
te_losses = [log_loss(y_te, p) for p in gbm_fast.staged_predict_proba(X_te)]
best_m = int(np.argmin(te_losses)) + 1

print("=== ១. Boosting Overfitting Curve (lr=0.5, max_depth=4, 12% Label Noise) ===")
for m in [10, 30, 100, 300]:
    print(f"  Trees={m:3d} | Train LogLoss: {tr_losses[m-1]:.4f} | Test LogLoss: {te_losses[m-1]:.4f}")
print(f"  --> Best Test LogLoss was at Tree #{best_m} ({te_losses[best_m-1]:.4f}), then OVERFITTED!\n")

# ២. ដំណោះស្រាយ៖ Shrinkage (lr=0.05) + Subsample (0.8) + Early Stopping (n_iter_no_change=15)
gbm_safe = GradientBoostingClassifier(
    n_estimators=500, learning_rate=0.05, max_depth=3, subsample=0.8,
    validation_fraction=0.15, n_iter_no_change=15, random_state=42,
).fit(X_tr, y_tr)

safe_te_loss = log_loss(y_te, gbm_safe.predict_proba(X_te))
print("=== ២. Regularized GBM with Early Stopping ===")
print(f"  Stopped automatically at {gbm_safe.n_estimators_} / 500 trees | Test LogLoss: {safe_te_loss:.4f}")
```

### ៣.៣ ការបង្ហាញ Step-by-Step Residual Fitting នៃ Gradient Boosting Regression

```python
import numpy as np
from sklearn.metrics import mean_squared_error
from sklearn.tree import DecisionTreeRegressor

# ទិន្នន័យសាមញ្ញមិនមែនលីនែអ៊ែរ y = sin(x) + noise
rng = np.random.default_rng(42)
X_reg = np.linspace(0, 6, 150).reshape(-1, 1)
y_reg = np.sin(X_reg[:, 0]) + rng.normal(0, 0.15, size=150)

# ជំហានទី ០៖ F_0(x) = mean(y)
lr = 0.25
F_pred = np.full_like(y_reg, fill_value=np.mean(y_reg))
print(f"Step 0 (Constant Mean F_0) | Train MSE: {mean_squared_error(y_reg, F_pred):.4f}")

# ជំហានទី ១ ដល់ ៥៖ ហ្វឹកហាត់ដើមឈើរាក់ (max_depth=2) លើ Pseudo-Residuals (y - F_pred)
for m in range(1, 6):
    residuals = y_reg - F_pred  # -d(0.5*(y - F)^2)/dF = y - F
    tree = DecisionTreeRegressor(max_depth=2, random_state=42).fit(X_reg, residuals)
    F_pred = F_pred + lr * tree.predict(X_reg)
    print(f"Step {m} (Fit Tree to r_{m})   | Train MSE: {mean_squared_error(y_reg, F_pred):.4f}")
```

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Boosting** ហ្វឹកហាត់ Weak Learners (ដើមឈើរាក់ៗ) **ជាបន្តបន្ទាប់គ្នា (Sequentially)** ដើម្បីកាត់បន្ថយ **Bias** ដោយដើមឈើថ្មីកែកំហុសដើមឈើមុនៗ។

* **AdaBoost** បង្កើនទម្ងន់ $w_i$ លើសំណាកដែលទស្សន៍ទាយខុស និងប្រើទម្ងន់បោះឆ្នោត $\alpha_m = \frac{1}{2}\ln\frac{1-\epsilon_m}{\epsilon_m}$ ប៉ុន្តែរសើបខ្លាំងចំពោះ Outliers/Label Noise ដោយសារ Exponential Loss។

* **Gradient Boosting (GBM)** អនុវត្ត **Functional Gradient Descent** ដោយហ្វឹកហាត់ Regression Tree លើ **Pseudo-Residuals** ($r_{i,m} = -\frac{\partial L}{\partial F}$) ហើយអាចប្រើជាមួយ Differentiable Loss ណាមួយក៏បាន។

* ខុសពី Random Forest, Boosting **អាច Overfit** នៅពេល `n_estimators` ធំពេក ដូច្នេះត្រូវប្រើ **Shrinkage (`learning_rate`)**, `max_depth` រាក់, `subsample < 1.0` និង **Early Stopping**។ ក្នុង Scikit-Learn, **`HistGradientBoosting`** លឿនជាង GBM បុរាណ $10\times$–$100\times$ និងគាំទ្រ `NaN` ដោយផ្ទាល់!

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ក្នុងក្បួនដោះស្រាយ **AdaBoost** ឧបមាថា Decision Stump ទី $m$ មាន Weighted Error $\epsilon_m = 0.20$៖
   * ក) គណនាដោយដៃនូវទម្ងន់បោះឆ្នោត $\alpha_m = \frac{1}{2}\ln\left(\frac{1-\epsilon_m}{\epsilon_m}\right)$ (ប្រើ $\ln 4 \approx 1.386$)។
   * ខ) តើ $\alpha_m$ ស្មើប៉ុន្មានប្រសិនបើ $\epsilon_m = 0.50$? ហើយតើអ្វីកើតឡើងចំពោះទម្ងន់សំណាក $w_i$ នៃ Outliers ដែលមានស្លាកខុស (Label Noise) ក្រោយ $50$ ជុំ?

2. ហេតុអ្វីបានជានៅក្នុង **Gradient Boosting Classification** (`GradientBoostingClassifier`) ដើមឈើមូលដ្ឋាន (Base Learners $h_m$) នីមួយៗនៅតែជា **Regression Trees** មិនមែន Classification Trees ទេ?

3. ពន្យល់ពីទំនាក់ទំនង Trade-off រវាង `learning_rate` ($\eta$) និង `n_estimators` ($M$) ក្នុង Gradient Boosting។ ហេតុអ្វីបានជាការប្រើ `learning_rate = 0.05` និង `n_estimators = 400` ជាទូទៅផ្តល់លទ្ធផលល្អជាង `learning_rate = 0.5` និង `n_estimators = 40`?

4. ពន្យល់ពីមូលហេតុដែល **`HistGradientBoostingClassifier`** លឿនជាង `GradientBoostingClassifier` បុរាណដល់ $10\times$–$100\times$ លើសំណុំទិន្នន័យធំ ($N = 100,000$) និងរបៀបដែលវាដោះស្រាយតម្លៃ `NaN` ដោយមិនបាច់ប្រើ `SimpleImputer`។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Gradient Boosting Overfitting ធ្ងន់ធ្ងរលើទិន្នន័យតារាង)៖** និស្សិតម្នាក់ធ្លាប់ប្រើ Random Forest ជាមួយ `max_depth=None` ហើយយកទម្លាប់ដដែលមកដាក់ក្នុង Gradient Boosting៖

```python
from sklearn.ensemble import GradientBoostingClassifier

gbm = GradientBoostingClassifier(
    n_estimators=500,
    learning_rate=0.5,
    max_depth=None,      # កំហុសធ្ងន់ធ្ងរ!
    random_state=42,
)
gbm.fit(X_train, y_train)
# Train AUC = 1.0000 | Validation AUC = 0.7810 (Overfit ខ្លាំង និងរត់យឺតណាស់!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `max_depth=None` ដំណើរការល្អក្នុង Random Forest ប៉ុន្តែបំផ្លាញ Gradient Boosting? ចូរកែសម្រួល Hyperparameters ទាំង $4$ (`max_depth`, `learning_rate`, `subsample`, `n_iter_no_change`) ឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (`ValueError: Input X contains NaN` ក្នុង Standard GBM/AdaBoost)៖** វិស្វករម្នាក់បញ្ជូនតារាងទិន្នន័យដែលមានតម្លៃ `NaN` ចូល `GradientBoostingClassifier().fit(X_train, y_train)` ហើយកម្មវិធីលោត `ValueError: Input X contains NaN`។

* **សំណួរ៖** ចូរបង្ហាញដំណោះស្រាយ $2$ យ៉ាង (វិធីទី ១ ដោយប្រើ Pipeline ជាមួយ Standard GBM និងវិធីទី ២ ដោយប្តូរទៅម៉ូដែល Boosting ទំនើបក្នុង Scikit-Learn ដែលគាំទ្រ `NaN` ដោយផ្ទាល់ និងលឿនជាង)។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរថ្នាក់ `MiniGradientBoostingRegressor` ពីសូន្យ និងផ្ទៀងផ្ទាត់ជាមួយ Scikit-Learn)៖**
   * សរសេរថ្នាក់ `MiniGradientBoostingRegressor(n_estimators=50, learning_rate=0.1, max_depth=3, random_state=42)` ដោយប្រើ `DecisionTreeRegressor`៖
     1. ក្នុង `.fit(X, y)`៖ រក្សាទុក `self.init_pred_ = float(np.mean(y))` រួចក្នុង Loop ចំនួន `n_estimators` ដង គណនា `residuals = y - F_pred`, ហ្វឹកហាត់ `DecisionTreeRegressor(max_depth=self.max_depth)` លើ `(X, residuals)` និងធ្វើបច្ចុប្បន្នភាព `F_pred += self.learning_rate * tree.predict(X)`។
     2. ក្នុង `.predict(X)`៖ គណនា `self.init_pred_ + sum(lr * tree.predict(X))`។
   * ផ្ទៀងផ្ទាត់លើទិន្នន័យ `load_diabetes()` ធៀបនឹង `GradientBoostingRegressor(n_estimators=50, learning_rate=0.1, max_depth=3, random_state=42)` របស់ Scikit-Learn (ត្រូវមាន Test RMSE ដូចគ្នាបេះបិទ!)។

2. **លំហាត់ទី ២ (ការប្រៀបធៀបភាពធន់នឹង Label Noise៖ AdaBoost ធៀបនឹង HistGradientBoosting)៖**
   * បង្កើតទិន្នន័យ Binary Classification ចំនួន $3$ កម្រិត Noise៖ `flip_y = 0.01`, `flip_y = 0.10`, `flip_y = 0.25` ($N = 2,000$)។
   * ប្រៀបធៀប **Test ROC-AUC** រវាង `AdaBoostClassifier(n_estimators=150, learning_rate=1.0)` និង `HistGradientBoostingClassifier(max_iter=150, learning_rate=0.05, l2_regularization=1.0, early_stopping=True)` លើកម្រិត Noise ទាំង $3$ ដើម្បីផ្ទៀងផ្ទាត់ថា AdaBoost រសើបនឹង Label Noise ខ្លាំងជាង!

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. ការគណនា AdaBoost ($\epsilon_m = 0.20$)៖
   * **ក)** $\alpha_m = \frac{1}{2}\ln\left(\frac{1 - 0.20}{0.20}\right) = \frac{1}{2}\ln(4) \approx \frac{1.386}{2} = \mathbf{0.693}$។
   * **ខ)** បើ $\epsilon_m = 0.50 \implies \alpha_m = \frac{1}{2}\ln(1) = \mathbf{0}$ (ម៉ូដែលចៃដន្យគ្មានសិទ្ធិបោះឆ្នោត)។ សម្រាប់ Outliers ដែលមានស្លាកខុស ដើមឈើភាគច្រើននឹងទស្សន៍ទាយវាខុសជាប់ៗគ្នា ធ្វើឱ្យទម្ងន់ $w_i$ របស់ Outliers កើនឡើងតាមអិចស្ប៉ូណង់ស្យែលគ្របដណ្តប់លើទិន្នន័យធម្មតា បង្កជា Overfitting។

2. ក្នុង Gradient Boosting Classification គោលដៅដែលដើមឈើ $h_m$ ត្រូវហ្វឹកហាត់តាមគឺ **Pseudo-Residuals** $r_{i,m} = y_i - \hat{p}_i \in (-1, +1)$ ដែលជា **ចំនួនពិតជាប់ (Continuous Values)** មិនមែនស្លាកដាច់ $\{0, 1\}$ ទេ។ ដូច្នេះ ដើមឈើ $h_m$ ត្រូវតែជា **Regression Tree** ដើម្បីទស្សន៍ទាយតម្លៃជាប់ទាំងនោះ!

3. Learning rate $\eta$ តូចដើរតួជា **Shrinkage Regularization** ដែលកំណត់ជំហានកែប្រែនីមួយៗឱ្យតូចនិងប្រុងប្រយ័ត្ន ការពារកុំឱ្យដើមឈើតែ $1$–$2$ ដើមដំបូងគ្របដណ្តប់ ឬ Overshoot លើ Noise។ ដូច្នេះការប្រើ $\eta$ តូច + $M$ ធំល្មម (រួមជាមួយ Early Stopping) ស្ទើរតែតែងតែផ្តល់ Validation Score ល្អជាង $\eta$ ធំ + $M$ តូច។

4. `HistGradientBoostingClassifier` បង្រួមលក្ខណៈពិសេសជាប់ទាំងអស់ទៅជា $255$ ប្រអប់ (Histogram Bins) ជាមុន ដូច្នេះនៅរាល់ Split Node វាគ្រាន់តែស្កេនយ៉ាងច្រើន $255$ ចំណុចបំបែកជំនួសឱ្យ $N = 100,000$ ចំណុច ($O(\#\text{bins})$ ជំនួសឱ្យ $O(N \log N)$)។ សម្រាប់ `NaN` នៅរាល់ Split វាសាកល្បងបញ្ជូនគំរូ `NaN` ទាំងអស់ទៅមែកឆ្វេងម្តង និងមែកស្តាំម្តង រួចជ្រើសរើសទិសដៅណាដែលកាត់បន្ថយ Loss បានច្រើនជាងគេ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Deep Trees ក្នុង GBM)៖** Random Forest ត្រូវការដើមឈើជ្រៅ (`max_depth=None`, Low Bias) ដើម្បីកាត់ Variance តាមមធ្យមភាគ។ ផ្ទុយទៅវិញ ក្នុង GBM ប្រសិនបើដាក់ `max_depth=None` នោះដើមឈើទី $1$ នឹងទន្ទេញចាំទិន្នន័យហ្វឹកហាត់ស្ទើរ $100\%$ ភ្លាមៗ ហើយ `learning_rate=0.5` រុញឱ្យ Overfit ធ្ងន់ធ្ងរ!
   * **កូដកែសម្រួល៖**
     ```python
     gbm = GradientBoostingClassifier(
         n_estimators=500, learning_rate=0.05, max_depth=3,
         subsample=0.8, validation_fraction=0.15, n_iter_no_change=15, random_state=42,
     )
     ```

2. **ករណីទី ២ (`NaN` ក្នុង GBM)៖**
   * *វិធីទី ១៖* រុំក្នុង `Pipeline([("imp", SimpleImputer(strategy="median", add_indicator=True)), ("gbm", GradientBoostingClassifier())])`។
   * *វិធីទី ២ (ណែនាំ)៖* ប្តូរទៅ **`HistGradientBoostingClassifier(early_stopping=True)`** ដែលគាំទ្រ `NaN` ដោយផ្ទាល់ និងលឿនជាងច្រើន!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import load_diabetes, make_classification
from sklearn.ensemble import AdaBoostClassifier, GradientBoostingRegressor, HistGradientBoostingClassifier
from sklearn.metrics import mean_squared_error, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier, DecisionTreeRegressor

# --- ដំណោះស្រាយលំហាត់ទី ១៖ MiniGradientBoostingRegressor ពីសូន្យ vs Scikit-Learn ---
class MiniGradientBoostingRegressor:
    def __init__(
        self, n_estimators: int = 50, learning_rate: float = 0.1, max_depth: int = 3, random_state: int = 42
    ) -> None:
        self.n_estimators = n_estimators
        self.learning_rate = learning_rate
        self.max_depth = max_depth
        self.random_state = random_state
        self.init_pred_: float = 0.0
        self.trees_: list[DecisionTreeRegressor] = []

    def fit(self, X: np.ndarray, y: np.ndarray) -> "MiniGradientBoostingRegressor":
        self.init_pred_ = float(np.mean(y))
        self.trees_ = []
        F_pred = np.full(len(y), self.init_pred_, dtype=np.float64)

        for m in range(self.n_estimators):
            residuals = y - F_pred
            tree = DecisionTreeRegressor(max_depth=self.max_depth, random_state=self.random_state + m)
            tree.fit(X, residuals)
            F_pred += self.learning_rate * tree.predict(X)
            self.trees_.append(tree)
        return self

    def predict(self, X: np.ndarray) -> np.ndarray:
        preds = np.full(len(X), self.init_pred_, dtype=np.float64)
        for tree in self.trees_:
            preds += self.learning_rate * tree.predict(X)
        return preds

diab = load_diabetes()
X_tr, X_te, y_tr, y_te = train_test_split(diab.data, diab.target, test_size=0.25, random_state=42)

mini_gbm = MiniGradientBoostingRegressor(n_estimators=50, learning_rate=0.1, max_depth=3, random_state=42).fit(X_tr, y_tr)
sk_gbm = GradientBoostingRegressor(n_estimators=50, learning_rate=0.1, max_depth=3, random_state=42).fit(X_tr, y_tr)

print("=== Lab 1: MiniGradientBoostingRegressor From Scratch vs Scikit-Learn ===")
print(f"MiniGBM Test RMSE      : {np.sqrt(mean_squared_error(y_te, mini_gbm.predict(X_te))):.4f}")
print(f"Scikit-Learn Test RMSE : {np.sqrt(mean_squared_error(y_te, sk_gbm.predict(X_te))):.4f}")
print(f"Predictions Close      : {np.allclose(mini_gbm.predict(X_te), sk_gbm.predict(X_te), atol=1e-2)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ភាពធន់នឹង Label Noise (AdaBoost vs HistGBM) ---
print("=== Lab 2: Label Noise Robustness (AdaBoost vs HistGradientBoosting) ===")
for noise_rate in [0.01, 0.10, 0.25]:
    Xn, yn = make_classification(
        n_samples=2_000, n_features=15, n_informative=8, flip_y=noise_rate, random_state=42
    )
    Xn_tr, Xn_te, yn_tr, yn_te = train_test_split(Xn, yn, test_size=0.30, stratify=yn, random_state=42)

    ada = AdaBoostClassifier(
        estimator=DecisionTreeClassifier(max_depth=1), n_estimators=150, learning_rate=1.0, random_state=42
    ).fit(Xn_tr, yn_tr)
    hgb = HistGradientBoostingClassifier(
        max_iter=150, learning_rate=0.05, l2_regularization=1.0, early_stopping=True, random_state=42
    ).fit(Xn_tr, yn_tr)

    ada_auc = roc_auc_score(yn_te, ada.predict_proba(Xn_te)[:, 1])
    hgb_auc = roc_auc_score(yn_te, hgb.predict_proba(Xn_te)[:, 1])
    print(f"  Label Noise={noise_rate*100:4.1f}% | AdaBoost AUC: {ada_auc:.4f} | HistGBM AUC: {hgb_auc:.4f}")
```