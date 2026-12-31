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

# វិញ្ញាសាប្រឡងបញ្ចប់ផ្នែកទី ៣៖ Machine Learning ក្លាស៊ីក

*(Part 3 Comprehensive Final Examination: Classical Machine Learning)*

* **កម្មវិធីសិក្សា៖** វិស្វកម្ម Machine Learning និងការកសាងប្រព័ន្ធ AI Agent
* **វិសាលភាពប្រឡង៖** ផ្នែកទី ៣ ($100$ ម៉ោង) — ជំពូកទី ៧ (មេរៀន ៧.១–៧.៥), ជំពូកទី ៨ (មេរៀន ៨.១–៨.៥) និង ជំពូកទី ៩ (មេរៀន ៩.១–៩.៥)
* **រយៈពេលប្រឡង៖** $3$ ម៉ោង ($180$ នាទី)
* **ពិន្ទុសរុប៖** **$100$ ពិន្ទុ** (ពិន្ទុជាប់អប្បបរមា៖ $70/100$)
* **បច្ចេកវិទ្យាអនុវត្ត៖** Python 3.10+, **Scikit-Learn**, NumPy, Pandas, SciPy, `joblib`

---

## រចនាសម្ព័ន្ធវិញ្ញាសា និងការបែងចែកពិន្ទុ (Exam Blueprint)

| ផ្នែកនៃវិញ្ញាសា | ប្រភេទសំណួរ | ចំនួនសំណួរ | ពិន្ទុ | ពេលវេលាណែនាំ |
| :--- | :--- | :---: | :---: | :---: |
| **ផ្នែកទី ១** | សំណួរពហុជ្រើសរើស (Multiple Choice Questions) | $15$ សំណួរ | $30$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ២** | លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា (Analytical Problems) | $3$ លំហាត់ | $30$ ពិន្ទុ | $55$ នាទី |
| **ផ្នែកទី ៣** | ការវិភាគ និងកែកំហុសកូដ ML (Code Debugging & Troubleshooting) | $4$ ករណី | $20$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ៤** | លំហាត់វិស្វកម្មសំយោគ (Applied Classical ML Capstone) | $1$ ប្រធានបទធំ | $20$ ពិន្ទុ | $55$ នាទី |
| **សរុប** | | | **$100$ ពិន្ទុ** | **$180$ នាទី** |

**សេចក្តីណែនាំសម្រាប់បេក្ខជន៖**
1. សម្រាប់ផ្នែកទី ១ និងទី ២ ត្រូវបង្ហាញជំហានគណនាឱ្យបានច្បាស់លាស់។ ហាមប្រើជំនួយ AI ក្នុងពេលប្រឡង។
2. សម្រាប់ផ្នែកទី ៣ និងទី ៤ កូដ Python / Scikit-Learn ត្រូវគោរពតាមស្តង់ដារការពារ Data Leakage (`Pipeline`, `ColumnTransformer`, Out-of-Fold CV) និងស្ថិរភាពតួលេខ។

---

## ផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ — $2$ ពិន្ទុក្នុងមួយសំណួរ)

*ជ្រើសរើសចម្លើយដែលត្រឹមត្រូវបំផុតតែមួយគត់ (ក, ខ, គ ឬ ឃ) សម្រាប់សំណួរនីមួយៗ៖*

### ជំពូកទី ៧៖ ការរៀនមានអ្នកណែនាំ៖ ម៉ូដែលតម្រែតម្រង់ និងចំណាត់ថ្នាក់ (សំណួរ ១–៥)

**១.** នៅក្នុង `sklearn.linear_model.LogisticRegression(C=0.01)` ប៉ារ៉ាម៉ែត្រ $C$ តំណាងឱ្យ **Inverse Regularization Strength ($C = 1 / \lambda$)**។ តើការបន្ថយ `C` ពី `10.0` មក `0.01` ជះឥទ្ធិពលយ៉ាងដូចម្តេចទៅលើម៉ូដែល?
* ក) បន្ថយកម្លាំង Regularization និងបង្កើនហានិភ័យ Overfitting
* ខ) បង្កើនកម្លាំង Regularization បង្រួមទម្ងន់ $\Vert\mathbf{w}\Vert_2$ ឱ្យតូច និងកាត់បន្ថយ Variance
* គ) បំប្លែងម៉ូដែលទៅជា Non-Linear RBF Kernel ដោយស្វ័យប្រវត្តិ
* ឃ) លុបបំបាត់តម្រូវការនៃ `StandardScaler`

**២.** នៅពេលវិស្វករបន្ថែមជួរឈរចៃដន្យឥតប្រយោជន៍ (Random Noise Features) ចំនួន $20$ ជួរឈរចូលទៅក្នុង Linear Regression (OLS) តើរង្វាស់ណាមួយខាងក្រោមដែល **ដាក់ពិន័យ** និង **ធ្លាក់ចុះ** ប្រសិនបើ Features ថ្មីទាំងនោះមិនជួយពន្យល់ទិន្នន័យ?
* ក) Training $R^2$
* ខ) Training Explained Variance
* គ) Adjusted $R^2$
* ឃ) ចំនួន Degrees of Freedom

**៣.** នៅលើសំណុំទិន្នន័យ Imbalanced ធ្ងន់ធ្ងរ (ឧទាហរណ៍៖ ថ្នាក់ Positive / Fraud មានត្រឹមតែ $0.5\%$ និង Negative មាន $99.5\%$) ហេតុអ្វីបានជា **PR-AUC (`average_precision_score`)** ផ្តល់ការវាយតម្លៃស្មោះត្រង់ជាង **ROC-AUC**?
* ក) ព្រោះ ROC-AUC មិនប្រើប្រាស់ប្រូបាប៊ីលីតេទស្សន៍ទាយទេ
* ខ) ព្រោះ ROC-AUC ប្រើ $\text{FPR} = \frac{\text{FP}}{\text{FP} + \text{TN}}$ ដែលមាន $\text{TN}$ ធំមហាសាល ធ្វើឱ្យ ROC-AUC មើលទៅខ្ពស់ជ្រុលទោះមាន False Positives ច្រើនក៏ដោយ ចំណែក PR-AUC មិនរាប់ $\text{TN}$ ឡើយ
* គ) ព្រោះ PR-AUC តែងតែមានតម្លៃ Baseline ស្មើ $0.50$
* ឃ) ព្រោះ PR-AUC គណនាបានតែលើម៉ូដែល Decision Tree ប៉ុណ្ណោះ

