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
## ជំពូកទី ២៖ កាល់គុលុសពហុអថេរ និងការធ្វើឱ្យប្រសើរឡើង (៣០ ម៉ោង)

### មេរៀនទី ២.៤៖ ក្បួនដោះស្រាយ Gradient Descent និងប្រភេទរបស់វា
*(Gradient Descent Algorithm: Batch, Stochastic, and Mini-batch GD)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch (`DataLoader`, `torch.optim`, `lr_scheduler`), Matplotlib

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីគោលការណ៍គណិតវិទ្យា** នៃ **ក្បួនដោះស្រាយ Gradient Descent** តួនាទីស្នូលនៃ **អត្រារៀន (Learning Rate $\eta$)** លក្ខខណ្ឌនៃការរួមគ្នា (Convergence) និងយុទ្ធសាស្ត្រកែសម្រួលអត្រារៀន (**Learning Rate Scheduling**)។
2. **បែងចែក និងប្រៀបធៀបភាពខុសគ្នា** រវាង **Batch Gradient Descent (BGD)**, **Stochastic Gradient Descent (SGD)** និង **Mini-batch Gradient Descent** ទាំងផ្នែកល្បឿនគណនា ការប្រើប្រាស់អង្គចងចាំ GPU (Vectorization) និងស្ថិរភាពនៃការថយចុះកំហុស។
3. **ប្រើប្រាស់វាក្យសព្ទស្នូលនៃការហ្វឹកហាត់ AI បានយ៉ាងត្រឹមត្រូវ** រួមមាន **Epoch**, **Batch Size**, **Iteration (Step)**, **Shuffling** ព្រមទាំងយល់ដឹងពីយន្តការ **Momentum** និង **Nesterov Accelerated Gradient (NAG)** ដើម្បីដោះស្រាយបញ្ហាជ្រលងចង្អៀត (Ill-conditioned Valleys)។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch** ដើម្បីអនុវត្ត ប្រៀបធៀប និងវាស់ស្ទង់ប្រសិទ្ធភាពនៃប្រភេទ Gradient Descent ទាំង $3$ ព្រមទាំងការប្រើប្រាស់ `DataLoader`, `torch.optim.SGD` និង `CosineAnnealingLR`។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ២.២ យើងបានស្រាយបញ្ជាក់តាមដេរីវេតាមទិសដៅថា វ៉ិចទ័រក្រាដ្យង់ $\nabla L(\mathbf{w})$ ចង្អុលទៅរកទិសដៅដែលអនុគមន៍កំហុសកើនឡើងលឿនបំផុត ហើយ $-\nabla L(\mathbf{w})$ ចង្អុលទៅរកទិសដៅដែលកំហុស **ថយចុះលឿនបំផុត (Steepest Descent)**។ **Gradient Descent** គឺជាក្បួនដោះស្រាយលំដាប់ទី ១ (First-Order Iterative Optimization Algorithm) ដែលប្រើប្រាស់គោលការណ៍នេះដើម្បីកែសម្រួលប៉ារ៉ាម៉ែត្រម៉ូដែល AI ជាជំហានៗរហូតឈានដល់ចំណុចអប្បបរមានៃអនុគមន៍កំហុស។

---

### ២.១ រូបមន្តកែសម្រួលប៉ារ៉ាម៉ែត្រ និងអត្រារៀន (Update Rule & Learning Rate)

ចាប់ផ្តើមពីវ៉ិចទ័រប៉ារ៉ាម៉ែត្រដំបូង $\mathbf{w}_0 \in \mathbb{R}^d$ នៅរាល់ជំហានទី $t = 0, 1, 2, \dots$ ក្បួនដោះស្រាយកែសម្រួលប៉ារ៉ាម៉ែត្រតាមរូបមន្ត៖

$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \nabla_{\mathbf{w}} L(\mathbf{w}_t)$$

ដែល៖
* $\mathbf{w}_t \in \mathbb{R}^d$ ជាវ៉ិចទ័រប៉ារ៉ាម៉ែត្រ (Weights & Biases) នៅជំហានទី $t$។
* $\nabla_{\mathbf{w}} L(\mathbf{w}_t)$ ជាវ៉ិចទ័រក្រាដ្យង់នៃអនុគមន៍កំហុសត្រង់ $\mathbf{w}_t$។
* $\eta > 0$ (អក្សរក្រិក *eta*) ជា **អត្រារៀន (Learning Rate / Step Size)** ដែលជា Hyperparameter ដ៏សំខាន់បំផុតក្នុងការហ្វឹកហាត់ម៉ូដែល AI។

#### ឥទ្ធិពលនៃអត្រារៀន ($\eta$) លើការរួមគ្នា (Convergence)
1. **$\eta$ តូចពេក (Too Small)៖** ជំហានកែសម្រួលខ្លីពេក ធ្វើឱ្យការហ្វឹកហាត់មានស្ថិរភាព ប៉ុន្តែដើរយឺតខ្លាំង ចំណាយពេលវេលានិងថាមពល GPU ច្រើន ហើយងាយជាប់គាំងក្នុង Local Minimum រាក់ៗ ឬតំបន់រាបស្មើ (Plateaus)។
2. **$\eta$ ធំពេក (Too Large)៖** ជំហានលោតរំលងបាតជ្រលង (**Overshooting**) បណ្តាលឱ្យតម្លៃកំហុសឡើងចុះខ្លាំង ឬផ្ទុះកើនឡើងទៅរកអនន្ត (**Divergence / `NaN` Loss**)។
3. **$\eta$ សមស្រប (Optimal)៖** កំហុសថយចុះយ៉ាងលឿន និងមានលំនឹងល្អទៅរកចំណុចអប្បបរមា។

