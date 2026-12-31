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
## ជំពូកទី ៧៖ ការរៀនមានអ្នកណែនាំ៖ ម៉ូដែលតម្រែតម្រង់ និងចំណាត់ថ្នាក់ (៣៥ ម៉ោង)

### មេរៀនទី ៧.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៧៖ ការប្រៀបធៀបម៉ូដែល Supervised Learning ក្លាស៊ីកទាំងអស់
*(Chapter 7 Capstone Lab: Systematic Model Benchmarking, Stratified/Nested Cross-Validation, Hyperparameter Tuning, and Probability Calibration)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មជ្រើសរើសម៉ូដែល ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **SciPy**, **NumPy**, **Pandas**, `joblib`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៧ នេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **រចនាក្របខ័ណ្ឌប្រៀបធៀបម៉ូដែលជាប្រព័ន្ធ (Systematic Model Benchmarking)** ដោយចាប់ផ្តើមពី **Dummy Baseline** រួចប្រៀបធៀប **Logistic Regression**, **Linear/RBF SVM**, **kNN** និង **Decision Tree** លើ Cross-Validation Folds ដូចគ្នាបេះបិទ និងវាស់ទាំងគុណភាព (ROC-AUC, PR-AUC, F1) និងល្បឿន (Fit/Inference Latency)។
2. **ជ្រើសរើសយុទ្ធសាស្ត្រ Cross-Validation ត្រឹមត្រូវតាមរចនាសម្ព័ន្ធទិន្នន័យ** (`KFold`, `StratifiedKFold`, `GroupKFold`, `TimeSeriesSplit`) និងអនុវត្ត **Nested Cross-Validation** ដើម្បីលុបបំបាត់ភាពលម្អៀងនៃការជ្រើសរើស Hyperparameters (**Optimization / Selection Bias**)។
3. **ប្រៀបធៀប និងអនុវត្តវិធីស្វែងរក Hyperparameters** រវាង **`GridSearchCV`** និង **`RandomizedSearchCV`** (ដោយប្រើ Log-Uniform Distributions សម្រាប់ $C, \gamma, \alpha$) ព្រមទាំងប្រើ **Paired $t$-test** ដើម្បីបញ្ជាក់ថាម៉ូដែលឈ្នះពិតជាល្អជាងយ៉ាងមានន័យសំខាន់តាមស្ថិតិ។
4. **អនុវត្តការក្រិតប្រូបាប៊ីលីតេ (Probability Calibration)** ដោយប្រើ **`CalibratedClassifierCV`** (Platt Scaling / Isotonic Regression) និងវាស់ស្ទង់ដោយ **Brier Score** មុននឹងរក្សាទុក Production Pipeline Artifact ជាមួយ `joblib`។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មជ្រើសរើសម៉ូដែល (Model Selection Architecture) — ១.៥ ម៉ោង

តាម **ទ្រឹស្ដីបទ No Free Lunch (Wolpert & Macready)** គ្មានក្បួនដោះស្រាយ Machine Learning តែមួយណាដែលឈ្នះលើគ្រប់សំណុំទិន្នន័យទាំងអស់ឡើយ។ ដូច្នេះ វិស្វករ ML កម្រិតឧស្សាហកម្មមិនដែលទាយជ្រើសរើសម៉ូដែលតែ $1$ ដោយស្មានៗទេ ពោលគឺត្រូវកសាង **Automated Benchmarking & Model Selection Harness** ដែលយុត្តិធម៌ គ្មាន Data Leakage និងអាចផ្ទៀងផ្ទាត់បានតាមស្ថិតិ។

---

### ២.១ យុទ្ធសាស្ត្រ Baseline-First និងការជ្រើសរើស Cross-Validation

1. **Baseline-First Discipline (`DummyClassifier` / `DummyRegressor`)៖**
   មុននឹងហ្វឹកហាត់ម៉ូដែលស្មុគស្មាញ ត្រូវវាស់ពិន្ទុ **Dummy Baseline** ជាមុនសិន (ឧ. ទស្សន៍ទាយតែថ្នាក់ភាគច្រើន ឬតម្លៃមធ្យម)។ ប្រសិនបើម៉ូដែលស្មុគស្មាញមិនអាចឈ្នះ Dummy Baseline ឬឈ្នះ Logistic Regression សាមញ្ញបានទេ នោះបង្ហាញថា Features ឬ Pipeline មានបញ្ហា។

2. **មគ្គុទ្ទេសក៍ជ្រើសរើសយុទ្ធសាស្ត្រ Cross-Validation (CV)៖**