**៤.** នៅក្នុង **RBF Kernel SVM** ($K(\mathbf{x}, \mathbf{z}) = \exp(-\gamma \Vert\mathbf{x} - \mathbf{z}\Vert_2^2)$) ប្រសិនបើអ្នកកំណត់តម្លៃ **`gamma` ($\gamma$) ធំជ្រុល** (ឧទាហរណ៍ `gamma = 500.0`) តើនឹងមានបាតុភូតអ្វីកើតឡើង?
* ក) កាំឥទ្ធិពលនៃ Support Vector នីមួយៗរួមតូចចង្អៀតខ្លាំង ធ្វើឱ្យព្រំដែនព័ទ្ធជុំវិញចំណុច Train ជាកោះតូចៗ (**Severe Overfitting**)
* ខ) ព្រំដែនសម្រេចចិត្តក្លាយជាបន្ទាត់ត្រង់ (Underfitting)
* គ) ម៉ូដែលឈប់ត្រូវការ Feature Scaling
* ឃ) ចំនួន Support Vectors ថយចុះមកសល់ $0$

**៥.** ហេតុអ្វីបានជាម៉ូដែល **`DecisionTreeRegressor`** (និង `RandomForestRegressor`) **មិនអាច** ទស្សន៍ទាយតម្លៃខ្ពស់ជាង $\max(y_{\text{train}})$ ឬទាបជាង $\min(y_{\text{train}})$ បានឡើយ (**Zero Extrapolation**)?
* ក) ព្រោះ Gini Impurity កំណត់ព្រំដែន $[0, 1]$
* ខ) ព្រោះស្លឹកនីមួយៗទស្សន៍ទាយតែតម្លៃមធ្យមភាគ (ឬមេដ្យាន) នៃគំរូទិន្នន័យហ្វឹកហាត់ដែលធ្លាក់ចូលក្នុងស្លឹកនោះប៉ុណ្ណោះ
* គ) ព្រោះ `ccp_alpha` បង្ខំឱ្យទិន្នផលស្មើសូន្យ
* ឃ) ព្រោះដើមឈើប្រើ Sigmoid Activation នៅស្លឹកចុងក្រោយ

### ជំពូកទី ៨៖ ក្បួនដោះស្រាយ Ensemble Learning (សំណួរ ៦–១០)

**៦.** ឧបមាថា Ensemble មួយផ្គុំម៉ូដែលចំនួន $M$ ដែលម៉ូដែលនីមួយៗមានវ៉ារ្យង់ $\sigma^2$ និងមានមេគុណកូរ៉េឡាស្យុងរវាងគូម៉ូដែលស្មើ $\rho \in [0, 1]$។ តាមរូបមន្ត $\text{Var}(\bar{f}) = \rho\sigma^2 + \frac{1-\rho}{M}\sigma^2$ នៅពេលបង្កើនចំនួនដើមឈើ $M \to \infty$ តើវ៉ារ្យង់នៃ Ensemble ខិតទៅរកតម្លៃណា?
* ក) $0$ ជានិច្ច
* ខ) $\sigma^2$
* គ) $\rho \sigma^2$ (កម្រិតបាតអប្បបរមាដែលអាស្រ័យលើកូរ៉េឡាស្យុងរវាងដើមឈើ)
* ឃ) $\frac{\sigma^2}{2}$

**៧.** នៅក្នុងការទាញសំណាក **Bootstrap Sampling** (Sampling with Replacement) ទំហំ $N$ ធំ តើប្រហែលប៉ុន្មានភាគរយនៃទិន្នន័យដើមដែល **មិនត្រូវបានជ្រើសរើសសោះ** និងត្រូវបានប្រើសម្រាប់ **Out-of-Bag (`oob_score=True`)** Evaluation?
* ក) $\approx 50.0\%$
* ខ) $\approx 63.2\%$ ($1 - e^{-1}$)
* គ) $\approx 36.8\%$ ($e^{-1}$)
* ឃ) $\approx 10.0\%$

**៨.** តើភាពខុសគ្នាស្នូលរវាងរបៀបលូតលាស់ដើមឈើរបស់ **LightGBM** និង **XGBoost** (Default) គឺជាអ្វី?
* ក) LightGBM ប្រើ **Leaf-wise (Best-First)** Growth ដែលបំបែកតែស្លឹកណាកាត់ Loss បានច្រើនជាងគេ ចំណែក XGBoost Default ប្រើ **Level-wise (Depth-wise)** Growth
* ខ) LightGBM ប្រើតែ Decision Stumps (`max_depth=1`)
* គ) XGBoost មិនប្រើ Gradient ទេ
* ឃ) LightGBM មិនអាចដោះស្រាយបញ្ហា Regression បានទេ

**៩.** តើនវានុវត្តន៍ស្នូលទាំង $2$ ដែលធ្វើឱ្យ **CatBoost** មានភាពធន់នឹង Overfitting លឿនពេល Inference និងដោះស្រាយជួរឈរ Categorical បានល្អបំផុតគឺជាអ្វី?
* ក) Random Forest Bagging និង One-Hot Encoding
* ខ) **Oblivious (Symmetric) Trees** និង **Ordered Target Statistics** (ការពារ Prediction Shift / Target Leakage)
* គ) Kernel Trick និង RBF Support Vectors
* ឃ) Cosine Annealing និង Dropout

**១០.** លក្ខណៈសម្បត្តិ **Local Accuracy (Efficiency)** នៃ **SHAP (SHapley Additive exPlanations)** ធានានូវសមីការគណិតវិទ្យាមួយណាខាងក្រោមសម្រាប់គំរូ $\mathbf{x}$ នីមួយៗ?
* ក) $\sum_{j=1}^{d} \phi_j(\mathbf{x}) = 1$
* ខ) $f(\mathbf{x}) = \phi_0 + \sum_{j=1}^{d} \phi_j(\mathbf{x})$ (ដែល $\phi_0 = \mathbb{E}[f(\mathbf{X})]$)
* គ) $\phi_j(\mathbf{x}) \ge 0$ ចំពោះគ្រប់ $j$
* ឃ) $f(\mathbf{x}) = \prod_{j=1}^{d} \phi_j(\mathbf{x})$

### ជំពូកទី ៩៖ ការរៀនគ្មានអ្នកណែនាំ (Unsupervised Learning) (សំណួរ ១១–១៥)

**១១.** នៅក្នុងក្បួនដោះស្រាយ **K-Means++ (`init="k-means++"`)** តើចំណុចកណ្តាល (Centroid) បន្ទាប់ត្រូវបានជ្រើសរើសដោយប្រូបាប៊ីលីតេសមាមាត្រនឹងអ្វី (តាង $D(\mathbf{x}_i)$ ជាចម្ងាយខ្លីបំផុតទៅកាន់ Centroid ដែលបានជ្រើសរួច)?
* ក) $\frac{1}{D(\mathbf{x}_i)}$
* ខ) $D(\mathbf{x}_i)^2$ (ការ៉េនៃចម្ងាយទៅកាន់ Centroid ជិតបំផុត)
* គ) $\exp(-D(\mathbf{x}_i))$
* ឃ) ប្រូបាប៊ីលីតេស្មើគ្នា $\frac{1}{N}$ គ្រប់ចំណុច

