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

### មេរៀនទី ១.៤៖ ការបំបែកម៉ាទ្រីស៖ Eigenvalues, Eigenvectors និង Singular Value Decomposition (SVD)
*(Matrix Decomposition: Eigenvalues, Eigenvectors, and SVD)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីនិយមន័យពិជគណិត និងអត្ថន័យធរណីមាត្រ** នៃ **តម្លៃផ្ទាល់ (Eigenvalues)** និង **វ៉ិចទ័រផ្ទាល់ (Eigenvectors)** ព្រមទាំងចេះគណនាវាសម្រាប់ម៉ាទ្រីសការ៉េតាមរយៈសមីការលក្ខណៈ (Characteristic Equation)។
2. **អនុវត្តការបំបែក Eigendecomposition** និងពន្យល់ពី **ទ្រឹស្ដីបទស្ប៉ិចត្រាល់ (Spectral Theorem)** សម្រាប់ម៉ាទ្រីសស៊ីមេទ្រី (Symmetric Matrices) ដែលជាគ្រឹះផ្ទាល់នៃវិធី Principal Component Analysis (PCA)។
3. **ពន្យល់ពីគោលការណ៍នៃ Singular Value Decomposition (SVD)** សម្រាប់ម៉ាទ្រីសទូទៅ $m \times n$ (ទាំង Full SVD និង Reduced SVD) និងការប្រើប្រាស់ **Low-Rank Approximation** ដើម្បីបង្រួមទិន្នន័យ កាត់បន្ថយសំឡេងរំខាន និងកសាងបច្ចេកទេស **LoRA** ក្នុងម៉ូដែល LLMs។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch** ដើម្បីគណនា Eigenvalues, Eigenvectors, SVD និងអនុវត្តការបង្រួមម៉ាទ្រីស/រូបភាពជាក់ស្តែងប្រកបដោយប្រសិទ្ធភាព។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

ដូចគ្នានឹងការបំបែកចំនួនគត់មួយទៅជាផលគុណកត្តាបឋម (ឧទាហរណ៍ $12 = 2 \times 2 \times 3$) ដើម្បីយល់ពីរចនាសម្ព័ន្ធខាងក្នុងរបស់វា នៅក្នុងពិជគណិតលីនែអ៊ែរសម្រាប់ AI យើងប្រើ **ការបំបែកម៉ាទ្រីស (Matrix Decomposition / Factorization)** ដើម្បីបំបែកម៉ាទ្រីសស្មុគស្មាញទៅជាផលគុណនៃម៉ាទ្រីសសាមញ្ញៗដែលងាយវិភាគ គណនា និងបង្រួមទំហំ។

---

### ២.១ តម្លៃផ្ទាល់ និងវ៉ិចទ័រផ្ទាល់ (Eigenvalues & Eigenvectors)

ជាទូទៅ នៅពេលយើងអនុវត្តបម្លែងលីនែអ៊ែរដោយគុណម៉ាទ្រីសការ៉េ $\mathbf{A} \in \mathbb{R}^{n \times n}$ ជាមួយវ៉ិចទ័រ $\mathbf{v} \in \mathbb{R}^n$ លទ្ធផល $\mathbf{A}\mathbf{v}$ នឹងផ្លាស់ប្តូរទាំង **ទិសដៅ (Direction)** និង **ប្រវែង (Magnitude)**។ ប៉ុន្តែមានវ៉ិចទ័រមិនសូន្យពិសេសខ្លះ ($\mathbf{v} \neq \mathbf{0}$) ដែលនៅពេលគុណនឹង $\mathbf{A}$ វា **រក្សាទិសដៅដដែល (ឬផ្ទុយទិសដៅលើបន្ទាត់តែមួយ)** ដោយគ្រាន់តែពង្រីក ឬបង្រួមប្រវែងដោយចំនួនស្កាលែ $\lambda$ ប៉ុណ្ណោះ៖

$$\mathbf{A}\mathbf{v} = \lambda \mathbf{v}$$

* $\mathbf{v} \in \mathbb{R}^n$ ($\mathbf{v} \neq \mathbf{0}$) ហៅថា **វ៉ិចទ័រផ្ទាល់ (Eigenvector)** នៃ $\mathbf{A}$។
* $\lambda \in \mathbb{R}$ (ឬ $\mathbb{C}$) ហៅថា **តម្លៃផ្ទាល់ (Eigenvalue)** ដែលត្រូវនឹង $\mathbf{v}$។

#### វិធីគណនា Eigenvalues និង Eigenvectors
1. សរសេរសមីការឡើងវិញជា៖
   $$(\mathbf{A} - \lambda\mathbf{I})\mathbf{v} = \mathbf{0}$$
2. ដើម្បីឱ្យមានឫសមិនសូន្យ $\mathbf{v} \neq \mathbf{0}$ ម៉ាទ្រីស $(\mathbf{A} - \lambda\mathbf{I})$ ត្រូវតែជាម៉ាទ្រីស Singular ដែលនាំទៅដល់ **សមីការលក្ខណៈ (Characteristic Equation)**៖
   $$\det(\mathbf{A} - \lambda\mathbf{I}) = 0$$