| លក្ខណៈទិន្នន័យ | វិធី CV ត្រឹមត្រូវក្នុង Scikit-Learn | មូលហេតុវិស្វកម្ម (ការការពារ Leakage) |
| :--- | :--- | :--- |
| **Regression ទូទៅ (i.i.d.)** | `KFold(n_splits=5, shuffle=True)` | ចែកទិន្នន័យស្មើៗគ្នាដោយចៃដន្យ |
| **Classification (ជាពិសេស Imbalanced)** | **`StratifiedKFold(n_splits=5, shuffle=True)`** | រក្សាសមាមាត្រថ្នាក់ $y$ (ឧ. $3\%$ Fraud) ឱ្យស្មើគ្នាគ្រប់ Fold ទាំង $5$ |
| **ទិន្នន័យមានក្រុមស្ទួន (អ្នកជំងឺ/អតិថិជនដដែលច្រើនជួរ)** | **`GroupKFold` / `StratifiedGroupKFold`** | **ការពារ Group Leakage** — ធានាថាអ្នកជំងឺ $1$ នាក់មិនស្ថិតទាំងក្នុង Train និង Val ព្រមគ្នា! |
| **ទិន្នន័យស៊េរីពេលវេលា (Time-Series)** | **`TimeSeriesSplit(n_splits=5)`** | **ការពារ Temporal Leakage** — ហ្វឹកហាត់តែលើអតីតកាល វាយតម្លៃលើអនាគត |

---

### ២.២ Nested Cross-Validation (ការការពារ Selection / Optimization Bias)

នៅពេលអ្នកប្រើ `GridSearchCV(pipe, param_grid, cv=5)` សាកល្បងបន្សំ Hyperparameters រាប់រយ ហើយរាយការណ៍ពិន្ទុ `grid.best_score_` ថាជាសមត្ថភាព Generalization នៃម៉ូដែល ពិន្ទុនោះច្រើនតែ **ខ្ពស់លម្អៀងខុសពីការពិត (Optimistic Selection Bias)** ព្រោះ Hyperparameters ត្រូវបានលៃតម្រូវឱ្យត្រូវនឹង Validation Folds ទាំង $5$ នោះ!

ដើម្បីវាយតម្លៃម៉ូដែលឱ្យសុក្រឹត $100\%$ ជាពិសេសលើទិន្នន័យខ្នាតតូច–មធ្យម ($N < 5,000$) យើងប្រើ **Nested Cross-Validation (២ ជាន់)**៖

```
  Outer Loop (K_outer = 5 Folds) ──► វាស់ Generalization Score គ្មានភាពលម្អៀង!
      └── សម្រាប់ Outer Train Fold នីមួយៗ:
            Inner Loop (K_inner = 3 Folds ក្នុង GridSearchCV / RandomizedSearchCV)
                ──► ស្វែងរក Hyperparameters ល្អបំផុតតែលើ Outer Train Fold ប៉ុណ្ណោះ!
            ──► វាយតម្លៃ Best Estimator លើ Outer Test Fold ដែលមិនធ្លាប់ឃើញសោះ!
```

---

### ២.៣ យុទ្ធសាស្ត្រស្វែងរក Hyperparameters (`GridSearchCV` ធៀបនឹង `RandomizedSearchCV`)

* **`GridSearchCV`៖** សាកល្បង **គ្រប់បន្សំទាំងអស់** ក្នុងក្រឡាចត្រង្គ ($m_1 \times m_2 \times \dots \times m_k$)។ ល្អពេលមាន Hyperparameters តិច ($1$–$2$ ប៉ារ៉ាម៉ែត្រ) ប៉ុន្តែផ្ទុះពេលវេលាអិចស្ប៉ូណង់ស្យែលពេលមានច្រើន ($5^4 = 625$ បន្សំ!)។
* **`RandomizedSearchCV(n_iter=30)`៖** ទាញសំណាកចៃដន្យពីរបាយប្រូបាប៊ីលីតេជាប់ (ជាពិសេស **`scipy.stats.loguniform(1e-3, 1e2)`** សម្រាប់ប៉ារ៉ាម៉ែត្រខ្នាតលោការីតដូចជា $C, \gamma, \alpha$)។ តាមការស្រាវជ្រាវរបស់ *Bergstra & Bengio (2012)* ក្នុងថវិកាគណនាដូចគ្នា **Randomized Search រកឃើញ Hyperparameters ល្អជាង Grid Search** ព្រោះវាស្វែងរកតម្លៃប្លែកគ្នាច្រើនជាងលើប៉ារ៉ាម៉ែត្រដែលមានឥទ្ធិពលខ្លាំង!

---

