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

### មេរៀនទី ១.២៖ ប្រមាណវិធីម៉ាទ្រីស ផលគុណស្កាលែ និងចម្ងាយវ៉ិចទ័រ (Matrix Operations, Dot Product, Norms, and Cosine Similarity)

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **អនុវត្តប្រមាណវិធីម៉ាទ្រីសស្នូល** រួមមាន ការបូក-ដក ការគុណតាមធាតុ (**Hadamard Product**) និងការគុណម៉ាទ្រីស (**Matrix Multiplication**) ព្រមទាំងផ្ទៀងផ្ទាត់លក្ខខណ្ឌវិមាត្រ (Dimensional Compatibility) និងយន្តការ Broadcasting បានយ៉ាងត្រឹមត្រូវ។
2. **ពន្យល់ពីអត្ថន័យពិជគណិត និងធរណីមាត្រ** នៃ **ផលគុណស្កាលែ (Dot Product)** និងតួនាទីស្នូលរបស់វាក្នុងការគណនានៃស្រទាប់ Neural Networks និងយន្តការ Attention ក្នុងម៉ូដែល Transformers។
3. **គណនា និងប្រៀបធៀបណមវ៉ិចទ័រ ($L_1, L_2, L_\infty$ Norms)**, ចម្ងាយវ៉ិចទ័រ (**Manhattan, Euclidean Distance**) និង **ភាពស្រដៀងគ្នាកូស៊ីនុស (Cosine Similarity)** ដើម្បីវាស់វែងភាពដូចគ្នានៃទិន្នន័យក្នុងប្រព័ន្ធ AI និង RAG។
4. **សរសេរកូដ Python បែប Vectorized** ដោយប្រើ **NumPy** និង **PyTorch** ដើម្បីបង្កើនល្បឿនគណនា និងកសាងប្រព័ន្ធស្វែងរកភាពស្រដៀងគ្នានៃឯកសារខ្នាតតូច (Mini Vector Search Engine)។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

ប្រសិនបើតង់ស័រ (មេរៀនទី ១.១) គឺជា "នាម" ដែលផ្ទុកទិន្នន័យក្នុងប្រព័ន្ធ AI នោះប្រមាណវិធីម៉ាទ្រីស និងវ៉ិចទ័រ គឺជា "កិរិយាសព្ទ" ដែលបំប្លែងទិន្នន័យទាំងនោះឱ្យក្លាយជាការព្យាករណ៍ និងការសម្រេចចិត្ត។ គ្រប់ម៉ូដែល AI ទំនើប—ចាប់ពី Linear Regression រហូតដល់ Large Language Models (LLMs)—ដំណើរការដោយផ្អែកលើការគណនាផលគុណម៉ាទ្រីស និងការវាស់ចម្ងាយវ៉ិចទ័ររាប់ពាន់លានដងក្នុងមួយវិនាទី។

### ២.១ ប្រមាណវិធីម៉ាទ្រីស (Matrix Operations)

#### ១. ការបូក និងដកម៉ាទ្រីស (Matrix Addition & Subtraction)
អាចអនុវត្តបានលុះត្រាតែម៉ាទ្រីសទាំងពីរមានទ្រង់ទ្រាយ (Shape) ដូចគ្នាបេះបិទ ($\mathbf{A}, \mathbf{B} \in \mathbb{R}^{m \times n}$)។ ប្រមាណវិធីត្រូវធ្វើឡើងតាមធាតុនៅទីតាំងដូចគ្នា៖

$$(\mathbf{A} \pm \mathbf{B})_{i,j} = A_{i,j} \pm B_{i,j}$$

#### ២. ការគុណស្កាលែ និងផលគុណតាមធាតុ (Scalar & Hadamard Product)
* **ការគុណស្កាលែ ($c \in \mathbb{R}$)៖** គុណគ្រប់ធាតុទាំងអស់នៃម៉ាទ្រីស $\mathbf{A}$ ជាមួយចំនួនថេរ $c$ ពោលគឺ $(c\mathbf{A})_{i,j} = c \cdot A_{i,j}$។
* **ផលគុណតាមធាតុ (Hadamard Product / Element-wise Multiplication)៖** តាងដោយសញ្ញា $\odot$ ដែលទាមទារឱ្យ $\mathbf{A}$ និង $\mathbf{B}$ មានទំហំស្មើគ្នា $(m \times n)$៖

