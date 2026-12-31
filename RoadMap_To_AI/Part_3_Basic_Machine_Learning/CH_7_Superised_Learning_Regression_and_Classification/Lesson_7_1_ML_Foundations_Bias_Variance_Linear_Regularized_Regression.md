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

### មេរៀនទី ៧.១៖ គ្រឹះនៃ Machine Learning, Bias-Variance Tradeoff និងម៉ូដែលតម្រែតម្រង់លីនែអ៊ែរ ពហុធា និង Regularization
*(Foundations of Machine Learning, Bias-Variance Tradeoff, Linear/Polynomial Regression, Ridge, Lasso, and ElasticNet)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **បែងចែកប្រភេទស្នូលទាំង ៣ នៃ Machine Learning** (**Supervised**, **Unsupervised**, **Reinforcement Learning**) និងពន្យល់ពីគោលដៅពិតប្រាកដនៃការហ្វឹកហាត់ម៉ូដែលគឺ **សមត្ថភាពទូទៅកម្ម (Generalization)** លើទិន្នន័យថ្មី។
2. **ស្រាយបញ្ជាក់ និងវិភាគការបំបែកកំហុស Bias–Variance Decomposition** ($\text{Total Error} = \text{Bias}^2 + \text{Variance} + \sigma_\epsilon^2$) ដើម្បីធ្វើរោគវិនិច្ឆ័យបញ្ហា **Underfitting** និង **Overfitting** តាមរយៈ Learning Curves។
3. **ពន្យល់ពីគណិតវិទ្យា និងសម្មតិកម្មនៃ Linear Regression (OLS)**, **Polynomial Regression**, រង្វាស់វាយតម្លៃ (**MAE, MSE, RMSE, $R^2$, Adjusted $R^2$**) និងការទប់ស្កាត់ Overfitting ដោយ **Ridge ($L_2$)**, **Lasso ($L_1$)** និង **ElasticNet ($L_1 + L_2$)**។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`Pipeline`, `PolynomialFeatures`, `RidgeCV`, `LassoCV`, `ElasticNetCV`)** ដើម្បីហ្វឹកហាត់ ប្រៀបធៀប និងជ្រើសរើសម៉ូដែលតម្រែតម្រង់ដ៏ល្អបំផុតដោយគ្មាន Data Leakage។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

បន្ទាប់ពីកសាងគ្រឹះគណិតវិទ្យា-ស្ថិតិ (ផ្នែកទី ១) និងជំនាញ Python/វិស្វកម្មទិន្នន័យ (ផ្នែកទី ២) រួចមក នៅក្នុង **ផ្នែកទី ៣** នេះ យើងចាប់ផ្តើមសិក្សាស៊ីជម្រៅលើក្បួនដោះស្រាយ **Machine Learning ក្លាស៊ីក** ដែលនៅតែជាជម្រើសលេខ $1$ សម្រាប់ទិន្នន័យតារាង (Tabular Data) ក្នុងឧស្សាហកម្មហិរញ្ញវត្ថុ សុខាភិបាល និងពាណិជ្ជកម្មអេឡិចត្រូនិក។

### ២.១ ប្រភេទស្នូលនៃ Machine Learning និងគោលការណ៍ Generalization

**Machine Learning** គឺជាការអភិវឌ្ឍក្បួនដោះស្រាយដែលរៀនលំនាំ (Patterns) ពីទិន្នន័យដើម្បីធ្វើការទស្សន៍ទាយ ឬសម្រេចចិត្តដោយមិនចាំបាច់សរសេរច្បាប់ `if-else` ដោយផ្ទាល់។ វាបែងចែកជា $3$ ប្រភេទធំៗ៖

| ប្រភេទ ML | លក្ខណៈទិន្នន័យ | ភារកិច្ចស្នូល (Tasks) | ឧទាហរណ៍ជាក់ស្តែង |
| :--- | :--- | :--- | :--- |
| **Supervised Learning** | មានស្លាកគោលដៅ $\{(\mathbf{x}_i, y_i)\}_{i=1}^N$ | **Regression** ($y \in \mathbb{R}$) & **Classification** ($y \in \{0, \dots, K-1\}$) | ព្យាករណ៍តម្លៃផ្ទះ, ចាប់ Fraud, ចាត់ថ្នាក់ Spam |
| **Unsupervised Learning** | គ្មានស្លាក $\{\mathbf{x}_i\}_{i=1}^N$ | **Clustering**, **Dimensionality Reduction**, **Anomaly Detection** | បែងចែកក្រុមអតិថិជន (K-Means), PCA, Embedding Clusters |
| **Reinforcement Learning** | អន្តរកម្មជាមួយបរិស្ថាន (State, Action, Reward) | រៀនគោលនយោបាយ $\pi(a \mid s)$ បង្កើនផលបូករង្វាន់អតិបរមា | AI លេងហ្គេម, រ៉ូបូត, **RLHF/GRPO ក្នុង LLMs** |

