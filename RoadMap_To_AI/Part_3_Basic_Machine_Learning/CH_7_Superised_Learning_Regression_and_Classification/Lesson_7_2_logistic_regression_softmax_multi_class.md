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

### មេរៀនទី ៧.២៖ ម៉ូដែលចំណាត់ថ្នាក់លីនែអ៊ែរ៖ Logistic Regression, Softmax Multi-Class និងរង្វាស់វាយតម្លៃ
*(Linear Classification Models: Logistic Regression, Softmax Multi-Class, and Classification Evaluation Metrics)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីគណិតវិទ្យានៃ Binary Logistic Regression** (អនុគមន៍ Sigmoid, Log-Odds / Logit, ការបកស្រាយ Odds Ratios $e^{w_j}$, Linear Decision Boundary និង Binary Cross-Entropy Loss + $L_2$/$L_1$ Regularization តាមប៉ារ៉ាម៉ែត្រ $C = \frac{1}{\lambda}$)។
2. **ពង្រីកម៉ូដែលចំណាត់ថ្នាក់ទៅពហុថ្នាក់ (Multi-Class Classification)** ដោយប្រើ **Softmax (Multinomial Logistic Regression)** ព្រមទាំងប្រៀបធៀបជាមួយយុទ្ធសាស្ត្រ **One-vs-Rest (OvR)** និង **One-vs-One (OvO)**។
3. **គណនា និងបកស្រាយរង្វាស់វាយតម្លៃចំណាត់ថ្នាក់ស្នូលទាំងអស់** រួមមាន **Confusion Matrix**, **Precision**, **Recall**, **$F_1$/$F_\beta$-Score**, **Macro/Micro/Weighted Averages**, **ROC-AUC** និង **PR-AUC** ដើម្បីជៀសវាង **Accuracy Paradox** លើទិន្នន័យមិនស្មើគ្នា (Imbalanced Data)។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`LogisticRegression`, `classification_report`, `roc_auc_score`, `average_precision_score`, `precision_recall_curve`)** ដើម្បីហ្វឹកហាត់ម៉ូដែល ប្រើ `class_weight="balanced"` និងលៃតម្រូវ **Decision Threshold ($\tau$)** សម្រាប់គោលដៅអាជីវកម្មជាក់ស្តែង។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៧.១ យើងបានសិក្សាពី **Regression** ដែលព្យាករណ៍តម្លៃលេខជាប់ ($y \in \mathbb{R}$)។ នៅក្នុងមេរៀននេះ យើងឈានចូលភារកិច្ចដ៏ធំមួយទៀតនៃ Supervised Learning គឺ **Classification (ការបែងចែកថ្នាក់)** ដែលព្យាករណ៍ស្លាកដាច់ ($y \in \{0, 1\}$ សម្រាប់ Binary ឬ $y \in \{0, 1, \dots, K-1\}$ សម្រាប់ Multi-Class) ដូចជា ការចាប់ប្រតិបត្តិការក្លែងបន្លំ (Fraud), ការធ្វើរោគវិនិច្ឆ័យជំងឺ និងការបែងចែកចេតនាអ្នកប្រើប្រាស់ក្នុង AI Agent។

---

### ២.១ ម៉ូដែល Binary Logistic Regression (Sigmoid, Log-Odds និង Regularization $C$)

#### ១. ហេតុអ្វីមិនអាចប្រើ Linear Regression សម្រាប់ Classification?
1. ទិន្នផលនៃ Linear Regression ($\hat{y} = \mathbf{w}^T\mathbf{x} + b$) លាតសន្ធឹងពី $(-\infty, +\infty)$ ដែលមិនមែនជាប្រូបាប៊ីលីតេក្នុងចន្លោះ $[0, 1]$ ឡើយ។
2. Linear Regression រសើបខ្លាំងចំពោះ Outliers ដែលមានតម្លៃឆ្ងាយ ធ្វើឱ្យបន្ទាត់បែងចែកថ្នាក់ (Decision Boundary) ងាករេខុសទាំងស្រុង!

#### ២. សមីការ Logistic Regression, Log-Odds និងការបកស្រាយ Odds Ratios
**Logistic Regression** (ទោះមានពាក្យ "Regression" ក៏ដោយ វាជា **ម៉ូដែលចំណាត់ថ្នាក់**) បញ្ជូនផលបូកលីនែអ៊ែរ $z = \mathbf{w}^T\mathbf{x} + b$ ឆ្លងកាត់ **អនុគមន៍ Sigmoid** ដើម្បីបង្ហាប់មកជាប្រូបាប៊ីលីតេ $\hat{p} = P(y = 1 \mid \mathbf{x}) \in (0, 1)$៖

$$\hat{p} = \sigma(z) = \frac{1}{1 + e^{-(\mathbf{w}^T\mathbf{x} + b)}}$$

ដោយដោះស្រាយបញ្ច្រាសរក $z$ យើងទទួលបាន **Log-Odds (Logit Function)** ដែលបង្ហាញថា Logistic Regression គឺជាម៉ូដែលលីនែអ៊ែរលើលោការីតនៃ Odds៖