$$(\mathbf{A} \odot \mathbf{B})_{i,j} = A_{i,j} \cdot B_{i,j}$$

* **ការប្រើប្រាស់ក្នុង AI៖** ប្រើក្នុងស្រទាប់ Dropout Mask, Attention Masking និងយន្តការ Gates (Forget/Input/Output Gates) ក្នុងបណ្តាញ LSTM និង GRU។

#### ៣. ផលគុណម៉ាទ្រីស (Matrix Multiplication)
ជាប្រមាណវិធីដ៏សំខាន់បំផុតក្នុង Deep Learning។ ដើម្បីគណនាផលគុណ $\mathbf{C} = \mathbf{A}\mathbf{B}$ បាន **ចំនួនជួរឈរនៃម៉ាទ្រីសទី ១ ($\mathbf{A}$) ត្រូវតែស្មើនឹងចំនួនជួរដេកនៃម៉ាទ្រីសទី ២ ($\mathbf{B}$)**។

ប្រសិនបើ $\mathbf{A} \in \mathbb{R}^{m \times k}$ និង $\mathbf{B} \in \mathbb{R}^{k \times n}$ នោះម៉ាទ្រីសលទ្ធផល $\mathbf{C} \in \mathbb{R}^{m \times n}$ កំណត់ដោយ៖

$$C_{i,j} = \sum_{p=1}^{k} A_{i,p} B_{p,j}$$

```text
   ម៉ាទ្រីស A          ម៉ាទ្រីស B          លទ្ធផល C
   (m x k)     @      (k x n)     =      (m x n)
        ^              ^
        |____ត្រូវស្មើគ្នា____|
```

* **លក្ខណៈសម្បត្តិពិជគណិតសំខាន់ៗ៖**
  * **គ្មានលក្ខណៈត្រឡប់ (Non-Commutative)៖** ជាទូទៅ $\mathbf{A}\mathbf{B} \neq \mathbf{B}\mathbf{A}$ (ជួនកាល $\mathbf{B}\mathbf{A}$ មិនអាចគណនាបានផង)។
  * **លក្ខណៈផ្ដុំ (Associative)៖** $(\mathbf{A}\mathbf{B})\mathbf{C} = \mathbf{A}(\mathbf{B}\mathbf{C})$។
  * **លក្ខណៈបំបែក (Distributive)៖** $\mathbf{A}(\mathbf{B} + \mathbf{C}) = \mathbf{A}\mathbf{B} + \mathbf{A}\mathbf{C}$។
  * **លក្ខណៈ Transpose នៃផលគុណ៖** $(\mathbf{A}\mathbf{B})^T = \mathbf{B}^T \mathbf{A}^T$ *(ត្រូវប្រយ័ត្នការប្តូរលំដាប់)*។

---

### ២.២ ផលគុណស្កាលែ (Dot Product / Inner Product)

សម្រាប់វ៉ិចទ័រពីរ $\mathbf{u}, \mathbf{v} \in \mathbb{R}^n$ ដែលមានប្រវែងស្មើគ្នា **ផលគុណស្កាលែ** បង្រួមវ៉ិចទ័រទាំងពីរឱ្យចេញជាចំនួនស្កាលែតែមួយគត់៖

$$\mathbf{u} \cdot \mathbf{v} = \mathbf{u}^T \mathbf{v} = \sum_{i=1}^{n} u_i v_i = \|\mathbf{u}\|_2 \|\mathbf{v}\|_2 \cos\theta$$

ដែល $\theta \in [0^\circ, 180^\circ]$ ជាមុំរវាងវ៉ិចទ័រ $\mathbf{u}$ និង $\mathbf{v}$។

* **អត្ថន័យធរណីមាត្រ៖**
  * បើ $\mathbf{u} \cdot \mathbf{v} > 0$៖ វ៉ិចទ័រទាំងពីរចង្អុលទៅទិសដៅស្របគ្នាខ្លះ ($\theta < 90^\circ$)។
  * បើ $\mathbf{u} \cdot \mathbf{v} = 0$៖ វ៉ិចទ័រទាំងពីរ **កែងគ្នា (Orthogonal)** ($\theta = 90^\circ$)។
  * បើ $\mathbf{u} \cdot \mathbf{v} < 0$៖ វ៉ិចទ័រទាំងពីរមានទិសដៅផ្ទុយគ្នា ($\theta > 90^\circ$)។
