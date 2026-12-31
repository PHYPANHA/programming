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

### មេរៀនទី ៨.១៖ គ្រឹះនៃ Ensemble Learning៖ Bagging, Random Forest, Extra Trees និងការវាយតម្លៃ Out-of-Bag (OOB)
*(Foundations of Ensemble Learning: Wisdom of the Crowd, Bagging, Random Forest, Extra Trees, and OOB Evaluation)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Ensemble Learning** តាមរយៈ **ទ្រឹស្ដីបទគណៈវិនិច្ឆ័យ Condorcet (Condorcet's Jury Theorem)** និងរូបមន្តវ៉ារ្យង់នៃមធ្យមភាគអថេរមានកូរ៉េឡាស្យុង ($\text{Var}(\bar{f}) = \rho\sigma^2 + \frac{1-\rho}{M}\sigma^2$) ដើម្បីពន្យល់ពីមូលហេតុដែលការកាត់បន្ថយកូរ៉េឡាស្យុង ($\rho$) រវាងម៉ូដែលមានសារៈសំខាន់បំផុត។
2. **ពន្យល់ពីយន្តការ Bootstrap Aggregating (Bagging)** និងស្រាយបញ្ជាក់រូបមន្ត **Out-of-Bag (OOB) Sampling** ($\approx 36.8\%$ នៃទិន្នន័យមិនត្រូវបានជ្រើសរើសក្នុង Bootstrap នីមួយៗ) ដើម្បីវាយតម្លៃម៉ូដែលដោយមិនបាច់បំបែក Validation Set បន្ថែម។
3. **បែងចែក និងប្រៀបធៀបស្ថាបត្យកម្មនៃ Bagging, Random Forest និង Extra Trees** (Random Feature Subsampling `max_features` និង Random Split Thresholds) ព្រមទាំងឥទ្ធិពលរបស់វាលើ Bias–Variance Tradeoff។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`BaggingClassifier`, `RandomForestClassifier`, `ExtraTreesClassifier`)** ដើម្បីហ្វឹកហាត់ម៉ូដែល ប្រើប្រាស់ `oob_score=True`, `n_jobs=-1`, `class_weight="balanced_subsample"` និងផ្ទៀងផ្ទាត់ការកាត់បន្ថយ Variance ធៀបនឹង Decision Tree តែមួយដើម។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៧.៤ យើងបានឃើញថា **Decision Tree** តែមួយដើមងាយស្រួលបកស្រាយ និងមិនត្រូវការ Feature Scaling ប៉ុន្តែវាមានចំណុចខ្សោយធ្ងន់ធ្ងរគឺ **High Variance (Instability)** — ការផ្លាស់ប្តូរទិន្នន័យហ្វឹកហាត់បន្តិចបន្តួចអាចធ្វើឱ្យរចនាសម្ព័ន្ធដើមឈើប្រែប្រួលទាំងស្រុង។ **Ensemble Learning** ដោះស្រាយបញ្ហានេះដោយផ្គុំម៉ូដែលមូលដ្ឋាន (**Base Learners / Weak Learners**) ជាច្រើនចូលគ្នា ដើម្បីបង្កើតជាម៉ូដែលខ្លាំងតែមួយ (**Strong Learner**) ដែលមានសមត្ថភាព Generalization ល្អជាងម៉ូដែលនីមួយៗដាច់ដោយឡែក។

---

### ២.១ ប្រាជ្ញានៃហ្វូង (Wisdom of the Crowd) និងគណិតវិទ្យានៃការកាត់បន្ថយ Variance

#### ១. ទ្រឹស្ដីបទគណៈវិនិច្ឆ័យ Condorcet (Condorcet's Jury Theorem)
ឧបមាថាយើងមានម៉ូដែលចំណាត់ថ្នាក់ Binary ឯករាជ្យចំនួន $M$ (លេខសេស) ដែលម៉ូដែលនីមួយៗមានភាពត្រឹមត្រូវ $p > 0.5$ (គ្រាន់តែឆ្លាតជាងការទស្សន៍ទាយចៃដន្យបន្តិច ឧ. $p = 0.60$)។ នៅពេលប្រើការបោះឆ្នោតភាគច្រើន (**Majority Voting**) ប្រូបាប៊ីលីតេដែលក្រុមទាំងមូលទស្សន៍ទាយត្រឹមត្រូវគឺ៖

$$P_{\text{ensemble}} = \sum_{k = \lceil M/2 \rceil}^{M} \binom{M}{k} p^k (1 - p)^{M - k}$$

* ជាមួយ $p = 0.60$ និង $M = 1$ ម៉ូដែល៖ $P = 60.0\%$
* ជាមួយ $p = 0.60$ និង $M = 11$ ម៉ូដែលឯករាជ្យ៖ $P \approx 75.3\%$
* ជាមួយ $p = 0.60$ និង $M = 101$ ម៉ូដែលឯករាជ្យ៖ $P \approx 97.9\%$
* នៅពេល $M \to \infty$ ប្រូបាប៊ីលីតេត្រឹមត្រូវខិតទៅរក **$100\%$**!

