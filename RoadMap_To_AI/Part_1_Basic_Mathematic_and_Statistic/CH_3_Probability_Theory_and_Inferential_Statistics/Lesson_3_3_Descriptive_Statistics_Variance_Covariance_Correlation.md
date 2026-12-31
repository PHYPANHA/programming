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

# ផ្នែកទី ១៖ គ្រឹះគណិតវិទ្យា និងស្ថិតិសម្រាប់ AI (១០០ ម៉ោង)
## ជំពូកទី ៣៖ ទ្រឹស្ដីប្រូបាប៊ីលីតេ និងស្ថិតិសន្និដ្ឋាន (៣៥ ម៉ោង)

### មេរៀនទី ៣.៣៖ ស្ថិតិពណ៌នា៖ តម្លៃមធ្យម វ៉ារ្យង់ កូវ៉ារ្យង់ និងកូរ៉េឡាស្យុង
*(Descriptive Statistics: Mean, Variance, Covariance, and Correlation)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, Pandas, SciPy (`scipy.stats`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **គណនា និងបកស្រាយរង្វាស់និន្នាការកណ្តាល (Mean, Median, Mode)**, **រង្វាស់ភាពពង្រាយ (Variance, Standard Deviation, IQR)** និង **រូបរាងរបាយ (Skewness, Kurtosis)** ព្រមទាំងវាយតម្លៃឥទ្ធិពលនៃតម្លៃចម្លែក (**Outliers**) លើរង្វាស់ទាំងនោះ។
2. **ពន្យល់ពីភាពខុសគ្នាគណិតវិទ្យា** រវាង **វ៉ារ្យង់សកល (Population Variance $\sigma^2$)** និង **វ៉ារ្យង់សំណាក (Sample Variance $s^2$)** តាមរយៈការកែតម្រូវ Bessel (**Bessel's Correction: $n - 1$**) និងភាពខុសគ្នានៃប៉ារ៉ាម៉ែត្រ `ddof` រវាង NumPy និង Pandas។
3. **គណនា និងវិភាគកូវ៉ារ្យង់ (Covariance)**, **ម៉ាទ្រីសកូវ៉ារ្យង់ (Covariance Matrix $\mathbf{\Sigma}$)**, **មេគុណកូរ៉េឡាស្យុង Pearson ($r$)** និង **Spearman ($\rho$)** ដើម្បីស្វែងរកទំនាក់ទំនងរវាងលក្ខណៈពិសេស (Features), ការរកឃើញ **Multicollinearity** និងការភ្ជាប់ទៅនឹងក្បួនដោះស្រាយ **PCA**។
4. **សរសេរកូដ Python ដោយប្រើ NumPy, Pandas និង SciPy** ដើម្បីអនុវត្តការវិភាគស្ថិតិពណ៌នា (Exploratory Data Analysis — EDA), ចាប់យក Outliers តាមវិធាន IQR/Z-Score និងបង្កើតម៉ាទ្រីសកូវ៉ារ្យង់/កូរ៉េឡាស្យុងដោយផ្ទាល់។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

មុននឹងជ្រើសរើស ឬហ្វឹកហាត់ម៉ូដែល Machine Learning ណាមួយ វិស្វករទិន្នន័យត្រូវធ្វើការវិភាគទិន្នន័យបឋម (**Exploratory Data Analysis — EDA**) ដើម្បីយល់ពីនិន្នាការកណ្តាល ទំហំបម្រែបម្រួល វត្តមាននៃតម្លៃចម្លែក (Outliers) និងទំនាក់ទំនងផ្ទៃក្នុងរវាងលក្ខណៈពិសេស (Features)។ **ស្ថិតិពណ៌នា (Descriptive Statistics)** ផ្តល់នូវរង្វាស់គណិតវិទ្យាស្តង់ដារដើម្បីសង្ខេបទិន្នន័យរាប់លានជួរដេកឱ្យទៅជាតួលេខដែលងាយបកស្រាយ។

---

### ២.១ រង្វាស់និន្នាការកណ្តាល និងរូបរាងរបាយ (Central Tendency & Shape)

សម្រាប់សំណុំទិន្នន័យសំណាក $\{x_1, x_2, \dots, x_n\}$៖

#### ១. រង្វាស់និន្នាការកណ្តាល (Measures of Central Tendency)
* **តម្លៃមធ្យមនព្វន្ត (Arithmetic Mean $\bar{x}$)៖**
  $$\bar{x} = \frac{1}{n}\sum_{i=1}^{n} x_i$$
  *លក្ខណៈ៖* ប្រើប្រាស់គ្រប់តម្លៃទិន្នន័យទាំងអស់ ប៉ុន្តែ **រសើបខ្លាំងចំពោះ Outliers** (តម្លៃធំខុសប្រក្រតីតែ $1$ អាចទាញ $\bar{x}$ ឱ្យឃ្លាតឆ្ងាយពីក្រុមភាគច្រើន)។
* **មេដ្យាន (Median)៖** តម្លៃដែលស្ថិតនៅចំកណ្តាល (ភាគរយទី $50$ ឬ $Q_2$) បន្ទាប់ពីតម្រៀបទិន្នន័យពីតូចទៅធំ។
  *លក្ខណៈ៖* **ធន់នឹង Outliers (Robust)** ដូច្នេះវាជាស្តង់ដារសម្រាប់ទិន្នន័យដែលមានភាពទេរខ្លាំង (ដូចជា ប្រាក់ចំណូល, តម្លៃអចលនទ្រព្យ, ពេលវេលាឆ្លើយតប Latency នៃ API)។
* **ម៉ូដ (Mode)៖** តម្លៃដែលលេចឡើងញឹកញាប់ជាងគេបំផុត។ វាជារង្វាស់តែមួយគត់ដែលអាចប្រើបានលើ **ទិន្នន័យជាប្រភេទ (Categorical Data)** (ឧ. បំពេញទិន្នន័យបាត់បង់ក្នុងជួរឈរអក្សរ)។

#### ២. រូបរាងនៃរបាយទិន្នន័យ (Skewness & Kurtosis)
* **ភាពទេរ (Skewness)៖** វាស់កម្រិតមិនស៊ីមេទ្រីនៃរបាយទិន្នន័យ៖
  * $\text{Skewness} \approx 0$៖ របាយស៊ីមេទ្រី ($\text{Mean} \approx \text{Median} \approx \text{Mode}$ ដូចរបាយ Gaussian)។
  * $\text{Skewness} > 0$ (**Right-Skewed / Positive Skew**)៖ កន្ទុយអូសវែងទៅខាងស្តាំ ($\text{Mean} > \text{Median}$ ឧ. ប្រាក់ចំណូល)។
  * $\text{Skewness} < 0$ (**Left-Skewed / Negative Skew**)៖ កន្ទុយអូសវែងទៅខាងឆ្វេង ($\text{Mean} < \text{Median}$ ឧ. ពិន្ទុប្រឡងងាយ)។
* **ភាពស្រួចកន្ទុយ (Kurtosis)៖** វាស់ទម្ងន់នៃកន្ទុយរបាយ (Tail Heaviness / ឱកាសកើតមានតម្លៃចម្លែកខ្លាំង) ធៀបនឹងរបាយ Gaussian។

---

### ២.២ រង្វាស់ភាពពង្រាយ ការកែតម្រូវ Bessel និងការចាប់យក Outliers

#### ១. វ៉ារ្យង់ និងគម្លាតស្តង់ដារ (Variance & Standard Deviation)
* **វ៉ារ្យង់សកល (Population Variance $\sigma^2$)៖** គណនានៅពេលយើងមានទិន្នន័យសកលទាំងអស់ ($N$ ធាតុ) ដោយស្គាល់មធ្យមសកលពិត $\mu$៖
  $$\sigma^2 = \frac{1}{N}\sum_{i=1}^{N} (x_i - \mu)^2, \qquad \sigma = \sqrt{\sigma^2}$$
* **វ៉ារ្យង់សំណាក (Sample Variance $s^2$)៖** គណនានៅពេលយើងមានតែទិន្នន័យសំណាក ($n$ ធាតុ) ដើម្បីប៉ាន់ស្មានវ៉ារ្យង់សកលពិត $\sigma^2$៖
  $$s^2 = \frac{1}{n - 1}\sum_{i=1}^{n} (x_i - \bar{x})^2, \qquad s = \sqrt{s^2}$$

> **ហេតុអ្វីត្រូវចែកនឹង $n - 1$ (Bessel's Correction)?**
> តាមគណិតវិទ្យា មធ្យមភាគសំណាក $\bar{x}$ តែងតែធ្វើឱ្យផលបូកការ៉េគម្លាត $\sum_{i=1}^n (x_i - c)^2$ មានតម្លៃតូចបំផុត (តូចជាងការប្រើមធ្យមសកលពិត $\mu$ ជានិច្ច)៖
> $$\mathbb{E}\left[\frac{1}{n}\sum_{i=1}^{n}(x_i - \bar{x})^2\right] = \frac{n - 1}{n}\sigma^2 < \sigma^2$$
> ដូច្នេះ ការចែកនឹង $n$ បង្កើតការប៉ាន់ស្មានដែល **ទាបជាងការពិតជានិច្ច (Biased Estimator)**។ ការជំនួសភាគបែងដោយ **$n - 1$ (Degrees of Freedom)** កែតម្រូវភាពលម្អៀងនេះឱ្យក្លាយជា **Unbiased Estimator** ($\mathbb{E}[s^2] = \sigma^2$)។

#### ២. ចន្លោះអន្តរក្វាទីល (Interquartile Range — IQR) និងវិធីចាប់យក Outliers
* **Quartiles ($Q_1, Q_2, Q_3$)៖** បែងចែកទិន្នន័យដែលតម្រៀបរួចជា $4$ ចំណែកស្មើគ្នា ($25\%, 50\%, 75\%$ percentiles)។
* **IQR៖** វាស់ភាពពង្រាយនៃទិន្នន័យ $50\%$ នៅចំកណ្តាល (ធន់នឹង Outliers)៖
  $$\text{IQR} = Q_3 - Q_1$$
* **វិធាន Tukey's Fences សម្រាប់ចាប់យក Outliers៖** តម្លៃណាដែលស្ថិតនៅក្រៅចន្លោះខាងក្រោមត្រូវបានចាត់ទុកជា Outlier៖
  $$\left[ Q_1 - 1.5 \times \text{IQR}, \quad Q_3 + 1.5 \times \text{IQR} \right]$$
* **វិធាន Z-Score (សម្រាប់ទិន្នន័យជិត Gaussian)៖** តម្លៃដែលមាន $\vert Z_i \vert = \left\vert \frac{x_i - \bar{x}}{s} \right\vert > 3$ ត្រូវបានចាត់ទុកជា Outlier (ព្រោះ $99.73\%$ នៃទិន្នន័យ Gaussian ស្ថិតក្នុង $\pm 3\sigma$)។

---

### ២.៣ កូវ៉ារ្យង់ និងម៉ាទ្រីសកូវ៉ារ្យង់ (Covariance & Covariance Matrix)

ខណៈវ៉ារ្យង់វាស់ការប្រែប្រួលនៃអថេរ **តែមួយ** **កូវ៉ារ្យង់ (Covariance)** វាស់ទិសដៅនៃការប្រែប្រួលរួមគ្នារវាងអថេរ **ចំនួនពីរ** $X$ និង $Y$៖

$$\text{Cov}(X, Y) = \frac{1}{n - 1} \sum_{i=1}^{n} (x_i - \bar{x})(y_i - \bar{y})$$

* **ការបកស្រាយសញ្ញា៖**
  * $\text{Cov}(X, Y) > 0$៖ $X$ និង $Y$ មាននិន្នាការកើនឡើង ឬថយចុះ **ស្របទិសដៅគ្នា**។
  * $\text{Cov}(X, Y) < 0$៖ នៅពេល $X$ កើនឡើង $Y$ មាននិន្នាការថយចុះ (**ផ្ទុយទិសដៅគ្នា**)។
  * $\text{Cov}(X, Y) = 0$៖ គ្មានទំនាក់ទំនងលីនែអ៊ែររវាង $X$ និង $Y$ ទេ។
  * ករណីពិសេស៖ $\text{Cov}(X, X) = \text{Var}(X)$។

#### ម៉ាទ្រីសកូវ៉ារ្យង់ (Covariance Matrix $\mathbf{\Sigma}$)
សម្រាប់តារាងទិន្នន័យ $\mathbf{X} \in \mathbb{R}^{n \times d}$ ($n$ គំរូ, $d$ លក្ខណៈពិសេស) តាង $\tilde{\mathbf{X}} = \mathbf{X} - \mathbf{1}\bar{\mathbf{x}}^T$ ជាម៉ាទ្រីសទិន្នន័យដែលដកមធ្យមភាគចេញពីជួរឈរនីមួយៗ (Mean-Centered)។ ម៉ាទ្រីសកូវ៉ារ្យង់សំណាកទំហំ $d \times d$ កំណត់ដោយ៖

$$\mathbf{\Sigma} = \frac{1}{n - 1} \tilde{\mathbf{X}}^T \tilde{\mathbf{X}} = \begin{bmatrix} \text{Var}(X_1) & \text{Cov}(X_1, X_2) & \cdots & \text{Cov}(X_1, X_d) \\ \text{Cov}(X_2, X_1) & \text{Var}(X_2) & \cdots & \text{Cov}(X_2, X_d) \\ \vdots & \vdots & \ddots & \vdots \\ \text{Cov}(X_d, X_1) & \text{Cov}(X_d, X_2) & \cdots & \text{Var}(X_d) \end{bmatrix}$$

* **លក្ខណៈសម្បត្តិគណិតវិទ្យាដ៏សំខាន់ក្នុង ML៖**
  1. ធាតុលើអង្កត់ទ្រូងមេគឺជាវ៉ារ្យង់នៃលក្ខណៈពិសេសនីមួយៗ ($\Sigma_{j,j} = \text{Var}(X_j)$)។
  2. $\mathbf{\Sigma}$ តែងតែជាម៉ាទ្រីស **ស៊ីមេទ្រី ($\mathbf{\Sigma} = \mathbf{\Sigma}^T$)** និង **Positive Semi-Definite ($\mathbf{\Sigma} \succeq 0$)**។
  3. ការអនុវត្ត Eigendecomposition លើ $\mathbf{\Sigma}$ គឺជាគ្រឹះផ្ទាល់នៃ **Principal Component Analysis (PCA)** និង **Mahalanobis Distance**។
* **ដែនកំណត់នៃកូវ៉ារ្យង់ (Scale Dependency)៖** តម្លៃកូវ៉ារ្យង់ប្រែប្រួលតាមខ្នាតរង្វាស់។ ឧទាហរណ៍៖ បើបំប្លែងខ្នាត $X$ ពីម៉ែត្រទៅសង់ទីម៉ែត្រ ($X' = 100X$) នោះ $\text{Cov}(100X, Y) = 100\,\text{Cov}(X, Y)$ ធ្វើឱ្យយើងមិនអាចដឹងថាតើកម្លាំងទំនាក់ទំនងរវាង $X$ និង $Y$ ខ្លាំង ឬខ្សោយឡើយ។

---

### ២.៤ មេគុណកូរ៉េឡាស្យុង (Correlation Coefficients: Pearson & Spearman)

ដើម្បីលុបបំបាត់បញ្ហាខ្នាតរង្វាស់ គេធ្វើណម៉ាល់កូវ៉ារ្យង់ដោយចែកនឹងផលគុណគម្លាតស្តង់ដារនៃអថេរទាំងពីរ។

#### ១. មេគុណកូរ៉េឡាស្យុង Pearson ($r$)
វាស់កម្លាំង និងទិសដៅនៃ **ទំនាក់ទំនងលីនែអ៊ែរ (Linear Relationship)** រវាងអថេរពីរ៖

$$r_{XY} = \frac{\text{Cov}(X, Y)}{s_X s_Y} = \frac{\sum_{i=1}^{n} (x_i - \bar{x})(y_i - \bar{y})}{\sqrt{\sum_{i=1}^{n} (x_i - \bar{x})^2} \sqrt{\sum_{i=1}^{n} (y_i - \bar{y})^2}} \in [-1, +1]$$

* **ការតភ្ជាប់ជាមួយពិជគណិតលីនែអ៊ែរ (មេរៀន ១.២)៖** មេគុណ Pearson $r_{XY}$ គឺជា **Cosine Similarity** រវាងវ៉ិចទ័រទិន្នន័យទាំងពីរក្រោយពីដកមធ្យមភាគចេញ ($\tilde{\mathbf{x}}$ និង $\tilde{\mathbf{y}}$)៖
  $$r_{XY} = \frac{\tilde{\mathbf{x}} \cdot \tilde{\mathbf{y}}}{\Vert\tilde{\mathbf{x}}\Vert_2 \Vert\tilde{\mathbf{y}}\Vert_2}$$
* **ភាពមិនអាស្រ័យខ្នាត (Scale & Shift Invariance)៖** ចំពោះចំនួនថេរ $a > 0, c > 0$ និង $b, d \in \mathbb{R}$ ណាមួយ៖ $r(aX + b, cY + d) = r(X, Y)$។
* **ដែនកំណត់៖** Pearson $r$ ចាប់បានតែទំនាក់ទំនង **បន្ទាត់ត្រង់** ប៉ុណ្ណោះ ហើយរសើបនឹង Outliers។ ប្រសិនបើ $Y = X^2$ លើចន្លោះស៊ីមេទ្រី $[-2, 2]$ នោះ $r_{XY} = 0$ ទោះបី $Y$ អាស្រ័យ $100\%$ លើ $X$ ក៏ដោយ។

#### ២. មេគុណកូរ៉េឡាស្យុង Spearman ($\rho$ — Rank Correlation)
វាស់កម្លាំងនៃ **ទំនាក់ទំនងម៉ូណូតូន (Monotonic Relationship)** — ពោលគឺនៅពេល $X$ កើនឡើង $Y$ មាននិន្នាការកើន (ឬចុះ) ជាលំដាប់ ទោះមិនមែនជាបន្ទាត់ត្រង់ក៏ដោយ (ឧ. $Y = e^X$ ឬ $Y = \ln X$)។ វាគណនាដោយបំប្លែងទិន្នន័យ $X, Y$ ទៅជា **លំដាប់ថ្នាក់ (Ranks $R(X), R(Y)$)** រួចគណនា Pearson Correlation លើលំដាប់ថ្នាក់ទាំងនោះ៖

$$\rho_{XY} = r\big(R(X), R(Y)\big) \in [-1, +1]$$

*(សម្រាប់ទិន្នន័យគ្មានតម្លៃស្ទួនគ្នា៖ $\rho = 1 - \frac{6\sum_{i=1}^n d_i^2}{n(n^2 - 1)}$ ដែល $d_i = R(x_i) - R(y_i)$)*។

#### តារាងប្រៀបធៀប Covariance, Pearson និង Spearman

| រង្វាស់ | ដែនតម្លៃ | មិនអាស្រ័យខ្នាត? | ប្រភេទទំនាក់ទំនង | ភាពធន់នឹង Outliers | ការប្រើប្រាស់ក្នុង ML / AI |
| :--- | :---: | :---: | :--- | :---: | :--- |
| **Covariance** | $(-\infty, +\infty)$ | ទេ | លីនែអ៊ែរ | ខ្សោយ | PCA, Multivariate Gaussian, Kalman Filters |
| **Pearson ($r$)** | $[-1, +1]$ | បាទ/ចាស | លីនែអ៊ែរ | ខ្សោយ | Feature Selection, រក Multicollinearity |
| **Spearman ($\rho$)** | $[-1, +1]$ | បាទ/ចាស | ម៉ូណូតូន (Linear & Non-Linear) | **ខ្ពស់** | ទិន្នន័យមាន Outliers ឬ Non-Linear Monotonic, វាយតម្លៃ Ranking |

> **គោលការណ៍មាសនៃស្ថិតិ៖ កូរ៉េឡាស្យុង មិនមែនជាមូលហេតុផលទេ (Correlation Does Not Imply Causation)។**
> អថេរពីរអាចមានកូរ៉េឡាស្យុងខ្ពស់ ($r > 0.90$) ដោយសារមានអថេរទី $3$ លាក់ខ្លួននៅពីក្រោយ (**Confounding Variable**) ឬដោយសារភាពចៃដន្យ (**Spurious Correlation**)។ ឧទាហរណ៍៖ ការលក់ការ៉េម និងអត្រាមនុស្សលង់ទឹកកើនឡើងព្រមគ្នាក្នុងរដូវក្តៅ ដោយសារ **សីតុណ្ហភាពក្តៅ** ជាកត្តាបង្កទាំងពីរ មិនមែនការ៉េមបង្កឱ្យលង់ទឹកឡើយ។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ស្ថិតិពណ៌នា, ភាពខុសគ្នានៃ `ddof` (NumPy ធៀបនឹង Pandas) និងការចាប់យក Outliers

```python
import numpy as np
import pandas as pd
from scipy import stats

# ទិន្នន័យប្រាក់ខែបុគ្គលិក (ដុល្លារ) ដែលមានតម្លៃចម្លែក (Outlier = 15,000)
salaries = np.array([500, 550, 600, 620, 650, 700, 720, 750, 15000], dtype=np.float64)

# 1. ប្រៀបធៀប Mean vs Median និង Skewness ពេលមាន Outlier
print("=== ១. និន្នាការកណ្តាល និងរូបរាងរបាយ ===")
print(f"Mean     (រងឥទ្ធិពល Outlier): ${np.mean(salaries):,.2f}")
print(f"Median   (ធន់នឹង Outlier)  : ${np.median(salaries):,.2f}")
print(f"Skewness (> 0 Right-Skewed) : {stats.skew(salaries):.4f}\n")

# 2. ភាពខុសគ្នាដ៏សំខាន់នៃ Bessel's Correction (ddof) រវាង NumPy និង Pandas
np_std_pop = np.std(salaries, ddof=0)       # NumPy Default: ចែកនឹង N (Population)
np_std_sample = np.std(salaries, ddof=1)    # Sample Std: ចែកនឹង n - 1 (Unbiased)
pd_std_default = pd.Series(salaries).std()  # Pandas Default: ddof=1 (Sample)

print("=== ២. ភាពខុសគ្នានៃ ddof រវាង NumPy និង Pandas ===")
print(f"NumPy Population Std (ddof=0): ${np_std_pop:,.2f}")
print(f"NumPy Sample Std     (ddof=1): ${np_std_sample:,.2f}")
print(f"Pandas Default Std   (ddof=1): ${pd_std_default:,.2f}\n")

# 3. ការចាប់យក Outliers ដោយប្រើវិធាន IQR (Tukey's Fences)
q1, q3 = np.percentile(salaries, [25, 75])
iqr = q3 - q1
lower_fence = q1 - 1.5 * iqr
upper_fence = q3 + 1.5 * iqr
outliers_iqr = salaries[(salaries < lower_fence) | (salaries > upper_fence)]

print("=== ៣. ការចាប់យក Outliers តាមវិធាន IQR ===")
print(f"Q1 = ${q1:,.2f} | Q3 = ${q3:,.2f} | IQR = ${iqr:,.2f}")
print(f"Valid Range  : [${lower_fence:,.2f}, ${upper_fence:,.2f}]")
print(f"Outliers     : {outliers_iqr.tolist()}")
```

---

### ៣.២ ម៉ាទ្រីសកូវ៉ារ្យង់ (Manual ធៀបនឹង `np.cov`) និង Pearson ធៀបនឹង Spearman Correlation

```python
import numpy as np
import pandas as pd
from scipy import stats

# 1. បង្កើតទិន្នន័យសិស្ស 150 នាក់ (ម៉ោងសិក្សា, ពិន្ទុប្រឡង, ម៉ោងលេងហ្គេម)
rng = np.random.default_rng(42)
N = 150
hours_studied = rng.uniform(1.0, 10.0, size=N)
exam_score = 40.0 + 5.5 * hours_studied + rng.normal(0.0, 3.0, size=N)
gaming_hours = 12.0 - 0.8 * hours_studied + rng.normal(0.0, 1.5, size=N)

X = np.column_stack([hours_studied, exam_score, gaming_hours])  # Shape: (150, 3)

# គណនាម៉ាទ្រីសកូវ៉ារ្យង់ដោយផ្ទាល់តាមរូបមន្តម៉ាទ្រីស: (1 / (N - 1)) * X_centered^T @ X_centered
X_centered = X - np.mean(X, axis=0)
cov_manual = (X_centered.T @ X_centered) / (N - 1)

# ប្រើ np.cov (ចាំបាច់ត្រូវដាក់ rowvar=False ព្រោះជួរឈរនីមួយៗជា Feature)
cov_numpy = np.cov(X, rowvar=False)

print("=== ១. ការផ្ទៀងផ្ទាត់ម៉ាទ្រីសកូវ៉ារ្យង់ (3x3) ===")
print("Manual Covariance Matrix matches np.cov:", np.allclose(cov_manual, cov_numpy))
print(np.round(cov_manual, 3))

# 2. បង្ហាញ Correlation Matrix ដោយប្រើ Pandas DataFrame
df = pd.DataFrame(X, columns=["Hours_Studied", "Exam_Score", "Gaming_Hours"])
print("\n=== ២. Pearson Correlation Matrix (Pandas) ===")
print(df.corr(method="pearson").round(3))

# 3. ប្រៀបធៀប Pearson vs Spearman លើទិន្នន័យ Non-Linear Monotonic (y = exp(x))
x_nl = np.linspace(0.0, 5.0, 50)
y_nl = np.exp(x_nl)

pearson_r, _ = stats.pearsonr(x_nl, y_nl)
spearman_rho, _ = stats.spearmanr(x_nl, y_nl)
print("\n=== ៣. Pearson vs Spearman លើទិន្នន័យ y = e^x ===")
print(f"Pearson  r   : {pearson_r:.4f} (ទាបជាង 1 ព្រោះមិនមែនបន្ទាត់ត្រង់)")
print(f"Spearman rho : {spearman_rho:.4f} (ស្មើ 1.0000 ពេញ ព្រោះកើនជាលំដាប់ដាច់ខាត)")
```

---

### ៣.៣ ការរកឃើញ Multicollinearity និងការបម្លែង Covariance Matrix ទៅ Correlation Matrix

```python
import numpy as np
import pandas as pd

# 1. បង្ហាញទំនាក់ទំនងម៉ាទ្រីសរវាង Covariance Matrix (Sigma) និង Correlation Matrix (R)
# R = D^{-1} @ Sigma @ D^{-1} ដែល D = diag(std_1, std_2, ..., std_d)
stds = np.sqrt(np.diag(cov_manual))
corr_from_cov = cov_manual / np.outer(stds, stds)
print("Correlation derived from Covariance matches Pandas:", np.allclose(corr_from_cov, df.corr().values))

# 2. អនុគមន៍ស្វ័យប្រវត្តិសម្រាប់រកគូ Features ដែលមាន Multicollinearity ខ្ពស់ (|r| > threshold)
def find_highly_correlated_pairs(dataframe: pd.DataFrame, threshold: float = 0.85) -> list[tuple[str, str, float]]:
    corr_matrix = dataframe.corr(method="pearson").abs()
    # យកតែផ្នែកត្រីកោណលើ (k=1 មិនរាប់អង្កត់ទ្រូងមេ r = 1.0 និងមិនរាប់គូស្ទួន)
    upper_mask = np.triu(np.ones(corr_matrix.shape, dtype=bool), k=1)
    upper_corr = corr_matrix.where(upper_mask)

    pairs: list[tuple[str, str, float]] = []
    for col in upper_corr.columns:
        for row in upper_corr.index:
            val = upper_corr.loc[row, col]
            if pd.notna(val) and val > threshold:
                signed_r = float(dataframe.corr().loc[row, col])
                pairs.append((row, col, signed_r))
    return pairs

# សាកល្បងលើ DataFrame ដែលមាន Features ទាក់ទងគ្នាខ្លាំង
df_hr = pd.DataFrame({
    "Age": rng.integers(22, 60, size=200),
    "Random_Noise": rng.standard_normal(200),
})
df_hr["Experience"] = np.clip(df_hr["Age"] - 22 + rng.normal(0, 1.2, size=200), 0, None)
df_hr["Salary"] = 600 + 85 * df_hr["Experience"] + rng.normal(0, 120, size=200)

high_pairs = find_highly_correlated_pairs(df_hr, threshold=0.85)
print("\n=== គូ Features ដែលមាន Multicollinearity (|r| > 0.85) ===")
for f1, f2, r_val in high_pairs:
    print(f"  {f1:12} <--> {f2:12} | Pearson r = {r_val:+.4f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Mean និង Standard Deviation** សមស្របសម្រាប់ទិន្នន័យស៊ីមេទ្រី (Gaussian) ចំណែក **Median និង IQR** មានភាពធន់នឹង Outliers និងសមស្របសម្រាប់ទិន្នន័យដែលមានភាពទេរ (Skewed Data)។
* **Bessel's Correction ($n - 1$)** ធានាថាវ៉ារ្យង់សំណាក ($s^2$) គឺជា Unbiased Estimator នៃវ៉ារ្យង់សកល ($\sigma^2$)។ ក្នុងការសរសេរកូដ ត្រូវចងចាំថា `np.std()` ប្រើ `ddof=0` ជាលំនាំដើម ចំណែក `pd.Series.std()` ប្រើ `ddof=1` ជាលំនាំដើម។
* **ម៉ាទ្រីសកូវ៉ារ្យង់ ($\mathbf{\Sigma} = \frac{1}{n-1}\tilde{\mathbf{X}}^T\tilde{\mathbf{X}}$)** ជាម៉ាទ្រីសស៊ីមេទ្រី Positive Semi-Definite ដែលជាមូលដ្ឋាននៃ **PCA** ប៉ុន្តែវាអាស្រ័យលើខ្នាតរង្វាស់។
* **Pearson ($r$)** វាស់ទំនាក់ទំនងលីនែអ៊ែរ (ស្មើនឹង Cosine Similarity នៃវ៉ិចទ័រដកមធ្យមភាគ) ចំណែក **Spearman ($\rho$)** វាស់ទំនាក់ទំនងម៉ូណូតូន និងធន់នឹង Outliers។ ត្រូវចងចាំជានិច្ចថា **Correlation $\neq$ Causation**។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការគណនា **វ៉ារ្យង់សំណាក (Sample Variance)** ត្រូវចែកនឹង $n - 1$ ជំនួសឱ្យ $n$? តើនៅពេលទំហំសំណាក $n$ ធំខ្លាំង (ឧទាហរណ៍ $n = 100,000$) ភាពខុសគ្នារវាងការចែកនឹង $n$ និង $n - 1$ នៅមានឥទ្ធិពលធំដែរឬទេ?
2. ឱ្យសំណុំទិន្នន័យ $X = [-2, -1, 0, 1, 2]$ និង $Y = X^2 = [4, 1, 0, 1, 4]$។
   * ក) គណនាដោយដៃនូវ $\bar{x}, \bar{y}$, $\text{Cov}(X, Y)$ និងមេគុណកូរ៉េឡាស្យុង Pearson $r_{XY}$។
   * ខ) តើលទ្ធផល $r_{XY} = 0$ មានន័យថា $X$ និង $Y$ **ឯករាជ្យពីគ្នា** ដែរឬទេ? ពន្យល់មូលហេតុ។
3. ប្រសិនបើយើងបម្លែងអថេរ $X$ ទៅជា $X' = 10X + 5$ និង $Y$ ទៅជា $Y' = -2Y + 3$ តើតម្លៃខាងក្រោមប្រែប្រួលយ៉ាងដូចម្តេច?
   * ក) $\text{Cov}(X', Y')$ ធៀបនឹង $\text{Cov}(X, Y)$
   * ខ) $r(X', Y')$ ធៀបនឹង $r(X, Y)$
4. ហេតុអ្វីបានជាការប្រើប្រាស់មធ្យមភាគ (`Mean`) ដើម្បីបំពេញទិន្នន័យបាត់បង់ (Missing Value Imputation) លើជួរឈរដែលមាន **Right-Skewness ខ្លាំង** (ឧ. តម្លៃផ្ទះ ឬប្រាក់ចំណូល) អាចបំភ្លៃទិន្នន័យ? តើគួរប្រើរង្វាស់ណាជំនួសវិញ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (កំហុស `rowvar` ក្នុង `np.cov`)៖** និស្សិតម្នាក់មានម៉ាទ្រីសទិន្នន័យ `X` ដែលមាន **$1,000$ គំរូ (ជួរដេក)** និង **$5$ លក្ខណៈពិសេស (ជួរឈរ)** ហើយចង់គណនាម៉ាទ្រីសកូវ៉ារ្យង់ទំហំ `(5, 5)` ប៉ុន្តែកម្មវិធីបែរជាបង្កើតម៉ាទ្រីសទំហំ `(1000, 1000)` ទៅវិញ៖

```python
import numpy as np

X = np.random.randn(1000, 5)
cov_matrix = np.cov(X)
print(cov_matrix.shape)  # Output: (1000, 1000) — ខុសពី (5, 5) ដែលចង់បាន!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `np.cov(X)` បង្កើតម៉ាទ្រីសទំហំ `(1000, 1000)`? ចូរបង្ហាញវិធីកែសម្រួលចំនួន $2$ ផ្សេងគ្នាដើម្បីទទួលបានម៉ាទ្រីសទំហំ `(5, 5)` ត្រឹមត្រូវ។

**ករណីទី ២ (`NaN` ក្នុង Pearson Correlation ពេលជួរឈរជាចំនួនថេរ)៖** និស្សិតម្នាក់គណនា Correlation Matrix លើ DataFrame ដែលមានជួរឈរមួយឈ្មោះ `Constant_Flag` មានតម្លៃ `1` គ្រប់ជួរដេកទាំងអស់ ហើយលទ្ធផលបង្ហាញ `NaN` ពេញជួរឈរ និងជួរដេកនៃ `Constant_Flag`៖

```python
import pandas as pd

df = pd.DataFrame({"A": [1, 2, 3, 4], "B": [2, 4, 6, 8], "Constant_Flag": [1, 1, 1, 1]})
print(df.corr())  # Constant_Flag បង្ហាញ NaN ទាំងអស់!
```

* **សំណួរ៖** ពន្យល់តាមរូបមន្ត Pearson $r_{XY}$ ពីមូលហេតុដែល `Constant_Flag` បង្កើតតម្លៃ `NaN` និងវិធីដោះស្រាយក្នុងដំណាក់កាល Data Preprocessing។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការផ្ទៀងផ្ទាត់ទំនាក់ទំនងរវាង Pearson Correlation និង Cosine Similarity)៖**
   * បង្កើតវ៉ិចទ័រទិន្នន័យចៃដន្យ `x` និង `y` ប្រវែង $100$ ធាតុ (ឱ្យមានមធ្យមភាគខុសពីសូន្យ ឧ. `x = rng.normal(50, 10, 100)` និង `y = 2*x + rng.normal(10, 5, 100)`)។
   * សរសេរកូដ Python គណនា៖
     * ក) Cosine Similarity នៃវ៉ិចទ័រដើម `x` និង `y` (មិនទាន់ដកមធ្យមភាគ)។
     * ខ) Cosine Similarity នៃវ៉ិចទ័រដែលបានដកមធ្យមភាគរួច (`x - np.mean(x)` និង `y - np.mean(y)`)។
     * គ) មេគុណកូរ៉េឡាស្យុង Pearson (`scipy.stats.pearsonr(x, y)[0]`)។
   * ផ្ទៀងផ្ទាត់ដោយ `np.isclose` ថា **(ខ)** ស្មើនឹង **(គ)** បេះបិទ ប៉ុន្តែខុសពី **(ក)**។