> **គោលដៅស្នូលនៃ ML មិនមែនជាការទន្ទេញចាំទិន្នន័យហ្វឹកហាត់ទេ ប៉ុន្តែជា Generalization៖**
> យើងបំបែកទិន្នន័យជា $3$ ផ្នែកដាច់ដោយឡែក៖
> 1. **Training Set ($\sim 60\%$–$70\%$)៖** ប្រើសម្រាប់រៀនប៉ារ៉ាម៉ែត្រម៉ូដែល ($\mathbf{w}, b$)។
> 2. **Validation Set / Cross-Validation ($\sim 15\%$–$20\%$)៖** ប្រើសម្រាប់ជ្រើសរើសម៉ូដែល និងលៃតម្រូវ **Hyperparameters** (ដូចជា $\alpha$, Polynomial Degree $d$)។
> 3. **Test Set ($\sim 15\%$–$20\%$)៖** ចាក់សោទុកប្រើ **តែម្តងគត់នៅចុងបញ្ចប់** ដើម្បីវាស់សមត្ថភាព Generalization ពិតប្រាកដដោយគ្មានភាពលម្អៀង។

---

### ២.២ ការបំបែកកំហុស Bias–Variance Tradeoff (Bias–Variance Decomposition)

ឧបមាថាទិន្នន័យពិតប្រាកដកើតចេញពីអនុគមន៍មិនស្គាល់ $f(\mathbf{x})$ បូកនឹងសំឡេងរំខានធម្មជាតិ $\epsilon$ ដែល $\mathbb{E}[\epsilon] = 0$ និង $\text{Var}(\epsilon) = \sigma_\epsilon^2$៖

$$y = f(\mathbf{x}) + \epsilon$$

នៅពេលយើងហ្វឹកហាត់ម៉ូដែល $\hat{f}(\mathbf{x})$ លើសំណុំទិន្នន័យហ្វឹកហាត់ $\mathcal{D}$ តម្លៃរំពឹងទុកនៃកំហុសការ៉េលើចំណុចថ្មី $\mathbf{x}_0$ អាចបំបែកជា $3$ សមាសភាគគណិតវិទ្យាដាច់ដោយឡែក (**Bias–Variance Decomposition**)៖

$$\mathbb{E}_{\mathcal{D}, \epsilon}\left[\big(y - \hat{f}(\mathbf{x}_0)\big)^2\right] = \underbrace{\left(\mathbb{E}[\hat{f}(\mathbf{x}_0)] - f(\mathbf{x}_0)\right)^2}_{\text{Bias}^2 \text{ (ភាពលម្អៀង)}} + \underbrace{\mathbb{E}\left[\big(\hat{f}(\mathbf{x}_0) - \mathbb{E}[\hat{f}(\mathbf{x}_0)]\big)^2\right]}_{\text{Variance (ភាពប្រែប្រួល)}} + \underbrace{\sigma_\epsilon^2}_{\text{Irreducible Error}}$$

1. **Bias (ភាពលម្អៀង)៖** កំហុសដែលកើតពីសម្មតិកម្មសាមញ្ញជ្រុលនៃម៉ូដែល (ឧ. ប្រើបន្ទាត់ត្រង់ដើម្បីទស្សន៍ទាយទិន្នន័យរាងកោងប៉ារ៉ាបូល) $\implies$ **High Bias = Underfitting** (ទាំង Train Error និង Validation Error សុទ្ធតែខ្ពស់)។
2. **Variance (ភាពប្រែប្រួល)៖** ភាពរសើបហួសហេតុរបស់ម៉ូដែលចំពោះការផ្លាស់ប្តូរបន្តិចបន្តួចនៃទិន្នន័យហ្វឹកហាត់ (ម៉ូដែលស្មុគស្មាញពេក ទន្ទេញចាំទាំង Noise $\epsilon$) $\implies$ **High Variance = Overfitting** (Train Error ទាបជិតសូន្យ ប៉ុន្តែ Validation Error ខ្ពស់ខ្លាំង)។
3. **Irreducible Error ($\sigma_\epsilon^2$)៖** សំឡេងរំខានធម្មជាតិក្នុងទិន្នន័យដែលគ្មានម៉ូដែលណាអាចកាត់បន្ថយឱ្យទាបជាងនេះបានឡើយ។

```
  Error
   ▲   \                                 /  Validation / Test Error (U-Shape)
   │    \                               /
   │     \          Optimal            /
   │      \        Complexity         /
   │       \          ▼              /
   │        \_________._____________/
   │         \                     /
   │          \                   /  Train Error
   │           \_________________/___________________________
   └────────────┴─────────────────┴──────────────────────────► Model Complexity
         Underfitting        Sweet Spot         Overfitting
       (High Bias, Low Var)                 (Low Bias, High Var)
```

---

### ២.៣ ម៉ូដែលតម្រែតម្រង់លីនែអ៊ែរ និងពហុធា (Linear & Polynomial Regression)

#### ១. ម៉ូដែល Linear Regression (Ordinary Least Squares — OLS)
ព្យាករណ៍តម្លៃគោលដៅជាប់ $\hat{y} \in \mathbb{R}$ ជាបន្សំលីនែអ៊ែរនៃលក្ខណៈពិសេស $\mathbf{x} = [x_1, \dots, x_d]^T$៖

