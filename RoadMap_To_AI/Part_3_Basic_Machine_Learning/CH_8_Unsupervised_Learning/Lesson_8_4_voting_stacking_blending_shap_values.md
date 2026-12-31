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

### មេរៀនទី ៨.៤៖ ការបូកបញ្ចូលម៉ូដែលចម្រុះ (Voting, Stacking, Blending) និងការបកស្រាយម៉ូដែល Ensemble ជាមួយ SHAP Values

*(Heterogeneous Ensembles: Voting, Stacking, Blending, and Explainable AI with SHAP Values)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)

* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning

* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn** (`VotingClassifier`, `StackingClassifier`, `StackingRegressor`), **SHAP** (`TreeExplainer`), **NumPy**, **Pandas**

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនា និងប្រៀបធៀបស្ថាបត្យកម្ម Heterogeneous Ensembles** រួមមាន **Hard/Soft Voting**, **Blending** និង **Stacking (Stacked Generalization)** ដើម្បីផ្សំចំណុចខ្លាំងនៃគ្រួសារម៉ូដែលផ្សេងៗគ្នា (Linear + Kernel SVM + Random Forest + GBDT)។

2. **ពន្យល់ពីយន្តការ Out-of-Fold (OOF) Cross-Validation ក្នុង Stacking** ដើម្បីការពារបញ្ហា **Meta-Model Overfitting / Target Leakage** និងហេតុផលដែល Meta-Learner គួរជាម៉ូដែលសាមញ្ញមាន Regularization (ដូចជា `LogisticRegression` ឬ `Ridge`)។

3. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Shapley Values ពី Game Theory និង SHAP (SHapley Additive exPlanations)** រួមមានលក្ខណៈសម្បត្តិ **Local Accuracy** ($f(\mathbf{x}) = \phi_0 + \sum_{j=1}^d \phi_j$), ភាពខុសគ្នារវាង **TreeSHAP** និង **KernelSHAP** និងការបកស្រាយទាំង **Global** និង **Local Explainability**។

4. **សរសេរកូដ Python ដោយប្រើ Scikit-Learn, SHAP និង NumPy** ដើម្បីកសាង `VotingClassifier`, `StackingClassifier`, គណនា Exact Shapley Values ពីសូន្យ និងបង្កើតការពន្យល់លទ្ធផលម៉ូដែល AI ដល់អ្នកប្រើប្រាស់ក្នុងឧស្សាហកម្មហិរញ្ញវត្ថុ ឬវេជ្ជសាស្ត្រ។

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ៨.១–៨.៣ យើងបានសិក្សាពី **Homogeneous Ensembles** (Random Forest, XGBoost, LightGBM, CatBoost) ដែលផ្គុំម៉ូដែល **ប្រភេទតែមួយ** (Decision Trees សុទ្ធ)។ នៅក្នុងមេរៀននេះ យើងដោះស្រាយបញ្ហាធំៗ $2$ នៃវិស្វកម្ម ML កម្រិតខ្ពស់៖

1. **តើធ្វើដូចម្តេចដើម្បីផ្សំម៉ូដែលខុសគ្រួសារគ្នា (Heterogeneous Ensembles) ឱ្យកាន់តែខ្លាំងជាងម៉ូដែលនីមួយៗ?** (Voting, Blending, Stacking)

2. **តើធ្វើដូចម្តេចដើម្បីពន្យល់ពីមូលហេតុដែលម៉ូដែល Ensemble "Black-Box" សម្រេចចិត្តបែបនេះដល់ធនាគារ មន្ទីរពេទ្យ និងច្បាប់គ្រប់គ្រង AI?** (**Explainable AI — SHAP Values**)

### ២.១ ការបោះឆ្នោតរួមគ្នា (Voting Ensembles: Hard vs. Soft Voting)

**Voting** ផ្សំការទស្សន៍ទាយនៃម៉ូដែលមូលដ្ឋានចម្រុះ $M$ (ឧ. `LogisticRegression` + `RBF SVC` + `RandomForest` + `HistGBM`) ដែលហ្វឹកហាត់លើទិន្នន័យហ្វឹកហាត់ដូចគ្នា ដោយប្រើទម្ងន់ $w_m > 0$ ($\sum w_m = 1$)៖

* **Hard Voting (Majority Class Voting)៖** ម៉ូដែលនីមួយៗបោះឆ្នោតជ្រើសរើសស្លាកថ្នាក់ដាច់ $\hat{y}_m \in \{0, \dots, K-1\}$ រួចយកថ្នាក់ដែលមានសំឡេងច្រើនជាងគេ៖
  

  $$
  \hat{y}_{\text{hard}} = \arg\max_{c} \sum_{m=1}^{M} w_m \, \mathbb{I}(\hat{y}_m(\mathbf{x}) = c)
  $$

* **Soft Voting (Weighted Probability Averaging — ល្អជាង Hard Voting ស្ទើរគ្រប់ករណី!)៖** គណនាមធ្យមភាគទម្ងន់នៃ **ប្រូបាប៊ីលីតេទស្សន៍ទាយ** $\hat{p}_{m, c}(\mathbf{x})$ រួចយកថ្នាក់ដែលមានប្រូបាប៊ីលីតេមធ្យមខ្ពស់បំផុត៖
  

  $$
  \hat{p}_{\text{soft}, c}(\mathbf{x}) = \sum_{m=1}^{M} w_m \, \hat{p}_{m, c}(\mathbf{x}), \qquad \hat{y}_{\text{soft}} = \arg\max_{c} \hat{p}_{\text{soft}, c}(\mathbf{x})
  $$

  * **ឧទាហរណ៍ហេតុផលដែល Soft Voting ឈ្នះ Hard Voting៖** ឧបមាថាម៉ូដែល $3$ ផ្តល់ប្រូបាប៊ីលីតេថ្នាក់ `1` គឺ `[0.48, 0.49, 0.98]`៖

    * *Hard Voting:* `0, 0, 1` $\implies$ ទស្សន៍ទាយ **`0`** (ព្រោះ $2$ ទល់នឹង $1$ ទោះម៉ូដែលពីរដំបូងស្ទាក់ស្ទើរខ្លាំងក៏ដោយ!)។

    * *Soft Voting:* $\frac{0.48 + 0.49 + 0.98}{3} = 0.65 \implies$ ទស្សន៍ទាយ **`1`** (ផ្តល់ទម្ងន់ដល់ទំនុកចិត្តខ្ពស់ $0.98$ នៃម៉ូដែលទី ៣!)។

  * **លក្ខខណ្ឌចាំបាច់នៃ Soft Voting៖** គ្រប់ម៉ូដែលទាំងអស់ត្រូវតែមាន `.predict_proba()` (ឧ. `SVC` ត្រូវដាក់ `probability=True`) ហើយប្រសិនបើម៉ូដែលណាមួយមានប្រូបាប៊ីលីតេមិនទាន់ក្រិតល្អ គួរក្រិតដោយ `CalibratedClassifierCV` ជាមុន។

