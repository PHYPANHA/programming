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

### មេរៀនទី ៧.៤៖ Decision Trees, Information Gain / Gini Impurity និងការកាត់មែកធាង (Pruning)
*(Decision Trees, Gini Impurity, Information Gain, CART, and Tree Pruning)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn**, **NumPy**, **Pandas**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីរចនាសម្ព័ន្ធ និងដំណើរការនៃក្បួនដោះស្រាយ CART (Classification and Regression Trees)** រួមមាន Root Node, Decision Nodes, Leaf Nodes និងលក្ខណៈធរណីមាត្រនៃ **Axis-Aligned Orthogonal Splits**។
2. **គណនា និងប្រៀបធៀបលក្ខណៈវិនិច្ឆ័យបំបែកមែកធាង (Splitting Criteria)**៖ **Gini Impurity**, **Shannon Entropy / Information Gain** សម្រាប់ Classification និង **Variance / MSE Reduction** សម្រាប់ Regression។
3. **ពន្យល់ពីមូលហេតុដែល Decision Tree គ្មានដែនកំណត់ងាយ Overfit ខ្លាំង** និងអនុវត្តបច្ចេកទេសគ្រប់គ្រងភាពស្មុគស្មាញទាំង $2$ គឺ **Pre-Pruning** (`max_depth`, `min_samples_leaf`, `min_samples_split`) និង **Post-Pruning** (**Minimal Cost-Complexity Pruning — `ccp_alpha`**)។
4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn (`DecisionTreeClassifier`, `DecisionTreeRegressor`, `export_text`, `cost_complexity_pruning_path`)** ដើម្បីហ្វឹកហាត់ បកស្រាយច្បាប់សម្រេចចិត្ត និងវិភាគដែនកំណត់ស្នូល (Instability & Zero Extrapolation)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

ខុសពីម៉ូដែលលីនែអ៊ែរ (Linear/Logistic Regression) និងម៉ូដែលផ្អែកលើចម្ងាយ (SVM, kNN) ដែលត្រូវការ Feature Scaling ជាកំហិត, **Decision Tree (ដើមឈើសម្រេចចិត្ត)** គឺជាម៉ូដែល **Non-Parametric** និង **White-Box (ងាយបកស្រាយ)** ដែលរៀនលំនាំទិន្នន័យជាសំណុំនៃច្បាប់ **`IF–ELSE`** តាមឋានានុក្រម។ លើសពីនេះ វាគឺជា **ដុំឥដ្ឋគ្រឹះ (Building Block)** នៃម៉ូដែលដ៏ខ្លាំងបំផុតលើទិន្នន័យតារាងគឺ **Random Forest, XGBoost, LightGBM និង CatBoost** (ជំពូកទី ៨)!

---

### ២.១ រចនាសម្ព័ន្ធ និងក្បួនដោះស្រាយ CART (Recursive Binary Splitting)

ក្បួនដោះស្រាយស្តង់ដារក្នុង Scikit-Learn គឺ **CART (Classification and Regression Trees)** ដែលបង្កើត **ដើមឈើទ្វេភាគ (Binary Tree)** តាមវិធី **Greedy Top-Down Recursive Splitting**៖
* **Root Node (ឫស)៖** ផ្ទុកទិន្នន័យហ្វឹកហាត់ទាំងអស់ ហើយជ្រើសរើសសំណួរបំបែកដំបូងដ៏ល្អបំផុត $(j^*, t^*)$ ពោលគឺ $x_{j^*} \le t^*$ (ទៅឆ្វេង) ឬ $x_{j^*} > t^*$ (ទៅស្តាំ)។
* **Internal / Decision Nodes (ថ្នាំងសម្រេចចិត្ត)៖** បន្តបំបែកសំណុំរងទិន្នន័យទៅជា $2$ មែកកូន (Left & Right) រហូតដល់បំពេញលក្ខខណ្ឌឈប់។
* **Leaf / Terminal Nodes (ស្លឹក)៖** ផ្តល់លទ្ធផលព្យាករណ៍ចុងក្រោយ៖
  * *Classification:* ថ្នាក់ភាគច្រើន (Majority Class) និងប្រូបាប៊ីលីតេតាមសមាមាត្រថ្នាក់ក្នុងស្លឹកនោះ។
  * *Regression:* តម្លៃមធ្យមភាគ $\bar{y}_{\text{leaf}}$ នៃគ្រប់គំរូក្នុងស្លឹកនោះ។

```
                    [Root: credit_score <= 620 ?]
                       /                     \
                   (True)                  (False)
                    /                           \
       [debt_ratio <= 0.45 ?]              [Leaf: Approved]
          /              \                  (P=0.92, n=310)
      (True)           (False)
       /                   \
[Leaf: Approved]     [Leaf: Defaulted]
 (P=0.70, n=80)       (P=0.88, n=110)
```