#### ការកែសម្រួលអត្រារៀនតាមពេលវេលា (Learning Rate Schedules)
នៅដើមការហ្វឹកហាត់ យើងត្រូវការ $\eta$ ធំល្មមដើម្បីចុះមកក្បែរជ្រលងឱ្យបានលឿន ប៉ុន្តែនៅពេលជិតដល់បាតជ្រលង យើងត្រូវការ $\eta$ តូចដើម្បីឈប់ឱ្យចំចំណុចអប្បបរមាដោយមិនលោតរំលង។ វិធីសាស្ត្រស្តង់ដាររួមមាន៖
* **Time-Based / Step Decay៖** បន្ថយ $\eta$ ជាដំណាក់កាល ឧទាហរណ៍ $\eta_t = \frac{\eta_0}{1 + k \cdot t}$ ឬគុណនឹង $\gamma = 0.1$ រៀងរាល់ $30$ Epochs។
* **Cosine Annealing (ស្តង់ដារសម្រាប់ Deep Learning និង LLMs)៖** បន្ថយ $\eta$ យ៉ាងរលូនតាមខ្សែកោងកូស៊ីនុសពី $\eta_{\max}$ មក $\eta_{\min}$ ក្នុងចំនួនជំហានសរុប $T_{\max}$៖
  $$\eta_t = \eta_{\min} + \frac{1}{2}(\eta_{\max} - \eta_{\min})\left(1 + \cos\left(\frac{t}{T_{\max}}\pi\right)\right)$$

---

### ២.២ ប្រភេទទាំង ៣ នៃក្បួនដោះស្រាយ Gradient Descent

ឧបមាថាសំណុំទិន្នន័យហ្វឹកហាត់មាន $N$ គំរូ $\mathcal{D} = \{(\mathbf{x}_1, y_1), (\mathbf{x}_2, y_2), \dots, (\mathbf{x}_N, y_N)\}$ ហើយអនុគមន៍កំហុសសរុបគឺជាមធ្យមភាគនៃកំហុសលើគំរូនីមួយៗ៖

$$L(\mathbf{w}) = \frac{1}{N} \sum_{i=1}^{N} \ell(\mathbf{w}; \mathbf{x}_i, y_i)$$

ភាពខុសគ្នាស្នូលរវាងប្រភេទទាំង $3$ នៃ Gradient Descent ស្ថិតនៅលើ **ចំនួនគំរូទិន្នន័យដែលប្រើសម្រាប់គណនាក្រាដ្យង់ក្នុងការកែសម្រួលប៉ារ៉ាម៉ែត្រ $1$ ជំហាន**។

#### ១. Batch Gradient Descent (BGD / Full-Batch GD)
គណនាក្រាដ្យង់ពិតប្រាកដដោយប្រើ **ទិន្នន័យហ្វឹកហាត់ទាំងអស់ ($N$ គំរូ)** មុននឹងកែសម្រួលប៉ារ៉ាម៉ែត្រតែ $1$ ជំហាន៖

$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \left( \frac{1}{N} \sum_{i=1}^{N} \nabla_{\mathbf{w}} \ell(\mathbf{w}_t; \mathbf{x}_i, y_i) \right)$$

* **គុណសម្បត្តិ៖** ទិសដៅក្រាដ្យង់សុក្រឹតគ្មានភាពរង្គើ (Zero Gradient Variance), ខ្សែកោងកំហុសថយចុះយ៉ាងរលូន (Smooth Convergence) និងធានាឈានដល់ Global Minimum ចំពោះអនុគមន៍ Convex។
* **គុណវិបត្តិ៖** យឺតខ្លាំងនៅពេល $N$ ធំ (ឧ. រូបភាពរាប់លានសន្លឹក ឬអត្ថបទរាប់ពាន់លាន Tokens), មិនអាចផ្ទុកទិន្នន័យទាំងអស់ក្នុងអង្គចងចាំ GPU (VRAM) បានទេ និងងាយជាប់គាំងក្នុង Saddle Points។

#### ២. Stochastic Gradient Descent (SGD)
ជ្រើសរើសទិន្នន័យ **តែ $1$ គំរូដោយចៃដន្យ ($i \in \{1, \dots, N\}$)** ដើម្បីគណនាក្រាដ្យង់ប្រហាក់ប្រហែល និងកែសម្រួលប៉ារ៉ាម៉ែត្រភ្លាមៗ៖

$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \nabla_{\mathbf{w}} \ell(\mathbf{w}_t; \mathbf{x}_i, y_i)$$

* **គុណសម្បត្តិ៖** កែសម្រួលប៉ារ៉ាម៉ែត្រលឿនបំផុត, ប្រើអង្គចងចាំតិចតួចបំផុត ($O(1)$), អាចហ្វឹកហាត់ទិន្នន័យដែលហូរចូលជាបន្តបន្ទាប់ (**Online Learning**) ហើយភាពរង្គើ (Stochastic Noise) ជួយរុញម៉ូដែលឱ្យលោតផុតពី Local Minima រាក់ៗ និង Saddle Points។
* **គុណវិបត្តិ៖** ក្រាដ្យង់មានវ៉ារ្យង់ខ្ពស់ធ្វើឱ្យខ្សែកោងកំហុសរង្គើខ្លាំង មិនងាយឈប់ស្ងៀមត្រង់ចំណុចអប្បបរមាទេ (ត្រូវបន្ថយ $\eta \to 0$) និង **មិនអាចទាញយកប្រយោជន៍ពី Matrix Vectorization លើ GPU** បានឡើយ។