* **សម្រាប់ Regression (`VotingRegressor`)៖** យកមធ្យមភាគទម្ងន់ $\hat{y} = \sum_{m=1}^{M} w_m \hat{f}_m(\mathbf{x})$។

### ២.២ Stacking (Stacked Generalization) និង Blending

ខុសពី Voting ដែលយើងកំណត់ទម្ងន់ $w_m$ ដោយដៃ, **Stacking** (David Wolpert, 1992) បង្រៀនម៉ូដែលកម្រិតទី $2$ ហៅថា **Meta-Learner (`final_estimator`)** ឱ្យ **រៀនដោយស្វ័យប្រវត្តិ** ពីរបៀបផ្សំការទស្សន៍ទាយនៃម៉ូដែលកម្រិតទី $1$ (**Base Learners**) ឱ្យបានល្អបំផុត!

```
                    Training Data (X_train, y_train)
                                  │
        ┌─────────────────────────┼─────────────────────────┐
        ▼ (5-Fold OOF)            ▼ (5-Fold OOF)            ▼ (5-Fold OOF)
  [Base 1: LogReg]         [Base 2: RBF SVM]         [Base 3: HistGBM]
        │                         │                         │
   OOF_pred_1                OOF_pred_2                OOF_pred_3
        └─────────────────────────┼─────────────────────────┘
                                  ▼
           Meta-Features Matrix Z_oof = [OOF_pred_1, OOF_pred_2, OOF_pred_3]
                                  │
                                  ▼
             [Level-2 Meta-Learner: LogisticRegression / Ridge]
                                  │
                                  ▼
                          Final Prediction y_hat

```

#### ១. ហេតុអ្វី Stacking ត្រូវប្រើ Out-of-Fold (OOF) Predictions?

* **កំហុសគ្រោះថ្នាក់ (In-Sample Leakage)៖** ប្រសិនបើយើងហ្វឹកហាត់ Random Forest (Train Acc $= 100\%$) និង Logistic Regression (Train Acc $= 85\%$) លើ `X_train` ទាំងមូល រួចយកការទស្សន៍ទាយលើ `X_train` ដដែលនោះមកហ្វឹកហាត់ Meta-Learner នោះ Meta-Learner នឹងឃើញថា Random Forest ត្រូវ $100\%$ ហើយដាក់ទម្ងន់ $100\%$ លើ Random Forest (បោះចោល Logistic Regression) $\implies$ **Severe Meta-Overfitting!**

* **ដំណោះស្រាយ (Out-of-Fold CV ក្នុង `StackingClassifier`)៖** សម្រាប់ Base Model នីមួយៗ យើងប្រើ $K$-Fold CV ($K=5$) ដើម្បីទស្សន៍ទាយលើ Fold ដែលម៉ូដែលនោះ **មិនធ្លាប់ឃើញ** (OOF Predictions) បង្កើតបានជា Meta-Features $\mathbf{Z}_{\text{oof}} \in \mathbb{R}^{N \times M}$ សម្រាប់ហ្វឹកហាត់ Meta-Learner។ បន្ទាប់មក Base Models ទាំងអស់ត្រូវបានហ្វឹកហាត់ឡើងវិញលើ `X_train` $100\%$ សម្រាប់ប្រើពេល Test!

* **ការជ្រើសរើស Meta-Learner៖** ត្រូវប្រើម៉ូដែល **សាមញ្ញ និងមាន Regularization** (ឧ. `LogisticRegression` សម្រាប់ Classification, `RidgeCV` សម្រាប់ Regression) ដើម្បីការពារ Overfitting លើ Meta-Features។ *(ប៉ារ៉ាម៉ែត្រ `passthrough=True` អនុញ្ញាតឱ្យបញ្ជូន Features ដើម `X` ភ្ជាប់ជាមួយ Meta-Features ចូល Meta-Learner បើចាំបាច់)*។

#### ២. ភាពខុសគ្នារវាង Stacking និង Blending

* **Blending** គឺជាទម្រង់សាមញ្ញ និងលឿនជាងនៃ Stacking៖ ជំនួសឱ្យការធ្វើ $K$-Fold OOF Cross-Validation យើងបំបែក `X_train` ជា $2$ ផ្នែកដាច់ដោយឡែក (`Train_Base` $80\%$ និង `Holdout_Blend` $20\%$)។ ហ្វឹកហាត់ Base Models លើ `Train_Base` តែ $1$ ដង រួចយកការទស្សន៍ទាយលើ `Holdout_Blend` មកហ្វឹកហាត់ Meta-Learner។

* **Trade-off៖** Blending លឿនជាង Stacking $K$ ដង និងគ្មាន Leakage ងាយសរសេរ ប៉ុន្តែវាប្រើទិន្នន័យតិចជាង (Base Models បាត់ $20\%$ ទិន្នន័យ ហើយ Meta-Learner រៀនលើតែ $20\%$ ទិន្នន័យ — ងាយ Overfit បើទិន្នន័យតូច)។

| លក្ខណៈប្រៀបធៀប | Soft Voting | Blending (Hold-out) | Stacking (OOF $K$-Fold) | 
| ----- | ----- | ----- | ----- | 
| **ការរៀនទម្ងន់ផ្សំម៉ូដែល** | កំណត់ដោយដៃ (`weights`) | រៀនដោយ Meta-Learner | រៀនដោយ Meta-Learner | 
| **ការប្រើប្រាស់ទិន្នន័យ** | $100\%$ | បែងចែក ($80\%$ Base / $20\%$ Meta) | **$100\%$ (តាម OOF CV)** | 
| **ល្បឿនហ្វឹកហាត់** | លឿនបំផុត ($1\times$) | លឿន ($1\times$) | យឺតជាង ($K + 1$ ដង) | 
| **ភាពសមស្របតាមទំហំទិន្នន័យ** | គ្រប់ទំហំ | ទិន្នន័យធំ ($N > 100,000$) | **ទិន្នន័យតូច–មធ្យម ($N < 100,000$)** | 

