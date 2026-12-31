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

# វិញ្ញាសាប្រឡងបញ្ចប់ផ្នែកទី ១៖ គ្រឹះគណិតវិទ្យា និងស្ថិតិសម្រាប់ AI
*(Part 1 Comprehensive Final Examination: Mathematical and Statistical Foundations for AI)*

* **កម្មវិធីសិក្សា៖** វិស្វកម្ម Machine Learning និងការកសាងប្រព័ន្ធ AI Agent
* **វិសាលភាពប្រឡង៖** ផ្នែកទី ១ (១០០ ម៉ោង) — ជំពូកទី ១ (មេរៀន ១.១–១.៥), ជំពូកទី ២ (មេរៀន ២.១–២.៥) និង ជំពូកទី ៣ (មេរៀន ៣.១–៣.៥)
* **រយៈពេលប្រឡង៖** ៣ ម៉ោង (១៨០ នាទី)
* **ពិន្ទុសរុប៖** **១០០ ពិន្ទុ** (ពិន្ទុជាប់អប្បបរមា៖ ៧០/១០០)
* **បច្ចេកវិទ្យាអនុវត្ត៖** Python 3.10+, NumPy, SciPy, PyTorch

---

## រចនាសម្ព័ន្ធវិញ្ញាសា និងការបែងចែកពិន្ទុ (Exam Blueprint)

| ផ្នែកនៃវិញ្ញាសា | ប្រភេទសំណួរ | ចំនួនសំណួរ | ពិន្ទុ | ពេលវេលាណែនាំ |
| :--- | :--- | :---: | :---: | :---: |
| **ផ្នែកទី ១** | សំណួរពហុជ្រើសរើស (Multiple Choice Questions) | ១៥ សំណួរ | ៣០ ពិន្ទុ | ៣៥ នាទី |
| **ផ្នែកទី ២** | លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា (Analytical Problems) | ៣ លំហាត់ | ៣០ ពិន្ទុ | ៥៥ នាទី |
| **ផ្នែកទី ៣** | ការវិភាគ និងកែកំហុសកូដ AI (Code Debugging & Troubleshooting) | ៤ ករណី | ២០ ពិន្ទុ | ៣៥ នាទី |
| **ផ្នែកទី ៤** | លំហាត់វិស្វកម្មសំយោគ (Applied Coding Capstone) | ១ ប្រធានបទធំ | ២០ ពិន្ទុ | ៥៥ នាទី |
| **សរុប** | | | **១០០ ពិន្ទុ** | **១៨០ នាទី** |

**សេចក្តីណែនាំសម្រាប់បេក្ខជន៖**
1. សម្រាប់ផ្នែកទី ១ និងទី ២ ត្រូវបង្ហាញជំហានគណនាឱ្យបានច្បាស់លាស់។ ហាមប្រើជំនួយ AI ក្នុងពេលប្រឡង។
2. សម្រាប់ផ្នែកទី ៣ និងទី ៤ កូដ Python ត្រូវគោរពតាមស្តង់ដារ Vectorization និងស្ថិរភាពតួលេខ (Numerical Stability)។

---

## ផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស (៣០ ពិន្ទុ — ២ ពិន្ទុក្នុងមួយសំណួរ)

*ជ្រើសរើសចម្លើយដែលត្រឹមត្រូវបំផុតតែមួយគត់ (ក, ខ, គ ឬ ឃ) សម្រាប់សំណួរនីមួយៗ៖*

### ជំពូកទី ១៖ ពិជគណិតលីនែអ៊ែរសម្រាប់វិទ្យាសាស្ត្រទិន្នន័យ (សំណួរ ១–៥)

**១.** តង់ស័រ `batch_video` មួយផ្ទុកវីដេអូចំនួន $16$ ឃ្លីប ដោយឃ្លីបនីមួយៗមាន $30$ ហ្វ្រេម ជារូបភាពពណ៌ RGB ទំហំ $128 \times 128$ ភីកសែល ផ្ទុកជាប្រភេទ `float32` ($4\text{ bytes}$ ក្នុងមួយធាតុ)។ តើតង់ស័រនេះមាន Rank ប៉ុន្មាន និងប្រើអង្គចងចាំប្រហែលប៉ុន្មាន?
* ក) Rank = 4, ប្រហែល $30\text{ MB}$
* ខ) Rank = 5, ប្រហែល $90\text{ MB}$
* គ) Rank = 5, ប្រហែល $360\text{ MB}$
* ឃ) Rank = 4, ប្រហែល $180\text{ MB}$

**២.** ក្នុងប្រព័ន្ធ RAG (Retrieval-Augmented Generation) ប្រសិនបើវ៉ិចទ័រឯកសារទាំងអស់ $\mathbf{d}_i$ និងវ៉ិចទ័រសំណួរ $\mathbf{q}$ ត្រូវបានធ្វើ $L_2$ Normalization ជាមុន ($\|\mathbf{d}_i\|_2 = \|\mathbf{q}\|_2 = 1$) នោះការគណនា **Cosine Similarity** រវាង $\mathbf{q}$ និង $\mathbf{d}_i$ សមមូលនឹងប្រមាណវិធីណា?
* ក) ចម្ងាយ Manhattan $\|\mathbf{q} - \mathbf{d}_i\|_1$
* ខ) ផលគុណតាមធាតុ $\mathbf{q} \odot \mathbf{d}_i$
* គ) ផលគុណស្កាលែ $\mathbf{q}^T \mathbf{d}_i$
* ឃ) ដេទែមីណង់នៃម៉ាទ្រីស $[\mathbf{q}, \mathbf{d}_i]$

**៣.** តារាងទិន្នន័យ $\mathbf{X} \in \mathbb{R}^{200 \times 6}$ មានលក្ខណៈពិសេសទី ៦ ស្មើនឹងបន្សំលីនែអ៊ែរនៃលក្ខណៈពិសេសទី ១ និងទី ២ ($x_6 = 3x_1 - 2x_2$)។ តើសេចក្តីថ្លែងការណ៍ណាមួយ **ត្រឹមត្រូវ**?
* ក) $\text{Rank}(\mathbf{X}) = 6$ ហើយម៉ាទ្រីស $\mathbf{X}^T\mathbf{X}$ មានម៉ាទ្រីសច្រាស
* ខ) $\text{Rank}(\mathbf{X}) \le 5$ ហើយម៉ាទ្រីស $\mathbf{X}^T\mathbf{X}$ ជាម៉ាទ្រីស Singular (Multicollinearity)
* គ) ម៉ាទ្រីស $\mathbf{X}$ ជាម៉ាទ្រីសអ័រតូកូណាល់ ($\mathbf{X}^T\mathbf{X} = \mathbf{I}$)
* ឃ) វិធី Moore-Penrose Pseudoinverse មិនអាចដោះស្រាយបញ្ហា Least Squares លើ $\mathbf{X}$ បានទេ