2. **លំហាត់ទី ២ (ការផ្ទៀងផ្ទាត់ Bessel's Correction តាម Monte Carlo Simulation)៖**
   * ជ្រើសរើសប្រជាជនសកល Gaussian $\mathcal{N}(\mu = 10, \sigma^2 = 25)$ (វ៉ារ្យង់ពិតគឺ $25.0$)។
   * បង្កើតការពិសោធន៍ចំនួន $20,000$ ដង ដោយក្នុងមួយដងទាញយកសំណាកតូចទំហំ $n = 5$។
   * គណនាមធ្យមភាគនៃការប៉ាន់ស្មានវ៉ារ្យង់ទាំង $20,000$ ដងសម្រាប់ `ddof=0` (ចែកនឹង $n$) និង `ddof=1` (ចែកនឹង $n - 1$)។
   * ផ្ទៀងផ្ទាត់ថាមធ្យមភាគនៃ `ddof=0` ខិតទៅជិត $\frac{n-1}{n}\sigma^2 = \frac{4}{5}(25) = 20.0$ (**Biased**) ចំណែកមធ្យមភាគនៃ `ddof=1` ខិតទៅជិត **$25.0$** (**Unbiased**)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការចែកនឹង $n - 1$ (Bessel's Correction) កែតម្រូវភាពលម្អៀងចុះក្រោមដែលបណ្តាលមកពីការប្រើមធ្យមសំណាក $\bar{x}$ ជំនួសមធ្យមសកលពិត $\mu$។ នៅពេល $n = 100,000$ កត្តាភាពខុសគ្នាគឺ $\frac{n - 1}{n} = 0.99999$ (ខុសគ្នាតែ $0.001\%$) ដូច្នេះឥទ្ធិពលនៃការចែកនឹង $n$ ឬ $n - 1$ ស្ទើរតែមិនខុសគ្នាឡើយ (ប៉ុន្តែសំខាន់ខ្លាំងពេល $n$ តូច ឧ. $n < 30$)។
2. ការគណនាដោយដៃ៖
   * **ក)** $\bar{x} = \frac{-2-1+0+1+2}{5} = 0$ និង $\bar{y} = \frac{4+1+0+1+4}{5} = 2$។
     $$\text{Cov}(X, Y) = \frac{1}{4}\big[(-2)(4-2) + (-1)(1-2) + (0)(0-2) + (1)(1-2) + (2)(4-2)\big] = \frac{1}{4}(-4 + 1 + 0 - 1 + 4) = 0$$
     ដូច្នេះ $r_{XY} = 0$។
   * **ខ)** **មិនមែនឯករាជ្យពីគ្នាទេ!** $Y$ អាស្រ័យ $100\%$ លើ $X$ តាមទំនាក់ទំនង **មិនមែនលីនែអ៊ែរ (Non-Linear Quadratic $Y = X^2$)**។ នេះបង្ហាញថា $r_{XY} = 0$ មានន័យត្រឹមតែ "គ្មានទំនាក់ទំនង **លីនែអ៊ែរ**" ប៉ុណ្ណោះ មិនមែនគ្មានទំនាក់ទំនងទេ។
