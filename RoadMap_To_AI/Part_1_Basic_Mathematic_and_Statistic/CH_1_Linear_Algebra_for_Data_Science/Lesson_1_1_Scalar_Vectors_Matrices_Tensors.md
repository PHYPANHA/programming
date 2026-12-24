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

### មេរៀនទី ១.១៖ ស្កាលែ វ៉ិចទ័រ ម៉ាទ្រីស និងតង់ស័រ (Scalars, Vectors, Matrices, and Tensors)

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ និងបែងចែកឱ្យបានច្បាស់លាស់** នូវរចនាសម្ព័ន្ធទិន្នន័យទាំង ៤ កម្រិត៖ **ស្កាលែ (Scalar)**, **វ៉ិចទ័រ (Vector)**, **ម៉ាទ្រីស (Matrix)** និង **តង់ស័រ (Tensor)** ទាំងក្នុងទិដ្ឋភាពគណិតវិទ្យា និងវិទ្យាសាស្ត្រកុំព្យូទ័រ។
2. **វិភាគលក្ខណៈសម្បត្តិស្នូល** នៃតង់ស័រ រួមមាន៖ កម្រិតអ័ក្ស (**Rank / `ndim`**), រូបរាង (**Shape**), ប្រភេទទិន្នន័យ (**Data Type / `dtype`**), ទំហំអង្គចងចាំ (**Memory Footprint**) និងទីតាំងគណនា (**CPU / GPU Device**)។
3. **បកស្រាយពីរបៀបតំណាងទិន្នន័យពិភពពិត** ទៅជាតង់ស័រក្នុងប្រព័ន្ធ AI ដូចជា តារាងទិន្នន័យ (Tabular Data), សំឡេង (Time-Series), រូបភាពស-ខ្មៅ (Grayscale), រូបភាពពណ៌ (RGB), វីដេអូ (Videos) និងអត្ថបទ (Text Embeddings)។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch** ដើម្បីបង្កើត ត្រួតពិនិត្យ ទាញយកធាតុ (Indexing & Slicing) និងបំប្លែងរូបរាងតង់ស័រ (`view`, `reshape`, `squeeze`, `unsqueeze`, `permute`) បានយ៉ាងត្រឹមត្រូវ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

នៅក្នុងប្រព័ន្ធ Machine Learning និង Deep Learning កុំព្យូទ័រមិនអាចយល់ពីរូបភាព សំឡេង ឬអត្ថបទដោយផ្ទាល់បានឡើយ។ ទិន្នន័យទាំងអស់ត្រូវតែបំប្លែងទៅជាសំណុំនៃតួលេខដែលរៀបចំក្នុងរចនាសម្ព័ន្ធពហុវិមាត្រហៅថា **តង់ស័រ (Tensors)**។ រចនាសម្ព័ន្ធទាំងនេះត្រូវបានចាត់ថ្នាក់តាមចំនួនអ័ក្ស ឬវិមាត្រ (**Rank / Order**)។

```text
   [ 42 ]           [ 1.5, 2.0, -3.4 ]       [[1, 2, 3],          [[[255, 0], [0, 255]],
                                              [4, 5, 6]]          [[0, 0], [255, 255]]]
Scalar (0D)            Vector (1D)          Matrix (2D)               Tensor (3D+)
```

### ២.១ ស្កាលែ (Scalars — 0D Tensor)

**ស្កាលែ** គឺជាចំនួនទោលតែមួយគត់ (Single Number) ដែលមានតែតម្លៃ (Magnitude) គ្មានទិសដៅ និងគ្មានអ័ក្ស ($\text{Rank} = 0$)។

* **និមិត្តសញ្ញាគណិតវិទ្យា៖** តាងដោយអក្សរតូចទ្រេត ឧទាហរណ៍ $s \in \mathbb{R}$ (ចំនួនពិត) ឬ $n \in \mathbb{N}$ (ចំនួនគត់ធម្មជាតិ)។
* **អត្ថន័យធរណីមាត្រ៖** ចំណុចទោលលើបន្ទាត់ចំនួនពិត ($0$-Dimensional Point)។
* **ឧទាហរណ៍ក្នុង AI៖**
  * អត្រារៀន (Learning rate): $\eta = 0.001$
  * តម្លៃកំហុស (Loss value): $\mathcal{L} = 0.0452$
  * ពិន្ទុភាពត្រឹមត្រូវ (Accuracy score): $\text{acc} = 0.945$
  * តម្លៃលម្អៀងទោល (Scalar bias): $b = -0.35$