$$\ln\left(\frac{\hat{p}}{1 - \hat{p}}\right) = \mathbf{w}^T\mathbf{x} + b \iff \text{Odds} = \frac{\hat{p}}{1 - \hat{p}} = e^{b} \cdot e^{w_1 x_1} \cdots e^{w_d x_d}$$

* **ការបកស្រាយមេគុណ $w_j$ តាម Odds Ratio ($e^{w_j}$)៖** នៅពេលរក្សា Features ផ្សេងទៀតឱ្យថេរ ការកើនឡើង $1$ ឯកតានៃ $x_j$ ធ្វើឱ្យ **Odds នៃថ្នាក់ $y = 1$ គុណនឹង $e^{w_j}$ ដង** (ឧ. បើ $w_j = 0.693 \implies e^{0.693} \approx 2.0$ មានន័យថា Odds កើនឡើងទ្វេដង!)។
* **ព្រំដែនសម្រេចចិត្ត (Linear Decision Boundary)៖** នៅកម្រិត Threshold ស្តង់ដារ $\tau = 0.5$ យើងទស្សន៍ទាយ $\hat{y} = 1 \iff \sigma(\mathbf{w}^T\mathbf{x} + b) \ge 0.5 \iff \mathbf{w}^T\mathbf{x} + b \ge 0$។ សមីការ $\mathbf{w}^T\mathbf{x} + b = 0$ គឺជាប្លង់ត្រង់ (Hyperplane) បែងចែកលំហទិន្នន័យជា $2$ តំបន់។

#### ៣. អនុគមន៍កំហុស (Binary Cross-Entropy) និងប៉ារ៉ាម៉ែត្រ $C$ ក្នុង Scikit-Learn
តាមការប៉ាន់ស្មាន MLE/MAP (ជំពូកទី ៣) អនុគមន៍គោលដៅដែលជា **Strictly Convex** (មាន Global Minimum តែមួយគត់) ក្នុង Scikit-Learn `LogisticRegression` កំណត់ដោយ៖

$$J(\mathbf{w}, b) = C \sum_{i=1}^{N} -\Big[ y_i \ln(\hat{p}_i) + (1 - y_i)\ln(1 - \hat{p}_i) \Big] + \frac{1}{2}\Vert\mathbf{w}\Vert_2^2$$

> **ប្រយ័ត្នដ៏សំខាន់បំផុតក្នុង Scikit-Learn (`C` ផ្ទុយពី `alpha`!)៖**
> ក្នុង Ridge/Lasso យើងប្រើ `alpha` ($\lambda$) ប៉ុន្តែក្នុង `LogisticRegression` និង `SVM` យើងប្រើ **$C = \frac{1}{\lambda}$** (Inverse Regularization Strength)៖
> * **$C$ តូច (ឧ. $C = 0.01$)** $\implies$ Regularization **ខ្លាំង** (ទម្ងន់តូច, ការពារ Overfitting, ហានិភ័យ High Bias)។
> * **$C$ ធំ (ឧ. $C = 100.0$)** $\implies$ Regularization **ខ្សោយ** (ម៉ូដែលសមនឹងទិន្នន័យហ្វឹកហាត់ខ្លាំង, ហានិភ័យ Overfitting)។

---

### ២.២ ការបែងចែកពហុថ្នាក់ (Multi-Class Classification: Softmax, OvR & OvO)

នៅពេលថ្នាក់គោលដៅមានចាប់ពី $K \ge 3$ ថ្នាក់ ($y \in \{0, 1, \dots, K-1\}$) មានវិធីសាស្ត្រស្នូល $3$៖

1. **Multinomial / Softmax Regression (ស្តង់ដារទំនើប និងក្នុង Deep Learning)៖**
   រៀនម៉ាទ្រីសទម្ងន់ $\mathbf{W} \in \mathbb{R}^{K \times d}$ និង Bias $\mathbf{b} \in \mathbb{R}^K$ ដើម្បីគណនា Logits $\mathbf{z} = \mathbf{W}\mathbf{x} + \mathbf{b}$ រួចបម្លែងជាប្រូបាប៊ីលីតេដែលផលបូកស្មើ $1$ តាមរយៈ **Softmax**៖
   $$P(y = k \mid \mathbf{x}) = \frac{e^{z_k}}{\sum_{j=0}^{K-1} e^{z_j}}, \qquad \mathcal{L}_{\text{CE}} = -\frac{1}{N}\sum_{i=1}^{N} \ln P(y = y_i \mid \mathbf{x}_i)$$
2. **One-vs-Rest (OvR / One-vs-All)៖** ហ្វឹកហាត់ម៉ូដែល Binary ចំនួន $K$ ដាច់ដោយឡែក (ថ្នាក់ $k$ ទល់នឹងគ្រប់ថ្នាក់ផ្សេងទៀត) ហើយជ្រើសរើសថ្នាក់ដែលមានប្រូបាប៊ីលីតេខ្ពស់បំផុត។
3. **One-vs-One (OvO)៖** ហ្វឹកហាត់ម៉ូដែល Binary សម្រាប់គ្រប់គូថ្នាក់ទាំងអស់ចំនួន $\binom{K}{2} = \frac{K(K-1)}{2}$ ម៉ូដែល រួចបោះឆ្នោតភាគច្រើន (ប្រើញឹកញាប់ក្នុង Kernel SVM)។

