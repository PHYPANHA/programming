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
## ជំពូកទី ១៖ ពិជគណិតលីនែអ៊ែរសម្រាប់វិទ្យាសាស្ត្រទិន្នន័យ (៣៥ ម៉ោង)

### មេរៀនទី ១.៣៖ ប្រព័ន្ធសមីការលីនែអ៊ែរ និងចន្លោះវ៉ិចទ័រ (Linear Systems, Vector Spaces, and Orthogonality)

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **សរសេរ និងដោះស្រាយប្រព័ន្ធសមីការលីនែអ៊ែរ** ជាទម្រង់ម៉ាទ្រីស $\mathbf{Ax} = \mathbf{b}$ ព្រមទាំងវិភាគលក្ខខណ្ឌនៃឫសតាមរយៈ **ដេទែមីណង់ (Determinant)**, **ម៉ាទ្រីសច្រាស (Matrix Inverse)** និង **លេខលក្ខខណ្ឌ (Condition Number)**។
2. **ពន្យល់ពីគោលគំនិតស្នូលនៃចន្លោះវ៉ិចទ័រ (Vector Spaces)** រួមមាន បន្សំលីនែអ៊ែរ (**Linear Combination**), **Span**, **ភាពឯករាជ្យលីនែអ៊ែរ (Linear Independence)**, **មូលដ្ឋាន (Basis)** និង **រ៉ង់នៃម៉ាទ្រីស (Matrix Rank)** ព្រមទាំងផលប៉ះពាល់របស់វាលើបញ្ហា **Multicollinearity** ក្នុង Machine Learning។
3. **អនុវត្តគោលការណ៍ភាពកែង (Orthogonality)**, **ម៉ាទ្រីសអ័រតូកូណាល់ (Orthogonal Matrices)**, **ចំណោលកែង (Orthogonal Projection)** និង **ការបំបែកម៉ាទ្រីស QR** ដើម្បីយល់ពីគ្រឹះនៃក្បួនដោះស្រាយ **Least Squares** និង **Moore-Penrose Pseudoinverse**។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch** ដើម្បីដោះស្រាយប្រព័ន្ធសមីការប្រកបដោយស្ថិរភាពតួលេខ (Numerical Stability) ពិនិត្យ Rank រកឃើញ Multicollinearity និងអនុវត្ត Linear Regression តាមវិធី Least Squares។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

នៅក្នុងវិទ្យាសាស្ត្រទិន្នន័យ និង Machine Learning ការស្វែងរកប៉ារ៉ាម៉ែត្រល្អបំផុតនៃម៉ូដែលមួយ ច្រើនតែបង្រួមមកជាបញ្ហាដោះស្រាយប្រព័ន្ធសមីការលីនែអ៊ែរ និងការទម្លាក់ចំណោលវ៉ិចទ័រនៅក្នុងចន្លោះពហុវិមាត្រ។ ការយល់ដឹងពីរចនាសម្ព័ន្ធចន្លោះវ៉ិចទ័រ និងភាពកែង គឺជាគ្រឹះចាំបាច់មុននឹងឈានទៅរៀនការបំបែកម៉ាទ្រីស (SVD/PCA) និងក្បួនដោះស្រាយ Machine Learning។

### ២.១ ប្រព័ន្ធសមីការលីនែអ៊ែរ ដេទែមីណង់ និងម៉ាទ្រីសច្រាស (Linear Systems, Determinant & Inverse)

ប្រព័ន្ធសមីការលីនែអ៊ែរដែលមាន $m$ សមីការ និង $n$ អញ្ញាត អាចសរសេរសង្ខេបជាទម្រង់ម៉ាទ្រីស៖

$$\mathbf{A}\mathbf{x} = \mathbf{b}$$

ដែល $\mathbf{A} \in \mathbb{R}^{m \times n}$ ជាម៉ាទ្រីសមេគុណ, $\mathbf{x} \in \mathbb{R}^n$ ជាវ៉ិចទ័រអញ្ញាត និង $\mathbf{b} \in \mathbb{R}^m$ ជាវ៉ិចទ័រលទ្ធផល។

#### ១. ម៉ាទ្រីសច្រាស (Matrix Inverse $\mathbf{A}^{-1}$)
សម្រាប់ម៉ាទ្រីសការ៉េ $\mathbf{A} \in \mathbb{R}^{n \times n}$ ម៉ាទ្រីសច្រាស $\mathbf{A}^{-1}$ គឺជាម៉ាទ្រីសតែមួយគត់ដែលផ្ទៀងផ្ទាត់៖

$$\mathbf{A}\mathbf{A}^{-1} = \mathbf{A}^{-1}\mathbf{A} = \mathbf{I}_n$$

ប្រសិនបើ $\mathbf{A}^{-1}$ មាន នោះប្រព័ន្ធ $\mathbf{A}\mathbf{x} = \mathbf{b}$ មានឫសតែមួយគត់គឺ៖

$$\mathbf{x} = \mathbf{A}^{-1}\mathbf{b}$$

#### ២. ដេទែមីណង់ ($\det(\mathbf{A})$) និងភាពសាំងហ្គុយលែ (Singularity)
ដេទែមីណង់គឺជាចំនួនស្កាលែដែលវាស់វែងកត្តាពង្រីកមាឌ (Volume Scaling Factor) នៃបម្លែងលីនែអ៊ែរ $\mathbf{A}$។ សម្រាប់ម៉ាទ្រីសទំហំ $2 \times 2$៖