### ២.២ វ៉ិចទ័រ (Vectors — 1D Tensor)

**វ៉ិចទ័រ** គឺជាបណ្តុំនៃតួលេខដែលតម្រៀបជាជួរតែមួយតាមលំដាប់ ($\text{Rank} = 1$)។

* **និមិត្តសញ្ញាគណិតវិទ្យា៖** តាងដោយអក្សរតូចដិត $\mathbf{x} \in \mathbb{R}^n$ ដែល $n$ ជាចំនួនធាតុ (ប្រវែង ឬវិមាត្រនៃវ៉ិចទ័រ)។ តាមស្តង់ដារពិជគណិតលីនែអ៊ែរសម្រាប់ ML វ៉ិចទ័រត្រូវបានកំណត់ជា **វ៉ិចទ័រឈរ (Column Vector)**៖

$$\mathbf{x} = \begin{bmatrix} x_1 \\ x_2 \\ \vdots \\ x_n \end{bmatrix}$$

ដើម្បីសរសេរជាជួរដេក គេប្រើសញ្ញាប្តូរជួរ (Transpose)៖ $\mathbf{x}^T = [x_1, x_2, \dots, x_n]$។
* **ទ្រង់ទ្រាយ (Shape)៖** `(n,)`
* **អត្ថន័យធរណីមាត្រ៖** ព្រួញទិសដៅ ឬកូអរដោនេចំណុចក្នុងលំហ $n$-វិមាត្រ ($\mathbb{R}^n$)។
* **ឧទាហរណ៍ក្នុង AI៖**
  * **Feature Vector** នៃផ្ទះមួយខ្នង៖ $\mathbf{x} = [120, 3, 2, 185000]^T$ (ទំហំម៉ែត្រការ៉េ, បន្ទប់គេង, បន្ទប់ទឹក, តម្លៃ)។
  * **Word Embedding Vector** ទំហំ $768$ វិមាត្រ ដែលតំណាងឱ្យអត្ថន័យនៃពាក្យមួយក្នុងម៉ូដែល Transformer។

### ២.៣ ម៉ាទ្រីស (Matrices — 2D Tensor)

**ម៉ាទ្រីស** គឺជាតារាងតួលេខ $2$ វិមាត្រ ដែលមានជួរដេក (Rows) និងជួរឈរ (Columns) ($\text{Rank} = 2$)។

* **និមិត្តសញ្ញាគណិតវិទ្យា៖** តាងដោយអក្សរធំដិត $\mathbf{A} \in \mathbb{R}^{m \times n}$ ដែល $m$ ជាចំនួនជួរដេក និង $n$ ជាចំនួនជួរឈរ៖

$$\mathbf{A} = \begin{bmatrix} A_{1,1} & A_{1,2} & \cdots & A_{1,n} \\ A_{2,1} & A_{2,2} & \cdots & A_{2,n} \\ \vdots & \vdots & \ddots & \vdots \\ A_{m,1} & A_{m,2} & \cdots & A_{m,n} \end{bmatrix}$$

ធាតុនៅត្រង់ជួរដេក $i$ និងជួរឈរ $j$ តាងដោយ $A_{i,j}$។
* **ទ្រង់ទ្រាយ (Shape)៖** `(m, n)`
* **ម៉ាទ្រីសពិសេសដែលត្រូវចងចាំក្នុង ML៖**
  * **ម៉ាទ្រីសការ៉េ (Square Matrix)៖** ម៉ាទ្រីសដែលមាន $m = n$។
  * **ម៉ាទ្រីសឯកតា (Identity Matrix $\mathbf{I}$)៖** ម៉ាទ្រីសការ៉េដែលធាតុលើអង្កត់ទ្រូងមេស្មើ $1$ និងគ្រប់ទីតាំងផ្សេងទៀតស្មើ $0$។
  * **ម៉ាទ្រីសប្តូរជួរ (Transpose $\mathbf{A}^T$)៖** ប្តូរជួរដេកទៅជាជួរឈរ ដែល $(A^T)_{i,j} = A_{j,i}$ និងមានទ្រង់ទ្រាយថ្មី `(n, m)`។