3. ដោះស្រាយពហុធាដឺក្រេទី $n$ នេះដើម្បីរកគ្រប់តម្លៃ $\lambda_1, \lambda_2, \dots, \lambda_n$។
4. សម្រាប់ $\lambda_i$ នីមួយៗ ជំនួសចូលក្នុង $(\mathbf{A} - \lambda_i\mathbf{I})\mathbf{v}_i = \mathbf{0}$ ដើម្បីរក Eigenvector $\mathbf{v}_i$ (ជាទូទៅគេធ្វើណម៉ាល់ឱ្យ $\|\mathbf{v}_i\|_2 = 1$)។

#### លក្ខណៈសម្បត្តិពិជគណិតសំខាន់ៗ
សម្រាប់ម៉ាទ្រីសការ៉េ $\mathbf{A} \in \mathbb{R}^{n \times n}$ ដែលមាន Eigenvalues $\lambda_1, \dots, \lambda_n$៖
* **ផលបូកលើអង្កត់ទ្រូងមេ (Trace)៖** $\text{Tr}(\mathbf{A}) = \sum_{i=1}^{n} A_{i,i} = \sum_{i=1}^{n} \lambda_i$
* **ដេទែមីណង់ (Determinant)៖** $\det(\mathbf{A}) = \prod_{i=1}^{n} \lambda_i$ *(ដូច្នេះ $\mathbf{A}$ ជាម៉ាទ្រីស Singular លុះត្រាតែមានយ៉ាងហោចណាស់មួយ $\lambda_i = 0$)*។

---

### ២.២ ការបំបែកម៉ាទ្រីស Eigendecomposition និងទ្រឹស្ដីបទស្ប៉ិចត្រាល់ (Spectral Theorem)

ប្រសិនបើម៉ាទ្រីសការ៉េ $\mathbf{A} \in \mathbb{R}^{n \times n}$ មាន Eigenvectors ដែលឯករាជ្យលីនែអ៊ែរចំនួន $n$ គេអាចផ្គុំវាជាម៉ាទ្រីស $\mathbf{P} = [\mathbf{v}_1, \mathbf{v}_2, \dots, \mathbf{v}_n]$ និងម៉ាទ្រីសអង្កត់ទ្រូង $\mathbf{\Lambda} = \text{diag}(\lambda_1, \lambda_2, \dots, \lambda_n)$ ដើម្បីសរសេរជា៖

$$\mathbf{A} = \mathbf{P}\mathbf{\Lambda}\mathbf{P}^{-1}$$

#### ករណីពិសេសដ៏សំខាន់បំផុតក្នុង ML៖ ទ្រឹស្ដីបទស្ប៉ិចត្រាល់ (Spectral Theorem)
ប្រសិនបើ $\mathbf{A}$ ជា **ម៉ាទ្រីសស៊ីមេទ្រីពិត** ($\mathbf{A} = \mathbf{A}^T$ ឧទាហរណ៍៖ Covariance Matrix ឬ Hessian Matrix) នោះ៖
1. គ្រប់ Eigenvalues ទាំងអស់ជា **ចំនួនពិត** ($\lambda_i \in \mathbb{R}$)។
2. គ្រប់ Eigenvectors ដែលត្រូវនឹង Eigenvalues ខុសគ្នា **កែងគ្នា** ហើយយើងតែងតែអាចរកបានមូលដ្ឋានអ័រតូណម៉ាល់ $\mathbf{Q}$ ($\mathbf{Q}^T\mathbf{Q} = \mathbf{I} \implies \mathbf{Q}^{-1} = \mathbf{Q}^T$)។

ដូច្នេះ ម៉ាទ្រីសស៊ីមេទ្រីគ្រប់ប្រភេទអាចបំបែកបានជា៖

$$\mathbf{A} = \mathbf{Q}\mathbf{\Lambda}\mathbf{Q}^T = \sum_{i=1}^{n} \lambda_i \mathbf{q}_i \mathbf{q}_i^T$$

* **ការបែងចែកភាពកំណត់ (Definiteness) នៃម៉ាទ្រីសស៊ីមេទ្រី៖**
  * **Positive Definite ($\mathbf{A} \succ 0$)៖** គ្រប់ $\lambda_i > 0$ (ធានាថាអនុគមន៍កំហុសប៉ោងដាច់ខាត ឬ Local Minimum)។
  * **Positive Semi-Definite ($\mathbf{A} \succeq 0$)៖** គ្រប់ $\lambda_i \ge 0$ (លក្ខណៈជានិច្ចនៃ Covariance Matrix និង $\mathbf{X}^T\mathbf{X}$)។

---

### ២.៣ ការបំបែកតម្លៃសាំងហ្គុយលែ (Singular Value Decomposition — SVD)