---

### ២.៣ តារាងភ័ន្តច្រឡំ និងរង្វាស់វាយតម្លៃចំណាត់ថ្នាក់ (Confusion Matrix & Metrics)

សម្រាប់ Binary Classification លទ្ធផលព្យាករណ៍ធៀបនឹងការពិតចែកជា $4$ ករណីក្នុង **Confusion Matrix**៖

```
                        Predicted Negative (0)   Predicted Positive (1)
  Actual Negative (0)   True Negative  (TN)      False Positive (FP)  [Type I Error]
  Actual Positive (1)   False Negative (FN)      True Positive  (TP)  [Type II Error]
```

#### ១. ភាពបំភ័ន្តនៃភាពត្រឹមត្រូវ (The Accuracy Paradox)
$$\text{Accuracy} = \frac{\text{TP} + \text{TN}}{\text{TP} + \text{TN} + \text{FP} + \text{FN}}$$

**ឧទាហរណ៍៖** ក្នុងទិន្នន័យធនាគារ $10,000$ ប្រតិបត្តិការ ដែលមាន Fraud តែ $100$ ករណី ($1\%$) ម៉ូដែលល្ងង់ដែលទស្សន៍ទាយថា `Normal (0)` គ្រប់ករណីទាំងអស់ នៅតែទទួលបាន **$\text{Accuracy} = 99.0\%$** ប៉ុន្តែវាចាប់ Fraud បាន **$0\%$**! ដូច្នេះលើ Imbalanced Data **ហាមវាយតម្លៃម៉ូដែលដោយ Accuracy តែមួយមុខជាដាច់ខាត**។

#### ២. Precision, Recall និង $F_1 / F_\beta$-Score

| រង្វាស់ | រូបមន្តគណិតវិទ្យា | សំណួរដែលវាឆ្លើយ | ពេលណាត្រូវផ្តោតអាទិភាពខ្ពស់បំផុត? |
| :--- | :---: | :--- | :--- |
| **Precision** | $\frac{\text{TP}}{\text{TP} + \text{FP}}$ | ក្នុងចំណោមអ្វីដែលម៉ូដែលប្រកាសថា Positive តើត្រូវពិតប៉ុន្មាន%? | ពេល **FP មានតម្លៃថ្លៃ** (ឧ. Spam Filter កុំឱ្យច្រឡំអ៊ីមែលសំខាន់, ការបិទគណនីអតិថិជនស្មោះត្រង់) |
| **Recall (Sensitivity / TPR)** | $\frac{\text{TP}}{\text{TP} + \text{FN}}$ | ក្នុងចំណោម Positive ពិតទាំងអស់ តើម៉ូដែលចាប់បានប៉ុន្មាន%? | ពេល **FN គ្រោះថ្នាក់ធ្ងន់ធ្ងរ** (ឧ. រកជំងឺមហារីក, ចាប់ Fraud ធំៗ, ប្រព័ន្ធសុវត្ថិភាព) |
| **$F_1$-Score** | $2 \cdot \frac{\text{Precision} \cdot \text{Recall}}{\text{Precision} + \text{Recall}}$ | មធ្យមភាគ Harmonic តុល្យភាពរវាង Precision និង Recall | ពេលចង់បានតុល្យភាពស្មើគ្នារវាង Precision និង Recall លើ Imbalanced Data |
| **$F_\beta$-Score** | $(1 + \beta^2) \cdot \frac{\text{Precision} \cdot \text{Recall}}{\beta^2 \cdot \text{Precision} + \text{Recall}}$ | មធ្យមភាគមានទម្ងន់ ($\beta > 1$ ផ្តោត Recall; $\beta < 1$ ផ្តោត Precision) | ឧ. $F_2$-Score ក្នុងវេជ្ជសាស្ត្រ/Fraud ផ្តល់ទម្ងន់លើ Recall ធំជាង Precision $2$ ដង |

#### ៣. ការគណនាមធ្យមភាគសម្រាប់ Multi-Class (Macro vs. Micro vs. Weighted)
* **Macro-Average F1៖** គណនា $F_1$ នៃថ្នាក់នីមួយៗ រួចយកមធ្យមភាគស្មើៗគ្នា ($\frac{1}{K}\sum_k F_{1,k}$) $\implies$ **ផ្តល់សារៈសំខាន់ស្មើគ្នាដល់ថ្នាក់កម្រ (Minority Classes)**!
* **Weighted-Average F1៖** គណនាមធ្យមភាគទម្ងន់តាមចំនួនគំរូ (Support) នៃថ្នាក់នីមួយៗ។
* **Micro-Average F1៖** បូកសរុប $\text{TP}, \text{FP}, \text{FN}$ ទូទាំងគ្រប់ថ្នាក់មុនគណនា (សម្រាប់ Single-Label Multi-Class, $\text{Micro-F1} = \text{Accuracy}$)។