3. លក្ខណៈបម្លែងលីនែអ៊ែរ៖
   * **ក)** $\text{Cov}(10X + 5, -2Y + 3) = (10)(-2)\,\text{Cov}(X, Y) = -20\,\text{Cov}(X, Y)$ (តួបូកថេរ $+5, +3$ មិនប៉ះពាល់កូវ៉ារ្យង់ទេ)។
   * **ខ)** ដោយសារមេគុណនៃ $X$ វិជ្ជមាន ($+10$) និងមេគុណនៃ $Y$ អវិជ្ជមាន ($-2$) សញ្ញានៃកូរ៉េឡាស្យុងនឹងប្តូរផ្ទុយ ប៉ុន្តែទំហំនៅដដែល៖ $r(10X + 5, -2Y + 3) = -r(X, Y)$។
4. ក្នុងទិន្នន័យ Right-Skewed (មាន Outliers ធំៗនៅខាងស្តាំ) តម្លៃ `Mean` ត្រូវបានទាញឡើងខ្ពស់ខុសពីតម្លៃទូទៅនៃប្រជាជនភាគច្រើន។ ការយក `Mean` មកបំពេញទិន្នន័យបាត់បង់នឹងបង្កើតតម្លៃខ្ពស់មិនប្រក្រតី ដូច្នេះគេគួរប្រើ **`Median`** ជំនួសវិញព្រោះវាធន់នឹង Outliers។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** តាមលំនាំដើម `np.cov(X)` កំណត់ `rowvar=True` ដោយសន្មតថា **ជួរដេកនីមួយៗជាអថេរ (Variable/Feature)** ដូច្នេះវាចាត់ទុកថាមាន $1,000$ Features និង $5$ Observations។
   * វិធីកែសម្រួលទី ១៖ `cov_matrix = np.cov(X, rowvar=False)`
   * វិធីកែសម្រួលទី ២៖ `cov_matrix = np.cov(X.T)`