### ២.៣ ការបកស្រាយម៉ូដែល Black-Box៖ Shapley Values និង SHAP (Explainable AI — XAI)

ម៉ូដែល Ensemble (Random Forest, XGBoost, LightGBM, Stacking) មានភាពសុក្រឹតខ្ពស់បំផុត ប៉ុន្តែវាជា **"ប្រអប់ខ្មៅ (Black-Box)"**។ ក្នុងវិស័យធនាគារ (ច្បាប់តម្រូវឱ្យប្រាប់អតិថិជនថា *ហេតុអ្វីសំណើកម្ចីរបស់គាត់ត្រូវបានបដិសេធ*), វេជ្ជសាស្ត្រ និងការពិនិត្យកំហុស Bias/Fairness យើងត្រូវការ **ការបកស្រាយដែលមានមូលដ្ឋានគណិតវិទ្យារឹងមាំ**។

#### ១. ប្រភពពី Cooperative Game Theory៖ Shapley Values (Lloyd Shapley, 1953 — ពានរង្វាន់ Nobel)

ស្រមៃថា Features ទាំង $d$ គឺជា "អ្នកលេង (Players)" ដែលសហការគ្នាបង្កើតលទ្ធផលទស្សន៍ទាយ $f(\mathbf{x})$ លើសពីមធ្យមភាគមូលដ្ឋាន $\phi_0 = \mathbb{E}[f(\mathbf{X})]$។ តើត្រូវចែករំលែកកម្រៃ (Credit/Contribution $\phi_j$) ឱ្យ Feature ទី $j$ យ៉ាងដូចម្តេចឱ្យ **យុត្តិធម៌បំផុត**?

**តម្លៃ Shapley (**$\phi_j$**)** គឺជាមធ្យមភាគទម្ងន់នៃ **ការរួមចំណែកបន្ថែម (Marginal Contribution)** នៃ Feature $j$ ឆ្លងកាត់ **គ្រប់សំណុំរង (Coalitions)** $S \subseteq F \setminus \{j\}$ ទាំងអស់៖

$$
\phi_j(f, \mathbf{x}) = \sum_{S \subseteq F \setminus \{j\}} \frac{\vert S \vert! \, (\vert F \vert - \vert S \vert - 1)!}{\vert F \vert!} \Big[ f_x(S \cup \{j\}) - f_x(S) \Big]
$$

ដែល $F$ ជាសំណុំ Features ទាំងអស់ ($\vert F \vert = d$), និង $f_x(S) = \mathbb{E}[f(\mathbf{X}) \mid \mathbf{X}_S = \mathbf{x}_S]$ ជាតម្លៃទស្សន៍ទាយរំពឹងទុកពេលស្គាល់តែ Features ក្នុង $S$។

#### ២. លក្ខណៈសម្បត្តិគណិតវិទ្យាទាំង ៣ នៃ SHAP (Lundberg & Lee, 2017)

**SHAP (SHapley Additive exPlanations)** បង្ហាញថា Shapley Value គឺជាវិធីបកស្រាយ **តែមួយគត់** ដែលផ្ទៀងផ្ទាត់លក្ខណៈសម្បត្តិទាំង $3$ ព្រមគ្នា៖

1. **Local Accuracy (Efficiency / Additivity) — សំខាន់បំផុត!៖** ផលបូកនៃតម្លៃ SHAP គ្រប់ Features ទាំងអស់ បូកនឹងតម្លៃមូលដ្ឋាន $\phi_0 = \mathbb{E}[f(\mathbf{X})]$ **ស្មើនឹងលទ្ធផលទស្សន៍ទាយពិតប្រាកដ** $f(\mathbf{x})$ **បេះបិទ!**
   

   $$
   f(\mathbf{x}) = \phi_0 + \sum_{j=1}^{d} \phi_j(\mathbf{x})
   $$

   * *ឧទាហរណ៍ជាក់ស្តែង (Local Explanation សម្រាប់អតិថិជនម្នាក់)៖*
     Base Expected Default Risk $\phi_0 = 0.20$
     $+$ `debt_ratio = 0.75` ($\phi_1 = +0.35$ — រុញហានិភ័យឡើងខ្លាំង!)
     $+$ `credit_score = 540` ($\phi_2 = +0.22$ — រុញហានិភ័យឡើង!)
     $+$ `income = $4,500` ($\phi_3 = -0.09$ — ជួយទាញហានិភ័យចុះ!)
     $=$ ការទស្សន៍ទាយចុងក្រោយ $f(\mathbf{x}) = 0.20 + 0.35 + 0.22 - 0.09 = \mathbf{0.68}$!

2. **Missingness៖** Feature ដែលមិនមានវត្តមាន/គ្មានឥទ្ធិពលក្នុងគំរូមាន $\phi_j = 0$។

3. **Consistency (Monotonicity)៖** ប្រសិនបើម៉ូដែលថ្មីពឹងផ្អែកលើ Feature $j$ ខ្លាំងជាងម៉ូដែលចាស់ នោះតម្លៃ $\phi_j$ នឹង **មិនថយចុះឡើយ** (ខុសពី MDI របស់ Decision Tree ដែលអាចបំពាន Consistency!)។

#### ៣. ក្បួនដោះស្រាយគណនា SHAP៖ TreeSHAP ធៀបនឹង KernelSHAP

* **Exact Shapley ទូទៅ៖** ត្រូវពិនិត្យ $2^d$ សំណុំរង (អិចស្ប៉ូណង់ស្យែល — មិនអាចគណនាបានពេល $d > 20$)។

* **TreeSHAP (`shap.TreeExplainer`) — លឿនបំផុតសម្រាប់ Tree Ensembles!៖** ទាញយករចនាសម្ព័ន្ធដើមឈើនៃ Random Forest, XGBoost, LightGBM និង CatBoost ដើម្បីគណនា **Exact SHAP Values** ក្នុងពេលពហុធា $O(T L D^2)$ (ដែល $T$ ជាចំនួនដើមឈើ, $L$ ជាចំនួនស្លឹក, $D$ ជាជម្រៅ) $\implies$ រត់ចប់ក្នុងប៉ុន្មានមិល្លីវិនាទី!