**៤.** តាមការបំបែកម៉ាទ្រីស Singular Value Decomposition ($\mathbf{A} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$) តើទំនាក់ទំនងរវាង Singular Values ($\sigma_i$) នៃ $\mathbf{A}$ និង Eigenvalues ($\lambda_i$) នៃម៉ាទ្រីសស៊ីមេទ្រី $\mathbf{A}^T\mathbf{A}$ គឺជាអ្វី?
* ក) $\sigma_i = \lambda_i^2$
* ខ) $\sigma_i = \sqrt{\lambda_i}$
* គ) $\sigma_i = \frac{1}{\lambda_i}$
* ឃ) $\sigma_i = 2\lambda_i$

**៥.** ហេតុអ្វីបានជាបច្ចេកទេស **TF-IDF** ប្រសើរជាង **Bag-of-Words (BoW)** ក្នុងការស្វែងរកឯកសារអត្ថបទ?
* ក) TF-IDF បំប្លែងអត្ថបទទៅជា Dense Embeddings វិមាត្រទាបដោយស្វ័យប្រវត្តិ
* ខ) TF-IDF រក្សាលំដាប់វេយ្យាករណ៍នៃពាក្យក្នុងប្រយោគ
* គ) TF-IDF កាត់បន្ថយទម្ងន់នៃពាក្យដែលលេចឡើងញឹកញាប់ពេកគ្រប់ឯកសារទាំងអស់ ហើយផ្តល់ទម្ងន់ខ្ពស់ដល់ពាក្យសំខាន់ៗជាក់លាក់
* ឃ) TF-IDF ធានាថាគ្រប់ពាក្យមានន័យដូចគ្នា (Synonyms) មាន Cosine Similarity ស្មើ $1$

### ជំពូកទី ២៖ កាល់គុលុសពហុអថេរ និងការធ្វើឱ្យប្រសើរឡើង (សំណួរ ៦–១០)

**៦.** តើតម្លៃអតិបរមានៃដេរីវេរបស់អនុគមន៍ Sigmoid $\sigma'(z) = \sigma(z)(1 - \sigma(z))$ ស្មើប៉ុន្មាន ហើយវាទាក់ទងនឹងបញ្ហាអ្វីក្នុង Deep Learning?
* ក) $1.0$ — បញ្ហា Exploding Gradient
* ខ) $0.5$ — បញ្ហា Dying ReLU
* គ) $0.25$ — បញ្ហា Vanishing Gradient
* ឃ) $0.0$ — បញ្ហា Saddle Point

**៧.** ត្រង់ចំណុចស្ថិរ $\mathbf{x}^*$ ដែល $\nabla f(\mathbf{x}^*) = \mathbf{0}$ ប្រសិនបើម៉ាទ្រីស Hessian $\mathbf{H}_f(\mathbf{x}^*)$ មាន Eigenvalues ស្មើ $\{4.2, \; 1.5, \; -0.8\}$ តើចំណុច $\mathbf{x}^*$ ជាចំណុចប្រភេទណា?
* ក) Local Minimum
* ខ) Global Minimum
* គ) Local Maximum
* ឃ) Saddle Point

**៨.** ហេតុអ្វីបានជាបញ្ហាធ្វើឱ្យប្រសើរឡើងនៃ **Ridge Regression** ($L(\mathbf{w}) = \frac{1}{N}\|\mathbf{X}\mathbf{w} - \mathbf{y}\|_2^2 + \lambda\|\mathbf{w}\|_2^2$, ចំពោះ $\lambda > 0$) តែងតែមានចំណុចអប្បបរមាសកលតែមួយគត់?
* ក) ព្រោះម៉ាទ្រីស Hessian $\frac{2}{N}\mathbf{X}^T\mathbf{X} + 2\lambda\mathbf{I}$ ជាម៉ាទ្រីស Positive Definite (Strictly Convex) គ្រប់ទីកន្លែង
* ខ) ព្រោះអនុគមន៍នេះគ្មានដេរីវេលំដាប់ទី ២
* គ) ព្រោះតួ $\lambda\|\mathbf{w}\|_2^2$ ធ្វើឱ្យក្រាដ្យង់ស្មើសូន្យគ្រប់ទីកន្លែង
* ឃ) ព្រោះវាបំប្លែងបញ្ហាទៅជា Non-Convex Optimization

**៩.** សំណុំទិន្នន័យហ្វឹកហាត់មាន $N = 6,400$ គំរូ ប្រើ `batch_size = 128` និងហ្វឹកហាត់ចំនួន `20` Epochs។ តើក្បួនដោះស្រាយ Mini-batch Gradient Descent នឹងធ្វើការកែសម្រួលប៉ារ៉ាម៉ែត្រ (Total Iterations) សរុបប៉ុន្មានដង?
* ក) $50$ ដង
* ខ) $1,000$ ដង
* គ) $2,560$ ដង
* ឃ) $128,000$ ដង

**១០.** ក្នុងពេលធ្វើ **Gradient Checking** ដោយប្រើ Central Difference លើប្រភេទទិន្នន័យ `float64` តើលទ្ធផល `Relative Error` កម្រិតណាដែលបង្ហាញថាកូដគណនា Analytical Gradient មានកំហុស (Bug)?
* ក) $3.2 \times 10^{-10}$
* ខ) $1.5 \times 10^{-8}$
* គ) $4.8 \times 10^{-9}$
* ឃ) $2.5 \times 10^{-2}$

### ជំពូកទី ៣៖ ទ្រឹស្ដីប្រូបាប៊ីលីតេ និងស្ថិតិសន្និដ្ឋាន (សំណួរ ១១–១៥)

**១១.** ព្រឹត្តិការណ៍ពីរ $A$ និង $B$ មាន $P(A) = 0.4$, $P(B) = 0.5$ និងមិនអាចកើតឡើងដំណាលគ្នា (Mutually Exclusive, $A \cap B = \emptyset$)។ តើសេចក្តីថ្លែងការណ៍ណាមួយ **ត្រឹមត្រូវ**?
* ក) $A$ និង $B$ ឯករាជ្យពីគ្នា ព្រោះ $P(A \cap B) = 0$
* ខ) $P(A \mid B) = 0.4$
* គ) $P(A \cup B) = 0.9$ ហើយ $A$ និង $B$ **មិនឯករាជ្យពីគ្នាទេ**
* ឃ) $P(A \cup B) = 0.7$

**១២.** តាម **ទ្រឹស្ដីបទលីមីតកណ្តាល (CLT)** ប្រសិនបើយើងទាញសំណាកឯករាជ្យទំហំ $n = 100$ ពីរបាយមួយដែលមានមធ្យម $\mu = 20$ និងគម្លាតស្តង់ដារ $\sigma = 5$ តើមធ្យមភាគសំណាក $\bar{X}_{100}$ មានរបាយប្រហាក់ប្រហែលយ៉ាងដូចម្តេច?
* ក) $\mathcal{N}(20, \; 5^2)$
* ខ) $\mathcal{N}(20, \; 0.5^2)$
* គ) $\mathcal{N}(2, \; 0.5^2)$
* ឃ) $\mathcal{N}(20, \; 0.05^2)$