ដែនកំណត់ដ៏ធំនៃ Eigendecomposition គឺវាអនុវត្តបានតែលើ **ម៉ាទ្រីសការ៉េ** ($n \times n$) ប៉ុណ្ណោះ។ ប៉ុន្តែក្នុងការពិត តារាងទិន្នន័យ (Dataset), រូបភាព ឬម៉ាទ្រីសពិន្ទុអ្នកប្រើប្រាស់ ភាគច្រើនជា **ម៉ាទ្រីសចតុកោណ** $\mathbf{A} \in \mathbb{R}^{m \times n}$ ($m \neq n$)។

**SVD** គឺជាទ្រឹស្ដីបទដ៏មានឥទ្ធិពលបំផុតក្នុងពិជគណិតលីនែអ៊ែរ ដែលធានាថា **គ្រប់ម៉ាទ្រីសពិត $\mathbf{A} \in \mathbb{R}^{m \times n}$ ទាំងអស់** អាចបំបែកជាផលគុណនៃម៉ាទ្រីស $3$៖

$$\mathbf{A} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$$

| ម៉ាទ្រីស | ទ្រង់ទ្រាយ (Full SVD) | ទ្រង់ទ្រាយ (Reduced SVD, $r = \min(m, n)$) | អត្ថន័យ និងលក្ខណៈសម្បត្តិ |
| :--- | :---: | :---: | :--- |
| **$\mathbf{U}$** | $m \times m$ | $m \times r$ | ម៉ាទ្រីសអ័រតូណម៉ាល់ ($\mathbf{U}^T\mathbf{U} = \mathbf{I}$) ផ្ទុក **Left Singular Vectors** (ជា Eigenvectors នៃ $\mathbf{A}\mathbf{A}^T$) |
| **$\mathbf{\Sigma}$** | $m \times n$ | $r \times r$ | ម៉ាទ្រីសអង្កត់ទ្រូង ផ្ទុក **Singular Values** ($\sigma_1 \ge \sigma_2 \ge \dots \ge \sigma_r \ge 0$) ដែល $\sigma_i = \sqrt{\lambda_i(\mathbf{A}^T\mathbf{A})}$ |
| **$\mathbf{V}^T$** | $n \times n$ | $r \times n$ | Transpose នៃម៉ាទ្រីសអ័រតូណម៉ាល់ ($\mathbf{V}^T\mathbf{V} = \mathbf{I}$) ផ្ទុក **Right Singular Vectors** (ជា Eigenvectors នៃ $\mathbf{A}^T\mathbf{A}$) |

#### អត្ថន័យធរណីមាត្រនៃ SVD
ការគុណវ៉ិចទ័រ $\mathbf{x}$ ជាមួយម៉ាទ្រីស $\mathbf{A} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$ អាចបំបែកជា $3$ ជំហានធរណីមាត្រដ៏សាមញ្ញ៖
1. **បង្វិល (Rotate / Reflect)** ក្នុងលំហដើមដោយម៉ាទ្រីសអ័រតូកូណាល់ $\mathbf{V}^T$។
2. **ពង្រីក ឬបង្រួម (Scale)** តាមអ័ក្សកូអរដោនេនីមួយៗដោយកត្តា Singular Values $\mathbf{\Sigma}$។
3. **បង្វិល (Rotate / Reflect)** ម្តងទៀតក្នុងលំហទិន្នផលដោយម៉ាទ្រីសអ័រតូកូណាល់ $\mathbf{U}$។

---

### ២.៤ Low-Rank Approximation និងការប្រើប្រាស់ផ្ទាល់ក្នុង AI ទំនើប

SVD អនុញ្ញាតឱ្យសរសេរម៉ាទ្រីស $\mathbf{A}$ ដែលមានរ៉ង់ $r$ ជាផលបូកនៃម៉ាទ្រីសរ៉ង់ $1$ ចំនួន $r$ តម្រៀបតាមសារៈសំខាន់ពីធំទៅតូច ($\sigma_1 \ge \sigma_2 \ge \dots \ge \sigma_r > 0$)៖

$$\mathbf{A} = \sum_{i=1}^{r} \sigma_i \mathbf{u}_i \mathbf{v}_i^T$$

តាម **ទ្រឹស្ដីបទ Eckart-Young-Mirsky** ប្រសិនបើយើងរក្សាទុកតែ Singular Values កំពូលទាំង $k$ ($k < r$) នោះម៉ាទ្រីសប្រហាក់ប្រហែល៖

$$\mathbf{A}_k = \mathbf{U}_k \mathbf{\Sigma}_k \mathbf{V}_k^T = \sum_{i=1}^{k} \sigma_i \mathbf{u}_i \mathbf{v}_i^T$$

គឺជា **ម៉ាទ្រីសរ៉ង់ $k$ ដ៏ល្អបំផុត (Optimal Rank-$k$ Approximation)** ដែលធ្វើឱ្យកំហុស Frobenius Norm $\|\mathbf{A} - \mathbf{A}_k\|_F$ តូចបំផុតក្នុងចំណោមគ្រប់ម៉ាទ្រីសរ៉ង់ $k$ ទាំងអស់។ ភាគរយនៃថាមពលព័ត៌មាន (Explained Variance / Energy) ដែលរក្សាបានគឺ៖