> **លក្ខណៈធរណីមាត្រ៖** ដោយសាររាល់ការបំបែកពិនិត្យតែ $1$ Feature ម្តង ($x_j \le t$) ព្រំដែនសម្រេចចិត្តរបស់ Decision Tree តែងតែ **កែងនឹងអ័ក្សកូអរដោនេ (Axis-Aligned Orthogonal Boundaries)** ដែលចែកលំហទិន្នន័យជាប្រអប់ចតុកោណកែងតូចៗ (Hyper-rectangles)។ ហេតុនេះ វា **មិនអាស្រ័យលើខ្នាត Features ទេ (Scale-Invariant)** — មិនចាំបាច់ប្រើ `StandardScaler` ឡើយ!

---

### ២.២ លក្ខណៈវិនិច្ឆ័យបំបែកមែកធាង (Splitting Criteria / Impurity Measures)

នៅរាល់ថ្នាំង $m$ ដែលមានទិន្នន័យ $N_m$ គំរូ ក្បួន CART ស្វែងរកគូ `(feature j, threshold t)` ដែលធ្វើឱ្យ **ភាពមិនសុទ្ធសរុប (Weighted Child Impurity)** ថយចុះច្រើនបំផុត (ឬ **Impurity Reduction / Gain** ធំបំផុត)៖

$$\Delta I(m, j, t) = I(m) - \left( \frac{N_L}{N_m} I(m_L) + \frac{N_R}{N_m} I(m_R) \right)$$

#### ១. សម្រាប់ Classification Tree (`DecisionTreeClassifier`)
តាង $p_{m,k}$ ជាសមាមាត្រនៃគំរូថ្នាក់ទី $k \in \{1, \dots, K\}$ នៅក្នុងថ្នាំង $m$៖

* **Gini Impurity (`criterion="gini"` — លំនាំដើមក្នុង Scikit-Learn)៖** វាស់ប្រូបាប៊ីលីតេដែលគំរូ $1$ ត្រូវបានចាត់ថ្នាក់ខុស ប្រសិនបើដាក់ស្លាកចៃដន្យតាមរបាយថ្នាក់ក្នុងថ្នាំងនោះ៖
  $$G(m) = 1 - \sum_{k=1}^{K} p_{m,k}^2$$
  * *Node សុទ្ធ $100\%$ (Pure, ឧ. $p = [1, 0]$)៖* $G = 1 - 1^2 = 0$ (អប្បបរមា)។
  * *Node រញ៉េរញ៉ៃបំផុត (Binary $50/50$, $p = [0.5, 0.5]$)៖* $G = 1 - (0.25 + 0.25) = 0.5$ (អតិបរមាសម្រាប់ $2$ ថ្នាក់)។

* **Shannon Entropy (`criterion="entropy"` ឬ `"log_loss"`)៖** (ពីមេរៀនទី ៣.៥) វាស់ភាពមិនប្រាកដប្រជាគិតជា Bits៖
  $$H(m) = -\sum_{k=1}^{K} p_{m,k} \log_2(p_{m,k})$$
  * *Pure Node៖* $H = 0$ | *Binary $50/50$៖* $H = 1.0\text{ bit}$។
  * ការថយចុះនៃ Entropy ហៅថា **Information Gain (IG)**។

* **Gini ធៀបនឹង Entropy៖** ក្នុងការអនុវត្តជាក់ស្តែង លទ្ធផលដើមឈើនៃ Gini និង Entropy ដូចគ្នាប្រហែល **$98\%$**។ ប៉ុន្តែ **Gini លឿនជាងបន្តិច** ព្រោះមិនចាំបាច់គណនាអនុគមន៍លោការីត $\log_2$ ចំណែក Entropy មាននិន្នាការបង្កើតដើមឈើមានតុល្យភាពជាងបន្តិច។

#### ២. សម្រាប់ Regression Tree (`DecisionTreeRegressor`)
ជំនួសឱ្យ Gini/Entropy, Regression Tree បង្រួម **Mean Squared Error (Variance Reduction)** នៅក្នុងថ្នាំងនីមួយៗ៖

$$\text{MSE}(m) = \frac{1}{N_m} \sum_{i \in m} (y_i - \bar{y}_m)^2, \qquad \text{ដែល } \bar{y}_m = \frac{1}{N_m}\sum_{i \in m} y_i$$

*(អាចប្តូរទៅ `criterion="absolute_error"` ដើម្បីបង្រួម MAE ដោយប្រើ Median ក្នុងស្លឹក ប្រសិនបើមាន Outliers ធ្ងន់ធ្ងរ)*។

---