#### ៣. Mini-batch Gradient Descent (ស្តង់ដារឧស្សាហកម្ម Deep Learning)
បែងចែកសំណុំទិន្នន័យជាបណ្តុំតូចៗហៅថា **Mini-batch ($\mathcal{B}_t$)** ដែលមានទំហំ $B$ គំរូ ($1 < B < N$)៖

$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \left( \frac{1}{B} \sum_{i \in \mathcal{B}_t} \nabla_{\mathbf{w}} \ell(\mathbf{w}_t; \mathbf{x}_i, y_i) \right)$$

* **គុណសម្បត្តិ៖** រួមបញ្ចូលគុណសម្បត្តិល្អបំផុតនៃ BGD និង SGD៖
  1. ទាញយកល្បឿនគណនាស្របគ្នា (**Parallel Matrix Multiplication**) អតិបរមាលើ GPU/TPU។
  2. វ៉ារ្យង់នៃក្រាដ្យង់ថយចុះតាមកត្តា $\frac{1}{B}$ ធ្វើឱ្យការថយចុះកំហុសមានលំនឹងជាង SGD ឆ្ងាយ។
  3. នៅតែរក្សាកម្រិត Noise សមស្របដែលជួយឱ្យម៉ូដែលរកឃើញ **Flat Minima** (សមត្ថភាព Generalization ល្អលើទិន្នន័យ Test)។
* **ហេតុអ្វីទំហំ Batch Size និយមជ្រើសរើសជាស្វ័យគុណនៃ $2$ ($B \in \{16, 32, 64, 128, 256\}$)?** ដោយសារស្ថាបត្យកម្មអង្គចងចាំ និងអង្គគណនា **CUDA Cores / Tensor Cores** លើ GPU ដំណើរការជាក្រុមពហុគុណនៃ $8, 16, 32$ (Warps) ការប្រើស្វ័យគុណនៃ $2$ ជួយឱ្យការតម្រឹមអង្គចងចាំ (Memory Alignment) មានប្រសិទ្ធភាពខ្ពស់បំផុត។

#### តារាងប្រៀបធៀបប្រភេទ Gradient Descent ទាំង ៣

| លក្ខណៈវិនិច្ឆ័យ | Batch GD (BGD) | Stochastic GD (SGD) | Mini-batch GD |
| :--- | :---: | :---: | :---: |
| **ចំនួនគំរូក្នុង $1$ ជំហាន** | $N$ (ទាំងអស់) | $1$ | $B$ (ឧ. $32, 64, 128$) |
| **ចំនួន Iterations ក្នុង $1$ Epoch** | $1$ | $N$ | $\lceil N / B \rceil$ |
| **ប្រសិទ្ធភាព GPU (Vectorization)** | ខ្ពស់ (តែងាយពេញ VRAM) | ទាបបំផុត | **ខ្ពស់បំផុត (ស្តង់ដារ)** |
| **វ៉ារ្យង់នៃក្រាដ្យង់ (Noise)** | សូន្យ (រលូនឥតខ្ចោះ) | ខ្ពស់ខ្លាំង (រង្គើខ្លាំង) | មធ្យម (លំនឹងល្អ) |
| **សមត្ថភាពគេចពី Saddle Points** | ខ្សោយ | ខ្ពស់ | ល្អប្រសើរ |

---

### ២.៣ វាក្យសព្ទស្នូល និងការលាយទិន្នន័យ (Epochs, Iterations & Shuffling)

* **Epoch៖** ការឆ្លងកាត់ទិន្នន័យហ្វឹកហាត់ទាំងមូល ($N$ គំរូ) ចំនួន **$1$ ជុំពេញ**។
* **Batch Size ($B$)៖** ចំនួនគំរូទិន្នន័យដែលដំណើរការក្នុង Forward/Backward Pass ម្តង។
* **Iteration (Step)៖** ការគណនាក្រាដ្យង់ និងកែសម្រួលប៉ារ៉ាម៉ែត្រចំនួន **$1$ ដង**។ ទំនាក់ទំនងគណិតវិទ្យាគឺ៖
  $$\text{Iterations per Epoch} = \left\lceil \frac{N}{B} \right\rceil, \qquad \text{Total Steps} = \text{Epochs} \times \left\lceil \frac{N}{B} \right\rceil$$
* **ការលាយលំដាប់ទិន្នន័យ (Shuffling)៖** នៅដើមរៀងរាល់ Epoch ត្រូវលាយលំដាប់ទិន្នន័យឡើងវិញជានិច្ច ដើម្បីធានាថា Mini-batch នីមួយៗជាតំណាងចៃដន្យ (Unbiased Estimator) នៃទិន្នន័យទាំងមូល ជៀសវាងការបង្កើតវដ្តលម្អៀងប្រសិនបើទិន្នន័យត្រូវបានតម្រៀបតាមថ្នាក់ ឬកាលបរិច្ឆេទ។