$$\det\begin{bmatrix} a & b \\ c & d \end{bmatrix} = ad - bc$$

* បើ $\det(\mathbf{A}) \neq 0$៖ ម៉ាទ្រីស $\mathbf{A}$ ហៅថា **Non-singular (Invertible)** ហើយប្រព័ន្ធមាន **ឫសតែមួយគត់**។
* បើ $\det(\mathbf{A}) = 0$៖ ម៉ាទ្រីស $\mathbf{A}$ ហៅថា **Singular (Non-invertible)** ពោលគឺគ្មានម៉ាទ្រីសច្រាសទេ ដែលមានន័យថាប្រព័ន្ធនោះ **គ្មានឫស** ឬ **មានឫសច្រើនរាប់មិនអស់**។

#### ៣. ប្រភេទប្រព័ន្ធសមីការតាមទំហំម៉ាទ្រីសក្នុងវិទ្យាសាស្ត្រទិន្នន័យ

| ប្រភេទប្រព័ន្ធ | ទំនាក់ទំនង $m$ និង $n$ | លក្ខណៈនៃឫស | ឧទាហរណ៍ក្នុង ML / AI |
| :--- | :---: | :--- | :--- |
| **Square System** | $m = n$ | មានឫសតែមួយគត់ បើ $\det(\mathbf{A}) \neq 0$ | បម្លែងកូអរដោនេ, ប្រព័ន្ធសមីការស្តង់ដារ |
| **Overdetermined System** | $m > n$ | ជាទូទៅ **គ្មានឫសពិតប្រាកដ** (ដោះស្រាយតាម Least Squares) | Linear Regression (គំរូទិន្នន័យច្រើនជាង Features) |
| **Underdetermined System** | $m < n$ | មាន **ឫសច្រើនរាប់មិនអស់** (ត្រូវការ Regularization) | ទិន្នន័យហ្សែន, Deep Learning (ប៉ារ៉ាម៉ែត្រច្រើនជាងទិន្នន័យ) |

---

### ២.២ ចន្លោះវ៉ិចទ័រ ភាពឯករាជ្យលីនែអ៊ែរ មូលដ្ឋាន និងរ៉ង់ (Vector Spaces, Independence, Basis & Rank)

1. **បន្សំលីនែអ៊ែរ និង Span (Linear Combination & Span)៖**
   * បន្សំលីនែអ៊ែរនៃវ៉ិចទ័រ $\mathbf{v}_1, \mathbf{v}_2, \dots, \mathbf{v}_k \in \mathbb{R}^m$ គឺជាវ៉ិចទ័រ $\mathbf{y} = c_1\mathbf{v}_1 + c_2\mathbf{v}_2 + \dots + c_k\mathbf{v}_k$ ដែល $c_i \in \mathbb{R}$។
   * **$\text{Span}(\mathbf{v}_1, \dots, \mathbf{v}_k)$** គឺជាសំណុំនៃគ្រប់វ៉ិចទ័រទាំងអស់ដែលអាចបង្កើតបានពីបន្សំលីនែអ៊ែរនៃវ៉ិចទ័រទាំងនោះ។
   * **ចន្លោះជួរឈរ (Column Space $\mathcal{C}(\mathbf{A})$)៖** គឺជា Span នៃគ្រប់ជួរឈររបស់ $\mathbf{A}$។ ប្រព័ន្ធ $\mathbf{A}\mathbf{x} = \mathbf{b}$ មានឫសពិតប្រាកដលុះត្រាតែ $\mathbf{b} \in \mathcal{C}(\mathbf{A})$។
   * **ចន្លោះសូន្យ (Null Space / Kernel $\mathcal{N}(\mathbf{A})$)៖** គឺជាសំណុំនៃគ្រប់វ៉ិចទ័រ $\mathbf{x}$ ដែលផ្ទៀងផ្ទាត់ $\mathbf{A}\mathbf{x} = \mathbf{0}$។

2. **ភាពឯករាជ្យលីនែអ៊ែរ (Linear Independence)៖**
   * សំណុំវ៉ិចទ័រ $\{\mathbf{v}_1, \dots, \mathbf{v}_k\}$ ហៅថា **ឯករាជ្យលីនែអ៊ែរ (Linearly Independent)** លុះត្រាតែសមីការ៖
     $$c_1\mathbf{v}_1 + c_2\mathbf{v}_2 + \dots + c_k\mathbf{v}_k = \mathbf{0}$$
     មានឫសតែមួយគត់គឺ $c_1 = c_2 = \dots = c_k = 0$។
   * និយាយឱ្យងាយយល់ គ្មានវ៉ិចទ័រណាមួយអាចបង្កើតចេញពីបន្សំលីនែអ៊ែរនៃវ៉ិចទ័រផ្សេងទៀតបានទេ (គ្មានព័ត៌មានស្ទួនគ្នា)។ ផ្ទុយទៅវិញ បើមានយ៉ាងហោចណាស់មួយ $c_i \neq 0$ នោះវាហៅថា **អាស្រ័យលីនែអ៊ែរ (Linearly Dependent)**។