**១២.** ហេតុអ្វីបានជា **HDBSCAN** ប្រសើរជាង **DBSCAN** នៅពេលសំណុំទិន្នន័យមានចង្កោមដែលមាន **ដង់ស៊ីតេខុសគ្នាខ្លាំង** (Varying Densities)?
* ក) ព្រោះ HDBSCAN បង្ខំឱ្យគ្រប់ចង្កោមមានរាងស្វ៊ែរ
* ខ) ព្រោះ HDBSCAN លុបបំបាត់ប៉ារ៉ាម៉ែត្រកាំថេរ $\varepsilon$ (`eps`) ដោយសាងសង់ដើមឈើឋានានុក្រមលើ Mutual Reachability Distance និងទាញយកចង្កោមដែលមានស្ថិរភាព (Stability) ខ្ពស់បំផុតតាមកម្រិតដង់ស៊ីតេផ្ទាល់ខ្លួន
* គ) ព្រោះ HDBSCAN តម្រូវឱ្យកំណត់ចំនួនចង្កោម $K$ ជាមុន
* ឃ) ព្រោះ HDBSCAN មិនដែលចាត់ទុកចំណុចណាជា Noise (`-1`) ឡើយ

**១៣.** ក្នុងក្បួនដោះស្រាយ **t-SNE**, ហេតុអ្វីបានជាគេប្រើ **របាយ Student-$t$ ($df = 1$)** ក្នុងលំហទាប $2\text{D}$ ជំនួសឱ្យរបាយ Gaussian និងហេតុអ្វីបានជា t-SNE **មិនអាច** ប្រើជាជំហាន Preprocessing ក្នុង Production Pipeline បាន?
* ក) ដើម្បីដោះស្រាយ **Crowding Problem** (ដោយប្រើ Heavy Tail); ហើយ t-SNE ជា **Transductive Algorithm** ដែលគ្មាន Method `.transform(X_new)` សម្រាប់ទិន្នន័យថ្មីឡើយ
* ខ) ដើម្បីបង្កើនល្បឿនឱ្យលឿនជាង PCA $100$ ដង
* គ) ព្រោះ t-SNE អនុវត្តបានតែលើទិន្នន័យ $1\text{D}$ ប៉ុណ្ណោះ
* ឃ) ព្រោះ t-SNE រក្សាចម្ងាយ Global Distance បានសុក្រឹត $100\%$

**១៤.** ក្នុង **Isolation Forest** ហេតុអ្វីបានជាការទាញសំណាករងទំហំតូច (**Subsampling `max_samples = 256`**) ផ្តល់លទ្ធផលល្អជាង និងលឿនជាងការសាងសង់ដើមឈើលើទិន្នន័យទាំងអស់ ($N = 200,000$)?
* ក) ព្រោះ Subsample តូចជួយកាត់បន្ថយបញ្ហា **Swamping** និង **Masking** ធ្វើឱ្យ Anomalies ត្រូវបាន Isolate ក្នុងផ្លូវខ្លី និងរក្សា Complexity ថេរ $O(t \psi \log \psi)$
* ខ) ព្រោះ Isolation Forest មិនអាចផ្ទុកលើស $256$ ជួរដេកក្នុង NumPy
* គ) ព្រោះ Subsampling បំប្លែង Isolation Forest ទៅជា K-Means
* ឃ) ព្រោះ Subsampling លុបចោល Outliers ទាំងអស់មុនហ្វឹកហាត់

**១៥.** ក្នុង Scikit-Learn, នៅពេលប្រើ `IsolationForest` ឬ `OneClassSVM`, តើ `.predict(X)` ត្រឡប់លេខអ្វីសម្រាប់ **Anomaly** ហើយតើត្រូវធ្វើដូចម្តេចជាមួយ `.decision_function(X)` ដើម្បីបញ្ជូនចូល `roc_auc_score(y_is_anomaly, scores)`?
* ក) ត្រឡប់ `1` សម្រាប់ Anomaly; បញ្ជូន `decision_function(X)` ដោយផ្ទាល់
* ខ) ត្រឡប់ **`-1` សម្រាប់ Anomaly** (`+1` សម្រាប់ Normal); ត្រូវដាក់សញ្ញាដក **`-decision_function(X)`** ដើម្បីឱ្យតម្លៃកាន់តែខ្ពស់តំណាងឱ្យ Anomaly
* គ) ត្រឡប់ `0` សម្រាប់ Anomaly; ត្រូវដាក់ `np.exp(decision_function(X))`
* ឃ) ត្រឡប់ `True` សម្រាប់ Anomaly; មិនមាន `decision_function` ទេ

---

## ផ្នែកទី ២៖ លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា ($30$ ពិន្ទុ — $10$ ពិន្ទុក្នុងមួយលំហាត់)

### លំហាត់ទី ១៖ ជំពូកទី ៧ — Classification Metrics, Business Cost និង CART Gini Split ($10$ ពិន្ទុ)

**១. ($4$ ពិន្ទុ)** ម៉ូដែលចាប់ប្រតិបត្តិការក្លែងបន្លំធនាគារមួយត្រូវបានវាយតម្លៃលើ Test Set ចំនួន $1,000$ ប្រតិបត្តិការ ហើយទទួលបាន Confusion Matrix៖ $\text{TN} = 940, \; \text{FP} = 20, \; \text{FN} = 10, \; \text{TP} = 30$។
* ក) គណនាដោយដៃនូវ **Precision**, **Recall** និង **$F_1$-Score**។
* ខ) ប្រសិនបើការខកខានចាប់ Fraud ($1$ FN) ខាតបង់ $\$1,000$ និងការប្រកាសអាសន្នខុស ($1$ FP) ចំណាយថ្លៃផ្ទៀងផ្ទាត់ $\$50$ គណនា **Total Business Cost** សរុប។

**២. ($6$ ពិន្ទុ)** ក្នុងក្បួនដោះស្រាយ **CART Decision Tree**, ថ្នាំងមេ (Parent Node $P$) មាន $10$ គំរូ ($5$ គំរូ Class `1` និង $5$ គំរូ Class `0`) ត្រូវបានបំបែកជា $2$ មែកកូន៖ មែកឆ្វេង ($L$) មាន $4$ គំរូ ($4$ Class `1`, $0$ Class `0`) និងមែកស្តាំ ($R$) មាន $6$ គំរូ ($1$ Class `1`, $5$ Class `0`)។ គណនាដោយដៃនូវ **Gini Impurity** $G(P), G(L), G(R)$ និង **Weighted Gini Impurity Reduction ($\Delta G$)**។