---

### ២.៤ ការបង្កើនល្បឿនដោយ Momentum និង Nesterov Momentum

នៅពេលផ្ទៃកំហុសមានរាងជា **ជ្រលងវែងចង្អៀត (Ill-Conditioned Ravine)** — ពោលគឺចោតខ្លាំងតាមអ័ក្សមួយ និងរាបតាមអ័ក្សមួយទៀត — ក្បួនដោះស្រាយ Gradient Descent ធម្មតានឹងលោតរេឆ្វេងស្តាំ (Oscillate) យ៉ាងខ្លាំងតាមទិសចោត និងរំកិលយឺតណាស់តាមទិសបណ្តោយជ្រលង។

#### ១. SGD with Classical Momentum (Polyak's Heavy Ball)
ស្រមៃដូចកូនបាល់ដែកធ្ងន់មួយដែលរមៀលចុះភ្នំ ដោយសន្សំសំទុះ (Velocity $\mathbf{v}_t$) ពីជំហានមុនៗ។ ទិសដៅដែលរេឆ្វេងស្តាំផ្ទុយគ្នានឹង **លុបលាងគ្នាចោល** ចំណែកទិសដៅដែលស្របគ្នាតាមបណ្តោយជ្រលងនឹង **បូកបន្ថែមល្បឿនកាន់តែលឿន** (ជាទូទៅកំណត់ $\beta \in [0.9, 0.99]$)៖

$$\mathbf{v}_t = \beta \mathbf{v}_{t-1} + \nabla_{\mathbf{w}} L(\mathbf{w}_t)$$
$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \mathbf{v}_t$$

#### ២. Nesterov Accelerated Gradient (NAG)
Nesterov កែលម្អលើ Momentum ដោយ **"ក្រឡេកមើលទៅមុខជាមុន (Look-ahead)"**៖ ជំនួសឱ្យការគណនាក្រាដ្យង់ត្រង់ទីតាំងបច្ចុប្បន្ន $\mathbf{w}_t$ វារំកិលទៅមុខតាមសន្ទុះចាស់ ($\mathbf{w}_t - \eta\beta\mathbf{v}_{t-1}$) រួចគណនាក្រាដ្យង់ត្រង់ទីតាំងនោះ ដើម្បីចាប់ហ្វ្រាំងទាន់ពេលប្រសិនបើជិតឡើងចំណោតវិញ៖

$$\mathbf{v}_t = \beta \mathbf{v}_{t-1} + \nabla_{\mathbf{w}} L(\mathbf{w}_t - \eta \beta \mathbf{v}_{t-1})$$
$$\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \mathbf{v}_t$$

*(ចំណាំ៖ ការផ្សំគំនិតនៃ **Momentum** ជាមួយការកែសម្រួលអត្រារៀនដាច់ដោយឡែកសម្រាប់ប៉ារ៉ាម៉ែត្រនីមួយៗ នឹងបង្កើតបានជា Optimizers ទំនើបដូចជា **RMSprop**, **Adam** និង **AdamW** ដែលយើងនឹងសិក្សាលម្អិតក្នុងជំពូកទី ១០)*។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការប្រៀបធៀប Batch GD, Mini-batch GD និង SGD ជាមួយ NumPy

ឧទាហរណ៍នេះបង្កើតទិន្នន័យសប្បនិម្មិត $y = 4.0 + 3.0 x + \epsilon$ រួចប្រៀបធៀបលទ្ធផល និងល្បឿនគណនារវាងប្រភេទទាំង $3$៖

```python
import time
import numpy as np

# 1. បង្កើតទិន្នន័យសប្បនិម្មិត N = 400 គំរូ (y = 4 + 3x + noise)
rng = np.random.default_rng(42)
N = 400
X_raw = 2.0 * rng.random((N, 1))
y = 4.0 + 3.0 * X_raw + rng.normal(0.0, 0.5, size=(N, 1))
X = np.hstack([np.ones((N, 1)), X_raw])  # [1, x] សម្រាប់ Bias និង Slope

def mse_loss(X_data: np.ndarray, y_data: np.ndarray, w: np.ndarray) -> float:
    return float(np.mean((X_data @ w - y_data) ** 2))

def run_gradient_descent(
    X: np.ndarray,
    y: np.ndarray,
    lr: float = 0.05,
    epochs: int = 40,
    batch_size: int | None = None,
    seed: int = 42
) -> tuple[np.ndarray, list[float], float]:
    local_rng = np.random.default_rng(seed)
    n_samples, n_features = X.shape
    if batch_size is None:
        batch_size = n_samples  # Batch GD

    w = np.zeros((n_features, 1), dtype=np.float64)
    loss_history: list[float] = []

    t0 = time.perf_counter()
    for _ in range(epochs):
        # លាយលំដាប់ទិន្នន័យឡើងវិញរៀងរាល់ Epoch (Shuffling)
        indices = local_rng.permutation(n_samples)
        X_shuf, y_shuf = X[indices], y[indices]

        for start in range(0, n_samples, batch_size):
            X_b = X_shuf[start : start + batch_size]
            y_b = y_shuf[start : start + batch_size]
            # ក្រាដ្យង់នៃ MSE: (2 / B) * X_b^T (X_b w - y_b)
            grad = (2.0 / len(X_b)) * (X_b.T @ (X_b @ w - y_b))
            w -= lr * grad

        loss_history.append(mse_loss(X, y, w))

    elapsed_ms = (time.perf_counter() - t0) * 1000.0
    return w, loss_history, elapsed_ms

# ប្រៀបធៀបទាំង ៣ វិធី (ទម្ងន់ពិតគឺ bias ≈ 4.0, slope ≈ 3.0)
configs = [
    ("Batch GD (B=400)",   N,  0.10),
    ("Mini-batch (B=32)",  32, 0.05),
    ("SGD (B=1)",          1,  0.01),
]
print("=== ប្រៀបធៀបប្រភេទ Gradient Descent ទាំង ៣ (40 Epochs) ===")
for name, b_size, lr in configs:
    w_opt, hist, ms = run_gradient_descent(X, y, lr=lr, epochs=40, batch_size=b_size)
    print(f"{name:18} | b={w_opt[0,0]:.3f}, w={w_opt[1,0]:.3f} | Final MSE: {hist[-1]:.4f} | Time: {ms:5.2f} ms")
```