3. **មូលដ្ឋាន (Basis), វិមាត្រ (Dimension) និងរ៉ង់នៃម៉ាទ្រីស (Matrix Rank)៖**
   * **Basis** នៃចន្លោះវ៉ិចទ័រ $V$ គឺជាសំណុំវ៉ិចទ័រដែលផ្ទៀងផ្ទាត់លក្ខខណ្ឌ ២ ព្រមគ្នា៖ **(១) ឯករាជ្យលីនែអ៊ែរ** និង **(២) បង្កើត (Span) ចន្លោះ $V$ ទាំងមូល**។ ចំនួនវ៉ិចទ័រក្នុង Basis ហៅថា **វិមាត្រ ($\dim(V)$)**។
   * **$\text{Rank}(\mathbf{A})$** គឺជាចំនួនជួរឈរ (ឬជួរដេក) ដែលឯករាជ្យលីនែអ៊ែរអតិបរមារបស់ម៉ាទ្រីស $\mathbf{A}$។ ជានិច្ចកាល $\text{Rank}(\mathbf{A}) \le \min(m, n)$។
   * ប្រសិនបើ $\text{Rank}(\mathbf{A}) = \min(m, n)$ ម៉ាទ្រីសនោះហៅថា **Full Rank**។ បើ $\text{Rank}(\mathbf{A}) < \min(m, n)$ ហៅថា **Rank-Deficient**។

> **ផលប៉ះពាល់ផ្ទាល់ក្នុង Machine Learning (បញ្ហា Multicollinearity)៖**
> ប្រសិនបើតារាងទិន្នន័យ $\mathbf{X} \in \mathbb{R}^{m \times n}$ មានលក្ខណៈពិសេស (Features) ដែលទាក់ទងលីនែអ៊ែរនឹងគ្នា (ឧទាហរណ៍៖ សីតុណ្ហភាពគិតជាអង្សាសេ និងអង្សាហ្វារិនហៃ ឬអាយុ និងឆ្នាំកំណើត) នោះ $\mathbf{X}$ នឹងក្លាយជា **Rank-Deficient** ($\text{Rank}(\mathbf{X}) < n$)។ ស្ថានភាពនេះហៅថា **Multicollinearity** ដែលធ្វើឱ្យម៉ាទ្រីស $\mathbf{X}^T\mathbf{X}$ ក្លាយជា Singular មិនអាចរកម៉ាទ្រីសច្រាសបាន និងធ្វើឱ្យទម្ងន់ម៉ូដែលប្រែប្រួលគ្មានស្ថិរភាព។

---

### ២.៣ ភាពកែង ម៉ាទ្រីសអ័រតូកូណាល់ និងចំណោលកែង (Orthogonality, Orthogonal Matrices & Projections)

1. **វ៉ិចទ័រកែង និងសំណុំអ័រតូណម៉ាល់ (Orthogonal & Orthonormal Sets)៖**
   * វ៉ិចទ័រពីរ $\mathbf{u}, \mathbf{v}$ កែងគ្នា ($\mathbf{u} \perp \mathbf{v}$) លុះត្រាតែ $\mathbf{u}^T\mathbf{v} = 0$។
   * សំណុំវ៉ិចទ័រ $\{\mathbf{q}_1, \dots, \mathbf{q}_k\}$ ហៅថា **អ័រតូណម៉ាល់ (Orthonormal)** បើវាកែងគ្នាទៅវិញទៅមក ($\mathbf{q}_i^T \mathbf{q}_j = 0$ ចំពោះ $i \neq j$) និងវ៉ិចទ័រនីមួយៗមានប្រវែងស្មើ $1$ ($\|\mathbf{q}_i\|_2 = 1$)។

2. **ម៉ាទ្រីសអ័រតូកូណាល់ (Orthogonal Matrix $\mathbf{Q}$)៖**
   គឺជាម៉ាទ្រីសការ៉េ $\mathbf{Q} \in \mathbb{R}^{n \times n}$ ដែលគ្រប់ជួរឈររបស់វាជាវ៉ិចទ័រអ័រតូណម៉ាល់។ វាមានលក្ខណៈសម្បត្តិគណិតវិទ្យាដ៏ពិសេសពីរ៖
   * **ម៉ាទ្រីសច្រាសស្មើនឹងម៉ាទ្រីសប្តូរជួរ៖**
     $$\mathbf{Q}^T \mathbf{Q} = \mathbf{Q} \mathbf{Q}^T = \mathbf{I} \implies \mathbf{Q}^{-1} = \mathbf{Q}^T$$
     *(ការរក $\mathbf{Q}^{-1}$ មិនបាច់គណនាស្មុគស្មាញទេ គឺគ្រាន់តែធ្វើ Transpose ដែលលឿន និងគ្មានកំហុសតួលេខ)*។
   * **រក្សាប្រវែង និងមុំវ៉ិចទ័រ (Isometry)៖** ការគុណជាមួយ $\mathbf{Q}$ គ្រាន់តែជាការបង្វិល (Rotation) ឬឆ្លុះ (Reflection) ប៉ុណ្ណោះ មិនធ្វើឱ្យប្រវែងវ៉ិចទ័រផ្លាស់ប្តូរឡើយ៖
     $$\|\mathbf{Q}\mathbf{x}\|_2 = \|\mathbf{x}\|_2 \quad \text{និង} \quad (\mathbf{Q}\mathbf{u})^T(\mathbf{Q}\mathbf{v}) = \mathbf{u}^T\mathbf{v}$$
   * **ការប្រើប្រាស់ក្នុង Deep Learning៖** ប្រើក្នុង **Orthogonal Weight Initialization** ដើម្បីទប់ស្កាត់បញ្ហា Vanishing/Exploding Gradients ក្នុងបណ្តាញសរសៃប្រសាទជ្រៅៗ (RNNs/Deep MLPs)។