### លំហាត់ទី ២៖ ជំពូកទី ៨ — XGBoost Second-Order Split Gain និង Exact Game Theory Shapley Values ($10$ ពិន្ទុ)

**១. ($6$ ពិន្ទុ)** ក្នុង **XGBoost Binary Classification** (Log-Loss ជាមួយ $\lambda = 1.0, \; \gamma = 0.5$) នៅជុំទី $1$ គ្រប់គំរូទាំង $4$ មានប្រូបាប៊ីលីតេមុន $\hat{p}_i = 0.50$ (ដូច្នេះ $g_i = \hat{p}_i - y_i$ និង $h_i = \hat{p}_i(1 - \hat{p}_i) = 0.25$)។ ការបំបែកមួយញែកគំរូ $2$ ទៅមែកឆ្វេង ($y_1 = 1, y_2 = 1$) និងគំរូ $2$ ទៅមែកស្តាំ ($y_3 = 0, y_4 = 0$)។
* ក) គណនា $(G_L, H_L)$ និង $(G_R, H_R)$ ព្រមទាំង **ទម្ងន់ស្លឹកល្អបំផុត ($w_L^*, w_R^*$)**។
* ខ) គណនាតម្លៃ **Split Gain** ហើយបញ្ជាក់ថាតើ XGBoost នឹងរក្សាទុក ឬកាត់ចោល (Prune) ការបំបែកនេះ?

**២. ($4$ ពិន្ទុ)** ឱ្យម៉ូដែល $f(x_1, x_2) = 10 + 2x_1 + 4x_1 x_2$ ដោយតម្លៃ Baseline គឺ $(0, 0)$។ គណនាដោយដៃនូវ **Exact Shapley Values** $\phi_0, \phi_1, \phi_2$ ត្រង់ចំណុច $\mathbf{x} = (3, 2)$ និងផ្ទៀងផ្ទាត់លក្ខណៈ **Local Accuracy**។

### លំហាត់ទី ៣៖ ជំពូកទី ៩ — Silhouette Score, Isolation Forest Score និង GMM Parameters ($10$ ពិន្ទុ)

**១. ($4$ ពិន្ទុ)** ក្នុង K-Means Clustering ចំណុច $\mathbf{x}_1$ មាន $a(1) = 1.2, \; b(1) = 4.8$ និងចំណុច $\mathbf{x}_2$ មាន $a(2) = 3.0, \; b(2) = 1.5$។ គណនា **Silhouette Score** $s(1)$ និង $s(2)$ ព្រមទាំងបកស្រាយលទ្ធផលនៃចំណុចទាំងពីរ។

**២. ($3$ ពិន្ទុ)** ក្នុង **Isolation Forest** ដែលប្រើ $\psi = 256$ ($c(256) = 10.24$) ចំណុច $A$ មានប្រវែងផ្លូវមធ្យម $\mathbb{E}[h(A)] = 2.56$ និងចំណុច $B$ មាន $\mathbb{E}[h(B)] = 15.36$។ គណនា Anomaly Score $s(\mathbf{x}, 256) = 2^{-\mathbb{E}[h(\mathbf{x})]/c(256)}$ សម្រាប់ $A$ និង $B$ រួចចាត់ថ្នាក់ (Anomaly vs. Inlier)។

**៣. ($3$ ពិន្ទុ)** ម៉ូដែល **Gaussian Mixture Model (GMM)** មួយមាន $K = 4$ សមាសធាតុ ក្នុងលំហ $d = 20$ វិមាត្រ។ គណនាចំនួនប៉ារ៉ាម៉ែត្រសរុប (Weights + Means + Covariances) នៅពេលប្រើ `covariance_type="full"` ធៀបនឹង `covariance_type="diag"`។

---

## ផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ ML ($20$ ពិន្ទុ — $5$ ពិន្ទុក្នុងមួយករណី)

*សម្រាប់ករណីនីមួយៗ ចូរ (១) កំណត់កំហុសទាំង $2$ ចំណុច និងពន្យល់មូលហេតុគណិតវិទ្យា/បច្ចេកទេស ($3$ ពិន្ទុ) និង (២) សរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ ($2$ ពិន្ទុ)៖*

### ករណីទី ១៖ Group Cross-Validation និងការវាស់ ROC-AUC (ជំពូកទី ៧ — $5$ ពិន្ទុ)

```python
# ទិន្នន័យមានអ្នកជំងឺ 100 នាក់ (ម្នាក់មាន 5 កំណត់ត្រា = 500 ជួរដេក, patient_ids)
cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)  # កំហុសទី ១
for tr_idx, va_idx in cv.split(X, y):
    clf.fit(X[tr_idx], y[tr_idx])
    preds = clf.predict(X[va_idx])                               # កំហុសទី ២
    auc = roc_auc_score(y[va_idx], preds)
```

### ករណីទី ២៖ XGBoost Early Stopping និង Out-of-Fold Stacking (ជំពូកទី ៨ — $5$ ពិន្ទុ)

```python
# ១. ហ្វឹកហាត់ XGBoost ជាមួយ Early Stopping
xgb_model.fit(X_train, y_train, eval_set=[(X_test, y_test)], verbose=False)  # កំហុសទី ១

# ២. បង្កើត Meta-Features សម្រាប់ Stacking Meta-Learner
rf = RandomForestClassifier(n_estimators=200).fit(X_train, y_train)
lr = LogisticRegression().fit(X_train, y_train)
Z_meta = np.column_stack([rf.predict_proba(X_train)[:, 1], lr.predict_proba(X_train)[:, 1]])  # កំហុសទី ២
meta_clf = LogisticRegression().fit(Z_meta, y_train)
```

### ករណីទី ៣៖ PCA Preprocessing Pipeline និង `t-SNE` ក្នុង Production (ជំពូកទី ៩ — $5$ ពិន្ទុ)

```python
# ១. កាត់បន្ថយវិមាត្រទិន្នន័យមុនបំបែក Train/Test (ខ្នាត Features ខុសគ្នាដល់ 10,000x)
X_pca = PCA(n_components=5).fit_transform(X_all)                 # កំហុសទី ១
X_tr, X_te, y_tr, y_te = train_test_split(X_pca, y_all, test_size=0.2)

# ២. បញ្ជូនទិន្នន័យ Production ថ្មីចូល t-SNE ដែលបាន fit រួច
tsne = TSNE(n_components=2, random_state=42)
X_tr_2d = tsne.fit_transform(X_tr)
X_te_2d = tsne.transform(X_te)                                   # កំហុសទី ២
```