### ៣.២ ការអនុវត្ត Mini-batch GD + Momentum + Cosine Annealing តាមស្តង់ដារ PyTorch

ក្នុងការអភិវឌ្ឍប្រព័ន្ធ Deep Learning ពិតប្រាកដ យើងប្រើ `DataLoader` សម្រាប់ការចែក Mini-batches និង Shuffling ដោយស្វ័យប្រវត្តិ, `torch.optim.SGD` ជាមួយ `momentum` និង `CosineAnnealingLR` សម្រាប់បន្ថយអត្រារៀន៖

```python
import torch
import torch.nn as nn
from torch.utils.data import TensorDataset, DataLoader

# 1. រៀបចំទិន្នន័យជា PyTorch Dataset និង DataLoader
torch.manual_seed(42)
X_t = torch.rand(400, 1) * 2.0
y_t = 4.0 + 3.0 * X_t + torch.randn(400, 1) * 0.5

dataset = TensorDataset(X_t, y_t)
loader = DataLoader(dataset, batch_size=32, shuffle=True)

# 2. បង្កើតម៉ូដែល, Loss Function, Optimizer (SGD + Nesterov Momentum) និង LR Scheduler
model = nn.Linear(in_features=1, out_features=1)
criterion = nn.MSELoss()
optimizer = torch.optim.SGD(model.parameters(), lr=0.05, momentum=0.9, nesterov=True)
epochs = 30
scheduler = torch.optim.lr_scheduler.CosineAnnealingLR(optimizer, T_max=epochs, eta_min=1e-4)

# 3. វដ្តហ្វឹកហាត់ស្តង់ដារ (PyTorch Training Loop)
for epoch in range(1, epochs + 1):
    epoch_loss = 0.0
    for X_batch, y_batch in loader:
        optimizer.zero_grad()             # ជំហាន ១៖ សម្អាត Gradient ចាស់
        preds = model(X_batch)            # ជំហាន ២៖ Forward Pass
        loss = criterion(preds, y_batch)  # ជំហាន ៣៖ គណនា Loss
        loss.backward()                   # ជំហាន ៤៖ Backward Pass (Autograd)
        optimizer.step()                  # ជំហាន ៥៖ កែសម្រួលប៉ារ៉ាម៉ែត្រ
        epoch_loss += loss.item() * len(X_batch)

    scheduler.step()  # កែសម្រួល Learning Rate ចុងបញ្ចប់នៃរៀងរាល់ Epoch
    if epoch in (1, 10, 20, 30):
        avg_loss = epoch_loss / len(dataset)
        curr_lr = scheduler.get_last_lr()[0]
        print(f"Epoch {epoch:2d}/{epochs} | Avg MSE: {avg_loss:.4f} | Current LR: {curr_lr:.5f}")

print(f"\nPyTorch Learned Parameters -> Bias: {model.bias.item():.3f}, Weight: {model.weight.item():.3f}")
```

### ៣.៣ ការបង្ហាញប្រសិទ្ធភាពនៃ Momentum លើជ្រលងចង្អៀត ($f(x, y) = x^2 + 20y^2$)

អនុគមន៍ $f(x, y) = x^2 + 20y^2$ មានភាពកោងតាមអ័ក្ស $y$ ចោតជាងអ័ក្ស $x$ ដល់ $20$ ដង (Ill-conditioned Valley) ដែលបង្ហាញយ៉ាងច្បាស់ពីអានុភាពនៃ Momentum៖

```python
import numpy as np

def grad_valley(w: np.ndarray) -> np.ndarray:
    # df/dx = 2x, df/dy = 40y
    return np.array([2.0 * w[0], 40.0 * w[1]])

def optimize_valley(lr: float, momentum: float, steps: int = 40) -> tuple[np.ndarray, float]:
    w = np.array([10.0, 2.0], dtype=np.float64)
    v = np.zeros_like(w)
    for _ in range(steps):
        g = grad_valley(w)
        v = momentum * v + g
        w = w - lr * v
    final_val = float(w[0]**2 + 20.0 * w[1]**2)
    return w, final_val

w_plain, loss_plain = optimize_valley(lr=0.04, momentum=0.0, steps=40)
w_mom, loss_mom = optimize_valley(lr=0.04, momentum=0.8, steps=40)

print(f"Plain GD (40 steps)    -> w = {np.round(w_plain, 4)} | f(w) = {loss_plain:.6f}")
print(f"Momentum GD (40 steps) -> w = {np.round(w_mom, 4)} | f(w) = {loss_mom:.6f}")
```