3. **ចំណោលកែង (Orthogonal Projection) និងការបំបែក QR (QR Decomposition)៖**
   * ការទម្លាក់ចំណោលកែងនៃវ៉ិចទ័រ $\mathbf{b}$ ទៅលើទិសដៅនៃវ៉ិចទ័រ $\mathbf{a} \neq \mathbf{0}$ កំណត់ដោយ៖
     $$\text{proj}_{\mathbf{a}}(\mathbf{b}) = \frac{\mathbf{a}^T \mathbf{b}}{\mathbf{a}^T \mathbf{a}} \mathbf{a}$$
     ដោយវ៉ិចទ័រកំហុស (Residual) $\mathbf{e} = \mathbf{b} - \text{proj}_{\mathbf{a}}(\mathbf{b})$ តែងតែកែងនឹង $\mathbf{a}$ ($\mathbf{e}^T\mathbf{a} = 0$)។
   * **ការបំបែកម៉ាទ្រីស QR ($\mathbf{A} = \mathbf{Q}\mathbf{R}$)៖** តាមរយៈដំណើរការ Gram-Schmidt (ឬ Householder Reflections) ម៉ាទ្រីស $\mathbf{A} \in \mathbb{R}^{m \times n}$ ដែលមានជួរឈរឯករាជ្យលីនែអ៊ែរ អាចបំបែកជាផលគុណនៃម៉ាទ្រីសអ័រតូណម៉ាល់ $\mathbf{Q} \in \mathbb{R}^{m \times n}$ ($\mathbf{Q}^T\mathbf{Q} = \mathbf{I}_n$) និងម៉ាទ្រីសត្រីកោណលើ $\mathbf{R} \in \mathbb{R}^{n \times n}$ (Upper Triangular Matrix)។

---

### ២.៤ ការអនុវត្តក្នុង Machine Learning៖ វិធី Least Squares និង Pseudoinverse

ក្នុងការហ្វឹកហាត់ម៉ូដែល Linear Regression យើងមានទិន្នន័យ $m$ គំរូ និង $n$ លក្ខណៈពិសេស ($m \gg n$)។ ដោយសារមានសំឡេងរំខាន (Noise) វ៉ិចទ័រគោលដៅ $\mathbf{y}$ មិនស្ថិតនៅក្នុង Column Space $\mathcal{C}(\mathbf{X})$ ទេ ដូច្នេះ $\mathbf{X}\mathbf{w} = \mathbf{y}$ គ្មានឫសពិតប្រាកដឡើយ។

គោលដៅរបស់យើងគឺរកវ៉ិចទ័រទម្ងន់ $\hat{\mathbf{w}}$ ដែលធ្វើឱ្យប្រវែងវ៉ិចទ័រកំហុសតូចបំផុត ($\min_{\mathbf{w}} \|\mathbf{y} - \mathbf{X}\mathbf{w}\|_2^2$)។ តាមធរណីមាត្រ ចំណុចជិតបំផុតលើ $\mathcal{C}(\mathbf{X})$ គឺជា **ចំណោលកែង** នៃ $\mathbf{y}$ លើ $\mathcal{C}(\mathbf{X})$ ដែលតម្រូវឱ្យវ៉ិចទ័រកំហុស $(\mathbf{y} - \mathbf{X}\hat{\mathbf{w}})$ កែងនឹងគ្រប់ជួរឈរនៃ $\mathbf{X}$៖

$$\mathbf{X}^T (\mathbf{y} - \mathbf{X}\hat{\mathbf{w}}) = \mathbf{0} \implies \mathbf{X}^T \mathbf{X} \hat{\mathbf{w}} = \mathbf{X}^T \mathbf{y}$$

សមីការនេះហៅថា **សមីការណម៉ាល់ (Normal Equation)**៖
* ប្រសិនបើ $\mathbf{X}$ មាន Full Column Rank ($\text{Rank}(\mathbf{X}) = n$) នោះ $\mathbf{X}^T\mathbf{X}$ អាចរកម៉ាទ្រីសច្រាសបាន៖
  $$\hat{\mathbf{w}} = (\mathbf{X}^T \mathbf{X})^{-1} \mathbf{X}^T \mathbf{y}$$
* ប្រសិនបើ $\mathbf{X}$ ជា **Rank-Deficient** (មាន Multicollinearity) គេប្រើ **Moore-Penrose Pseudoinverse ($\mathbf{X}^+$)** ដើម្បីរកដំណោះស្រាយ Least Squares ដែលមានប្រវែង $\|\hat{\mathbf{w}}\|_2$ តូចបំផុត៖
  $$\hat{\mathbf{w}} = \mathbf{X}^+ \mathbf{y}$$

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការដោះស្រាយប្រព័ន្ធសមីការ ការពិនិត្យ Determinant, Rank និង Condition Number