* **ឧទាហរណ៍ក្នុង AI៖**
  * តារាងទិន្នន័យ (Dataset Matrix $\mathbf{X}$): ជួរដេកជាគំរូទិន្នន័យ (Samples) និងជួរឈរជាលក្ខណៈពិសេស (Features)។
  * រូបភាពស-ខ្មៅ (Grayscale Image): ម៉ាទ្រីសទំហំ $28 \times 28$ ភីកសែល។
  * ម៉ាទ្រីសទម្ងន់ (Weight Matrix $\mathbf{W}$) នៃស្រទាប់ Linear Layer ក្នុង Neural Network។

### ២.៤ តង់ស័រពហុវិមាត្រ (Higher-Order Tensors — $\text{Rank} \ge 3$)

**តង់ស័រ** គឺជាការពង្រីកគំនិតនៃស្កាលែ វ៉ិចទ័រ និងម៉ាទ្រីស ទៅជាអារ៉េដែលមានអ័ក្សចាប់ពី $3$ ឡើងទៅ ($N$-Dimensional Array)។

* **និមិត្តសញ្ញាគណិតវិទ្យា៖** តាងដោយអក្សរធំដិតពុម្ពពិសេស $\mathsf{T} \in \mathbb{R}^{d_1 \times d_2 \times \dots \times d_k}$ ដែលធាតុត្រង់ទីតាំង $(i, j, k)$ តាងដោយ $T_{i,j,k}$។
* **ឧទាហរណ៍ក្នុង AI៖**
  * **3D Tensor៖** រូបភាពពណ៌ RGB មួយសន្លឹក `(Height, Width, Channels)` ឬទិន្នន័យលំដាប់ពេលវេលា `(Batch, Timesteps, Features)`។
  * **4D Tensor៖** បណ្តុំរូបភាពពណ៌ (Batch of Images) ក្នុង PyTorch CNN `(Batch_Size, Channels, Height, Width)` (ទម្រង់ `NCHW`)។
  * **5D Tensor៖** បណ្តុំវីដេអូ (Batch of Videos) `(Batch_Size, Frames, Channels, Height, Width)`។

### ២.៥ លក្ខណៈសម្បត្តិស្នូល និងការតំណាងទិន្នន័យពិភពពិត

រាល់ពេលធ្វើការជាមួយតង់ស័រក្នុងវិស្វកម្ម AI ត្រូវត្រួតពិនិត្យលក្ខណៈសម្បត្តិស្នូលទាំង $4$៖
1. **Rank (`ndim`)៖** ចំនួនអ័ក្ស (Number of Axes)។
2. **Shape (`shape`)៖** ទំហំនៃធាតុតាមអ័ក្សនីមួយៗ (Tuple)។
3. **Data Type (`dtype`)៖** ប្រភេទទិន្នន័យ (`float32`, `float16`, `bfloat16`, `int64`, `uint8`, `bool`)។
4. **Device (`device`)៖** ទីតាំងផ្ទុក និងគណនា (`cpu` ឬ `cuda:0` សម្រាប់ GPU)។