* **KernelSHAP / PermutationExplainer (Model-Agnostic)៖** ប្រើបានលើគ្រប់ម៉ូដែលទាំងអស់ (រួមទាំង `StackingClassifier`, SVM, Neural Networks) ដោយប្រើការប៉ាន់ស្មាន Sampling (យឺតជាង TreeSHAP ច្រើន)។

#### ៤. ការបកស្រាយ Global ធៀបនឹង Local និងតារាងប្រៀបធៀប XAI

* **Global Interpretability (Summary / Beeswarm Plot)៖** គណនាមធ្យមភាគនៃតម្លៃដាច់ខាត $\frac{1}{N}\sum_{i=1}^N \vert \phi_j^{(i)} \vert$ ដើម្បីដឹងថា Feature ណាសំខាន់ជាងគេទូទាំងប្រព័ន្ធ និងដឹងទិសដៅឥទ្ធិពល (តម្លៃខ្ពស់រុញ $\hat{y}$ ឡើង ឬចុះ)។

* **Local Interpretability (Waterfall / Force Plot)៖** ពន្យល់ការសម្រេចចិត្តសម្រាប់ **គំរូតែ** $1$ (ឧ. អតិថិជនម្នាក់ ឬប្រតិបត្តិការសង្ស័យ Fraud $1$ ករណី)។

| វិធីវាស់ Importance | មូលដ្ឋានគណិតវិទ្យា | ផ្តល់ Local Explanation? | បង្ហាញទិសដៅ ($+/-$)? | ធន់នឹង High-Cardinality Bias? | 
| ----- | ----- | :---: | :---: | :---: | 
| **MDI (`feature_importances_`)** | ការកាត់បន្ថយ Gini/MSE លើ Train | ទេ (Global តែមួយមុខ) | ទេ | **ទេ (លម្អៀងខ្លាំង)** | 
| **Permutation Importance** | ការធ្លាក់ចុះ Test Score ពេលលាយជួរឈរ | ទេ (Global តែមួយមុខ) | ទេ | បាទ/ចាស | 
| **SHAP (`TreeExplainer`)** | **Shapley Values (Game Theory)** | **បាទ/ចាស (គ្រប់ជួរដេក!)** | **បាទ/ចាស ($+/-$)** | **បាទ/ចាស (Consistent!)** | 

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install scikit-learn shap numpy pandas`)*

### ៣.១ Heterogeneous `VotingClassifier` (Soft Voting) និង `StackingClassifier` (OOF CV)

ឧទាហរណ៍ខាងក្រោមផ្សំគ្រួសារម៉ូដែលខុសគ្នាទាំង $4$ (**Logistic Regression** + **RBF Kernel SVM** + **Random Forest** + **HistGradientBoosting**) ដើម្បីបង្ហាញថា Heterogeneous Ensembles ឈ្នះម៉ូដែលនីមួយៗដាច់ដោយឡែក៖

```
import time
import numpy as np
from sklearn.datasets import make_classification
from sklearn.ensemble import (
    HistGradientBoostingClassifier,
    RandomForestClassifier,
    StackingClassifier,
    VotingClassifier,
)
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import StratifiedKFold, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC

# ១. បង្កើតទិន្នន័យ Non-Linear ស្មុគស្មាញ (N=2,500, 20 Features)
X, y = make_classification(
    n_samples=2_500, n_features=20, n_informative=10, n_redundant=5,
    n_clusters_per_class=2, flip_y=0.06, random_state=42,
)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

# ២. បង្កើត Base Learners ចម្រុះ ៤ គ្រួសារខុសគ្នា (Linear + Kernel + Bagging + Boosting)
# ចំណាំ៖ SVC ត្រូវដាក់ probability=True ដើម្បីប្រើក្នុង Soft Voting!
base_estimators = [
    ("lr", Pipeline([("sc", StandardScaler()), ("clf", LogisticRegression(C=0.5, random_state=42))])),
    ("svm", Pipeline([("sc", StandardScaler()), ("clf", SVC(kernel="rbf", C=2.0, probability=True, random_state=42))])),
    ("rf", RandomForestClassifier(n_estimators=150, max_depth=10, n_jobs=-1, random_state=42)),
    ("hgb", HistGradientBoostingClassifier(max_iter=150, learning_rate=0.05, max_leaf_nodes=31, random_state=42)),
]

# ៣. វាស់ពិន្ទុ Base Model នីមួយៗដាច់ដោយឡែក
print("=== ១. Individual Diverse Base Models (Test ROC-AUC) ===")
for name, est in base_estimators:
    est.fit(X_tr, y_tr)
    auc_val = roc_auc_score(y_te, est.predict_proba(X_te)[:, 1])
    print(f"  Base [{name:3}] Test ROC-AUC : {auc_val:.4f}")

# ៤. Soft Voting Ensemble (Weighted Probability Average)
voting_clf = VotingClassifier(
    estimators=base_estimators,
    voting="soft",
    weights=[1.0, 2.0, 1.5, 2.5],  # ផ្តល់ទម្ងន់ខ្ពស់ជាងដល់ម៉ូដែល Non-Linear ខ្លាំងៗ
    n_jobs=-1,
)

# ៥. Stacking Ensemble (ប្រើ 5-Fold OOF Predictions -> Regularized LogisticRegression Meta-Learner)
stacking_clf = StackingClassifier(
    estimators=base_estimators,
    final_estimator=LogisticRegression(C=0.5, random_state=42),
    cv=StratifiedKFold(n_splits=5, shuffle=True, random_state=42),
    stack_method="predict_proba",
    passthrough=False,
    n_jobs=-1,
)

print("\n=== ២. Heterogeneous Ensembles: Soft Voting vs OOF Stacking ===")
for label, ens in [("Soft Voting Ensemble", voting_clf), ("OOF Stacking Ensemble", stacking_clf)]:
    t0 = time.perf_counter()
    ens.fit(X_tr, y_tr)
    fit_s = time.perf_counter() - t0
    te_auc = roc_auc_score(y_te, ens.predict_proba(X_te)[:, 1])
    print(f"  {label:22} | Test ROC-AUC: {te_auc:.4f} | Fit Time: {fit_s:.2f} s")