### ២.៣ បញ្ហា Overfitting និងការកាត់មែកធាង (Pre-Pruning & Post-Pruning)

ប្រសិនបើយើងបណ្តោយឱ្យ Decision Tree លូតលាស់ដោយ **គ្មានដែនកំណត់** (`max_depth=None, min_samples_leaf=1`) វានឹងបន្តបំបែករហូតដល់គ្រប់ស្លឹកទាំងអស់មានភាពសុទ្ធ $100\%$ (ជួនកាលមានតែ $1$ គំរូក្នុង $1$ ស្លឹក) $\implies$ **Train Accuracy $= 100\%$ ប៉ុន្តែ High Variance / Severe Overfitting លើ Test Set!**

ដើម្បីគ្រប់គ្រង Bias–Variance Tradeoff យើងប្រើបច្ចេកទេសកាត់មែកធាង $2$ ប្រភេទ៖

#### ១. Pre-Pruning (Early Stopping — បញ្ឈប់មុនពេលលូតជ្រៅពេក)
កំណត់លក្ខខណ្ឌរឹតបន្តឹង Hyperparameters មុនពេលហ្វឹកហាត់៖
* `max_depth`៖ កំណត់ជម្រៅអតិបរមានៃដើមឈើ (ឧ. `3`–`10`) — **មានឥទ្ធិពលខ្លាំងបំផុត**។
* `min_samples_leaf`៖ ចំនួនគំរូអប្បបរមាដែលត្រូវតែមានក្នុងស្លឹកនីមួយៗ (ឧ. `5`, `10`, `20` ជួយឱ្យព្រំដែនរលូនជាងមុន)។
* `min_samples_split`៖ ចំនួនគំរូអប្បបរមាដើម្បីអនុញ្ញាតឱ្យបំបែកថ្នាំងមួយ។
* `max_leaf_nodes`៖ ចំនួនស្លឹកអតិបរមាសរុប។

*ដែនកំណត់នៃ Pre-Pruning (Horizon Effect)៖* ជួនកាលការបំបែកនៅកម្រិតទី $k$ ហាក់ដូចមិនសូវកាត់ Impurity ច្រើនទេ ប៉ុន្តែវាបើកផ្លូវឱ្យការបំបែកនៅកម្រិតទី $k+1$ ល្អឥតខ្ចោះ។ Pre-Pruning អាចបញ្ឈប់ដើមឈើមុនពេលដល់កម្រិតនោះ។

#### ២. Post-Pruning: Minimal Cost-Complexity Pruning (`ccp_alpha`)
បណ្តោយឱ្យដើមឈើលូតលាស់ពេញសិន រួចកាត់មែកខ្សោយៗចោលពីក្រោមឡើងលើ ដោយបង្រួមអនុគមន៍តម្លៃ **Cost-Complexity Objective**៖

$$R_\alpha(T) = R(T) + \alpha \vert \tilde{T} \vert$$

* $R(T)$៖ កំហុស (Total Leaf Impurity) សរុបនៃដើមឈើ $T$។
* $\vert \tilde{T} \vert$៖ ចំនួនស្លឹកសរុប (ភាពស្មុគស្មាញនៃដើមឈើ)។
* **$\alpha \ge 0$ (`ccp_alpha`)៖** មេគុណពិន័យភាពស្មុគស្មាញ៖
  * $\alpha = 0$ $\implies$ មិនកាត់មែកសោះ (Full Tree / Overfitting)។
  * $\alpha$ កើនឡើង $\implies$ កាត់មែកកាន់តែច្រើន (ដើមឈើកាន់តែតូច/សាមញ្ញ ការពារ Overfitting តែបើធំពេកនឹង Underfit)។

---

### ២.៤ ចំណុចខ្លាំង ដែនកំណត់ស្នូល និងតារាងប្រៀបធៀប