* **តួនាទីស្នូលក្នុង AI៖**
  * ក្នុងណឺរ៉ូននីមួយៗនៃ Neural Network ការគណនាផលបូកទម្ងន់ (Weighted Sum) គឺជាផលគុណស្កាលែ៖ $z = \mathbf{w}^T \mathbf{x} + b$។
  * ក្នុងស្ថាបត្យកម្ម **Transformer (LLMs)** យន្តការ Scaled Dot-Product Attention គណនាទំនាក់ទំនងរវាងពាក្យតាមរយៈផលគុណស្កាលែនៃម៉ាទ្រីស Query និង Key៖ $\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}}$។

---

### ២.៣ ណមវ៉ិចទ័រ និងចម្ងាយ (Vector Norms & Distance Metrics)

**ណម (Norm)** គឺជាអនុគមន៍គណិតវិទ្យាដែលវាស់វែង "ប្រវែង" ឬ "ទំហំ" នៃវ៉ិចទ័រមួយ (តម្លៃតែងតែ $\ge 0$ ហើយស្មើ $0$ លុះត្រាតែវ៉ិចទ័រនោះជាវ៉ិចទ័រសូន្យ)។ ទម្រង់ទូទៅនៃ **$L_p$ Norm** (ចំពោះ $p \ge 1$) កំណត់ដោយ៖

$$\|\mathbf{x}\|_p = \left( \sum_{i=1}^{n} |x_i|^p \right)^{1/p}$$

| ប្រភេទ Norm | រូបមន្តគណិតវិទ្យា | ចម្ងាយរវាង $\mathbf{u}$ និង $\mathbf{v}$ | ការប្រើប្រាស់សំខាន់ក្នុង ML / AI |
| :--- | :--- | :--- | :--- |
| **$L_1$ Norm (Manhattan)** | $\|\mathbf{x}\|_1 = \sum_{i=1}^{n} |x_i|$ | $d_1(\mathbf{u}, \mathbf{v}) = \|\mathbf{u} - \mathbf{v}\|_1$ | Lasso Regularization (បង្កើត Sparse Weights), MAE Loss |
| **$L_2$ Norm (Euclidean)** | $\|\mathbf{x}\|_2 = \sqrt{\sum_{i=1}^{n} x_i^2}$ | $d_2(\mathbf{u}, \mathbf{v}) = \|\mathbf{u} - \mathbf{v}\|_2$ | Ridge Regularization, K-Means, KNN, MSE Loss |
| **$L_\infty$ Norm (Max Norm)** | $\|\mathbf{x}\|_\infty = \max_{1 \le i \le n} |x_i|$ | $d_\infty(\mathbf{u}, \mathbf{v}) = \max_i |u_i - v_i|$ | Adversarial Attacks (FGSM/PGD), ការគ្រប់គ្រងកំហុសអតិបរមា |

* **ណមម៉ាទ្រីស (Frobenius Norm)៖** សម្រាប់ម៉ាទ្រីស $\mathbf{A} \in \mathbb{R}^{m \times n}$ ណមដែលប្រើញឹកញាប់បំផុតគឺ Frobenius Norm ដែលជាការពង្រីកនៃ $L_2$ Norm៖
  $$\|\mathbf{A}\|_F = \sqrt{\sum_{i=1}^{m} \sum_{j=1}^{n} A_{i,j}^2}$$

---

### ២.៤ ភាពស្រដៀងគ្នាកូស៊ីនុស (Cosine Similarity & Cosine Distance)