**១៣.** តើរង្វាស់ណាមួយដែល **ធន់នឹង Outliers** និងអាចចាប់យកទំនាក់ទំនងកើនជាលំដាប់តែមិនមែនជាបន្ទាត់ត្រង់ (Non-Linear Monotonic ដូចជា $Y = e^X$) បានល្អបំផុត?
* ក) Covariance
* ខ) Pearson Correlation ($r$)
* គ) Spearman Rank Correlation ($\rho$)
* ឃ) Population Variance ($\sigma^2$)

**១៤.** ក្នុងក្របខ័ណ្ឌប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រ **MAP (Maximum A Posteriori)** សម្រាប់ម៉ូដែល Linear Regression ការដាក់ **Laplace Prior** លើវ៉ិចទ័រទម្ងន់ $\mathbf{w}$ គឺសមមូលគណិតវិទ្យានឹងបច្ចេកទេសណាមួយ?
* ក) $L_1$ Regularization (Lasso Regression)
* ខ) $L_2$ Regularization (Ridge Regression)
* គ) Early Stopping
* ឃ) Feature Scaling

**១៥.** ឱ្យរបាយពិត $P$ និងរបាយទស្សន៍ទាយនៃម៉ូដែល $Q$។ តាមសមីការគ្រឹះនៃទ្រឹស្ដីព័ត៌មាន $H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$ តើលក្ខណៈសម្បត្តិណាមួយខាងក្រោម **មិនត្រឹមត្រូវ**?
* ក) $D_{\text{KL}}(P \parallel Q) \ge 0$ ជានិច្ច
* ខ) $H(P, Q) \ge H(P)$ ជានិច្ច
* គ) $D_{\text{KL}}(P \parallel Q) = D_{\text{KL}}(Q \parallel P)$ ចំពោះគ្រប់ $P, Q$
* ឃ) នៅពេល $P$ ថេរ ការបង្រួម Cross-Entropy $H(P, Q)$ សមមូលនឹងការបង្រួម $D_{\text{KL}}(P \parallel Q)$

---

## ផ្នែកទី ២៖ លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា (៣០ ពិន្ទុ — ១០ ពិន្ទុក្នុងមួយលំហាត់)

### លំហាត់ទី ១៖ ពិជគណិតលីនែអ៊ែរ — Eigendecomposition និង Least Squares (១០ ពិន្ទុ)
ឱ្យម៉ាទ្រីសស៊ីមេទ្រី $\mathbf{A}$ និងទិន្នន័យចំនួន $3$ ចំណុច $(x_i, y_i) \in \{(0, 1), \; (1, 2), \; (2, 5)\}$៖
$$\mathbf{A} = \begin{bmatrix} 5 & 2 \\ 2 & 2 \end{bmatrix}$$

1. **(៥ ពិន្ទុ)** គណនាដោយដៃនូវ **Eigenvalues ($\lambda_1, \lambda_2$)** និង **Orthonormal Eigenvectors ($\mathbf{q}_1, \mathbf{q}_2$)** នៃម៉ាទ្រីស $\mathbf{A}$។ ផ្ទៀងផ្ទាត់ថា $\text{Tr}(\mathbf{A}) = \lambda_1 + \lambda_2$, $\det(\mathbf{A}) = \lambda_1 \lambda_2$ និងបញ្ជាក់ថាតើ $\mathbf{A}$ ជាម៉ាទ្រីស Positive Definite ដែរឬទេ?
2. **(៥ ពិន្ទុ)** ប្រើ **សមីការណម៉ាល់ (Normal Equation)** $\hat{\mathbf{w}} = (\mathbf{X}^T\mathbf{X})^{-1}\mathbf{X}^T\mathbf{y}$ ដើម្បីរកបន្ទាត់តម្រែតម្រង់លីនែអ៊ែរ $\hat{y} = w_0 + w_1 x$ ដែលធ្វើឱ្យផលបូកការ៉េកំហុសតូចបំផុតលើចំណុចទាំង $3$ ខាងលើ។

### លំហាត់ទី ២៖ កាល់គុលុស និងការធ្វើឱ្យប្រសើរឡើង — Chain Rule, Hessian និង Lagrange Multiplier (១០ ពិន្ទុ)
1. **(៥ ពិន្ទុ)** ឱ្យអនុគមន៍ពីរអថេរ $f(x, y) = 2x^2 - 4xy + 5y^2 - 6y + 10$៖
   * ក) គណនាវ៉ិចទ័រក្រាដ្យង់ $\nabla f(x, y)$ និងម៉ាទ្រីស Hessian $\mathbf{H}_f(x, y)$។
   * ខ) រកចំណុចស្ថិរ $(x^*, y^*)$ ហើយប្រើ Eigenvalues នៃម៉ាទ្រីស Hessian ដើម្បីបញ្ជាក់ថា $(x^*, y^*)$ គឺជា **Global Minimum តែមួយគត់** នៃ $f$។
2. **(៥ ពិន្ទុ)** ប្រើវិធី **Lagrange Multiplier** ដើម្បីរកចំណុច $(w_1^*, w_2^*)$ ដែលបង្រួមអនុគមន៍ $g(w_1, w_2) = w_1^2 + 2w_2^2$ ក្រោមលក្ខខណ្ឌសមភាព $w_1 + w_2 = 3$ ព្រមទាំងរកតម្លៃអប្បបរមា $g(w_1^*, w_2^*)$។

### លំហាត់ទី ៣៖ ប្រូបាប៊ីលីតេ ស្ថិតិ និងទ្រឹស្ដីព័ត៌មាន — Bayes' Theorem, MLE និង KL Divergence (១០ ពិន្ទុ)
1. **(៤ ពិន្ទុ)** ប្រព័ន្ធ AI ត្រួតពិនិត្យសារបោកប្រាស់ (Phishing Detector) ដំណើរការលើអ៊ីមែលដែលមានអត្រា Phishing ពិតប្រាកដ $P(\text{Phish}) = 0.02$ ($2\%$)។ ប្រព័ន្ធអាចចាប់ Phishing បានត្រឹមត្រូវ $P(\text{Flag} \mid \text{Phish}) = 0.95$ ប៉ុន្តែមានអត្រាចាប់ច្រឡំលើអ៊ីមែលធម្មតា $P(\text{Flag} \mid \text{Safe}) = 0.04$។ គណនាប្រូបាប៊ីលីតេ $P(\text{Phish} \mid \text{Flag})$ ដែលអ៊ីមែលមួយពិតជា Phishing មែន បន្ទាប់ពីត្រូវបានប្រព័ន្ធដាក់ទង់ (`Flag`)។
2. **(៣ ពិន្ទុ)** ឱ្យសំណាក i.i.d. $x_1, x_2, \dots, x_n$ ($x_i > 0$) ទាញចេញពីរបាយ Exponential ដែលមាន PDF គឺ $f(x \mid \lambda) = \lambda e^{-\lambda x}$ ($\lambda > 0$)។ សរសេរអនុគមន៍ Log-Likelihood រួចស្រាយបញ្ជាក់ថា $\hat{\lambda}_{\text{MLE}} = \frac{1}{\bar{x}}$។
3. **(៣ ពិន្ទុ)** ឱ្យរបាយប្រូបាប៊ីលីតេដាច់ពីរ $P = [0.5, \; 0.5]$ និង $Q = [0.25, \; 0.75]$។ គណនាដោយដៃ (ជាខ្នាត **Bits** ដោយប្រើ $\log_2$ និង $\log_2(3) \approx 1.585$) នូវ៖
   * ក) Shannon Entropy $H(P)$
   * ខ) Cross-Entropy $H(P, Q)$
   * គ) KL Divergence $D_{\text{KL}}(P \parallel Q)$ និងផ្ទៀងផ្ទាត់ថា $H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$។