$$\text{Retained Energy}(k) = \frac{\sum_{i=1}^{k} \sigma_i^2}{\sum_{i=1}^{r} \sigma_i^2}$$

#### ការប្រើប្រាស់ស្នូលក្នុង Machine Learning និង Deep Learning
1. **ការកាត់បន្ថយវិមាត្រ (PCA)៖** អនុវត្ត SVD លើម៉ាទ្រីសទិន្នន័យដែលដកមធ្យមភាគរួច ($\tilde{\mathbf{X}} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$) ដើម្បីទាញយកអ័ក្សសំខាន់ៗ ($\mathbf{V}_k$) ដោយមិនបាច់គណនា Covariance Matrix ដោយផ្ទាល់ (មានស្ថិរភាពតួលេខខ្ពស់ជាង)។
2. **ការបង្រួមរូបភាព និងកាត់បន្ថយសំឡេងរំខាន (Compression & Denoising)៖** Singular Values ធំៗផ្ទុករចនាសម្ព័ន្ធគោលនៃរូបភាព ចំណែក Singular Values តូចៗជិតសូន្យភាគច្រើនជាសំឡេងរំខាន (Noise)។
3. **ប្រព័ន្ធណែនាំ (Recommendation Systems)៖** បំបែកម៉ាទ្រីសពិន្ទុ User-Item ទៅជាលំហកត្តាលាក់កំបាំង (Latent Factors) តាមរយៈ Truncated SVD។
4. **ការ Fine-Tune ម៉ូដែល LLMs ជាមួយ LoRA (Low-Rank Adaptation)៖** ជំនួសឱ្យការហ្វឹកហាត់ម៉ាទ្រីសទម្ងន់ធំ $\Delta \mathbf{W} \in \mathbb{R}^{d \times d}$ ដោយផ្ទាល់ បច្ចេកទេស LoRA បំបែកវាជាផលគុណម៉ាទ្រីសរ៉ង់ទាបពីរ $\Delta \mathbf{W} = \mathbf{B}\mathbf{A}$ ដែល $\mathbf{B} \in \mathbb{R}^{d \times r}$ និង $\mathbf{A} \in \mathbb{R}^{r \times d}$ ($r \ll d$) ជួយសន្សំអង្គចងចាំ GPU (VRAM) បានជាង $99\%$។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនា Eigenvalues និង Eigenvectors ជាមួយ NumPy (`eig` ធៀបនឹង `eigh`)

*ស្តង់ដារវិស្វកម្ម៖* សម្រាប់ម៉ាទ្រីសទូទៅប្រើ `np.linalg.eig` ប៉ុន្តែសម្រាប់ **ម៉ាទ្រីសស៊ីមេទ្រី** ($\mathbf{A} = \mathbf{A}^T$) ត្រូវប្រើ `np.linalg.eigh` ជានិច្ច ព្រោះវាលឿនជាង តម្រៀប Eigenvalues ពីតូចទៅធំ និងធានាថាលទ្ធផលជាចំនួនពិតជានិច្ចដោយគ្មានផ្នែកនិម្មិត (`+0j`)។

```python
import numpy as np

# ម៉ាទ្រីសស៊ីមេទ្រី 3x3 (ឧទាហរណ៍៖ Covariance Matrix)
A = np.array([
    [4.0, 2.0, 0.5],
    [2.0, 3.0, 1.0],
    [0.5, 1.0, 2.0]
])

# 1. គណនា Eigenvalues និង Eigenvectors សម្រាប់ម៉ាទ្រីសស៊ីមេទ្រី
eigenvalues, eigenvectors = np.linalg.eigh(A)

# តម្រៀបពីធំទៅតូច (ស្តង់ដារសម្រាប់ PCA)
idx = np.argsort(eigenvalues)[::-1]
eigenvalues = eigenvalues[idx]
eigenvectors = eigenvectors[:, idx]

print("Eigenvalues (Descending):", np.round(eigenvalues, 4))
print("Eigenvectors (ជួរឈរនីមួយៗជា Eigenvector):\n", np.round(eigenvectors, 4))

# 2. ផ្ទៀងផ្ទាត់និយមន័យ A @ v == lambda * v សម្រាប់ Eigenvector ទី 1
v0, lam0 = eigenvectors[:, 0], eigenvalues[0]
print("\nVerify A @ v0 == lam0 * v0:", np.allclose(A @ v0, lam0 * v0))

# 3. ផ្ទៀងផ្ទាត់ Trace, Determinant និង Spectral Decomposition A = Q @ Lambda @ Q^T
print("Verify Trace == sum(eigs) :", np.isclose(np.trace(A), np.sum(eigenvalues)))
print("Verify Det == prod(eigs)  :", np.isclose(np.linalg.det(A), np.prod(eigenvalues)))

A_reconstructed = eigenvectors @ np.diag(eigenvalues) @ eigenvectors.T
print("Verify A == Q Lambda Q^T  :", np.allclose(A, A_reconstructed))
```