នៅក្នុងប្រព័ន្ធដំណើរការភាសាធម្មជាតិ (NLP), Vector Databases (ដូចជា Chroma, FAISS, Qdrant) និងប្រព័ន្ធ **RAG (Retrieval-Augmented Generation)** ឯកសារអត្ថបទត្រូវបានបំប្លែងជាវ៉ិចទ័រ (Embeddings)។ ប្រសិនបើយើងប្រើចម្ងាយ Euclidean អត្ថបទវែង និងអត្ថបទខ្លីដែលនិយាយអំពីប្រធានបទដូចគ្នាបេះបិទអាចមានចម្ងាយឆ្ងាយពីគ្នាដោយសារទំហំវ៉ិចទ័រខុសគ្នា។

ដើម្បីដោះស្រាយបញ្ហានេះ គេប្រើ **Cosine Similarity** ដែលវាស់តែ **មុំ (ទិសដៅ)** រវាងវ៉ិចទ័រទាំងពីរដោយមិនខ្វល់ពីប្រវែងវ៉ិចទ័រ៖

$$\text{Cosine Similarity}(\mathbf{u}, \mathbf{v}) = \cos\theta = \frac{\mathbf{u} \cdot \mathbf{v}}{\|\mathbf{u}\|_2 \|\mathbf{v}\|_2}$$

* **ដែនតម្លៃ៖** ស្ថិតនៅចន្លោះ $[-1, +1]$៖
  * **$+1$ ($\theta = 0^\circ$)៖** ទិសដៅដូចគ្នាទាំងស្រុង (អត្ថន័យស្រដៀងគ្នាបំផុត)។
  * **$0$ ($\theta = 90^\circ$)៖** កែងគ្នា (គ្មានទំនាក់ទំនងអត្ថន័យនឹងគ្នា)។
  * **$-1$ ($\theta = 180^\circ$)៖** ទិសដៅផ្ទុយគ្នាទាំងស្រុង (អត្ថន័យផ្ទុយគ្នា)។
* **ចម្ងាយកូស៊ីនុស (Cosine Distance)៖** កំណត់ដោយ $d_{\cos}(\mathbf{u}, \mathbf{v}) = 1 - \text{Cosine Similarity}(\mathbf{u}, \mathbf{v}) \in [0, 2]$។
* **ល្បិចបង្កើនល្បឿនក្នុង Vector Databases៖** ប្រសិនបើវ៉ិចទ័រទាំងអស់ត្រូវបានធ្វើ **$L_2$ Normalization** ជាមុន ($\hat{\mathbf{u}} = \frac{\mathbf{u}}{\|\mathbf{u}\|_2}$ ដើម្បីឱ្យ $\|\hat{\mathbf{u}}\|_2 = 1$) នោះ **Cosine Similarity ស្មើនឹងផលគុណស្កាលែធម្មតា** ($\hat{\mathbf{u}} \cdot \hat{\mathbf{v}}$) ដែលជួយឱ្យការស្វែងរកក្នុងឯកសាររាប់លានមានល្បឿនលឿនបំផុត។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ប្រមាណវិធីម៉ាទ្រីស ផលគុណស្កាលែ និង Broadcasting ជាមួយ NumPy

```python
import numpy as np

A = np.array([[1, 2],
              [3, 4]], dtype=np.float32)
B = np.array([[5, 6],
              [7, 8]], dtype=np.float32)

# 1. ការបូក និងផលគុណតាមធាតុ (Hadamard Product: ប្រើសញ្ញា *)
add_AB = A + B
hadamard_AB = A * B

# 2. ផលគុណម៉ាទ្រីស (Matrix Multiplication: ប្រើសញ្ញា @ ឬ np.matmul)
matmul_AB = A @ B
matmul_BA = B @ A  # ផ្ទៀងផ្ទាត់ថា A @ B != B @ A

# 3. ផលគុណស្កាលែនៃវ៉ិចទ័រ (Dot Product)
u = np.array([2.0, 3.0, -1.0])
v = np.array([1.0, -2.0, 4.0])
dot_uv = np.dot(u, v)

# 4. ការអនុវត្ត Linear Layer (Z = X @ W^T + b) ដោយប្រើ Broadcasting
X = np.random.randn(4, 3)      # Batch = 4 គំរូ, Features = 3
W = np.random.randn(2, 3)      # 2 Output Neurons, 3 Input Features
b = np.array([0.1, -0.2])      # Bias shape (2,) -> Broadcast ទៅ (4, 2)
Z = X @ W.T + b

print("Hadamard (A * B):\n", hadamard_AB)
print("Matrix Multiplication (A @ B):\n", matmul_AB)
print("Is A @ B == B @ A?:", np.allclose(matmul_AB, matmul_BA))
print(f"Dot Product (u . v): {dot_uv}")
print(f"Linear Layer Output Z Shape: {Z.shape}")
```