---

## ផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ AI (២០ ពិន្ទុ — ៥ ពិន្ទុក្នុងមួយករណី)

*សម្រាប់ករណីនីមួយៗ ចូរ (១) កំណត់បន្ទាត់ដែលមានកំហុស និងពន្យល់មូលហេតុគណិតវិទ្យា/បច្ចេកទេស (៣ ពិន្ទុ) និង (២) សរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ (២ ពិន្ទុ)៖*

### ករណីទី ១៖ ការគណនាម៉ាទ្រីសកូវ៉ារ្យង់ និង PCA ក្នុង NumPy (៥ ពិន្ទុ)
```python
import numpy as np

# X មាន 500 គំរូ (ជួរដេក) និង 10 Features (ជួរឈរ)
X = np.random.randn(500, 10)
cov_mat = np.cov(X)                  # កំហុសទី ១
eigvals, eigvecs = np.linalg.eigh(cov_mat)
top_pc1 = eigvecs[0]                 # កំហុសទី ២ (ចង់យក Principal Component ធំជាងគេទី ១)
```

### ករណីទី ២៖ ការហ្វឹកហាត់ PyTorch Classifier (៥ ពិន្ទុ)
```python
import torch
import torch.nn as nn
import torch.nn.functional as F

model = nn.Linear(10, 3)
optimizer = torch.optim.SGD(model.parameters(), lr=0.05)
criterion = nn.CrossEntropyLoss()

X_batch = torch.randn(32, 10)
y_batch = torch.randint(0, 3, (32,))

for step in range(10):
    logits = model(X_batch)
    probs = F.softmax(logits, dim=-1)    # កំហុសទី ១
    loss = criterion(probs, y_batch)
    loss.backward()                      # កំហុសទី ២ (ភ្លេចជំហានសំខាន់ក្នុង Loop)
    optimizer.step()
```

### ករណីទី ៣៖ ការគណនា KL Divergence ក្នុង PyTorch (៥ ពិន្ទុ)
វិស្វករម្នាក់ចង់គណនា $D_{\text{KL}}(P_{\text{teacher}} \parallel Q_{\text{student}})$ ប៉ុន្តែលទ្ធផលចេញតម្លៃ **អវិជ្ជមាន**៖
```python
import torch
import torch.nn.functional as F

teacher_logits = torch.tensor([[3.0, 1.0, 0.2]])
student_logits = torch.tensor([[2.0, 1.5, 0.5]])

p_teacher = F.softmax(teacher_logits, dim=-1)
q_student = F.softmax(student_logits, dim=-1)

kl_loss = F.kl_div(q_student, p_teacher, reduction="batchmean")
```

### ករណីទី ៤៖ ការបង្កើតសំណាក Gaussian និងការការពារ Data Leakage (៥ ពិន្ទុ)
```python
import numpy as np
from scipy.stats import norm

# គោលដៅទី ១៖ បង្កើតទិន្នន័យ Gaussian មានមធ្យម 100 និងវ៉ារ្យង់ 25
data = norm.rvs(loc=100, scale=25, size=200, random_state=42)

# គោលដៅទី ២៖ បំបែក Train/Test រួចធ្វើ Feature Scaling ដោយគ្មាន Data Leakage
data_scaled = (data - np.mean(data)) / np.std(data)
train_data, test_data = data_scaled[:160], data_scaled[160:]
```

---

## ផ្នែកទី ៤៖ លំហាត់វិស្វកម្មសំយោគ — Applied Coding Capstone (២០ ពិន្ទុ)

**ប្រធានបទ៖ ការកសាងប្រព័ន្ធ Binary Logistic Regression ពីសូន្យជាមួយ Gradient Checking និងការវាយតម្លៃស្ថិតិ**

សរសេរកម្មវិធី Python ដោយប្រើតែ **NumPy** និង **SciPy** (មិនប្រើ `sklearn` ឬ `torch.optim` សម្រាប់ការហ្វឹកហាត់) ដើម្បីអនុវត្តភារកិច្ចទាំង ៤ ដូចខាងក្រោម៖

1. **(៥ ពិន្ទុ) Vectorized Loss & Analytical Gradients (Numerical Stability)៖**
   សរសេរអនុគមន៍ `bce_l2_loss_and_grads(X, y, w, b, l2_lambda)` ដែលគណនា Binary Cross-Entropy Loss បូក $L_2$ Regularization (មិនដាក់ Regularization លើ Bias $b$) និងក្រាដ្យង់ $(\nabla_{\mathbf{w}} L, \frac{\partial L}{\partial b})$ ដោយប្រើ `np.clip` ការពារ Overflow/Underflow។
2. **(៥ ពិន្ទុ) Automated Gradient Checking៖**
   សរសេរអនុគមន៍ `verify_gradients(X, y, w, b, l2_lambda, eps=1e-5)` ដែលគណនា Numerical Gradients តាម Central Difference លើ `float64` ហើយផ្ទៀងផ្ទាត់ថា `Relative Error < 1e-7` ទាំងសម្រាប់ $\mathbf{w}$ និង $b$។
3. **(៦ ពិន្ទុ) Mini-batch GD + Momentum Trainer (No Data Leakage)៖**
   សរសេរថ្នាក់ `CustomLogisticModel` ដែលមាន Method `fit(X_train, y_train)` និង `predict_proba(X)` ដោយអនុវត្ត៖
   * Z-Score Standardization (គណនា `mean_` និង `std_` តែលើ `X_train` ប៉ុណ្ណោះ)។
   * Mini-batch Shuffling + Classical Momentum ($\beta = 0.9$)។