### ករណីទី ៤៖ Unsupervised Anomaly Detection ជាមួយ `IsolationForest` និង `LOF` (ជំពូកទី ៩ — $5$ ពិន្ទុ)

```python
# ១. វាស់ ROC-AUC នៃ IsolationForest (y_is_fraud: 1 = Fraud, 0 = Normal)
iso = IsolationForest(contamination=0.03, random_state=42).fit(X_train)
fraud_auc = roc_auc_score(y_test_is_fraud, iso.decision_function(X_test))  # កំហុសទី ១

# ២. ហ្វឹកហាត់ LOF លើទិន្នន័យស្អាត រួចទស្សន៍ទាយលើទិន្នន័យថ្មី X_test
lof = LocalOutlierFactor(n_neighbors=20).fit(X_clean_train)
test_flags = lof.predict(X_test)                                           # កំហុសទី ២
```

---

## ផ្នែកទី ៤៖ លំហាត់វិស្វកម្មសំយោគ — Applied Classical ML Capstone ($20$ ពិន្ទុ)

**ប្រធានបទ៖ ការកសាងប្រព័ន្ធ End-to-End Imbalanced Fraud & Anomaly Intelligence Pipeline**

ចូរសរសេរកូដ Python / Scikit-Learn ពេញលេញ ដើម្បីអនុវត្តភារកិច្ចទាំង $4$ ខាងក្រោមលើសំណុំទិន្នន័យ Imbalanced Binary Classification ដែលមានជួរឈរលេខ (`amount`, `velocity`, `age`), ជួរឈរប្រភេទ (`region`) និង Missing Values (`NaN`)៖

1. **($5$ ពិន្ទុ) Leak-Free Preprocessing & Unsupervised Anomaly Feature Engineering៖**
   * បំបែកទិន្នន័យជា **Development Set ($80\%$)** និង **Locked Hold-out Test Set ($20\%$)** ដោយប្រើ `stratify=y`។
   * សាងសង់ `ColumnTransformer` ដែលធ្វើ `SimpleImputer(strategy="median", add_indicator=True)` + `RobustScaler()` លើជួរឈរលេខ និង `OneHotEncoder(handle_unknown="ignore", sparse_output=False)` លើជួរឈរប្រភេទ។
   * ហ្វឹកហាត់ `IsolationForest(n_estimators=100, random_state=42)` **តែលើ `X_dev` ដែលបាន Transform រួច** ដើម្បីទាញយក `-iso.decision_function(...)` បន្ថែមជា Feature ថ្មី (Unsupervised-to-Supervised Feature Engineering) ដោយគ្មាន Data Leakage!
2. **($5$ ពិន្ទុ) Heterogeneous OOF Stacking Ensemble៖**
   * សាងសង់ `StackingClassifier` ដោយប្រើ `StratifiedKFold(n_splits=5, shuffle=True, random_state=42)` ដែលផ្សំ Base Learners ចម្រុះ $3$ គ្រួសារ៖ `LogisticRegression(class_weight="balanced")`, `RandomForestClassifier(n_estimators=100, max_depth=8, random_state=42)` និង `HistGradientBoostingClassifier(max_iter=100, learning_rate=0.05, random_state=42)` ជាមួយ Meta-Learner `LogisticRegression(C=0.5)`។
3. **($5$ ពិន្ទុ) OOF Business-Cost Threshold Optimization ($\tau^*$) & Test Evaluation：**
   * ប្រើ `cross_val_predict(..., method="predict_proba")` លើ `X_dev` ដើម្បីរក Optimal Threshold $\tau^* \in [0.05, 0.90]$ ដែលបង្រួម $\text{Business Cost} = 500 \cdot \text{FN} + 25 \cdot \text{FP}$។
   * ហ្វឹកហាត់ `StackingClassifier` លើ `X_dev` ទាំងមូល រួចរាយការណ៍ **Test ROC-AUC**, **Test PR-AUC**, **Test $F_1$ @ $\tau^*$** និង **Total Business Cost** លើ Locked Test Set។
4. **($5$ ពិន្ទុ) Permutation Importance Governance Audit & `joblib` Production Bundle：**
   * គណនា `permutation_importance` លើ Test Set ដើម្បីរក Top-3 Features សំខាន់បំផុត។
   * រក្សាទុក Production Bundle (`preprocessor`, `iso_forest`, `stacking_model`, `optimal_threshold`) ទៅឯកសារបណ្តោះអាសន្នដោយ `joblib.dump()` រួចផ្ទុកមកវិញ និងផ្ទៀងផ្ទាត់ការទស្សន៍ទាយលើអតិថិជនថ្មីដែលមានខេត្តថ្មី (`region="Kampot"`) និង `amount=np.nan`!

---
---

# មគ្គុទ្ទេសក៍ចម្លើយ និងតារាងដាក់ពិន្ទុ (Official Answer Key & Solutions Guide)

## ចម្លើយផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ)

| សំណួរ | ចម្លើយ | ការពន្យល់សង្ខេប |
| :---: | :---: | :--- |
| **១** | **ខ** | $C = 1/\lambda$ ដូច្នេះ `C=0.01` ($\lambda = 100$) បង្កើន Regularization ខ្លាំង និងកាត់បន្ថយ Variance។ |
| **២** | **គ** | Adjusted $R^2 = 1 - (1 - R^2)\frac{N-1}{N-d-1}$ ដាក់ពិន័យការបន្ថែម $d$ បើ $R^2$ មិនកើនសមាមាត្រ។ |
| **៣** | **ខ** | PR-AUC ប្រើ Precision និង Recall ដោយមិនរាប់ $\text{TN}$ ដែលមានចំនួនធំមហាសាលឡើយ។ |
| **៤** | **ក** | $\gamma$ ធំជ្រុលបង្រួមកាំឥទ្ធិពល RBF ឱ្យតូចចង្អៀត បង្កជាកោះតូចៗជុំវិញចំណុច Train (Overfitting)។ |
| **៥** | **ខ** | ស្លឹក Regression Tree ទស្សន៍ទាយតែមធ្យមភាគនៃទិន្នន័យហ្វឹកហាត់ក្នុងស្លឹកនោះ (Zero Extrapolation)។ |
| **៦** | **គ** | $\lim_{M \to \infty}\left(\rho\sigma^2 + \frac{1-\rho}{M}\sigma^2\right) = \mathbf{\rho\sigma^2}$ (កាត់បន្ថយបានតាម Feature Subsampling ក្នុង RF)។ |
| **៧** | **គ** | $\lim_{N \to \infty}\left(1 - \frac{1}{N}\right)^N = e^{-1} \approx \mathbf{36.8\%}$ ជា Out-of-Bag (OOB) Samples។ |
| **៨** | **ក** | LightGBM ប្រើ Leaf-wise (Best-First) Growth ចំណែក XGBoost Default ប្រើ Level-wise (Depth-wise)។ |
| **៩** | **ខ** | CatBoost ប្រើ Oblivious (Symmetric) Trees និង Ordered Target Statistics ការពារ Target Leakage។ |
| **១០** | **ខ** | លក្ខណៈ Local Accuracy (Additivity) នៃ SHAP៖ $f(\mathbf{x}) = \phi_0 + \sum_{j=1}^d \phi_j(\mathbf{x})$។ |
| **១១** | **ខ** | K-Means++ ជ្រើសរើស Centroid បន្ទាប់ដោយប្រូបាប៊ីលីតេ $P(\mathbf{x}_i) \propto D(\mathbf{x}_i)^2$។ |
| **១២** | **ខ** | HDBSCAN លុបបំបាត់ប៉ារ៉ាម៉ែត្រ $\varepsilon$ ថេរ និងរកចង្កោមដែលមានស្ថិរភាពតាមកម្រិតដង់ស៊ីតេនីមួយៗ។ |
| **១៣** | **ក** | Student-$t$ ($df=1$) ដោះស្រាយ Crowding Problem; t-SNE ជា Transductive គ្មាន `.transform()` ទេ។ |
| **១៤** | **ក** | Subsampling ($\psi = 256$) កាត់បន្ថយ Swamping និង Masking និងរក្សា Complexity $O(t\psi\log\psi)$។ |
| **១៥** | **ខ** | Scikit-Learn ត្រឡប់ `-1` សម្រាប់ Anomaly និងត្រូវប្រើ `-decision_function(X)` សម្រាប់ `roc_auc_score`។ |

