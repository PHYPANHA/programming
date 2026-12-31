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

### មេរៀនទី ៧.៣៖ Support Vector Machines (SVM), Kernel Trick និង k-Nearest Neighbors (kNN)
*(Support Vector Machines, The Kernel Trick, and k-Nearest Neighbors)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីគោលការណ៍ធរណីមាត្រ និងគណិតវិទ្យានៃ Support Vector Machines (SVM)** រួមមាន **Maximum Margin Hyperplane**, **Support Vectors**, **Soft-Margin Slack Variables ($\xi_i$)**, **Hinge Loss** និងឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រ $C$។
2. **បកស្រាយ និងអនុវត្តបច្ចេកទេស Kernel Trick** ($K(\mathbf{x}, \mathbf{z}) = \phi(\mathbf{x})^T\phi(\mathbf{z})$) សម្រាប់បំបែកទិន្នន័យមិនមែនលីនែអ៊ែរ ដោយប្រើ **Linear**, **Polynomial** និង **RBF (Gaussian) Kernel** ព្រមទាំងយល់ច្បាស់ពីតួនាទីនៃប៉ារ៉ាម៉ែត្រ $\gamma$ និង $C$ លើ Bias–Variance Tradeoff។
3. **ពន្យល់ពីយន្តការ Non-Parametric Lazy Learning នៃ k-Nearest Neighbors (kNN)** ទាំងសម្រាប់ Classification និង Regression, ជម្រើសចម្ងាយវ៉ិចទ័រ (Euclidean, Manhattan, Cosine), ឥទ្ធិពលនៃ $k$, **Curse of Dimensionality** និងភាពស្មុគស្មាញគណនា ($O(N \cdot d)$ vs. KD-Tree / Ball-Tree)។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`SVC`, `LinearSVC`, `KNeighborsClassifier`, `GridSearchCV`, `Pipeline`)** ដើម្បីហ្វឹកហាត់ លៃតម្រូវ Hyperparameters និងជ្រើសរើសម៉ូដែលសមស្របតាមទំហំ និងរចនាសម្ព័ន្ធទិន្នន័យ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៧.២ **Logistic Regression** ព្យាយាមរកប្លង់លីនែអ៊ែរដោយបង្រួម Cross-Entropy Loss លើគ្រប់ចំណុចទិន្នន័យទាំងអស់។ ប៉ុន្តែនៅពេលទិន្នន័យមានរចនាសម្ព័ន្ធ **មិនមែនលីនែអ៊ែរ (Non-Linear Boundaries)** ដូចជារាងរង្វង់ត្រួតគ្នា ឬរាងអឌ្ឍចន្ទ ម៉ូដែលលីនែអ៊ែរសាមញ្ញនឹងជួបបញ្ហា Underfitting ធ្ងន់ធ្ងរ។ មេរៀននេះណែនាំក្បួនដោះស្រាយក្លាស៊ីកដ៏មានអានុភាព $2$ ដែលអាចបង្កើតព្រំដែនមិនមែនលីនែអ៊ែរបានយ៉ាងបត់បែនគឺ **Support Vector Machines (SVM)** និង **k-Nearest Neighbors (kNN)**។

---

### ២.១ Maximum Margin Classifier និង Soft-Margin Linear SVM

#### ១. គំនិតស្នូល៖ បង្កើនគម្លាតសុវត្ថិភាពឱ្យធំបំផុត (Maximum Margin)
ឧបមាថាស្លាកថ្នាក់ Binary កំណត់ជា $y_i \in \{-1, +1\}$។ មានប្លង់ត្រង់ (Hyperplanes) $\mathbf{w}^T\mathbf{x} + b = 0$ ច្រើនរាប់មិនអស់ដែលអាចបែងចែកថ្នាក់ទាំងពីរដាច់ពីគ្នា។ **SVM** ជ្រើសរើសប្លង់តែមួយគត់ដែលមាន **គម្លាតសុវត្ថិភាព (Margin)** ធំបំផុតរវាងប្លង់សម្រេចចិត្ត និងចំណុចទិន្នន័យដែលនៅជិតប្លង់នោះបំផុត។

* ចំណុចដែលស្ថិតនៅជាប់នឹងគែមនៃ Margin ($\mathbf{w}^T\mathbf{x}_i + b = \pm 1$) ហៅថា **Support Vectors**។
* ចម្ងាយពីប្លង់កណ្តាលទៅគែមម្ខាងគឺ $\frac{1}{\Vert\mathbf{w}\Vert_2}$ ដូច្នេះ **ទទឹង Margin សរុប** គឺ៖
  $$\text{Margin} = \frac{2}{\Vert\mathbf{w}\Vert_2}$$
* ការពង្រីក $\frac{2}{\Vert\mathbf{w}\Vert_2}$ ឱ្យធំបំផុត សមមូលនឹងការបង្រួម $\frac{1}{2}\Vert\mathbf{w}\Vert_2^2$ ឱ្យតូចបំផុត!

```
  Class (+1):   +     +       [Support Vector]
                           /   +
  Upper Gutter:       - - / - - - - -  (w^T x + b = +1)
                         /  ^
  Decision Boundary:   -/---|-- Margin = 2 / ||w||_2
                       /    v
  Lower Gutter:    - -/- - - - - - -   (w^T x + b = -1)
                     /   -
  Class (-1):   -       -   [Support Vector]
```