4. **(៤ ពិន្ទុ) ការប្រៀបធៀបស្ថិតិ (Paired $t$-test)៖**
   ឧបមាថាអ្នកហ្វឹកហាត់ម៉ូដែល $2$ កំណែលើ 5-Fold Cross-Validation ដូចគ្នា ដោយកំណែ A (`l2_lambda = 0.0`) ទទួលបាន Validation Loss `[0.42, 0.39, 0.45, 0.41, 0.44]` និងកំណែ B (`l2_lambda = 0.05`) ទទួលបាន `[0.35, 0.34, 0.38, 0.36, 0.37]`។ សរសេរកូដប្រើ `scipy.stats.ttest_rel` ដើម្បីផ្ទៀងផ្ទាត់ថាតើកំណែ B មាន Loss ទាបជាងកំណែ A យ៉ាងមានន័យសំខាន់នៅកម្រិត $\alpha = 0.05$ ដែរឬទេ។

---
---

# មគ្គុទ្ទេសក៍ចម្លើយ និងតារាងដាក់ពិន្ទុ (Official Answer Key & Solutions Guide)

---

## ចម្លើយផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស (៣០ ពិន្ទុ)

| សំណួរ | ចម្លើយ | ការពន្យល់សង្ខេប |
| :---: | :---: | :--- |
| **១** | **ខ** | Shape `(16, 30, 3, 128, 128)` $\implies \text{Rank} = 5$; Memory $= \frac{16 \times 30 \times 3 \times 128^2 \times 4}{1024^2} = 90\text{ MB}$។ |
| **២** | **គ** | ពេល $\|\mathbf{q}\|_2 = \|\mathbf{d}_i\|_2 = 1$ នោះ $\frac{\mathbf{q}^T\mathbf{d}_i}{\|\mathbf{q}\|_2 \|\mathbf{d}_i\|_2} = \mathbf{q}^T\mathbf{d}_i$។ |
| **៣** | **ខ** | ជួរឈរទី ៦ អាស្រ័យលីនែអ៊ែរ $\implies \text{Rank}(\mathbf{X}) \le 5 < 6 \implies \mathbf{X}^T\mathbf{X}$ ជា Singular។ |
| **៤** | **ខ** | $\mathbf{A}^T\mathbf{A} = \mathbf{V}(\mathbf{\Sigma}^T\mathbf{\Sigma})\mathbf{V}^T \implies \lambda_i = \sigma_i^2 \implies \sigma_i = \sqrt{\lambda_i}$។ |
| **៥** | **គ** | កត្តា IDF បន្ថយទម្ងន់ពាក្យទូទៅដែលលេចឡើងគ្រប់ឯកសារ និងលើកទម្ងន់ពាក្យពិសេសៗ។ |
| **៦** | **គ** | $\max \sigma'(z) = \sigma'(0) = 0.5(0.5) = 0.25$ ធ្វើឱ្យក្រាដ្យង់រួមតូចតាមវិធានច្រវាក់ (Vanishing Gradient)។ |
| **៧** | **ឃ** | Eigenvalues មានទាំងវិជ្ជមាន និងអវិជ្ជមាន (Indefinite Hessian) $\implies$ Saddle Point។ |
| **៨** | **ក** | $\frac{2}{N}\mathbf{X}^T\mathbf{X} \succeq 0$ ពេលបូក $2\lambda\mathbf{I}$ ($\lambda > 0$) គ្រប់ Eigenvalues $> 0$ (Strictly Convex)។ |
| **៩** | **ខ** | $1\text{ Epoch} = 6400 / 128 = 50\text{ Steps} \implies 20 \times 50 = 1,000\text{ Steps}$។ |
| **១០** | **ឃ** | ចំពោះ `float64`, Relative Error $> 10^{-4}$ បញ្ជាក់ថាមាន Bug ច្បាស់លាស់ ($< 10^{-7}$ ទើបត្រឹមត្រូវ)។ |
| **១១** | **គ** | $P(A \cup B) = 0.4 + 0.5 = 0.9$; ដោយ $P(A \cap B) = 0 \neq P(A)P(B) = 0.2$ នោះវាមិនឯករាជ្យទេ។ |
| **១២** | **ខ** | តាម CLT៖ $\bar{X}_n \approx \mathcal{N}(\mu, \frac{\sigma^2}{n}) = \mathcal{N}(20, \frac{25}{100}) = \mathcal{N}(20, 0.5^2)$។ |
| **១៣** | **គ** | Spearman ប្រើលំដាប់ថ្នាក់ (Ranks) ដូច្នេះធន់នឹង Outliers និងចាប់បានទំនាក់ទំនង Monotonic។ |
| **១៤** | **ក** | $-\ln\big(\exp(-\| \mathbf{w} \|_1 / b)\big) \propto \|\mathbf{w}\|_1$ ដែលជា $L_1$ Regularization (Lasso)។ |
| **១៥** | **គ** | KL Divergence **មិនស៊ីមេទ្រី** ទេ ($D_{\text{KL}}(P \parallel Q) \neq D_{\text{KL}}(Q \parallel P)$ ជាទូទៅ)។ |

---

## ចម្លើយផ្នែកទី ២៖ លំហាត់គណនា និងស្រាយបញ្ជាក់គណិតវិទ្យា (៣០ ពិន្ទុ)

### ដំណោះស្រាយលំហាត់ទី ១ (១០ ពិន្ទុ)

**១. Eigendecomposition នៃ $\mathbf{A} = \begin{bmatrix} 5 & 2 \\ 2 & 2 \end{bmatrix}$ (៥ ពិន្ទុ)៖**
* សមីការលក្ខណៈ៖
  $$\det(\mathbf{A} - \lambda\mathbf{I}) = (5 - \lambda)(2 - \lambda) - 4 = \lambda^2 - 7\lambda + 6 = (\lambda - 6)(\lambda - 1) = 0 \implies \lambda_1 = 6, \; \lambda_2 = 1$$
* ចំពោះ $\lambda_1 = 6$៖ $\begin{bmatrix} -1 & 2 \\ 2 & -4 \end{bmatrix}\begin{bmatrix} v_1 \\ v_2 \end{bmatrix} = \mathbf{0} \implies v_1 = 2v_2 \implies \mathbf{v}_1 = \begin{bmatrix} 2 \\ 1 \end{bmatrix} \implies \mathbf{q}_1 = \frac{1}{\sqrt{5}}\begin{bmatrix} 2 \\ 1 \end{bmatrix}$។
* ចំពោះ $\lambda_2 = 1$៖ $\begin{bmatrix} 4 & 2 \\ 2 & 1 \end{bmatrix}\begin{bmatrix} v_1 \\ v_2 \end{bmatrix} = \mathbf{0} \implies v_2 = -2v_1 \implies \mathbf{v}_2 = \begin{bmatrix} 1 \\ -2 \end{bmatrix} \implies \mathbf{q}_2 = \frac{1}{\sqrt{5}}\begin{bmatrix} 1 \\ -2 \end{bmatrix}$។
* ផ្ទៀងផ្ទាត់៖
  * $\text{Tr}(\mathbf{A}) = 5 + 2 = 7 = 6 + 1 = \lambda_1 + \lambda_2$ (ត្រូវ)។
  * $\det(\mathbf{A}) = (5)(2) - (2)(2) = 6 = 6 \times 1 = \lambda_1 \lambda_2$ (ត្រូវ)។
  * ដោយសារ $\mathbf{A}$ ស៊ីមេទ្រី និងគ្រប់ Eigenvalues វិជ្ជមានដាច់ខាត ($\lambda_1 = 6 > 0, \lambda_2 = 1 > 0$) $\implies$ $\mathbf{A}$ ជាម៉ាទ្រីស **Positive Definite**។