| រចនាសម្ព័ន្ធ | Rank (`ndim`) | ទ្រង់ទ្រាយ (`Shape`) | ឧទាហរណ៍ជាក់ស្តែងក្នុង AI / Deep Learning |
| :--- | :---: | :--- | :--- |
| **Scalar** | $0$ | `()` | តម្លៃ Loss, ពិន្ទុ Accuracy, Learning rate |
| **Vector** | $1$ | `(features,)` | ទិន្នន័យគំរូមួយ, Word Embedding, Bias vector |
| **Matrix** | $2$ | `(samples, features)` | តារាងទិន្នន័យ (Tabular Data), រូបភាព Grayscale ($28 \times 28$) |
| **3D Tensor** | $3$ | `(height, width, channels)` | រូបភាពពណ៌ RGB មួយសន្លឹក, Sequence `(batch, seq_len, dim)` |
| **4D Tensor** | $4$ | `(batch, channels, height, width)` | បណ្តុំរូបភាពពណ៌ (Batch of Images) ក្នុង PyTorch CNN |
| **5D Tensor** | $5$ | `(batch, frames, channels, height, width)` | បណ្តុំវីដេអូ (Batch of Videos) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

ក្នុងការងារវិស្វកម្ម AI ជាក់ស្តែង យើងប្រើប្រាស់ **NumPy** សម្រាប់ការគណនាវិទ្យាសាស្ត្រលើ CPU និង **PyTorch** សម្រាប់ការបង្កើនល្បឿនលើ GPU និងការគណនាដេរីវេស្វ័យប្រវត្តិ (Autograd)។

### ៣.១ ការបង្កើត និងត្រួតពិនិត្យតង់ស័រជាមួយ NumPy

```python
import numpy as np

# 1. Scalar (0D Tensor)
scalar = np.array(42.0)

# 2. Vector (1D Tensor)
vector = np.array([1.5, 2.0, -3.4, 5.1], dtype=np.float32)

# 3. Matrix (2D Tensor) - ទំហំ 2x3
matrix = np.array([
    [1, 2, 3],
    [4, 5, 6]
], dtype=np.int32)

# 4. 3D Tensor - រូបភាពពណ៌ RGB ទំហំ 2x2 ភីកសែល (Height=2, Width=2, Channels=3)
tensor_3d = np.array([
    [[255, 0, 0],   [0, 255, 0]],     # ជួរដេកទី 1: ក្រហម, បៃតង
    [[0, 0, 255],   [255, 255, 255]]  # ជួរដេកទី 2: ខៀវ, ស
], dtype=np.uint8)

for name, arr in [
    ("Scalar", scalar),
    ("Vector", vector),
    ("Matrix", matrix),
    ("3D Tensor", tensor_3d),
]:
    print(f"{name:10} | Rank: {arr.ndim} | Shape: {str(arr.shape):12} | Dtype: {arr.dtype}")
```

### ៣.២ ការបង្កើត 4D Tensor និងការប្រើប្រាស់ GPU ក្នុង PyTorch

នៅក្នុង PyTorch ទម្រង់ស្តង់ដារសម្រាប់រូបភាពគឺ `NCHW` ពោលគឺ `(Batch_Size, Channels, Height, Width)`។

```python
import torch

# ពិនិត្យឧបករណ៍គណនា (ប្រើ GPU បើមាន ពុំនោះទេប្រើ CPU)
device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
print(f"Using computation device: {device}")

# បង្កើត Batch រូបភាពពណ៌ RGB ចំនួន 32 សន្លឹក ទំហំ 64x64 ភីកសែល
batch_images = torch.randn(32, 3, 64, 64, dtype=torch.float32, device=device)
print(f"Batch Shape    : {batch_images.shape}")
print(f"Rank (ndim)    : {batch_images.ndim}")
print(f"Total Elements : {batch_images.numel()}")
print(f"Stored Device  : {batch_images.device}")

# ម៉ាទ្រីសពិសេសៗដែលប្រើញឹកញាប់ក្នុង Deep Learning
zeros_t = torch.zeros((2, 3), device=device)     # ម៉ាទ្រីសសូន្យ
ones_t = torch.ones((2, 3), device=device)       # ម៉ាទ្រីសលេខ 1
identity_t = torch.eye(4, device=device)         # ម៉ាទ្រីសឯកតា 4x4
print("\nIdentity Matrix (4x4):\n", identity_t)
```

### ៣.៣ ការបំប្លែងរូបរាងតង់ស័រ (Reshaping, Unsqueeze, Squeeze & Permute)