2. **ករណីទី ២៖** ជួរឈរថេរ `Constant_Flag` មានវ៉ារ្យង់ និងគម្លាតស្តង់ដារស្មើសូន្យ ($s = 0$)។ ក្នុងរូបមន្ត Pearson $r = \frac{\text{Cov}(X, Y)}{s_X s_Y}$ ភាគបែងស្មើ $0$ បង្កើតជា $0 / 0 = \text{NaN}$។ ដំណោះស្រាយក្នុង Preprocessing គឺ **លុបចោលជួរឈរ Zero-Variance Features** ព្រោះវាមិនផ្តល់ព័ត៌មានបែងចែកដល់ម៉ូដែល AI ឡើយ (ឧ. ប្រើ `VarianceThreshold(threshold=0.0)` ក្នុង Scikit-Learn)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from scipy import stats

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Pearson Correlation == Centered Cosine Similarity ---
x = rng.normal(loc=50.0, scale=10.0, size=100)
y = 2.0 * x + rng.normal(loc=10.0, scale=5.0, size=100)

def cosine_sim(u: np.ndarray, v: np.ndarray) -> float:
    return float(np.dot(u, v) / (np.linalg.norm(u) * np.linalg.norm(v)))

raw_cos = cosine_sim(x, y)
centered_cos = cosine_sim(x - np.mean(x), y - np.mean(y))
pearson_r, _ = stats.pearsonr(x, y)