### ៣.២ ការអនុវត្ត Reduced SVD និង Low-Rank Approximation ក្នុង NumPy

```python
import numpy as np

# បង្កើតម៉ាទ្រីសទិន្នន័យទំហំ 120x80 ដែលមានរចនាសម្ព័ន្ធ Rank-5 បូកនឹង Noise បន្តិច
rng = np.random.default_rng(42)
A_clean = rng.standard_normal((120, 5)) @ rng.standard_normal((5, 80))
A = A_clean + 0.1 * rng.standard_normal((120, 80))

# អនុវត្ត Reduced SVD (full_matrices=False ជួយសន្សំ RAM យ៉ាងច្រើន)
U, S, Vt = np.linalg.svd(A, full_matrices=False)
print(f"Shapes -> A: {A.shape} | U: {U.shape} | S: {S.shape} | Vt: {Vt.shape}")
print("Top 10 Singular Values:", np.round(S[:10], 2))

# សាកល្បងបង្រួមម៉ាទ្រីសសម្រាប់តម្លៃ k ផ្សេងៗគ្នា
total_energy = np.sum(S ** 2)
orig_params = A.size

print("\n--- ការប្រៀបធៀបការបង្រួមម៉ាទ្រីស Low-Rank Approximation ---")
for k in [1, 3, 5, 10, 20]:
    # បង្កើតម៉ាទ្រីសប្រហាក់ប្រហែល A_k = U_k @ diag(S_k) @ Vt_k
    A_k = (U[:, :k] * S[:k]) @ Vt[:k, :]

    rel_error = np.linalg.norm(A - A_k, ord="fro") / np.linalg.norm(A, ord="fro")
    energy_kept = np.sum(S[:k] ** 2) / total_energy
    comp_params = U[:, :k].size + k + Vt[:k, :].size
    savings = (1.0 - comp_params / orig_params) * 100

    print(
        f"k={k:2d} | Retained Energy: {energy_kept*100:6.2f}% | "
        f"Frobenius Error: {rel_error*100:5.2f}% | Memory Saved: {savings:5.1f}%"
    )
```

### ៣.៣ ការបង្កើត PCA ពីសូន្យដោយប្រើ SVD និងការអនុវត្ត SVD ក្នុង PyTorch