$$\hat{y} = w_0 + w_1 x_1 + w_2 x_2 + \dots + w_d x_d = \mathbf{w}^T \mathbf{x} + b$$

អនុគមន៍គោលដៅគឺបង្រួម **Mean Squared Error (MSE)**៖
$$J_{\text{OLS}}(\mathbf{w}, b) = \frac{1}{N}\sum_{i=1}^{N} \big(y_i - (\mathbf{w}^T\mathbf{x}_i + b)\big)^2$$

* **ការបកស្រាយមេគុណ $w_j$៖** នៅពេលរក្សា Features ផ្សេងទៀតឱ្យថេរ ការកើនឡើង $1$ ឯកតានៃ $x_j$ ធ្វើឱ្យតម្លៃព្យាករណ៍ $\hat{y}$ ប្រែប្រួលចំនួន $w_j$ ឯកតា។
* **សម្មតិកម្មស្នូលទាំង ៤ នៃ Linear Regression (LINE)៖**
  1. **Linearity៖** ទំនាក់ទំនងរវាង $X$ និង $y$ ជាបន្ទាត់លីនែអ៊ែរ។
  2. **Independence៖** កំហុស (Residuals $e_i = y_i - \hat{y}_i$) ឯករាជ្យពីគ្នា។
  3. **Normality of Residuals៖** កំហុសដើរតាមរបាយជិត Gaussian ($\epsilon_i \sim \mathcal{N}(0, \sigma^2)$)។
  4. **Equal Variance (Homoscedasticity)៖** វ៉ារ្យង់នៃកំហុសថេរគ្រប់តម្លៃ $X$ (ព្រមទាំងគ្មាន Multicollinearity ធ្ងន់ធ្ងរ)។

#### ២. Polynomial Regression (ការចាប់យកទំនាក់ទំនងមិនមែនលីនែអ៊ែរ)
ដើម្បីបំពាក់ម៉ូដែលលើទិន្នន័យរាងកោង យើងបម្លែងលក្ខណៈពិសេសដើម $x$ ទៅជាពហុធាដឺក្រេទី $p$៖ $\phi(x) = [x, x^2, \dots, x^p]^T$ រួចប្រើ Linear Regression ដដែល៖

$$\hat{y} = w_0 + w_1 x + w_2 x^2 + \dots + w_p x^p$$

*(ចំណាំ៖ វានៅតែជា **Linear Model ធៀបនឹងប៉ារ៉ាម៉ែត្រ $\mathbf{w}$** ដូច្នេះអនុគមន៍កំហុសនៅតែជា Convex! ប៉ុន្តែប្រសិនបើជ្រើសរើសដឺក្រេ $p$ ធំពេក វានឹងបង្ក **Overfitting** ធ្ងន់ធ្ងរ និងធ្វើឱ្យចំនួន Features ផ្ទុះកើនឡើងតាមបន្សំ $\binom{d+p}{p}$)*។

---

### ២.៤ រង្វាស់វាយតម្លៃម៉ូដែលតម្រែតម្រង់ (Regression Evaluation Metrics)

| រង្វាស់ | រូបមន្តគណិតវិទ្យា | ខ្នាត | លក្ខណៈសំខាន់ និងពេលណាគួរប្រើ |
| :--- | :---: | :---: | :--- |
| **MAE** | $\frac{1}{N}\sum_{i=1}^N \vert y_i - \hat{y}_i \vert$ | ដូច $y$ | **ធន់នឹង Outliers** — ពិន័យកំហុសស្មើគ្នាតាមលីនែអ៊ែរ (ងាយពន្យល់អ្នកគ្រប់គ្រង) |
| **MSE** | $\frac{1}{N}\sum_{i=1}^N (y_i - \hat{y}_i)^2$ | ការ៉េនៃ $y$ | មានដេរីវេរលូន (ល្អសម្រាប់ Optimization), ពិន័យកំហុសធំៗយ៉ាងធ្ងន់ធ្ងរ |
| **RMSE** | $\sqrt{\frac{1}{N}\sum_{i=1}^N (y_i - \hat{y}_i)^2}$ | ដូច $y$ | ដកឫសការ៉េពី MSE ដើម្បីត្រឡប់មកខ្នាតដើមរបស់ $y$ (រសើបនឹង Outliers) |
| **$R^2$ (R-Squared)** | $1 - \frac{\sum (y_i - \hat{y}_i)^2}{\sum (y_i - \bar{y})^2}$ | គ្មានខ្នាត $(-\infty, 1]$ | ភាគរយនៃវ៉ារ្យង់របស់ $y$ ដែលម៉ូដែលពន្យល់បាន ($1.0$ = ល្អឥតខ្ចោះ, $0$ = ស្មើទស្សន៍ទាយមធ្យម $\bar{y}$, $< 0$ = អន់ជាងមធ្យម!) |
| **Adjusted $R^2$** | $1 - (1 - R^2)\frac{N - 1}{N - d - 1}$ | គ្មានខ្នាត | **ពិន័យការបន្ថែម Features ឥតប្រយោជន៍** (ខុសពី $R^2$ ធម្មតាដែលកើនជានិច្ចពេលបន្ថែម Features) |