ការបំប្លែងរូបរាងតង់ស័រគឺជាជំនាញចាំបាច់បំផុតដើម្បីតភ្ជាប់ទិន្នន័យរវាងស្រទាប់នីមួយៗនៃ Neural Network ដោយមិនឱ្យកើតមានកំហុស `Dimension Mismatch`។

```python
import torch

# 1. បង្កើត 1D Vector មាន 12 ធាតុ: [0, 1, ..., 11]
x = torch.arange(12)
print(f"Original 1D Vector shape: {x.shape}")

# 2. បំប្លែងទៅជា Matrix 3x4 (.view មិនចម្លងទិន្នន័យថ្មីក្នុង RAM ទេ ប្រសិនបើ Contiguous)
x_matrix = x.view(3, 4)
print("Matrix (3, 4):\n", x_matrix)

# 3. ប្រើ -1 ដើម្បីឱ្យ PyTorch គណនាវិមាត្រដែលនៅសល់ដោយស្វ័យប្រវត្តិ
x_auto = x.view(2, -1)  # ស្មើនឹង (2, 6) ព្រោះ 12 / 2 = 6
print(f"Auto-reshaped (2, -1) shape: {x_auto.shape}")

# 4. ការបន្ថែម និងលុបអ័ក្សទំហំ 1 (Unsqueeze / Squeeze)
x_batched = x_matrix.unsqueeze(0)   # បន្ថែម Batch axis -> (1, 3, 4)
x_squeezed = x_batched.squeeze(0)   # លុបអ័ក្សទំហំ 1 -> (3, 4)
print(f"Unsqueezed: {x_batched.shape} -> Squeezed: {x_squeezed.shape}")

# 5. Flatten រូបភាព 4D (Batch, C, H, W) ទៅជា 2D (Batch, Features) សម្រាប់ Linear Layer
batch_imgs = torch.randn(32, 3, 64, 64)
flattened = batch_imgs.view(32, -1)  # (32, 3*64*64) = (32, 12288)
print(f"Flattened Batch shape: {flattened.shape}")

# 6. ប្តូរលំដាប់អ័ក្ស (Permute) ពី PyTorch (C, H, W) ទៅ Matplotlib (H, W, C)
single_img_chw = batch_imgs[0]               # (3, 64, 64)
single_img_hwc = single_img_chw.permute(1, 2, 0)  # (64, 64, 3)
print(f"Permuted Single Image (H, W, C): {single_img_hwc.shape}")
```

### ៣.៤ ការទាញយកធាតុ និងការហាន់ជាចំណិត (Indexing & Slicing)