### ២.៤ ការក្រិតប្រូបាប៊ីលីតេ (Probability Calibration & Brier Score)

ម៉ូដែលខ្លះដូចជា `LogisticRegression` ផ្តល់ប្រូបាប៊ីលីតេដែលក្រិតល្អស្រាប់ (Well-Calibrated) ពោលគឺនៅពេលម៉ូដែលប្រាប់ថា $P(y = 1 \mid \mathbf{x}) = 0.80$, ក្នុងការពិតប្រហែល $80\%$ នៃករណីទាំងនោះពិតជា $y = 1$ មែន។ ប៉ុន្តែម៉ូដែលខ្លះដូចជា **SVM**, **Decision Tree** និង **Naive Bayes** មានប្រូបាប៊ីលីតេលម្អៀង (Under/Over-Confident)។

* **រង្វាស់គុណភាពប្រូបាប៊ីលីតេ — Brier Score Loss (កាន់តែទាប កាន់តែល្អ, ល្អបំផុត $= 0$)៖**
  $$\text{Brier Score} = \frac{1}{N}\sum_{i=1}^{N} (\hat{p}_i - y_i)^2$$
* **វិធីក្រិតក្នុង Scikit-Learn (`CalibratedClassifierCV`)៖**
  * `method="sigmoid"` (**Platt Scaling**)៖ សមស្របពេលទិន្នន័យតិច–មធ្យម ($N < 2,000$)។
  * `method="isotonic"` (**Isotonic Regression**)៖ បត់បែនខ្ពស់ជាង (Non-parametric) សមស្របពេលទិន្នន័យច្រើន ($N \ge 2,000$)។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

### ៣.១ ប្រព័ន្ធប្រៀបធៀបម៉ូដែល Supervised Learning ទាំងអស់លើ CV Folds ដូចគ្នា (Multi-Model Benchmark)

```python
import time
import numpy as np
import pandas as pd
from scipy import stats
from sklearn.compose import ColumnTransformer
from sklearn.datasets import make_classification
from sklearn.dummy import DummyClassifier
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.model_selection import StratifiedKFold, cross_validate, train_test_split
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC
from sklearn.tree import DecisionTreeClassifier

# ១. បង្កើតទិន្នន័យ Non-Linear + Imbalanced (85% Normal, 15% Positive) មាន Missing Values 5%
rng = np.random.default_rng(42)
X_raw, y = make_classification(
    n_samples=2_000, n_features=16, n_informative=8, n_redundant=4,
    n_clusters_per_class=2, weights=[0.85, 0.15], flip_y=0.03, random_state=42,
)
# បង្កើតភាពខុសគ្នានៃខ្នាត Features និង Missing Values 5%
X_raw[:, 0] *= 500.0
X_raw[:, 1] *= 0.01
missing_mask = rng.random(X_raw.shape) < 0.05
X_raw[missing_mask] = np.nan

X_train, X_test, y_train, y_test = train_test_split(
    X_raw, y, test_size=0.25, stratify=y, random_state=42
)

# ២. បង្កើត Leak-Free Preprocessing & ប្រៀបធៀប 5 គ្រួសារម៉ូដែលលើ Stratified 5-Fold CV ដូចគ្នា!
cv_strategy = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)

def make_pipe(estimator, needs_scaling: bool = True) -> Pipeline:
    steps = [("imputer", SimpleImputer(strategy="median"))]
    if needs_scaling:
        steps.append(("scaler", StandardScaler()))
    steps.append(("clf", estimator))
    return Pipeline(steps)

candidates = {
    "0. Dummy Baseline":     make_pipe(DummyClassifier(strategy="most_frequent"), needs_scaling=False),
    "1. LogisticReg (L2)":   make_pipe(LogisticRegression(C=1.0, class_weight="balanced", max_iter=500, random_state=42)),
    "2. Linear SVM":         make_pipe(SVC(kernel="linear", C=1.0, class_weight="balanced", random_state=42)),
    "3. RBF Kernel SVM":     make_pipe(SVC(kernel="rbf", C=1.0, gamma="scale", class_weight="balanced", random_state=42)),
    "4. kNN (k=11, dist)":   make_pipe(KNeighborsClassifier(n_neighbors=11, weights="distance")),
    "5. Pruned Tree (d=5)":  make_pipe(DecisionTreeClassifier(max_depth=5, min_samples_leaf=10, class_weight="balanced", random_state=42), needs_scaling=False),
}

print("=== Chapter 7 Multi-Model Benchmark (Identical 5-Fold Stratified CV) ===")
print(f"{'Model':22} | {'ROC-AUC (mean±std)':>18} | {'PR-AUC':>7} | {'Fit ms':>7}")
print("-" * 66)

cv_auc_per_model: dict[str, np.ndarray] = {}
for name, pipe in candidates.items():
    res = cross_validate(
        pipe, X_train, y_train,
        cv=cv_strategy,
        scoring={"roc_auc": "roc_auc", "pr_auc": "average_precision"},
        n_jobs=-1,
    )
    aucs = res["test_roc_auc"]
    prs = res["test_pr_auc"]
    fit_ms = float(np.mean(res["fit_time"]) * 1000)
    cv_auc_per_model[name] = aucs
    print(f"{name:22} | {aucs.mean():.4f} +/- {aucs.std():.4f}  | {prs.mean():7.4f} | {fit_ms:7.1f}")

# ៣. ធ្វើ Paired t-test លើ 5 Folds ដូចគ្នា រវាង RBF SVM និង Logistic Regression
t_stat, p_val = stats.ttest_rel(cv_auc_per_model["3. RBF Kernel SVM"], cv_auc_per_model["1. LogisticReg (L2)"])
print(f"\nStatistical Comparison (RBF SVM vs LogReg on 5 CV Folds): t={t_stat:.3f}, p-value={p_val:.5f}")
```