> **លក្ខខណ្ឌដាច់ខាតនៃភាពជោគជ័យរបស់ Ensemble (Diversity)៖**
> ប្រសិនបើម៉ូដែលទាំង $M$ **ដូចគ្នាបេះបិទ** (បង្កើតកំហុសដដែលៗនៅចំណុចដូចគ្នា) ការបោះឆ្នោតរួមគ្នានឹង **មិនជួយអ្វីទាំងអស់**! ម៉ូដែលក្នុង Ensemble ត្រូវតែមាន **ភាពចម្រុះ (Diversity / Low Correlation)**។

#### ២. គណិតវិទ្យានៃវ៉ារ្យង់សម្រាប់ម៉ូដែលមានកូរ៉េឡាស្យុង (Variance of Correlated Ensembles)
ឧបមាថាម៉ូដែលនីមួយៗ $\hat{f}_1, \dots, \hat{f}_M$ មានវ៉ារ្យង់ស្មើគ្នា $\sigma^2$ និងមានមេគុណកូរ៉េឡាស្យុងរវាងគូម៉ូដែលនីមួយៗស្មើ $\rho \in [0, 1]$។ វ៉ារ្យង់នៃម៉ូដែលមធ្យមភាគ $\bar{f} = \frac{1}{M}\sum_{m=1}^{M} \hat{f}_m$ គឺ៖

$$\text{Var}(\bar{f}) = \rho \sigma^2 + \frac{1 - \rho}{M} \sigma^2$$

* **សង្កេតតួទី ២ ($\frac{1 - \rho}{M}\sigma^2$)៖** នៅពេលបង្កើនចំនួនដើមឈើ $M \to \infty$ តួនេះរួមតូចទៅរក **$0$**!
* **សង្កេតតួទី ១ ($\rho \sigma^2$)៖** តួនេះ **មិនថយចុះតាម $M$ ឡើយ!** វាគឺជាកម្រិតបាតអប្បបរមានៃ Variance ដែលអាស្រ័យទាំងស្រុងលើកូរ៉េឡាស្យុង $\rho$ រវាងដើមឈើ។
* **សេចក្តីសន្និដ្ឋានដ៏សំខាន់បំផុត៖** ដើម្បីកាត់បន្ថយ Variance ឱ្យទាបជាង Bagging ធម្មតា យើងត្រូវ **កាត់បន្ថយកូរ៉េឡាស្យុង $\rho$ រវាងដើមឈើ** — នេះគឺជាគំនិតដើមកំណើតនៃ **Random Forest**!

---

### ២.២ ក្បួនដោះស្រាយ Bagging (Bootstrap Aggregating) និង Out-of-Bag (OOB)

**Bagging** (បង្កើតដោយ Leo Breiman ឆ្នាំ ១៩៩៦) កាត់បន្ថយ **Variance** នៃម៉ូដែលដែលមាន High Variance (ដូចជា Unpruned Decision Trees) តាមរយៈ $2$ ជំហាន៖

1. **Bootstrap Sampling (ទាញសំណាកដោយដាក់ត្រឡប់វិញ — Sampling with Replacement)៖**
   ពីសំណុំទិន្នន័យហ្វឹកហាត់ដើមទំហំ $N$ យើងទាញសំណាកចៃដន្យដោយដាក់ត្រឡប់វិញបង្កើតជាសំណុំរង $\mathcal{D}_1, \mathcal{D}_2, \dots, \mathcal{D}_M$ ដែលសំណុំរងនីមួយៗមានទំហំ $N$ ដូចដើម។
2. **Parallel Training & Aggregating៖**
   ហ្វឹកហាត់ដើមឈើ $M$ ដើម **ស្របគ្នាដោយឯករាជ្យ (`n_jobs=-1`)** លើសំណុំ $\mathcal{D}_m$ នីមួយៗ រួចផ្គុំលទ្ធផលចូលគ្នា៖
   * *Regression:* យកមធ្យមភាគ $\hat{y} = \frac{1}{M}\sum_{m=1}^{M} \hat{f}_m(\mathbf{x})$។
   * *Classification:* ប្រើ **Soft Voting** (មធ្យមភាគប្រូបាប៊ីលីតេតាមស្លឹកនៃគ្រប់ដើមឈើ រួចយក $\arg\max$ — ជាស្តង់ដារក្នុង Scikit-Learn `RandomForestClassifier` ព្រោះវាផ្តល់ព័ត៌មានលម្អិតជាង Hard Voting)។

#### ការស្រាយបញ្ជាក់គណិតវិទ្យានៃ Out-of-Bag (OOB) Sampling ($\approx 36.8\%$)
នៅក្នុងការទាញសំណាក Bootstrap ទំហំ $N$ ដោយដាក់ត្រឡប់វិញ ប្រូបាប៊ីលីតេដែលគំរូជាក់លាក់មួយ $\mathbf{x}_i$ **មិនត្រូវបានជ្រើសរើសសោះ** ក្នុងការទាញ $1$ ដងគឺ $1 - \frac{1}{N}$។ ដូច្នេះ ក្រោយទាញឯករាជ្យចំនួន $N$ ដង ប្រូបាប៊ីលីតេដែល $\mathbf{x}_i$ មិនស្ថិតក្នុង $\mathcal{D}_m$ សោះគឺ៖