* **ការសង្កេត៖** ក្នុងចំនួន $40$ ជំហានដូចគ្នា និងអត្រារៀនដូចគ្នា (`lr=0.04`), Gradient Descent ធម្មតានៅសល់កំហុស `f(w) ≈ 0.128` ព្រោះវាដើរយឺតតាមអ័ក្ស $x$ ចំណែក **Momentum GD** ឈានទៅដល់ចំណុចអប្បបរមាពិត `[0, 0]` ដោយកំហុសជិតសូន្យ (`f(w) < 0.0001`)។

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Gradient Descent** កែសម្រួលប៉ារ៉ាម៉ែត្រតាមទិសដៅផ្ទុយនឹងក្រាដ្យង់ $\mathbf{w}_{t+1} = \mathbf{w}_t - \eta \nabla L(\mathbf{w}_t)$ ដោយ **Learning Rate ($\eta$)** និង **LR Scheduling** (ដូចជា Cosine Annealing) ជាកត្តាកំណត់ល្បឿន និងស្ថិរភាពនៃការរួមគ្នា។
* **Batch GD** សុក្រឹតតែយឺតនិងស៊ី VRAM; **SGD** លឿនតែរង្គើខ្លាំងនិងមិនប្រើកម្លាំង GPU; ចំណែក **Mini-batch GD** (ទំហំ Batch ជាស្វ័យគុណនៃ $2$) គឺជាស្តង់ដារឧស្សាហកម្មសម្រាប់ Deep Learning។
* **ការលាយទិន្នន័យ (Shuffling)** នៅដើមរៀងរាល់ Epoch ធានាថាការប៉ាន់ស្មានក្រាដ្យង់គ្មានភាពលម្អៀង ហើយ **Momentum / Nesterov Momentum** ជួយលុបបំបាត់ការរេឆ្វេងស្តាំក្នុងជ្រលងចង្អៀត និងបង្កើនល្បឿនហ្វឹកហាត់យ៉ាងខ្លាំង។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ឧបមាថាអ្នកមានសំណុំទិន្នន័យហ្វឹកហាត់ចំនួន $N = 10,000$ គំរូ ហើយអ្នកជ្រើសរើស `batch_size = 64` និងហ្វឹកហាត់ចំនួន `epochs = 15` (ដោយមិនបោះចោល Batch ចុងក្រោយដែលមិនពេញ `drop_last=False`)។
   * ក) តើ $1$ Epoch មានប៉ុន្មាន Iterations?
   * ខ) តើម៉ូដែលនឹងធ្វើការកែសម្រួលប៉ារ៉ាម៉ែត្រ (Total Iterations) សរុបប៉ុន្មានដងពេញវគ្គហ្វឹកហាត់?
2. ហេតុអ្វីបានជាការលាយលំដាប់ទិន្នន័យ (**Shuffling**) មុនពេលចែក Mini-batches ក្នុងរៀងរាល់ Epoch មានសារៈសំខាន់ខ្លាំង? តើនឹងមានអ្វីកើតឡើងចំពោះក្រាដ្យង់ និងទម្ងន់ម៉ូដែលប្រសិនបើទិន្នន័យត្រូវបានតម្រៀបតាមថ្នាក់ (ឧ. $500$ ជួរដំបូងសុទ្ធតែ Class `0` និង $500$ ជួរក្រោយសុទ្ធតែ Class `1`) ហើយយើងកំណត់ `shuffle=False`?
3. ហេតុអ្វីបានជាវិស្វករ Deep Learning និយមជ្រើសរើសទំហំ Mini-batch ជាស្វ័យគុណនៃ $2$ (ដូចជា $32, 64, 128, 256$) ជំនួសឱ្យលេខគត់ធម្មតាដូចជា $50$ ឬ $100$?
4. ពន្យល់ពីភាពខុសគ្នារវាង **Classical Momentum** និង **Nesterov Momentum (NAG)**។ ហេតុអ្វីបានជា Momentum ជួយដោះស្រាយបញ្ហាជ្រលងចង្អៀត (Ill-conditioned Valley)?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Learning Rate Divergence)៖** និស្សិតម្នាក់អនុវត្ត Gradient Descent ដើម្បីរកតម្លៃអប្បបរមានៃអនុគមន៍ $f(x) = x^2$ ចាប់ផ្តើមពី $x_0 = 2.0$ ប៉ុន្តែលទ្ធផលបែរជាកើនឡើងធំឡើងៗរហូតលោត `inf` និង `nan`៖

```python
x = 2.0
lr = 1.2
for step in range(1, 6):
    grad = 2.0 * x
    x = x - lr * grad
    print(f"Step {step}: x = {x:.3f}, loss = {x**2:.3f}")
```

* **សំណួរ៖**
  1. គណនាដោយដៃនូវតម្លៃ $x$ នៅជំហានទី $1$ និងទី $2$ ដើម្បីពន្យល់ពីមូលហេតុដែលកំហុសកើនឡើងជំនួសឱ្យការថយចុះ។
  2. ចំពោះអនុគមន៍ $f(x) = x^2$ តើអត្រារៀន $\eta$ ត្រូវស្ថិតក្នុងចន្លោះណាដើម្បីធានាថាក្បួនដោះស្រាយរួមគ្នាទៅរក $x^* = 0$?