> **លក្ខណៈពិសេសនៃ Support Vectors៖** ព្រំដែនសម្រេចចិត្តរបស់ SVM ពឹងផ្អែក **តែលើ Support Vectors** ប៉ុណ្ណោះ! ប្រសិនបើយើងលុប ឬផ្លាស់ទីចំណុចដែលនៅឆ្ងាយពី Margin ចោល ប្លង់សម្រេចចិត្តរបស់ SVM **មិនផ្លាស់ប្តូរសូម្បីតែបន្តិចឡើយ**។

#### ២. Soft-Margin SVM និង Hinge Loss (សម្រាប់ទិន្នន័យពិភពពិតដែលមាន Noise / Overlap)
ក្នុងការពិត ទិន្នន័យកម្របំបែកដាច់ស្រឡះ $100\%$ ណាស់ (មាន Outliers ឬត្រួតគ្នា)។ **Soft-Margin SVM** អនុញ្ញាតឱ្យមានការបំពាន Margin ខ្លះៗតាមរយៈ **Slack Variables ($\xi_i \ge 0$)**៖

$$\min_{\mathbf{w}, b, \boldsymbol{\xi}} \frac{1}{2}\Vert\mathbf{w}\Vert_2^2 + C \sum_{i=1}^{N} \xi_i \qquad \text{subject to} \quad y_i(\mathbf{w}^T\mathbf{x}_i + b) \ge 1 - \xi_i, \quad \xi_i \ge 0$$

ដោយជំនួស $\xi_i = \max\big(0, \; 1 - y_i(\mathbf{w}^T\mathbf{x}_i + b)\big)$ សមីការខាងលើសមមូលនឹងការបង្រួម **Hinge Loss + $L_2$ Regularization**៖

$$J_{\text{SVM}}(\mathbf{w}, b) = \frac{1}{2}\Vert\mathbf{w}\Vert_2^2 + C \sum_{i=1}^{N} \max\Big(0, \; 1 - y_i(\mathbf{w}^T\mathbf{x}_i + b)\Big)$$

* **ឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រ $C > 0$ (Margin vs. Error Trade-off)៖**
  * **$C$ តូច (ឧ. $C = 0.01$)៖** អនុញ្ញាតឱ្យមានការបំពាន Margin ច្រើនដើម្បីបាន **Margin ធំទូលាយ** $\implies$ Regularization ខ្លាំង (Low Variance, ហានិភ័យ Underfitting)។
  * **$C$ ធំ (ឧ. $C = 1000$)៖** ពិន័យយ៉ាងធ្ងន់ធ្ងរចំពោះរាល់ការបំពាន $\implies$ **Margin ចង្អៀត** ព្យាយាមបំបែកគ្រប់ចំណុច Train ឱ្យត្រូវទាំងអស់ (Low Bias, ហានិភ័យ Overfitting)។

---

### ២.២ Non-Linear SVM និងបច្ចេកទេស Kernel Trick

ដើម្បីបំបែកទិន្នន័យមិនមែនលីនែអ៊ែរ យើងអាចបញ្ជូនវ៉ិចទ័រដើម $\mathbf{x} \in \mathbb{R}^d$ ទៅកាន់លំហវិមាត្រខ្ពស់ $\phi(\mathbf{x}) \in \mathbb{R}^D$ ($D \gg d$ ឬសូម្បី $D = \infty$) ដែលក្នុងលំហថ្មីនោះទិន្នន័យអាចបំបែកបានដោយប្លង់ត្រង់!

ប៉ុន្តែការគណនា $\phi(\mathbf{x})$ ដោយផ្ទាល់ចំណាយពេល និងអង្គចងចាំធំមហាសាល។ តាមទម្រង់គូ (Dual Formulation ដោយប្រើ Lagrange Multipliers ពីជំពូកទី ២) ក្បួនដោះស្រាយ SVM មិនដែលត្រូវការ $\phi(\mathbf{x})$ ដាច់ដោយឡែកទេ — វាត្រូវការតែ **ផលគុណស្កាលែ $\phi(\mathbf{x}_i)^T\phi(\mathbf{x}_j)$** ប៉ុណ្ណោះ!

> **The Kernel Trick៖** ជំនួសឱ្យការបម្លែង $\mathbf{x} \to \phi(\mathbf{x})$ ទៅលំហវិមាត្រខ្ពស់ យើងប្រើ **អនុគមន៍ Kernel $K(\mathbf{x}, \mathbf{z})$** ដែលគណនាផលគុណស្កាលែក្នុងលំហវិមាត្រខ្ពស់នោះ **ដោយផ្ទាល់លើវ៉ិចទ័រដើម $\mathbf{x}, \mathbf{z} \in \mathbb{R}^d$** ក្នុងពេលលឿនបំផុត៖
> $$K(\mathbf{x}, \mathbf{z}) = \phi(\mathbf{x})^T \phi(\mathbf{z})$$

#### អនុគមន៍ Kernel ស្នូលទាំង ៣ ក្នុង Scikit-Learn

| ប្រភេទ Kernel | រូបមន្តគណិតវិទ្យា $K(\mathbf{x}, \mathbf{z})$ | Hyperparameters | ពេលណាគួរប្រើ? |
| :--- | :---: | :---: | :--- |
| **Linear Kernel** | $\mathbf{x}^T \mathbf{z}$ | $C$ | ទិន្នន័យវិមាត្រខ្ពស់ខ្លាំង ($d \gg N$ ដូចជា TF-IDF Text) — ប្រើ `LinearSVC` លឿនជាង `SVC(kernel="linear")`! |
| **Polynomial Kernel** | $(\gamma\,\mathbf{x}^T \mathbf{z} + r)^p$ | $C, \; p$ (`degree`), $\gamma, r$ | ទិន្នន័យដែលមាន Feature Interactions កម្រិតពហុធាច្បាស់លាស់ (ឧ. $p = 2, 3$) |
| **RBF (Gaussian) Kernel** | $\exp\!\left(-\gamma \Vert\mathbf{x} - \mathbf{z}\Vert_2^2\right)$ | $C, \; \gamma$ (`gamma`) | **ជម្រើសលំនាំដើមដ៏ខ្លាំងបំផុត** សម្រាប់ទិន្នន័យ Non-Linear ទូទៅ (បញ្ជូនទៅលំហវិមាត្រ $\infty$!) |

#### ឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រ $\gamma$ (Gamma) ក្នុង RBF Kernel
$\gamma = \frac{1}{2\sigma^2}$ កំណត់ **កាំឥទ្ធិពល (Radius of Influence)** នៃចំណុច Support Vector នីមួយៗ៖
* **$\gamma$ តូច (ឧ. `0.001`)៖** កាំឥទ្ធិពលធំទូលាយ $\implies$ ព្រំដែនសម្រេចចិត្ត **រលូនស្ទើរដូចបន្ទាត់ត្រង់** (High Bias / ហានិភ័យ Underfitting)។
* **$\gamma$ ធំពេក (ឧ. `100.0`)៖** កាំឥទ្ធិពលតូចចង្អៀត $\implies$ ព្រំដែនព័ទ្ធជុំវិញចំណុច Train នីមួយៗដូច "កោះតូចៗ" (**Severe Overfitting / High Variance**)។

*(ចំណាំបច្ចេកទេស៖ SVM ដើមមិនផ្តល់ប្រូបាប៊ីលីតេទេ ប៉ុន្តែផ្តល់ចម្ងាយពីប្លង់តាម `decision_function(X)`។ ក្នុង `SVC` ដើម្បីប្រើ `predict_proba()` ត្រូវដាក់ `probability=True` ដែលអនុវត្ត **Platt Scaling** ដោយ Internal 5-Fold CV ធ្វើឱ្យការហ្វឹកហាត់យឺតជាងធម្មតា។ ចំណែកសម្រាប់ Regression យើងប្រើ `SVR` ជាមួយ $\epsilon$-insensitive tube)*។

---

### ២.៣ k-Nearest Neighbors (kNN): Non-Parametric Lazy Learning

**kNN** គឺជាក្បួនដោះស្រាយដែលសាមញ្ញ និងងាយយល់បំផុតតាមធរណីមាត្រ ប៉ុន្តែមានលក្ខណៈស្ថាបត្យកម្មខុសស្រឡះពី Logistic Regression និង SVM៖
* **Non-Parametric៖** មិនសន្មតរូបរាងសមីការគណិតវិទ្យា (គ្មានទម្ងន់ $\mathbf{w}$) ដូច្នេះវាអាចបង្កើតព្រំដែនមិនមែនលីនែអ៊ែរស្មុគស្មាញគ្រប់ប្រភេទ។
* **Lazy Learning (Instance-Based)៖** ក្នុងដំណាក់កាល `fit(X_train, y_train)` វាស្ទើរតែមិនគណនាអ្វីទាំងអស់ ពោលគឺគ្រាន់តែ **រក្សាទុកទិន្នន័យហ្វឹកហាត់ទាំងអស់ក្នុង RAM** ($O(1)$ training time)។ រាល់ការគណនាទាំងអស់កើតឡើងនៅពេល **`predict(X_test)`**!

#### ១. ក្បួនទស្សន៍ទាយនៃ kNN
នៅពេលមានចំណុចថ្មី $\mathbf{x}_q$ ក្បួន kNN ស្វែងរកសំណុំចំណុចជិតបំផុតទាំង $k$ ($\mathcal{N}_k(\mathbf{x}_q)$) តាមរង្វាស់ចម្ងាយ (Euclidean $L_2$, Manhattan $L_1$, ឬ Cosine Distance)៖
* **Classification (បោះឆ្នោតភាគច្រើន)៖** $\hat{y} = \arg\max_c \sum_{i \in \mathcal{N}_k(\mathbf{x}_q)} w_i \cdot \mathbb{I}(y_i = c)$
* **Regression (មធ្យមភាគទម្ងន់)៖** $\hat{y} = \frac{\sum_{i \in \mathcal{N}_k(\mathbf{x}_q)} w_i y_i}{\sum_{i \in \mathcal{N}_k(\mathbf{x}_q)} w_i}$
  *(ជាមួយ `weights="uniform"` គ្រប់ចំណុចមាន $w_i = 1$; ជាមួយ `weights="distance"` ចំណុចជិតជាងមានទម្ងន់ធំជាង $w_i = \frac{1}{d(\mathbf{x}_q, \mathbf{x}_i) + \epsilon}$)*។

#### ២. Bias–Variance Tradeoff នៃប៉ារ៉ាម៉ែត្រ $k$
* **$k$ តូចពេក (ឧ. $k = 1$)៖** ទស្សន៍ទាយតាមចំណុចជិតបំផុតតែ $1$ $\implies$ Train Error $= 0\%$ ជានិច្ច ប៉ុន្តែរសើបខ្លាំងនឹង Noise/Outliers (**Severe Overfitting / High Variance**)។
* **$k$ ធំពេក (ឧ. $k = N$)៖** ព្រំដែនរលូនខ្លាំងពេក រហូតដល់ទស្សន៍ទាយតែថ្នាក់ភាគច្រើន (**Underfitting / High Bias**)។
* *(សម្រាប់ Binary Classification និយមជ្រើសរើស **$k$ ជាលេខសេស** ដូចជា $3, 5, 7, 11$ ដើម្បីជៀសវាងការបោះឆ្នោតស្មើសំឡេងគ្នា)*។