---

### ២.៥ Regularized Regression: Ridge ($L_2$), Lasso ($L_1$) និង ElasticNet

នៅពេលម៉ូដែលមាន Features ច្រើន មាន Multicollinearity ឬមាន Polynomial Degree ខ្ពស់ ទម្ងន់ OLS ($\hat{\mathbf{w}}$) មាននិន្នាការផ្ទុះធំខ្លាំង (High Variance / Overfitting)។ យើងបន្ថែមតួពិន័យ (Penalty Term ដោយគ្រប់គ្រងកម្លាំងតាម Hyperparameter $\alpha \ge 0$) ទៅលើទម្ងន់ $\mathbf{w}$ **(មិនដាក់លើ Bias $b$)**៖

1. **Ridge Regression ($L_2$ Regularization)៖**
   $$J_{\text{Ridge}}(\mathbf{w}, b) = \frac{1}{N}\sum_{i=1}^{N} (y_i - \hat{y}_i)^2 + \alpha \Vert\mathbf{w}\Vert_2^2$$
   * **លក្ខណៈ៖** បង្រួមទម្ងន់ទាំងអស់ឱ្យតូចជិតសូន្យ (Weight Shrinkage) ប៉ុន្តែ **មិនធ្វើឱ្យស្មើសូន្យពិតប្រាកដទេ**។ ល្អបំផុតពេលមាន **Multicollinearity** និង Features ភាគច្រើនសុទ្ធតែមានប្រយោជន៍។

2. **Lasso Regression ($L_1$ Regularization — Least Absolute Shrinkage and Selection Operator)៖**
   $$J_{\text{Lasso}}(\mathbf{w}, b) = \frac{1}{N}\sum_{i=1}^{N} (y_i - \hat{y}_i)^2 + \alpha \Vert\mathbf{w}\Vert_1$$
   * **លក្ខណៈ៖** ដោយសារតំបន់លក្ខខណ្ឌ $L_1$ មានរាងជា **ចតុកោណស្មើមានជ្រុងស្រួច (Diamond Corners)** នៅលើអ័ក្សកូអរដោនេ ខ្សែកោងកម្រិត MSE ងាយប៉ះត្រង់ជ្រុងនោះ ធ្វើឱ្យទម្ងន់នៃ Features ឥតប្រយោជន៍ក្លាយជា **$0$ ពិតប្រាកដ (Sparsity)** $\implies$ ធ្វើ **Automatic Feature Selection**!

3. **ElasticNet ($L_1 + L_2$ Combined)៖**
   $$J_{\text{ElasticNet}}(\mathbf{w}, b) = \frac{1}{N}\sum_{i=1}^{N} (y_i - \hat{y}_i)^2 + \alpha \left[ \rho \Vert\mathbf{w}\Vert_1 + \frac{1 - \rho}{2}\Vert\mathbf{w}\Vert_2^2 \right]$$
   ដែល $\rho \in [0, 1]$ (`l1_ratio` ក្នុង Scikit-Learn)។ វារួមបញ្ចូលគុណសម្បត្តិទាំងពីរ៖ អាចធ្វើ Feature Selection ដូច Lasso និងដោះស្រាយក្រុម Features ដែលមានកូរ៉េឡាស្យុងខ្ពស់បានល្អដូច Ridge!

> **វិធានដាច់ខាតមុនប្រើ Ridge, Lasso ឬ ElasticNet៖**
> **ត្រូវតែធ្វើ Feature Scaling (`StandardScaler`) ជានិច្ច!** ប្រសិនបើ Feature $A$ មានខ្នាតរាប់ពាន់ ($w_A$ តូច) និង Feature $B$ មានខ្នាត $0.01$ ($w_B$ ធំ) នោះតួពិន័យ $\alpha\Vert\mathbf{w}\Vert$ នឹងដាក់ពិន័យមិនស្មើភាពគ្នាទៅលើ Feature $B$!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការពិសោធន៍ Bias–Variance Tradeoff លើ Polynomial Regression (Degree $1 \to 15$)