print("=== Lab 1: Pearson Correlation vs Centered Cosine Similarity ===")
print(f"Raw Cosine Similarity      : {raw_cos:.6f}")
print(f"Centered Cosine Similarity : {centered_cos:.6f}")
print(f"SciPy Pearson r            : {pearson_r:.6f}")
print(f"Centered Cos == Pearson r  : {np.isclose(centered_cos, pearson_r)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Monte Carlo ផ្ទៀងផ្ទាត់ Bessel's Correction ---
true_var = 25.0
true_std = np.sqrt(true_var)
n_samples = 5
n_trials = 20_000

samples = rng.normal(loc=10.0, scale=true_std, size=(n_trials, n_samples))
var_biased = np.var(samples, axis=1, ddof=0)    # ចែកនឹង n
var_unbiased = np.var(samples, axis=1, ddof=1)  # ចែកនឹង n - 1

print("=== Lab 2: Bessel's Correction Monte Carlo Verification (True Var = 25.0, n = 5) ===")
print(f"Mean of ddof=0 (Biased)   : {np.mean(var_biased):.4f} (Theoretical: {(n_samples - 1) / n_samples * true_var:.4f})")
print(f"Mean of ddof=1 (Unbiased) : {np.mean(var_unbiased):.4f} (Theoretical: {true_var:.4f})")
```