*ស្តង់ដារវិស្វកម្មកុំព្យូទ័រ៖* ដើម្បីដោះស្រាយ $\mathbf{A}\mathbf{x} = \mathbf{b}$ ត្រូវប្រើ `np.linalg.solve(A, b)` ជំនួសឱ្យ `np.linalg.inv(A) @ b` ព្រោះវាលឿនជាង និងមានភាពសុក្រឹតផ្នែកតួលេខ (Numerical Stability) ខ្ពស់ជាង។ ទន្ទឹមនឹងនេះ `np.linalg.cond(A)` (Condition Number) ប្រាប់ថាតើម៉ាទ្រីសជិតក្លាយជា Singular ឬអត់ (តម្លៃធំខ្លាំង $> 10^{10}$ បង្ហាញថា Ill-conditioned)។

```python
import numpy as np

# ប្រព័ន្ធសមីការលីនែអ៊ែរ 3 អញ្ញាត:
# 2x + 3y -  z = 5
# 4x + 4y - 3z = 3
# -2x + 3y - z = 1
A = np.array([
    [ 2.0, 3.0, -1.0],
    [ 4.0, 4.0, -3.0],
    [-2.0, 3.0, -1.0]
])
b = np.array([5.0, 3.0, 1.0])

# 1. ពិនិត្យលក្ខណៈសម្បត្តិម៉ាទ្រីស A
det_A = np.linalg.det(A)
rank_A = np.linalg.matrix_rank(A)
cond_A = np.linalg.cond(A)
print(f"Determinant: {det_A:.2f} | Rank: {rank_A} | Condition Number: {cond_A:.2f}")

# 2. ដោះស្រាយរកវ៉ិចទ័រអញ្ញាត x
if rank_A == A.shape[1] and not np.isclose(det_A, 0.0):
    x = np.linalg.solve(A, b)
    print(f"Solution x [x, y, z]  : {x}")
    print(f"Verify (A @ x == b)   : {np.allclose(A @ x, b)}")
```

### ៣.២ ការអនុវត្ត Least Squares និងការដោះស្រាយបញ្ហា Multicollinearity

```python
import numpy as np

# បង្កើតទិន្នន័យសប្បនិម្មិត 100 គំរូ: y = 2.0 + 3.5*x1 - 1.2*x2 + noise
rng = np.random.default_rng(42)
N = 100
x1 = rng.uniform(0, 10, size=(N, 1))
x2 = rng.uniform(0, 5, size=(N, 1))
y = 2.0 + 3.5 * x1[:, 0] - 1.2 * x2[:, 0] + rng.normal(0, 0.5, size=N)

# ម៉ាទ្រីសទិន្នន័យ Full Rank: [1, x1, x2]
X_full = np.hstack([np.ones((N, 1)), x1, x2])
print(f"X_full Shape: {X_full.shape} | Rank: {np.linalg.matrix_rank(X_full)}")

# វិធីទី ១៖ Normal Equation ដោយផ្ទាល់ (ប្រើបានតែពេល Full Rank)
w_normal = np.linalg.inv(X_full.T @ X_full) @ X_full.T @ y

# វិធីទី ២៖ np.linalg.lstsq (ស្តង់ដារឧស្សាហកម្ម — ប្រើ SVD ផ្ទៃក្នុង)
w_lstsq, _, _, _ = np.linalg.lstsq(X_full, y, rcond=None)

# វិធីទី ៣៖ Moore-Penrose Pseudoinverse (np.linalg.pinv)
w_pinv = np.linalg.pinv(X_full) @ y

print(f"Normal Eq Weights : {np.round(w_normal, 4)}")
print(f"lstsq Weights     : {np.round(w_lstsq, 4)}")
print(f"Pseudoinv Weights : {np.round(w_pinv, 4)}\n")

# --- ពិសោធន៍បញ្ហា Multicollinearity (បន្ថែមជួរឈរ x3 = 2*x1 ជាព័ត៌មានស្ទួន) ---
x3_redundant = 2.0 * x1
X_collinear = np.hstack([X_full, x3_redundant])
print(f"X_collinear Shape: {X_collinear.shape} | Rank: {np.linalg.matrix_rank(X_collinear)} (Rank-Deficient!)")
print(f"det(X^T X)       : {np.linalg.det(X_collinear.T @ X_collinear):.2e}")

# lstsq និង pinv នៅតែអាចដោះស្រាយបានដោយគ្មាន Error ទោះមាន Multicollinearity
w_collinear, _, _, _ = np.linalg.lstsq(X_collinear, y, rcond=None)
mse_full = np.mean((X_full @ w_lstsq - y) ** 2)
mse_collinear = np.mean((X_collinear @ w_collinear - y) ** 2)
print(f"Collinear lstsq Weights: {np.round(w_collinear, 4)}")
print(f"MSE (Full vs Collinear): {mse_full:.4f} vs {mse_collinear:.4f}")
```

### ៣.៣ ការបំបែកម៉ាទ្រីស QR និង Orthogonal Weight Initialization ក្នុង PyTorch