```python
import numpy as np
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_squared_error
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import PolynomialFeatures, StandardScaler

# ១. បង្កើតទិន្នន័យមិនមែនលីនែអ៊ែរពិតប្រាកដ: y = sin(1.5 * pi * x) + Gaussian Noise
rng = np.random.default_rng(42)
N = 120
X = np.sort(rng.uniform(0.0, 1.0, size=(N, 1)), axis=0)
y = np.sin(1.5 * np.pi * X[:, 0]) + rng.normal(0.0, 0.25, size=N)

X_train, X_val, y_train, y_val = train_test_split(X, y, test_size=0.30, random_state=42)

print("=== Bias-Variance Tradeoff: Polynomial Regression (Degree 1 -> 15) ===")
print(f"{'Degree':>6} | {'Train RMSE':>10} | {'Val RMSE':>10} | {'Diagnosis'}")
print("-" * 55)

for deg in [1, 2, 3, 5, 9, 15]:
    pipe = Pipeline([
        ("poly", PolynomialFeatures(degree=deg, include_bias=False)),
        ("scaler", StandardScaler()),
        ("ols", LinearRegression()),
    ])
    pipe.fit(X_train, y_train)
    tr_rmse = float(np.sqrt(mean_squared_error(y_train, pipe.predict(X_train))))
    va_rmse = float(np.sqrt(mean_squared_error(y_val, pipe.predict(X_val))))

    if deg <= 2:
        status = "Underfitting (High Bias)"
    elif deg <= 5:
        status = "Good Fit (Sweet Spot!)"
    else:
        status = "Overfitting (High Variance)"
    print(f"{deg:6d} | {tr_rmse:10.4f} | {va_rmse:10.4f} | {status}")
```

---

### ៣.២ ប្រៀបធៀប OLS ធៀបនឹង Ridge ($L_2$), Lasso ($L_1$) និង ElasticNet លើទិន្នន័យ High-Dimensional

ឧទាហរណ៍ខាងក្រោមបង្កើតទិន្នន័យដែលមាន $30$ Features ប៉ុន្តែមាន **តែ $5$ Features ដំបូងប៉ុណ្ណោះ** ដែលពិតជាមានឥទ្ធិពលលើ $y$ (ចំណែក $25$ Features ទៀតជា Noise ឥតប្រយោជន៍ និងមាន Multicollinearity)៖

```python
import numpy as np
from sklearn.linear_model import ElasticNetCV, LassoCV, LinearRegression, RidgeCV
from sklearn.metrics import mean_absolute_error, mean_squared_error, r2_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

rng = np.random.default_rng(42)
N, d = 150, 30
X = rng.standard_normal((N, d))
# បន្ថែម Multicollinearity រវាងជួរឈរ 0 និង 1
X[:, 1] = 0.92 * X[:, 0] + 0.15 * rng.standard_normal(N)

# មានតែ 5 Features ដំបូងប៉ុណ្ណោះដែលមានទម្ងន់ពិត (Sparse Ground Truth!)
true_w = np.zeros(d)
true_w[:5] = [4.0, 2.5, -3.5, 2.0, -1.8]
y = 10.0 + X @ true_w + rng.normal(0.0, 2.0, size=N)

X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.30, random_state=42)

# ប្រើ *CV Models ដើម្បីស្វែងរក Hyperparameter alpha ល្អបំផុតដោយស្វ័យប្រវត្តិតាម 5-Fold CV!
models = {
    "OLS (No Reg)": LinearRegression(),
    "RidgeCV (L2)": RidgeCV(alphas=np.logspace(-2, 3, 50), cv=5),
    "LassoCV (L1)": LassoCV(alphas=np.logspace(-3, 1, 50), cv=5, random_state=42),
    "ElasticNetCV": ElasticNetCV(l1_ratio=[0.1, 0.5, 0.8, 0.95], cv=5, random_state=42),
}

print("=== Model Comparison (N_train=105, d=30, Only 5 True Features) ===")
print(f"{'Model':14} | {'Test RMSE':>9} | {'Test MAE':>8} | {'Test R^2':>8} | {'Non-Zero Coefs':>14}")
print("-" * 68)

for name, est in models.items():
    pipe = Pipeline([
        ("scaler", StandardScaler()),  # ចាំបាច់បំផុតសម្រាប់ Ridge / Lasso / ElasticNet!
        ("reg", est),
    ])
    pipe.fit(X_tr, y_tr)
    preds = pipe.predict(X_te)

    rmse = float(np.sqrt(mean_squared_error(y_te, preds)))
    mae = float(mean_absolute_error(y_te, preds))
    r2 = float(r2_score(y_te, preds))
    coefs = pipe.named_steps["reg"].coef_
    non_zero = int(np.sum(np.abs(coefs) > 1e-4))
    print(f"{name:14} | {rmse:9.4f} | {mae:8.4f} | {r2:8.4f} | {non_zero:8d} / {d}")
```