# បង្ហាញទម្ងន់ដែល Meta-Learner បានរៀនដោយស្វ័យប្រវត្តិសម្រាប់ Base Model នីមួយៗ!
meta_weights = stacking_clf.final_estimator_.coef_[0]
print("\nLearned Meta-Learner Weights (Stacking):")
for (name, _), w in zip(base_estimators, meta_weights):
    print(f"  Meta Weight [{name:3}]: {w:+.4f}")

```

### ៣.២ ការបកស្រាយម៉ូដែល Tree Ensemble ជាមួយ SHAP (`TreeExplainer`)

```
import numpy as np
import pandas as pd
from sklearn.ensemble import RandomForestRegressor
from sklearn.model_selection import train_test_split

# ១. បង្កើតទិន្នន័យតម្លៃផ្ទះ (Regression) ដែលមានទំនាក់ទំនងច្បាស់លាស់សម្រាប់បកស្រាយ
rng = np.random.default_rng(42)
N = 600
df = pd.DataFrame({
    "area_sqm": rng.uniform(40, 250, size=N),
    "distance_km": rng.uniform(1, 25, size=N),
    "bedrooms": rng.integers(1, 6, size=N).astype(float),
    "random_noise": rng.standard_normal(N),
})
# តម្លៃពិត (ពាន់ដុល្លារ): ធំ => ថ្លៃ, ឆ្ងាយពីកណ្តាលក្រុង => ថោក, បន្ទប់ច្រើន => ថ្លៃ
y_price = 30.0 + 1.2 * df["area_sqm"] - 3.5 * df["distance_km"] + 15.0 * df["bedrooms"] + rng.normal(0, 8.0, size=N)

X_tr, X_te, y_tr, y_te = train_test_split(df, y_price, test_size=0.20, random_state=42)
rf_reg = RandomForestRegressor(n_estimators=100, max_depth=8, random_state=42).fit(X_tr, y_tr)

# ២. គណនា Global & Local SHAP Values ដោយប្រើ shap.TreeExplainer
try:
    import shap

    explainer = shap.TreeExplainer(rf_reg)
    shap_values = explainer.shap_values(X_te)  # Shape: (N_test, 4)
    base_val = float(np.atleast_1d(explainer.expected_value)[0])

    # Global Importance: មធ្យមភាគនៃ |SHAP| ទូទាំង Test Set
    print("=== ១. Global SHAP Feature Importance (Mean |SHAP| in $k) ===")
    mean_abs_shap = np.mean(np.abs(shap_values), axis=0)
    for col, imp in sorted(zip(df.columns, mean_abs_shap), key=lambda x: x[1], reverse=True):
        print(f"  {col:14} | Mean |SHAP|: ${imp:6.2f}k")

    # Local Explanation សម្រាប់ផ្ទះទី 0 ក្នុង Test Set និងផ្ទៀងផ្ទាត់ Local Accuracy!
    idx = 0
    pred_0 = float(rf_reg.predict(X_te.iloc[[idx]])[0])
    shap_sum_0 = base_val + float(np.sum(shap_values[idx]))

    print(f"\n=== ២. Local SHAP Waterfall Explanation (House #{idx}) ===")
    print(f"  Base Expected Price (phi_0) : ${base_val:7.2f}k")
    for col, f_val, phi in zip(df.columns, X_te.iloc[idx], shap_values[idx]):
        print(f"    + {col:12} = {f_val:6.2f} -> SHAP contribution: {phi:+7.2f}k")
    print(f"  Sum (phi_0 + sum(phi_j))    : ${shap_sum_0:7.2f}k")
    print(f"  Actual Model Prediction     : ${pred_0:7.2f}k (Exact Local Accuracy: {np.isclose(shap_sum_0, pred_0)})")
except ImportError:
    print("សូមតំឡើងបណ្ណាល័យ SHAP ដោយពាក្យបញ្ជា៖ pip install shap")

```

### ៣.៣ ការផ្ទៀងផ្ទាត់រូបមន្ត Exact Shapley Values ពីសូន្យដោយ NumPy (គ្មានបណ្ណាល័យខាងក្រៅ!)

កូដខាងក្រោមគណនា **Exact Shapley Values** តាមរូបមន្ត Game Theory ដោយផ្ទាល់លើអនុគមន៍ Non-Linear $3$ អថេរដែលមានអន្តរកម្ម ($f(x_1, x_2, x_3) = 10 + 4x_1 - 2x_2 + 6 x_1 x_2 + 0 \cdot x_3$) ដើម្បីឱ្យនិស្សិតឃើញច្បាស់ពីរបៀបដែល Shapley ចែករំលែកឥទ្ធិពលអន្តរកម្ម $6 x_1 x_2$ យ៉ាងយុត្តិធម៌៖

```
import itertools
import math
import numpy as np

def exact_shapley_3features(f_coalition, n_features: int = 3) -> tuple[float, np.ndarray]:
    """គណនា Exact Shapley Values តាមរូបមន្ត Game Theory សម្រាប់គ្រប់ Coalition S ទាំងអស់។"""
    all_feats = set(range(n_features))
    phi_0 = float(f_coalition(frozenset()))
    shap_vals = np.zeros(n_features, dtype=np.float64)

    for j in range(n_features):
        others = list(all_feats - {j})
        for r in range(len(others) + 1):
            for subset in itertools.combinations(others, r):
                S = frozenset(subset)
                weight = (math.factorial(len(S)) * math.factorial(n_features - len(S) - 1)) / math.factorial(n_features)
                marginal = f_coalition(S | {j}) - f_coalition(S)
                shap_vals[j] += weight * marginal

    return phi_0, shap_vals

# ឧទាហរណ៍៖ f(x1, x2, x3) = 10 + 4*x1 - 2*x2 + 6*x1*x2 (សន្មត background baseline = [0, 0, 0])
# ចង់ពន្យល់ចំណុច x = [2.0, 3.0, 5.0] -> f(x) = 10 + 8 - 6 + 36 = 48.0
x_target = [2.0, 3.0, 5.0]