$$P(\mathbf{x}_i \notin \mathcal{D}_m) = \left(1 - \frac{1}{N}\right)^N \xrightarrow{N \to \infty} e^{-1} \approx \mathbf{0.3679} \quad (\approx 36.8\%)$$

* នេះមានន័យថា ដើមឈើនីមួយៗត្រូវបានហ្វឹកហាត់លើប្រហែល **$63.2\%$** នៃទិន្នន័យប្លែកគ្នា ហើយនៅសល់ **$36.8\%$** ហៅថា **Out-of-Bag (OOB) Samples** ដែលដើមឈើនោះមិនធ្លាប់ឃើញសោះ!
* **OOB Evaluation (`oob_score=True`)៖** សម្រាប់គំរូ $\mathbf{x}_i$ នីមួយៗ យើងយកតែដើមឈើណាដែល **មិនធ្លាប់ហ្វឹកហាត់លើ $\mathbf{x}_i$** ($\approx 36.8\%$ នៃដើមឈើទាំងអស់) មកទស្សន៍ទាយ $\hat{y}_i^{\text{OOB}}$ រួចគណនាពិន្ទុលើទិន្នន័យទាំង $N$។ **OOB Score គឺជាការវាយតម្លៃ Generalization ស្ទើរស្មើនឹង Cross-Validation ដោយឥតគិតថ្លៃពេលវេលាបន្ថែម!**

---

### ២.៣ Random Forest និង Extra Trees (Extremely Randomized Trees)

#### ១. Random Forest (ការកាត់បន្ថយកូរ៉េឡាស្យុង $\rho$ ដោយ Random Feature Subsampling)
**បញ្ហានៃ Bagging ធម្មតា៖** ប្រសិនបើមាន Feature ខ្លាំងដាច់គេចំនួន $1$–$2$ (ឧ. `credit_score`) នោះគ្រប់ដើមឈើទាំង $M$ ក្នុង Bagging នឹងជ្រើសរើស `credit_score` នៅត្រង់ Root Node ដូចគ្នាទាំងអស់ ធ្វើឱ្យដើមឈើមានរូបរាងស្រដៀងគ្នាខ្លាំង ($\rho$ ខ្ពស់ $\implies$ មិនអាចកាត់បន្ថយ Variance បានច្រើនទៀតទេ)។

**ដំណោះស្រាយរបស់ Random Forest (Breiman, 2001)៖** បន្ថែមភាពចៃដន្យ **២ ស្រទាប់**៖
1. **Row Randomness (Bootstrap Sampling):** ដូច Bagging។
2. **Column / Feature Randomness (`max_features`)៖** នៅត្រង់ **រាល់ការបំបែកថ្នាំង (Split Node) នីមួយៗ** ដើមឈើត្រូវបានអនុញ្ញាតឱ្យសាកល្បងតែលើសំណុំរងចៃដន្យទំហំ $m < d$ នៃ Features ប៉ុណ្ណោះ៖
   * **Classification (លំនាំដើម)៖** `max_features="sqrt"` $\implies m = \lfloor \sqrt{d} \rfloor$។
   * **Regression៖** `max_features=1.0` (ឬ `d // 3` / `0.33` ដើម្បីកាត់ $\rho$ បន្ថែម)។
* វិធីនេះបង្ខំឱ្យដើមឈើប្រើ Features ផ្សេងៗគ្នា ធ្វើឱ្យកូរ៉េឡាស្យុង $\rho$ ថយចុះយ៉ាងខ្លាំង ហើយ **Variance នៃ Ensemble ធ្លាក់ចុះទាបបំផុត!**

```
                        Full Training Dataset (N rows, d features)
                           /                 |                 \
              [Bootstrap D_1]         [Bootstrap D_2]     ...  [Bootstrap D_M]
                     │                       │                         │
         Tree 1 (Random m feats    Tree 2 (Random m feats    Tree M (Random m feats
          at EVERY split node!)     at EVERY split node!)     at EVERY split node!)
                     │                       │                         │
                     └───────────────────────┴─────────────────────────┘
                                             │
                                             ▼
                      Aggregate: Soft Voting (Cls) / Average (Reg)
```

#### ២. Extra Trees (`ExtraTreesClassifier` / `ExtraTreesRegressor`)
**Extra Trees (Extremely Randomized Trees)** បង្កើនភាពចៃដន្យមួយកម្រិតទៀតលើ Random Forest៖
* **Random Forest៖** ជ្រើសរើសសំណុំរង Features ដោយចៃដន្យ ប៉ុន្តែនៅតែស្វែងរក **ចំណុចបំបែក Threshold $t^*$ ល្អបំផុត** លើ Feature នីមួយៗ។
* **Extra Trees៖** ជ្រើសរើសសំណុំរង Features ដោយចៃដន្យ **និងជ្រើសរើស Threshold $t$ ដោយចៃដន្យតែម្តង** (មិនស្កេនរក $t^*$ ល្អបំផុតទេ) ហើយតាមលំនាំដើមប្រើទិន្នន័យដើមទាំងមូល (`bootstrap=False`)។
* **លទ្ធផល៖** Extra Trees **ហ្វឹកហាត់លឿនជាង Random Forest ច្រើន**, កាត់បន្ថយ Variance បន្ថែមទៀត (ប៉ុន្តែអាចបង្កើន Bias បន្តិច)។