```python
import numpy as np
import torch

# 1. ការបំបែកម៉ាទ្រីស QR ក្នុង NumPy និងផ្ទៀងផ្ទាត់ភាពកែង (Q^T @ Q == I)
A = np.array([
    [1.0, 2.0],
    [3.0, 4.0],
    [5.0, 6.0]
])
Q, R = np.linalg.qr(A)

print(f"Shapes -> A: {A.shape}, Q: {Q.shape}, R: {R.shape}")
print("Check Q^T @ Q == I:\n", np.round(Q.T @ Q, decimals=6))
print("Check Q @ R == A  :", np.allclose(Q @ R, A))

# 2. ការដោះស្រាយ Least Squares តាម QR: A x = b => R x = Q^T b
b = np.array([1.0, 2.0, 2.5])
x_qr = np.linalg.solve(R, Q.T @ b)
x_lstsq, _, _, _ = np.linalg.lstsq(A, b, rcond=None)
print("QR Solution matches lstsq:", np.allclose(x_qr, x_lstsq))

# 3. ការបង្កើតម៉ាទ្រីសទម្ងន់អ័រតូកូណាល់ក្នុង PyTorch និងផ្ទៀងផ្ទាត់ការរក្សាប្រវែងវ៉ិចទ័រ
torch.manual_seed(42)
W_orth = torch.empty(64, 64)
torch.nn.init.orthogonal_(W_orth)

v = torch.randn(64)
v_transformed = W_orth @ v
print(f"\nPyTorch Orthogonal Init -> ||v||_2 = {torch.norm(v):.4f}, ||W_orth @ v||_2 = {torch.norm(v_transformed):.4f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* ប្រព័ន្ធសមីការ $\mathbf{A}\mathbf{x} = \mathbf{b}$ មានឫសតែមួយគត់លុះត្រាតែ $\mathbf{A}$ ជាម៉ាទ្រីសការ៉េ **Non-singular** ($\det(\mathbf{A}) \neq 0$ និង Full Rank)។ ក្នុងការសរសេរកូដ ត្រូវប្រើ `np.linalg.solve` ជំនួសឱ្យការគណនាម៉ាទ្រីសច្រាស `np.linalg.inv` ដោយផ្ទាល់។
* **Linear Independence**, **Basis** និង **Rank** កំណត់ចំនួនព័ត៌មានពិតប្រាកដក្នុងម៉ាទ្រីស។ ម៉ាទ្រីសទិន្នន័យដែលជា **Rank-Deficient** បង្កជាបញ្ហា **Multicollinearity** ក្នុងម៉ូដែលលីនែអ៊ែរ។
* **ម៉ាទ្រីសអ័រតូកូណាល់ ($\mathbf{Q}^T\mathbf{Q} = \mathbf{I}$)** រក្សាប្រវែងនិងមុំវ៉ិចទ័រឱ្យនៅដដែល ហើយងាយស្រួលរកម៉ាទ្រីសច្រាស ($\mathbf{Q}^{-1} = \mathbf{Q}^T$)។
* **Orthogonal Projection** គឺជាមូលដ្ឋានធរណីមាត្រនៃ **សមីការណម៉ាល់ (Normal Equation)**, **QR Decomposition** និង **Moore-Penrose Pseudoinverse** សម្រាប់ដោះស្រាយបញ្ហា Least Squares ក្នុង Machine Learning។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. កំណត់ថាតើសំណុំវ៉ិចទ័រទាំង $3$ ខាងក្រោមឯករាជ្យលីនែអ៊ែរ (Linearly Independent) ឬអាស្រ័យលីនែអ៊ែរ (Linearly Dependent)? ពន្យល់មូលហេតុ៖
   $$\mathbf{v}_1 = \begin{bmatrix} 1 \\ 2 \\ 3 \end{bmatrix}, \quad \mathbf{v}_2 = \begin{bmatrix} 2 \\ 4 \\ 6 \end{bmatrix}, \quad \mathbf{v}_3 = \begin{bmatrix} 0 \\ 1 \\ 0 \end{bmatrix}$$
2. ប្រសិនបើ $\mathbf{Q} \in \mathbb{R}^{n \times n}$ ជាម៉ាទ្រីសអ័រតូកូណាល់ ($\mathbf{Q}^T\mathbf{Q} = \mathbf{I}$) ចូរស្រាយបញ្ជាក់តាមពិជគណិតថា ការគុណវ៉ិចទ័រ $\mathbf{x}$ ជាមួយ $\mathbf{Q}$ មិនធ្វើឱ្យប្រវែង $L_2$ Norm របស់វ៉ិចទ័រប្រែប្រួលទេ (ពោលគឺ $\|\mathbf{Q}\mathbf{x}\|_2 = \|\mathbf{x}\|_2$)។
3. គណនាដោយដៃនូវចំណោលកែង $\text{proj}_{\mathbf{a}}(\mathbf{b})$ និងវ៉ិចទ័រកំហុស $\mathbf{e} = \mathbf{b} - \text{proj}_{\mathbf{a}}(\mathbf{b})$ សម្រាប់ $\mathbf{b} = [4, 2]^T$ និង $\mathbf{a} = [3, 0]^T$ រួចផ្ទៀងផ្ទាត់ថា $\mathbf{e} \perp \mathbf{a}$។
4. ហេតុអ្វីបានជានៅក្នុង Machine Learning ពេលតារាងទិន្នន័យ $\mathbf{X}$ មានជួរឈរពីរដែលទាក់ទងលីនែអ៊ែរទាំងស្រុងនឹងគ្នា (ឧ. តម្លៃជាដុល្លារ និងតម្លៃជារៀល) ម៉ាទ្រីស $\mathbf{X}^T\mathbf{X}$ ក្នុងសមីការ Normal Equation មិនអាចរកម៉ាទ្រីសច្រាសបាន?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១៖** និស្សិតម្នាក់ព្យាយាមដោះស្រាយប្រព័ន្ធសមីការលីនែអ៊ែរខាងក្រោម ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import numpy as np

A = np.array([
    [1.0, 2.0, 3.0],
    [2.0, 4.0, 6.0],
    [1.0, 0.0, 1.0]
])
b = np.array([6.0, 12.0, 2.0])

x = np.linalg.solve(A, b)
# LinAlgError: Singular matrix
```

