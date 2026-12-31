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

### មេរៀនទី ៨.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៨៖ ការកសាង End-to-End Tabular ML Competition & Production Pipeline

*(Chapter 8 Capstone Lab: Optuna Bayesian Hyperparameter Tuning, Multi-Family GBDT Stacking, OOF Threshold Optimization, and SHAP Explainability Audit)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Optuna**, **Scikit-Learn**, **XGBoost / LightGBM / CatBoost** (ជាមួយ Fallback `HistGradientBoosting`), **SHAP**, **NumPy**, **Pandas**, `joblib`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៨ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីគោលការណ៍ Bayesian Hyperparameter Optimization ជាមួយ Optuna (TPE — Tree-structured Parzen Estimator)** និងភាពល្អប្រសើរជាង Grid Search / Random Search ក្នុងការស្វែងរក Hyperparameters ដ៏ល្អបំផុតសម្រាប់ម៉ូដែល GBDT ក្នុងថវិកាគណនាមានកំណត់។
2. **រចនាស្ថាបត្យកម្ម End-to-End Tabular ML Competition & Production Pipeline** ដែលគ្មាន Data Leakage ដោយផ្សំគ្រួសារម៉ូដែលចម្រុះ (Linear + Random Forest + Extra Trees + GBDT) តាមរយៈ **Out-of-Fold (OOF) Stacking**, **OOF Threshold Optimization** និង **Probability Calibration**។
3. **អនុវត្តសវនកម្មការបកស្រាយម៉ូដែល (SHAP Explainability Audit)** ដើម្បីបង្កើតទាំង Global Feature Importance និង **Local Adverse Action Reason Codes** (មូលហេតុជាក់លាក់សម្រាប់ការបដិសេធសំណើកម្ចី ឬការប្រកាសអាសន្ន Fraud) ស្របតាមតម្រូវការច្បាប់ហិរញ្ញវត្ថុ។
4. **វេចខ្ចប់ និងផ្ទៀងផ្ទាត់ Production ML Artifact** (`joblib` Model + Optimal Threshold Metadata) ព្រមទាំងដោះស្រាយកំហុសបច្ចេកទេសញឹកញាប់ក្នុងការប្រើ Optuna និង Stacking។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (Architecture & Theory) — ១.៥ ម៉ោង

នៅក្នុងការប្រកួត Kaggle Tabular Competitions និងប្រព័ន្ធ AI ធនាគារ/ហិរញ្ញវត្ថុពិតប្រាកដ ជ័យជម្នះមិនមែនមកពីការហៅ `XGBClassifier().fit()` តែ $1$ បន្ទាត់នោះទេ។ វាកើតចេញពី **លំហូរការងារវិស្វកម្មជាប្រព័ន្ធ (Systematic Tabular ML Workflow)** ដែលផ្សំបញ្ចូលគ្នានូវ៖ (១) **Leak-Free Cross-Validation**, (២) **Bayesian Hyperparameter Tuning (Optuna)**, (៣) **Heterogeneous OOF Stacking**, (៤) **OOF Threshold & Calibration** និង (៥) **SHAP Governance Audit**។

### ២.១ Bayesian Optimization ជាមួយ Optuna (TPE & Pruning)

នៅក្នុងមេរៀនទី ៧.៥ យើងបានប្រៀបធៀប `GridSearchCV` និង `RandomizedSearchCV`។ ដែនកំណត់នៃវិធីទាំងពីរនោះគឺ **ការសាកល្បងនីមួយៗ (Trial) មិនរៀនពីលទ្ធផលនៃ Trials មុនៗឡើយ** (Memoryless Search)។

**Optuna** ប្រើក្បួនដោះស្រាយ **TPE (Tree-structured Parzen Estimator)** ដែលជាប្រភេទ **Sequential Model-Based Bayesian Optimization**៖

1. ចាប់ផ្តើមដោយសាកល្បងចៃដន្យប៉ុន្មានជុំដំបូង (Warm-up Trials ឧ. $10$ Trials)។
2. បែងចែក Hyperparameters ដែលធ្លាប់សាកល្បងជា $2$ ក្រុម៖ ក្រុមល្អបំផុត $l(\boldsymbol{\theta}) = P(\boldsymbol{\theta} \mid y < y^*)$ និងក្រុមអន់ $g(\boldsymbol{\theta}) = P(\boldsymbol{\theta} \mid y \ge y^*)$។
3. នៅជុំបន្ទាប់ TPE ជ្រើសរើស Hyperparameter $\boldsymbol{\theta}_{\text{next}}$ ដែលធ្វើឱ្យសមាមាត្រ **Expected Improvement** ខ្ពស់បំផុត៖
   $$\boldsymbol{\theta}_{\text{next}} = \arg\max_{\boldsymbol{\theta}} \frac{l(\boldsymbol{\theta})}{g(\boldsymbol{\theta})}$$