---

### ២.៤ តារាងប្រៀបធៀប និងការណែនាំ Hyperparameters ស្នូល

| លក្ខណៈវិនិច្ឆ័យ | Single Decision Tree | Bagging Trees | Random Forest | Extra Trees |
| :--- | :---: | :---: | :---: | :---: |
| **Bootstrap Sampling (Rows)** | ទេ | បាទ/ចាស | បាទ/ចាស | ទេ (លំនាំដើម `False`) |
| **Feature Subsampling (`max_features`)** | ទេ ($d$) | ទេ ($d$) | **បាទ/ចាស ($\sqrt{d}$)** | **បាទ/ចាស ($\sqrt{d}$)** |
| **Split Threshold Selection** | Optimal $t^*$ | Optimal $t^*$ | Optimal $t^*$ | **Random Threshold $t$** |
| **កូរ៉េឡាស្យុងរវាងដើមឈើ ($\rho$)** | N/A | ខ្ពស់ | ទាប | **ទាបបំផុត** |
| **Variance (Overfitting Risk)** | ខ្ពស់ខ្លាំង | មធ្យម | **ទាប** | **ទាបបំផុត** |
| **ល្បឿនហ្វឹកហាត់** | លឿនបំផុត | មធ្យម (Parallel) | លឿន (Parallel) | **លឿនជាង RF** |

* **ចំណុចសំខាន់អំពី `n_estimators` ($M$)៖** ខុសពី Boosting (ជំពូកក្រោយ) **ការបង្កើន `n_estimators` ក្នុង Random Forest មិនធ្វើឱ្យ Overfit ឡើយ!** នៅពេល $M$ កើនឡើង Test Error នឹងថយចុះរួចនៅទ្រឹង (Plateau) ត្រង់តម្លៃអប្បបរមា (ជាទូទៅ $100$–$500$ ដើមគឺគ្រប់គ្រាន់ ព្រោះលើសពីនេះគ្រាន់តែចំណាយពេល/RAM បន្ថែមដោយគ្មានផលចំណេញច្រើន)។
* **ដែនកំណត់នៅតែមានពី Decision Trees៖** Random Forest នៅតែ **មិនអាច Extrapolate** លើសដែន $[\min(y_{\text{train}}), \max(y_{\text{train}})]$ ក្នុង Regression បានទេ ហើយទំហំម៉ូដែលលើ Disk ធំជាង Linear Model ច្រើន។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការប្រៀបធៀប Single Tree ធៀបនឹង Bagging, Random Forest (OOB) និង Extra Trees

```python
import time
import numpy as np
from sklearn.datasets import make_classification
from sklearn.ensemble import BaggingClassifier, ExtraTreesClassifier, RandomForestClassifier
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import StratifiedKFold, cross_val_score, train_test_split
from sklearn.tree import DecisionTreeClassifier

# ១. បង្កើតទិន្នន័យ Non-Linear ស្មុគស្មាញ (N=2,500, 20 Features, 10 Informative)
X, y = make_classification(
    n_samples=2_500, n_features=20, n_informative=10, n_redundant=5,
    n_clusters_per_class=2, flip_y=0.05, random_state=42,
)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

models = {
    "1. Single Decision Tree": DecisionTreeClassifier(random_state=42),
    "2. Bagging (200 Trees)":  BaggingClassifier(
        estimator=DecisionTreeClassifier(random_state=42),
        n_estimators=200, oob_score=True, n_jobs=-1, random_state=42,
    ),
    "3. Random Forest (200)":  RandomForestClassifier(
        n_estimators=200, max_features="sqrt", oob_score=True, n_jobs=-1, random_state=42,
    ),
    "4. Extra Trees (200)":    ExtraTreesClassifier(
        n_estimators=200, max_features="sqrt", bootstrap=True, oob_score=True, n_jobs=-1, random_state=42,
    ),
}

print("=== Variance Reduction: Single Tree vs Bagging vs Random Forest vs Extra Trees ===")
print(f"{'Model':25} | {'Train AUC':>9} | {'OOB Acc':>8} | {'Test AUC':>8} | {'Fit ms':>7}")
print("-" * 70)

for name, clf in models.items():
    t0 = time.perf_counter()
    clf.fit(X_tr, y_tr)
    fit_ms = (time.perf_counter() - t0) * 1000

    tr_auc = roc_auc_score(y_tr, clf.predict_proba(X_tr)[:, 1])
    te_auc = roc_auc_score(y_te, clf.predict_proba(X_te)[:, 1])
    oob_str = f"{clf.oob_score_:.4f}" if hasattr(clf, "oob_score_") else "   N/A"
    print(f"{name:25} | {tr_auc:9.4f} | {oob_str:>8} | {te_auc:8.4f} | {fit_ms:7.1f}")

# ផ្ទៀងផ្ទាត់ថា OOB Score របស់ Random Forest ខិតជិត 5-Fold CV Accuracy ដោយមិនបាច់ហ្វឹកហាត់ 5 ដង!
rf = models["3. Random Forest (200)"]
cv_acc = cross_val_score(
    RandomForestClassifier(n_estimators=200, n_jobs=-1, random_state=42),
    X_tr, y_tr, cv=StratifiedKFold(n_splits=5, shuffle=True, random_state=42), scoring="accuracy",
).mean()
print(f"\nRandom Forest Verification -> OOB Accuracy: {rf.oob_score_:.4f} vs 5-Fold CV Accuracy: {cv_acc:.4f}")
```