#### ៣. បណ្តាសានៃវិមាត្រខ្ពស់ (The Curse of Dimensionality) និងភាពស្មុគស្មាញ
នៅពេលចំនួនលក្ខណៈពិសេស $d$ កើនឡើងធំ ($d \ge 50$) ចម្ងាយ Euclidean រវាងចំណុចជិតបំផុត ($d_{\min}$) និងចំណុចឆ្ងាយបំផុត ($d_{\max}$) ក្នុងលំហវិមាត្រខ្ពស់ **ខិតជិតស្មើគ្នា**៖

$$\lim_{d \to \infty} \frac{d_{\max} - d_{\min}}{d_{\min}} \to 0$$

ដូច្នេះគោលគំនិតនៃ "អ្នកជិតខាង (Nearest Neighbor)" បាត់បង់ន័យ ហើយ **kNN ធ្លាក់ចុះគុណភាពយ៉ាងខ្លាំងក្នុងវិមាត្រខ្ពស់** (ត្រូវប្រើ PCA, Feature Selection, ឬប្តូរទៅ `metric="cosine"` / Linear SVM)។

* **ភាពស្មុគស្មាញ Inference៖** Brute-Force kNN ចំណាយ $O(N \cdot d)$ សម្រាប់សំណួរ $1$។ ក្នុងវិមាត្រទាប ($d < 20$) រចនាសម្ព័ន្ធ **KD-Tree / Ball-Tree** កាត់បន្ថយមក $\approx O(\log N)$ ប៉ុន្តែក្នុងវិមាត្រខ្ពស់ វាធ្លាក់មក Brute-Force វិញ (ដែលជាមូលហេតុដែលប្រព័ន្ធ RAG ប្រើ **ANN / HNSW** ពីមេរៀនទី ៦.៤!)។

---

### ២.៤ តារាងប្រៀបធៀប៖ Logistic Regression ធៀបនឹង SVM និង kNN

| លក្ខណៈវិនិច្ឆ័យ | Logistic Regression | Linear SVM (`LinearSVC`) | Kernel RBF SVM (`SVC`) | kNN (`KNeighborsClassifier`) |
| :--- | :---: | :---: | :---: | :---: |
| **ប្រភេទព្រំដែន** | Linear | Linear (Max-Margin) | **Non-Linear (បត់បែនខ្ពស់)** | **Non-Linear (Local)** |
| **ត្រូវការ Feature Scaling?** | បាទ/ចាស (ជាពិសេស $L_1/L_2$) | **ចាំបាច់បំផុត!** | **ចាំបាច់បំផុត!** | **ចាំបាច់បំផុត!** |
| **Training Complexity** | លឿន $O(N \cdot d)$ | លឿន $O(N \cdot d)$ | យឺត $O(N^2 d)$ – $O(N^3)$ | **ភ្លាមៗ $O(1)$ (Lazy)** |
| **Inference (Predict) Speed** | លឿនបំផុត $O(d)$ | លឿនបំផុត $O(d)$ | មធ្យម $O(N_{\text{SV}} \cdot d)$ | **យឺត $O(N \cdot d)$** |
| **ប្រសិទ្ធភាពលើ $N$ ធំ ($>10^5$)** | ល្អបំផុត | ល្អបំផុត | **យឺតខ្លាំង (មិនសមស្រប)** | យឺតពេល Predict (ត្រូវប្រើ ANN) |
| **ប្រសិទ្ធភាពលើ $d$ ធំ ($d \gg N$)** | ល្អ ($L_1/L_2$) | **ល្អបំផុត (Text/Genes)** | ល្អគួរសម | **ខ្សោយ (Curse of Dim.)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Linear SVM ធៀបនឹង RBF Kernel SVM លើទិន្នន័យ Non-Linear (`make_moons`) និងឥទ្ធិពលនៃ $(C, \gamma)$

```python
import numpy as np
from sklearn.datasets import make_moons
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC

# ១. បង្កើតទិន្នន័យ Non-Linear រាងអឌ្ឍចន្ទ 2 ប្រទាក់គ្នា
X, y = make_moons(n_samples=600, noise=0.22, random_state=42)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.30, stratify=y, random_state=42)

# ២. ប្រៀបធៀប Linear Kernel vs Polynomial Kernel vs RBF Kernel (ប្រើ StandardScaler ជានិច្ច!)
configs = [
    ("Linear SVM (C=1.0)",               SVC(kernel="linear", C=1.0, random_state=42)),
    ("Poly SVM (deg=3, C=1.0)",          SVC(kernel="poly", degree=3, C=1.0, random_state=42)),
    ("RBF SVM (C=1.0, gamma=0.01 - Low)", SVC(kernel="rbf", C=1.0, gamma=0.01, random_state=42)),
    ("RBF SVM (C=1.0, gamma='scale')",   SVC(kernel="rbf", C=1.0, gamma="scale", random_state=42)),
    ("RBF SVM (C=100, gamma=50 - High)", SVC(kernel="rbf", C=100.0, gamma=50.0, random_state=42)),
]

print("=== SVM Kernel & Hyperparameter (C, gamma) Comparison on make_moons ===")
print(f"{'Configuration':35} | {'Train Acc':>9} | {'Test Acc':>8} | {'# Support Vecs':>14}")
print("-" * 76)
for name, clf in configs:
    pipe = Pipeline([("scaler", StandardScaler()), ("svc", clf)])
    pipe.fit(X_tr, y_tr)
    tr_acc = accuracy_score(y_tr, pipe.predict(X_tr))
    te_acc = accuracy_score(y_te, pipe.predict(X_te))
    n_sv = int(pipe.named_steps["svc"].n_support_.sum())
    print(f"{name:35} | {tr_acc:9.3f} | {te_acc:8.3f} | {n_sv:9d} / {len(X_tr)}")
```