4. **Automated Pruning (`MedianPruner` / `HyperbandPruner`)៖** ប្រសិនបើ Trial ណាមួយមានពិន្ទុអន់ខ្លាំងនៅពាក់កណ្តាល Fold ទី $1$–$2$, Optuna នឹង **បញ្ឈប់ Trial នោះភ្លាមៗ** ដើម្បីសន្សំពេលវេលា CPU/GPU!

| វិធីស្វែងរក Hyperparameters | រៀនពី Trials មុនៗ? | គាំទ្រ Conditional Search Space? | ប្រសិទ្ធភាពលើ GBDT ($8$–$12$ Params) |
| :--- | :---: | :---: | :--- |
| **`GridSearchCV`** | ទេ | ទេ | អន់បំផុត (ផ្ទុះបន្សំអិចស្ប៉ូណង់ស្យែល) |
| **`RandomizedSearchCV`** | ទេ | មានកំណត់ | មធ្យម–ល្អ |
| **Optuna (`TPESampler`)** | **បាទ/ចាស (Bayesian)** | **បាទ/ចាស (Define-by-Run Python!)** | **ល្អបំផុត (ស្តង់ដារឧស្សាហកម្ម & Kaggle)** |

### ២.២ ស្ថាបត្យកម្ម End-to-End Tabular ML Competition & Production Pipeline

```
                   Raw Imbalanced Tabular Dataset (X, y)
                                     │
                 ┌───────────────────┴───────────────────┐
                 ▼                                       ▼
     [Development Set: 80%]                  [Locked Hold-out Test Set: 20%]
     (Stratified 5-Fold CV)                  (ហាមប៉ះពាល់ពេល Tune ឬ Stack!)
                 │                                       │
    ┌────────────┼────────────┐                          │
    ▼            ▼            ▼                          │
[Base 1: LR] [Base 2: RF] [Base 3: Tuned GBDT]           │
 (Scaled)     (Bagging)   (Optuna TPE 5-Fold)            │
    │            │            │                          │
    └────► OOF Predictions Matrix Z_oof (N_dev x 3)      │
                 │                                       │
                 ▼                                       │
    [Level-2 Meta-Learner: Regularized LogisticReg]      │
                 │                                       │
                 ▼                                       │
    [OOF Optimal Threshold tau* (Maximize F1 / Min Cost)]│
                 │                                       │
                 └───────────────────┬───────────────────┘
                                     ▼
            [Final Unbiased Evaluation on Locked Test Set]
            • ROC-AUC, PR-AUC, F1 at tau*, Brier Score
            • SHAP Global & Local Reason-Code Audit (TreeExplainer)
            • Persist Bundle (model + threshold + schema) via joblib
```

> **ច្បាប់មាសទាំង ៣ ការពារ Data Leakage ក្នុង Pipeline នេះ៖**
> 1. **Lock Hold-out Test Set តាំងពីដំបូង៖** ទាំង Optuna Objective, Stacking Meta-Learner និង Threshold Tuning **ត្រូវប្រើតែ Development Set (តាម OOF CV)** ប៉ុណ្ណោះ។
> 2. **Preprocessing Inside Every Fold៖** Imputation, Scaling និង Encoding ត្រូវរុំក្នុង `Pipeline` ដើម្បីឱ្យ `.fit()` ដំណើរការតែលើ Train Fold នីមួយៗ។
> 3. **OOF Threshold Tuning៖** កម្រិតសម្រេចចិត្ត $\tau^*$ ត្រូវគណនាពី **Out-of-Fold Probabilities** នៃ Ensemble មិនមែនពី In-Sample Train Predictions (ដែល Overfit) និងមិនមែនពី Test Set ឡើយ!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យណែនាំ៖ `pip install scikit-learn optuna shap joblib numpy pandas` — កូដខាងក្រោមត្រូវបានរចនាឱ្យដំណើរការបានរលូន ១០០% ដោយប្រើ Optuna + SHAP បើមានតំឡើង ហើយមាន Fallback សុវត្ថិភាពបើមិនទាន់តំឡើង)*

### ៣.១ ការបង្កើតទិន្នន័យ Credit Default និង Optuna TPE Hyperparameter Optimization