---

### ៣.២ ពិសោធន៍ឥទ្ធិពលនៃ `n_estimators` (គ្មាន Overfitting ពេល $M$ កើន) និង `max_features`

```python
import numpy as np
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import roc_auc_score

# ១. បង្ហាញថាការបង្កើន n_estimators ក្នុង Random Forest មិនធ្វើឱ្យ Overfit ទេ (Test AUC ឡើងរួចទ្រឹង)
print("=== ១. Effect of n_estimators (M) on Random Forest OOB & Test AUC ===")
for n_trees in [5, 20, 50, 100, 300, 500]:
    rf = RandomForestClassifier(
        n_estimators=n_trees, max_features="sqrt", oob_score=True, n_jobs=-1, random_state=42
    ).fit(X_tr, y_tr)
    te_auc = roc_auc_score(y_te, rf.predict_proba(X_te)[:, 1])
    print(f"  n_estimators={n_trees:3d} | OOB Acc: {rf.oob_score_:.4f} | Test ROC-AUC: {te_auc:.4f}")

# ២. ឥទ្ធិពលនៃ max_features (ការកាត់បន្ថយកូរ៉េឡាស្យុង rho រវាងដើមឈើ)
print("\n=== ២. Effect of max_features (Feature Subsampling) on Test ROC-AUC ===")
for mf in [2, "sqrt", 0.5, 1.0]:  # 1.0 ស្មើនឹង Bagging ធម្មតា (គ្មាន Feature Subsampling)
    rf = RandomForestClassifier(
        n_estimators=200, max_features=mf, oob_score=True, n_jobs=-1, random_state=42
    ).fit(X_tr, y_tr)
    te_auc = roc_auc_score(y_te, rf.predict_proba(X_te)[:, 1])
    print(f"  max_features={str(mf):6} | OOB Acc: {rf.oob_score_:.4f} | Test ROC-AUC: {te_auc:.4f}")
```

---

### ៣.៣ ការដោះស្រាយ Imbalanced Data (`balanced_subsample`) និង Permutation Importance លើ Random Forest