**ករណីទី ២ (Training Loop មិនចុះកំហុស និងផ្ទុះ Loss ក្នុង PyTorch)៖** និស្សិតម្នាក់សរសេរ PyTorch Mini-batch Training Loop ខាងក្រោម ប៉ុន្តែតម្លៃ Loss រង្គើខ្លាំងខុសប្រក្រតី ហើយក្រោយមកផ្ទុះជា `nan`៖

```python
for epoch in range(20):
    for X_batch, y_batch in loader:
        preds = model(X_batch)
        loss = criterion(preds, y_batch)
        loss.backward()
        optimizer.step()
```

* **សំណួរ៖** តើបន្ទាត់កូដសំខាន់មួយណាដែលនិស្សិតភ្លេចសរសេរក្នុង Loop នេះ? ហេតុអ្វីបានជាការភ្លេចបន្ទាត់នោះធ្វើឱ្យក្រាដ្យង់កើនឡើងធំហួសហេតុ?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការពិសោធន៍ឥទ្ធិពលនៃ Learning Rate លើ Mini-batch GD)៖**
   * ប្រើទិន្នន័យ និងអនុគមន៍ `run_gradient_descent` ក្នុងផ្នែក ៣.១ ដើម្បីដំណើរការ Mini-batch GD (`batch_size=32`, `epochs=40`) ជាមួយតម្លៃអត្រារៀនចំនួន $4$ ផ្សេងគ្នា៖ `lr = 0.001`, `lr = 0.01`, `lr = 0.05` និង `lr = 0.8`។
   * កត់ត្រា `loss_history` នៃករណីទាំង $4$ រួចបង្ហាញតារាងប្រៀបធៀប Loss នៅ Epoch ទី $1, 10, 20, 40$ (និងគូសក្រាហ្វជាមួយ `matplotlib` បើអាច) ដើម្បីសន្និដ្ឋានពីអត្រារៀនល្អបំផុត។
2. **លំហាត់ទី ២ (ការប្រៀបធៀបល្បឿន Convergence នៃ SGD ធៀបនឹង Momentum និង Nesterov ក្នុង PyTorch)៖**
   * កំណត់អនុគមន៍ជ្រលងចង្អៀត $f(x, y) = 0.5 x^2 + 25 y^2$ ដោយចាប់ផ្តើមពីចំណុច $(x_0, y_0) = (8.0, 2.0)$ និងប្រើ `lr = 0.03` ចំនួន $50$ ជំហាន។
   * ប្រើ `torch.optim.SGD` ដើម្បីប្រៀបធៀបការថយចុះនៃ $f(x, y)$ សម្រាប់ $3$ ករណី៖
     * ក) `momentum=0.0` (Plain GD)
     * ខ) `momentum=0.85, nesterov=False` (Classical Momentum)
     * គ) `momentum=0.85, nesterov=True` (Nesterov Momentum)
   * រាប់ចំនួនជំហានដំបូងដែលវិធីនីមួយៗអាចបន្ថយកំហុសឱ្យតូចជាង $10^{-3}$។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា Iterations៖
   * **ក)** $\text{Iterations per Epoch} = \left\lceil \frac{10,000}{64} \right\rceil = \lceil 156.25 \rceil = 157$ Iterations (មាន $156$ Batches ទំហំ $64$ និង $1$ Batch ចុងក្រោយទំហំ $16$)។
   * **ខ)** $\text{Total Iterations} = 15 \times 157 = 2,355$ ដង។
2. ប្រសិនបើមិនលាយទិន្នន័យ (`shuffle=False`) ពាក់កណ្តាលដំបូងនៃ Epoch ម៉ូដែលនឹងឃើញតែ Class `0` ហើយកែសម្រួលទម្ងន់ឱ្យទស្សន៍ទាយតែ `0` បន្ទាប់មកពាក់កណ្តាលក្រោយឃើញតែ Class `1` ហើយលុបអ្វីដែលបានរៀនពីមុនចោលដើម្បីទស្សន៍ទាយតែ `1`។ នេះបណ្តាលឱ្យការហ្វឹកហាត់រេចុះឡើងមិនរួមគ្នា និងបង្កើតភាពលម្អៀងធ្ងន់ធ្ងរ (Biased Gradient Estimates)។
3. អង្គគណនា GPU (CUDA Warps = $32$ threads, Tensor Cores = ប្លុក $8 \times 8$ ឬ $16 \times 16$) និងប្រព័ន្ធផ្ទុកអង្គចងចាំ VRAM ដំណើរការជាទំហំប្លុកស្វ័យគុណនៃ $2$។ ការប្រើ $B = 32, 64, 128, 256$ កាត់បន្ថយកាកសំណល់អង្គចងចាំ (Padding Overhead) និងបង្កើនល្បឿនគណនាប្រចាំវិនាទី (Throughput) បានខ្ពស់បំផុត។
4. **Classical Momentum** គណនាក្រាដ្យង់ត្រង់ទីតាំងបច្ចុប្បន្ន $\mathbf{w}_t$ រួចបូកនឹងសន្ទុះចាស់ ចំណែក **Nesterov Momentum** រំកិលទៅមុខតាមសន្ទុះចាស់សិន ($\mathbf{w}_t - \eta\beta\mathbf{v}_{t-1}$) រួចទើបគណនាក្រាដ្យង់ ដើម្បីបន្ថយការ Overshoot។ Momentum ជួយដោះស្រាយជ្រលងចង្អៀតព្រោះសមាសភាគក្រាដ្យង់ដែលរេឆ្វេងស្តាំមានសញ្ញាឆ្លាស់គ្នា (ដកលុបគ្នាពេលបូកបង្គរ) ខណៈសមាសភាគតាមបណ្តោយជ្រលងមានសញ្ញាដូចគ្នា (បូកគុណល្បឿនកាន់តែលឿន)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖**
   * រូបមន្តកែសម្រួលសម្រាប់ $f(x) = x^2$ គឺ $x_{t+1} = x_t - \eta (2x_t) = (1 - 2\eta)x_t$។ ជាមួយ $\eta = 1.2$ យើងបាន $(1 - 2.4) = -1.4$៖
     * ជំហានទី $1$: $x_1 = (-1.4)(2.0) = -2.800 \implies \text{Loss} = 7.840$
     * ជំហានទី $2$: $x_2 = (-1.4)(-2.8) = +3.920 \implies \text{Loss} = 15.366$
     ដោយសារ $|1 - 2\eta| = 1.4 > 1$ តម្លៃ $|x_t|$ ពង្រីកធំឡើង $1.4$ ដងរៀងរាល់ជំហាន (Divergence)។
   * ដើម្បីឱ្យរួមគ្នាទៅរក $0$ ត្រូវមាន $|1 - 2\eta| < 1 \iff -1 < 1 - 2\eta < 1 \iff \mathbf{0 < \eta < 1}$។ *(ចំណាំ៖ ត្រង់ $\eta = 0.5$ វាឈានដល់ $x^* = 0$ ក្នុងតែ $1$ ជំហានគត់)*។