* **ការសង្កេត៖** `Linear SVM` ជាប់ Underfitting ($\approx 85\%$); `RBF (gamma=0.01)` ក៏ Underfit ព្រោះកាំធំពេក; `RBF (gamma='scale')` ទទួលបាន Test Accuracy ខ្ពស់បំផុត ($\approx 96\%+$) ដោយប្រើ Support Vectors តិចជាងគេ; ចំណែក `RBF (C=100, gamma=50)` មាន Train Acc $= 1.000$ តែ Test Acc ធ្លាក់ចុះ (**Overfitting** ដោយសារព័ទ្ធជុំវិញចំណុច Train ជាកោះតូចៗ!)។

---

### ៣.២ kNN Bias–Variance Tradeoff ($k = 1 \to 51$) និងផលប៉ះពាល់នៃ Feature Scaling

```python
import numpy as np
from sklearn.datasets import load_breast_cancer
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# ប្រើសំណុំទិន្នន័យវេជ្ជសាស្ត្រពិត (Breast Cancer — Features មានខ្នាតខុសគ្នាដល់ 1,000 ដង!)
data = load_breast_cancer()
X_tr, X_te, y_tr, y_te = train_test_split(
    data.data, data.target, test_size=0.30, stratify=data.target, random_state=42
)

# ១. បង្ហាញផលប៉ះពាល់នៃការភ្លេច StandardScaler លើ kNN (k=5)
knn_raw = KNeighborsClassifier(n_neighbors=5).fit(X_tr, y_tr)
knn_scaled = Pipeline([
    ("scaler", StandardScaler()),
    ("knn", KNeighborsClassifier(n_neighbors=5)),
]).fit(X_tr, y_tr)

print("=== ១. Impact of Feature Scaling on kNN (k=5, Breast Cancer Dataset) ===")
print(f"Without Scaling Test Acc : {accuracy_score(y_te, knn_raw.predict(X_te)) * 100:.2f}%")
print(f"With Scaling    Test Acc : {accuracy_score(y_te, knn_scaled.predict(X_te)) * 100:.2f}%\n")

# ២. ពិសោធន៍ Bias-Variance Tradeoff តាមតម្លៃ k (1 -> 51) និង weights="distance"
print("=== ២. kNN Bias-Variance Tradeoff across k (with StandardScaler) ===")
print(f"{'k':>4} | {'Train Acc':>9} | {'Test Acc (Uniform)':>18} | {'Test Acc (Distance)':>19}")
print("-" * 58)
for k in [1, 3, 7, 15, 31, 51]:
    p_uni = Pipeline([("sc", StandardScaler()), ("knn", KNeighborsClassifier(n_neighbors=k, weights="uniform"))]).fit(X_tr, y_tr)
    p_dist = Pipeline([("sc", StandardScaler()), ("knn", KNeighborsClassifier(n_neighbors=k, weights="distance"))]).fit(X_tr, y_tr)
    print(
        f"{k:4d} | {accuracy_score(y_tr, p_uni.predict(X_tr)):9.4f} | "
        f"{accuracy_score(y_te, p_uni.predict(X_te)):18.4f} | "
        f"{accuracy_score(y_te, p_dist.predict(X_te)):19.4f}"
    )
```

---

### ៣.៣ ការផ្ទៀងផ្ទាត់ Curse of Dimensionality លើចម្ងាយ Euclidean និងការប្រៀបធៀប kNN vs. LinearSVC