* **ការសង្កេតលទ្ធផល៖** `OLS` រក្សាទុកទម្ងន់ទាំង $30/30$ និងមាន Test RMSE ខ្ពស់ជាងគេ (Overfitting)។ `RidgeCV` កាត់បន្ថយ Test RMSE បានល្អតែនៅរក្សា $30/30$ Features។ ចំណែក **`LassoCV` និង `ElasticNetCV`** ទទួលបាន Test RMSE ទាបបំផុត និងកាត់ទម្ងន់ Features ឥតប្រយោជន៍ភាគច្រើនទៅជា **$0$ ពិតប្រាកដ** ដោយស្វ័យប្រវត្តិ!

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Generalization** គឺជាគោលដៅពិតប្រាកដនៃ ML ដោយត្រូវបំបែកទិន្នន័យជា **Train / Validation / Test** យ៉ាងតឹងរ៉ឹង។
* **Bias–Variance Tradeoff** បំបែកកំហុសជា $\text{Bias}^2 + \text{Variance} + \sigma_\epsilon^2$៖ **High Bias** បង្ក Underfitting (ដោះស្រាយដោយបង្កើនភាពស្មុគស្មាញ/Features) ចំណែក **High Variance** បង្ក Overfitting (ដោះស្រាយដោយបន្ថែមទិន្នន័យ ឬប្រើ Regularization)។
* **រង្វាស់តម្រែតម្រង់៖** ប្រើ **MAE** ពេលមាន Outliers, ប្រើ **RMSE** ពេលចង់ពិន័យកំហុសធំៗ និងប្រើ **Adjusted $R^2$** ពេលប្រៀបធៀបម៉ូដែលដែលមានចំនួន Features ខុសគ្នា។
* **Regularization (ត្រូវតែភ្ជាប់ `StandardScaler` ក្នុង `Pipeline` ជានិច្ច)៖** **Ridge ($L_2$)** ល្អសម្រាប់ Multicollinearity, **Lasso ($L_1$)** បង្កើត Sparsity / Feature Selection និង **ElasticNet** រួមបញ្ចូលគុណសម្បត្តិទាំងពីរ។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. វិស្វករម្នាក់ហ្វឹកហាត់ម៉ូដែល Polynomial Regression ហើយទទួលបានលទ្ធផល $2$ ករណីខាងក្រោម (កំហុស Irreducible Error $\approx 0.25$)៖
   * **ម៉ូដែល A:** Train RMSE $= 0.85$, Validation RMSE $= 0.88$
   * **ម៉ូដែល B:** Train RMSE $= 0.04$, Validation RMSE $= 1.42$
   * ចូរធ្វើរោគវិនិច្ឆ័យម៉ូដែលនីមួយៗ (High Bias ឬ High Variance?) និងស្នើវិធីដោះស្រាយជាក់លាក់ចំនួន $2$ សម្រាប់ម៉ូដែលនីមួយៗ។
2. ហេតុអ្វីបានជា **Lasso ($L_1$)** អាចរុញមេគុណទម្ងន់ $w_j$ នៃ Features ឥតប្រយោជន៍ឱ្យស្មើ **$0$ ពិតប្រាកដ** ខណៈ **Ridge ($L_2$)** គ្រាន់តែបង្រួម $w_j$ ឱ្យតូចជិតសូន្យតែមិនស្មើសូន្យ?
3. ហេតុអ្វីបានជាវិស្វករ **ត្រូវតែធ្វើ Feature Scaling (`StandardScaler`)** មុននឹងហ្វឹកហាត់ម៉ូដែល Ridge, Lasso ឬ ElasticNet?
4. ហេតុអ្វីបានជា $R^2$ ធម្មតាអាចបំភ័ន្តភ្នែកនៅពេលយើងបន្ថែម Features ចៃដន្យ (Random Noise Columns) ចូលទៅក្នុង Linear Regression? តើ **Adjusted $R^2$** ដោះស្រាយបញ្ហានេះយ៉ាងដូចម្តេច?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Scale-Unbalanced Ridge Penalty)៖** និស្សិតម្នាក់ហ្វឹកហាត់ `Ridge(alpha=10.0)` លើតារាងទិន្នន័យតម្លៃផ្ទះដែលមាន Feature ទី ១ `area_sqm` (ចន្លោះ $[40, 300]$) និង Feature ទី ២ `num_bedrooms` (ចន្លោះ $[1, 5]$) **ដោយភ្លេចប្រើ `StandardScaler`**។ គាត់សង្កេតឃើញថា `Ridge` បង្រួមទម្ងន់ `num_bedrooms` ខ្លាំងពេក ប៉ុន្តែស្ទើរមិនប៉ះពាល់ `area_sqm` ឡើយ។
* **សំណួរ៖** ពន្យល់តាមគណិតវិទ្យាពីមូលហេតុដែល Ridge ដាក់ពិន័យមិនស្មើភាពគ្នាពេលខ្វះ Scaling និងបង្ហាញវិធីកែដោយប្រើ `Pipeline`។