```python
import time
import warnings
import numpy as np
import pandas as pd
from sklearn.compose import ColumnTransformer
from sklearn.ensemble import (
    ExtraTreesClassifier,
    HistGradientBoostingClassifier,
    RandomForestClassifier,
    StackingClassifier,
    VotingClassifier,
)
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import (
    average_precision_score,
    brier_score_loss,
    confusion_matrix,
    f1_score,
    precision_recall_curve,
    roc_auc_score,
)
from sklearn.model_selection import StratifiedKFold, cross_val_predict, cross_val_score, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import OneHotEncoder, RobustScaler

warnings.filterwarnings("ignore")

# ១. បង្កើតទិន្នន័យសំណើកម្ចីធនាគារ (Credit Default: N=4,000, Imbalanced ~14%, មាន Missing Values & Categoricals)
def build_credit_dataset(n_samples: int = 4_000, seed: int = 42) -> tuple[pd.DataFrame, np.ndarray]:
    rng = np.random.default_rng(seed)
    income = rng.lognormal(mean=8.2, sigma=0.75, size=n_samples)
    debt_ratio = np.clip(rng.beta(2.2, 4.5, size=n_samples), 0.02, 0.98)
    credit_score = np.clip(710 - 210 * debt_ratio + 0.008 * income + rng.normal(0, 40, n_samples), 300, 850)
    loan_amount = rng.lognormal(mean=9.0, sigma=0.65, size=n_samples)
    years_employed = np.clip(rng.exponential(scale=5.0, size=n_samples), 0.0, 35.0)
    region = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang", "Takeo"], size=n_samples)
    purpose = rng.choice(["Business", "Housing", "Education", "Personal"], size=n_samples)

    # បញ្ចូលទំនាក់ទំនង Non-Linear + Interaction រវាង debt_ratio, loan_to_income និង credit_score
    loan_to_income = loan_amount / (income + 1.0)
    logits = (
        3.4 * debt_ratio
        + 0.45 * np.log1p(loan_to_income)
        - 0.011 * credit_score
        - 0.09 * years_employed
        + 1.1 * ((debt_ratio > 0.55) & (credit_score < 580)).astype(float)
        + np.where(purpose == "Personal", 0.45, -0.15)
        + 3.6
    )
    y = (rng.random(n_samples) < 1.0 / (1.0 + np.exp(-logits))).astype(int)

    # បញ្ចូល Missing Values 6% (MNAR លើ income)
    income_obs = income.copy()
    income_obs[(income > np.percentile(income, 75)) & (rng.random(n_samples) < 0.20)] = np.nan
    years_obs = years_employed.copy()
    years_obs[rng.random(n_samples) < 0.05] = np.nan

    df = pd.DataFrame({
        "income": income_obs,
        "debt_ratio": debt_ratio,
        "credit_score": credit_score,
        "loan_amount": loan_amount,
        "loan_to_income": loan_amount / (np.nan_to_num(income_obs, nan=np.nanmedian(income_obs)) + 1.0),
        "years_employed": years_obs,
        "region": region,
        "purpose": purpose,
    })
    return df, y

X_all, y_all = build_credit_dataset(n_samples=4_000, seed=42)

# ចាក់សោ Hold-out Test Set (20%) តាំងពីដំបូង — ហាមប៉ះពាល់ពេល Tune ឬ Stack!
X_dev, X_test, y_dev, y_test = train_test_split(
    X_all, y_all, test_size=0.20, stratify=y_all, random_state=42
)

num_cols = ["income", "debt_ratio", "credit_score", "loan_amount", "loan_to_income", "years_employed"]
cat_cols = ["region", "purpose"]

def make_preprocessor(scale_numeric: bool = True) -> ColumnTransformer:
    num_steps = [("imp", SimpleImputer(strategy="median", add_indicator=True))]
    if scale_numeric:
        num_steps.append(("scaler", RobustScaler()))
    return ColumnTransformer([
        ("num", Pipeline(num_steps), num_cols),
        ("cat", OneHotEncoder(handle_unknown="ignore", sparse_output=False), cat_cols),
    ])

cv_5 = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)

# ២. Optuna Bayesian Hyperparameter Tuning (TPE) សម្រាប់ GBDT ក្នុង 5-Fold Stratified CV
print(f"=== ១. Optuna TPE Tuning (Dev Set: {len(X_dev):,} rows | Default Rate: {y_dev.mean()*100:.2f}%) ===")
best_gbdt_params: dict = {
    "learning_rate": 0.05,
    "max_leaf_nodes": 31,
    "min_samples_leaf": 25,
    "l2_regularization": 1.0,
    "max_iter": 200,
}

try:
    import optuna
    optuna.logging.set_verbosity(optuna.logging.WARNING)

    def objective(trial: optuna.Trial) -> float:
        params = {
            "learning_rate": trial.suggest_float("learning_rate", 0.015, 0.20, log=True),
            "max_leaf_nodes": trial.suggest_int("max_leaf_nodes", 15, 63),
            "min_samples_leaf": trial.suggest_int("min_samples_leaf", 10, 60),
            "l2_regularization": trial.suggest_float("l2_regularization", 1e-3, 10.0, log=True),
            "max_iter": trial.suggest_int("max_iter", 100, 300),
            "random_state": 42,
        }
        pipe = Pipeline([
            ("prep", make_preprocessor(scale_numeric=False)),
            ("gbdt", HistGradientBoostingClassifier(**params)),
        ])
        # វាយតម្លៃដោយ Stratified 5-Fold CV លើ X_dev ប៉ុណ្ណោះ (គ្មាន Test Leakage!)
        scores = cross_val_score(pipe, X_dev, y_dev, cv=cv_5, scoring="average_precision", n_jobs=-1)
        return float(scores.mean())

    t0 = time.perf_counter()
    study = optuna.create_study(direction="maximize", sampler=optuna.samplers.TPESampler(seed=42))
    study.optimize(objective, n_trials=20)
    best_gbdt_params = study.best_params
    print(f"  Optuna TPE (20 trials) finished in {time.perf_counter() - t0:.2f} s")
    print(f"  Best 5-Fold CV PR-AUC : {study.best_value:.4f}")
    print(f"  Best GBDT Params      : {best_gbdt_params}")
except ImportError:
    print("  [Info] Optuna មិនទាន់បានតំឡើង (`pip install optuna`) -> ប្រើ Default Regularized Params បន្ត!")
```