### ៣.២ ការគណនា Norms និងប្រៀបធៀប Euclidean Distance ធៀបនឹង Cosine Similarity

ឧទាហរណ៍ខាងក្រោមបង្ហាញពីការក្លែងធ្វើប្រព័ន្ធស្វែងរកឯកសារ (Mini RAG Simulation) ដោយប្រៀបធៀបសំណួរ (`query`) ជាមួយឯកសារ $3$ ក្នុងមូលដ្ឋានទិន្នន័យ៖

```python
import numpy as np
import torch
import torch.nn.functional as F

# ឧបមាថាជា Vector Embeddings នៃសំណួរអ្នកប្រើប្រាស់ និងឯកសារ 3 ក្នុងប្រព័ន្ធ
query = np.array([0.8, 0.6, 0.0], dtype=np.float32)
docs = {
    "Doc_A (AI)":      np.array([0.78, 0.62, 0.05], dtype=np.float32),
    "Doc_B (Cooking)": np.array([0.05, 0.10, 0.99], dtype=np.float32),
    "Doc_C (ML Long)": np.array([4.00, 3.00, 0.00], dtype=np.float32)  # ទិសដៅដូច query តែប្រវែងធំជាង 5 ដង
}

# 1. គណនា L1, L2 និង L-infinity Norms នៃវ៉ិចទ័រ query
l1_norm = np.linalg.norm(query, ord=1)
l2_norm = np.linalg.norm(query, ord=2)
linf_norm = np.linalg.norm(query, ord=np.inf)
print(f"Query Norms -> L1: {l1_norm:.4f} | L2: {l2_norm:.4f} | L_inf: {linf_norm:.4f}\n")

# 2. ប្រៀបធៀប Euclidean Distance vs Cosine Similarity
for name, vec in docs.items():
    euclid_dist = np.linalg.norm(query - vec, ord=2)
    cos_sim = np.dot(query, vec) / (np.linalg.norm(query) * np.linalg.norm(vec))
    print(f"{name:16} | Euclidean Dist: {euclid_dist:.4f} | Cosine Sim: {cos_sim:.4f}")

# 3. ការគណនា Cosine Similarity ដោយផ្ទាល់ក្នុង PyTorch (ស្តង់ដារ Deep Learning)
t_query = torch.tensor(query).unsqueeze(0)          # Shape: (1, 3)
t_docs = torch.tensor(np.stack(list(docs.values()))) # Shape: (3, 3)
torch_cos_sims = F.cosine_similarity(t_query, t_docs, dim=1)
print("\nPyTorch Batch Cosine Similarities:", [round(s, 4) for s in torch_cos_sims.tolist()])
```

* **ការសង្កេតដ៏សំខាន់ពីលទ្ធផល៖** `Doc_C (ML Long)` មាន Euclidean Distance ឆ្ងាយពី `query` ($4.0000$) ប៉ុន្តែមាន Cosine Similarity ស្មើ **$1.0000$ ពេញ** ព្រោះវាមានទិសដៅដូចគ្នាទាំងស្រុង។ នេះជាមូលហេតុដែលប្រព័ន្ធ Vector Search និង AI Agents និយមប្រើ Cosine Similarity។

### ៣.៣ ការប្រៀបធៀបល្បឿន៖ Python Loop ធៀបនឹង Matrix Vectorization