**ករណីទី ២ (`R^2` អវិជ្ជមានលើ Test Set!)៖** និស្សិតម្នាក់គណនា `r2_score(y_test, y_pred)` លើម៉ូដែល Polynomial Degree 12 ហើយទទួលបាន **`R^2 = -3.45`**។ គាត់គិតថា Scikit-Learn មាន Bug ព្រោះគាត់យល់ថា $R^2$ ជាការ៉េមិនអាចអវិជ្ជមានបានទេ។
* **សំណួរ៖** តើ `r2_score` អាចមានតម្លៃអវិជ្ជមានដែរឬទេ? ពន្យល់តាមរូបមន្ត $R^2 = 1 - \frac{\text{SS}_{\text{res}}}{\text{SS}_{\text{tot}}}$ ថា `R^2 = -3.45` មានន័យយ៉ាងដូចម្តេចចំពោះគុណភាពម៉ូដែល។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការសង្គ្រោះ Polynomial Degree 15 ពី Overfitting ដោយប្រើ RidgeCV)៖**
   * ប្រើទិន្នន័យ `X_train, X_val, y_train, y_val` ពីផ្នែក ៣.១ (`y = sin(1.5*pi*x) + noise`)។
   * ប្រៀបធៀប **Validation RMSE** និងទំហំណមទម្ងន់ $\Vert\mathbf{w}\Vert_2$ រវាង៖
     1. `PolynomialFeatures(degree=15)` + `StandardScaler()` + `LinearRegression()` (Overfit ធ្ងន់ធ្ងរ)
     2. `PolynomialFeatures(degree=15)` + `StandardScaler()` + `RidgeCV(alphas=np.logspace(-4, 3, 50), cv=5)`
   * បង្ហាញថាការបន្ថែម $L_2$ Regularization អាចសង្គ្រោះម៉ូដែលដឺក្រេ ១៥ ឱ្យមាន Validation RMSE ទាបវិញបាន!
2. **លំហាត់ទី ២ (ការផ្ទៀងផ្ទាត់ $R^2$ ធៀបនឹង Adjusted $R^2$ ពេលបន្ថែម Random Noise Features)៖**
   * បង្កើតទិន្នន័យ $N = 80$ គំរូដែល $y = 3x_1 - 2x_2 + \epsilon$ ($2$ Features ពិត)។
   * សរសេរអនុគមន៍ `adjusted_r2(r2: float, n: int, d: int) -> float` រួចបន្ថែម Random Noise Features ជាបន្តបន្ទាប់ ($0, 5, 15, 30$ ជួរឈរឥតប្រយោជន៍) ហើយបង្ហាញតារាងប្រៀបធៀប **Train $R^2$** ធៀបនឹង **Train Adjusted $R^2$**។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការវិនិច្ឆ័យម៉ូដែល៖
   * **ម៉ូដែល A (Underfitting / High Bias)៖** ទាំង Train និង Val RMSE ខ្ពស់ឆ្ងាយពី Irreducible Error ($0.25$)។ *វិធីដោះស្រាយ៖* បង្កើនភាពស្មុគស្មាញម៉ូដែល (បង្កើន Polynomial Degree ឬប្តូរទៅ Non-Linear Model) និងបន្ថែម Features ល្អៗ (ឬបន្ថយ Regularization $\alpha$)។
   * **ម៉ូដែល B (Overfitting / High Variance)៖** Train RMSE ទាបខ្លាំង ($0.04$) ប៉ុន្តែ Val RMSE ផ្ទុះខ្ពស់ ($1.42$)។ *វិធីដោះស្រាយ៖* បន្ថែមទិន្នន័យហ្វឹកហាត់, បន្ថយភាពស្មុគស្មាញ (បន្ថយ Degree) ឬប្រើ **Regularization (Ridge/Lasso/ElasticNet)**។