2. **ករណីទី ២៖** និស្សិតភ្លេចសរសេរបន្ទាត់ **`optimizer.zero_grad()`** មុនពេលហៅ `loss.backward()`។ ដោយសារ PyTorch បូកបង្គរ (Accumulate) ក្រាដ្យង់រៀងរាល់ Iteration តម្លៃក្រាដ្យង់នឹងកើនឡើងធំឡើងៗឥតឈប់ឈរ ធ្វើឱ្យជំហានកែសម្រួលប៉ារ៉ាម៉ែត្រផ្ទុះ Overshoot ដល់ `nan`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ពិសោធន៍ឥទ្ធិពលនៃ Learning Rate លើ Mini-batch GD ---
rng = np.random.default_rng(42)
N = 400
X_raw = 2.0 * rng.random((N, 1))
y = 4.0 + 3.0 * X_raw + rng.normal(0.0, 0.5, size=(N, 1))
X = np.hstack([np.ones((N, 1)), X_raw])

def mini_batch_gd(X: np.ndarray, y: np.ndarray, lr: float, epochs: int = 40, batch_size: int = 32) -> list[float]:
    local_rng = np.random.default_rng(42)
    w = np.zeros((X.shape[1], 1))
    history = []
    for _ in range(epochs):
        idx = local_rng.permutation(len(X))
        X_s, y_s = X[idx], y[idx]
        for s in range(0, len(X), batch_size):
            Xb, yb = X_s[s : s + batch_size], y_s[s : s + batch_size]
            grad = (2.0 / len(Xb)) * (Xb.T @ (Xb @ w - yb))
            w -= lr * grad
        loss = float(np.mean((X @ w - y) ** 2))
        history.append(loss)
    return history

print("=== Lab 1: Learning Rate Comparison (Mini-batch B=32) ===")
for lr in [0.001, 0.01, 0.05, 0.8]:
    hist = mini_batch_gd(X, y, lr=lr, epochs=40)
    print(f"lr={lr:5.3f} | Ep1: {hist[0]:8.4f} | Ep10: {hist[9]:8.4f} | Ep20: {hist[19]:8.4f} | Ep40: {hist[39]:8.4f}")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Plain SGD vs Momentum vs Nesterov លើជ្រលងចង្អៀត ---
def run_valley_torch(momentum: float, nesterov: bool, lr: float = 0.03, steps: int = 50) -> tuple[float, int | None]:
    w = torch.tensor([8.0, 2.0], dtype=torch.float64, requires_grad=True)
    opt = torch.optim.SGD([w], lr=lr, momentum=momentum, nesterov=nesterov)
    reached_step = None

    for step in range(1, steps + 1):
        opt.zero_grad()
        loss = 0.5 * w[0]**2 + 25.0 * w[1]**2
        if reached_step is None and loss.item() < 1e-3:
            reached_step = step
        loss.backward()
        opt.step()

    final_loss = float((0.5 * w[0]**2 + 25.0 * w[1]**2).item())
    return final_loss, reached_step

print("\n=== Lab 2: Valley Optimization (f(x, y) = 0.5x^2 + 25y^2, lr=0.03, 50 steps) ===")
for label, mom, nest in [
    ("Plain GD (mom=0.0)     ", 0.0,  False),
    ("Classical Mom (mom=0.85)", 0.85, False),
    ("Nesterov Mom  (mom=0.85)", 0.85, True),
]:
    f_loss, hit_step = run_valley_torch(momentum=mom, nesterov=nest)
    step_str = f"Step {hit_step}" if hit_step is not None else "Not reached (>50)"
    print(f"{label} | Final Loss: {f_loss:.6f} | First < 1e-3: {step_str}")
```