```python
import torch

# 1. ការអនុវត្ត PCA (កាត់បន្ថយពី 10 វិមាត្រ មកត្រឹម 2 វិមាត្រ) ដោយប្រើ PyTorch SVD
torch.manual_seed(42)
X = torch.randn(200, 10)  # 200 គំរូ, 10 Features

# ជំហានទី 1៖ ដកមធ្យមភាគចេញពីជួរឈរនីមួយៗ (Mean Centering)
X_centered = X - X.mean(dim=0, keepdim=True)

# ជំហានទី 2៖ អនុវត្ត Reduced SVD លើ X_centered
U, S, Vh = torch.linalg.svd(X_centered, full_matrices=False)

# ជំហានទី 3៖ ទម្លាក់ចំណោលទិន្នន័យលើ Principal Components កំពូលទាំង k = 2
k = 2
principal_axes = Vh[:k, :].T          # Shape: (10, 2)
X_pca = X_centered @ principal_axes   # Shape: (200, 2)

explained_variance_ratio = (S ** 2) / torch.sum(S ** 2)
print(f"Original X Shape : {X.shape} -> PCA Reduced Shape: {X_pca.shape}")
print(f"Top-{k} Explained Variance Ratio: {[round(v, 4) for v in explained_variance_ratio[:k].tolist()]}")

# 2. ការផ្ទៀងផ្ទាត់ថា Moore-Penrose Pseudoinverse ត្រូវបានគណនាតាម SVD: A^+ = V @ Sigma^+ @ U^T
A_rect = torch.randn(5, 3)
U_r, S_r, Vh_r = torch.linalg.svd(A_rect, full_matrices=False)
pinv_from_svd = Vh_r.T @ torch.diag(1.0 / S_r) @ U_r.T
pinv_torch = torch.linalg.pinv(A_rect)
print("Pseudoinverse from SVD matches torch.linalg.pinv:", torch.allclose(pinv_from_svd, pinv_torch, atol=1e-5))
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Eigenvectors ($\mathbf{v}$)** គឺជាទិសដៅគោលដែលម៉ាទ្រីសការ៉េ $\mathbf{A}$ មិនធ្វើឱ្យបង្វិលទិសដៅ ($\mathbf{A}\mathbf{v} = \lambda\mathbf{v}$) ហើយ **Eigenvalues ($\lambda$)** វាស់កម្រិតពង្រីក ឬបង្រួមតាមទិសដៅនោះ។
* តាម **ទ្រឹស្ដីបទស្ប៉ិចត្រាល់** គ្រប់ម៉ាទ្រីសស៊ីមេទ្រីពិត ($\mathbf{A} = \mathbf{A}^T$) អាចបំបែកជា $\mathbf{A} = \mathbf{Q}\mathbf{\Lambda}\mathbf{Q}^T$ ដែលមាន Eigenvalues ពិត និង Eigenvectors កែងគ្នាទាំងអស់ (ប្រើ `eigh` ក្នុង NumPy/PyTorch)។
* **Singular Value Decomposition (SVD)** ($\mathbf{A} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$) ពង្រីកគំនិតនៃការបំបែកម៉ាទ្រីសទៅលើ **គ្រប់ម៉ាទ្រីសចតុកោណ $m \times n$ ទាំងអស់** ដោយ Singular Values ត្រូវបានតម្រៀបពីធំទៅតូច។
* **Low-Rank Approximation** តាមរយៈ Truncated SVD គឺជាគ្រឹះគណិតវិទ្យានៃ **PCA**, **ការបង្រួមរូបភាព**, **ប្រព័ន្ធណែនាំ** និងបច្ចេកទេស **LoRA** សម្រាប់ Fine-tune ម៉ូដែល LLMs ទំនើប។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវ Eigenvalues និង Eigenvectors នៃម៉ាទ្រីស៖
   $$\mathbf{A} = \begin{bmatrix} 3 & 1 \\ 0 & 2 \end{bmatrix}$$
2. ហេតុអ្វីបានជាម៉ាទ្រីសស៊ីមេទ្រី ($\mathbf{A} = \mathbf{A}^T$) មានសារៈសំខាន់ខ្លាំងក្នុង Machine Learning ហើយហេតុអ្វីបានជាវិស្វករ AI ត្រូវប្រើ `np.linalg.eigh` ជំនួសឱ្យ `np.linalg.eig` សម្រាប់ម៉ាទ្រីសស៊ីមេទ្រី?
3. ចូរស្រាយបញ្ជាក់តាមពិជគណិតពីទំនាក់ទំនងរវាង **Singular Values ($\sigma_i$)** នៃម៉ាទ្រីស $\mathbf{A} \in \mathbb{R}^{m \times n}$ និង **Eigenvalues ($\lambda_i$)** នៃម៉ាទ្រីសការ៉េស៊ីមេទ្រី $\mathbf{A}^T\mathbf{A}$។
4. នៅក្នុងម៉ូដែល LLM មួយ ម៉ាទ្រីសទម្ងន់ Attention មួយមានទំហំ $\mathbf{W} \in \mathbb{R}^{4096 \times 4096}$។ ប្រសិនបើយើងប្រើបច្ចេកទេស **LoRA** ដើម្បីជំនួសការកែប្រែ $\Delta \mathbf{W}$ ដោយផលគុណម៉ាទ្រីសរ៉ង់ទាប $\mathbf{B}\mathbf{A}$ ដែលមានរ៉ង់ $r = 16$ តើចំនួនប៉ារ៉ាម៉ែត្រដែលត្រូវហ្វឹកហាត់ថយចុះប៉ុន្មានភាគរយបើធៀបនឹងការហ្វឹកហាត់ពេញលេញ (Full Fine-Tuning)?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១៖** និស្សិតម្នាក់ប្រើ `np.linalg.svd` ដើម្បីបំបែកម៉ាទ្រីស `A` ទំហំ `(4, 3)` រួចព្យាយាមគុណម៉ាទ្រីសទាំង $3$ ចូលគ្នាវិញ ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import numpy as np

A = np.random.randn(4, 3)
U, S, Vt = np.linalg.svd(A, full_matrices=False)

A_rec = U @ S @ Vt
# ValueError: matmul: Input operand 1 has a mismatch in its core dimension 0
```

* **សំណួរ៖**
  1. តើ `S` ដែលត្រឡប់មកពី `np.linalg.svd` មានទ្រង់ទ្រាយ (Shape) យ៉ាងដូចម្តេច? ហេតុអ្វីបានជា `U @ S @ Vt` លោត `ValueError`?
  2. ចូរបង្ហាញវិធីកែសម្រួលចំនួន $2$ (វិធីប្រើ `np.diag` និងវិធីប្រើ Broadcasting ដែលលឿនជាង)។

**ករណីទី ២៖** និស្សិតម្នាក់ទាញយក Eigenvector ទី $1$ ចេញពីលទ្ធផល `eigenvalues, eigenvectors = np.linalg.eigh(A)` ដោយសរសេរ `v0 = eigenvectors[0]` ប៉ុន្តែនៅពេលផ្ទៀងផ្ទាត់ `A @ v0 == eigenvalues[0] * v0` លទ្ធផលបែរជា `False`៖

```python
import numpy as np

A = np.array([[4.0, 2.0], [2.0, 3.0]])
vals, vecs = np.linalg.eigh(A)
v0 = vecs[0]  # កំហុសនៅត្រង់នេះ!
print(np.allclose(A @ v0, vals[0] * v0))  # False!
```