---

## ចម្លើយផ្នែកទី ២៖ លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា ($30$ ពិន្ទុ)

### ដំណោះស្រាយលំហាត់ទី ១ ($10$ ពិន្ទុ)

**១. Classification Metrics & Business Cost ($4$ ពិន្ទុ)៖**
* **ក)**
  $$\text{Precision} = \frac{30}{30 + 20} = \frac{30}{50} = \mathbf{0.60} \quad (60.0\%)$$
  $$\text{Recall} = \frac{30}{30 + 10} = \frac{30}{40} = \mathbf{0.75} \quad (75.0\%)$$
  $$F_1 = 2 \cdot \frac{0.60 \times 0.75}{0.60 + 0.75} = \frac{0.90}{1.35} = \frac{2}{3} \approx \mathbf{0.6667} \quad (66.67\%)$$
* **ខ)** $\text{Total Business Cost} = 10 \times \$1,000 + 20 \times \$50 = \$10,000 + \$1,000 = \mathbf{\$11,000}$។

**២. CART Gini Impurity Reduction ($6$ ពិន្ទុ)៖**
* Parent ($5/10, 5/10$): $G(P) = 1 - (0.5^2 + 0.5^2) = \mathbf{0.50}$
* Left Child ($4/4, 0/4$): $G(L) = 1 - (1.0^2 + 0.0^2) = \mathbf{0.00}$
* Right Child ($1/6, 5/6$): $G(R) = 1 - \left(\left(\frac{1}{6}\right)^2 + \left(\frac{5}{6}\right)^2\right) = 1 - \frac{26}{36} = \frac{10}{36} = \frac{5}{18} \approx \mathbf{0.2778}$
* Weighted Gini Reduction:
  $$\Delta G = 0.50 - \left(\frac{4}{10}(0.00) + \frac{6}{10}\left(\frac{5}{18}\right)\right) = 0.50 - \frac{1}{6} = \frac{1}{3} \approx \mathbf{0.3333}$$

### ដំណោះស្រាយលំហាត់ទី ២ ($10$ ពិន្ទុ)

**១. XGBoost Second-Order Leaf Weights & Split Gain ($6$ ពិន្ទុ)៖**
* **ក)** សម្រាប់គំរូនីមួយៗ $h_i = 0.25$៖
  * Left Child ($y_1=1, y_2=1 \implies g_1 = g_2 = 0.5 - 1 = -0.5$): $G_L = -1.0, \; H_L = 0.5$
  * Right Child ($y_3=0, y_4=0 \implies g_3 = g_4 = 0.5 - 0 = +0.5$): $G_R = +1.0, \; H_R = 0.5$
  * ទម្ងន់ស្លឹកល្អបំផុត ($\lambda = 1.0$)៖
    $$w_L^* = -\frac{-1.0}{0.5 + 1.0} = \mathbf{+\frac{2}{3}} \approx +0.6667, \qquad w_R^* = -\frac{+1.0}{0.5 + 1.0} = \mathbf{-\frac{2}{3}} \approx -0.6667$$
* **ខ)** ដោយ $G_{\text{tot}} = G_L + G_R = 0.0$ និង $\gamma = 0.5$៖
  $$\text{Gain} = \frac{1}{2}\left[\frac{(-1.0)^2}{1.5} + \frac{(1.0)^2}{1.5} - \frac{0^2}{2.0}\right] - 0.5 = \frac{1}{2}\left(\frac{2}{3} + \frac{2}{3}\right) - 0.5 = \frac{2}{3} - \frac{1}{2} = \mathbf{+\frac{1}{6}} \approx +0.1667 > 0$$
  ដោយសារ $\text{Gain} > 0$ នោះ XGBoost នឹង **រក្សាទុកការបំបែកនេះ (Accept Split)**។

**២. Exact Shapley Values ($4$ ពិន្ទុ)៖**
* $f(\emptyset) = 10 \implies \phi_0 = \mathbf{10}$, $f(\{1\}) = 10 + 2(3) = 16$, $f(\{2\}) = 10$, $f(\{1, 2\}) = 10 + 6 + 4(3)(2) = 40$។
* $\phi_1 = \frac{1}{2}(16 - 10) + \frac{1}{2}(40 - 10) = 3 + 15 = \mathbf{+18}$
* $\phi_2 = \frac{1}{2}(10 - 10) + \frac{1}{2}(40 - 16) = 0 + 12 = \mathbf{+12}$
* ផ្ទៀងផ្ទាត់ Local Accuracy: $\phi_0 + \phi_1 + \phi_2 = 10 + 18 + 12 = \mathbf{40} = f(3, 2)$។

### ដំណោះស្រាយលំហាត់ទី ៣ ($10$ ពិន្ទុ)