* **សំណួរ៖**
  1. ហេតុអ្វីបានជា `np.linalg.solve` លោត `LinAlgError: Singular matrix`?
  2. តើម៉ាទ្រីស `A` មាន Rank ប៉ុន្មាន?
  3. តើគួរប្រើអនុគមន៍ណាមួយរបស់ NumPy ជំនួស `np.linalg.solve` ដើម្បីរកដំណោះស្រាយ Minimum-Norm Least-Squares?

**ករណីទី ២៖** និស្សិតម្នាក់ប្រើម៉ាទ្រីសទិន្នន័យ $\mathbf{X}$ ដែលមានលក្ខណៈពិសេសជិតស្របគ្នា (Near-Multicollinearity) ហើយសង្កេតឃើញថា `np.linalg.cond(X.T @ X)` មានតម្លៃធំដល់ $10^{14}$ ធ្វើឱ្យទម្ងន់ $\hat{\mathbf{w}}$ ពី `np.linalg.inv(X.T @ X)` ប្រែប្រួលខ្លាំងខុសប្រក្រតីនៅពេលទិន្នន័យ `y` ផ្លាស់ប្តូរត្រឹម $0.001$។
* **សំណួរ៖** តើបញ្ហានេះមានឈ្មោះបច្ចេកទេសថាអ្វី? តើការបន្ថែមតួតូចមួយលើអង្កត់ទ្រូងមេ $(\mathbf{X}^T\mathbf{X} + \lambda \mathbf{I})^{-1} \mathbf{X}^T \mathbf{y}$ (Ridge Regression) ជួយដោះស្រាយបញ្ហានេះយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនាចំណោលកែង និងដំណើរការ Gram-Schmidt ២ វ៉ិចទ័រ)៖**
   * សរសេរអនុគមន៍ Python `project_vector(b: np.ndarray, a: np.ndarray) -> np.ndarray` ដែលគណនាចំណោលកែងនៃ $\mathbf{b}$ លើ $\mathbf{a}$។
   * ឱ្យវ៉ិចទ័រ $\mathbf{u}_1 = [1.0, 1.0, 0.0]^T$ និង $\mathbf{u}_2 = [2.0, 0.0, 1.0]^T$។ ប្រើអនុគមន៍ខាងលើដើម្បីបង្កើតសំណុំវ៉ិចទ័រអ័រតូណម៉ាល់ $\{\mathbf{q}_1, \mathbf{q}_2\}$ តាមក្បួន Gram-Schmidt៖
     $$\mathbf{q}_1 = \frac{\mathbf{u}_1}{\|\mathbf{u}_1\|_2}, \qquad \mathbf{w}_2 = \mathbf{u}_2 - \text{proj}_{\mathbf{q}_1}(\mathbf{u}_2), \qquad \mathbf{q}_2 = \frac{\mathbf{w}_2}{\|\mathbf{w}_2\|_2}$$
   * ផ្ទៀងផ្ទាត់ដោយកូដថា $\|\mathbf{q}_1\|_2 = 1$, $\|\mathbf{q}_2\|_2 = 1$ និង $\mathbf{q}_1 \cdot \mathbf{q}_2 \approx 0$។
2. **លំហាត់ទី ២ (ការស្វែងរក Multicollinearity និងប្រៀបធៀបវិធីដោះស្រាយ Least Squares)៖**
   * បង្កើតម៉ាទ្រីសទិន្នន័យ `X` ទំហំ `(50, 4)` ដែលជួរឈរទី $1, 2, 3$ ជាតម្លៃចៃដន្យ Gaussian ហើយជួរឈរទី $4$ ស្មើនឹង `2 * col_0 - 3 * col_1`។
   * ប្រើ `np.linalg.matrix_rank(X)` ដើម្បីបង្ហាញថា `X` មិនមាន Full Rank។
   * បង្កើតវ៉ិចទ័រគោលដៅ `y` រួចប្រៀបធៀបលទ្ធផលនៃការរកទម្ងន់ $\hat{\mathbf{w}}$ រវាង `np.linalg.lstsq(X, y, rcond=None)` និង `Ridge Normal Equation` ($\lambda = 10^{-3}$)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **អាស្រ័យលីនែអ៊ែរ (Linearly Dependent)** ព្រោះ $\mathbf{v}_2 = 2\mathbf{v}_1$ (ពោលគឺ $2\mathbf{v}_1 - 1\mathbf{v}_2 + 0\mathbf{v}_3 = \mathbf{0}$ ដែលមានមេគុណមិនសូន្យ)។
2. ការស្រាយបញ្ជាក់៖
   $$\|\mathbf{Q}\mathbf{x}\|_2^2 = (\mathbf{Q}\mathbf{x})^T (\mathbf{Q}\mathbf{x}) = \mathbf{x}^T (\mathbf{Q}^T \mathbf{Q}) \mathbf{x} = \mathbf{x}^T \mathbf{I} \mathbf{x} = \mathbf{x}^T \mathbf{x} = \|\mathbf{x}\|_2^2$$
   ដោយសារណមមានតម្លៃមិនអវិជ្ជមាន យើងទាញបាន $\|\mathbf{Q}\mathbf{x}\|_2 = \|\mathbf{x}\|_2$។