* **ចំណុចខ្លាំង៖** (១) **White-Box Interpretability** (ងាយពន្យល់ទៅធនាគារ/មន្ទីរពេទ្យ), (២) **មិនត្រូវការ Feature Scaling**, (៣) ចាប់យក Non-Linear Relationships និង Feature Interactions ដោយស្វ័យប្រវត្តិ និង (៤) លឿនពេល Predict ($O(\text{depth})$)។
* **ដែនកំណត់ស្នូលទាំង ៣៖**
  1. **Instability / High Variance៖** ការផ្លាស់ប្តូរទិន្នន័យហ្វឹកហាត់តែ $2\%$ អាចប្តូររចនាសម្ព័ន្ធដើមឈើទាំងមូលខុសគ្នាស្រឡះ! *(ដោះស្រាយដោយ Ensembles: Random Forest ក្នុងជំពូកទី ៨)*។
  2. **Axis-Aligned Staircase Boundary៖** ពិបាកបំបែកទិន្នន័យដែលមានព្រំដែនអង្កត់ទ្រូង ($x_1 + x_2 > 0$) ដោយត្រូវបំបែកជាជណ្តើរច្រើនជាន់។
  3. **គ្មានសមត្ថភាព Extrapolation (Regression Trees)៖** ដោយសារស្លឹកព្យាករណ៍តែមធ្យមភាគនៃទិន្នន័យហ្វឹកហាត់, **Regression Tree មិនអាចទស្សន៍ទាយតម្លៃខ្ពស់ជាង $\max(y_{\text{train}})$ ឬទាបជាង $\min(y_{\text{train}})$ បានឡើយ!** *(ដូច្នេះហាមប្រើ Tree ធម្មតាសម្រាប់ Time-Series ដែលមាននិន្នាការកើនឡើងឥតឈប់ឈរ ដោយមិនធ្វើ Detrending/Differencing ជាមុន)*។

| លក្ខណៈវិនិច្ឆ័យ | Logistic / Linear | RBF Kernel SVM | kNN | Decision Tree (CART) |
| :--- | :---: | :---: | :---: | :---: |
| **ត្រូវការ Feature Scaling?** | បាទ/ចាស | ចាំបាច់បំផុត | ចាំបាច់បំផុត | **ទេ (Scale-Invariant!)** |
| **ព្រំដែនសម្រេចចិត្ត** | Linear | Non-Linear (រលូន) | Non-Linear (Local) | **Non-Linear (Axis-Aligned)** |
| **ភាពងាយស្រួលបកស្រាយ** | ខ្ពស់ (Weights) | ទាប (Black-Box) | មធ្យម | **ខ្ពស់បំផុត (IF-ELSE Rules)** |
| **Extrapolation (Regression)** | បាទ/ចាស | ខ្សោយ | ទេ | **ទេ (Flat Constant!)** |
| **ហានិភ័យ Variance** | ទាប | មធ្យម | មធ្យម–ខ្ពស់ | **ខ្ពស់ (ត្រូវការ Pruning / Ensembles)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Decision Tree Classification, ការអានច្បាប់ (`export_text`) និង Gini ធៀបនឹង Entropy

```python
import numpy as np
from sklearn.datasets import load_breast_cancer
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier, export_text

data = load_breast_cancer()
X_tr, X_te, y_tr, y_te = train_test_split(
    data.data, data.target, test_size=0.30, stratify=data.target, random_state=42
)

# ១. ប្រៀបធៀប Unconstrained Tree (Overfit) ធៀបនឹង Pre-Pruned Trees (Gini vs Entropy)
models = [
    ("Unconstrained (Gini)",        DecisionTreeClassifier(criterion="gini", random_state=42)),
    ("Pre-Pruned (Gini, depth=3)",  DecisionTreeClassifier(criterion="gini", max_depth=3, min_samples_leaf=5, random_state=42)),
    ("Pre-Pruned (Entropy, d=3)",   DecisionTreeClassifier(criterion="entropy", max_depth=3, min_samples_leaf=5, random_state=42)),
]

print("=== ១. Unconstrained vs Pre-Pruned Decision Trees (Breast Cancer) ===")
print(f"{'Model':28} | {'Depth':>5} | {'Leaves':>6} | {'Train Acc':>9} | {'Test Acc':>8}")
print("-" * 68)
for name, clf in models:
    clf.fit(X_tr, y_tr)
    print(
        f"{name:28} | {clf.get_depth():5d} | {clf.get_n_leaves():6d} | "
        f"{accuracy_score(y_tr, clf.predict(X_tr)):9.4f} | {accuracy_score(y_te, clf.predict(X_te)):8.4f}"
    )

# ២. បង្ហាញច្បាប់សម្រេចចិត្ត IF-ELSE (White-Box Interpretability) និង Top-5 Feature Importances (MDI)
best_tree = models[1][1]
print("\n=== ២. Interpretable Decision Rules (export_text) ===")
print(export_text(best_tree, feature_names=list(data.feature_names), max_depth=2))

top_idx = np.argsort(best_tree.feature_importances_)[::-1][:5]
print("=== ៣. Top-5 Features by Mean Decrease in Impurity (MDI) ===")
for idx in top_idx:
    print(f"  {data.feature_names[idx]:25} : {best_tree.feature_importances_[idx]:.4f}")
```

---

### ៣.២ Minimal Cost-Complexity Post-Pruning (`cost_complexity_pruning_path` & `ccp_alpha`)