---

### ៣.២ Heterogeneous OOF Stacking, OOF Threshold Optimization និង Final Hold-out Evaluation

```python
# ១. បង្កើត Base Learners ចម្រុះ ៤ គ្រួសារខុសគ្នា (Linear + Random Forest + Extra Trees + Tuned GBDT)
base_learners = [
    ("lr", Pipeline([
        ("prep", make_preprocessor(scale_numeric=True)),
        ("clf", LogisticRegression(C=0.5, max_iter=500, random_state=42)),
    ])),
    ("rf", Pipeline([
        ("prep", make_preprocessor(scale_numeric=False)),
        ("clf", RandomForestClassifier(n_estimators=200, max_depth=10, min_samples_leaf=5, n_jobs=-1, random_state=42)),
    ])),
    ("et", Pipeline([
        ("prep", make_preprocessor(scale_numeric=False)),
        ("clf", ExtraTreesClassifier(n_estimators=200, max_depth=12, min_samples_leaf=5, n_jobs=-1, random_state=42)),
    ])),
    ("gbdt", Pipeline([
        ("prep", make_preprocessor(scale_numeric=False)),
        ("clf", HistGradientBoostingClassifier(**best_gbdt_params, random_state=42)),
    ])),
]

# ២. Soft Voting និង OOF Stacking Classifier (Meta-Learner ជា Regularized LogisticRegression)
voting_ens = VotingClassifier(estimators=base_learners, voting="soft", weights=[1.0, 1.5, 1.2, 2.5], n_jobs=-1)
stacking_ens = StackingClassifier(
    estimators=base_learners,
    final_estimator=LogisticRegression(C=0.5, random_state=42),
    cv=cv_5,
    stack_method="predict_proba",
    n_jobs=-1,
)

# ៣. ស្វែងរក Optimal Threshold tau* លើ Out-of-Fold Predictions នៃ Stacking (គ្មាន Test Leakage!)
oof_stack_probs = cross_val_predict(stacking_ens, X_dev, y_dev, cv=cv_5, method="predict_proba", n_jobs=-1)[:, 1]
precs, recs, ths = precision_recall_curve(y_dev, oof_stack_probs)
f1_vals = 2.0 * (precs[:-1] * recs[:-1]) / (precs[:-1] + recs[:-1] + 1e-12)
best_tau = float(ths[int(np.argmax(f1_vals))])

# ៤. ហ្វឹកហាត់គ្រប់ម៉ូដែលលើ X_dev 100% រួចវាយតម្លៃតែម្តងគត់លើ Locked Hold-out Test Set!
print(f"\n=== ២. Locked Hold-out Test Set Evaluation (Optimal OOF Threshold tau* = {best_tau:.3f}) ===")
print(f"{'Model':22} | {'ROC-AUC':>7} | {'PR-AUC':>7} | {'F1 @ tau*':>9} | {'Brier':>7}")
print("-" * 64)

eval_models = [(name.upper(), est) for name, est in base_learners] + [
    ("SOFT VOTING", voting_ens),
    ("OOF STACKING", stacking_ens),
]

for label, model in eval_models:
    model.fit(X_dev, y_dev)
    p_te = model.predict_proba(X_test)[:, 1]
    preds_tau = (p_te >= best_tau).astype(int)
    print(
        f"{label:22} | {roc_auc_score(y_test, p_te):7.4f} | "
        f"{average_precision_score(y_test, p_te):7.4f} | "
        f"{f1_score(y_test, preds_tau):9.4f} | "
        f"{brier_score_loss(y_test, p_te):7.4f}"
    )

# បង្ហាញទម្ងន់ដែល Meta-Learner បានរៀនសម្រាប់ Base Model នីមួយៗ
print("\nLearned Stacking Meta-Learner Coefficients:")
for (name, _), w in zip(base_learners, stacking_ens.final_estimator_.coef_[0]):
    print(f"  {name.upper():5} Meta Weight: {w:+.4f}")
```