```python
import time
import numpy as np

# បង្កើតម៉ាទ្រីស Embeddings នៃឯកសារ 100,000 ឯកសារ (វិមាត្រ 128) និងសំណួរ 1
rng = np.random.default_rng(42)
D = rng.standard_normal((100_000, 128)).astype(np.float32)
q = rng.standard_normal(128).astype(np.float32)

# វិធីទី ១៖ ប្រើ Python for-loop (យឺត)
t0 = time.perf_counter()
scores_loop = np.empty(len(D), dtype=np.float32)
q_norm = np.linalg.norm(q)
for i in range(len(D)):
    scores_loop[i] = np.dot(D[i], q) / (np.linalg.norm(D[i]) * q_norm)
t_loop = time.perf_counter() - t0

# វិធីទី ២៖ ប្រើ Vectorized Matrix Operation (លឿនជាងរាប់សិបដង)
t0 = time.perf_counter()
D_norms = np.linalg.norm(D, axis=1)
scores_vec = (D @ q) / (D_norms * np.linalg.norm(q))
t_vec = time.perf_counter() - t0

print(f"Python Loop Time : {t_loop*1000:.2f} ms")
print(f"Vectorized Time  : {t_vec*1000:.2f} ms (លឿនជាង {t_loop / t_vec:.1f} ដង)")
print(f"Results Identical: {np.allclose(scores_loop, scores_vec, atol=1e-5)}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* ត្រូវបែងចែកឱ្យដាច់រវាង **ផលគុណតាមធាតុ (`*` ឬ $\odot$)** និង **ផលគុណម៉ាទ្រីស (`@`)**។ ផលគុណម៉ាទ្រីសទាមទារឱ្យវិមាត្រខាងក្នុងស្មើគ្នា $(m \times k) \cdot (k \times n) \to (m \times n)$ និង **គ្មានលក្ខណៈត្រឡប់** ($\mathbf{A}\mathbf{B} \neq \mathbf{B}\mathbf{A}$)។
* **Dot Product ($\mathbf{u} \cdot \mathbf{v}$)** ជាមូលដ្ឋាននៃការគណនាក្នុងស្រទាប់ Linear Layers និងយន្តការ Attention នៃម៉ូដែល Transformers ហើយវាប្រាប់ពីមុំទិសដៅរវាងវ៉ិចទ័រពីរ។
* **$L_1$ និង $L_2$ Norms** ប្រើសម្រាប់វាស់ទំហំវ៉ិចទ័រ ចម្ងាយ និងទប់ស្កាត់ Overfitting (Regularization) ចំណែក **Cosine Similarity** ជាស្តង់ដារសម្រាប់វាស់ភាពស្រដៀងគ្នានៃ Embeddings ក្នុង Vector Databases និងប្រព័ន្ធ RAG។
* ក្នុងការសរសេរកូដ AI ត្រូវជៀសវាងការប្រើ Python `for` loop ហើយជំនួសដោយ **Matrix Vectorization** ដើម្បីទាញយកល្បឿនអតិបរមាពី CPU/GPU។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ប្រសិនបើម៉ាទ្រីស $\mathbf{A}$ មានទំហំ $(4 \times 5)$, $\mathbf{B}$ មានទំហំ $(5 \times 3)$ និង $\mathbf{C}$ មានទំហំ $(3 \times 4)$៖
   * ក) តើផលគុណ $\mathbf{A}\mathbf{B}\mathbf{C}$ អាចគណនាបានដែរឬទេ? បើបាន តើម៉ាទ្រីសលទ្ធផលមានទំហំប៉ុន្មាន?
   * ខ) តើផលគុណ $\mathbf{B}\mathbf{A}$ អាចគណនាបានដែរឬទេ? ពន្យល់មូលហេតុ។
2. គណនាដោយដៃនូវ $L_1$ Norm, $L_2$ Norm និង $L_\infty$ Norm នៃវ៉ិចទ័រ $\mathbf{x} = [3, -4, 0, 12]^T$។
3. ឱ្យវ៉ិចទ័រ $\mathbf{u} = [1, 2, -1]^T$ និង $\mathbf{v} = [2, -1, 0]^T$។ ចូរគណនាផលគុណស្កាលែ $\mathbf{u} \cdot \mathbf{v}$ និងតម្លៃ $\text{Cosine Similarity}(\mathbf{u}, \mathbf{v})$ រួចបញ្ជាក់ថាតើវ៉ិចទ័រទាំងពីរកែងគ្នាដែរឬទេ?
4. ហេតុអ្វីបានជាការប្រើ **Cosine Similarity** មានប្រសិទ្ធភាពជាង **Euclidean Distance** នៅពេលប្រៀបធៀបឯកសារអត្ថបទពីរដែលមានប្រវែងខុសគ្នាឆ្ងាយ ប៉ុន្តែនិយាយអំពីប្រធានបទតែមួយ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១៖** និស្សិតម្នាក់ចង់គណនាលទ្ធផលនៃស្រទាប់ Linear Layer ($\mathbf{Z} = \mathbf{X}\mathbf{W}^T + \mathbf{b}$) ដែលមានទិន្នន័យបញ្ចូល `X` (Batch size = $16$, Features = $10$) និងម៉ាទ្រីសទម្ងន់ `W` (Output units = $5$, Input features = $10$) ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import numpy as np

X = np.random.randn(16, 10)
W = np.random.randn(5, 10)
b = np.zeros((1, 5))

Z = X @ W + b
# ValueError: matmul: Input operand 1 has a mismatch in its core dimension 0
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដនេះលោត `ValueError`? ចូរកែសម្រួលបន្ទាត់ `Z = ...` ឱ្យដំណើរការត្រឹមត្រូវដោយមិនបាច់ប្តូរការបង្កើតម៉ាទ្រីស `W`។

**ករណីទី ២៖** និស្សិតម្នាក់សរសេរអនុគមន៍គណនា Cosine Similarity ប៉ុន្តែនៅពេលបញ្ចូលវ៉ិចទ័រសូន្យ (`[0, 0, 0]`) កម្មវិធីលោតតម្លៃ `nan` (Not a Number)៖

```python
import numpy as np