def eval_coalition(S: frozenset[int]) -> float:
    x1 = x_target[0] if 0 in S else 0.0
    x2 = x_target[1] if 1 in S else 0.0
    return 10.0 + 4.0 * x1 - 2.0 * x2 + 6.0 * x1 * x2

phi0, phis = exact_shapley_3features(eval_coalition, n_features=3)
f_x = eval_coalition(frozenset({0, 1, 2}))

print("=== Exact Shapley Values from Scratch (f = 10 + 4*x1 - 2*x2 + 6*x1*x2 at x=[2, 3, 5]) ===")
print(f"Base Value (phi_0)     : {phi0:.2f}")
print(f"Shapley Values [1,2,3] : {np.round(phis, 2).tolist()}  (អន្តរកម្ម 6*x1*x2 = +36 ចែកស្មើគ្នា +18/+18!)")
print(f"phi_0 + sum(phi_j)     : {phi0 + np.sum(phis):.2f} == Actual f(x) = {f_x:.2f} (Exact Local Accuracy!)")

```

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Heterogeneous Ensembles** ផ្សំម៉ូដែលខុសគ្រួសារគ្នា (Linear + SVM + RF + GBDT) ដើម្បីទាញយកភាពចម្រុះ (Diversity) អតិបរមា៖

  * **Soft Voting** គណនាមធ្យមភាគទម្ងន់ប្រូបាប៊ីលីតេ (ល្អជាង Hard Voting ព្រោះគិតពីទំនុកចិត្តម៉ូដែល)។

  * **Stacking (`StackingClassifier`)** ប្រើ **Out-of-Fold (OOF) CV** ដើម្បីហ្វឹកហាត់ Meta-Learner សាមញ្ញ (ដូចជា `LogisticRegression`/`Ridge`) ដោយគ្មាន Leakage។ **Blending** ប្រើ Hold-out Set ជំនួស OOF (លឿនជាង តែប្រើទិន្នន័យតិចជាង)។

* **SHAP (SHapley Additive exPlanations)** ផ្អែកលើ Cooperative Game Theory ដែលធានាលក្ខណៈ **Local Accuracy** ($f(\mathbf{x}) = \phi_0 + \sum \phi_j$), **Missingness** និង **Consistency**។

* **`shap.TreeExplainer` (TreeSHAP)** គណនា Exact SHAP Values ក្នុងពេលលឿនបំផុតសម្រាប់ Tree Ensembles និងផ្តល់ទាំង **Global Importance** និង **Local Waterfall Explanations** សម្រាប់អតិថិជនម្នាក់ៗ។

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ឱ្យអនុគមន៍ $2$ អថេរ $f(x_1, x_2) = 5 + 3x_1 + 2x_1 x_2$ ដោយតម្លៃ Baseline គឺ $(0, 0)$ ហើយយើងចង់ពន្យល់ចំណុច $\mathbf{x} = (2, 4)$៖

   * ក) គណនាតម្លៃ $f(\emptyset)$, $f(\{1\})$, $f(\{2\})$ និង $f(\{1, 2\})$។

   * ខ) គណនាដោយដៃនូវ **Exact Shapley Values** $\phi_1$ និង $\phi_2$ តាមរូបមន្ត Game Theory រួចផ្ទៀងផ្ទាត់លក្ខណៈ **Local Accuracy** ($\phi_0 + \phi_1 + \phi_2 = f(\mathbf{x})$)។

2. ពន្យល់ពីភាពខុសគ្នារវាង **Hard Voting** និង **Soft Voting**។ ហេតុអ្វីបានជាការផ្សំម៉ូដែល `LogisticRegression` + `RBF SVM` + `XGBoost` ក្នុង Soft Voting ជាទូទៅផ្តល់ផលចំណេញច្រើនជាងការផ្សំ `XGBoost` ចំនួន $3$ គ្រឿងដែលមាន Hyperparameters ប្រហាក់ប្រហែលគ្នា?

3. ពន្យល់ពីភាពខុសគ្នារវាង **Stacking** និង **Blending** ព្រមទាំងមូលហេតុដែល **Meta-Learner** ក្នុង Stacking គួរតែជាម៉ូដែលលីនែអ៊ែរសាមញ្ញ (`LogisticRegression` / `Ridge`) ជំនួសឱ្យ Deep Neural Network ឬ Unpruned Random Forest។

4. ប្រៀបធៀប **MDI (`feature_importances_`)**, **Permutation Importance** និង **SHAP Values**។ ហេតុអ្វីបានជាធនាគារដែលបដិសេធសំណើកម្ចីរបស់អតិថិជនម្នាក់ ត្រូវការ **Local SHAP** ជំនួសឱ្យ MDI ឬ Permutation Importance?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Meta-Model Leakage ក្នុង Manual Stacking!)៖** និស្សិតម្នាក់ព្យាយាមសរសេរ Stacking ដោយដៃ ប៉ុន្តែគាត់យកការទស្សន៍ទាយលើ `X_train` ដដែលមកហ្វឹកហាត់ Meta-Learner ធ្វើឱ្យ Meta-Learner បោះចោលម៉ូដែលល្អផ្សេងទៀត ហើយ Overfit លើ Test Set៖

```
# កំហុសធ្ងន់ធ្ងរ (In-Sample Meta-Feature Leakage!):
rf = RandomForestClassifier(random_state=42).fit(X_train, y_train)
lr = LogisticRegression().fit(X_train, y_train)

# ទស្សន៍ទាយលើ X_train ដដែលដែល rf ទើបតែទន្ទេញចាំ 100%!
Z_train = np.column_stack([rf.predict_proba(X_train)[:, 1], lr.predict_proba(X_train)[:, 1]])
meta = LogisticRegression().fit(Z_train, y_train)