```python
import numpy as np
from sklearn.datasets import load_breast_cancer
from sklearn.ensemble import RandomForestClassifier
from sklearn.inspection import permutation_importance
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.model_selection import train_test_split

# បន្ថែមជួរឈរ Random Noise ID ទៅក្នុង Breast Cancer Dataset ដើម្បីប្រៀបធៀប MDI vs Permutation Importance
rng = np.random.default_rng(42)
bc = load_breast_cancer()
X_aug = np.hstack([bc.data, rng.uniform(0, 100_000, size=(len(bc.data), 1))])
feat_names = list(bc.feature_names) + ["random_noise_id"]

X_b_tr, X_b_te, y_b_tr, y_b_te = train_test_split(
    X_aug, bc.target, test_size=0.30, stratify=bc.target, random_state=42
)

# class_weight="balanced_subsample" គណនាទម្ងន់ថ្នាក់ឡើងវិញសម្រាប់រាល់ Bootstrap Sample នីមួយៗ!
rf_bc = RandomForestClassifier(
    n_estimators=200, max_depth=8, min_samples_leaf=2,
    class_weight="balanced_subsample", oob_score=True, n_jobs=-1, random_state=42,
).fit(X_b_tr, y_b_tr)

perm = permutation_importance(rf_bc, X_b_te, y_b_te, n_repeats=15, scoring="roc_auc", random_state=42)

print("=== Random Forest: MDI vs Permutation Importance (Test ROC-AUC) ===")
probs_te = rf_bc.predict_proba(X_b_te)[:, 1]
print(f"Test ROC-AUC: {roc_auc_score(y_b_te, probs_te):.4f} | Test PR-AUC: {average_precision_score(y_b_te, probs_te):.4f}\n")

top_perm_idx = np.argsort(perm.importances_mean)[::-1][:5]
print("Top-5 Features by Test Permutation Importance:")
for i in top_perm_idx:
    print(f"  {feat_names[i]:24} | Perm Imp: {perm.importances_mean[i]:+.4f} | MDI: {rf_bc.feature_importances_[i]:.4f}")

noise_i = len(feat_names) - 1
print(f"  {feat_names[noise_i]:24} | Perm Imp: {perm.importances_mean[noise_i]:+.4f} | MDI: {rf_bc.feature_importances_[noise_i]:.4f} (Noise!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Ensemble Learning (Bagging / Random Forest)** ផ្គុំម៉ូដែល High-Variance ច្រើនចូលគ្នាដើម្បីកាត់បន្ថយ Variance តាមរូបមន្ត $\text{Var}(\bar{f}) = \rho\sigma^2 + \frac{1-\rho}{M}\sigma^2$។
* **Bootstrap Sampling** ទុកប្រហែល **$36.8\%$ ($e^{-1}$)** នៃទិន្នន័យក្រៅការហ្វឹកហាត់សម្រាប់ដើមឈើនីមួយៗ ដែលអនុញ្ញាតឱ្យគណនា **Out-of-Bag (`oob_score=True`)** ស្មើនឹង Cross-Validation ដោយឥតគិតថ្លៃ។
* **Random Forest** កាត់បន្ថយកូរ៉េឡាស្យុង $\rho$ រវាងដើមឈើដោយធ្វើ **Random Feature Subsampling (`max_features="sqrt"`)** នៅរាល់ Split Node ហើយការបង្កើន `n_estimators` **មិនធ្វើឱ្យ Overfit ឡើយ**។
* **Extra Trees** បន្ថែម **Random Split Thresholds** ធ្វើឱ្យហ្វឹកហាត់លឿនជាង និងមាន Variance ទាបជាង Random Forest ប៉ុន្តែអាចមាន Bias ខ្ពស់ជាងបន្តិច។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ដោយផ្អែកលើរូបមន្តវ៉ារ្យង់នៃ Ensemble $\text{Var}(\bar{f}) = \rho\sigma^2 + \frac{1-\rho}{M}\sigma^2$៖
   * ក) តើអ្វីកើតឡើងចំពោះ $\text{Var}(\bar{f})$ នៅពេល $M \to \infty$ បើ $\rho = 0.5$ ធៀបនឹង $\rho = 0.1$?
   * ខ) ហេតុអ្វីបានជា **Random Forest** តែងតែឈ្នះ **Bagging ធម្មតា** លើទិន្នន័យដែលមាន Feature ខ្លាំងដាច់គេចំនួន $1$–$2$?
2. ចូរស្រាយបញ្ជាក់ដោយដៃថា នៅពេលទំហំទិន្នន័យ $N$ ធំ ភាគរយនៃទិន្នន័យ **Out-of-Bag (OOB)** ក្នុង Bootstrap Sample នីមួយៗខិតទៅជិត $36.8\%$ (ប្រើលីមីតដ៏ល្បី $\lim_{N \to \infty}(1 - \frac{1}{N})^N = e^{-1}$)។
3. ពន្យល់ពីភាពខុសគ្នាស្នូលរវាង **Random Forest** និង **Extra Trees**។ តើមួយណាហ្វឹកហាត់លឿនជាង ហើយហេតុអ្វី?
4. ហេតុអ្វីបានជាការបង្កើនចំនួនដើមឈើ **`n_estimators`** ពី `100` ទៅ `1000` ក្នុង **Random Forest** **មិនបង្កឱ្យមាន Overfitting**? តើ Hyperparameters ណាខ្លះក្នុង Random Forest ដែលពិតជាអាចបង្ក Overfitting បើលៃតម្រូវមិនល្អ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`ValueError: Out of bag estimation only available if bootstrap=True`)៖** និស្សិតម្នាក់ចង់ប្រើ OOB Evaluation លើ `ExtraTreesClassifier` ប៉ុន្តែកម្មវិធីលោត Error ភ្លាមៗ៖

```python
from sklearn.ensemble import ExtraTreesClassifier