```python
import numpy as np
from sklearn.datasets import make_classification
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import LinearSVC

rng = np.random.default_rng(42)

# ១. ផ្ទៀងផ្ទាត់គណិតវិទ្យានៃ Curse of Dimensionality: (d_max - d_min) / d_min -> 0 ពេល d កើនឡើង!
print("=== ១. Curse of Dimensionality: Distance Contrast in R^d ===")
for dim in [2, 10, 50, 200, 1000]:
    pts = rng.uniform(0.0, 1.0, size=(500, dim))
    origin_pt = rng.uniform(0.0, 1.0, size=(1, dim))
    dists = np.linalg.norm(pts - origin_pt, axis=1)
    rel_contrast = float((dists.max() - dists.min()) / dists.min())
    print(f"  Dim d={dim:4d} | d_min={dists.min():6.3f} | d_max={dists.max():6.3f} | Relative Contrast: {rel_contrast:.4f}")

# ២. ផលប៉ះពាល់ជាក់ស្តែង៖ 5 Informative Features + បន្ថែម Noise Features (kNN vs LinearSVC)
print("\n=== ២. kNN vs LinearSVC as Irrelevant Noise Dimensions Grow ===")
for total_d in [5, 20, 80, 200]:
    X_c, y_c = make_classification(
        n_samples=600, n_features=total_d, n_informative=5, n_redundant=0,
        n_repeated=0, random_state=42,
    )
    X_tr, X_te, y_tr, y_te = train_test_split(X_c, y_c, test_size=0.30, stratify=y_c, random_state=42)

    knn_p = Pipeline([("sc", StandardScaler()), ("clf", KNeighborsClassifier(n_neighbors=7))]).fit(X_tr, y_tr)
    svm_p = Pipeline([("sc", StandardScaler()), ("clf", LinearSVC(C=0.1, random_state=42))]).fit(X_tr, y_tr)

    print(
        f"  Total d={total_d:3d} (5 true) | "
        f"kNN Test Acc: {accuracy_score(y_te, knn_p.predict(X_te))*100:5.1f}% | "
        f"LinearSVC Test Acc: {accuracy_score(y_te, svm_p.predict(X_te))*100:5.1f}%"
    )
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **SVM** ស្វែងរកប្លង់ **Maximum Margin** ដែលពឹងផ្អែកតែលើ **Support Vectors** ដោយបង្រួម **Hinge Loss + $L_2$**។ ប៉ារ៉ាម៉ែត្រ **$C$** គ្រប់គ្រងភាពតឹងរ៉ឹងនៃ Margin ($C$ ធំ = Margin ចង្អៀត/Overfit, $C$ តូច = Margin ធំ/Regularization ខ្លាំង)។
* **The Kernel Trick** ($K(\mathbf{x}, \mathbf{z}) = \phi(\mathbf{x})^T\phi(\mathbf{z})$) អនុញ្ញាតឱ្យ SVM បង្កើតព្រំដែនមិនមែនលីនែអ៊ែរដ៏ខ្លាំងក្លា (ជាពិសេស **RBF Kernel** ដែលលៃតម្រូវដោយ **$C$ និង $\gamma$**) ដោយមិនចាំបាច់គណនា $\phi(\mathbf{x})$ ផ្ទាល់។
* **kNN** គឺជា **Non-Parametric Lazy Learner** ($O(1)$ training, $O(N \cdot d)$ inference) ដែលងាយយល់ និងបត់បែនខ្ពស់ ប៉ុន្តែរងឥទ្ធិពលខ្លាំងពី **Curse of Dimensionality** នៅពេលមាន Features ឥតប្រយោជន៍ច្រើន។
* **ច្បាប់ដាច់ខាត៖** ទាំង **SVM** និង **kNN** សុទ្ធតែផ្អែកលើចម្ងាយវ៉ិចទ័រ ដូច្នេះ **ត្រូវតែដាក់ `StandardScaler()` នៅក្នុង `Pipeline` ជានិច្ច!**

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជា **Support Vector Machine** ធន់នឹងចំណុចទិន្នន័យដែលស្ថិតនៅឆ្ងាយពីព្រំដែនសម្រេចចិត្ត ប៉ុន្តែ **Linear Regression** រងឥទ្ធិពលខ្លាំងពីចំណុចឆ្ងាយទាំងនោះ? តើចំណុចណាខ្លះដែលកំណត់ទីតាំងប្លង់សម្រេចចិត្តនៃ SVM?
2. ពន្យល់ពីរបៀបដែលប៉ារ៉ាម៉ែត្រ **`gamma` ($\gamma$)** នៅក្នុង **RBF Kernel** $K(\mathbf{x}, \mathbf{z}) = \exp(-\gamma \Vert\mathbf{x} - \mathbf{z}\Vert_2^2)$ ប៉ះពាល់ដល់ Bias–Variance Tradeoff។ តើនឹងមានអ្វីកើតឡើងប្រសិនបើកំណត់ `gamma = 1000.0`?
3. ហេតុអ្វីបានជា **kNN** ត្រូវបានហៅថា **Lazy Learner**? តើលក្ខណៈនេះបង្កជាបញ្ហាប្រឈមអ្វីខ្លះនៅពេលដាក់ឱ្យដំណើរការក្នុងប្រព័ន្ធ Real-Time API ដែលមានទិន្នន័យហ្វឹកហាត់ $N = 1,000,000$ ជួរដេក?
4. ពន្យល់ពីបាតុភូត **Curse of Dimensionality** និងមូលហេតុដែល kNN ធ្លាក់ចុះភាពត្រឹមត្រូវយ៉ាងលឿននៅពេលបន្ថែមជួរឈរឥតប្រយោជន៍ (Noise Features) ចំនួន $100$ ជួរឈរ។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`AttributeError` ពេលហៅ `predict_proba` លើ `SVC`)៖** និស្សិតម្នាក់ហ្វឹកហាត់ `SVC(kernel="rbf")` ហើយព្យាយាមគណនា ROC-AUC ដោយហៅ `model.predict_proba(X_test)[:, 1]` ប៉ុន្តែកម្មវិធីលោត Error ភ្លាមៗ៖

```python
from sklearn.svm import SVC
from sklearn.metrics import roc_auc_score