```python
import numpy as np
from sklearn.datasets import load_breast_cancer
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier

data = load_breast_cancer()
X_tr, X_temp, y_tr, y_temp = train_test_split(data.data, data.target, test_size=0.40, stratify=data.target, random_state=42)
X_val, X_te, y_val, y_te = train_test_split(X_temp, y_temp, test_size=0.50, stratify=y_temp, random_state=42)

# ១. ទាញយកបញ្ជីតម្លៃ ccp_alpha សំខាន់ៗទាំងអស់សម្រាប់ដើមឈើពេញ
base_tree = DecisionTreeClassifier(random_state=42)
path = base_tree.cost_complexity_pruning_path(X_tr, y_tr)
ccp_alphas = path.ccp_alphas[:-1]  # ដកតម្លៃចុងក្រោយដែលកាត់សល់តែ 1 Root Node

# ២. ហ្វឹកហាត់ដើមឈើតាម ccp_alpha នីមួយៗ និងស្វែងរកតម្លៃល្អបំផុតលើ Validation Set
val_scores = []
trees = []
for alpha in ccp_alphas:
    clf = DecisionTreeClassifier(ccp_alpha=float(alpha), random_state=42).fit(X_tr, y_tr)
    trees.append(clf)
    val_scores.append(accuracy_score(y_val, clf.predict(X_val)))

best_idx = int(np.argmax(val_scores))
best_alpha = float(ccp_alphas[best_idx])
pruned_tree = trees[best_idx]
full_tree = trees[0]  # ccp_alpha = 0.0

print("=== Minimal Cost-Complexity Post-Pruning (ccp_alpha) ===")
print(f"Full Tree   (alpha=0.0000) -> Leaves: {full_tree.get_n_leaves():2d} | Val Acc: {val_scores[0]:.4f} | Test Acc: {accuracy_score(y_te, full_tree.predict(X_te)):.4f}")
print(f"Pruned Tree (alpha={best_alpha:.4f}) -> Leaves: {pruned_tree.get_n_leaves():2d} | Val Acc: {val_scores[best_idx]:.4f} | Test Acc: {accuracy_score(y_te, pruned_tree.predict(X_te)):.4f}")
```

---

### ៣.៣ Regression Tree និងការបង្ហាញដែនកំណត់គ្មាន Extrapolation ធៀបនឹង Linear Regression

```python
import numpy as np
from sklearn.linear_model import LinearRegression
from sklearn.tree import DecisionTreeRegressor

# ទិន្នន័យនិន្នាការកើនឡើងតាមពេលវេលា: y = 10 + 2*x (Train លើ x in [0, 10], Test លើអនាគត x in [12, 15, 20])
rng = np.random.default_rng(42)
X_train = np.linspace(0.0, 10.0, 100).reshape(-1, 1)
y_train = 10.0 + 2.0 * X_train[:, 0] + rng.normal(0.0, 0.5, size=100)

X_future = np.array([[12.0], [15.0], [20.0]])
y_future_true = 10.0 + 2.0 * X_future[:, 0]  # [34.0, 40.0, 50.0]

lin_reg = LinearRegression().fit(X_train, y_train)
tree_reg = DecisionTreeRegressor(max_depth=4, random_state=42).fit(X_train, y_train)

print("=== Extrapolation Test: LinearRegression vs DecisionTreeRegressor (Train x in [0, 10]) ===")
for x_val, y_t, y_lin, y_tr in zip(
    X_future[:, 0], y_future_true, lin_reg.predict(X_future), tree_reg.predict(X_future)
):
    print(f"  Future x={x_val:4.1f} | True y={y_t:5.1f} | LinearReg={y_lin:5.1f} | TreeReg={y_tr:5.1f} (ជាប់ពិដាន!)")
```