**២. Least Squares តាម Normal Equation (៥ ពិន្ទុ)៖**
* បង្កើតម៉ាទ្រីស $\mathbf{X}$ (ជួរឈរទី ១ ជាលេខ $1$ សម្រាប់ Bias $w_0$) និងវ៉ិចទ័រ $\mathbf{y}$៖
  $$\mathbf{X} = \begin{bmatrix} 1 & 0 \\ 1 & 1 \\ 1 & 2 \end{bmatrix}, \qquad \mathbf{y} = \begin{bmatrix} 1 \\ 2 \\ 5 \end{bmatrix}$$
* គណនា $\mathbf{X}^T\mathbf{X}$ និង $\mathbf{X}^T\mathbf{y}$៖
  $$\mathbf{X}^T\mathbf{X} = \begin{bmatrix} 3 & 3 \\ 3 & 5 \end{bmatrix}, \qquad \mathbf{X}^T\mathbf{y} = \begin{bmatrix} 8 \\ 12 \end{bmatrix}$$
* គណនាម៉ាទ្រីសច្រាស $(\mathbf{X}^T\mathbf{X})^{-1}$ (ដោយ $\det = 3(5) - 3(3) = 6$)៖
  $$(\mathbf{X}^T\mathbf{X})^{-1} = \frac{1}{6}\begin{bmatrix} 5 & -3 \\ -3 & 3 \end{bmatrix}$$
* ដំណោះស្រាយ៖
  $$\hat{\mathbf{w}} = \frac{1}{6}\begin{bmatrix} 5 & -3 \\ -3 & 3 \end{bmatrix}\begin{bmatrix} 8 \\ 12 \end{bmatrix} = \frac{1}{6}\begin{bmatrix} 40 - 36 \\ -24 + 36 \end{bmatrix} = \frac{1}{6}\begin{bmatrix} 4 \\ 12 \end{bmatrix} = \begin{bmatrix} 2/3 \\ 2 \end{bmatrix}$$
* ដូច្នេះសមីការបន្ទាត់ល្អបំផុតគឺ៖ $\hat{y} = \frac{2}{3} + 2x$ (ឬ $\hat{y} \approx 0.667 + 2x$)។

### ដំណោះស្រាយលំហាត់ទី ២ (១០ ពិន្ទុ)

**១. ការវិភាគក្រាដ្យង់ និង Hessian នៃ $f(x, y) = 2x^2 - 4xy + 5y^2 - 6y + 10$ (៥ ពិន្ទុ)៖**
* **ក) ក្រាដ្យង់ និង Hessian៖**
  $$\nabla f(x, y) = \begin{bmatrix} 4x - 4y \\ -4x + 10y - 6 \end{bmatrix}, \qquad \mathbf{H}_f(x, y) = \begin{bmatrix} 4 & -4 \\ -4 & 10 \end{bmatrix}$$
* **ខ) រកចំណុចស្ថិរ និងផ្ទៀងផ្ទាត់ Global Minimum៖**
  * ដាក់ $\nabla f = \mathbf{0}$៖ ពីសមីការទី ១ បាន $x = y$។ ជំនួសចូលសមីការទី ២៖ $-4y + 10y - 6 = 0 \implies 6y = 6 \implies y^* = 1, \; x^* = 1$។
  * ពិនិត្យ Eigenvalues នៃ $\mathbf{H}_f$៖ $\det(\mathbf{H}_f - \lambda\mathbf{I}) = (4 - \lambda)(10 - \lambda) - 16 = \lambda^2 - 14\lambda + 24 = (\lambda - 12)(\lambda - 2) = 0 \implies \lambda_1 = 12 > 0, \; \lambda_2 = 2 > 0$។
  * ដោយសារ $\mathbf{H}_f$ ជាម៉ាទ្រីសថេរ និង **Positive Definite គ្រប់ទីកន្លែង** ($f$ ជាអនុគមន៍ **Strictly Convex**) ដូច្នេះ $(x^*, y^*) = (1, 1)$ គឺជា **Global Minimum តែមួយគត់** (ដែល $f(1, 1) = 7$)។

**២. វិធី Lagrange Multiplier (៥ ពិន្ទុ)៖**
* បង្កើតអនុគមន៍ Lagrangian៖ $\mathcal{L}(w_1, w_2, \lambda) = w_1^2 + 2w_2^2 + \lambda(w_1 + w_2 - 3)$។
* ដាក់ដេរីវេដោយផ្នែកស្មើសូន្យ៖
  1. $\frac{\partial \mathcal{L}}{\partial w_1} = 2w_1 + \lambda = 0 \implies w_1 = -\frac{\lambda}{2}$
  2. $\frac{\partial \mathcal{L}}{\partial w_2} = 4w_2 + \lambda = 0 \implies w_2 = -\frac{\lambda}{4}$
  3. $\frac{\partial \mathcal{L}}{\partial \lambda} = w_1 + w_2 - 3 = 0$
* ជំនួស (1) និង (2) ចូល (3)៖ $-\frac{\lambda}{2} - \frac{\lambda}{4} = 3 \implies -\frac{3\lambda}{4} = 3 \implies \lambda^* = -4$។
* ទាញបាន $w_1^* = 2$, $w_2^* = 1$ និងតម្លៃអប្បបរមា $g(2, 1) = 2^2 + 2(1)^2 = 6$។

### ដំណោះស្រាយលំហាត់ទី ៣ (១០ ពិន្ទុ)

**១. ទ្រឹស្ដីបទ Bayes សម្រាប់ Phishing Detector (៤ ពិន្ទុ)៖**
* $P(\text{Safe}) = 1 - 0.02 = 0.98$។
* តាម Law of Total Probability៖
  $$P(\text{Flag}) = (0.95)(0.02) + (0.04)(0.98) = 0.0190 + 0.0392 = 0.0582$$
* តាមទ្រឹស្ដីបទ Bayes៖
  $$P(\text{Phish} \mid \text{Flag}) = \frac{0.0190}{0.0582} \approx 0.3265 \quad (32.65\%)$$

**២. MLE សម្រាប់របាយ Exponential (៣ ពិន្ទុ)៖**
* Log-Likelihood៖
  $$\ell(\lambda) = \ln \prod_{i=1}^{n} \lambda e^{-\lambda x_i} = \sum_{i=1}^{n} (\ln\lambda - \lambda x_i) = n\ln\lambda - \lambda \sum_{i=1}^{n} x_i$$