```python
import torch

tensor_2d = torch.tensor([
    [10, 20, 30],
    [40, 50, 60],
    [70, 80, 90]
])

element = tensor_2d[0, 2]       # ជួរដេកទី 0, ជួរឈរទី 2 -> 30
first_two_rows = tensor_2d[:2, :]  # 2 ជួរដេកដំបូង គ្រប់ជួរឈរ
last_col = tensor_2d[:, -1]     # ជួរឈរចុងក្រោយ -> [30, 60, 90]

print(f"Element [0, 2]: {element.item()}")
print(f"First two rows:\n{first_two_rows}")
print(f"Last column: {last_col}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **ស្កាលែ ($0\text{D}$), វ៉ិចទ័រ ($1\text{D}$) និងម៉ាទ្រីស ($2\text{D}$)** សុទ្ធសឹងជាករណីពិសេសនៃ **តង់ស័រ (Tensor)**។
* លក្ខណៈសម្បត្តិស្នូលទាំង $4$ ដែលវិស្វករ AI ត្រូវត្រួតពិនិត្យជានិច្ចគឺ៖ **Rank (`ndim`)**, **Shape (`shape`)**, **Data Type (`dtype`)** និង **Device (`cpu`/`cuda`)**។
* ទិន្នន័យពិភពពិតត្រូវបានបំប្លែងជាតង់ស័រតាមប្រភេទ៖ តារាងទិន្នន័យ $\to 2\text{D}$, លំដាប់ពេលវេលា/អត្ថបទ $\to 3\text{D}$, បណ្តុំរូបភាពពណ៌ $\to 4\text{D}$, បណ្តុំវីដេអូ $\to 5\text{D}$។
* ការស្ទាត់ជំនាញលើការបំប្លែងរូបរាង (`view`, `reshape`, `unsqueeze`, `squeeze`, `permute`) និងការយល់ដឹងពីភាពខុសគ្នារវាង `NCHW` (PyTorch) និង `NHWC` (Matplotlib/TensorFlow) ជួយការពារកំហុស `Dimension Mismatch Error` ក្នុងការអភិវឌ្ឍម៉ូដែល AI។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. តើអ្វីជាភាពខុសគ្នារវាង `Shape = (5,)` និង `Shape = (5, 1)` នៅក្នុង NumPy និង PyTorch? ហេតុអ្វីបានជាភាពខុសគ្នានេះអាចបង្កកំហុសក្នុងប្រមាណវិធីម៉ាទ្រីស ឬ Broadcasting?
2. ឧបមាថាអ្នកមានទិន្នន័យវីដេអូចំនួន $32$ ឃ្លីប ($\text{Batch Size} = 32$) ដោយឃ្លីបនីមួយៗមានរយៈពេល $3$ វិនាទី ក្នុងល្បឿន $24$ ហ្វ្រេមក្នុងមួយវិនាទី (FPS) ហើយហ្វ្រេមនីមួយៗជារូបភាពពណ៌ RGB ទំហំ $256 \times 256$ ភីកសែល។ តើតង់ស័រសម្រាប់ផ្ទុកទិន្នន័យនេះមាន Rank ប៉ុន្មាន និងមាន Shape យ៉ាងដូចម្តេច?
3. ហេតុអ្វីបានជានៅក្នុង Deep Learning គេនិយមប្រើប្រភេទទិន្នន័យ `float32` ឬ `float16` ជំនួសឱ្យ `float64`? ចូរគណនាទំហំអង្គចងចាំ (Memory) គិតជា Megabytes (MB) សម្រាប់តង់ស័រទំហំ `(64, 3, 224, 224)` ប្រសិនបើប្រើ `float32` ($4\text{ bytes}$ ក្នុងមួយធាតុ និង $1\text{ MB} = 1024^2\text{ bytes}$)។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១៖** និស្សិតម្នាក់សរសេរកូដដើម្បីបំប្លែងម៉ាទ្រីសទំហំ $3 \times 4$ ទៅជាតង់ស័រ $3\text{D}$ ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import torch

x = torch.arange(12).reshape(3, 4)
y = x.view(2, 2, 4)
# RuntimeError: shape '[2, 2, 4]' is invalid for input of size 12
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដនេះលោត `RuntimeError`? ចូរកែសម្រួលបន្ទាត់ `y = ...` ឱ្យដំណើរការត្រឹមត្រូវដោយប្រើប៉ារ៉ាម៉ែត្រ `-1`។

**ករណីទី ២៖** និស្សិតម្នាក់ព្យាយាមបំប្លែង PyTorch Tensor ដែលផ្ទុកលើ GPU ទៅជា NumPy Array ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import torch

t = torch.ones(5, device="cuda")
arr = t.numpy()
# TypeError: can't convert cuda:0 device type tensor to numpy.
```

* **សំណួរ៖** ហេតុអ្វីបានជាកើតមាន `TypeError` នេះ ហើយតើត្រូវកែសម្រួលបន្ទាត់ `arr = ...` យ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (NumPy)៖**
   * បង្កើតម៉ាទ្រីសចៃដន្យ `A` ទំហំ $5 \times 6$ ដែលមានតម្លៃក្នុងចន្លោះ $[0, 1)$ ព្រមទាំងបង្កើតម៉ាទ្រីសឯកតា (Identity Matrix) `I` ទំហំ $5 \times 5$។
   * បង្ហាញ Rank, Shape និង `dtype` របស់ `A`។
   * គណនា Transpose `A_T` រួចទាញយក Sub-matrix ទំហំ $2 \times 2$ ពីចំណុចកណ្តាលនៃ `A` (ជួរដេកទី $1$ ដល់ $2$ និងជួរឈរទី $2$ ដល់ $3$)។