---

### ៣.២ Nested Cross-Validation ជាមួយ `RandomizedSearchCV` (Log-Uniform Distributions)

```python
from scipy.stats import loguniform
from sklearn.model_selection import RandomizedSearchCV, cross_val_score

# កំណត់ចន្លោះស្វែងរក Hyperparameters សម្រាប់ RBF SVM ដោយប្រើ Log-Uniform Distribution!
svm_pipe = make_pipe(SVC(kernel="rbf", class_weight="balanced", random_state=42))
param_distributions = {
    "clf__C": loguniform(1e-1, 1e2),
    "clf__gamma": loguniform(1e-3, 1e0),
}

# Inner CV (3-Fold) សម្រាប់លៃតម្រូវ Hyperparameters
inner_cv = StratifiedKFold(n_splits=3, shuffle=True, random_state=42)
# Outer CV (5-Fold) សម្រាប់វាស់សមត្ថភាព Generalization គ្មាន Selection Bias!
outer_cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=99)

random_search = RandomizedSearchCV(
    estimator=svm_pipe,
    param_distributions=param_distributions,
    n_iter=20,
    cv=inner_cv,
    scoring="roc_auc",
    random_state=42,
    n_jobs=-1,
)

nested_scores = cross_val_score(random_search, X_train, y_train, cv=outer_cv, scoring="roc_auc", n_jobs=-1)

# ហ្វឹកហាត់ RandomizedSearchCV លើ X_train ទាំងមូលដើម្បីបាន Best Hyperparameters ចុងក្រោយ
random_search.fit(X_train, y_train)

print("=== Nested Cross-Validation vs Flat RandomizedSearchCV (RBF SVM) ===")
print(f"Flat Best Inner CV AUC (Optimistic) : {random_search.best_score_:.4f}")
print(f"Nested Outer CV AUC    (Unbiased!)  : {nested_scores.mean():.4f} +/- {nested_scores.std():.4f}")
print(f"Best Hyperparameters                : C={random_search.best_params_['clf__C']:.3f}, gamma={random_search.best_params_['clf__gamma']:.4f}")
```

---

### ៣.៣ Probability Calibration (`CalibratedClassifierCV`), Brier Score និងការរក្សាទុក Production Artifact