* ដាក់ដេរីវេស្មើសូន្យ៖
  $$\frac{d\ell}{d\lambda} = \frac{n}{\lambda} - \sum_{i=1}^{n} x_i = 0 \implies \hat{\lambda}_{\text{MLE}} = \frac{n}{\sum_{i=1}^{n} x_i} = \frac{1}{\bar{x}}$$
  *(ផ្ទៀងផ្ទាត់អតិបរមា៖ $\frac{d^2\ell}{d\lambda^2} = -\frac{n}{\lambda^2} < 0$)*។

**៣. Entropy, Cross-Entropy និង KL Divergence ជា Bits (៣ ពិន្ទុ)៖**
* **ក)** $H(P) = -\big(0.5\log_2(0.5) + 0.5\log_2(0.5)\big) = -(0.5(-1) + 0.5(-1)) = 1.000\text{ bit}$។
* **ខ)** $H(P, Q) = -\big(0.5\log_2(0.25) + 0.5\log_2(0.75)\big) = -\big(0.5(-2) + 0.5(\log_2 3 - 2)\big) \approx -(-1 + 0.5(-0.415)) = 1.2075\text{ bits}$។
* **គ)** $D_{\text{KL}}(P \parallel Q) = 0.5\log_2\left(\frac{0.5}{0.25}\right) + 0.5\log_2\left(\frac{0.5}{0.75}\right) = 0.5(1) + 0.5(1 - \log_2 3) \approx 0.5 + 0.5(-0.585) = 0.2075\text{ bits}$។
* ផ្ទៀងផ្ទាត់៖ $H(P) + D_{\text{KL}}(P \parallel Q) = 1.000 + 0.2075 = 1.2075 = H(P, Q)$ (ត្រូវបេះបិទ)។

---

## ចម្លើយផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ AI (២០ ពិន្ទុ)

### ករណីទី ១ (៥ ពិន្ទុ)
* **កំហុសទី ១៖** `np.cov(X)` ប្រើ `rowvar=True` ជាលំនាំដើម ធ្វើឱ្យវាបង្កើតម៉ាទ្រីសទំហំ `(500, 500)` ជំនួសឱ្យ `(10, 10)`។
* **កំហុសទី ២៖** `np.linalg.eigh` តម្រៀប Eigenvalues ពី **តូចទៅធំ** ហើយផ្ទុក Eigenvectors តាម **ជួរឈរ (Columns)** មិនមែនជួរដេកទេ។ ដូច្នេះ `eigvecs[0]` យកជួរដេកទី ០ ដែលខុសទាំងអ័ក្ស និងលំដាប់ (PC ធំជាងគេគឺជួរឈរចុងក្រោយ `eigvecs[:, -1]`)។
* **កូដកែសម្រួល៖**
  ```python
  cov_mat = np.cov(X, rowvar=False)
  eigvals, eigvecs = np.linalg.eigh(cov_mat)
  top_pc1 = eigvecs[:, -1]  # ជួរឈរចុងក្រោយត្រូវនឹង Eigenvalue ធំបំផុត
  ```

### ករណីទី ២ (៥ ពិន្ទុ)
* **កំហុសទី ១ (Double-Softmax)៖** `nn.CrossEntropyLoss` អនុវត្ត `LogSoftmax` នៅខាងក្នុងដោយស្វ័យប្រវត្តិ ដូច្នេះត្រូវបញ្ជូន Raw `logits` ដោយផ្ទាល់ (ការបំពាក់ `F.softmax` មុនធ្វើឱ្យ Loss ខុស និងមិនចុះជិតសូន្យ)។
* **កំហុសទី ២ (Gradient Accumulation)៖** ភ្លេចហៅ `optimizer.zero_grad()` មុនពេលគណនា `loss.backward()` ធ្វើឱ្យក្រាដ្យង់បូកបង្គរកើនឡើងរៀងរាល់ជុំ។
* **កូដកែសម្រួល៖**
  ```python
  for step in range(10):
      optimizer.zero_grad()
      logits = model(X_batch)
      loss = criterion(logits, y_batch)
      loss.backward()
      optimizer.step()
  ```

### ករណីទី ៣ (៥ ពិន្ទុ)
* **មូលហេតុ៖** `F.kl_div(input, target)` ទាមទារឱ្យប៉ារ៉ាម៉ែត្រទី ១ (`input`) គឺជា **Log-Probabilities ($\ln Q$)** មិនមែន Probabilities ($Q$) ទេ។ ការបញ្ជូន `q_student` វិជ្ជមានផ្ទាល់ធ្វើឱ្យរូបមន្តគណនា $\sum P(\ln P - Q)$ ដែលផ្តល់តម្លៃអវិជ្ជមាន។
* **កូដកែសម្រួល៖**
  ```python
  p_teacher = F.softmax(teacher_logits, dim=-1)
  log_q_student = F.log_softmax(student_logits, dim=-1)
  kl_loss = F.kl_div(log_q_student, p_teacher, reduction="batchmean")
  ```

### ករណីទី ៤ (៥ ពិន្ទុ)
* **កំហុសទី ១ (`scale` ក្នុង `norm.rvs`)៖** ប៉ារ៉ាម៉ែត្រ `scale` គឺជា **គម្លាតស្តង់ដារ ($\sigma$)** មិនមែនវ៉ារ្យង់ ($\sigma^2$) ទេ ដូច្នេះត្រូវដាក់ `scale = np.sqrt(25) = 5.0`។
* **កំហុសទី ២ (Data Leakage)៖** ការគណនា Mean និង Std លើ `data` ទាំងមូលមុនបំបែក Train/Test ធ្វើឱ្យព័ត៌មានស្ថិតិពី Test Set លេចធ្លាយចូលដំណាក់កាលហ្វឹកហាត់។ ត្រូវបំបែក Train/Test ជាមុន រួចគណនា Mean/Std តែលើ `train_raw` ហើយយកទៅបំប្លែង `test_raw`។
* **កូដកែសម្រួល៖**
  ```python
  data = norm.rvs(loc=100, scale=np.sqrt(25), size=200, random_state=42)
  train_raw, test_raw = data[:160], data[160:]
  mean_tr, std_tr = np.mean(train_raw), np.std(train_raw)
  train_data = (train_raw - mean_tr) / std_tr
  test_data = (test_raw - mean_tr) / std_tr
  ```

---

## ចម្លើយផ្នែកទី ៤៖ កូដដំណោះស្រាយលំហាត់វិស្វកម្មសំយោគ (២០ ពិន្ទុ)