```

* **សំណួរ៖** ហេតុអ្វីបានជា `meta` នឹងផ្តល់ទម្ងន់ស្ទើរតែទាំងអស់ទៅឱ្យ `rf` ហើយព្រងើយកន្តើយនឹង `lr`? តើត្រូវកែសម្រួលដំណើរការបង្កើត `Z_train` យ៉ាងដូចម្តេច?

**ករណីទី ២ (`AttributeError` ក្នុង `VotingClassifier(voting="soft")`)៖** វិស្វករម្នាក់បង្កើត `VotingClassifier(estimators=[("lr", LogisticRegression()), ("svc", SVC(kernel="rbf"))], voting="soft")` ប៉ុន្តែពេលហៅ `.predict(X_test)` កម្មវិធីលោត `AttributeError: predict_proba is not available when probability=False`!

* **សំណួរ៖** ហេតុអ្វីបានជាកើត Error នេះ ហើយតើត្រូវកែ `SVC(...)` យ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ Manual Hold-out Blending Ensemble ធៀបនឹង `StackingClassifier`)៖**

   * ប្រើទិន្នន័យ `X_tr, X_te, y_tr, y_te` ពីផ្នែក ៣.១ (`make_classification`)។

   * អនុវត្ត **Blending** ដោយដៃ៖ បំបែក `X_tr` ជា `X_base` ($75\%$) និង `X_blend` ($25\%$), ហ្វឹកហាត់ Base Models $3$ (`LogisticRegression`, `RandomForest`, `HistGradientBoosting`) លើ `X_base`, បង្កើត Meta-Features លើ `X_blend` និងហ្វឹកហាត់ `LogisticRegression` Meta-Learner រួចប្រៀបធៀប **Test ROC-AUC** និង **Fit Time** ជាមួយ `StackingClassifier(cv=5)`។

2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់ Exact Shapley លើលំហាត់ទ្រឹស្តីទី ១ ដោយកូដ Python)៖**

   * ប្រើអនុគមន៍ `exact_shapley_3features` (កែឱ្យទទួល `n_features` ទូទៅ) ដើម្បីផ្ទៀងផ្ទាត់ចម្លើយគណនាដោយដៃនៃសំណួរទ្រឹស្តីទី $1$ ($f(x_1, x_2) = 5 + 3x_1 + 2x_1 x_2$ ត្រង់ $(2, 4)$) និងសាកល្បងបន្ថែមលើម៉ូដែលលីនែអ៊ែរគ្មានអន្តរកម្ម $g(x_1, x_2) = 5 + 3x_1 - 4x_2$ ដើម្បីបង្ហាញថាក្នុងម៉ូដែលលីនែអ៊ែរ $\phi_j = w_j (x_j - x_{j,\text{base}})$!

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)

1. ការគណនា Exact Shapley Values ដោយដៃ ($f(x_1, x_2) = 5 + 3x_1 + 2x_1 x_2$, Baseline $(0, 0)$, Target $(2, 4)$)៖

   * **ក)**
     * $f(\emptyset) = 5$ ($\phi_0 = 5$)
     * $f(\{1\}) = 5 + 3(2) + 0 = 11$
     * $f(\{2\}) = 5 + 0 + 0 = 5$
     * $f(\{1, 2\}) = 5 + 3(2) + 2(2)(4) = 5 + 6 + 16 = 27$

   * **ខ)** សម្រាប់ $d = 2$ ទម្ងន់របស់សំណុំទំហំ $0$ និងទំហំ $1$ គឺ $\frac{0!1!}{2!} = \frac{1}{2}$ និង $\frac{1!0!}{2!} = \frac{1}{2}$៖
     * $\phi_1 = \frac{1}{2}[f(\{1\}) - f(\emptyset)] + \frac{1}{2}[f(\{1, 2\}) - f(\{2\})] = \frac{1}{2}(11 - 5) + \frac{1}{2}(27 - 5) = 3 + 11 = \mathbf{+14}$
     * $\phi_2 = \frac{1}{2}[f(\{2\}) - f(\emptyset)] + \frac{1}{2}[f(\{1, 2\}) - f(\{1\})] = \frac{1}{2}(5 - 5) + \frac{1}{2}(27 - 11) = 0 + 8 = \mathbf{+8}$
     * **ផ្ទៀងផ្ទាត់ Local Accuracy៖** $\phi_0 + \phi_1 + \phi_2 = 5 + 14 + 8 = \mathbf{27} = f(2, 4)$ (ត្រូវបេះបិទ! អន្តរកម្ម $+16$ ត្រូវបានចែកស្មើគ្នា $+8$ សម្រាប់ $x_1$ និង $+8$ សម្រាប់ $x_2$)។

2. **Hard Voting** ប្រើតែស្លាកចុងក្រោយ (មិនខ្វល់ពីកម្រិតទំនុកចិត្ត) ចំណែក **Soft Voting** គណនាមធ្យមភាគប្រូបាប៊ីលីតេ។ ការផ្សំម៉ូដែលខុសគ្រួសារគ្នា (`LogReg` + `RBF SVM` + `XGBoost`) បង្កើត **Model Diversity ខ្ពស់** (កូរ៉េឡាស្យុងនៃកំហុស $\rho$ ទាប ព្រោះម៉ូដែលនីមួយៗបង្កើតកំហុសលើចំណុចផ្សេងៗគ្នា) ចំណែកការផ្សំ `XGBoost` $3$ គ្រឿងស្រដៀងគ្នាមាន $\rho \approx 1$ ដែលស្ទើរមិនជួយកាត់បន្ថយកំហុសឡើយ។

3. **Stacking** ប្រើ $K$-Fold OOF CV (ប្រើទិន្នន័យ $100\%$ តែយឺតជាង $K$ ដង) ចំណែក **Blending** ប្រើ Hold-out Validation Set តែ $1$ (លឿនជាង តែបាត់បង់ទិន្នន័យខ្លះ)។ **Meta-Learner** គួរជាម៉ូដែលសាមញ្ញមាន Regularization ព្រោះ Meta-Features មានកូរ៉េឡាស្យុងខ្ពស់គ្នាខ្លាំង (សុទ្ធតែទស្សន៍ទាយ $y$ ដូចគ្នា) ហើយការប្រើម៉ូដែលស្មុគស្មាញដូច Unpruned Forest នឹង Overfit ភ្លាមៗលើកំហុសនៃ Base Models!

4. MDI និង Permutation Importance ផ្តល់តែ **Global Importance** (ពិន្ទុរួមលើតារាងទាំងមូល) មិនអាចប្រាប់បានទេថា *សម្រាប់អតិថិជនឈ្មោះ សុខា តើកត្តាណាខ្លះរុញឱ្យសំណើកម្ចីគាត់ត្រូវបដិសេធ*។ **Local SHAP** ផ្តល់ការបំបែកតម្លៃព្យាករណ៍ជាក់លាក់សម្រាប់អតិថិជនម្នាក់ៗ ($f(\mathbf{x}) = \phi_0 + \sum \phi_j$) ព្រមទាំងសញ្ញា $+/-$ ច្បាស់លាស់។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)

1. **ករណីទី ១ (In-Sample Stacking Leakage)៖** ដោយសារ `rf` មាន Train Accuracy ជិត $100\%$ លើ `X_train` នោះ Meta-Learner ឃើញថាជួរឈរទី ១ (`rf`) ត្រឹមត្រូវឥតខ្ចោះ ដូច្នេះវាដាក់ទម្ងន់ធំខ្លាំងលើ `rf` និងស្ទើរ $0$ លើ `lr` ធ្វើឱ្យបាត់បង់អត្ថប្រយោជន៍នៃ Ensemble។ **ដំណោះស្រាយ៖** ត្រូវប្រើ `cross_val_predict(..., method="predict_proba")` ដើម្បីបង្កើត Out-of-Fold `Z_train` ឬប្រើ **`StackingClassifier(cv=5)`** របស់ Scikit-Learn ដោយផ្ទាល់!

2. **ករណីទី ២ (`VotingClassifier` Soft Voting Crash)៖** Soft Voting ត្រូវការ `.predict_proba()` ពីគ្រប់ Base Estimators ប៉ុន្តែ `SVC` កំណត់ `probability=False` ជាលំនាំដើម។ **កូដកែសម្រួល៖** ប្តូរទៅ `SVC(kernel="rbf", probability=True)` (ឬរុំក្នុង `CalibratedClassifierCV`)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```
import itertools
import math
import time
import numpy as np
from sklearn.datasets import make_classification
from sklearn.ensemble import HistGradientBoostingClassifier, RandomForestClassifier, StackingClassifier
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import StratifiedKFold, train_test_split
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Manual Hold-out Blending vs OOF StackingClassifier ---
X, y = make_classification(
    n_samples=2_500, n_features=20, n_informative=10, n_redundant=5,
    n_clusters_per_class=2, flip_y=0.06, random_state=42,
)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