---

### ៣.៣ Post-Training SHAP Governance Audit (Adverse Action Reason Codes) និង `joblib` Artifact Bundle

```python
import tempfile
from pathlib import Path
import joblib

# ១. ទាញយក Tuned GBDT Pipeline ដែលបានហ្វឹកហាត់រួច ដើម្បីធ្វើ SHAP Global & Local Audit
tuned_gbdt_pipe = dict(base_learners)["gbdt"]
prep_fitted = tuned_gbdt_pipe.named_steps["prep"]
gbdt_fitted = tuned_gbdt_pipe.named_steps["clf"]

X_test_transformed = prep_fitted.transform(X_test)
feature_names_out = list(prep_fitted.get_feature_names_out())

# រកអតិថិជនក្នុង Test Set ដែលមានហានិភ័យ Default ខ្ពស់បំផុត ដើម្បីបង្កើត Adverse Action Reason Codes!
stack_test_probs = stacking_ens.predict_proba(X_test)[:, 1]
highest_risk_idx = int(np.argmax(stack_test_probs))

print(f"\n=== ៣. SHAP Explainability Audit (Highest-Risk Applicant #{highest_risk_idx}) ===")
print(f"Stacking Predicted Default Probability: {stack_test_probs[highest_risk_idx]:.2%} (Threshold tau*={best_tau:.2f} -> REJECTED)")

try:
    import shap

    explainer = shap.TreeExplainer(gbdt_fitted)
    shap_vals = explainer.shap_values(X_test_transformed)
    # សម្រាប់ Binary Classifier ខ្លះ shap_values អាចជា list ឬ 2D array
    if isinstance(shap_vals, list):
        shap_vals = shap_vals[1]

    # Global Top-5 Risk Drivers
    global_imp = np.mean(np.abs(shap_vals), axis=0)
    print("\nGlobal Top-5 Features (Mean |SHAP| in Log-Odds):")
    for idx in np.argsort(global_imp)[::-1][:5]:
        print(f"  {feature_names_out[idx]:30} : {global_imp[idx]:.4f}")

    # Local Top-3 Reasons Why This Specific Applicant Was Rejected (Positive SHAP pushes default risk UP!)
    local_phi = shap_vals[highest_risk_idx]
    top_risk_drivers = np.argsort(local_phi)[::-1][:3]
    print(f"\nLocal Adverse Action Reason Codes for Applicant #{highest_risk_idx}:")
    for rank, f_i in enumerate(top_risk_drivers, start=1):
        print(f"  Reason {rank}: {feature_names_out[f_i]:28} | SHAP Impact: {local_phi[f_i]:+.4f} (increases risk)")
except ImportError:
    print("  [Info] សូមតំឡើង `pip install shap` ដើម្បីបង្ហាញ Global & Local SHAP Reason Codes!")

# ២. រក្សាទុក Production Bundle (Model + Optimal Threshold + Feature Schema) ក្នុងឯកសារតែមួយ
production_bundle = {
    "model": stacking_ens,
    "optimal_threshold": best_tau,
    "required_columns": list(X_dev.columns),
    "model_version": "credit_stacking_v1.0",
}

with tempfile.TemporaryDirectory() as tmpdir:
    bundle_path = Path(tmpdir) / "credit_stacking_bundle.joblib"
    joblib.dump(production_bundle, bundle_path, compress=3)

    # ផ្ទៀងផ្ទាត់ការ Reload និង Inference ក្នុង Production
    loaded = joblib.load(bundle_path)
    sample_prob = float(loaded["model"].predict_proba(X_test.iloc[[highest_risk_idx]])[0, 1])
    decision = "REJECT" if sample_prob >= loaded["optimal_threshold"] else "APPROVE"
    print(f"\n=== ៤. Production Bundle Verified ({bundle_path.stat().st_size / 1024:.1f} KB) ===")
    print(f"  Reloaded Prediction -> P(Default)={sample_prob:.4f} >= tau*={loaded['optimal_threshold']:.3f} => {decision}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ៨ (Lesson 8.5 & Chapter 8 Summary)

* **Optuna (TPE Bayesian Optimization)** ស្វែងរក Hyperparameters ដ៏ល្អបំផុតបានលឿន និងសុក្រឹតជាង Grid/Random Search ដោយរៀនពី Trials មុនៗ និងបញ្ឈប់ Trials ខ្សោយៗតាម Pruning។
* **End-to-End Tabular Production Pipeline** ត្រូវចាក់សោ Hold-out Test Set តាំងពីដំបូង, រុំ Preprocessing ក្នុង `Pipeline`, ប្រើ **OOF Predictions** ទាំងសម្រាប់ **Stacking Meta-Learner** និង **Optimal Threshold ($\tau^*$)** រួចវេចខ្ចប់ជា **Production Bundle** (`model + threshold + schema`) ដោយ `joblib`។
* **SHAP Governance Audit** ភ្ជាប់ភាពសុក្រឹតនៃ Ensemble ជាមួយតម្លាភាពច្បាប់ (Global Importance + Local Adverse Action Reason Codes)។

### សង្ខេបរួមនៃជំពូកទី ៨៖ ក្បួនដោះស្រាយ Ensemble Learning (៣៥ ម៉ោង)

1. **មេរៀន ៨.១៖** Wisdom of the Crowd, Bagging, Out-of-Bag ($\approx 36.8\%$), Random Forest ($\rho$ Reduction) និង Extra Trees។
2. **មេរៀន ៨.២៖** AdaBoost (Exponential Loss), Functional Gradient Descent នៃ GBM (Pseudo-Residuals), Early Stopping និង `HistGradientBoosting`។
3. **មេរៀន ៨.៣៖** Industrial GBDT៖ **XGBoost** (Second-Order $g_i, h_i$), **LightGBM** (Leaf-wise, GOSS, EFB) និង **CatBoost** (Oblivious Trees, Ordered Target Statistics)។
4. **មេរៀន ៨.៤៖** Heterogeneous Ensembles (Soft Voting, Blending, OOF Stacking) និង **Explainable AI (SHAP Values)**។
5. **មេរៀន ៨.៥៖** End-to-End Tabular ML Competition & Production Pipeline (Optuna + GBDT Stacking + OOF Threshold + SHAP Audit + `joblib` Bundle)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៨ (Chapter 8 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នាស្នូលរវាង **Optuna (`TPESampler`)** និង **`RandomizedSearchCV`** ក្នុងការលៃតម្រូវ Hyperparameters នៃម៉ូដែល GBDT។ តើ **Optuna Pruner (`MedianPruner`)** ជួយសន្សំពេលវេលាគណនាយ៉ាងដូចម្តេច?
2. នៅក្នុងផ្នែក ៣.២ យើងបានរក Optimal Decision Threshold $\tau^*$ ដោយប្រើ **`cross_val_predict(..., method="predict_proba")`** (Out-of-Fold Probabilities) ជំនួសឱ្យការប្រើ `stacking_ens.predict_proba(X_dev)` (In-Sample Predictions)។ ហេតុអ្វីបានជាការប្រើ In-Sample Predictions ដើម្បីរក $\tau^*$ បង្កឱ្យមានភាពលម្អៀងខុសពីការពិត?
3. ហេតុអ្វីបានជាក្នុង Production Bundle (`credit_stacking_bundle.joblib`) យើងត្រូវរក្សាទុក **ទាំង `model`, `optimal_threshold` និង `required_columns`** ជា Dictionary តែមួយ ជំនួសឱ្យការរក្សាទុកតែ `model`?
4. ក្នុងធនាគារដែលប្រើ GBDT Stacking សម្រាប់អនុម័តកម្ចី ហេតុអ្វីបានជាការផ្ទៀងផ្ទាត់ **SHAP Local Reason Codes** មានសារៈសំខាន់ទាំងផ្នែក **ច្បាប់/អតិថិជន (Regulatory Compliance)** និងផ្នែក **វិស្វកម្ម (Debugging Target Leakage)**?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Optuna Test-Set Overfitting / Leakage!)៖** និស្សិតម្នាក់សរសេរ Optuna `objective(trial)` ដោយហ្វឹកហាត់លើ `X_train` ហើយគណនា `roc_auc_score(y_test, model.predict_proba(X_test)[:, 1])` ចំនួន $200$ Trials រួចរាយការណ៍ `study.best_value = 0.935` ថាជាសមត្ថភាព Generalization របស់ម៉ូដែល៖

```python
def objective(trial):
    clf = HistGradientBoostingClassifier(
        learning_rate=trial.suggest_float("lr", 0.01, 0.3, log=True),
        max_leaf_nodes=trial.suggest_int("leaves", 15, 127),
    ).fit(X_train, y_train)
    # កំហុសធ្ងន់ធ្ងរ៖ លៃតម្រូវ Hyperparameters ផ្ទាល់លើ Hold-out Test Set!
    return roc_auc_score(y_test, clf.predict_proba(X_test)[:, 1])