et = ExtraTreesClassifier(n_estimators=200, oob_score=True, random_state=42)
et.fit(X_train, y_train)
# ValueError: Out of bag estimation only available if bootstrap=True
```

* **សំណួរ៖** ហេតុអ្វីបានជា `RandomForestClassifier(oob_score=True)` ដំណើរការធម្មតា ប៉ុន្តែ `ExtraTreesClassifier(oob_score=True)` លោត `ValueError`? ចូរកែសម្រួលបន្ទាត់កូដនេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (ការប្រើ Random Forest ជាមួយ CPU តែ 1 Core ធ្វើឱ្យយឺតខ្លាំង និង `max_features=1.0`)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `RandomForestClassifier(n_estimators=500, max_features=1.0)` លើទិន្នន័យ $100,000$ ជួរដេក ដោយចំណាយពេលជិត $2$ នាទី ហើយពិន្ទុ Validation មិនល្អជាង Bagging ធម្មតាទេ។
* **សំណួរ៖** តើមានកំហុសកំណត់រចនាសម្ព័ន្ធចំនួន $2$ អ្វីខ្លះក្នុងបន្ទាត់កូដនេះ ហើយត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Monte Carlo Verification នៃ Bootstrap OOB Ratio $\approx 36.8\%$ និង Condorcet's Jury Theorem)៖**
   * **ផ្នែក ក៖** បង្កើត Array សន្ទស្សន៍ $N = 10,000$ រួចធ្វើ Bootstrap Sampling (Sampling with Replacement) ចំនួន $200$ ដង ហើយគណនាភាគរយមធ្យមនៃធាតុដែល **មិនត្រូវបានជ្រើសរើស** ដើម្បីផ្ទៀងផ្ទាត់ថាវាខិតជិត $e^{-1} \approx 36.79\%$។
   * **ផ្នែក ខ៖** ក្លែងធ្វើការបោះឆ្នោតភាគច្រើននៃម៉ូដែល Binary ឯករាជ្យចំនួន $M \in \{1, 5, 21, 101\}$ ដែលម៉ូដែលនីមួយៗមានភាពត្រឹមត្រូវ $p = 0.60$ លើ $10,000$ សំណួរ ដើម្បីផ្ទៀងផ្ទាត់កំណើនភាពត្រឹមត្រូវនៃ Ensemble តាមទ្រឹស្ដីបទ Condorcet!
2. **លំហាត់ទី ២ (សរសេរ Mini Random Forest Classifier ពីសូន្យដោយប្រើ `DecisionTreeClassifier` របស់ Scikit-Learn)៖**
   * សរសេរថ្នាក់ `MiniRandomForest(n_estimators=50, max_features="sqrt", random_state=42)` ដែល៖
     1. ក្នុង `.fit(X, y)`: ធ្វើ Bootstrap Sampling ដោយដៃ (`rng.integers(0, N, size=N)`) រួចហ្វឹកហាត់ `DecisionTreeClassifier(max_features=self.max_features)` ចំនួន `n_estimators` ដើម ព្រមទាំងកត់ត្រា OOB Predictions សម្រាប់ដើមឈើនីមួយៗដើម្បីគណនា `self.oob_score_`។
     2. ក្នុង `.predict_proba(X)`: គណនាមធ្យមភាគប្រូបាប៊ីលីតេ (Soft Voting) នៃដើមឈើទាំង $50$។
   * ផ្ទៀងផ្ទាត់លើ `load_breast_cancer()` ធៀបនឹង `RandomForestClassifier(n_estimators=50, oob_score=True)` របស់ Scikit-Learn!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការវិភាគរូបមន្ត $\text{Var}(\bar{f}) = \rho\sigma^2 + \frac{1-\rho}{M}\sigma^2$៖
   * **ក)** នៅពេល $M \to \infty$ តួទី ២ ទៅរក $0$ ដូច្នេះ $\text{Var}(\bar{f}) \to \rho\sigma^2$។ បើ $\rho = 0.5$ វ៉ារ្យង់ឈប់នៅ $50\%$ នៃដើមឈើ $1$ ដើម ប៉ុន្តែបើកាត់ $\rho$ មកត្រឹម $0.1$ វ៉ារ្យង់ធ្លាក់មកសល់តែ $10\%$!
   * **ខ)** ក្នុង Bagging ធម្មតា គ្រប់ដើមឈើទាំងអស់ឃើញ Features ទាំង $d$ ដូច្នេះដើមឈើស្ទើរតែទាំងអស់ជ្រើស Feature ខ្លាំងដដែលនៅលើកំពូល (ធ្វើឱ្យ $\rho$ ខ្ពស់)។ **Random Forest** បង្ខំឱ្យសាកល្បងតែសំណុំរងចៃដន្យ $\sqrt{d}$ នៅរាល់ Split ធ្វើឱ្យដើមឈើនីមួយៗប្លែកគ្នា ($\rho$ ទាប $\implies$ Variance ទាបជាងឆ្ងាយ)។
2. ការស្រាយបញ្ជាក់៖ ប្រូបាប៊ីលីតេដែលគំរូ $\mathbf{x}_i$ មិនត្រូវបានជ្រើសរើសក្នុង $1$ ដងគឺ $1 - \frac{1}{N}$។ ដោយការទាញទាំង $N$ ដងឯករាជ្យពីគ្នា៖
   $$P(\mathbf{x}_i \text{ is OOB}) = \left(1 - \frac{1}{N}\right)^N \xrightarrow{N \to \infty} e^{-1} \approx 0.367879 \quad (36.8\%)$$
3. **Random Forest** រក Threshold $t^*$ ល្អបំផុតលើសំណុំរង Features ចៃដន្យ និងប្រើ `bootstrap=True`។ ចំណែក **Extra Trees** ជ្រើសរើស **Threshold $t$ ដោយចៃដន្យតែម្តង** (មិនចាំបាច់តម្រៀប និងស្កេនគ្រប់ចំណុចបំបែកដើម្បីគណនា Gini/MSE ឡើយ) ដូច្នេះ **Extra Trees ហ្វឹកហាត់លឿនជាង Random Forest ច្រើន**។
4. ក្នុង Random Forest ដើមឈើនីមួយៗត្រូវបានហ្វឹកហាត់ **ឯករាជ្យពីគ្នា** (មិនបានដេញតាមកំហុសដើមឈើមុនដូច Boosting ទេ)។ ការបង្កើន `n_estimators` គ្រាន់តែកាត់បន្ថយតួ $\frac{1-\rho}{M}\sigma^2$ ឱ្យកាន់តែជិត $0$ ដោយមិនបង្កើនភាពស្មុគស្មាញនៃព្រំដែនលើសកម្រិតឡើយ។ Hyperparameters ដែលពិតជាគ្រប់គ្រង Overfitting/Underfitting គឺ `max_depth`, `min_samples_leaf` និង `max_features`។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`ExtraTreesClassifier` + `oob_score`)៖** តាមលំនាំដើម `ExtraTreesClassifier` កំណត់ `bootstrap=False` (ប្រើទិន្នន័យ $100\%$ សម្រាប់គ្រប់ដើមឈើ ដូច្នេះគ្មាន Out-of-Bag Samples ឡើយ!) ចំណែក `RandomForestClassifier` កំណត់ `bootstrap=True` ជាលំនាំដើម។
   * **កូដកែសម្រួល៖** `et = ExtraTreesClassifier(n_estimators=200, bootstrap=True, oob_score=True, random_state=42)`។
2. **ករណីទី ២ (Single-Core & No Feature Subsampling)៖**
   * *កំហុសទី ១៖* ភ្លេចដាក់ **`n_jobs=-1`** (តាមលំនាំដើម `n_jobs=None` ប្រើ CPU តែ $1$ Core ខណៈដើមឈើទាំង $500$ អាចហ្វឹកហាត់ស្របគ្នាលើគ្រប់ Cores បាន!)។
   * *កំហុសទី ២៖* ដាក់ `max_features=1.0` បិទ Feature Subsampling ដែលធ្វើឱ្យ Random Forest ក្លាយទៅជា Bagging ធម្មតា ($\rho$ ខ្ពស់) $\to$ ប្តូរទៅ **`max_features="sqrt"`**។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import load_breast_cancer
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Bootstrap OOB Ratio & Condorcet's Jury Theorem ---
N = 10_000
oob_ratios = []
for _ in range(200):
    boot_idx = rng.integers(0, N, size=N)
    n_unique_in_bag = len(np.unique(boot_idx))
    oob_ratios.append((N - n_unique_in_bag) / N)

print("=== Lab 1A: Bootstrap Out-of-Bag (OOB) Ratio Verification ===")
print(f"Empirical Mean OOB Ratio: {np.mean(oob_ratios)*100:.2f}% (Theoretical e^-1 = {np.exp(-1)*100:.2f}%)\n")

print("=== Lab 1B: Condorcet's Jury Theorem Simulation (Individual Model p = 0.60) ===")
for M in [1, 5, 21, 101]:
    # 10,000 សំណួរ x M ម៉ូដែលឯករាជ្យ (1 = ទស្សន៍ទាយត្រូវ, 0 = ខុស)
    votes = (rng.random((10_000, M)) < 0.60).astype(int)
    ensemble_correct = (votes.sum(axis=1) > (M / 2)).mean()
    print(f"  M={M:3d} Independent Models -> Ensemble Accuracy: {ensemble_correct*100:6.2f}%")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Mini Random Forest Classifier ពីសូន្យជាមួយ OOB Score ---
class MiniRandomForest:
    def __init__(self, n_estimators: int = 50, max_features: str = "sqrt", random_state: int = 42) -> None:
        self.n_estimators = n_estimators
        self.max_features = max_features
        self.random_state = random_state
        self.trees_: list[DecisionTreeClassifier] = []
        self.oob_score_: float = 0.0

    def fit(self, X: np.ndarray, y: np.ndarray) -> "MiniRandomForest":
        local_rng = np.random.default_rng(self.random_state)
        n_samples = len(X)
        n_classes = len(np.unique(y))

        self.trees_ = []
        oob_prob_sum = np.zeros((n_samples, n_classes), dtype=np.float64)
        oob_counts = np.zeros(n_samples, dtype=np.int32)

        for i in range(self.n_estimators):
            boot_idx = local_rng.integers(0, n_samples, size=n_samples)
            in_bag_mask = np.zeros(n_samples, dtype=bool)
            in_bag_mask[boot_idx] = True
            oob_idx = np.where(~in_bag_mask)[0]

            tree = DecisionTreeClassifier(max_features=self.max_features, random_state=self.random_state + i)
            tree.fit(X[boot_idx], y[boot_idx])
            self.trees_.append(tree)

            if len(oob_idx) > 0:
                oob_prob_sum[oob_idx] += tree.predict_proba(X[oob_idx])
                oob_counts[oob_idx] += 1

        valid = oob_counts > 0
        oob_preds = np.argmax(oob_prob_sum[valid] / oob_counts[valid, np.newaxis], axis=1)
        self.oob_score_ = float(accuracy_score(y[valid], oob_preds))
        return self

    def predict_proba(self, X: np.ndarray) -> np.ndarray:
        avg_probs = np.mean([t.predict_proba(X) for t in self.trees_], axis=0)
        return avg_probs

    def predict(self, X: np.ndarray) -> np.ndarray:
        return np.argmax(self.predict_proba(X), axis=1)

bc = load_breast_cancer()
X_tr, X_te, y_tr, y_te = train_test_split(bc.data, bc.target, test_size=0.25, stratify=bc.target, random_state=42)

mini_rf = MiniRandomForest(n_estimators=50, max_features="sqrt", random_state=42).fit(X_tr, y_tr)
sk_rf = RandomForestClassifier(n_estimators=50, max_features="sqrt", oob_score=True, random_state=42).fit(X_tr, y_tr)

print("\n=== Lab 2: MiniRandomForest From Scratch vs Scikit-Learn ===")
print(f"MiniRandomForest -> OOB Acc: {mini_rf.oob_score_:.4f} | Test Acc: {accuracy_score(y_te, mini_rf.predict(X_te)):.4f}")
print(f"Scikit-Learn RF  -> OOB Acc: {sk_rf.oob_score_:.4f} | Test Acc: {accuracy_score(y_te, sk_rf.predict(X_te)):.4f}")
```