---

### ២.៤ Threshold Tuning, ROC-AUC ធៀបនឹង PR-AUC និង Imbalanced Data

រង្វាស់ Precision, Recall និង $F_1$ អាស្រ័យលើការជ្រើសរើសកម្រិតសម្រេចចិត្ត $\tau$ (ឧ. $\tau = 0.5$)។ ដើម្បីវាយតម្លៃសមត្ថភាពបែងចែកថ្នាក់របស់ម៉ូដែល **ឆ្លងកាត់គ្រប់កម្រិត $\tau \in [0, 1]$** យើងប្រើ៖

1. **ROC Curve & ROC-AUC (Receiver Operating Characteristic)៖**
   * គូស **True Positive Rate ($\text{TPR} = \text{Recall}$)** ធៀបនឹង **False Positive Rate ($\text{FPR} = \frac{\text{FP}}{\text{FP} + \text{TN}}$)**។
   * **អត្ថន័យប្រូបាប៊ីលីតេនៃ ROC-AUC៖** ជាប្រូបាប៊ីលីតេដែលម៉ូដែលផ្តល់ពិន្ទុខ្ពស់ជាងដល់គំរូ Positive ចៃដន្យ $1$ ធៀបនឹងគំរូ Negative ចៃដន្យ $1$ ($0.5$ = ទស្សន៍ទាយចៃដន្យ, $1.0$ = ល្អឥតខ្ចោះ)។
   * **ដែនកំណត់លើទិន្នន័យ Extreme Imbalance (ឧ. $0.5\%$ Fraud)៖** ដោយសារ $\text{TN}$ មានចំនួនធំមហាសាល ទោះ $\text{FP}$ កើនឡើងច្រើន ក៏ $\text{FPR} = \frac{\text{FP}}{\text{FP} + \text{TN}}$ នៅតែតូចណាស់ ធ្វើឱ្យ **ROC-AUC មើលទៅខ្ពស់ជ្រុល ($> 0.95$) ទោះ Precision ទាបក៏ដោយ!**
2. **PR Curve & PR-AUC (`average_precision_score`) — ស្តង់ដារសម្រាប់ Imbalanced Data៖**
   * គូស **Precision** ធៀបនឹង **Recall** (មិនប្រើ $\text{TN}$ ឡើយ!) ដូច្នេះវាឆ្លុះបញ្ចាំងដោយស្មោះត្រង់ពីបញ្ហា False Positives លើថ្នាក់កម្រ។ (Random Baseline នៃ PR-AUC ស្មើនឹងអត្រាថ្នាក់ Positive ពិតប្រាកដ ឧ. $0.02$ មិនមែន $0.50$ ទេ!)។
3. **ការដោះស្រាយ Imbalanced Data ក្នុង Scikit-Learn៖**
   * ប្រើ **`class_weight="balanced"`** ដើម្បីដាក់ទម្ងន់ពិន័យច្រាសនឹងប្រេកង់ថ្នាក់៖ $w_k = \frac{N}{K \cdot N_k}$។
   * លៃតម្រូវ **Optimal Decision Threshold ($\tau^*$)** នៅលើ Validation Set ដើម្បីបង្កើន $F_1$ / $F_\beta$ ឬកាត់បន្ថយការចំណាយអាជីវកម្ម (Business Cost) ឱ្យទាបបំផុត។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Binary Logistic Regression, ការបកស្រាយ Odds Ratios ($e^{w_j}$) និងឥទ្ធិពលនៃ $C$

```python
import numpy as np
import pandas as pd
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import log_loss, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ១. បង្កើតទិន្នន័យការអនុម័តកម្ចី (Loan Default Prediction)
rng = np.random.default_rng(42)
N = 1_000
df = pd.DataFrame({
    "debt_to_income": rng.uniform(0.05, 0.85, size=N),
    "credit_score": rng.normal(660, 75, size=N),
    "years_employed": rng.uniform(0, 20, size=N),
    "noise_feature": rng.standard_normal(N),
})
logits = 4.5 * df["debt_to_income"] - 0.015 * df["credit_score"] - 0.08 * df["years_employed"] + 8.0
y = (rng.random(N) < 1.0 / (1.0 + np.exp(-logits))).astype(int)

X_tr, X_te, y_tr, y_te = train_test_split(df, y, test_size=0.25, stratify=y, random_state=42)

# ២. ហ្វឹកហាត់ Leak-Free Pipeline (StandardScaler + LogisticRegression)
pipe = Pipeline([
    ("scaler", StandardScaler()),
    ("clf", LogisticRegression(C=1.0, random_state=42)),
])
pipe.fit(X_tr, y_tr)

# ៣. បកស្រាយមេគុណ Standardized Coefficients និង Odds Ratios (exp(w_j))
coefs = pipe.named_steps["clf"].coef_[0]
print("=== ១. Logistic Regression Coefficients & Odds Ratios (Per +1 Std Increase) ===")
for feat, w in zip(df.columns, coefs):
    print(f"  {feat:16} | w = {w:+.4f} | Odds Ratio exp(w) = {np.exp(w):.3f}x")

# ៤. ពិសោធន៍ឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រ C (= 1 / lambda)
print("\n=== ២. Effect of Inverse Regularization Parameter C ===")
for c_val in [0.005, 0.1, 1.0, 100.0]:
    m = Pipeline([("sc", StandardScaler()), ("clf", LogisticRegression(C=c_val, random_state=42))]).fit(X_tr, y_tr)
    p_te = m.predict_proba(X_te)[:, 1]
    w_norm = float(np.linalg.norm(m.named_steps["clf"].coef_))
    print(f"  C={c_val:6.3f} | Test ROC-AUC: {roc_auc_score(y_te, p_te):.4f} | LogLoss: {log_loss(y_te, p_te):.4f} | ||w||_2: {w_norm:.3f}")
```