def cosine_sim(u, v):
    return np.dot(u, v) / (np.linalg.norm(u) * np.linalg.norm(v))

print(cosine_sim(np.array([1.0, 2.0, 0.0]), np.array([0.0, 0.0, 0.0])))  # nan
```

* **សំណួរ៖** ហេតុអ្វីបានជាចេញ `nan` ហើយតើត្រូវបន្ថែមយន្តការការពារ ($\epsilon = 10^{-8}$) យ៉ាងដូចម្តេចដើម្បីឱ្យអនុគមន៍មានស្ថិរភាពតួលេខ (Numerical Stability)?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការផ្ទៀងផ្ទាត់លក្ខណៈកែង — Orthogonality Check)៖**
   * សរសេរអនុគមន៍ Python ឈ្មោះ `is_orthogonal(u: np.ndarray, v: np.ndarray, tol: float = 1e-9) -> bool` ដែលត្រឡប់ `True` ប្រសិនបើវ៉ិចទ័រទាំងពីរកែងគ្នា និង `False` បើមិនកែងគ្នា។
   * សាកល្បងលើគូវ៉ិចទ័រ `[1, 0, -1]` ជាមួយ `[1, 5, 1]` និង `[1, 2, 3]` ជាមួយ `[4, 5, 6]`។
2. **លំហាត់ទី ២ (ការកសាងប្រព័ន្ធស្វែងរកវ៉ិចទ័រខ្នាតតូច — Mini Vector Search Engine)៖**
   * បង្កើតម៉ាទ្រីស `D` ទំហំ `(500, 128)` តំណាងឱ្យ Embeddings នៃឯកសារចំនួន $500$ និងវ៉ិចទ័រ `q` ទំហំ `(128,)` តំណាងឱ្យសំណួរ។
   * សរសេរអនុគមន៍ `search_top_k(D, q, k=3)` ដោយប្រើ **Matrix Vectorization** (មិនប្រើ `for` loop) ដើម្បីគណនា Cosine Similarity រវាង `q` និងឯកសារទាំង $500$ ក្នុងពេលតែមួយ រួចត្រឡប់លេខសន្ទស្សន៍ (Indices) និងពិន្ទុនៃឯកសារកំពូលទាំង `k` (Top-3) តម្រៀបពីខ្ពស់ទៅទាប។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **ក)** អាចគណនាបាន៖ $(\mathbf{A}_{4 \times 5} \mathbf{B}_{5 \times 3}) \to (4 \times 3)$ រួចគុណនឹង $\mathbf{C}_{3 \times 4} \to$ លទ្ធផលមានទំហំ **$(4 \times 4)$**។
   **ខ)** មិនអាចគណនាបានទេ ព្រោះ $\mathbf{B}$ មាន $3$ ជួរឈរ ចំណែក $\mathbf{A}$ មាន $4$ ជួរដេក ($3 \neq 4$)។
2. សម្រាប់ $\mathbf{x} = [3, -4, 0, 12]^T$៖
   * $\|\mathbf{x}\|_1 = |3| + |-4| + |0| + |12| = 19$
   * $\|\mathbf{x}\|_2 = \sqrt{3^2 + (-4)^2 + 0^2 + 12^2} = \sqrt{9 + 16 + 0 + 144} = \sqrt{169} = 13$
   * $\|\mathbf{x}\|_\infty = \max(|3|, |-4|, |0|, |12|) = 12$
3. $\mathbf{u} \cdot \mathbf{v} = (1)(2) + (2)(-1) + (-1)(0) = 2 - 2 + 0 = 0$។ ដូច្នេះ $\text{Cosine Similarity}(\mathbf{u}, \mathbf{v}) = 0$ ដែលបញ្ជាក់ថាវ៉ិចទ័រទាំងពីរ **កែងគ្នា (Orthogonal)**។
4. ដោយសារអត្ថបទវែងមានចំនួនពាក្យច្រើនជាង (ធ្វើឱ្យប្រវែង $L_2$ Norm នៃវ៉ិចទ័រធំជាង) Euclidean Distance នឹងផ្តល់ចម្ងាយឆ្ងាយទោះប្រធានបទដូចគ្នាក៏ដោយ។ ចំណែក Cosine Similarity ធ្វើណម៉ាល់ប្រវែងចោល ដោយវាស់តែមុំទិសដៅរវាងវ៉ិចទ័រទាំងពីរ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. `X` មានទំហំ `(16, 10)` និង `W` មានទំហំ `(5, 10)` ដែលវិមាត្រខាងក្នុងមិនស្មើគ្នា ($10 \neq 5$)។ កូដកែសម្រួល៖ `Z = X @ W.T + b` (ដោយ `W.T` មានទំហំ `(10, 5)` ផ្តល់ `Z` ទំហំ `(16, 5)`)។
2. ណមនៃវ៉ិចទ័រសូន្យស្មើ $0$ បណ្តាលឱ្យមានការចែក $0 / 0$ ដែលផ្តល់ `nan`។ ដំណោះស្រាយគឺបូកតម្លៃតូចបំផុត `eps = 1e-8` លើភាគបែង៖
   `return np.dot(u, v) / (np.linalg.norm(u) * np.linalg.norm(v) + 1e-8)`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np

# ដំណោះស្រាយលំហាត់ទី ១៖ Orthogonality Check
def is_orthogonal(u: np.ndarray, v: np.ndarray, tol: float = 1e-9) -> bool:
    return bool(np.abs(np.dot(u, v)) < tol)

print("Pair 1 Orthogonal:", is_orthogonal(np.array([1, 0, -1]), np.array([1, 5, 1])))  # True
print("Pair 2 Orthogonal:", is_orthogonal(np.array([1, 2, 3]), np.array([4, 5, 6])))   # False

# ដំណោះស្រាយលំហាត់ទី ២៖ Mini Vector Search Engine (Vectorized)
def search_top_k(D: np.ndarray, q: np.ndarray, k: int = 3, eps: float = 1e-8) -> list[tuple[int, float]]:
    D_norms = np.linalg.norm(D, axis=1)
    q_norm = np.linalg.norm(q)
    similarities = (D @ q) / (D_norms * q_norm + eps)

    # តម្រៀបសន្ទស្សន៍ពីពិន្ទុខ្ពស់ទៅទាប និងយកតែ k ធាតុដំបូង
    top_indices = np.argsort(similarities)[::-1][:k]
    return [(int(idx), float(similarities[idx])) for idx in top_indices]

rng = np.random.default_rng(42)
D_docs = rng.standard_normal((500, 128))
q_vec = rng.standard_normal(128)

top_results = search_top_k(D_docs, q_vec, k=3)
print("\nTop-3 Most Similar Documents:")
for rank, (doc_idx, score) in enumerate(top_results, start=1):
    print(f"  Rank {rank}: Doc #{doc_idx:3d} | Cosine Similarity = {score:.4f}")
```