* **សំណួរ៖** ហេតុអ្វីបានជាការផ្ទៀងផ្ទាត់ចេញ `False`? តើ Eigenvectors ក្នុង NumPy/PyTorch ត្រូវបានរៀបចំតាម **ជួរដេក** ឬ **ជួរឈរ**? ចូរកែបន្ទាត់ `v0 = ...` ឱ្យត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការផ្ទៀងផ្ទាត់ទំនាក់ទំនង SVD និង Eigendecomposition)៖**
   * បង្កើតម៉ាទ្រីសចៃដន្យ `A` ទំហំ `(6, 4)` ក្នុង NumPy។
   * គណនា Singular Values `S` នៃ `A` ដោយប្រើ `np.linalg.svd`។
   * គណនា Eigenvalues នៃ `A.T @ A` ដោយប្រើ `np.linalg.eigh` រួចតម្រៀបពីធំទៅតូច និងដកឫសការ៉េ។
   * ផ្ទៀងផ្ទាត់ដោយ `np.allclose` ថា Singular Values នៃ `A` ស្មើនឹងឫសការ៉េនៃ Eigenvalues នៃ `A.T @ A` បេះបិទ។
2. **លំហាត់ទី ២ (ការបង្រួមរូបភាពសប្បនិម្មិតដោយ SVD និងការកំណត់រ៉ង់ $k$ ស្វ័យប្រវត្តិ)៖**
   * បង្កើតម៉ាទ្រីសរូបភាព Grayscale សប្បនិម្មិតទំហំ $200 \times 200$ ដោយប្រើអនុគមន៍រលកស៊ីនុស $I(x, y) = \sin(x)\cos(y) + 0.5\sin(2x + y)$ បូកសំឡេងរំខានតូចមួយ (`0.05 * noise`)។
   * សរសេរអនុគមន៍ `find_optimal_k(S: np.ndarray, target_energy: float = 0.99) -> int` ដែលរកចំនួន Singular Values តិចបំផុត $k$ ដើម្បីរក្សាថាមពលព័ត៌មានយ៉ាងតិច $99\%$។
   * បង្កើតរូបភាពឡើងវិញ $\mathbf{A}_k$ រួចបង្ហាញតម្លៃ $k$ ល្អបំផុត ភាគរយសន្សំអង្គចងចាំ និងកំហុស Frobenius Norm។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ដោះស្រាយសមីការលក្ខណៈ៖
   $$\det(\mathbf{A} - \lambda\mathbf{I}) = \det\begin{bmatrix} 3 - \lambda & 1 \\ 0 & 2 - \lambda \end{bmatrix} = (3 - \lambda)(2 - \lambda) = 0 \implies \lambda_1 = 3, \; \lambda_2 = 2$$
   * ចំពោះ $\lambda_1 = 3$៖ $\begin{bmatrix} 0 & 1 \\ 0 & -1 \end{bmatrix}\begin{bmatrix} v_1 \\ v_2 \end{bmatrix} = \mathbf{0} \implies v_2 = 0 \implies \mathbf{v}_1 = \begin{bmatrix} 1 \\ 0 \end{bmatrix}$។
   * ចំពោះ $\lambda_2 = 2$៖ $\begin{bmatrix} 1 & 1 \\ 0 & 0 \end{bmatrix}\begin{bmatrix} v_1 \\ v_2 \end{bmatrix} = \mathbf{0} \implies v_1 = -v_2 \implies \mathbf{v}_2 = \begin{bmatrix} 1 \\ -1 \end{bmatrix}$ (ឬទម្រង់ណម៉ាល់ $\frac{1}{\sqrt{2}}\begin{bmatrix} 1 \\ -1 \end{bmatrix}$)។
2. ម៉ាទ្រីសស៊ីមេទ្រីមានលក្ខណៈធានាតាម Spectral Theorem ថាគ្រប់ Eigenvalues សុទ្ធតែជាចំនួនពិត និង Eigenvectors កែងគ្នា (Orthonormal) ដែលចាំបាច់សម្រាប់ PCA និងការវិភាគ Hessian។ ការប្រើ `np.linalg.eigh` ទាញយកប្រយោជន៍ពីភាពស៊ីមេទ្រីដើម្បីគណនាលឿនជាង `eig` ជៀសវាងកំហុសតួលេខកុំផ្លិច (`+0j`) និងតម្រៀប Eigenvalues តាមលំដាប់ស្រាប់។
3. ការស្រាយបញ្ជាក់៖ ជំនួស $\mathbf{A} = \mathbf{U}\mathbf{\Sigma}\mathbf{V}^T$ ទៅក្នុង $\mathbf{A}^T\mathbf{A}$ ដោយប្រើលក្ខណៈអ័រតូកូណាល់ $\mathbf{U}^T\mathbf{U} = \mathbf{I}$៖
   $$\mathbf{A}^T\mathbf{A} = (\mathbf{U}\mathbf{\Sigma}\mathbf{V}^T)^T (\mathbf{U}\mathbf{\Sigma}\mathbf{V}^T) = \mathbf{V}\mathbf{\Sigma}^T(\mathbf{U}^T\mathbf{U})\mathbf{\Sigma}\mathbf{V}^T = \mathbf{V}(\mathbf{\Sigma}^T\mathbf{\Sigma})\mathbf{V}^T$$
   នេះគឺជាទម្រង់ Eigendecomposition នៃ $\mathbf{A}^T\mathbf{A}$ ដែលជួរឈរនៃ $\mathbf{V}$ ជា Eigenvectors ហើយធាតុលើអង្កត់ទ្រូងមេនៃ $\mathbf{\Sigma}^T\mathbf{\Sigma}$ គឺ $\lambda_i = \sigma_i^2 \implies \sigma_i = \sqrt{\lambda_i}$។