```python
import numpy as np
from scipy import stats

# 1. Vectorized BCE + L2 Loss & Analytical Gradients (៥ ពិន្ទុ)
def bce_l2_loss_and_grads(
    X: np.ndarray,
    y: np.ndarray,
    w: np.ndarray,
    b: float,
    l2_lambda: float = 0.05
) -> tuple[float, np.ndarray, float]:
    N = X.shape[0]
    z = np.clip(X @ w + b, -500.0, 500.0)
    p = 1.0 / (1.0 + np.exp(-z))
    p_safe = np.clip(p, 1e-12, 1.0 - 1e-12)

    loss = float(
        -np.mean(y * np.log(p_safe) + (1.0 - y) * np.log(1.0 - p_safe))
        + l2_lambda * np.sum(w ** 2)
    )
    diff = p - y
    grad_w = (1.0 / N) * (X.T @ diff) + 2.0 * l2_lambda * w
    grad_b = float((1.0 / N) * np.sum(diff))
    return loss, grad_w, grad_b

# 2. Automated Central-Difference Gradient Checking (៥ ពិន្ទុ)
def verify_gradients(
    X: np.ndarray,
    y: np.ndarray,
    w: np.ndarray,
    b: float,
    l2_lambda: float = 0.05,
    eps: float = 1e-5
) -> tuple[float, float]:
    _, gw_ana, gb_ana = bce_l2_loss_and_grads(X, y, w, b, l2_lambda)

    gw_num = np.zeros_like(w, dtype=np.float64)
    for j in range(len(w)):
        wp, wm = w.copy(), w.copy()
        wp[j] += eps
        wm[j] -= eps
        lp = bce_l2_loss_and_grads(X, y, wp, b, l2_lambda)[0]
        lm = bce_l2_loss_and_grads(X, y, wm, b, l2_lambda)[0]
        gw_num[j] = (lp - lm) / (2.0 * eps)

    lb_p = bce_l2_loss_and_grads(X, y, w, b + eps, l2_lambda)[0]
    lb_m = bce_l2_loss_and_grads(X, y, w, b - eps, l2_lambda)[0]
    gb_num = (lb_p - lb_m) / (2.0 * eps)

    rel_err_w = float(np.linalg.norm(gw_ana - gw_num) / (np.linalg.norm(gw_ana) + np.linalg.norm(gw_num) + 1e-12))
    rel_err_b = float(abs(gb_ana - gb_num) / (abs(gb_ana) + abs(gb_num) + 1e-12))
    assert rel_err_w < 1e-7 and rel_err_b < 1e-7, "Gradient check failed!"
    return rel_err_w, rel_err_b

# 3. Mini-batch GD + Momentum Logistic Classifier (៦ ពិន្ទុ)
class CustomLogisticModel:
    def __init__(
        self,
        lr: float = 0.05,
        epochs: int = 100,
        batch_size: int = 32,
        momentum: float = 0.9,
        l2_lambda: float = 0.05,
        random_state: int = 42
    ) -> None:
        self.lr = lr
        self.epochs = epochs
        self.batch_size = batch_size
        self.momentum = momentum
        self.l2_lambda = l2_lambda
        self.random_state = random_state

        self.w: np.ndarray | None = None
        self.b: float = 0.0
        self.mean_: np.ndarray | None = None
        self.std_: np.ndarray | None = None

    def fit(self, X_train: np.ndarray, y_train: np.ndarray) -> "CustomLogisticModel":
        rng = np.random.default_rng(self.random_state)
        self.mean_ = np.mean(X_train, axis=0)
        self.std_ = np.std(X_train, axis=0)
        self.std_[self.std_ == 0.0] = 1.0
        X_s = (X_train - self.mean_) / self.std_

        N, d = X_s.shape
        self.w = np.zeros(d, dtype=np.float64)
        self.b = 0.0
        v_w = np.zeros(d, dtype=np.float64)
        v_b = 0.0

        for _ in range(self.epochs):
            idx = rng.permutation(N)
            X_shuf, y_shuf = X_s[idx], y_train[idx]
            for start in range(0, N, self.batch_size):
                Xb = X_shuf[start : start + self.batch_size]
                yb = y_shuf[start : start + self.batch_size]
                _, grad_w, grad_b = bce_l2_loss_and_grads(Xb, yb, self.w, self.b, self.l2_lambda)

                v_w = self.momentum * v_w + grad_w
                v_b = self.momentum * v_b + grad_b
                self.w -= self.lr * v_w
                self.b -= self.lr * v_b
        return self

    def predict_proba(self, X: np.ndarray) -> np.ndarray:
        X_s = (X - self.mean_) / self.std_
        z = np.clip(X_s @ self.w + self.b, -500.0, 500.0)
        return 1.0 / (1.0 + np.exp(-z))

# --- ការផ្ទៀងផ្ទាត់ដំណើរការទាំង ៤ ភារកិច្ច ---
if __name__ == "__main__":
    rng = np.random.default_rng(42)

    # ផ្ទៀងផ្ទាត់ភារកិច្ចទី ១ & ២
    X_chk = rng.standard_normal((25, 4))
    y_chk = rng.integers(0, 2, size=25).astype(np.float64)
    w_chk = rng.standard_normal(4)
    err_w, err_b = verify_gradients(X_chk, y_chk, w_chk, b=0.25, l2_lambda=0.05)
    print(f"[Task 1-2] Gradient Check PASSED -> rel_err_w: {err_w:.2e}, rel_err_b: {err_b:.2e}")

    # ផ្ទៀងផ្ទាត់ភារកិច្ចទី ៣
    X_c0 = rng.normal([-1.5, -1.5], 1.0, size=(100, 2))
    X_c1 = rng.normal([1.5, 1.5], 1.0, size=(100, 2))
    X_all = np.vstack([X_c0, X_c1])
    y_all = np.array([0.0] * 100 + [1.0] * 100)
    perm = rng.permutation(200)
    X_tr, X_te = X_all[perm[:160]], X_all[perm[160:]]
    y_tr, y_te = y_all[perm[:160]], y_all[perm[160:]]

    model = CustomLogisticModel(lr=0.05, epochs=80, batch_size=32, momentum=0.9, l2_lambda=0.01).fit(X_tr, y_tr)
    test_acc = float(np.mean((model.predict_proba(X_te) >= 0.5) == y_te))
    print(f"[Task 3]   CustomLogisticModel Test Accuracy: {test_acc * 100:.2f}%")

    # 4. ការធ្វើតេស្តសម្មតិកម្ម Paired t-test (៤ ពិន្ទុ)
    loss_A = np.array([0.42, 0.39, 0.45, 0.41, 0.44])
    loss_B = np.array([0.35, 0.34, 0.38, 0.36, 0.37])
    t_stat, p_val = stats.ttest_rel(loss_B, loss_A)
    print(f"[Task 4]   Paired t-test (B vs A) -> t = {t_stat:.4f}, p-value = {p_val:.5f}")
    print("           សេចក្តីសម្រេច៖", "បដិសេធ H0 (កំណែ B មាន Loss ទាបជាងយ៉ាងមានន័យសំខាន់)" if p_val < 0.05 else "មិនអាចបដិសេធ H0")
```