```

* **សំណួរ៖** ហេតុអ្វីបានជា `study.best_value` លម្អៀងខ្ពស់ខុសពីការពិត? តើត្រូវកែសម្រួល `objective(trial)` យ៉ាងដូចម្តេចដើម្បីរក្សា `X_test` ឱ្យស្អាត $100\%$?

**ករណីទី ២ (Over-Complex Meta-Learner & Zero-Diversity Stacking)៖** វិស្វករម្នាក់បង្កើត `StackingClassifier` ដោយដាក់ Base Learners ជា `HistGradientBoostingClassifier` ចំនួន $3$ គ្រឿង (ប្តូរតែ `random_state = 1, 2, 3`) និងដាក់ Meta-Learner ជា `RandomForestClassifier(max_depth=None)`។ លទ្ធផល Test PR-AUC របស់ Stacking **អន់ជាង** `HistGradientBoosting` តែ $1$ គ្រឿងទៅទៀត!

* **សំណួរ៖** ចូរកំណត់កំហុសស្ថាបត្យកម្មទាំង $2$ ក្នុង Stacking នេះ និងប្រាប់វិធីកែសម្រួលឱ្យត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៨ (Chapter 8 Capstone Labs)

1. **លំហាត់ទី ១ (Business-Cost OOF Threshold Optimization លើ Credit Stacking)៖**
   * ប្រើ `oof_stack_probs`, `y_dev`, `stack_test_probs` និង `y_test` ពីផ្នែក ៣.២។
   * ឧបមាថាធនាគារខាតបង់ **$\$2,000$** ប្រសិនបើអនុម័តកម្ចីឱ្យអតិថិជនដែល Default (**FN**) និងបាត់បង់ឱកាសចំណេញ **$\$250$** ប្រសិនបើបដិសេធអតិថិជនល្អ (**FP**)។
   * សរសេរកូដស្វែងរក $\tau_{\text{cost}}^*$ លើ **OOF Predictions** ដែលបង្រួម $\text{Cost} = 2000 \cdot \text{FN} + 250 \cdot \text{FP}$ រួចប្រៀបធៀបការខាតបង់លើ **Test Set** ធៀបនឹង Threshold លំនាំដើម $\tau = 0.50$!
2. **លំហាត់ទី ២ (Probability Calibration លើ Stacking Ensemble + Brier Score Audit)៖**
   * ប្រើ `CalibratedClassifierCV(estimator=stacking_ens, method="sigmoid", cv=3)` (ឬ `method="isotonic"`) លើ `(X_dev, y_dev)` រួចប្រៀបធៀប **Test ROC-AUC**, **Test PR-AUC** និង **Test Brier Score** រវាង Uncalibrated Stacking និង Calibrated Stacking។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. `RandomizedSearchCV` ទាញសំណាកចៃដន្យដោយឯករាជ្យគ្រប់ជុំ (មិនចងចាំប្រវត្តិ) ចំណែក **Optuna (`TPESampler`)** កសាងម៉ូដែលប្រូបាប៊ីលីតេ $l(\boldsymbol{\theta}) / g(\boldsymbol{\theta})$ ពី Trials មុនៗ ដើម្បីផ្តោតការស្វែងរកលើតំបន់ Hyperparameters ដែលផ្តល់ពិន្ទុខ្ពស់។ **`MedianPruner`** តាមដានពិន្ទុកណ្តាល (Intermediate Scores ឧ. ក្រោយ Fold ទី $1$ ឬ Epoch ទី $10$) ហើយលុបចោល Trial ណាដែលអន់ជាងមេដ្យាននៃ Trials មុនៗភ្លាមៗ ជួយសន្សំពេលគណនាបាន $40\%$–$70\%$។
2. ម៉ូដែល Ensemble (ជាពិសេស RF និង GBDT) មានពិន្ទុលើ In-Sample `X_dev` ខ្ពស់ជ្រុល (ប្រូបាប៊ីលីតេរុញជិត $0$ និង $1$ — Overconfident) ដូច្នេះ $\tau^*$ ដែលរកឃើញពី In-Sample នឹងមិនសមស្របសម្រាប់ទិន្នន័យថ្មីឡើយ។ ផ្ទុយទៅវិញ **OOF Predictions** ត្រូវបានបង្កើតលើ Folds ដែលម៉ូដែលមិនធ្លាប់ឃើញ ដូច្នេះរបាយប្រូបាប៊ីលីតេរបស់វាឆ្លុះបញ្ចាំងស្មោះត្រង់ពីឥរិយាបថលើទិន្នន័យ Test / Production!
3. ក្នុង Production ការទស្សន៍ទាយត្រូវការ៖ (១) `required_columns` ដើម្បីផ្ទៀងផ្ទាត់ Schema មុនបញ្ជូនចូលម៉ូដែល (Fail-Fast), (២) `model` ដើម្បីគណនាប្រូបាប៊ីលីតេ និង (៣) `optimal_threshold` ($\tau^*$) ដើម្បីបម្លែងប្រូបាប៊ីលីតេទៅជាការសម្រេចចិត្តអាជីវកម្ម (`APPROVE`/`REJECT`) ដោយគ្មាន Threshold Skew។
4. **(១) ផ្នែកច្បាប់/អតិថិជន៖** ច្បាប់ឥណទានតម្រូវឱ្យធនាគារបង្ហាញមូលហេតុច្បាស់លាស់ (Adverse Action Notice) ពេលបដិសេធកម្ចី។ **(២) ផ្នែកវិស្វកម្ម៖** ប្រសិនបើ Local/Global SHAP បង្ហាញថា Feature ដូចជា `application_id` ឬ `post_approval_flag` ជាកត្តាធំបំផុត នោះវិស្វករនឹងរកឃើញ **Target Leakage** ភ្លាមៗមុនដាក់ម៉ូដែលចូល Production!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (Optuna Test Leakage)៖** ការប្រើ `X_test` ក្នុង `objective(trial)` រយៈពេល $200$ Trials ធ្វើឱ្យ Optuna **Overfit ទៅលើ `X_test`** (Optimization Bias)។ **ដំណោះស្រាយ៖** ត្រូវប្រើ `cross_val_score(pipe, X_dev, y_dev, cv=StratifiedKFold(5), scoring="roc_auc").mean()` នៅខាងក្នុង `objective(trial)` ហើយរក្សា `X_test` ទុកវាយតម្លៃតែ $1$ ដងគត់នៅចុងបញ្ចប់។
2. **ករណីទី ២ (Zero Diversity & Overfit Meta-Learner)៖**
   * *កំហុសទី ១៖* Base Learners ទាំង $3$ ជា `HistGradientBoosting` ដូចគ្នា ($\rho \approx 1$, គ្មាន Model Diversity) $\to$ ប្តូរទៅផ្សំគ្រួសារម៉ូដែលចម្រុះ (Linear + Random Forest + Extra Trees + GBDT)។
   * *កំហុសទី ២៖* ប្រើ Unpruned `RandomForestClassifier(max_depth=None)` ជា Meta-Learner ធ្វើឱ្យ Overfit លើ Meta-Features $\to$ ប្តូរទៅប្រើ **`LogisticRegression(C=0.5)`** (ម៉ូដែលលីនែអ៊ែរមាន Regularization)។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 8 Capstone Lab Solutions)

```python
import numpy as np
from sklearn.calibration import CalibratedClassifierCV
from sklearn.metrics import average_precision_score, brier_score_loss, confusion_matrix, roc_auc_score

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Business-Cost OOF Threshold Optimization (FN=$2000, FP=$250) ---
# (ប្រើ oof_stack_probs, y_dev, stack_test_probs, y_test និង stacking_ens ពីផ្នែក ៣.២)
def credit_business_cost(y_true: np.ndarray, probs: np.ndarray, tau: float, fn_cost: float = 2000.0, fp_cost: float = 250.0) -> float:
    preds = (probs >= tau).astype(int)
    tn, fp, fn, tp = confusion_matrix(y_true, preds).ravel()
    return float(fn_cost * fn + fp_cost * fp)