**១. Silhouette Score ($4$ ពិន្ទុ)៖**
* $s(1) = \frac{4.8 - 1.2}{\max(1.2, 4.8)} = \frac{3.6}{4.8} = \mathbf{+0.75}$ (ចំណុចស្ថិតក្នុងចង្កោមត្រឹមត្រូវ និងដាច់ឆ្ងាយពីចង្កោមដទៃ)។
* $s(2) = \frac{1.5 - 3.0}{\max(3.0, 1.5)} = \frac{-1.5}{3.0} = \mathbf{-0.50}$ (ចំណុចស្ថិតនៅជិតចង្កោមដទៃជាងចង្កោមខ្លួនឯង — ត្រូវបានដាក់ខុសចង្កោម!)។

**២. Isolation Forest Anomaly Score ($3$ ពិន្ទុ)៖**
* $s(A, 256) = 2^{-2.56 / 10.24} = 2^{-0.25} \approx \mathbf{0.8409}$ (ជិត $1.0 \implies$ **Anomaly**)។
* $s(B, 256) = 2^{-15.36 / 10.24} = 2^{-1.50} \approx \mathbf{0.3536}$ ($< 0.5 \implies$ **Normal Inlier**)។

**៣. GMM Parameter Count ($K = 4, d = 20$) ($3$ ពិន្ទុ)៖**
* Mixing Weights ($\pi_k$): $K - 1 = 3$ | Means ($\boldsymbol{\mu}_k$): $4 \times 20 = 80$។
* `covariance_type="full"`: $4 \times \frac{20 \times 21}{2} = 840 \implies$ សរុប $= 3 + 80 + 840 = \mathbf{923 \text{ parameters}}$។
* `covariance_type="diag"`: $4 \times 20 = 80 \implies$ សរុប $= 3 + 80 + 80 = \mathbf{163 \text{ parameters}}$។

---

## ចម្លើយផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ ML ($20$ ពិន្ទុ)

### ករណីទី ១ ($5$ ពិន្ទុ)
* **កំហុសទី ១ (Group Leakage)៖** `StratifiedKFold` បំបែកកំណត់ត្រាអ្នកជំងឺដដែលឱ្យស្ថិតទាំងក្នុង Train និង Validation Folds ធ្វើឱ្យម៉ូដែលទន្ទេញចាំអត្តសញ្ញាណអ្នកជំងឺ ត្រូវប្រើ `StratifiedGroupKFold` ជាមួយ `groups=patient_ids`។
* **កំហុសទី ២ (Hard Predictions in `roc_auc_score`)៖** `clf.predict()` ត្រឡប់ `0/1` ជំនួសឱ្យ Continuous Probabilities `clf.predict_proba(X[va_idx])[:, 1]`។
* **កូដកែសម្រួល៖**
```python
cv = StratifiedGroupKFold(n_splits=5)
for tr_idx, va_idx in cv.split(X, y, groups=patient_ids):
    clf.fit(X[tr_idx], y[tr_idx])
    probs = clf.predict_proba(X[va_idx])[:, 1]
    auc = roc_auc_score(y[va_idx], probs)
```

### ករណីទី ២ ($5$ ពិន្ទុ)
* **កំហុសទី ១ (Early Stopping Test Leakage)៖** ការបញ្ជូន `(X_test, y_test)` ទៅក្នុង `eval_set` បណ្តាលឱ្យព័ត៌មាន Test Set លេចធ្លាយចូលការជ្រើសរើស `best_iteration` (ត្រូវបំបែក Validation Set ដាច់ដោយឡែក)។
* **កំហុសទី ២ (In-Sample Meta-Feature Leakage)៖** ការយក `rf.predict_proba(X_train)` (ដែល Overfit Train ជិត $100\%$) មកហ្វឹកហាត់ Meta-Learner ធ្វើឱ្យ Meta-Learner ផ្តល់ទម្ងន់ទាំងអស់ទៅលើ `rf` តែមួយមុខ (ត្រូវប្រើ Out-of-Fold `cross_val_predict` ឬ `StackingClassifier(cv=5)`)។
* **កូដកែសម្រួល៖**
```python
xgb_model.fit(X_tr, y_tr, eval_set=[(X_val, y_val)], verbose=False)

oof_rf = cross_val_predict(RandomForestClassifier(n_estimators=200), X_tr, y_tr, cv=5, method="predict_proba")[:, 1]
oof_lr = cross_val_predict(LogisticRegression(), X_tr, y_tr, cv=5, method="predict_proba")[:, 1]
Z_meta = np.column_stack([oof_rf, oof_lr])
meta_clf = LogisticRegression().fit(Z_meta, y_tr)
```

### ករណីទី ៣ ($5$ ពិន្ទុ)
* **កំហុសទី ១ (Unscaled PCA & Data Leakage)៖** ការ `fit` PCA លើ `X_all` មុនបំបែក Train/Test បង្ក Data Leakage ហើយការមិនធ្វើ `StandardScaler` មុន PCA ធ្វើឱ្យជួរឈរខ្នាតធំគ្របដណ្តប់ `PC1` ទាំងស្រុង។
* **កំហុសទី ២ (`TSNE.transform` Crash)៖** `TSNE` ជា Transductive Algorithm គ្មាន Method `.transform()` ទេ (ត្រូវប្រើ `UMAP` ឬ `PCA` សម្រាប់ Inductive Projection)។
* **កូដកែសម្រួល៖**
```python
X_tr, X_te, y_tr, y_te = train_test_split(X_all, y_all, test_size=0.2, random_state=42)
pca_pipe = Pipeline([("scaler", StandardScaler()), ("pca", PCA(n_components=5, random_state=42))])
X_tr_5d = pca_pipe.fit_transform(X_tr)
X_te_5d = pca_pipe.transform(X_te)
```

### ករណីទី ៤ ($5$ ពិន្ទុ)
* **កំហុសទី ១ (Inverted `decision_function` Sign)៖** `iso.decision_function(X)` ផ្តល់តម្លៃអវិជ្ជមានសម្រាប់ Fraud/Anomalies និងវិជ្ជមានសម្រាប់ Normal ដូច្នេះត្រូវដាក់សញ្ញាដក `-iso.decision_function(X_test)`។
* **កំហុសទី ២ (`LOF` `novelty=False`)៖** តាមលំនាំដើម `LocalOutlierFactor` កំណត់ `novelty=False` ដែលគ្មាន `.predict(X_test)` ទេ ត្រូវកំណត់ `novelty=True` (និងដាក់ `StandardScaler`)។
* **កូដកែសម្រួល៖**
```python
iso = IsolationForest(contamination=0.03, random_state=42).fit(X_train)
fraud_auc = roc_auc_score(y_test_is_fraud, -iso.decision_function(X_test))

lof_pipe = Pipeline([("sc", StandardScaler()), ("lof", LocalOutlierFactor(n_neighbors=20, novelty=True))])
lof_pipe.fit(X_clean_train)
test_flags = lof_pipe.predict(X_test)
```

---