3. ចំណោលកែង៖
   $$\text{proj}_{\mathbf{a}}(\mathbf{b}) = \frac{3(4) + 0(2)}{3^2 + 0^2} \begin{bmatrix} 3 \\ 0 \end{bmatrix} = \frac{12}{9} \begin{bmatrix} 3 \\ 0 \end{bmatrix} = \begin{bmatrix} 4 \\ 0 \end{bmatrix}$$
   វ៉ិចទ័រកំហុស $\mathbf{e} = \begin{bmatrix} 4 \\ 2 \end{bmatrix} - \begin{bmatrix} 4 \\ 0 \end{bmatrix} = \begin{bmatrix} 0 \\ 2 \end{bmatrix}$។ ផ្ទៀងផ្ទាត់៖ $\mathbf{e}^T \mathbf{a} = 0(3) + 2(0) = 0 \implies \mathbf{e} \perp \mathbf{a}$។
4. ដោយសារជួរឈរទាំងពីរទាក់ទងលីនែអ៊ែរនឹងគ្នា $\text{Rank}(\mathbf{X}) < n$។ តាមលក្ខណៈពិជគណិតលីនែអ៊ែរ $\text{Rank}(\mathbf{X}^T\mathbf{X}) = \text{Rank}(\mathbf{X}) < n$ ដូច្នេះម៉ាទ្រីសការ៉េ $\mathbf{X}^T\mathbf{X}$ ទំហំ $n \times n$ មិនមាន Full Rank ទេ ពោលគឺ $\det(\mathbf{X}^T\mathbf{X}) = 0$ (Singular) និងគ្មានម៉ាទ្រីសច្រាសឡើយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖**
   * ជួរដេកទី $2$ ស្មើនឹង $2$ ដងនៃជួរដេកទី $1$ ($[2, 4, 6] = 2 \times [1, 2, 3]$) ធ្វើឱ្យ $\det(\mathbf{A}) = 0$ (Singular Matrix)។
   * ម៉ាទ្រីស `A` មាន $\text{Rank} = 2$ (ជួរដេកទី $1$ និងទី $3$ ឯករាជ្យលីនែអ៊ែរនឹងគ្នា)។
   * គួរប្រើ `x, _, _, _ = np.linalg.lstsq(A, b, rcond=None)` ឬ `x = np.linalg.pinv(A) @ b`។
2. **ករណីទី ២៖** បញ្ហានេះហៅថា **Ill-Conditioned Matrix**។ ការបូក $\lambda \mathbf{I}$ ($\lambda > 0$) បង្កើនគ្រប់ Eigenvalues នៃ $\mathbf{X}^T\mathbf{X}$ ឡើងចំនួន $\lambda$ ដែលធានាថាម៉ាទ្រីសក្លាយជា Positive Definite (Invertible) និងកាត់បន្ថយ Condition Number ឱ្យមានស្ថិរភាពតួលេខខ្ពស់។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np

# ដំណោះស្រាយលំហាត់ទី ១៖ Orthogonal Projection & Gram-Schmidt
def project_vector(b: np.ndarray, a: np.ndarray) -> np.ndarray:
    return (np.dot(a, b) / np.dot(a, a)) * a

u1 = np.array([1.0, 1.0, 0.0])
u2 = np.array([2.0, 0.0, 1.0])

q1 = u1 / np.linalg.norm(u1)
w2 = u2 - project_vector(u2, q1)
q2 = w2 / np.linalg.norm(w2)

print("--- Lab 1: Gram-Schmidt Orthonormalization ---")
print(f"q1 = {np.round(q1, 4)} | ||q1||_2 = {np.linalg.norm(q1):.4f}")
print(f"q2 = {np.round(q2, 4)} | ||q2||_2 = {np.linalg.norm(q2):.4f}")
print(f"Orthogonal check (q1 . q2 == 0): {np.isclose(np.dot(q1, q2), 0.0)}\n")

# ដំណោះស្រាយលំហាត់ទី ២៖ Multicollinearity & Least Squares vs Ridge
rng = np.random.default_rng(42)
X_base = rng.standard_normal((50, 3))
col_3 = 2.0 * X_base[:, 0:1] - 3.0 * X_base[:, 1:2]
X = np.hstack([X_base, col_3])
y = 3.0 * X[:, 0] - 1.5 * X[:, 1] + 2.0 * X[:, 2] + rng.normal(0, 0.2, size=50)

rank_X = np.linalg.matrix_rank(X)
w_lstsq, _, _, _ = np.linalg.lstsq(X, y, rcond=None)

lam = 1e-3
w_ridge = np.linalg.solve(X.T @ X + lam * np.eye(X.shape[1]), X.T @ y)

print("--- Lab 2: Multicollinearity Handling ---")
print(f"X Shape: {X.shape} | Rank: {rank_X} (Expected: 3 < 4)")
print(f"lstsq Weights: {np.round(w_lstsq, 4)} | MSE: {np.mean((X @ w_lstsq - y)**2):.4f}")
print(f"Ridge Weights: {np.round(w_ridge, 4)} | MSE: {np.mean((X @ w_ridge - y)**2):.4f}")
```