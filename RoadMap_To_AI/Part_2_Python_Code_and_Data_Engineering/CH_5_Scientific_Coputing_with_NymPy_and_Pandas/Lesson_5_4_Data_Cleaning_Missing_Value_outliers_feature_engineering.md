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

# ផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ (១០០ ម៉ោង)
## ជំពូកទី ៥៖ ការរៀបចំ និងវិស្វកម្មទិន្នន័យជាមួយ NumPy, Pandas និង Polars (៣៥ ម៉ោង)

### មេរៀនទី ៥.៤៖ ការសម្អាតទិន្នន័យ ការដោះស្រាយទិន្នន័យបាត់បង់ Outliers និង Feature Engineering សម្រាប់ Machine Learning
*(Data Cleaning, Handling Missing Values & Outliers, and Feature Engineering for Machine Learning)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, Pandas, **Scikit-Learn** (`Pipeline`, `ColumnTransformer`, `SimpleImputer`, `KNNImputer`, `RobustScaler`, `OneHotEncoder`, `TargetEncoder`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **វិភាគយន្តការនៃទិន្នន័យបាត់បង់ទាំង ៣ (MCAR, MAR, MNAR)** និងជ្រើសរើសយុទ្ធសាស្ត្របំពេញទិន្នន័យសមស្រប (Simple Imputation, Multivariate `KNNImputer` និង **Missingness Indicator Flags**) ដោយមិនបាត់បង់សញ្ញាព័ត៌មានសំខាន់ៗ។
2. **រកឃើញ និងដោះស្រាយតម្លៃចម្លែក (Outliers)** ដោយប្រើប្រាស់ **IQR (Tukey's Fences)**, **Modified Z-Score (MAD)**, **Winsorization / Capping (`np.clip`)** និងការបម្លែងមិនមែនលីនែអ៊ែរ (**`log1p`**, **Yeo-Johnson Power Transform**)។
3. **អនុវត្ត Feature Scaling និង Categorical/Cyclical Encoding ប្រកបដោយវិទ្យាសាស្ត្រ** រួមមាន `StandardScaler`, `MinMaxScaler`, `RobustScaler`, `OneHotEncoder`, `OrdinalEncoder`, **Smoothed `TargetEncoder`** និង **Cyclical Sin/Cos Encoding** សម្រាប់ទិន្នន័យពេលវេលា។
4. **កសាងបំពង់ Preprocessing កម្រិតផលិតកម្មដែលគ្មាន Data Leakage** ដោយប្រើប្រាស់ **`sklearn.pipeline.Pipeline`** និង **`ColumnTransformer`** (អនុវត្ត `.fit_transform()` តែលើ Training Set និង `.transform()` លើ Validation/Test Set)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងវិស្វកម្ម Machine Learning មានពាក្យស្លោកមាសមួយគឺ៖ **"Garbage In, Garbage Out (ទិន្នន័យមិនស្អាត លទ្ធផលម៉ូដែលក៏មិនល្អដែរ)"**។ ការស្រាវជ្រាវ និងការអនុវត្តជាក់ស្តែងក្នុងឧស្សាហកម្មបង្ហាញថា វិស្វករ AI ចំណាយពេល **$60\%$ ដល់ $80\%$** លើការសម្អាតទិន្នន័យ និង **Feature Engineering** ព្រោះ Features ដែលរចនាបានល្អលើម៉ូដែលសាមញ្ញ តែងតែឈ្នះម៉ូដែលស្មុគស្មាញដែលហ្វឹកហាត់លើទិន្នន័យឆៅ។

---

### ២.១ យន្តការនៃទិន្នន័យបាត់បង់ (Missing Data Mechanisms: MCAR, MAR, MNAR)

មុននឹងលុប ឬបំពេញតម្លៃ `NaN` / `None` វិស្វករត្រូវសួរសំណួរថា **"ហេតុអ្វីបានជាទិន្នន័យនេះបាត់បង់?"** តាមស្ថិតិរបស់ Donald Rubin ទិន្នន័យបាត់បង់ចែកជា $3$ ប្រភេទ៖

| យន្តការ | ឈ្មោះពេញ | អត្ថន័យ និងឧទាហរណ៍ជាក់ស្តែង | យុទ្ធសាស្ត្រដោះស្រាយល្អបំផុត |
| :--- | :--- | :--- | :--- |
| **MCAR** | Missing Completely at Random | ការបាត់បង់កើតឡើងដោយចៃដន្យសុទ្ធសាធ មិនអាស្រ័យលើអថេរណាទាំងអស់ (ឧ. Sensor ដាច់ភ្លើងចៃដន្យ) | អាចលុបជួរដេក (បើបាត់តិច $<5\%$) ឬបំពេញដោយ Median/Mean ដោយគ្មាន Bias |
| **MAR** | Missing at Random | ការបាត់បង់អាស្រ័យលើ **អថេរផ្សេងទៀតដែលយើងសង្កេតឃើញ** (ឧ. អតិថិជនវ័យក្មេងកម្របំពេញជួរឈរ `credit_history`) | ប្រើ **Group-wise Imputation** ឬ Multivariate Imputation (`KNNImputer` / `IterativeImputer`) |
| **MNAR** | Missing Not at Random | ការបាត់បង់អាស្រ័យលើ **តម្លៃដែលបាត់បង់នោះផ្ទាល់** (ឧ. អ្នកមានប្រាក់ចំណូលខ្ពស់ខ្លាំងមិនព្រមបំពេញ `income` ឬអ្នកជំងឺធ្ងន់មិនអាចមកធ្វើតេស្ត) | **ចាំបាច់ត្រូវបង្កើត Missingness Indicator (`is_missing = 1/0`)** បន្ថែមពីលើការបំពេញតម្លៃ (`add_indicator=True`)! |

> **គោលការណ៍សំខាន់សម្រាប់ MNAR៖** ការដែលទិន្នន័យមួយបាត់បង់ ខ្លួនវាផ្ទាល់គឺជា **សញ្ញាព័ត៌មានដ៏មានតម្លៃ (Informative Signal)**។ ប្រសិនបើអ្នកគ្រាន់តែបំពេញ `income` ដែលបាត់ដោយ Median ដោយមិនបន្ថែមជួរឈរ `income_was_missing` ទេ នោះម៉ូដែល AI នឹងបាត់បង់ព័ត៌មានដ៏សំខាន់នេះទាំងស្រុង!

---

### ២.២ ការរកឃើញ និងដោះស្រាយតម្លៃចម្លែក (Outlier Detection & Treatment)

**Outliers** គឺជាតម្លៃដែលឃ្លាតឆ្ងាយខុសប្រក្រតីពីទិន្នន័យភាគច្រើន។ ពួកវាអាចជា **(១) កំហុសបញ្ចូលទិន្នន័យ** (ឧ. អាយុ $= 250$ ឆ្នាំ $\to$ ត្រូវកែ ឬលុប) ឬ **(២) ព្រឹត្តិការណ៍ពិតប្រាកដតែកម្រ** (ឧ. ការក្លែងបន្លំធនាគារ ឬអតិថិជន VIP $\to$ **ហាមលុបចោលផ្តេសផ្តាស!**)។

#### ១. វិធីរកឃើញ Outliers ទាំង ៣ កម្រិត
1. **វិធាន IQR (Tukey's Fences — ធន់នឹង Skewness)៖** ក្រៅចន្លោះ $[Q_1 - 1.5\cdot\text{IQR}, \; Q_3 + 1.5\cdot\text{IQR}]$។
2. **Z-Score ស្តង់ដារ (សម្រាប់ទិន្នន័យ Gaussian)៖** $\vert Z_i \vert = \left\vert\frac{x_i - \bar{x}}{s}\right\vert > 3$ *(ដែនកំណត់៖ Outlier ធំខ្លាំងអាចទាញ $\bar{x}$ និង $s$ ឱ្យធំតាម រហូតលាក់បាំងខ្លួនឯងហៅថា Masking Effect)*។
3. **Modified Z-Score ដោយប្រើ MAD (Median Absolute Deviation — ធន់នឹង Outliers បំផុត)៖**
   $$\text{MAD} = \text{median}\big(\vert x_i - \text{median}(x) \vert\big), \qquad M_i = \frac{0.6745 \cdot (x_i - \text{median}(x))}{\text{MAD}}$$
   *(តម្លៃដែលមាន $\vert M_i \vert > 3.5$ ត្រូវបានចាត់ទុកជា Outlier ដោយមិនរងផលប៉ះពាល់ពី Masking Effect ឡើយ)*។

#### ២. យុទ្ធសាស្ត្រដោះស្រាយ Outliers ទាំង ៣
* **Trimming (ការលុបជួរដេក)៖** ប្រើតែពេលប្រាកដថាជាកំហុសទិន្នន័យ និងមានចំនួនតិចតួចបំផុត។
* **Winsorization / Capping (`np.clip`)៖** កាត់តម្រឹមតម្លៃលើសព្រំដែនឱ្យស្មើនឹងភាគរយទី $1\%$ និង $99\%$ (ឬ IQR Fences) ដើម្បីរក្សាចំនួនជួរដេកទិន្នន័យឱ្យនៅដដែល តែកាត់បន្ថយឥទ្ធិពលបំភ្លៃលើ Gradient Descent។
* **Non-Linear Transformation (`log1p` / Yeo-Johnson)៖** សម្រាប់ទិន្នន័យ Right-Skewed ខ្លាំង (ឧ. ប្រាក់ចំណូល ឬចំនួនចុច) ការប្រើ $x' = \ln(1 + x)$ (`np.log1p` សម្រាប់ $x \ge 0$) បង្រួមកន្ទុយវែងឱ្យក្លាយជារបាយជិត Gaussian ដោយធម្មជាតិ។

---

### ២.៣ Feature Scaling និង Numerical Transformations

ម៉ូដែល AI មិនមែនសុទ្ធតែត្រូវការ Feature Scaling ដូចគ្នាទេ៖
* **ម៉ូដែលដែលត្រូវការ Scaling ជាកំហិត (Scale-Sensitive)៖** ម៉ូដែលដែលប្រើ **Gradient Descent** ឬ **ចម្ងាយវ៉ិចទ័រ** — Linear/Logistic Regression (ជាពិសេស Ridge/Lasso), KNN, SVM, K-Means, PCA និង **Neural Networks**។
* **ម៉ូដែលដែលមិនអាស្រ័យលើខ្នាត (Scale-Invariant)៖** ម៉ូដែលផ្អែកលើដើមឈើ — **Decision Trees, Random Forest, XGBoost, LightGBM, CatBoost** *(ព្រោះការបំបែកដើមឈើពិនិត្យតែលំដាប់ $x < t$ មិនខ្វល់ពីខ្នាតទេ)*។

| ប្រភេទ Scaler | រូបមន្តគណិតវិទ្យា | ដែនតម្លៃលទ្ធផល | ភាពធន់នឹង Outliers | ពេលណាគួរប្រើ? |
| :--- | :---: | :---: | :---: | :--- |
| **`StandardScaler`** | $x' = \frac{x - \mu}{\sigma}$ | មធ្យម $0$, Std $1$ | ខ្សោយ | ទិន្នន័យជិត Gaussian (Linear Models, Neural Nets, PCA) |
| **`MinMaxScaler`** | $x' = \frac{x - x_{\min}}{x_{\max} - x_{\min}}$ | $[0, 1]$ | **ខ្សោយបំផុត** | រូបភាព (Pixels), ទិន្នន័យមានព្រំដែនច្បាស់ និងគ្មាន Outliers |
| **`RobustScaler`** | $x' = \frac{x - Q_2}{Q_3 - Q_1}$ | មេដ្យាន $0$, IQR $1$ | **ខ្ពស់បំផុត** | ទិន្នន័យតារាងដែលមាន Outliers ច្រើន (ហិរញ្ញវត្ថុ, លក់ដូរ) |
| **`PowerTransformer`** | Yeo-Johnson / Box-Cox | ជិត Gaussian $\mathcal{N}(0, 1)$ | ល្អ | ទិន្នន័យ Skewed ខ្លាំង (ទាំងតម្លៃវិជ្ជមាន និងអវិជ្ជមាន) |

---

### ២.៤ Categorical Encoding និង Domain / Cyclical Feature Engineering

ក្បួនដោះស្រាយ ML ភាគច្រើនទទួលតែតួលេខ ដូច្នេះទិន្នន័យប្រភេទ (Categorical Features) ត្រូវបម្លែងឱ្យត្រឹមត្រូវ៖

1. **One-Hot Encoding (`OneHotEncoder(handle_unknown="ignore")`)៖**
   * សមស្របសម្រាប់ **Nominal Categories** (គ្មានលំដាប់ ឧ. ពណ៌, ខេត្ត) ដែលមានចំនួនប្រភេទតិច (**Low Cardinality**, ឧ. $< 15$ ប្រភេទ)។
   * ត្រូវដាក់ `handle_unknown="ignore"` ជានិច្ច ដើម្បីកុំឱ្យប្រព័ន្ធ Production គាំងនៅពេលជួបប្រភេទថ្មីដែលមិនធ្លាប់មានក្នុង Training Set!
2. **Ordinal Encoding (`OrdinalEncoder`)៖**
   * សមស្របសម្រាប់ **Ordinal Categories** ដែលមានលំដាប់ច្បាស់លាស់ (ឧ. `"Low" -> 0`, `"Medium" -> 1`, `"High" -> 2`)។ ហាមប្រើលើ Nominal Data សម្រាប់ Linear Models ព្រោះវាបង្កើតលំដាប់ក្លែងក្លាយ ($0 < 1 < 2$)។
3. **Smoothed Target Encoding (`sklearn.preprocessing.TargetEncoder`)៖**
   * សមស្របសម្រាប់ **High Cardinality Categories** (ឧ. `zip_code` មាន $10,000$ តម្លៃ ដែល One-Hot នឹងបង្កើត $10,000$ ជួរឈរធ្វើឱ្យ Curse of Dimensionality)។
   * វាជំនួសប្រភេទ $c$ ដោយមធ្យមភាគនៃគោលដៅ $y$ ក្នុងប្រភេទនោះ ដោយមាន **Bayesian Smoothing** ដើម្បីការពារ Overfitting លើប្រភេទដែលមានគំរូតិច៖
     $$\hat{y}_c = \frac{n_c \cdot \bar{y}_c + m \cdot \bar{y}_{\text{global}}}{n_c + m}$$
   * **ការការពារ Target Leakage៖** `TargetEncoder` របស់ Scikit-Learn អនុវត្ត **Internal Cross-Fitting** ដោយស្វ័យប្រវត្តិក្នុង `.fit_transform()` ដើម្បីកុំឱ្យជួរដេកទី $i$ ប្រើតម្លៃ $y_i$ របស់ខ្លួនឯង!
4. **Cyclical Time Encoding ($\sin / \cos$)៖**
   * សម្រាប់ទិន្នន័យពេលវេលាដែលវិលជុំជាវដ្ត (ឧ. ម៉ោង $0$–$23$, ខែ $1$–$12$) ម៉ោង `23:00` និងម៉ោង `00:00` នៅជាប់គ្នាបំផុត ប៉ុន្តែជាលេខធម្មតា $\vert 23 - 0 \vert = 23$ (ឆ្ងាយជាងគេបំផុត!)។
   * ដំណោះស្រាយគណិតវិទ្យាគឺទម្លាក់វាលើរង្វង់ត្រីកោណមាត្រដែលមានខួប $T$ ($T = 24$ សម្រាប់ម៉ោង, $T = 12$ សម្រាប់ខែ)៖
     $$t_{\sin} = \sin\left(\frac{2\pi t}{T}\right), \qquad t_{\cos} = \cos\left(\frac{2\pi t}{T}\right)$$
   * តាមវិធីនេះ ចម្ងាយ Euclidean រវាងម៉ោង `23:00` និង `00:00` គឺដូចគ្នាបេះបិទនឹងចម្ងាយរវាង `01:00` និង `02:00`!

---

### ២.៥ ស្ថាបត្យកម្មបំពង់ Preprocessing គ្មាន Data Leakage (`ColumnTransformer` + `Pipeline`)

```
                    X_train (Raw Mixed Tabular Data)
                                   │
                    ┌──────────────┴──────────────┐
                    ▼                             ▼
        [Numerical Columns]             [Categorical Columns]
    1. SimpleImputer(median,            1. SimpleImputer("missing")
       add_indicator=True)              2. OneHotEncoder(
    2. RobustScaler()                      handle_unknown="ignore")
                    │                             │
                    └──────────────┬──────────────┘
                                   ▼
                      ColumnTransformer (hstack)
                                   │
                                   ▼
                    ML Estimator (e.g., LogisticRegression)
```

* នៅពេលហៅ `pipeline.fit(X_train, y_train)` គ្រប់ Imputers, Scalers និង Encoders រៀនស្ថិតិ **តែលើ `X_train` ប៉ុណ្ណោះ**។
* នៅពេលហៅ `pipeline.predict(X_test)` ឬក្នុង Cross-Validation (`cross_val_score`) វាអនុវត្ត **`.transform()`** ដោយប្រើស្ថិតិពី `X_train` ធានាថា **គ្មាន Data Leakage ១០០%**!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការរកឃើញ Outliers (IQR ធៀបនឹង Modified Z-Score MAD) និង Winsorization

```python
import numpy as np

# ទិន្នន័យតម្លៃបញ្ជាទិញដែលមាន Outliers ធ្ងន់ធ្ងរ (5000 និង 12000)
amounts = np.array([25, 30, 28, 35, 40, 32, 29, 31, 45, 38, 5000, 12000], dtype=np.float64)

# ១. ប្រៀបធៀប Standard Z-Score (រង Masking Effect!) vs Modified Z-Score (MAD)
z_scores = np.abs((amounts - np.mean(amounts)) / np.std(amounts, ddof=1))

median_val = np.median(amounts)
mad = np.median(np.abs(amounts - median_val))
mod_z_scores = np.abs(0.6745 * (amounts - median_val) / (mad + 1e-12))

print("=== ១. Standard Z-Score (>3) vs Modified Z-Score MAD (>3.5) ===")
print(f"Standard Z-Score Outliers : {amounts[z_scores > 3.0].tolist()}  (បរាជ័យចាប់ 5000 ដោយសារ Masking Effect!)")
print(f"Modified Z-Score Outliers : {amounts[mod_z_scores > 3.5].tolist()} (ចាប់បានត្រឹមត្រូវទាំង ២!)")

# ២. Winsorization (Capping) តាម IQR Fences និង Log1p Transformation
q1, q3 = np.percentile(amounts, [25, 75])
iqr = q3 - q1
lower, upper = q1 - 1.5 * iqr, q3 + 1.5 * iqr

capped = np.clip(amounts, lower, upper)
log_transformed = np.log1p(amounts)

print("\n=== ២. Winsorization (IQR Capping) & log1p ===")
print(f"IQR Bounds     : [{lower:.2f}, {upper:.2f}]")
print(f"Capped Max Val : {capped.max():.2f} (ពី 12000.00 -> {upper:.2f})")
print(f"log1p Range    : [{log_transformed.min():.2f}, {log_transformed.max():.2f}]")
```

---

### ៣.២ Cyclical Time Encoding ($\sin / \cos$) និង Smoothed Target Encoding

```python
import numpy as np
import pandas as pd
from sklearn.preprocessing import TargetEncoder

# ១. Cyclical Encoding សម្រាប់ម៉ោងក្នុងថ្ងៃ (T = 24)
hours = np.array([0, 1, 12, 23], dtype=np.float64)
hour_sin = np.sin(2.0 * np.pi * hours / 24.0)
hour_cos = np.cos(2.0 * np.pi * hours / 24.0)
coords = np.column_stack([hour_sin, hour_cos])

dist_23_to_0 = np.linalg.norm(coords[3] - coords[0])  # ចម្ងាយរវាង 23:00 និង 00:00
dist_0_to_1 = np.linalg.norm(coords[0] - coords[1])   # ចម្ងាយរវាង 00:00 និង 01:00
dist_0_to_12 = np.linalg.norm(coords[0] - coords[2])  # ចម្ងាយរវាង 00:00 និង 12:00

print("=== ១. Cyclical Time Encoding (24-Hour Clock) ===")
print(f"Distance(23:00, 00:00): {dist_23_to_0:.4f} == Distance(00:00, 01:00): {dist_0_to_1:.4f}")
print(f"Distance(00:00, 12:00): {dist_0_to_12:.4f} (ឆ្ងាយបំផុតលើរង្វង់ = អង្កត់ផ្ចិត 2.0!)\n")

# ២. Smoothed Target Encoding (ការពារ Target Leakage ដោយ Internal Cross-Fitting)
df_cat = pd.DataFrame({
    "district": ["Chamkar Mon", "Chamkar Mon", "Chamkar Mon", "Toul Kork", "Toul Kork", "Rare_Area"] * 3,
    "defaulted": [0, 0, 1, 1, 1, 1] * 3,
})
X_c = df_cat[["district"]]
y_c = df_cat["defaulted"]

te = TargetEncoder(target_type="binary", smooth="auto", cv=3, random_state=42)
encoded = te.fit_transform(X_c, y_c)

print("=== ២. Scikit-Learn TargetEncoder (High-Cardinality Safe Encoding) ===")
for dist_name, enc_val in zip(df_cat["district"][:6], encoded[:6, 0]):
    print(f"  District: {dist_name:12} -> Target Encoded Value: {enc_val:.4f}")
```

---

### ៣.៣ បំពង់ Preprocessing កម្រិតផលិតកម្មគ្មាន Data Leakage (`ColumnTransformer` + `Pipeline`)

```python
import numpy as np
import pandas as pd
from sklearn.compose import ColumnTransformer
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LogisticRegression
from sklearn.model_selection import cross_val_score, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import FunctionTransformer, OneHotEncoder, RobustScaler

# ១. បង្កើតទិន្នន័យតារាងចម្រុះមាន Missing Values (MNAR), Outliers និង Categorical
rng = np.random.default_rng(42)
N = 400
income = rng.lognormal(mean=7.5, sigma=0.8, size=N)
age = rng.integers(18, 65, size=N).astype(float)
city = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"], size=N)
hour = rng.integers(0, 24, size=N)

# បញ្ចូល Missing Values (MNAR: អ្នកមានចំណូលខ្ពស់ងាយបាត់តម្លៃ income)
income_missing_mask = (income > np.percentile(income, 80)) & (rng.random(N) < 0.5)
income[income_missing_mask] = np.nan
age[rng.random(N) < 0.08] = np.nan

# បង្កើតស្លាកគោលដៅ y (អាស្រ័យលើ income, city និងការដែល income បាត់បង់)
logits = (
    0.0005 * np.nan_to_num(income, nan=6000.0)
    + 1.2 * income_missing_mask.astype(float)
    - 0.03 * np.nan_to_num(age, nan=35.0)
    + np.where(city == "Phnom Penh", 0.5, -0.2)
    - 0.8
)
probs = 1.0 / (1.0 + np.exp(-logits))
y = (rng.random(N) < probs).astype(int)

X = pd.DataFrame({"income": income, "age": age, "city": city, "hour": hour})

# បំបែក Train / Test មុនពេលធ្វើ Preprocessing ណាមួយទាំងអស់!
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

# ២. រចនា Sub-Pipelines សម្រាប់ប្រភេទជួរឈរនីមួយៗ
# (ក) ជួរឈរលេខ Skewed (income): Impute + Missing Indicator + log1p + RobustScaler
skewed_num_pipe = Pipeline(steps=[
    ("imputer", SimpleImputer(strategy="median", add_indicator=True)),
    ("log1p", FunctionTransformer(np.log1p, validate=False)),
    ("scaler", RobustScaler()),
])

# (ខ) ជួរឈរលេខធម្មតា (age): Impute + RobustScaler
standard_num_pipe = Pipeline(steps=[
    ("imputer", SimpleImputer(strategy="median")),
    ("scaler", RobustScaler()),
])

# (គ) ជួរឈរប្រភេទ (city): Impute + OneHotEncoder (handle_unknown="ignore")
cat_pipe = Pipeline(steps=[
    ("imputer", SimpleImputer(strategy="constant", fill_value="Unknown")),
    ("ohe", OneHotEncoder(handle_unknown="ignore", sparse_output=False)),
])

# (ឃ) ជួរឈរពេលវេលាវដ្ត (hour): បម្លែងជា [sin, cos]
def encode_cyclical_hour(arr: np.ndarray) -> np.ndarray:
    h = np.asarray(arr, dtype=np.float64)
    return np.hstack([np.sin(2 * np.pi * h / 24.0), np.cos(2 * np.pi * h / 24.0)])

cyclical_pipe = FunctionTransformer(encode_cyclical_hour, validate=False)

# ៣. ផ្គុំគ្រប់ Sub-Pipelines ចូលក្នុង ColumnTransformer + Model តែមួយ
preprocessor = ColumnTransformer(
    transformers=[
        ("skew_num", skewed_num_pipe, ["income"]),
        ("std_num", standard_num_pipe, ["age"]),
        ("cat", cat_pipe, ["city"]),
        ("cyc_hour", cyclical_pipe, ["hour"]),
    ],
    remainder="drop",
)

full_pipeline = Pipeline(steps=[
    ("preprocess", preprocessor),
    ("classifier", LogisticRegression(max_iter=500, random_state=42)),
])

# ៤. វាយតម្លៃដោយ 5-Fold Cross-Validation (គ្មាន Data Leakage ១០០%!)
cv_scores = cross_val_score(full_pipeline, X_train, y_train, cv=5, scoring="roc_auc")
full_pipeline.fit(X_train, y_train)
test_acc = full_pipeline.score(X_test, y_test)

# សាកល្បងទស្សន៍ទាយលើទិន្នន័យថ្មីដែលមានខេត្តថ្មី ("Takeo") និង Missing income -> មិនគាំង!
new_sample = pd.DataFrame({"income": [np.nan], "age": [29.0], "city": ["Takeo"], "hour": [23]})
pred_prob = full_pipeline.predict_proba(new_sample)[0, 1]

print("=== Production Leak-Free Pipeline Results ===")
print(f"5-Fold CV ROC-AUC   : {cv_scores.mean():.4f} +/- {cv_scores.std():.4f}")
print(f"Hold-out Test Acc   : {test_acc * 100:.2f}%")
print(f"Unseen Category Test: P(y=1 | city='Takeo', income=NaN) = {pred_prob:.4f} (No Crash!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **ទិន្នន័យបាត់បង់ (MCAR, MAR, MNAR)៖** មិនត្រូវលុប ឬបំពេញដោយ Mean ដោយគ្មានការវិភាគឡើយ។ សម្រាប់ទិន្នន័យ **MNAR** ត្រូវបន្ថែម **Missingness Indicator (`add_indicator=True`)** ដើម្បីរក្សាសញ្ញាព័ត៌មាន។
* **Outliers៖** ប្រើ **IQR** ឬ **Modified Z-Score (MAD)** ដើម្បីគេចពី Masking Effect ហើយជ្រើសរើស **Winsorization (`np.clip`)** ឬ **`log1p` / `RobustScaler`** ជំនួសការលុបជួរដេកពិតប្រាកដចោល។
* **Feature Scaling & Encoding៖** ម៉ូដែល Gradient/Distance ត្រូវការ Scaling (ប្រើ `RobustScaler` ពេលមាន Outliers), `OneHotEncoder(handle_unknown="ignore")` សម្រាប់ Low-Cardinality, `TargetEncoder` សម្រាប់ High-Cardinality និង **$\sin / \cos$ Encoding** សម្រាប់ទិន្នន័យពេលវេលាវដ្ត។
* **Leak-Free Pipelines៖** ត្រូវវេចខ្ចប់គ្រប់ជំហាន Preprocessing ទាំងអស់ចូលក្នុង **`ColumnTransformer` + `Pipeline`** ជានិច្ច ដើម្បីធានាថាក្នុង Cross-Validation និង Production គ្មាន Data Leakage ឡើយ។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង **MCAR**, **MAR** និង **MNAR**។ ឧបមាថាក្នុងតារាងទិន្នន័យកម្ចីធនាគារ អ្នកស្នើសុំកម្ចីដែលមានបំណុលច្រើនច្រើនតែទុកជួរឈរ `existing_debt` ឱ្យនៅទទេ (`NaN`)។ តើនេះជាយន្តការប្រភេទណា ហើយហេតុអ្វីយើងគួរកំណត់ `add_indicator=True` ក្នុង `SimpleImputer`?
2. ហេតុអ្វីបានជាការប្រើ **`MinMaxScaler`** លើជួរឈរដែលមាន Outlier ធំខ្លាំងតែ $1$ តម្លៃ (ឧ. $999$ តម្លៃនៅចន្លោះ $[10, 50]$ និង $1$ តម្លៃស្មើ $100,000$) បំផ្លាញគុណភាព Feature នោះ? តើ Scaler ណាដែលដោះស្រាយបញ្ហានេះបានល្អជាង?
3. ក្នុងការរៀបចំទិន្នន័យសម្រាប់ម៉ូដែល **XGBoost / Random Forest** ធៀបនឹង **Neural Network / KNN** តើមួយណាត្រូវការ `StandardScaler` ជាកំហិត និងមួយណាមិនអាស្រ័យលើខ្នាត? ពន្យល់មូលហេតុ។
4. ហេតុអ្វីបានជាយើងមិនគួរប្រើ `OrdinalEncoder` លើជួរឈរ `province` (`Phnom Penh=0, Siem Reap=1, Battambang=2`) សម្រាប់ម៉ូដែល **Linear Regression**? ហើយប្រសិនបើជួរឈរ `product_sku` មាន $5,000$ តម្លៃខុសគ្នា ហេតុអ្វីមិនគួរប្រើ `OneHotEncoder`? តើគួរប្រើអ្វីជំនួស?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Data Leakage ធ្ងន់ធ្ងរក្នុង Cross-Validation)៖** និស្សិតម្នាក់អនុវត្ត Imputation និង Scaling លើ `X` ទាំងមូល មុននឹងបញ្ជូនទៅក្នុង `cross_val_score` ធ្វើឱ្យពិន្ទុ CV ខ្ពស់ខុសពីការពិត ប៉ុន្តែពេលដាក់ប្រើលើទិន្នន័យថ្មីពិតប្រាកដ ភាពត្រឹមត្រូវធ្លាក់ចុះខ្លាំង៖

```python
from sklearn.impute import SimpleImputer
from sklearn.preprocessing import StandardScaler
from sklearn.linear_model import LogisticRegression
from sklearn.model_selection import cross_val_score

# កំហុសធ្ងន់ធ្ងរ៖ fit_transform លើ X ទាំងមូលមុនបំបែក CV Folds!
X_imp = SimpleImputer(strategy="median").fit_transform(X)
X_scaled = StandardScaler().fit_transform(X_imp)
scores = cross_val_score(LogisticRegression(), X_scaled, y, cv=5)
```

* **សំណួរ៖** ពន្យល់ពីមូលហេតុដែលកូដនេះបង្ក Data Leakage ចូលទៅក្នុង Validation Folds ទាំង $5$ ហើយចូរសរសេរកូដកែសម្រួលដោយប្រើ `Pipeline`។

**ករណីទី ២ (`ValueError: Found unknown categories` ក្នុង Production)៖** ម៉ូដែលដែលបានហ្វឹកហាត់រួចលើខេត្ត `["Phnom Penh", "Siem Reap"]` ត្រូវបានដាក់ឱ្យដំណើរការក្នុង API ប៉ុន្តែពេលមានអតិថិជនថ្មីមកពីខេត្ត `"Kampot"` ប្រព័ន្ធគាំងភ្លាមៗ៖

```python
import pandas as pd
from sklearn.preprocessing import OneHotEncoder

ohe = OneHotEncoder(sparse_output=False)
ohe.fit(pd.DataFrame({"city": ["Phnom Penh", "Siem Reap"]}))

# ទិន្នន័យថ្មីក្នុង Production មានខេត្ត "Kampot" ដែលមិនធ្លាប់ឃើញពេល fit!
ohe.transform(pd.DataFrame({"city": ["Kampot"]}))
# ValueError: Found unknown categories ['Kampot'] in column 0 during transform
```

* **សំណួរ៖** តើត្រូវបន្ថែមប៉ារ៉ាម៉ែត្រអ្វីក្នុង `OneHotEncoder(...)` ដើម្បីការពារកុំឱ្យ API គាំង ហើយតើវ៉ិចទ័រលទ្ធផលសម្រាប់ `"Kampot"` នឹងមានតម្លៃអ្វី?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការកសាង Custom Outlier Capper Transformer សម្រាប់ Scikit-Learn Pipeline)៖**
   * សរសេរថ្នាក់ `IQRClipper(BaseEstimator, TransformerMixin)` (ពី `sklearn.base`) ដែលមាន Methods៖
     * `fit(self, X, y=None)`៖ គណនាព្រំដែន `lower_` ($Q_1 - 1.5\cdot\text{IQR}$) និង `upper_` ($Q_3 + 1.5\cdot\text{IQR}$) តាមជួរឈរនីមួយៗ **តែលើ `X` នៃ Training Set ប៉ុណ្ណោះ**។
     * `transform(self, X)`៖ ប្រើ `np.clip(X, self.lower_, self.upper_)`។
   * ដាក់ `IQRClipper()` ចូលក្នុង `Pipeline` រួមជាមួយ `StandardScaler()` ហើយផ្ទៀងផ្ទាត់ថាព្រំដែនពី Training Set ត្រូវបានអនុវត្តត្រឹមត្រូវលើ Test Set ដោយគ្មាន Data Leakage។
2. **លំហាត់ទី ២ (ការប្រៀបធៀប Imputers: `SimpleImputer` ធៀបនឹង `KNNImputer` លើទិន្នន័យ MAR)៖**
   * បង្កើតទិន្នន័យ $200$ គំរូដែលមាន $2$ ជួរឈរទាក់ទងគ្នាខ្លាំង ($x_1 \sim \mathcal{U}(0, 100)$, $x_2 = 2.5 x_1 + \epsilon$ ដោយ $\epsilon \sim \mathcal{N}(0, 3^2)$)។
   * លុបតម្លៃ $x_2$ ចំនួន $20\%$ ដោយចៃដន្យ (រក្សាទុកតម្លៃពិត `true_vals` ដើម្បីវាស់កំហុស)។
   * ប្រៀបធៀបកំហុស **MAE (Mean Absolute Error)** នៃការបំពេញទិន្នន័យបាត់បង់រវាង `SimpleImputer(strategy="median")` និង `KNNImputer(n_neighbors=5)` រួចសន្និដ្ឋានពីលទ្ធផល។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **MCAR** (បាត់ចៃដន្យសុទ្ធ), **MAR** (បាត់អាស្រ័យលើអថេរផ្សេងដែលដឹង), **MNAR** (បាត់អាស្រ័យលើតម្លៃដែលបាត់នោះផ្ទាល់)។ ការដែលអ្នកមានបំណុលច្រើនទុក `existing_debt` ឱ្យទទេគឺជា **MNAR**។ ការដាក់ `add_indicator=True` បង្កើតជួរឈរ Binary (`1` បើបាត់, `0` បើមាន) ដែលជួយឱ្យម៉ូដែល AI ដឹងថាករណីនោះមានហានិភ័យបំណុលខ្ពស់ ជំនួសឱ្យការច្រឡំថាពួកគេមានបំណុលស្មើ Median ដូចមនុស្សធម្មតា។
2. ក្នុង `MinMaxScaler` ($x' = \frac{x - 10}{100000 - 10}$), តម្លៃធម្មតាទាំង $999$ ក្នុង $[10, 50]$ នឹងត្រូវបង្ហាប់ចូលក្នុងចន្លោះដ៏តូចចង្អៀត $[0.0000, \; 0.0004]$ ធ្វើឱ្យបាត់បង់ភាពខុសគ្នារវាងគំរូធម្មតាស្ទើរទាំងស្រុង! ត្រូវប្រើ **`RobustScaler`** (ផ្អែកលើ Median និង IQR) ឬធ្វើ **Winsorization** ជាមុន។
3. **Neural Network / KNN** ត្រូវការ Scaling ជាកំហិត ព្រោះ KNN ប្រើចម្ងាយ Euclidean (ជួរឈរខ្នាតធំគ្របដណ្តប់ជួរឈរខ្នាតតូច) និង Neural Network ប្រើ Gradient Descent (ខ្នាតខុសគ្នាធ្វើឱ្យផ្ទៃកំហុស Ill-Conditioned)។ ចំណែក **XGBoost / Random Forest** មិនអាស្រ័យលើខ្នាតទេ ព្រោះវាបំបែកដើមឈើតាមលំដាប់ប្រៀបធៀប ($x_j \le \text{threshold}$) ដែលមិនផ្លាស់ប្តូរក្រោមការគុណ ឬបូកលេខវិជ្ជមានឡើយ។
4. `OrdinalEncoder` លើ `province` បង្ខំឱ្យ Linear Regression សន្មតថា `Battambang (2) = 2 * Siem Reap (1)` ដែលគ្មានន័យឡើយ។ សម្រាប់ `product_sku` ($5,000$ តម្លៃ), `OneHotEncoder` បង្កើតម៉ាទ្រីស Sparse ទំហំ $5,000$ ជួរឈរ (ស៊ី RAM, យឺត និងងាយ Overfit) ដូច្នេះគួរប្រើ **Smoothed `TargetEncoder`** (ឬ Frequency Encoding / Entity Embeddings ក្នុង Deep Learning) ជំនួសវិញ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (CV Data Leakage)៖** ការហៅ `fit_transform(X)` មុន `cross_val_score` ធ្វើឱ្យ `median`, `mean` និង `std` ត្រូវបានគណនាដោយ **រួមបញ្ចូលទិន្នន័យនៃ Validation Fold ផងដែរ**។
   * **កូដកែសម្រួល៖**
     ```python
     pipe = Pipeline([
         ("imputer", SimpleImputer(strategy="median")),
         ("scaler", StandardScaler()),
         ("clf", LogisticRegression()),
     ])
     scores = cross_val_score(pipe, X, y, cv=5)
     ```
2. **ករណីទី ២ (Unknown Category Crash)៖** ត្រូវបន្ថែម **`handle_unknown="ignore"`**៖ `ohe = OneHotEncoder(handle_unknown="ignore", sparse_output=False)`។ នៅពេលជួប `"Kampot"` វ៉ិចទ័រលទ្ធផលនឹងក្លាយជាវ៉ិចទ័រសូន្យ `[0.0, 0.0]` ដោយមិនគាំងកម្មវិធីឡើយ។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.base import BaseEstimator, TransformerMixin
from sklearn.impute import KNNImputer, SimpleImputer
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Custom Leak-Free IQRClipper Transformer ---
class IQRClipper(BaseEstimator, TransformerMixin):
    """Custom Scikit-Learn Transformer សម្រាប់ Winsorization តាម IQR ដោយគ្មាន Data Leakage។"""

    def __init__(self, factor: float = 1.5) -> None:
        self.factor = factor

    def fit(self, X: np.ndarray, y=None) -> "IQRClipper":
        X_arr = np.asarray(X, dtype=np.float64)
        q1 = np.percentile(X_arr, 25, axis=0)
        q3 = np.percentile(X_arr, 75, axis=0)
        iqr = q3 - q1
        self.lower_ = q1 - self.factor * iqr
        self.upper_ = q3 + self.factor * iqr
        return self

    def transform(self, X: np.ndarray) -> np.ndarray:
        X_arr = np.asarray(X, dtype=np.float64)
        return np.clip(X_arr, self.lower_, self.upper_)

rng = np.random.default_rng(42)
X_tr = np.vstack([rng.normal(50, 5, size=(100, 2)), [[500.0, -200.0]]])
X_te = np.array([[52.0, 48.0], [9999.0, -5000.0]])  # មាន Outliers ធ្ងន់ធ្ងរក្នុង Test Set

clip_pipe = Pipeline([
    ("iqr_clip", IQRClipper(factor=1.5)),
    ("scaler", StandardScaler()),
])
clip_pipe.fit(X_tr)
X_te_transformed = clip_pipe.transform(X_te)

print("=== Lab 1: Custom IQRClipper + StandardScaler Pipeline ===")
print(f"Learned Upper Bounds (Train): {np.round(clip_pipe.named_steps['iqr_clip'].upper_, 2)}")
print(f"Transformed Test Samples    :\n{np.round(X_te_transformed, 3)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ SimpleImputer vs KNNImputer លើទិន្នន័យទាក់ទងគ្នា ---
x1 = rng.uniform(0.0, 100.0, size=200)
x2_true = 2.5 * x1 + rng.normal(0.0, 3.0, size=200)

mask_missing = rng.random(200) < 0.20
x2_obs = x2_true.copy()
x2_obs[mask_missing] = np.nan
X_mar = np.column_stack([x1, x2_obs])

X_simple = SimpleImputer(strategy="median").fit_transform(X_mar)
X_knn = KNNImputer(n_neighbors=5).fit_transform(X_mar)

mae_simple = float(np.mean(np.abs(X_simple[mask_missing, 1] - x2_true[mask_missing])))
mae_knn = float(np.mean(np.abs(X_knn[mask_missing, 1] - x2_true[mask_missing])))

print("=== Lab 2: Imputation Accuracy Comparison (MAR Correlated Data) ===")
print(f"SimpleImputer (Median) MAE : {mae_simple:6.2f}")
print(f"KNNImputer (k=5)       MAE : {mae_knn:6.2f} (សុក្រឹតជាង {mae_simple / mae_knn:.1f} ដង!)")
```