svc = SVC(kernel="rbf", C=1.0).fit(X_train, y_train)
probs = svc.predict_proba(X_test)[:, 1]
# AttributeError: predict_proba is not available when probability=False
```

* **សំណួរ៖** ហេតុអ្វីបានជា `SVC` កំណត់ `probability=False` ជាលំនាំដើម? ចូរបង្ហាញវិធីដោះស្រាយ $2$ យ៉ាង (វិធីទី $1$: បើកប្រូបាប៊ីលីតេ និង វិធីទី $2$: គណនា `roc_auc_score` **លឿនជាង** ដោយមិនបាច់បើក `probability=True`!)។

**ករណីទី ២ (RBF SVM ទស្សន៍ទាយខុសទាំងស្រុង និងជាប់ Underfitting ដោយសារខ្វះ Scaling)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `SVC(kernel="rbf", gamma=1.0)` លើទិន្នន័យដែលមាន Feature `annual_salary` (ចន្លោះ $[10000, 100000]$) និង `age` ($[20, 60]$) ដោយមិនបានប្រើ `StandardScaler`។ ជាលទ្ធផល ម៉ូដែលមាន Train Acc $= 100\%$ តែ Test Acc $= 50\%$ (ស្មើទស្សន៍ទាយចៃដន្យ)!
* **សំណួរ៖** តាមរូបមន្ត RBF Kernel $\exp(-\gamma \Vert\mathbf{x} - \mathbf{z}\Vert_2^2)$ ហេតុអ្វីបានជាការមិនធ្វើ Scaling ធ្វើឱ្យតម្លៃ Kernel រវាងចំណុច Test និងចំណុច Train ស្ទើរតែស្មើ $0$ ទាំងអស់?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការលៃតម្រូវ Hyperparameters `(C, gamma)` នៃ RBF SVM ដោយ `GridSearchCV`)៖**
   * បង្កើតសំណុំទិន្នន័យរាងរង្វង់ត្រួតគ្នា `make_circles(n_samples=600, noise=0.12, factor=0.45, random_state=42)` រួចបំបែក Train/Test (75/25)។
   * បង្កើត Leak-Free `Pipeline([("scaler", StandardScaler()), ("svc", SVC(kernel="rbf"))])`។
   * ប្រើ **`GridSearchCV`** (5-Fold CV) ដើម្បីស្វែងរកគូ `(C, gamma)` ល្អបំផុតពី `C: [0.1, 1, 10, 100]` និង `gamma: [0.01, 0.1, 1, 10]` រួចបោះពុម្ព Best Params, Best CV Score និង Hold-out Test ROC-AUC (ប្រើ `decision_function`)។
2. **លំហាត់ទី ២ (ប្រៀបធៀប Distance Metrics នៃ kNN៖ Euclidean ធៀបនឹង Cosine លើទិន្នន័យ Text TF-IDF)៖**
   * បង្កើតទិន្នន័យ High-Dimensional Sparse/Text-like ដោយប្រើ `TfidfVectorizer` ឬវ៉ិចទ័រប្រវែងខុសគ្នា (ឬ `fetch_20newsgroups` / សំណុំអត្ថបទសប្បនិម្មិត $2$ ប្រធានបទដែលមានប្រវែងប្រយោគខុសគ្នាឆ្ងាយ)។
   * ប្រៀបធៀប **Test Accuracy** រវាង `KNeighborsClassifier(n_neighbors=5, metric="euclidean")` និង `KNeighborsClassifier(n_neighbors=5, metric="cosine")` (លើវ៉ិចទ័រ Raw Word Counts ដែលមិនទាន់ $L_2$-Normalize) ដើម្បីបញ្ជាក់ពីប្រសិទ្ធភាពនៃ Cosine Distance លើទិន្នន័យអត្ថបទ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Linear Regression** បង្រួមផលបូកការ៉េកំហុស (MSE) លើ **គ្រប់ចំណុចទាំងអស់** ដូច្នេះចំណុចឆ្ងាយ (Outliers) បង្កើតកំហុសការ៉េធំមហាសាលដែលទាញបន្ទាត់ទាំងមូល។ ចំណែក **SVM** ប្រើ **Hinge Loss** ដែលផ្តល់កំហុសស្មើ **$0$** សម្រាប់គ្រប់ចំណុចដែលទស្សន៍ទាយត្រូវ និងស្ថិតនៅក្រៅ Margin ($y_i(\mathbf{w}^T\mathbf{x}_i + b) \ge 1$) ដូច្នេះទីតាំងប្លង់សម្រេចចិត្តត្រូវបានកំណត់ **តែដោយ Support Vectors** ប៉ុណ្ណោះ។
2. $\gamma$ កំណត់កាំឥទ្ធិពលនៃ Support Vector នីមួយៗ៖ $\gamma$ តូច $\implies$ ព្រំដែនរលូន (High Bias / Underfit); $\gamma$ ធំ $\implies$ ព្រំដែនកោងខ្លាំងព័ទ្ធជុំវិញចំណុច Train នីមួយៗ (High Variance / Overfit)។ នៅពេល `gamma = 1000.0`, $\exp(-1000 \Vert\mathbf{x}-\mathbf{z}\Vert_2^2) \approx 0$ ចំពោះគ្រប់ $\mathbf{z} \neq \mathbf{x}$ ធ្វើឱ្យម៉ូដែលទន្ទេញចាំតែចំណុច Train (Train Acc $= 100\%$) តែទស្សន៍ទាយខុសលើចំណុច Test ថ្មី!
3. kNN ហៅថា **Lazy Learner** ព្រោះវាមិនបង្កើតម៉ូដែលសង្ខេបក្នុងពេល `fit()` ទេ គឺវាពន្យារពេលការគណនាទាំងអស់ទៅពេល `predict()`។ នៅពេល $N = 1,000,000$ ការដាក់ kNN ក្នុង Real-Time API ជួបបញ្ហាធំ $2$៖ **(១) Latency ខ្ពស់ខ្លាំង** ព្រោះត្រូវគណនាចម្ងាយធៀបនឹង $1,000,000$ ចំណុចរៀងរាល់សំណើ ($O(N \cdot d)$) និង **(២) ស៊ី RAM ធំ** ព្រោះត្រូវផ្ទុក Training Set ទាំងមូលក្នុង RAM ជានិច្ច។
4. ក្នុងលំហវិមាត្រខ្ពស់ ($d \gg 1$) ការបូកបញ្ចូលជួរឈរ Noise ចំនួន $100$ ធ្វើឱ្យចម្ងាយ Euclidean $\sqrt{\sum_{j=1}^d (x_j - z_j)^2}$ ត្រូវបាន **គ្របដណ្តប់ទាំងស្រុងដោយ Noise**។ ជាលទ្ធផល គ្រប់ចំណុចទាំងអស់ស្ថិតនៅចម្ងាយប្រហាក់ប្រហែលគ្នា ($\frac{d_{\max} - d_{\min}}{d_{\min}} \to 0$) ធ្វើឱ្យ "អ្នកជិតខាងបំផុត" ក្លាយជាចំណុចចៃដន្យ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`predict_proba` ក្នុង `SVC`)៖** តាមលំនាំដើម SVM មិនផលិតប្រូបាប៊ីលីតេទេ ហើយការបើក `probability=True` តម្រូវឱ្យដំណើរការ Internal 5-Fold CV (Platt Scaling) ដែលធ្វើឱ្យការហ្វឹកហាត់យឺតជាងដើម $5\times$ ទើប Scikit-Learn បិទវាជាលំនាំដើម។
   * **វិធីទី ១ (បើត្រូវការ Probabilities ពិតប្រាកដ)៖** `svc = SVC(kernel="rbf", C=1.0, probability=True).fit(X_train, y_train)`។
   * **វិធីទី ២ (លឿនបំផុតសម្រាប់ `roc_auc_score`)៖** `roc_auc_score` ត្រូវការតែ Continuous Ranking Scores ប៉ុណ្ណោះ ដូច្នេះប្រើ **`decision_function`** ផ្ទាល់ដោយមិនបាច់បើក `probability=True`៖
     ```python
     scores = svc.decision_function(X_test)
     auc_val = roc_auc_score(y_test, scores)
     ```
2. **ករណីទី ២ (RBF SVM គ្មាន Scaling)៖** នៅពេល `annual_salary` មានខ្នាត $10^4$–$10^5$ នោះការ៉េនៃចម្ងាយ $\Vert\mathbf{x} - \mathbf{z}\Vert_2^2 \sim (10,000)^2 = 10^8$! ដូច្នេះ $K(\mathbf{x}, \mathbf{z}) = \exp(-1.0 \times 10^8) = 0.0$ សម្រាប់គ្រប់ចំណុច Test ទាំងអស់ ធ្វើឱ្យម៉ូដែលមិនអាចរៀនលំនាំទូទៅបានឡើយ។ ដំណោះស្រាយ៖ ត្រូវដាក់ `StandardScaler()` ក្នុង `Pipeline` មុន `SVC` ជានិច្ច។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import make_circles
from sklearn.metrics import accuracy_score, roc_auc_score
from sklearn.model_selection import GridSearchCV, train_test_split
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC

# --- ដំណោះស្រាយលំហាត់ទី ១៖ GridSearchCV សម្រាប់ RBF SVM លើ make_circles ---
X_cir, y_cir = make_circles(n_samples=600, noise=0.12, factor=0.45, random_state=42)
X_tr, X_te, y_tr, y_te = train_test_split(X_cir, y_cir, test_size=0.25, stratify=y_cir, random_state=42)

pipe = Pipeline([
    ("scaler", StandardScaler()),
    ("svc", SVC(kernel="rbf", random_state=42)),
])

param_grid = {
    "svc__C": [0.1, 1.0, 10.0, 100.0],
    "svc__gamma": [0.01, 0.1, 1.0, 10.0],
}

grid = GridSearchCV(pipe, param_grid=param_grid, cv=5, scoring="roc_auc", n_jobs=-1)
grid.fit(X_tr, y_tr)

# ប្រើ decision_function ដើម្បីគណនា Test ROC-AUC លឿនបំផុត
te_scores = grid.best_estimator_.decision_function(X_te)
te_auc = roc_auc_score(y_te, te_scores)
te_acc = accuracy_score(y_te, grid.best_estimator_.predict(X_te))

print("=== Lab 1: RBF SVM GridSearchCV on make_circles ===")
print(f"Best Params      : {grid.best_params_}")
print(f"Best 5-Fold AUC  : {grid.best_score_:.4f}")
print(f"Hold-out Test AUC: {te_auc:.4f} | Test Acc: {te_acc * 100:.2f}%\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Euclidean vs Cosine Distance លើ Raw Count Vectors ប្រវែងខុសគ្នា ---
rng = np.random.default_rng(42)
# បង្កើតឯកសារ 2 ប្រធានបទ (200 ឯកសារ) ដែលមានប្រវែងឯកសារខុសគ្នាខ្លាំង (1x ដល់ 50x)
base_topic_0 = np.array([5.0, 4.0, 0.2, 0.1, 0.5, 0.3])
base_topic_1 = np.array([0.1, 0.2, 5.0, 4.5, 0.4, 0.3])

lengths_0 = rng.uniform(1.0, 50.0, size=(100, 1))
lengths_1 = rng.uniform(1.0, 50.0, size=(100, 1))

X_t0 = lengths_0 * base_topic_0 + rng.uniform(0.0, 1.5, size=(100, 6))
X_t1 = lengths_1 * base_topic_1 + rng.uniform(0.0, 1.5, size=(100, 6))
X_txt = np.vstack([X_t0, X_t1])
y_txt = np.array([0] * 100 + [1] * 100)

X_t_tr, X_t_te, y_t_tr, y_t_te = train_test_split(X_txt, y_txt, test_size=0.30, stratify=y_txt, random_state=42)

knn_euc = KNeighborsClassifier(n_neighbors=5, metric="euclidean").fit(X_t_tr, y_t_tr)
knn_cos = KNeighborsClassifier(n_neighbors=5, metric="cosine").fit(X_t_tr, y_t_tr)

print("=== Lab 2: kNN Distance Metric on Variable-Length Document Vectors ===")
print(f"kNN (Euclidean) Test Acc : {accuracy_score(y_t_te, knn_euc.predict(X_t_te)) * 100:.2f}%")
print(f"kNN (Cosine)    Test Acc : {accuracy_score(y_t_te, knn_cos.predict(X_t_te)) * 100:.2f}%")
```