4. ការគណនាប៉ារ៉ាម៉ែត្រ LoRA៖
   * Full Fine-Tuning៖ $4096 \times 4096 = 16,777,216$ ប៉ារ៉ាម៉ែត្រ។
   * LoRA ($r = 16$)៖ $\mathbf{B} \in \mathbb{R}^{4096 \times 16}$ និង $\mathbf{A} \in \mathbb{R}^{16 \times 4096}$ មានសរុប $(4096 \times 16) + (16 \times 4096) = 131,072$ ប៉ារ៉ាម៉ែត្រ។
   * ភាគរយដែលសន្សំបាន៖ $\left(1 - \frac{131,072}{16,777,216}\right) \times 100\% \approx 99.22\%$ (ប្រើប៉ារ៉ាម៉ែត្រតែ $0.78\%$ ប៉ុណ្ណោះ)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** `np.linalg.svd` ត្រឡប់ `S` ជា **$1\text{D}$ Vector** ទំហំ `(3,)` មិនមែនជា $2\text{D}$ Diagonal Matrix `(3, 3)` ទេ ដូច្នេះ `U @ S` ផ្តល់ $1\text{D}$ Vector `(4,)` ដែលមិនអាចគុណនឹង `Vt` `(3, 3)` បានឡើយ។
   * វិធីទី ១៖ `A_rec = U @ np.diag(S) @ Vt`
   * វិធីទី ២ (លឿន និងសន្សំ RAM ជាង)៖ `A_rec = (U * S) @ Vt`
2. **ករណីទី ២៖** ក្នុង NumPy និង PyTorch ម៉ាទ្រីស `vecs` រក្សាទុក Eigenvectors តាម **ជួរឈរ (Columns)** មិនមែនជួរដេកទេ។ ដូច្នេះ `vecs[0]` យកជួរដេកទី $0$ ដែលខុស។ កូដកែសម្រួល៖ `v0 = vecs[:, 0]`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np

# ដំណោះស្រាយលំហាត់ទី ១៖ ផ្ទៀងផ្ទាត់ទំនាក់ទំនង SVD និង Eigendecomposition
rng = np.random.default_rng(42)
A = rng.standard_normal((6, 4))

_, S_svd, _ = np.linalg.svd(A, full_matrices=False)
eigvals_AtA = np.linalg.eigvalsh(A.T @ A)[::-1]  # តម្រៀបពីធំទៅតូច
S_from_eig = np.sqrt(np.maximum(eigvals_AtA, 0.0))

print("--- Lab 1: SVD vs Eigendecomposition of A^T A ---")
print("Singular Values (SVD)      :", np.round(S_svd, 6))
print("Sqrt(Eigenvalues of A^T A) :", np.round(S_from_eig, 6))
print("Exact Match                :", np.allclose(S_svd, S_from_eig))

# ដំណោះស្រាយលំហាត់ទី ២៖ ការបង្រួមរូបភាពសប្បនិម្មិតដោយ SVD
def find_optimal_k(S: np.ndarray, target_energy: float = 0.99) -> int:
    cumulative_energy = np.cumsum(S ** 2) / np.sum(S ** 2)
    return int(np.searchsorted(cumulative_energy, target_energy) + 1)

grid = np.linspace(0, 4 * np.pi, 200)
X, Y = np.meshgrid(grid, grid)
img = np.sin(X) * np.cos(Y) + 0.5 * np.sin(2 * X + Y) + 0.05 * rng.standard_normal((200, 200))

U, S, Vt = np.linalg.svd(img, full_matrices=False)
k_opt = find_optimal_k(S, target_energy=0.99)
img_compressed = (U[:, :k_opt] * S[:k_opt]) @ Vt[:k_opt, :]

rel_err = np.linalg.norm(img - img_compressed, ord="fro") / np.linalg.norm(img, ord="fro")
mem_saved = (1.0 - (U[:, :k_opt].size + k_opt + Vt[:k_opt, :].size) / img.size) * 100

print("\n--- Lab 2: Image Compression with Optimal Rank-k ---")
print(f"Optimal Rank k (99% Energy): {k_opt} (out of {len(S)})")
print(f"Frobenius Relative Error   : {rel_err * 100:.2f}%")
print(f"Memory Saved               : {mem_saved:.2f}%")
```