2. តាមធរណីមាត្រ ព្រំដែនលក្ខខណ្ឌ $L_1$ ($\vert w_1 \vert + \vert w_2 \vert \le C$) មានជ្រុងស្រួចស្ថិតនៅលើអ័ក្សកូអរដោនេ (ដែលអថេរមួយស្មើ $0$) ចំណែកព្រំដែន $L_2$ ($w_1^2 + w_2^2 \le C$) ជារង្វង់រលោងគ្មានជ្រុង។ នៅពេលខ្សែកោងកម្រិតរាងអេលីបនៃ MSE រីកមកប៉ះព្រំដែន វាងាយប៉ះត្រង់ជ្រុងនៃ $L_1$ ធ្វើឱ្យ $w_j = 0$ ពិតប្រាកដ។
3. តួពិន័យ $\alpha\sum w_j^2$ ឬ $\alpha\sum\vert w_j \vert$ ពឹងផ្អែកលើ **ទំហំតួលេខនៃ $w_j$**។ បើ Features មានខ្នាតខុសគ្នា (ឧ. ម៉ែត្រ ធៀបនឹង គីឡូម៉ែត្រ) មេគុណ $w_j$ នៃ Feature ខ្នាតតូចត្រូវមានតម្លៃធំដើម្បីបង្កើតឥទ្ធិពលស្មើគ្នា ដែលធ្វើឱ្យវាត្រូវទទួលពិន័យ Regularization ធ្ងន់ធ្ងរជាង Feature ខ្នាតធំដោយអយុត្តិធម៌។
4. ក្នុង OLS ការបន្ថែម Feature ថ្មីណាមួយ (ទោះជា Noise សុទ្ធ) មិនដែលធ្វើឱ្យ Train $\text{SS}_{\text{res}}$ កើនឡើងទេ (យ៉ាងអន់បំផុតម៉ូដែលកំណត់ $w_{\text{new}} = 0$) ដូច្នេះ Train $R^2$ តែងតែកើន ឬនៅដដែលជានិច្ច។ **Adjusted $R^2$** ដាក់កត្តាពិន័យ $\frac{N - 1}{N - d - 1}$ ដែលធ្វើឱ្យតម្លៃវា **ធ្លាក់ចុះ** ប្រសិនបើ Feature ថ្មីមិនបានជួយកាត់បន្ថយកំហុសឱ្យសមនឹងការបាត់បង់ Degrees of Freedom ឡើយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** `num_bedrooms` មានតម្លៃតូច ($1$–$5$) ដូច្នេះទម្ងន់ពិតរបស់វាធំ (ឧ. $\$20,000$/បន្ទប់) ចំណែក `area_sqm` មានតម្លៃធំ ($40$–$300$) ដូច្នេះទម្ងន់ពិតតូចជាង (ឧ. $\$1,000$/ម៉ែត្រការ៉េ)។ ពេលគ្មាន Scaling, Ridge ពិន័យ $w_{\text{bed}}^2 = (20,000)^2$ ធ្ងន់ជាង $w_{\text{area}}^2 = (1,000)^2$ ដល់ $400$ ដង! **ដំណោះស្រាយ៖** ដាក់ `Pipeline([("scaler", StandardScaler()), ("ridge", Ridge(alpha=10.0))])`។
2. **ករណីទី ២៖** **បាទ/ចាស `r2_score` អាចអវិជ្ជមានបាន!** ក្នុងរូបមន្ត $R^2 = 1 - \frac{\text{SS}_{\text{res}}}{\text{SS}_{\text{tot}}}$ នៅពេលម៉ូដែល Overfit ខ្លាំងលើ Test Set ធ្វើឱ្យផលបូកការ៉េកំហុសព្យាករណ៍ ($\text{SS}_{\text{res}}$) ធំជាងវ៉ារ្យង់សរុប ($\text{SS}_{\text{tot}}$) ដល់ $4.45$ ដង ($1 - 4.45 = -3.45$)។ នេះមានន័យថាម៉ូដែលទស្សន៍ទាយ **អន់ជាងការគ្រាន់តែទស្សន៍ទាយតម្លៃមធ្យម $\bar{y}$ ទៅទៀត!**

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.linear_model import LinearRegression, RidgeCV
from sklearn.metrics import mean_squared_error, r2_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import PolynomialFeatures, StandardScaler

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ សង្គ្រោះ Polynomial Degree 15 ដោយ RidgeCV ---
X = np.sort(rng.uniform(0.0, 1.0, size=(120, 1)), axis=0)
y = np.sin(1.5 * np.pi * X[:, 0]) + rng.normal(0.0, 0.25, size=120)
X_tr, X_val, y_tr, y_val = train_test_split(X, y, test_size=0.30, random_state=42)

ols_deg15 = Pipeline([
    ("poly", PolynomialFeatures(degree=15, include_bias=False)),
    ("scaler", StandardScaler()),
    ("reg", LinearRegression()),
]).fit(X_tr, y_tr)

ridge_deg15 = Pipeline([
    ("poly", PolynomialFeatures(degree=15, include_bias=False)),
    ("scaler", StandardScaler()),
    ("reg", RidgeCV(alphas=np.logspace(-4, 3, 50), cv=5)),
]).fit(X_tr, y_tr)

print("=== Lab 1: Rescuing Degree-15 Polynomial with RidgeCV ===")
for label, m in [("OLS (Degree 15)  ", ols_deg15), ("RidgeCV (Deg 15) ", ridge_deg15)]:
    val_rmse = float(np.sqrt(mean_squared_error(y_val, m.predict(X_val))))
    w_norm = float(np.linalg.norm(m.named_steps["reg"].coef_))
    print(f"  {label} | Val RMSE: {val_rmse:8.4f} | ||w||_2: {w_norm:14.2f}")
print(f"  Best RidgeCV alpha chosen: {ridge_deg15.named_steps['reg'].alpha_:.5f}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ R^2 vs Adjusted R^2 ពេលបន្ថែម Noise Features ---
def adjusted_r2(r2: float, n: int, d: int) -> float:
    return 1.0 - (1.0 - r2) * (n - 1) / (n - d - 1)

N_s = 80
X_true = rng.standard_normal((N_s, 2))
y_s = 3.0 * X_true[:, 0] - 2.0 * X_true[:, 1] + rng.normal(0.0, 1.5, size=N_s)

print("=== Lab 2: Train R^2 vs Adjusted R^2 as Random Noise Features Increase ===")
for n_noise in [0, 5, 15, 30]:
    X_aug = np.hstack([X_true, rng.standard_normal((N_s, n_noise))]) if n_noise > 0 else X_true
    ols = LinearRegression().fit(X_aug, y_s)
    r2_val = float(r2_score(y_s, ols.predict(X_aug)))
    adj_r2 = adjusted_r2(r2_val, n=N_s, d=X_aug.shape[1])
    print(f"  Noise Cols: {n_noise:2d} (Total d={X_aug.shape[1]:2d}) | Train R^2: {r2_val:.4f} (កើនក្លែងក្លាយ!) | Adj R^2: {adj_r2:.4f}")
```