tau_grid = np.linspace(0.02, 0.90, 89)
oof_costs = [credit_business_cost(y_dev, oof_stack_probs, float(t)) for t in tau_grid]
best_tau_cost = float(tau_grid[int(np.argmin(oof_costs))])

test_cost_default = credit_business_cost(y_test, stack_test_probs, tau=0.50)
test_cost_optimal = credit_business_cost(y_test, stack_test_probs, tau=best_tau_cost)

print("=== Lab 1: Business-Cost OOF Threshold Optimization (FN=$2,000, FP=$250) ===")
print(f"Optimal OOF Cost Threshold tau* : {best_tau_cost:.2f}")
print(f"Hold-out Test Cost at tau=0.50  : ${test_cost_default:,.0f}")
print(f"Hold-out Test Cost at tau*={best_tau_cost:.2f} : ${test_cost_optimal:,.0f} (សន្សំបាន ${test_cost_default - test_cost_optimal:,.0f}!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Probability Calibration លើ Stacking Ensemble ---
cal_stack = CalibratedClassifierCV(estimator=stacking_ens, method="sigmoid", cv=3, n_jobs=-1)
cal_stack.fit(X_dev, y_dev)
cal_probs = cal_stack.predict_proba(X_test)[:, 1]

print("=== Lab 2: Uncalibrated vs Calibrated Stacking Ensemble (Hold-out Test) ===")
print(
    f"Uncalibrated Stacking | ROC-AUC: {roc_auc_score(y_test, stack_test_probs):.4f} | "
    f"PR-AUC: {average_precision_score(y_test, stack_test_probs):.4f} | "
    f"Brier: {brier_score_loss(y_test, stack_test_probs):.4f}"
)
print(
    f"Calibrated   Stacking | ROC-AUC: {roc_auc_score(y_test, cal_probs):.4f} | "
    f"PR-AUC: {average_precision_score(y_test, cal_probs):.4f} | "
    f"Brier: {brier_score_loss(y_test, cal_probs):.4f}"
)
```