---

### ៣.២ Multi-Class Softmax Regression និង `classification_report` (Macro vs. Weighted F1)

```python
from sklearn.datasets import load_wine
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import classification_report, confusion_matrix
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ប្រើសំណុំទិន្នន័យ 3 ថ្នាក់ (Wine Classification)
data = load_wine()
X_tr, X_te, y_tr, y_te = train_test_split(
    data.data, data.target, test_size=0.30, stratify=data.target, random_state=42
)

softmax_pipe = Pipeline([
    ("scaler", StandardScaler()),
    ("clf", LogisticRegression(C=1.0, max_iter=500, random_state=42)),
])
softmax_pipe.fit(X_tr, y_tr)
y_pred = softmax_pipe.predict(X_te)
probs = softmax_pipe.predict_proba(X_te)

print("=== Multi-Class Softmax Classification Report ===")
print(classification_report(y_te, y_pred, target_names=data.target_names))
print("Confusion Matrix:\n", confusion_matrix(y_te, y_pred))
print(f"Check Softmax Row Sums == 1.0: {np.allclose(probs.sum(axis=1), 1.0)}")
```

---

### ៣.៣ Imbalanced Fraud Detection: Accuracy Paradox, PR-AUC និង Optimal Threshold Tuning

```python
import numpy as np
from sklearn.datasets import make_classification
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import (
    accuracy_score,
    average_precision_score,
    f1_score,
    precision_recall_curve,
    precision_score,
    recall_score,
    roc_auc_score,
)
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ១. បង្កើតទិន្នន័យ Imbalanced ធ្ងន់ធ្ងរ (97% Normal, 3% Fraud)
X, y = make_classification(
    n_samples=6_000, n_features=12, n_informative=6, n_redundant=2,
    weights=[0.97, 0.03], flip_y=0.01, random_state=42,
)
X_tr, X_temp, y_tr, y_temp = train_test_split(X, y, test_size=0.40, stratify=y, random_state=42)
X_val, X_te, y_val, y_te = train_test_split(X_temp, y_temp, test_size=0.50, stratify=y_temp, random_state=42)

# ២. ប្រៀបធៀប Standard vs Balanced Class Weight
clf_std = Pipeline([("sc", StandardScaler()), ("lr", LogisticRegression(random_state=42))]).fit(X_tr, y_tr)
clf_bal = Pipeline([("sc", StandardScaler()), ("lr", LogisticRegression(class_weight="balanced", random_state=42))]).fit(X_tr, y_tr)

# ៣. ស្វែងរក Optimal Threshold tau* លើ Validation Set (ដើម្បីកុំឱ្យ Leak ចូល Test Set!)
val_probs = clf_std.predict_proba(X_val)[:, 1]
precs, recs, thresholds = precision_recall_curve(y_val, val_probs)
f1_scores = 2.0 * (precs[:-1] * recs[:-1]) / (precs[:-1] + recs[:-1] + 1e-12)
best_idx = int(np.argmax(f1_scores))
best_tau = float(thresholds[best_idx])

# ៤. វាយតម្លៃលើ Hold-out Test Set (ប្រៀបធៀប Dummy All-Zero, Default 0.5, Balanced 0.5 និង Tuned tau*)
te_probs_std = clf_std.predict_proba(X_te)[:, 1]
te_probs_bal = clf_bal.predict_proba(X_te)[:, 1]

print(f"=== Imbalanced Fraud Detection (Test Fraud Rate: {y_te.mean()*100:.2f}%) ===")
print(f"Standard Model -> ROC-AUC: {roc_auc_score(y_te, te_probs_std):.4f} | PR-AUC: {average_precision_score(y_te, te_probs_std):.4f}")
print(f"Balanced Model -> ROC-AUC: {roc_auc_score(y_te, te_probs_bal):.4f} | PR-AUC: {average_precision_score(y_te, te_probs_bal):.4f}\n")

strategies = [
    ("Dummy (All Normal)", np.zeros_like(y_te)),
    ("Standard (tau=0.50)", (te_probs_std >= 0.50).astype(int)),
    ("Balanced (tau=0.50)", (te_probs_bal >= 0.50).astype(int)),
    (f"Tuned (tau*={best_tau:.2f})", (te_probs_std >= best_tau).astype(int)),
]
print(f"{'Strategy':22} | {'Acc':>6} | {'Prec':>6} | {'Recall':>6} | {'F1':>6}")
print("-" * 58)
for name, preds in strategies:
    print(
        f"{name:22} | {accuracy_score(y_te, preds):6.3f} | "
        f"{precision_score(y_te, preds, zero_division=0):6.3f} | "
        f"{recall_score(y_te, preds, zero_division=0):6.3f} | "
        f"{f1_score(y_te, preds, zero_division=0):6.3f}"
    )
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Binary Logistic Regression** ប្រើអនុគមន៍ Sigmoid ដើម្បីទស្សន៍ទាយប្រូបាប៊ីលីតេ ដោយបង្រួម **Binary Cross-Entropy** (Strictly Convex) ហើយមេគុណ $e^{w_j}$ បកស្រាយជា **Odds Ratio**។ ក្នុង Scikit-Learn ត្រូវចងចាំថា **$C = \frac{1}{\lambda}$** ($C$ តូច = Regularization ខ្លាំង)។
* **Softmax Regression** ពង្រីក Logistic Regression ទៅជាពហុថ្នាក់ ($K \ge 3$) ដោយផ្តល់របាយប្រូបាប៊ីលីតេដែលផលបូកស្មើ $1$។
* លើ **Imbalanced Data** ត្រូវជៀសវាង **Accuracy Paradox** ដោយប្រើ **Precision, Recall, $F_1$/$F_\beta$, Macro-F1** និង **PR-AUC (`average_precision_score`)** ជំនួសឱ្យ Accuracy ឬ ROC-AUC តែមួយមុខ។
* ការលៃតម្រូវ **Optimal Decision Threshold ($\tau^*$)** ត្រូវធ្វើ **តែលើ Validation Set** ប៉ុណ្ណោះ មុននឹងយកទៅវាយតម្លៃលើ Hold-out Test Set ដើម្បីការពារ Data Leakage។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ក្នុងម៉ូដែល Logistic Regression ព្យាករណ៍ហានិភ័យជំងឺបេះដូង មេគុណនៃលក្ខណៈពិសេស `is_smoker` គឺ $w_{\text{smoker}} = 1.10$ ($e^{1.10} \approx 3.00$)។ ចូរបកស្រាយអត្ថន័យនៃតួលេខ $3.00$ នេះជាភាសាធម្មតាឱ្យអ្នកគ្រប់គ្រងមន្ទីរពេទ្យយល់។
2. តារាងភ័ន្តច្រឡំ (Confusion Matrix) នៃម៉ូដែលចាប់ Fraud លើ Test Set ចំនួន $1,000$ ប្រតិបត្តិការ មានលទ្ធផល៖ $\text{TN} = 950, \; \text{FP} = 10, \; \text{FN} = 10, \; \text{TP} = 30$។ ចូរគណនាដោយដៃនូវ **Accuracy**, **Precision**, **Recall** និង **$F_1$-Score**។
3. ហេតុអ្វីបានជាលើសំណុំទិន្នន័យដែលមានថ្នាក់ Positive ត្រឹម $0.5\%$ (Extreme Imbalance) រង្វាស់ **PR-AUC** ផ្តល់រូបភាពស្មោះត្រង់ជាង **ROC-AUC**? តើតម្លៃ Baseline នៃម៉ូដែលទស្សន៍ទាយចៃដន្យសម្រាប់ ROC-AUC និង PR-AUC ស្មើប៉ុន្មាន?
4. ហេតុអ្វីបានជាវិស្វករ **មិនត្រូវ** ស្វែងរក Optimal Decision Threshold $\tau^*$ ដោយផ្ទាល់នៅលើ **Test Set**?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (បញ្ជូន Hard Predictions ចូល `roc_auc_score` ជំនួសឱ្យ Probabilities!)៖** និស្សិតម្នាក់គណនា ROC-AUC ដោយប្រើ `model.predict(X_test)` (លេខ `0` និង `1`) ជំនួសឱ្យ `model.predict_proba(X_test)[:, 1]` ធ្វើឱ្យពិន្ទុ ROC-AUC ធ្លាក់ចុះខុសពីការពិតខ្លាំង៖

```python
from sklearn.metrics import roc_auc_score