```python
import tempfile
from pathlib import Path
import joblib
from sklearn.calibration import CalibratedClassifierCV
from sklearn.metrics import brier_score_loss

# ១. ប្រៀបធៀប Uncalibrated Decision Tree vs Calibrated RBF SVM លើ Hold-out Test Set
best_svm = random_search.best_estimator_

# ក្រិតប្រូបាប៊ីលីតេរបស់ Best RBF SVM ដោយ Platt Scaling (method="sigmoid", cv=5)
calibrated_svm = CalibratedClassifierCV(estimator=best_svm, method="sigmoid", cv=5)
calibrated_svm.fit(X_train, y_train)

# ប្រៀបធៀបជាមួយ Decision Tree មិនទាន់ក្រិត
dt_uncal = make_pipe(DecisionTreeClassifier(max_depth=5, min_samples_leaf=10, random_state=42), needs_scaling=False)
dt_uncal.fit(X_train, y_train)

svm_probs = calibrated_svm.predict_proba(X_test)[:, 1]
dt_probs = dt_uncal.predict_proba(X_test)[:, 1]

print("=== Final Hold-out Test Evaluation & Probability Calibration ===")
print(f"Uncalibrated Tree  -> ROC-AUC: {roc_auc_score(y_test, dt_probs):.4f} | PR-AUC: {average_precision_score(y_test, dt_probs):.4f} | Brier Score: {brier_score_loss(y_test, dt_probs):.4f}")
print(f"Calibrated RBF SVM -> ROC-AUC: {roc_auc_score(y_test, svm_probs):.4f} | PR-AUC: {average_precision_score(y_test, svm_probs):.4f} | Brier Score: {brier_score_loss(y_test, svm_probs):.4f}")

# ២. រក្សាទុក Production Pipeline តែមួយគត់ជាមួយ joblib (ការពារ Training-Serving Skew)
with tempfile.TemporaryDirectory() as tmpdir:
    artifact_path = Path(tmpdir) / "best_calibrated_svm_pipeline.joblib"
    joblib.dump(calibrated_svm, artifact_path)

    reloaded = joblib.load(artifact_path)
    reloaded_probs = reloaded.predict_proba(X_test[:3])[:, 1]
    print(f"\nSaved Artifact ({artifact_path.stat().st_size / 1024:.1f} KB) | Reload Match: {np.allclose(reloaded_probs, svm_probs[:3])}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ៧ (Lesson 7.5 & Chapter 7 Summary)

* **Model Benchmarking ត្រឹមត្រូវ** ត្រូវចាប់ផ្តើមពី `DummyClassifier`/`DummyRegressor`, ប្រៀបធៀបម៉ូដែលលើ **CV Folds ដូចគ្នាបេះបិទ** (`StratifiedKFold` / `GroupKFold` / `TimeSeriesSplit`) និងផ្ទៀងផ្ទាត់ដោយ **Paired $t$-test**។
* **`RandomizedSearchCV`** ជាមួយ `loguniform` មានប្រសិទ្ធភាពខ្ពស់ជាង `GridSearchCV` នៅពេលមាន Hyperparameters ច្រើន ហើយ **Nested CV** ការពារភាពលម្អៀង Optimistic Selection Bias។
* **`CalibratedClassifierCV`** (វាស់ដោយ **Brier Score**) ធានាថាប្រូបាប៊ីលីតេទស្សន៍ទាយអាចទុកចិត្តបានសម្រាប់ការសម្រេចចិត្តអាជីវកម្ម និង Threshold Tuning។

### សង្ខេបរួមនៃជំពូកទី ៧៖ ការរៀនមានអ្នកណែនាំ — ម៉ូដែលតម្រែតម្រង់ និងចំណាត់ថ្នាក់ (៣៥ ម៉ោង)
1. **មេរៀន ៧.១៖** Bias–Variance Decomposition, OLS, Polynomial Regression, Ridge ($L_2$), Lasso ($L_1$) និង ElasticNet។
2. **មេរៀន ៧.២៖** Logistic & Softmax Regression, Odds Ratios ($e^{w_j}$), Accuracy Paradox, Precision/Recall/$F_1$, ROC-AUC vs. PR-AUC និង Optimal Threshold Tuning។
3. **មេរៀន ៧.៣៖** Max-Margin & Soft-Margin SVM (Hinge Loss, $C$), Kernel Trick (RBF $\gamma$) និង kNN (Lazy Learning & Curse of Dimensionality)។
4. **មេរៀន ៧.៤៖** Decision Trees (CART), Gini vs. Entropy, Pre-Pruning, Cost-Complexity Post-Pruning (`ccp_alpha`) និង Zero Extrapolation។
5. **មេរៀន ៧.៥៖** Multi-Model Benchmarking, Nested CV, `RandomizedSearchCV`, Probability Calibration និង `joblib` Production Packaging។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៧ (Chapter 7 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីមូលហេតុដែល **Nested Cross-Validation** ផ្តល់ការប៉ាន់ស្មានសមត្ថភាព Generalization ស្មោះត្រង់ជាងការរាយការណ៍ `grid.best_score_` ពី Flat `GridSearchCV`។
2. ហេតុអ្វីបានជាការស្វែងរក Hyperparameters ដូចជា `C` ($[10^{-3}, 10^3]$) ឬ `gamma` ($[10^{-4}, 10^1]$) ក្នុង `RandomizedSearchCV` គួរប្រើរបាយ **`loguniform`** ជំនួសឱ្យរបាយ `uniform` ធម្មតា?
3. ប្រៀបធៀប **`StratifiedKFold`** និង **`GroupKFold`**។ លើកឧទាហរណ៍ទិន្នន័យវេជ្ជសាស្ត្រ ឬ E-Commerce $1$ ដែលការប្រើ `StratifiedKFold` ធម្មតានឹងបង្ក **Group Data Leakage** ធ្ងន់ធ្ងរ។
4. តើ **Brier Score** វាស់វែងអ្វី? ហេតុអ្វីបានជាម៉ូដែល $1$ អាចមាន **ROC-AUC $= 0.95$ ខ្ពស់ឥតខ្ចោះ** ប៉ុន្តែមាន **Brier Score អន់ខ្លាំង** (Uncalibrated)?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Group Leakage ក្នុង Medical Image / Patient Diagnosis Dataset)៖** វិស្វករម្នាក់មានទិន្នន័យរូបភាព X-Ray ចំនួន $1,000$ សន្លឹកពីអ្នកជំងឺ $200$ នាក់ (អ្នកជំងឺ $1$ នាក់មានរូបភាព $5$ សន្លឹក)។ គាត់បំបែកទិន្នន័យដោយ `StratifiedKFold(n_splits=5, shuffle=True)` ហើយទទួលបាន Validation Accuracy $= 98.5\%$ ប៉ុន្តែពេលសាកល្បងលើអ្នកជំងឺថ្មីក្នុងមន្ទីរពេទ្យ Accuracy ធ្លាក់មកត្រឹម $74\%$!
* **សំណួរ៖** ពន្យល់ពីមូលហេតុនៃការធ្លាក់ចុះ $24.5\%$ នេះ និងបង្ហាញថ្នាក់ CV ត្រឹមត្រូវក្នុង Scikit-Learn (`StratifiedGroupKFold`) ព្រមទាំងប៉ារ៉ាម៉ែត្រ `groups` ដែលត្រូវបញ្ជូនចូល `cross_validate`។

**ករណីទី ២ (Over-Optimistic Benchmark ដោយសារប្រើ CV Folds ខុសគ្នា និង Data Leakage មុន `GridSearchCV`)៖** និស្សិតម្នាក់ធ្វើ `StandardScaler().fit_transform(X)` មុនបញ្ជូនចូល `GridSearchCV(SVC(), ...)` ហើយប្រៀបធៀប `SVC` (ប្រើ `random_state=1` ក្នុង CV) ជាមួយ `DecisionTree` (ប្រើ `random_state=99` ក្នុង CV) រួចអនុវត្ត Paired $t$-test។
* **សំណួរ៖** តើមានកំហុសវិទ្យាសាស្ត្រចំនួន $2$ អ្វីខ្លះក្នុងដំណើរការ Benchmarking នេះ ហើយត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៧ (Chapter 7 Capstone Labs)

1. **លំហាត់ទី ១ (Multi-Model Regression Benchmark & `RandomizedSearchCV` Capstone)៖**
   * ប្រើទិន្នន័យពិត `sklearn.datasets.load_diabetes()` (Regression: ព្យាករណ៍ការវិវត្តជំងឺទឹកនោមផ្អែម) រួចបំបែក Train/Test (75/25)។
   * ប្រៀបធៀបម៉ូដែល Regression ចំនួន $5$ លើ `KFold(n_splits=5, shuffle=True, random_state=42)` ដូចគ្នា៖ `DummyRegressor`, `LinearRegression`, `Ridge`, `SVR(kernel="rbf")` និង `DecisionTreeRegressor(max_depth=4)` ដោយវាស់ **RMSE** (`neg_root_mean_squared_error`) និង **$R^2$**។
   * អនុវត្ត `RandomizedSearchCV` លៃតម្រូវ `(C, gamma, epsilon)` នៃ `SVR` ក្នុង `Pipeline` រួចវាយតម្លៃលើ Hold-out Test Set។
2. **លំហាត់ទី ២ (ការផ្ទៀងផ្ទាត់ `StratifiedGroupKFold` គ្មាន Group Leakage)៖**
   * បង្កើតទិន្នន័យសប្បនិម្មិត $500$ ជួរដេកដែលមាន `patient_id` ចំនួន $100$ នាក់ ($5$ កំណត់ត្រាក្នុង $1$ នាក់) និងថ្នាក់ Imbalanced ($80\% / 20\%$)។
   * ប្រើ `StratifiedGroupKFold(n_splits=5)` រួចសរសេរ Assertion ផ្ទៀងផ្ទាត់លើគ្រប់ Fold ទាំង $5$ ថា៖
     `set(patient_id[train_idx]).isdisjoint(set(patient_id[val_idx]))` ជា `True` ជានិច្ច (គ្មានអ្នកជំងឺណាម្នាក់ជាន់គ្នារវាង Train និង Validation ឡើយ!)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ក្នុង Flat `GridSearchCV`, Hyperparameters ត្រូវបានជ្រើសរើសដើម្បីបង្កើនពិន្ទុលើ Validation Folds ទាំងនោះឱ្យខ្ពស់បំផុត (អាចជ្រើសបន្សំដែលសំណាងល្អចៃដន្យលើ Folds ទាំងនោះ — **Selection Bias**)។ **Nested CV** ញែកការលៃតម្រូវ Hyperparameters (Inner Loop) ចេញពីការវាយតម្លៃចុងក្រោយ (Outer Test Fold ដែល Inner Loop មិនធ្លាប់ឃើញសោះ) ដូច្នេះផ្តល់ការប៉ាន់ស្មាន Generalization គ្មានភាពលម្អៀង។
2. ប្រសិនបើប្រើ `uniform(0.001, 1000)` នោះ $90\%$ នៃសំណាកចៃដន្យនឹងធ្លាក់ក្នុងចន្លោះ $[100, 1000]$ ហើយស្ទើរតែ $0\%$ ធ្លាក់ក្នុង $[0.001, 1.0]$! ផ្ទុយទៅវិញ **`loguniform(0.001, 1000)`** ផ្តល់ប្រូបាប៊ីលីតេស្មើគ្នាក្នុងគ្រប់លំដាប់ស្វ័យគុណទាំងអស់ ($[0.001, 0.01]$, $[0.01, 0.1]$, $[0.1, 1]$, $[1, 10]$, $[10, 100]$, $[100, 1000]$)។
3. `StratifiedKFold` រក្សាសមាមាត្រថ្នាក់ $y$ គ្រប់ Folds ប៉ុន្តែមិនដឹងពីក្រុម (Group IDs) ទេ។ `GroupKFold` / `StratifiedGroupKFold` ធានាថាគ្រប់កំណត់ត្រានៃក្រុមតែមួយ (ឧ. អ្នកជំងឺ $1$ នាក់ដែលមានរូបភាព MRI ច្រើនសន្លឹក ឬអតិថិជន $1$ នាក់ដែលមានប្រតិបត្តិការច្រើន) ស្ថិតនៅតែក្នុង Train **ឬ** តែក្នុង Validation ប៉ុណ្ណោះ ដើម្បីការពារម៉ូដែលពីការទន្ទេញចាំអត្តសញ្ញាណអ្នកជំងឺជំនួសឱ្យការរៀនរោគសញ្ញាជំងឺ។
4. **Brier Score** វាស់ Mean Squared Error រវាងប្រូបាប៊ីលីតេទស្សន៍ទាយ $\hat{p}_i$ និងស្លាកពិត $y_i \in \{0, 1\}$។ **ROC-AUC** ពិនិត្យតែ **លំដាប់ធំ-តូច (Ranking Order)** ប៉ុណ្ណោះ ដូច្នេះប្រសិនបើម៉ូដែលទស្សន៍ទាយប្រូបាប៊ីលីតេទាំងអស់ក្នុងចន្លោះ $[0.01, 0.05]$ (ប៉ុន្តែតម្រៀបថ្នាក់ $1$ ខ្ពស់ជាងថ្នាក់ $0$ ត្រឹមត្រូវ) នោះ ROC-AUC នៅតែខ្ពស់ ($0.95$) ប៉ុន្តែ **Brier Score នឹងអន់ខ្លាំង** ព្រោះប្រូបាប៊ីលីតេខុសឆ្ងាយពីការពិត!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Group Leakage)៖** រូបភាព X-Ray នៃអ្នកជំងឺដដែលស្ថិតទាំងក្នុង Train និង Validation Folds ធ្វើឱ្យម៉ូដែលទន្ទេញចាំទម្រង់ឆ្អឹង/លក្ខណៈរាងកាយរបស់អ្នកជំងឺនោះជំនួសឱ្យជំងឺពិតប្រាកដ។ **ដំណោះស្រាយ៖** ប្រើ `StratifiedGroupKFold(n_splits=5)` និងបញ្ជូន `groups=patient_ids` ចូលក្នុង `cross_validate(..., cv=sgkf, groups=patient_ids)`។
2. **ករណីទី ២ (Benchmarking Pitfalls)៖**
   * *កំហុសទី ១ (Preprocessing Leakage)៖* ហៅ `StandardScaler().fit_transform(X)` មុន `GridSearchCV` $\to$ ត្រូវដាក់ `StandardScaler` ក្នុង `Pipeline`។
   * *កំហុសទី ២ (Invalid Paired $t$-test)៖* Paired $t$-test ទាមទារឱ្យម៉ូដែលទាំងពីរត្រូវបានវាយតម្លៃលើ **CV Folds ដូចគ្នាបេះបិទ** (ប្រើ Object `cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)` តែមួយរួមគ្នា)។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 7 Capstone Lab Solutions)

```python
import numpy as np
from scipy.stats import loguniform
from sklearn.datasets import load_diabetes
from sklearn.dummy import DummyRegressor
from sklearn.linear_model import LinearRegression, Ridge
from sklearn.metrics import mean_squared_error, r2_score
from sklearn.model_selection import KFold, RandomizedSearchCV, StratifiedGroupKFold, cross_validate, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVR
from sklearn.tree import DecisionTreeRegressor

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Multi-Model Regression Benchmark & RandomizedSearchCV ---
diab = load_diabetes()
X_tr, X_te, y_tr, y_te = train_test_split(diab.data, diab.target, test_size=0.25, random_state=42)
kf = KFold(n_splits=5, shuffle=True, random_state=42)