* **ការសង្កេតដ៏សំខាន់៖** ទោះ $x$ កើនដល់ `12.0`, `15.0` ឬ `20.0` ក៏ `DecisionTreeRegressor` នៅតែទស្សន៍ទាយតម្លៃថេរជុំវិញ `~29.0` (ស្មើមធ្យមភាគនៃស្លឹកចុងក្រោយបំផុតក្នុង Training Set) ដោយមិនអាចបន្តនិន្នាការកើនឡើង (Extrapolate) ដូច `LinearRegression` បានឡើយ!

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Decision Tree (CART)** បំបែកលំហទិន្នន័យជាប្រអប់កែងនឹងអ័ក្ស (**Axis-Aligned Splits**) ដោយប្រើ **Gini Impurity** / **Entropy** (Classification) ឬ **MSE / Variance Reduction** (Regression)។ វាជាម៉ូដែល **White-Box** និង **Scale-Invariant** (មិនត្រូវការ `StandardScaler`)។
* ដើមឈើគ្មានដែនកំណត់ងាយ **Overfit** ខ្លាំង (High Variance)។ យើងគ្រប់គ្រងវាដោយ **Pre-Pruning** (`max_depth`, `min_samples_leaf`) ឬ **Post-Pruning** (**Cost-Complexity `ccp_alpha`**)។
* ដែនកំណត់ធំៗរបស់ Decision Tree តែមួយដើមគឺ **Instability (High Variance)** និង **គ្មានសមត្ថភាព Extrapolation** ក្នុង Regression (ដោះស្រាយបញ្ហា Instability ដោយ Random Forest / Gradient Boosting ក្នុងជំពូកទី ៨)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ថ្នាំងមេ (Parent Node) មួយមាន $10$ គំរូ ($6$ Class `1` និង $4$ Class `0`) ហើយត្រូវបានបំបែកជា $2$ មែកកូន៖ មែកឆ្វេង ($4$ គំរូ៖ `1` ចំនួន $4$, `0` ចំនួន $0$) និងមែកស្តាំ ($6$ គំរូ៖ `1` ចំនួន $2$, `0` ចំនួន $4$)។ ចូរគណនាដោយដៃនូវ៖
   * ក) **Gini Impurity** នៃ Parent Node, Left Child និង Right Child។
   * ខ) **Weighted Gini Impurity Reduction ($\Delta G$)** នៃការបំបែកនេះ។
2. ហេតុអ្វីបានជា **Decision Tree** មិនត្រូវការ Feature Scaling (`StandardScaler` ឬ `MinMaxScaler`) ខណៈ Logistic Regression, SVM និង kNN ត្រូវការជាកំហិត?
3. ប្រៀបធៀប **Pre-Pruning** (`max_depth`, `min_samples_leaf`) និង **Post-Pruning** (`ccp_alpha`)។ តើបាតុភូត **Horizon Effect** មានន័យយ៉ាងដូចម្តេច?
4. ហេតុអ្វីបានជាវិស្វករមិនគួរប្រើ `DecisionTreeRegressor` (ឬ Random Forest Regressor) ដោយផ្ទាល់លើទិន្នន័យតម្លៃភាគហ៊ុន ឬចំណូលលក់ដែលកើនឡើង $15\%$ រៀងរាល់ឆ្នាំ ដើម្បីព្យាករណ៍ឆ្នាំអនាគត?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (High-Cardinality Bias នៃ MDI `feature_importances_`)៖** វិស្វករម្នាក់ហ្វឹកហាត់ `DecisionTreeClassifier()` (គ្មាន Pruning) លើតារាងទិន្នន័យដែលមានជួរឈរ `random_customer_id` (លេខចៃដន្យប្លែកគ្នាគ្រប់ជួរដេក គ្មានទំនាក់ទំនងនឹង Target $y$ សោះ)។ ប៉ុន្តែពេលពិនិត្យ `tree.feature_importances_` (MDI), ជួរឈរ `random_customer_id` បែរជាជាប់ចំណាត់ថ្នាក់ **សំខាន់បំផុតលេខ ១**!
* **សំណួរ៖** ហេតុអ្វីបានជា Impurity-based Feature Importance (MDI) លម្អៀងផ្តល់ពិន្ទុខ្ពស់ដល់ជួរឈរលេខប្លែកគ្នាច្រើន (High Cardinality Noise)? តើវិធីវាស់ Feature Importance ណាមួយក្នុង Scikit-Learn (`sklearn.inspection`) ដែលដោះស្រាយភាពលម្អៀងនេះបាន?

**ករណីទី ២ (Overfitting ធ្ងន់ធ្ងរលើទិន្នន័យមាន Noise)៖** និស្សិតម្នាក់ហ្វឹកហាត់ `DecisionTreeClassifier(random_state=42)` លើទិន្នន័យដែលមាន Noise $15\%$ ហើយទទួលបាន `Train Acc = 1.000` ប៉ុន្តែ `Test Acc = 0.710` ដោយដើមឈើមានជម្រៅ `depth = 24` និង `185 leaves`។
* **សំណួរ៖** តើ Hyperparameters ណាខ្លះ (ទាំង Pre-Pruning និង Post-Pruning) ដែលនិស្សិតត្រូវលៃតម្រូវដោយ `GridSearchCV` ដើម្បីកាត់បន្ថយ Variance និងបង្កើន Test Accuracy?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ Decision Stump ពីសូន្យដោយ NumPy ប្រើ Gini Impurity)៖**
   * សរសេរអនុគមន៍ `find_best_gini_split(X: np.ndarray, y: np.ndarray) -> tuple[int, float, float]` ដោយប្រើតែ **NumPy** ដែលស្វែងរក `(best_feature_idx, best_threshold, best_gini_gain)` សម្រាប់ថ្នាំងបំបែកដំបូង (Depth = 1 Decision Stump)។
   * ផ្ទៀងផ្ទាត់លទ្ធផល `(best_feature_idx, best_threshold)` លើទិន្នន័យ Iris (`load_iris()`, បម្លែងជា Binary `y = (target == 0).astype(int)` ឬ 3 ថ្នាក់) ធៀបនឹង `DecisionTreeClassifier(max_depth=1, criterion="gini")` របស់ Scikit-Learn!