2. **លំហាត់ទី ២ (PyTorch)៖**
   * បង្កើត PyTorch Tensor `X` ទំហំ `(64, 1, 28, 28)` តំណាងឱ្យ Batch នៃរូបភាព Grayscale ចំនួន $64$ សន្លឹក ទំហំ $28 \times 28$ ភីកសែល។
   * ទាញយករូបភាពទី $5$ (Index `4`) មកបង្ហាញ Shape របស់វា ហើយលុបអ័ក្ស Channel ទំហំ $1$ ចេញដោយប្រើ `.squeeze()`។
   * បំប្លែង Batch ទាំងមូល `X` ទៅជា $2\text{D}$ Matrix ទំហំ `(64, 784)` ដោយប្រើ `.view()` ហើយផ្ទៀងផ្ទាត់ថាចំនួនធាតុសរុប (`numel()`) មិនផ្លាស់ប្តូរ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. `(5,)` គឺជា $1\text{D}$ Vector (មានអ័ក្សតែ $1$) ចំណែក `(5, 1)` គឺជា $2\text{D}$ Column Matrix (មាន $5$ ជួរដេក និង $1$ ជួរឈរ)។ នៅពេលធ្វើប្រមាណវិធីបូក ឬដករវាង `(5,)` និង `(5, 1)` យន្តការ Broadcasting នឹងពង្រីកលទ្ធផលទៅជាម៉ាទ្រីស $2\text{D}$ ទំហំ `(5, 5)` ដោយមិនបានតាំងចិត្ត ដែលបង្កជាកំហុសតក្កវិជ្ជាធ្ងន់ធ្ងរក្នុងម៉ូដែល AI។
2. តង់ស័រមាន $\text{Rank} = 5$ និងទ្រង់ទ្រាយ `(32, 72, 3, 256, 256)` ដោយសារ $3\text{ seconds} \times 24\text{ fps} = 72\text{ frames}$។
3. `float32` ប្រើអង្គចងចាំតិចជាង `float64` ចំនួន $2$ ដង និងគណនាលឿនជាងច្រើនលើ GPU ខណៈភាពសុក្រឹតរបស់វាគ្រប់គ្រាន់សម្រាប់ការហ្វឹកហាត់ Neural Networks។ ទំហំអង្គចងចាំ៖
   $$\text{Memory} = \frac{64 \times 3 \times 224 \times 224 \times 4}{1024 \times 1024} = \frac{38,535,168}{1,048,576} \approx 36.75\text{ MB}$$

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. កំហុសកើតឡើងដោយសារចំនួនធាតុសរុបមិនស្មើគ្នា ($2 \times 2 \times 4 = 16 \neq 12$)។ កូដកែសម្រួល៖ `y = x.view(2, 2, -1)` (ផ្តល់ទ្រង់ទ្រាយ `(2, 2, 3)`)។
2. NumPy ដំណើរការបានតែលើអង្គចងចាំ CPU ប៉ុណ្ណោះ មិនអាចចូលអាន VRAM នៃ GPU ដោយផ្ទាល់បានទេ។ កូដកែសម្រួល៖ `arr = t.cpu().numpy()`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch

# ដំណោះស្រាយលំហាត់ទី ១ (NumPy)
A = np.random.rand(5, 6)
I = np.eye(5)
print(f"A -> Rank: {A.ndim} | Shape: {A.shape} | Dtype: {A.dtype}")

A_T = A.T
print(f"A_T Shape: {A_T.shape}")

sub_A = A[1:3, 2:4]
print(f"Center Sub-matrix (2x2):\n{sub_A}\n")

# ដំណោះស្រាយលំហាត់ទី ២ (PyTorch)
X = torch.randn(64, 1, 28, 28)

fifth_img = X[4]
print(f"5th Image Original Shape : {fifth_img.shape}")
print(f"5th Image Squeezed Shape : {fifth_img.squeeze(0).shape}")

X_flat = X.view(64, -1)
print(f"Flattened Batch Shape    : {X_flat.shape}")
print(f"Elements Preserved       : {X.numel() == X_flat.numel()} ({X_flat.numel()} elements)")
```