reg_models = {
    "0. Dummy (Mean)":   Pipeline([("reg", DummyRegressor(strategy="mean"))]),
    "1. Linear (OLS)":   Pipeline([("sc", StandardScaler()), ("reg", LinearRegression())]),
    "2. Ridge (a=10)":   Pipeline([("sc", StandardScaler()), ("reg", Ridge(alpha=10.0))]),
    "3. SVR (RBF)":      Pipeline([("sc", StandardScaler()), ("reg", SVR(kernel="rbf", C=10.0))]),
    "4. Tree (depth=4)": Pipeline([("reg", DecisionTreeRegressor(max_depth=4, min_samples_leaf=8, random_state=42))]),
}

print("=== Lab 1A: 5-Fold CV Regression Benchmark (Diabetes Dataset) ===")
for name, pipe in reg_models.items():
    res = cross_validate(pipe, X_tr, y_tr, cv=kf, scoring={"rmse": "neg_root_mean_squared_error", "r2": "r2"})
    print(f"  {name:18} | CV RMSE: {-res['test_rmse'].mean():6.2f} | CV R^2: {res['test_r2'].mean():+.4f}")

# លៃតម្រូវ SVR ដោយ RandomizedSearchCV (Log-Uniform)
svr_search = RandomizedSearchCV(
    Pipeline([("sc", StandardScaler()), ("svr", SVR(kernel="rbf"))]),
    param_distributions={
        "svr__C": loguniform(1.0, 500.0),
        "svr__gamma": loguniform(1e-3, 1e0),
        "svr__epsilon": loguniform(0.1, 20.0),
    },
    n_iter=25, cv=kf, scoring="neg_root_mean_squared_error", random_state=42, n_jobs=-1,
).fit(X_tr, y_tr)