2. **លំហាត់ទី ២ (5-Fold Cross-Validation ស្វែងរក Optimal `ccp_alpha` និងប្រៀបធៀប MDI vs Permutation Importance)៖**
   * បង្កើតទិន្នន័យ `load_breast_cancer()` រួចបន្ថែមជួរឈរ `random_noise_id = rng.uniform(0, 10000, size=len(X))`។
   * ប្រើ `GridSearchCV` (5-Fold CV) ដើម្បីស្វែងរក `ccp_alpha` ល្អបំផុតពី `cost_complexity_pruning_path(X_tr, y_tr)`។
   * ប្រៀបធៀបតម្លៃ Importance នៃ `random_noise_id` រវាង **MDI (`feature_importances_`)** លើ Train និង **`permutation_importance` (ពី `sklearn.inspection`)** លើ Test Set។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា Gini Impurity ដោយដៃ៖
   * **ក)**
     * Parent ($6/10, 4/10$)៖ $G(P) = 1 - (0.6^2 + 0.4^2) = 1 - (0.36 + 0.16) = \mathbf{0.48}$
     * Left Child ($4/4, 0/4$)៖ $G(L) = 1 - (1.0^2 + 0.0^2) = \mathbf{0.00}$ (Pure!)
     * Right Child ($2/6, 4/6$)៖ $G(R) = 1 - \left((1/3)^2 + (2/3)^2\right) = 1 - \frac{5}{9} = \frac{4}{9} \approx \mathbf{0.4444}$
   * **ខ)** Weighted Gini Impurity Reduction៖
     $$\Delta G = 0.48 - \left( \frac{4}{10}(0.00) + \frac{6}{10}\left(\frac{4}{9}\right) \right) = 0.48 - \frac{24}{90} = 0.48 - 0.2667 = \mathbf{0.2133}$$