def get_base_models():
    return [
        ("lr", Pipeline([("sc", StandardScaler()), ("clf", LogisticRegression(C=0.5, random_state=42))])),
        ("rf", RandomForestClassifier(n_estimators=120, max_depth=10, n_jobs=-1, random_state=42)),
        ("hgb", HistGradientBoostingClassifier(max_iter=120, learning_rate=0.05, random_state=42)),
    ]

# ១. Manual Blending (75% Base Train / 25% Blend Hold-out)
t0 = time.perf_counter()
X_base, X_blend, y_base, y_blend = train_test_split(X_tr, y_tr, test_size=0.25, stratify=y_tr, random_state=42)
blend_models = get_base_models()
for _, m in blend_models:
    m.fit(X_base, y_base)

Z_blend = np.column_stack([m.predict_proba(X_blend)[:, 1] for _, m in blend_models])
Z_test_blend = np.column_stack([m.predict_proba(X_te)[:, 1] for _, m in blend_models])
meta_blend = LogisticRegression(C=0.5, random_state=42).fit(Z_blend, y_blend)
t_blend = time.perf_counter() - t0
auc_blend = roc_auc_score(y_te, meta_blend.predict_proba(Z_test_blend)[:, 1])

# ២. OOF StackingClassifier (5-Fold CV លើ X_tr 100%)
t0 = time.perf_counter()
stack_clf = StackingClassifier(
    estimators=get_base_models(),
    final_estimator=LogisticRegression(C=0.5, random_state=42),
    cv=StratifiedKFold(n_splits=5, shuffle=True, random_state=42),
    n_jobs=-1,
).fit(X_tr, y_tr)
t_stack = time.perf_counter() - t0
auc_stack = roc_auc_score(y_te, stack_clf.predict_proba(X_te)[:, 1])

print("=== Lab 1: Hold-out Blending vs 5-Fold OOF Stacking ===")
print(f"Blending (Hold-out 25%) | Test ROC-AUC: {auc_blend:.4f} | Fit Time: {t_blend:.2f} s")
print(f"Stacking (5-Fold OOF)   | Test ROC-AUC: {auc_stack:.4f} | Fit Time: {t_stack:.2f} s\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ General Exact Shapley Verification ---
def exact_shapley(f_coalition, n_features: int) -> tuple[float, np.ndarray]:
    all_f = set(range(n_features))
    phi0 = float(f_coalition(frozenset()))
    phis = np.zeros(n_features, dtype=np.float64)
    for j in range(n_features):
        others = list(all_f - {j})
        for r in range(len(others) + 1):
            for sub in itertools.combinations(others, r):
                S = frozenset(sub)
                w = (math.factorial(len(S)) * math.factorial(n_features - len(S) - 1)) / math.factorial(n_features)
                phis[j] += w * (f_coalition(S | {j}) - f_coalition(S))
    return phi0, phis

# ផ្ទៀងផ្ទាត់សំណួរទ្រឹស្តីទី ១: f(x1, x2) = 5 + 3*x1 + 2*x1*x2 at x=(2, 4)
def f_q1(S: frozenset[int]) -> float:
    x1 = 2.0 if 0 in S else 0.0
    x2 = 4.0 if 1 in S else 0.0
    return 5.0 + 3.0 * x1 + 2.0 * x1 * x2

p0_q1, phis_q1 = exact_shapley(f_q1, n_features=2)

# ផ្ទៀងផ្ទាត់ម៉ូដែលលីនែអ៊ែរគ្មានអន្តរកម្ម: g(x1, x2) = 5 + 3*x1 - 4*x2 at x=(2, 4)
def g_lin(S: frozenset[int]) -> float:
    x1 = 2.0 if 0 in S else 0.0
    x2 = 4.0 if 1 in S else 0.0
    return 5.0 + 3.0 * x1 - 4.0 * x2

p0_g, phis_g = exact_shapley(g_lin, n_features=2)

print("=== Lab 2: Exact Shapley Verification ===")
print(f"Non-Linear f(2,4)=27 -> phi_0={p0_q1:.1f}, phis={phis_q1.tolist()} (Expected: [14.0, 8.0])")
print(f"Linear     g(2,4)=-5 -> phi_0={p0_g:.1f}, phis={phis_g.tolist()} (Exact w_j*x_j = [6.0, -16.0]!)")
```