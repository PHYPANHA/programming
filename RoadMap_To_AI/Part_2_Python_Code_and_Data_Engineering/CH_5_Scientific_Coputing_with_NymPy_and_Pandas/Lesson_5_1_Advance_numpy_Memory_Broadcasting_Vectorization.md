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

# ផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ (១០០ ម៉ោង)
## ជំពូកទី ៥៖ ការរៀបចំ និងវិស្វកម្មទិន្នន័យជាមួយ NumPy, Pandas និង Polars (៣៥ ម៉ោង)

### មេរៀនទី ៥.១៖ ការគណនាវិទ្យាសាស្ត្រកម្រិតខ្ពស់ជាមួយ NumPy៖ Memory Layout, Broadcasting, Vectorization និង Advanced Indexing
*(High-Performance Scientific Computing with NumPy: Memory Layout, Broadcasting, Vectorization, and Advanced Indexing)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **NumPy** (`ndarray`, `ufuncs`, `einsum`, `argpartition`, `sliding_window_view`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីរចនាសម្ព័ន្ធអង្គចងចាំផ្ទៃក្នុងនៃ `np.ndarray`** (Contiguous Memory, `dtype`, `strides`, C-order ធៀបនឹង Fortran-order) និងបែងចែកឱ្យដាច់រវាង **View (Zero-Copy)** និង **Copy** ដើម្បីការពារកំហុសកែប្រែទិន្នន័យដោយអចេតនា និងការពារការអស់ RAM (OOM)។
2. **អនុវត្តវិធាន Broadcasting ទាំង ៣ យ៉ាងស្ទាត់ជំនាញ** ដើម្បីសរសេរប្រមាណវិធីលើតង់ស័រដែលមានទ្រង់ទ្រាយខុសគ្នាដោយគ្មាន `for` loop និងជៀសវាងកំហុស Accidental Broadcasting (ដូចជា `(N, 1) + (N,) -> (N, N)`)។
3. **សរសេរកូដបែប Vectorized ប្រកបដោយប្រសិទ្ធភាពខ្ពស់** ដោយប្រើ Universal Functions (`ufuncs`), Aggregations (`axis`, `keepdims=True`), **`np.einsum`** (Einstein Summation) និង **`np.argpartition`** ($O(n)$ Top-$k$ Selection)។
4. **ប្រើប្រាស់ Advanced Indexing** (Boolean Masking, Fancy Indexing, `np.where`, `np.select`) ដើម្បីសម្អាត ចម្រាញ់ និងបម្លែងទិន្នន័យខ្នាតធំសម្រាប់បំពង់ Machine Learning និង AI Agents។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

**NumPy (Numerical Python)** គឺជាគ្រឹះនៃប្រព័ន្ធអេកូឡូស៊ីវិទ្យាសាស្ត្រទិន្នន័យ និង AI ទាំងមូល (Pandas, SciPy, Scikit-Learn, Matplotlib និង PyTorch សុទ្ធតែប្រើគំរូស្ថាបត្យកម្ម និង API ស្រដៀង NumPy)។ នៅក្នុងជំពូកទី ១–៣ យើងបានប្រើ NumPy សម្រាប់គណិតវិទ្យាមូលដ្ឋាន។ នៅក្នុងមេរៀននេះ យើងនឹងសិក្សាជ្រៅទៅក្នុង **វិស្វកម្មអង្គចងចាំ និងការបង្កើនល្បឿនកម្រិតខ្ពស់** ដើម្បីឱ្យកូដដំណើរការលឿនជាង Python ធម្មតាពី **$50$ ដល់ $100+$ ដង**។

---

### ២.១ រចនាសម្ព័ន្ធអង្គចងចាំផ្ទៃក្នុងនៃ `ndarray` (Memory Layout, Strides & View vs. Copy)

#### ១. ហេតុអ្វីបានជា NumPy លឿនជាង Python `list` រាប់សិបដង?
* **Python `list` (Array of Pointers)៖** ធាតុនីមួយៗក្នុង `list` គឺជា Python Object ពេញលេញ (ផ្ទុក Type Header, Reference Count, Value) ដែលរាយប៉ាយគ្រប់ទីកន្លែងក្នុង RAM។ រៀងរាល់ជុំ Loop, Python ត្រូវធ្វើ Type Checking ឡើងវិញ និងដេញតាម Pointers (បង្ក CPU Cache Misses)។
* **NumPy `ndarray` (Contiguous Typed Buffer)៖** ផ្ទុកទិន្នន័យប្រភេទតែមួយ (`dtype` ឧ. `float32` = $4\text{ bytes}$) តម្រៀប **ជាប់គ្នាជាប្លុកតែមួយក្នុង RAM**។ ប្រមាណវិធីត្រូវបានអនុវត្តក្នុងភាសា C/Fortran ដោយគ្មាន GIL និងប្រើប្រាស់ពាក្យបញ្ជា **SIMD (Single Instruction, Multiple Data — AVX2/AVX-512)** ដែលគណនាតួលេខ $8$–$16$ ខ្ទង់ព្រមគ្នាក្នុង $1$ CPU Cycle!

```text
Python list:  [ ptr0 | ptr1 | ptr2 ]  ---> រាយប៉ាយក្នុង RAM: [PyFloat 1.0] ... [PyFloat 2.0] ... [PyFloat 3.0]
NumPy array:  [ 1.0 (4B) | 2.0 (4B) | 3.0 (4B) ]  ---> ជាប់គ្នាប្លុកតែមួយ (CPU L1/L2 Cache Friendly + SIMD)
```

#### ២. Strides និងលំដាប់អង្គចងចាំ (C-Order vs. Fortran-Order)
នៅក្នុងអង្គចងចាំកុំព្យូទ័រ (RAM) ទិន្នន័យទាំងអស់គឺជាបន្ទាត់ $1\text{D}$។ ដើម្បីតំណាងម៉ាទ្រីស $2\text{D}$ ឬតង់ស័រ $N\text{D}$, NumPy រក្សាទុក **Metadata តូចមួយ** ដែលមាន `shape`, `dtype` និង **`strides`** (ចំនួន Bytes ដែលត្រូវលោតដើម្បីទៅធាតុបន្ទាប់តាមអ័ក្សនីមួយៗ)។

ឧទាហរណ៍៖ ម៉ាទ្រីស `float64` ($8\text{ bytes}$ ក្នុង ១ ធាតុ) ទំហំ $(3, 4)$ ក្នុង **C-Order (Row-Major — លំនាំដើមរបស់ NumPy/PyTorch)**៖
* ដើម្បីរំកិលទៅជួរឈរបន្ទាប់ (axis 1)៖ លោត $8\text{ bytes}$។
* ដើម្បីរំកិលទៅជួរដេកបន្ទាប់ (axis 0)៖ លោត $4 \times 8 = 32\text{ bytes}$។
* ដូច្នេះ `strides = (32, 8)` ហើយអាសយដ្ឋាននៃធាតុ `A[i, j]` គឺ $\text{base} + 32i + 8j$។ *(ចំណែក **Fortran-Order / Column-Major** រក្សាតាមជួរឈរ)*។

#### ៣. View (Zero-Copy) ធៀបនឹង Copy — ចំណុចគ្រោះថ្នាក់បំផុតក្នុង NumPy
ដោយសារ NumPy ប្រើ `strides` ប្រមាណវិធីជាច្រើនមិនចាំបាច់ចម្លងទិន្នន័យថ្មីក្នុង RAM ទេ ពោលគឺវាគ្រាន់តែបង្កើត **View** ថ្មីដែលចង្អុលទៅប្លុក RAM ដដែល (ចំណាយពេល $O(1)$ និង RAM $0\text{ bytes}$)៖

| ប្រមាណវិធី (Operation) | ត្រឡប់ **View** ឬ **Copy**? | ផលប៉ះពាល់លើអង្គចងចាំ និងទិន្នន័យដើម |
| :--- | :---: | :--- |
| **Basic Slicing** (`a[1:5, ::2]`) | **View** | កែប្រែលើ Slice នឹង **កែប្រែ `a` ដើមដែរ!** |
| **Transpose / Reshape** (`a.T`, `a.reshape(...)` ពេល Contiguous) | **View** | គ្រាន់តែប្តូរ `shape` និង `strides` ($O(1)$) |
| **Ravel (`a.ravel()`)** vs **Flatten (`a.flatten()`)** | `ravel` $\to$ **View** (បើអាច) / `flatten` $\to$ **Copy** | `ravel()` លឿនជាង និងសន្សំ RAM ជាង `flatten()` |
| **Boolean Masking** (`a[a > 0]`) | **Copy** | បង្កើត Array ថ្មីក្នុង RAM (កែប្រែមិនប៉ះពាល់ `a`) |
| **Fancy Indexing** (`a[[0, 2, 5]]`) | **Copy** | បង្កើត Array ថ្មីក្នុង RAM ជានិច្ច |

*(វិធីពិនិត្យច្បាស់លាស់ក្នុងកូដ៖ ប្រើ **`np.shares_memory(a, b)`**)*។

---

### ២.២ វិធាន Broadcasting (Zero-Copy Virtual Expansion)

**Broadcasting** អនុញ្ញាតឱ្យ NumPy ធ្វើប្រមាណវិធីតាមធាតុ (Element-wise `+`, `-`, `*`, `/`) រវាង Arrays ពីរដែលមានទ្រង់ទ្រាយ (Shape) ខុសគ្នា **ដោយមិនបង្កើតច្បាប់ចម្លងទិន្នន័យក្នុង RAM ឡើយ** (វាកំណត់ `stride = 0` លើអ័ក្សដែលត្រូវពង្រីក)។

#### វិធានផ្លូវការទាំង ៣ នៃ Broadcasting
1. **វិធានទី ១ (Left-Padding with 1s)៖** ប្រសិនបើ Arrays ទាំងពីរមានចំនួនវិមាត្រ (`ndim`) ខុសគ្នា ត្រូវបន្ថែមលេខ `1` នៅ **ខាងឆ្វេង** នៃ Shape ដែលខ្លីជាង រហូតដល់មាន `ndim` ស្មើគ្នា។
2. **វិធានទី ២ (Right-to-Left Compatibility)៖** ប្រៀបធៀបទំហំតាមអ័ក្សនីមួយៗពីស្តាំទៅឆ្វេង។ អ័ក្សពីរត្រូវគ្នា (Compatible) លុះត្រាតែ៖ **(ក) ទំហំស្មើគ្នា** ឬ **(ខ) អ័ក្សណាមួយមានទំហំស្មើ `1`**។
3. **វិធានទី ៣ (Output Shape & Error)៖** ទំហំលទ្ធផលតាមអ័ក្សនីមួយៗគឺជា $\max(\text{dim}_A, \text{dim}_B)$។ ប្រសិនបើមានអ័ក្សណាមួយមិនស្មើគ្នា និងគ្មានអ័ក្សណាស្មើ `1` ទេ នោះនឹងលោត `ValueError: operands could not be broadcast together`។

```text
ឧទាហរណ៍ត្រឹមត្រូវ (Batch Normalization):     ឧទាហរណ៍គ្រោះថ្នាក់ (Accidental Outer Broadcast!):
  A (Batch, Features): (64, 128)                u (Column): (1000, 1)
  b (Features,)      : (    128) -> (1, 128)    v (1D Vec): (      1000) -> (1, 1000)
  Result A + b       : (64, 128)  [OK!]         Result u+v: (1000, 1000) [លោតជា 1,000,000 ធាតុ!]
```

---

### ២.៣ Vectorization, Aggregations (`keepdims`) និង Einstein Summation (`np.einsum`)

1. **`axis` និង `keepdims=True` ក្នុង Aggregations (`sum`, `mean`, `std`, `max`)៖**
   នៅពេលយើងគណនា `X.mean(axis=1)` លើម៉ាទ្រីសទំហំ `(N, D)` លទ្ធផលធម្មតាមានទ្រង់ទ្រាយ `(N,)` ដែល **មិនអាច** យកទៅដកពី `X` `(N, D)` ដោយផ្ទាល់បានទេ (លោត `ValueError`)។ ការដាក់ **`keepdims=True`** រក្សាទ្រង់ទ្រាយជា `(N, 1)` ដែលត្រៀមរួចស្រេចសម្រាប់ Broadcasting (`X - X.mean(axis=1, keepdims=True)`)!
2. **`np.einsum` (Einstein Summation Notation)៖**
   ជាឧបករណ៍ដ៏មានឥទ្ធិពលបំផុតក្នុង NumPy និង PyTorch (`torch.einsum`) សម្រាប់សរសេរប្រមាណវិធីតង់ស័រពហុវិមាត្រ (Batch Matrix Multiply, Attention Scores, Outer Product, Trace) ក្នុង $1$ បន្ទាត់ដ៏ច្បាស់លាស់ និងលឿនបំផុត៖
   * **Dot Product:** `np.einsum('i,i->', u, v)`
   * **Matrix Multiplication:** `np.einsum('ik,kj->ij', A, B)`
   * **Row-wise Dot Product:** `np.einsum('ij,ij->i', A, B)`
   * **Multi-Head Self-Attention ($\mathbf{Q}\mathbf{K}^T$ លើ 4D Tensor):**
     $$\text{Scores}_{b,h,i,j} = \sum_{d} Q_{b,h,i,d} K_{b,h,j,d} \quad \Longleftrightarrow \quad \texttt{np.einsum('bhid,bhjd->bhij', Q, K)}$$
   *(វិធានអាន `einsum`៖ អក្សរដែលលេចឡើងនៅខាងឆ្វេងតែ **បាត់នៅខាងស្តាំ `->`** ត្រូវបាន **បូកសរុប (Summed / Contracted)** ចោល)*។

---

### ២.៤ Advanced Indexing, Conditional Vectorization និង $O(n)$ Top-$k$ (`np.argpartition`)

1. **Boolean Masking (`arr[mask]`)៖** ចម្រាញ់ ឬកែប្រែធាតុតាមលក្ខខណ្ឌតក្កវិជ្ជា ដោយប្រើសញ្ញា Bitwise **`&` (AND)**, **`|` (OR)**, **`~` (NOT)** *(ត្រូវដាក់វង់ក្រចកជុំវិញលក្ខខណ្ឌនីមួយៗ ឧ. `(x > 0) & (x < 10)` ព្រោះហាមប្រើ `and`/`or` របស់ Python)*។
2. **`np.where(cond, x, y)` និង `np.select(conds, choices, default)`៖** ជំនួស `if/elif/else` ក្នុង `for` loop ដោយការគណនា Vectorized ពេញលេញ (ឧ. អនុវត្ត ReLU ឬការបែងចែកកម្រិតពិន្ទុ)។
3. **`np.argpartition(arr, k)` ($O(n)$ Top-$k$ Selection)៖**
   នៅពេលចង់រកធាតុធំបំផុត Top-$k$ ក្នុងចំណោម $10,000,000$ ធាតុ (ឧ. RAG Vector Search ឬ LLM Top-$k$ Sampling) ការប្រើ `np.argsort` ចំណាយ $O(n \log n)$ ព្រោះវាតម្រៀបធាតុទាំង $10$ លាន។ ផ្ទុយទៅវិញ `np.argpartition(arr, -k)[-k:]` ប្រើក្បួន Introselect ដើម្បីទាញយកសន្ទស្សន៍ Top-$k$ ក្នុងពេលត្រឹម **$O(n)$** ប៉ុណ្ណោះ រួចទើបតម្រៀបត្រឹម $k$ ធាតុនោះ ($O(k \log k)$)!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Memory Layout, Strides, View vs. Copy និង Speed Benchmark

```python
import time
import numpy as np

# ១. ពិនិត្យ Strides និងបែងចែក View vs Copy ដោយ np.shares_memory
A = np.arange(12, dtype=np.float64).reshape(3, 4)
print("=== ១. Strides & View vs Copy ===")
print(f"A shape: {A.shape} | dtype: {A.dtype} ({A.itemsize}B) | strides: {A.strides}")

slice_view = A[:, 1:3]         # Basic Slicing -> View!
fancy_copy = A[:, [1, 2]]      # Fancy Indexing -> Copy!
mask_copy = A[A > 5]           # Boolean Masking -> Copy!

print(f"Basic Slice shares memory with A : {np.shares_memory(A, slice_view)}")
print(f"Fancy Index shares memory with A : {np.shares_memory(A, fancy_copy)}")
print(f"Bool Mask   shares memory with A : {np.shares_memory(A, mask_copy)}")

# ការកែប្រែលើ View ប៉ះពាល់ទិន្នន័យដើម A ភ្លាមៗ!
slice_view[0, 0] = 999.0
print(f"A[0, 1] after mutating slice_view: {A[0, 1]} (ប្រយ័ត្ន Side Effect!)\n")

# ២. វាស់ល្បឿនប្រៀបធៀប Python Loop vs NumPy Vectorized (N = 2,000,000)
N = 2_000_000
py_x = list(range(N))
np_x = np.arange(N, dtype=np.float64)

t0 = time.perf_counter()
py_out = [val * 2.5 + 1.0 for val in py_x]
t_py = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
np_out = np_x * 2.5 + 1.0
t_np = (time.perf_counter() - t0) * 1000

print(f"=== ២. Speed Benchmark (N = {N:,} floats) ===")
print(f"Python List Comp : {t_py:7.2f} ms")
print(f"NumPy Vectorized : {t_np:7.2f} ms -> លឿនជាង {t_py / t_np:.1f} ដង!")
```

---

### ៣.២ Broadcasting ក្នុង AI៖ Pairwise Distance Matrix និង Numerical Stable Batch Softmax

```python
import numpy as np

# ១. គណនាម៉ាទ្រីសចម្ងាយ Euclidean រវាងគ្រប់គូចំណុចទាំងអស់ (K-Means / KNN) ដោយគ្មាន Loop
# X មានទំហំ (4, 3) -> ពង្រីកជា (4, 1, 3) និង (1, 4, 3) => លទ្ធផល diff មានទំហំ (4, 4, 3)
rng = np.random.default_rng(42)
X = rng.standard_normal((4, 3))

diff = X[:, np.newaxis, :] - X[np.newaxis, :, :]        # Shape: (4, 4, 3)
dist_matrix = np.sqrt(np.sum(diff ** 2, axis=-1))       # Shape: (4, 4)

print("=== ១. Vectorized Pairwise Euclidean Distance Matrix (4x4) ===")
print(np.round(dist_matrix, 3))

# ២. Batch Softmax ប្រកបដោយស្ថិរភាពតួលេខ ដោយប្រើ keepdims=True
def batch_softmax(logits: np.ndarray) -> np.ndarray:
    """គណនា Softmax តាមជួរដេកនីមួយៗនៃម៉ាទ្រីស (Batch, Classes) ដោយគ្មាន Overflow។"""
    # ដកតម្លៃអតិបរមាក្នុងជួរដេកនីមួយៗ (keepdims=True រក្សាទម្រង់ (Batch, 1) សម្រាប់ Broadcasting)
    shifted = logits - np.max(logits, axis=1, keepdims=True)
    exp_vals = np.exp(shifted)
    return exp_vals / np.sum(exp_vals, axis=1, keepdims=True)

logits_batch = np.array([
    [1000.0, 1001.0, 999.0],   # តម្លៃធំខ្លាំង -> បើមិនដក max នឹងផ្ទុះ inf / nan!
    [2.0,    1.0,    0.1],
])
probs = batch_softmax(logits_batch)
print("\n=== ២. Stable Batch Softmax with keepdims=True ===")
print("Probabilities:\n", np.round(probs, 4))
print("Row Sums     :", np.sum(probs, axis=1))
```

---

### ៣.៣ `np.einsum` សម្រាប់ Multi-Head Attention និង $O(n)$ Top-$k$ Selection (`np.argpartition`)

```python
import time
import numpy as np

rng = np.random.default_rng(42)

# ១. Multi-Head Scaled Dot-Product Attention Scores ដោយប្រើ np.einsum
# Batch=2, Heads=8, Seq_Len=16, Head_Dim=64
B, H, T, D = 2, 8, 16, 64
Q = rng.standard_normal((B, H, T, D)).astype(np.float32)
K = rng.standard_normal((B, H, T, D)).astype(np.float32)

# វិធីទី ១៖ np.einsum (១ បន្ទាត់ ច្បាស់លាស់បំផុត)
attn_einsum = np.einsum("bhid,bhjd->bhij", Q, K) / np.sqrt(D)

# វិធីទី ២៖ ប្រើ @ និង transpose ដើម្បីផ្ទៀងផ្ទាត់
attn_matmul = (Q @ K.transpose(0, 1, 3, 2)) / np.sqrt(D)

print("=== ១. Multi-Head Attention Scores via np.einsum ===")
print(f"Attention Scores Shape: {attn_einsum.shape} (B, H, T, T)")
print(f"Matches Matmul Exact  : {np.allclose(attn_einsum, attn_matmul, atol=1e-5)}\n")

# ២. Benchmark O(n log n) argsort vs O(n) argpartition សម្រាប់ទាញ Top-10 ពី 2,000,000 ឯកសារ
scores = rng.random(2_000_000, dtype=np.float32)
k = 10

t0 = time.perf_counter()
top_idx_sort = np.argsort(scores)[::-1][:k]
t_sort = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
# ជំហាន ១: ទាញយក k សន្ទស្សន៍ធំបំផុត (មិនទាន់តម្រៀបលំដាប់) ក្នុងពេល O(n)
unsorted_top_k = np.argpartition(scores, -k)[-k:]
# ជំហាន ២: តម្រៀបត្រឹមតែ k=10 ធាតុប៉ុណ្ណោះ ក្នុងពេល O(k log k)
top_idx_part = unsorted_top_k[np.argsort(scores[unsorted_top_k])[::-1]]
t_part = (time.perf_counter() - t0) * 1000

print("=== ២. Top-10 Retrieval Benchmark (2,000,000 documents) ===")
print(f"np.argsort      O(n log n): {t_sort:7.2f} ms")
print(f"np.argpartition O(n)      : {t_part:7.2f} ms -> លឿនជាង {t_sort / t_part:.1f} ដង!")
print(f"Top-10 Indices Identical  : {np.array_equal(top_idx_sort, top_idx_part)}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **`np.ndarray`** ផ្ទុកទិន្នន័យជាប្លុកជាប់គ្នាក្នុង RAM (`dtype` ដូចគ្នា) ដែលអនុញ្ញាតឱ្យ CPU ប្រើ Cache Locality និង **SIMD Vectorization** ធ្វើឱ្យលឿនជាង Python `list` រាប់សិបដង។
* **Basic Slicing** ត្រឡប់ **View** (ចែករំលែក RAM ជាមួយ Array ដើម ត្រូវប្រយ័ត្ន Side Effect ឬប្រើ `.copy()` ពេលចាំបាច់) ចំណែក **Boolean Masking** និង **Fancy Indexing** តែងតែត្រឡប់ **Copy**។
* **Broadcasting** តម្រឹមវិមាត្រពីស្តាំទៅឆ្វេងដោយគ្មានការចម្លងអង្គចងចាំ ហើយការប្រើ **`keepdims=True`** ក្នុង Aggregations ជួយការពារកំហុស Shape Mismatch។
* **`np.einsum`** សម្រួលប្រមាណវិធីតង់ស័រពហុវិមាត្រ (ដូចជា Attention Scores) និង **`np.argpartition`** កាត់បន្ថយការស្វែងរក Top-$k$ ពី $O(n \log n)$ មកត្រឹម **$O(n)$**។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. តាមវិធាន Broadcasting ទាំង ៣ ចូរកំណត់ថាតើគូទ្រង់ទ្រាយ (Shape) នីមួយៗខាងក្រោមអាចធ្វើ Broadcasting បានដែរឬទេ? បើបាន តើទ្រង់ទ្រាយលទ្ធផលគឺជាអ្វី?
   * ក) `(8, 1, 6, 1)` និង `(7, 1, 5)`
   * ខ) `(32, 128)` និង `(32,)`
   * គ) `(32, 128)` និង `(32, 1)`
2. ពន្យល់ពីភាពខុសគ្នារវាង `arr.ravel()` និង `arr.flatten()` ទាំងផ្នែកអង្គចងចាំ (View vs. Copy) និងហានិភ័យនៃការកែប្រែទិន្នន័យដើម (Mutation)។
3. ហេតុអ្វីបានជាការប្រើ `keepdims=True` នៅក្នុង `X - X.mean(axis=1, keepdims=True)` មានសារៈសំខាន់សម្រាប់ម៉ាទ្រីស $2\text{D}$ ទំហំ `(100, 64)`? តើនឹងមានអ្វីកើតឡើងប្រសិនបើភ្លេចដាក់ `keepdims=True`?
4. ហេតុអ្វីបានជា `np.argpartition` លឿនជាង `np.argsort` ឆ្ងាយនៅពេលទាញយកឯកសារកំពូលទាំង $k = 5$ ពីប្រព័ន្ធ RAG ដែលមាន $5,000,000$ ឯកសារ? តើ `np.argpartition` តម្រៀបលំដាប់នៃធាតុទាំង $5$ នោះរួចជាស្រេចឬទេ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Accidental Broadcasting Memory Explosion — OOM Bug)៖** វិស្វករម្នាក់ចង់គណនាកំហុស `error = y_pred - y_true` សម្រាប់សំណុំទិន្នន័យ $50,000$ គំរូ ប៉ុន្តែ `y_pred` មានទ្រង់ទ្រាយ `(50000, 1)` (ចេញពី Neural Network) ចំណែក `y_true` មានទ្រង់ទ្រាយ `(50000,)`។ កម្មវិធីលោត **`MemoryError`** ភ្លាមៗដោយសារព្យាយាមបង្កើត Array ទំហំ **$20\text{ GB}$**!

```python
import numpy as np

y_pred = np.random.randn(50_000, 1)  # Shape (50000, 1)
y_true = np.random.randn(50_000)     # Shape (50000,)
error = y_pred - y_true              # បង្កើតម៉ាទ្រីស (50000, 50000) -> 20 GB RAM!
```

* **សំណួរ៖**
  1. ពន្យល់តាមវិធាន Broadcasting ពីមូលហេតុដែល `(50000, 1) - (50000,)` បង្កើតម៉ាទ្រីសទំហំ `(50000, 50000)` ហើយគណនាទំហំ RAM របស់វាជា GB (សម្រាប់ `float64` = $8\text{ bytes}$)។
  2. ចូរកែសម្រួលបន្ទាត់កូដនេះឱ្យត្រឹមត្រូវ និងមានសុវត្ថិភាព។

**ករណីទី ២ (Boolean Masking Operator Precedence & Python `and` Bug)៖** និស្សិតម្នាក់ចង់ចម្រាញ់តម្លៃក្នុង NumPy Array ដែលធំជាង `0` និងតូចជាង `10` ប៉ុន្តែកម្មវិធីលោត `ValueError`៖

```python
import numpy as np

arr = np.array([-2, 3, 8, 15, 0, 5])
filtered = arr[arr > 0 and arr < 10]
# ValueError: The truth value of an array with more than one element is ambiguous.
```

* **សំណួរ៖** ហេតុអ្វីបានជាការប្រើ `and` លោត `ValueError` ហើយហេតុអ្វីការសរសេរ `arr[arr > 0 & arr < 10]` (គ្មានវង់ក្រចក) ក៏នៅតែលោត Error ដែរ? ចូរសរសេរកូដត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនា Batched Cosine Similarity និង Row-wise Dot Product ដោយ `np.einsum`)៖**
   * បង្កើតម៉ាទ្រីសពីរ `A` និង `B` ទំហំ `(1000, 128)` (តំណាងឱ្យ $1,000$ គូ Embeddings វិមាត្រ $128$)។
   * ប្រើ **`np.einsum`** ដើម្បីគណនាវ៉ិចទ័រ Cosine Similarity ប្រវែង `(1000,)` រវាងជួរដេកទី $i$ នៃ `A` និងជួរដេកទី $i$ នៃ `B` (ដោយប្រើ `einsum` ទាំងសម្រាប់ Dot Product និងសម្រាប់ Squared $L_2$ Norm)។
   * ផ្ទៀងផ្ទាត់លទ្ធផលជាមួយការគណនាតាម `np.sum(A * B, axis=1) / (np.linalg.norm(A, axis=1) * np.linalg.norm(B, axis=1))`។
2. **លំហាត់ទី ២ (Vectorized Time-Series Sliding Window ដោយ `sliding_window_view` និង `np.select`)៖**
   * បង្កើតទិន្នន័យតម្លៃស៊េរីពេលវេលា (Time-Series) ប្រវែង $20$ ថ្ងៃ `prices = np.array([100, 102, 101, 105, 110, 108, 112, 115, 113, 120, ...])`។
   * ប្រើ `np.lib.stride_tricks.sliding_window_view(prices, window_shape=3)` ដើម្បីបង្កើតបង្អួចទំហំ $3$ ថ្ងៃដោយ **Zero-Copy (View)** រួចគណនា **3-Day Moving Average** ដោយគ្មាន `for` loop។
   * ប្រើ `np.select` ដើម្បីបង្កើតស្លាកសញ្ញាជួញដូរ (Signals)៖ `"BUY"` បើតម្លៃថ្ងៃបច្ចុប្បន្នធំជាង Moving Average លើស $+2\%$, `"SELL"` បើទាបជាង $-2\%$ និង `"HOLD"` ក្នុងករណីផ្សេងទៀត។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការវិភាគ Broadcasting៖
   * **ក) បាន៖** បំពេញ `1` ខាងឆ្វេង $\to$ `(8, 1, 6, 1)` និង `(1, 7, 1, 5)` $\implies$ លទ្ធផល **`(8, 7, 6, 5)`**។
   * **ខ) មិនបានទេ (`ValueError`)៖** `(32, 128)` និង `(1, 32)` $\implies$ អ័ក្សចុងក្រោយ $128 \neq 32$ ហើយគ្មានអ័ក្សណាស្មើ `1`។
   * **គ) បាន៖** `(32, 128)` និង `(32, 1)` $\implies$ លទ្ធផល **`(32, 128)`**។
2. `arr.ravel()` ត្រឡប់ **View (Zero-Copy)** ប្រសិនបើអាចធ្វើបាន (លឿន និងសន្សំ RAM តែការកែប្រែលើវានឹងប៉ះពាល់ `arr` ដើម)។ ចំណែក `arr.flatten()` តែងតែបង្កើត **Copy ថ្មី** ក្នុង RAM ជានិច្ច (សុវត្ថិភាពមិនប៉ះពាល់ `arr` ដើម តែស៊ី RAM ទ្វេដង)។
3. ដោយគ្មាន `keepdims=True`, `X.mean(axis=1)` លើ `(100, 64)` ផ្តល់ Shape `(100,)`។ ពេលយក `(100, 64) - (100,)` NumPy តម្រឹមជា `(100, 64)` និង `(1, 100)` ដែលលោត `ValueError` ($64 \neq 100$)។ ការដាក់ `keepdims=True` រក្សាទម្រង់ `(100, 1)` ដែលអាច Broadcast ជាមួយ `(100, 64)` បានត្រឹមត្រូវ។
4. `np.argpartition` មិនខ្ជះខ្ជាយពេលតម្រៀបធាតុទាំង $5,000,000$ ទេ វាគ្រាន់តែញែកធាតុធំបំផុតទាំង $5$ ទៅដាក់នៅចុងបញ្ចប់ក្នុងពេល **$O(n)$** (ធៀបនឹង $O(n \log n)$ នៃ `argsort`)។ **ទេ** ធាតុទាំង $5$ ដែលទាញបានពី `argpartition` មិនទាន់តម្រៀបលំដាប់ពីខ្ពស់ទៅទាបនៅឡើយទេ ដូច្នេះយើងត្រូវតម្រៀបបន្ថែមលើតែ $5$ ធាតុនោះ ($O(k \log k)$)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Accidental Broadcasting)៖**
   * `y_true` `(50000,)` ត្រូវបានបំពេញខាងឆ្វេងជា `(1, 50000)`។ ពេលដកពី `y_pred` `(50000, 1)` លទ្ធផលរីកជាម៉ាទ្រីស `(50000, 50000)` មាន $2.5 \times 10^9$ ធាតុ។ ទំហំ RAM (`float64` = $8\text{ bytes}$): $2.5 \times 10^9 \times 8 = 20 \times 10^9\text{ bytes} \approx 18.63\text{ GiB}$ ($20\text{ GB}$)!
   * **កូដកែសម្រួល៖** ត្រូវធ្វើឱ្យទ្រង់ទ្រាយទាំងពីរដូចគ្នាជាមុន៖ `error = y_pred.ravel() - y_true` (ឬ `y_pred - y_true[:, np.newaxis]`)។
2. **ករណីទី ២ (Boolean Masking Precedence)៖**
   * ពាក្យគន្លឹះ `and` របស់ Python ព្យាយាមបម្លែង Array ទាំងមូលទៅជា `bool` តែ $1$ (`True`/`False`) ដែលមិនអាចទៅរួច ទើបលោត `ValueError`។
   * ប្រសិនបើសរសេរ `arr > 0 & arr < 10` គ្មានវង់ក្រចក នោះសញ្ញា `&` មានអាទិភាពខ្ពស់ជាង `>` និង `<` ធ្វើឱ្យ Python គណនា `0 & arr` មុន ដែលខុសតក្កវិជ្ជា។
   * **កូដកែសម្រួល៖** `filtered = arr[(arr > 0) & (arr < 10)]`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from numpy.lib.stride_tricks import sliding_window_view

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Row-wise Cosine Similarity ដោយ np.einsum ---
rng = np.random.default_rng(42)
A = rng.standard_normal((1000, 128))
B = rng.standard_normal((1000, 128))

dot_ab = np.einsum("ij,ij->i", A, B)
norm_a = np.sqrt(np.einsum("ij,ij->i", A, A))
norm_b = np.sqrt(np.einsum("ij,ij->i", B, B))
cos_einsum = dot_ab / (norm_a * norm_b + 1e-12)

cos_ref = np.sum(A * B, axis=1) / (np.linalg.norm(A, axis=1) * np.linalg.norm(B, axis=1) + 1e-12)

print("=== Lab 1: Row-wise Cosine Similarity via np.einsum ===")
print(f"Output Shape       : {cos_einsum.shape}")
print(f"First 5 Scores     : {np.round(cos_einsum[:5], 4)}")
print(f"Matches Reference  : {np.allclose(cos_einsum, cos_ref)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Zero-Copy Sliding Window Moving Average & np.select ---
prices = np.array(
    [100, 102, 101, 105, 110, 108, 112, 115, 113, 120,
     118, 114, 110, 107, 109, 115, 121, 119, 116, 112],
    dtype=np.float64,
)

# បង្កើត Sliding Window ទំហំ 3 ថ្ងៃ (Zero-Copy View!)
windows = sliding_window_view(prices, window_shape=3)
print("=== Lab 2: Zero-Copy Sliding Window & np.select Signals ===")
print(f"Windows Shape: {windows.shape} | Shares Memory (Zero-Copy): {np.shares_memory(prices, windows)}")

ma3 = np.mean(windows, axis=1)            # 3-Day Moving Average (ប្រវែង 18)
current_prices = prices[2:]               # តម្លៃថ្ងៃបច្ចុប្បន្នដែលត្រូវនឹង ma3 (ចាប់ពីថ្ងៃទី 3)

conditions = [
    current_prices > ma3 * 1.02,          # ខ្ពស់ជាង MA3 លើស +2%
    current_prices < ma3 * 0.98,          # ទាបជាង MA3 លើស -2%
]
choices = ["BUY", "SELL"]
signals = np.select(conditions, choices, default="HOLD")

for day_idx, (p, m, sig) in enumerate(zip(current_prices[:8], ma3[:8], signals[:8]), start=3):
    print(f"  Day {day_idx:2d} | Price: {p:6.2f} | MA3: {m:6.2f} | Signal: {sig}")
```