2. Decision Tree ធ្វើការបំបែកដោយប្រៀបធៀបលំដាប់តម្លៃនៃ Feature តែមួយម្តង ($x_j \le t$)។ ការបម្លែងម៉ូណូតូនដូចជា Standardization ($x' = \frac{x-\mu}{\sigma}$) មិនផ្លាស់ប្តូរលំដាប់ធំ-តូចនៃទិន្នន័យឡើយ ដូច្នេះចំណុចបំបែក និងរចនាសម្ព័ន្ធដើមឈើនៅដដែល $100\%$។
3. **Pre-Pruning** បញ្ឈប់ដើមឈើកុំឱ្យលូតជ្រៅតាំងពីដើម (លឿន តែងាយរង **Horizon Effect** — ឈប់មុនពេលឃើញការបំបែកដ៏ល្អនៅកម្រិតបន្ទាប់)។ ចំណែក **Post-Pruning (`ccp_alpha`)** បណ្តោយឱ្យដើមឈើលូតពេញសិន រួចកាត់មែកដែលមិនសមនឹងតម្លៃពិន័យ $\alpha$ ចេញ (គេចផុតពី Horizon Effect និងច្រើនផ្តល់ Generalization ល្អជាង តែចំណាយពេលហ្វឹកហាត់យូរជាងបន្តិច)។
4. ស្លឹកនីមួយៗនៃ `DecisionTreeRegressor` ទស្សន៍ទាយតែតម្លៃមធ្យមភាគនៃទិន្នន័យហ្វឹកហាត់ក្នុងស្លឹកនោះ ដូច្នេះតម្លៃទស្សន៍ទាយ **ជាប់ពិដានក្នុងចន្លោះ $[\min(y_{\text{train}}), \max(y_{\text{train}})]$** (គ្មាន Extrapolation)។ ដូច្នេះវាមិនអាចទស្សន៍ទាយតម្លៃខ្ពស់ជាងកំណត់ត្រាចាស់ក្នុងឆ្នាំអនាគតបានឡើយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (MDI Bias)៖** ជួរឈរ Continuous / High-Cardinality (`random_customer_id`) មានចំណុច Threshold អាចសាកល្បងបំបែកច្រើនរាប់ពាន់ ដែលផ្តល់ឱកាសឱ្យដើមឈើគ្មាន Pruning បំបែកចៃដន្យកាត់បន្ថយ Training Impurity បានច្រើន (Overfit)។ **ដំណោះស្រាយ៖** ប្រើ **`sklearn.inspection.permutation_importance`** នៅលើ **Validation / Test Set** (ដោយលាយជួរឈរនោះឱ្យរញ៉េរញ៉ៃ រួចវាស់ការធ្លាក់ចុះនៃ Test Score — ជួរឈរ Noise នឹងមាន Importance $\approx 0$ ឬអវិជ្ជមាន!)។
2. **ករណីទី ២ (Overfitting)៖** លៃតម្រូវ `max_depth` (ឧ. `[3, 4, 5, 7]`), `min_samples_leaf` (ឧ. `[5, 10, 20]`) ឬប្រើ Post-Pruning `ccp_alpha` តាមរយៈ `GridSearchCV` ដើម្បីកាត់បន្ថយជម្រៅ និងចំនួនស្លឹក។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from sklearn.datasets import load_breast_cancer, load_iris
from sklearn.inspection import permutation_importance
from sklearn.metrics import accuracy_score
from sklearn.model_selection import GridSearchCV, train_test_split
from sklearn.tree import DecisionTreeClassifier

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Decision Stump ពីសូន្យដោយ NumPy (Gini Impurity) ---
def gini_impurity(y: np.ndarray) -> float:
    if len(y) == 0:
        return 0.0
    _, counts = np.unique(y, return_counts=True)
    probs = counts / len(y)
    return float(1.0 - np.sum(probs ** 2))

def find_best_gini_split(X: np.ndarray, y: np.ndarray) -> tuple[int, float, float]:
    n_samples, n_features = X.shape
    parent_gini = gini_impurity(y)
    best_feat, best_thresh, best_gain = -1, 0.0, -1.0

    for j in range(n_features):
        vals = np.unique(X[:, j])
        if len(vals) < 2:
            continue
        # សាកល្បងចំណុចកណ្តាល (Midpoints) រវាងតម្លៃជាប់គ្នាដូច CART
        midpoints = 0.5 * (vals[:-1] + vals[1:])
        for t in midpoints:
            left_mask = X[:, j] <= t
            y_left, y_right = y[left_mask], y[~left_mask]
            w_gini = (len(y_left) / n_samples) * gini_impurity(y_left) + (len(y_right) / n_samples) * gini_impurity(y_right)
            gain = parent_gini - w_gini
            if gain > best_gain:
                best_gain, best_feat, best_thresh = gain, j, float(t)

    return best_feat, best_thresh, best_gain

iris = load_iris()
f_idx, thresh, gain = find_best_gini_split(iris.data, iris.target)
sk_stump = DecisionTreeClassifier(max_depth=1, criterion="gini", random_state=42).fit(iris.data, iris.target)

print("=== Lab 1: From-Scratch NumPy Gini Decision Stump vs Scikit-Learn ===")
print(f"From-Scratch -> Feature: {f_idx} ({iris.feature_names[f_idx]}) | Threshold: {thresh:.3f} | Gain: {gain:.4f}")
print(f"Scikit-Learn -> Feature: {sk_stump.tree_.feature[0]} ({iris.feature_names[sk_stump.tree_.feature[0]]}) | Threshold: {sk_stump.tree_.threshold[0]:.3f}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ 5-Fold CV ccp_alpha & MDI vs Permutation Importance ---
rng = np.random.default_rng(42)
bc = load_breast_cancer()
noise_col = rng.uniform(0.0, 10_000.0, size=(len(bc.data), 1))
X_aug = np.hstack([bc.data, noise_col])
feat_names = list(bc.feature_names) + ["random_noise_id"]

X_tr, X_te, y_tr, y_te = train_test_split(X_aug, bc.target, test_size=0.30, stratify=bc.target, random_state=42)

# រក ccp_alpha ល្អបំផុតតាម 5-Fold CV
path = DecisionTreeClassifier(random_state=42).cost_complexity_pruning_path(X_tr, y_tr)
grid = GridSearchCV(
    DecisionTreeClassifier(random_state=42),
    param_grid={"ccp_alpha": path.ccp_alphas[:-1]},
    cv=5,
    scoring="accuracy",
).fit(X_tr, y_tr)

best_dt = grid.best_estimator_
perm_imp = permutation_importance(best_dt, X_te, y_te, n_repeats=15, random_state=42)

print("=== Lab 2: 5-Fold CV ccp_alpha & MDI vs Permutation Importance ===")
print(f"Best ccp_alpha : {grid.best_params_['ccp_alpha']:.5f} | Leaves: {best_dt.get_n_leaves()} | Test Acc: {accuracy_score(y_te, best_dt.predict(X_te)):.4f}")
print(f"random_noise_id -> MDI Importance: {best_dt.feature_importances_[-1]:.4f} | Permutation Importance (Test): {perm_imp.importances_mean[-1]:+.4f}")
```