y_pred_hard = clf.predict(X_test)              # កំហុសនៅត្រង់នេះ!
auc_wrong = roc_auc_score(y_test, y_pred_hard)
```

* **សំណួរ៖** ហេតុអ្វីបានជាការបញ្ជូន Hard Labels (`0/1`) ចូល `roc_auc_score` ផ្តល់តម្លៃខុសពី ROC-AUC ពិតប្រាកដ? ចូរសរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (ច្រឡំទិសដៅនៃប៉ារ៉ាម៉ែត្រ `C` ក្នុង `LogisticRegression`)៖** វិស្វករម្នាក់សង្កេតឃើញថា `LogisticRegression(C=1.0)` កំពុង **Overfit** ខ្លាំង (Train AUC $= 0.99$, Val AUC $= 0.76$)។ ដើម្បីបង្កើន Regularization គាត់បានប្តូរទៅ `LogisticRegression(C=100.0)` ប៉ុន្តែ Overfitting បែរជាកាន់តែធ្ងន់ធ្ងរឡើង!
* **សំណួរ៖** ហេតុអ្វីបានជាការបង្កើន `C` ពី `1.0` ទៅ `100.0` ធ្វើឱ្យ Overfitting កាន់តែធ្ងន់ធ្ងរ? តើគាត់គួរផ្លាស់ប្តូរ `C` ទៅទិសដៅណាវិញ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Business-Cost Optimal Threshold Tuning សម្រាប់ Fraud Detection)៖**
   * ប្រើទិន្នន័យ និងម៉ូដែល `clf_std` ពីផ្នែក ៣.៣ (`X_val, y_val` និង `X_te, y_te`)។
   * ឧបមាថាក្នុងអាជីវកម្មធនាគារ៖
     * ការខកខានចាប់ Fraud $1$ ករណី (**False Negative — FN**) ខាតបង់ប្រាក់ **$\$500$**។
     * ការប្រកាសអាសន្នខុស $1$ ករណី (**False Positive — FP**) ចំណាយថ្លៃបុគ្គលិកទូរស័ព្ទផ្ទៀងផ្ទាត់ **$\$25$**។
   * សរសេរកូដស្វែងរក Threshold $\tau^* \in [0.01, 0.95]$ លើ **Validation Set** ដែលធ្វើឱ្យ **Total Business Cost $= 500 \cdot \text{FN} + 25 \cdot \text{FP}$** ទាបបំផុត រួចប្រៀបធៀបការខាតបង់សរុបលើ **Test Set** រវាង $\tau = 0.50$ និង $\tau^*$!
2. **លំហាត់ទី ២ (ប្រៀបធៀប $L_1$ vs $L_2$ Logistic Regression លើទិន្នន័យ High-Dimensional)៖**
   * បង្កើតទិន្នន័យ Binary Classification ដែលមាន $N = 600$ គំរូ និង $d = 40$ Features ប៉ុន្តែមានតែ $5$ Informative Features (`make_classification(n_features=40, n_informative=5, n_redundant=0, ...)`).
   * ប្រៀបធៀប **Test ROC-AUC** និង **ចំនួន Non-Zero Weights** រវាង `LogisticRegression(penalty="l2", C=0.2)` និង `LogisticRegression(penalty="l1", solver="liblinear", C=0.2)` (ក្នុង `Pipeline` ជាមួយ `StandardScaler`)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **ការបកស្រាយ Odds Ratio ($e^{1.10} \approx 3.00$)៖** ដោយរក្សាកត្តាផ្សេងៗទៀត (អាយុ ទម្ងន់ សម្ពាធឈាម) ឱ្យដូចគ្នា អ្នកជក់បារីមាន **Odds (សមាមាត្រឱកាស) នៃការកើតជំងឺបេះដូងខ្ពស់ជាងអ្នកមិនជក់បារីប្រហែល $3$ ដង**។
2. គណនាពី $\text{TN} = 950, \text{FP} = 10, \text{FN} = 10, \text{TP} = 30$៖
   * $\text{Accuracy} = \frac{30 + 950}{1000} = 0.980$ ($98.0\%$)
   * $\text{Precision} = \frac{30}{30 + 10} = 0.750$ ($75.0\%$)
   * $\text{Recall} = \frac{30}{30 + 10} = 0.750$ ($75.0\%$)
   * $F_1 = 2 \cdot \frac{0.75 \times 0.75}{0.75 + 0.75} = 0.750$ ($75.0\%$)
3. ក្នុង ROC-AUC អ័ក្ស X គឺ $\text{FPR} = \frac{\text{FP}}{\text{FP} + \text{TN}}$។ ដោយសារ $\text{TN}$ ធំមហាសាល ($99.5\%$) ទោះមាន False Positives រាប់រយករណីក៏ $\text{FPR}$ នៅតែជិត $0$ ធ្វើឱ្យ ROC-AUC ខ្ពស់ក្លែងក្លាយ។ ចំណែក **PR-AUC** ប្រើ Precision និង Recall ដែលមិនរាប់ $\text{TN}$ ឡើយ ដូច្នេះវាចាប់បង្ហាញបញ្ហា False Positives ភ្លាមៗ។ Baseline នៃម៉ូដែលចៃដន្យ៖ **ROC-AUC $= 0.50$**, ចំណែក **PR-AUC $= 0.005$** (ស្មើនឹងអត្រាថ្នាក់ Positive $0.5\%$)។
4. ការស្វែងរក $\tau^*$ លើ Test Set គឺជា **Hyperparameter / Threshold Leakage** (Overfitting ទៅលើ Test Set) ដែលធ្វើឱ្យការវាយតម្លៃសមត្ថភាព Generalization លម្អៀងខ្ពស់ខុសពីការពិត។ ត្រូវរក $\tau^*$ លើ Validation Set (ឬ Out-of-Fold CV predictions) ហើយយក $\tau^*$ នោះមកវាយតម្លៃតែម្តងគត់លើ Test Set។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** ROC Curve ត្រូវការ **Continuous Probability Scores** ដើម្បីគណនា $(\text{FPR}, \text{TPR})$ ឆ្លងកាត់គ្រប់ Thresholds $\tau \in [0, 1]$។ ការបញ្ជូន Hard Labels (`0/1`) បង្កើតបានត្រឹម $1$ ចំណុចប៉ុណ្ណោះលើក្រាហ្វ ROC (មិនមែនខ្សែកោងពេញលេញទេ)។
   * **កូដកែសម្រួល៖** `y_scores = clf.predict_proba(X_test)[:, 1]; auc_correct = roc_auc_score(y_test, y_scores)` (ឬប្រើ `clf.decision_function(X_test)`)។
2. **ករណីទី ២៖** ក្នុង Scikit-Learn `C` គឺជា **Inverse Regularization Strength ($C = 1 / \lambda$)**។ ការបង្កើន `C` ពី `1.0` ទៅ `100.0` បាន **បន្ថយ** ការពិន័យ Regularization ចំនួន $100$ ដង ធ្វើឱ្យម៉ូដែល Overfit កាន់តែខ្លាំង! ដើម្បីបង្កើន Regularization ត្រូវ **បន្ថយ `C`** (ឧ. `C = 0.1` ឬ `C = 0.01`)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import make_classification
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import confusion_matrix, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Business-Cost Optimal Threshold Tuning ---
X, y = make_classification(
    n_samples=6_000, n_features=12, n_informative=6, n_redundant=2,
    weights=[0.97, 0.03], flip_y=0.01, random_state=42,
)
X_tr, X_temp, y_tr, y_temp = train_test_split(X, y, test_size=0.40, stratify=y, random_state=42)
X_val, X_te, y_val, y_te = train_test_split(X_temp, y_temp, test_size=0.50, stratify=y_temp, random_state=42)

clf = Pipeline([("sc", StandardScaler()), ("lr", LogisticRegression(random_state=42))]).fit(X_tr, y_tr)
val_probs = clf.predict_proba(X_val)[:, 1]
te_probs = clf.predict_proba(X_te)[:, 1]

def business_cost(y_true: np.ndarray, probs: np.ndarray, tau: float, fn_cost: float = 500.0, fp_cost: float = 25.0) -> float:
    preds = (probs >= tau).astype(int)
    tn, fp, fn, tp = confusion_matrix(y_true, preds).ravel()
    return float(fn_cost * fn + fp_cost * fp)

grid_taus = np.linspace(0.01, 0.95, 95)
val_costs = [business_cost(y_val, val_probs, float(t)) for t in grid_taus]
best_tau_cost = float(grid_taus[int(np.argmin(val_costs))])

cost_te_default = business_cost(y_te, te_probs, tau=0.50)
cost_te_optimal = business_cost(y_te, te_probs, tau=best_tau_cost)

print("=== Lab 1: Business-Cost Optimal Threshold Tuning (FN=$500, FP=$25) ===")
print(f"Optimal Threshold tau* (from Val) : {best_tau_cost:.2f}")
print(f"Test Total Cost at Default (0.50) : ${cost_te_default:,.0f}")
print(f"Test Total Cost at Optimal ({best_tau_cost:.2f}) : ${cost_te_optimal:,.0f} (សន្សំបាន ${cost_te_default - cost_te_optimal:,.0f}!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ L1 vs L2 Logistic Regression Feature Selection ---
X_hd, y_hd = make_classification(
    n_samples=600, n_features=40, n_informative=5, n_redundant=0,
    n_repeated=0, shuffle=False, random_state=42,
)
X_h_tr, X_h_te, y_h_tr, y_h_te = train_test_split(X_hd, y_hd, test_size=0.30, stratify=y_hd, random_state=42)

l2_pipe = Pipeline([("sc", StandardScaler()), ("lr", LogisticRegression(penalty="l2", C=0.2, random_state=42))]).fit(X_h_tr, y_h_tr)
l1_pipe = Pipeline([("sc", StandardScaler()), ("lr", LogisticRegression(penalty="l1", solver="liblinear", C=0.2, random_state=42))]).fit(X_h_tr, y_h_tr)

print("=== Lab 2: L2 vs L1 Logistic Regression (d=40, Only 5 True Features) ===")
for name, pipe in [("L2 (Ridge LogReg)", l2_pipe), ("L1 (Lasso LogReg)", l1_pipe)]:
    auc_val = roc_auc_score(y_h_te, pipe.predict_proba(X_h_te)[:, 1])
    non_zero = int(np.sum(np.abs(pipe.named_steps["lr"].coef_[0]) > 1e-4))
    print(f"  {name:18} | Test ROC-AUC: {auc_val:.4f} | Non-Zero Features: {non_zero:2d} / 40")
```