## ចម្លើយផ្នែកទី ៤៖ កូដដំណោះស្រាយលំហាត់វិស្វកម្មសំយោគ ($20$ ពិន្ទុ)

```python
import tempfile
from pathlib import Path
import joblib
import numpy as np
import pandas as pd
from sklearn.compose import ColumnTransformer
from sklearn.ensemble import HistGradientBoostingClassifier, IsolationForest, RandomForestClassifier, StackingClassifier
from sklearn.impute import SimpleImputer
from sklearn.inspection import permutation_importance
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import average_precision_score, confusion_matrix, f1_score, roc_auc_score
from sklearn.model_selection import StratifiedKFold, cross_val_predict, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import OneHotEncoder, RobustScaler

# បង្កើតទិន្នន័យសប្បនិម្មិត Imbalanced Tabular Data (N=2,500, ~12% Fraud, មាន Categoricals & NaN)
rng = np.random.default_rng(42)
N = 2_500
amount = rng.lognormal(mean=4.2, sigma=0.85, size=N)
velocity = rng.exponential(scale=3.5, size=N)
age = rng.uniform(1.0, 1000.0, size=N)
region = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Takeo"], size=N)

logits = 0.55 * np.log1p(amount) + 0.25 * velocity - 0.002 * age + np.where(region == "Phnom Penh", 0.4, -0.1) - 4.3
y = (rng.random(N) < 1.0 / (1.0 + np.exp(-logits))).astype(int)

amount_obs = amount.copy()
amount_obs[rng.random(N) < 0.06] = np.nan
df = pd.DataFrame({"amount": amount_obs, "velocity": velocity, "age": age, "region": region})

# ១. Leak-Free Split & Preprocessing + Unsupervised IsolationForest Anomaly Feature (5 ពិន្ទុ)
X_dev, X_test, y_dev, y_test = train_test_split(df, y, test_size=0.20, stratify=y, random_state=42)

num_cols = ["amount", "velocity", "age"]
cat_cols = ["region"]
preprocessor = ColumnTransformer([
    ("num", Pipeline([("imp", SimpleImputer(strategy="median", add_indicator=True)), ("sc", RobustScaler())]), num_cols),
    ("cat", OneHotEncoder(handle_unknown="ignore", sparse_output=False), cat_cols),
])

X_dev_base = preprocessor.fit_transform(X_dev)
X_test_base = preprocessor.transform(X_test)

# ហ្វឹកហាត់ IsolationForest តែលើ X_dev_base ប៉ុណ្ណោះ ដើម្បីទាញយក Anomaly Score Feature!
iso_forest = IsolationForest(n_estimators=100, random_state=42).fit(X_dev_base)
dev_anom_score = -iso_forest.decision_function(X_dev_base)[:, np.newaxis]
test_anom_score = -iso_forest.decision_function(X_test_base)[:, np.newaxis]

X_dev_aug = np.hstack([X_dev_base, dev_anom_score])
X_test_aug = np.hstack([X_test_base, test_anom_score])

# ២. Heterogeneous OOF Stacking Ensemble (5 ពិន្ទុ)
cv_5 = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)
stacking_model = StackingClassifier(
    estimators=[
        ("lr", LogisticRegression(class_weight="balanced", max_iter=500, random_state=42)),
        ("rf", RandomForestClassifier(n_estimators=100, max_depth=8, n_jobs=-1, random_state=42)),
        ("gbdt", HistGradientBoostingClassifier(max_iter=100, learning_rate=0.05, random_state=42)),
    ],
    final_estimator=LogisticRegression(C=0.5, random_state=42),
    cv=cv_5,
    n_jobs=-1,
)

# ៣. OOF Business-Cost Threshold Optimization & Hold-out Test Evaluation (5 ពិន្ទុ)
oof_probs = cross_val_predict(stacking_model, X_dev_aug, y_dev, cv=cv_5, method="predict_proba", n_jobs=-1)[:, 1]

def calc_cost(y_true: np.ndarray, probs: np.ndarray, tau: float) -> float:
    preds = (probs >= tau).astype(int)
    _, fp, fn, _ = confusion_matrix(y_true, preds).ravel()
    return float(500.0 * fn + 25.0 * fp)

taus = np.linspace(0.05, 0.90, 86)
best_tau = float(taus[int(np.argmin([calc_cost(y_dev, oof_probs, float(t)) for t in taus]))])

stacking_model.fit(X_dev_aug, y_dev)
test_probs = stacking_model.predict_proba(X_test_aug)[:, 1]
test_preds_opt = (test_probs >= best_tau).astype(int)

print("=== Hold-out Test Performance ===")
print(f"ROC-AUC: {roc_auc_score(y_test, test_probs):.4f} | PR-AUC: {average_precision_score(y_test, test_probs):.4f}")
print(f"Optimal OOF Threshold tau*: {best_tau:.2f} | Test F1: {f1_score(y_test, test_preds_opt):.4f} | Cost: ${calc_cost(y_test, test_probs, best_tau):,.0f}")

# ៤. Permutation Importance Audit & Production Bundle Persistence (5 ពិន្ទុ)
feat_names = list(preprocessor.get_feature_names_out()) + ["iso_anomaly_score"]
perm = permutation_importance(stacking_model, X_test_aug, y_test, n_repeats=10, scoring="average_precision", random_state=42)
top3_idx = np.argsort(perm.importances_mean)[::-1][:3]
print("\n=== Top-3 Features by Test Permutation Importance ===")
for idx in top3_idx:
    print(f"  {feat_names[idx]:25} : {perm.importances_mean[idx]:+.4f}")

bundle = {
    "preprocessor": preprocessor,
    "iso_forest": iso_forest,
    "stacking_model": stacking_model,
    "optimal_threshold": best_tau,
}

with tempfile.TemporaryDirectory() as tmpdir:
    bundle_path = Path(tmpdir) / "fraud_intelligence_bundle.joblib"
    joblib.dump(bundle, bundle_path)

    loaded = joblib.load(bundle_path)
    unseen_customer = pd.DataFrame([{"amount": np.nan, "velocity": 9.5, "age": 45.0, "region": "Kampot"}])
    x_new_base = loaded["preprocessor"].transform(unseen_customer)
    x_new_anom = -loaded["iso_forest"].decision_function(x_new_base)[:, np.newaxis]
    x_new_aug = np.hstack([x_new_base, x_new_anom])

    prob_new = float(loaded["stacking_model"].predict_proba(x_new_aug)[0, 1])
    decision = "FLAGGED" if prob_new >= loaded["optimal_threshold"] else "NORMAL"
    print(f"\n=== Production Inference (Unseen 'Kampot' & NaN) ===")
    print(f"P(Fraud) = {prob_new:.4f} (Threshold = {loaded['optimal_threshold']:.2f}) -> {decision}")
```