best_svr = svr_search.best_estimator_
te_preds = best_svr.predict(X_te)
print("\n=== Lab 1B: Tuned SVR Hold-out Test Performance ===")
print(f"  Best CV RMSE : {-svr_search.best_score_:.2f}")
print(f"  Test RMSE    : {np.sqrt(mean_squared_error(y_te, te_preds)):.2f} | Test R^2: {r2_score(y_te, te_preds):.4f}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ផ្ទៀងផ្ទាត់ StratifiedGroupKFold គ្មាន Group Leakage ---
rng = np.random.default_rng(42)
n_patients, recs_per_patient = 100, 5
patient_ids = np.repeat(np.arange(n_patients), recs_per_patient)
# អ្នកជំងឺម្នាក់ៗមានស្លាកជំងឺដូចគ្នា (20% Positive)
patient_labels = (rng.random(n_patients) < 0.20).astype(int)
y_grouped = np.repeat(patient_labels, recs_per_patient)
X_grouped = rng.standard_normal((len(y_grouped), 6))

sgkf = StratifiedGroupKFold(n_splits=5)
print("=== Lab 2: StratifiedGroupKFold Zero Group-Leakage Verification ===")
for fold_i, (tr_idx, va_idx) in enumerate(sgkf.split(X_grouped, y_grouped, groups=patient_ids), start=1):
    tr_patients = set(patient_ids[tr_idx])
    va_patients = set(patient_ids[va_idx])
    assert tr_patients.isdisjoint(va_patients), "Group Leakage Detected!"
    print(
        f"  Fold {fold_i} | Train Patients: {len(tr_patients):2d} | Val Patients: {len(va_patients):2d} | "
        f"Val Pos Rate: {y_grouped[va_idx].mean()*100:4.1f}% | Overlap: 0 (SAFE!)"
    )
```