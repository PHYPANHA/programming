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

# ផ្នែកទី ៤៖ Deep Learning និងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត (១០០ ម៉ោង)

## ជំពូកទី ១០៖ គ្រឹះនៃបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត, MLP, Backpropagation និង PyTorch (៣៥ ម៉ោង)

### មេរៀនទី ១០.១៖ គ្រឹះនៃបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត៖ Perceptron, Multi-Layer Perceptron (MLP), អនុគមន៍សកម្ម (Activation Functions) និង Universal Approximation Theorem

*(Foundations of Artificial Neural Networks: Perceptron, MLP, Activation Functions, and Universal Approximation Theorem)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`torch`, `torch.nn`, `torch.nn.functional`), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីស្ថាបត្យកម្មនៃ Perceptron តែមួយគ្រាប់** ($z = \mathbf{w}^T\mathbf{x} + b$), ដែនកំណត់នៃភាពអាចបំបែកលីនែអ៊ែរ (**Linear Separability**) និងមូលហេតុគណិតវិទ្យាដែល Perceptron តែមួយស្រទាប់ **មិនអាចដោះស្រាយបញ្ហា XOR** បានឡើយ។
2. **រចនា និងគណនាជំហាន Forward Pass នៃ Multi-Layer Perceptron (MLP)** ជាទម្រង់ម៉ាទ្រីស Vectorized ($\mathbf{Z}^{[l]} = \mathbf{A}^{[l-1]}\mathbf{W}^{[l]T} + \mathbf{b}^{[l]}$), រាប់ចំនួនប៉ារ៉ាម៉ែត្រសរុប (Parameter Counting) និងស្រាយបញ្ជាក់ពីមូលហេតុដែល **អនុគមន៍សកម្មមិនមែនលីនែអ៊ែរ (Non-Linear Activations)** មានភាពចាំបាច់ដាច់ខាត។
3. **ប្រៀបធៀប និងជ្រើសរើសអនុគមន៍សកម្ម (Activation Functions)** សមស្របតាមស្ថាបត្យកម្ម រួមមាន **Sigmoid**, **Tanh**, **ReLU**, **Leaky ReLU**, **GELU** (Transformers/GPT) និង **SiLU/Swish** (Llama/Modern LLMs) ព្រមទាំងយល់ដឹងពី **Universal Approximation Theorem** និងគុណសម្បត្តិនៃជម្រៅបណ្តាញ (**Depth vs. Width**)។
4. **សរសេរកូដ PyTorch តាមស្តង់ដារវិជ្ជាជីវៈ (`nn.Module`)** ដើម្បីដោះស្រាយបញ្ហា XOR, ប្រៀបធៀបលំហូរក្រាដ្យង់ (Gradient Flow) នៃ Activation Functions ផ្សេងៗលើបណ្តាញជ្រៅ និងហ្វឹកហាត់ MLP Classifier លើទិន្នន័យមិនមែនលីនែអ៊ែរ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងផ្នែកទី ៣ (ជំពូកទី ៧–៩) យើងបានសិក្សាពីម៉ូដែល Machine Learning ក្លាស៊ីក (Logistic Regression, SVM, XGBoost, LightGBM) ដែលពូកែលើទិន្នន័យតារាង ប៉ុន្តែពឹងផ្អែកខ្លាំងលើ **Manual Feature Engineering** (មនុស្សជាអ្នករចនា Features ដោយដៃ)។ នៅក្នុង **ផ្នែកទី ៤៖ Deep Learning** នេះ បណ្តាញសរសៃប្រសាទសិប្បនិម្មិត (**Artificial Neural Networks — ANNs**) មានសមត្ថភាពធ្វើ **Representation Learning** — ពោលគឺរៀនទាញយកលក្ខណៈពិសេសតាមឋានានុក្រមដោយស្វ័យប្រវត្តិ (ពីភីកសែល $\to$ គែម $\to$ រាង $\to$ វត្ថុ; ឬពីពាក្យ $\to$ អត្ថន័យប្រយោគ $\to$ ការវែកញែកហេតុផលក្នុង LLMs)។

### ២.១ ពីណឺរ៉ូនជីវសាស្ត្រ ទៅជា Perceptron និងបញ្ហា XOR

**Perceptron** (បង្កើតដោយ Frank Rosenblatt ឆ្នាំ ១៩៥៨) គឺជាគំរូគណិតវិទ្យាដំបូងបំផុតនៃណឺរ៉ូនសិប្បនិម្មិត៖
1. ទទួលវ៉ិចទ័រទិន្នន័យបញ្ចូល $\mathbf{x} = [x_1, x_2, \dots, x_d]^T \in \mathbb{R}^d$។
2. គណនាផលបូកទម្ងន់បូកលម្អៀង (Pre-activation / Logit)៖
   $$z = \sum_{j=1}^{d} w_j x_j + b = \mathbf{w}^T \mathbf{x} + b$$
3. បញ្ជូន $z$ ឆ្លងកាត់អនុគមន៍កាំជណ្តើរ (Heaviside Step Function) ដើម្បីបញ្ចេញលទ្ធផល $\hat{y} \in \{0, 1\}$៖
   $$\hat{y} = \begin{cases} 1 & \text{បើ } z \ge 0 \\ 0 & \text{បើ } z < 0 \end{cases}$$

#### ដែនកំណត់ជាប្រវត្តិសាស្ត្រ៖ បញ្ហា XOR (Minsky & Papert, 1969)
Perceptron តែមួយគ្រាប់បង្កើតបានតែព្រំដែនសម្រេចចិត្តជា **បន្ទាត់ត្រង់តែមួយ (Single Linear Hyperplane** $\mathbf{w}^T\mathbf{x} + b = 0$**)** ប៉ុណ្ណោះ៖
* វាអាចដោះស្រាយតក្កវិជ្ជា **AND** និង **OR** បានយ៉ាងងាយ ព្រោះចំណុចទាំង $4$ អាចបំបែកដាច់ដោយបន្ទាត់ត្រង់ $1$។
* ប៉ុន្តែវា **មិនអាចដោះស្រាយតក្កវិជ្ជា XOR (Exclusive OR)** បានឡើយ៖
  $$(0, 0) \to 0, \quad (1, 1) \to 0, \quad (0, 1) \to 1, \quad (1, 0) \to 1$$
  ព្រោះគ្មានបន្ទាត់ត្រង់ណាមួយក្នុងប្លង់ $2\text{D}$ ដែលអាចកាត់ញែកគូអង្កត់ទ្រូង $\{(0,0), (1,1)\}$ ចេញពី $\{(0,1), (1,0)\}$ បានឡើយ! **ដំណោះស្រាយគឺការតភ្ជាប់ណឺរ៉ូនច្រើនស្រទាប់ (Multi-Layer Perceptron — MLP)** ដែលបំប្លែងលំហទិន្នន័យតាមស្រទាប់លាក់កំបាំង (Hidden Layer) ឱ្យក្លាយជាអាចបំបែកលីនែអ៊ែរបាននៅស្រទាប់ចុងក្រោយ!

---

### ២.២ ស្ថាបត្យកម្ម Multi-Layer Perceptron (MLP) និង Vectorized Forward Pass

**MLP** (ឬ Feedforward Neural Network — FFN) ផ្សំឡើងពីស្រទាប់តភ្ជាប់ពេញលេញ (**Fully Connected / Dense / Linear Layers**) តម្រៀបជាជួរ៖
1. **Input Layer (ស្រទាប់បញ្ចូល)៖** ទទួលវ៉ិចទ័រទិន្នន័យ $\mathbf{A}^{[0]} = \mathbf{X} \in \mathbb{R}^{B \times d_{\text{in}}}$ (Batch Size $= B$)។
2. **Hidden Layers (ស្រទាប់លាក់កំបាំង** $l = 1, \dots, L - 1$**)៖** ស្រទាប់នីមួយៗមានណឺរ៉ូនចំនួន $n_l$ រៀនតំណាងទិន្នន័យកម្រិតខ្ពស់ជាបន្តបន្ទាប់។
3. **Output Layer (ស្រទាប់បញ្ចេញ** $l = L$**)៖** ផ្តល់លទ្ធផលទស្សន៍ទាយ $\hat{\mathbf{Y}}$។

```
  Input Layer (d=3)      Hidden Layer 1 (n1=4)     Hidden Layer 2 (n2=3)    Output Layer (K=2)
     ( x1 ) ───────────┬───► ( h1 ) ──────────────┬───► ( h'1 ) ──────────┬───► ( z1 )
     ( x2 ) ───────────┼───► ( h2 ) ──────────────┼───► ( h'2 ) ──────────┼───► ( z2 )
     ( x3 ) ───────────┼───► ( h3 ) ──────────────┼───► ( h'3 ) ──────────┘
                       └───► ( h4 ) ──────────────┘
               W^[1] (4x3)              W^[2] (3x4)              W^[3] (2x3)
               + ReLU/GELU              + ReLU/GELU             (Raw Logits)
```

#### ១. សមីការ Vectorized Forward Pass សម្រាប់ Mini-Batch ទំហំ $B$
សម្រាប់ស្រទាប់ទី $l \in \{1, \dots, L\}$ ដែលមានម៉ាទ្រីសទម្ងន់ $\mathbf{W}^{[l]} \in \mathbb{R}^{n_l \times n_{l-1}}$ (ទម្រង់ស្តង់ដារ `nn.Linear(n_{l-1}, n_l)` ក្នុង PyTorch) និងវ៉ិចទ័រលម្អៀង $\mathbf{b}^{[l]} \in \mathbb{R}^{n_l}$៖

$$\mathbf{Z}^{[l]} = \mathbf{A}^{[l-1]} \left(\mathbf{W}^{[l]}\right)^T + \mathbf{b}^{[l]} \in \mathbb{R}^{B \times n_l}$$

$$\mathbf{A}^{[l]} = g^{[l]}\!\left(\mathbf{Z}^{[l]}\right) \in \mathbb{R}^{B \times n_l}$$

#### ២. ការរាប់ចំនួនប៉ារ៉ាម៉ែត្រសរុប (Parameter Counting)
ស្រទាប់ `nn.Linear(n_in, n_out)` នីមួយៗមានប៉ារ៉ាម៉ែត្រដែលត្រូវហ្វឹកហាត់សរុប៖

$$\text{Params}(l) = \underbrace{(n_{l-1} \times n_l)}_{\text{Weights } \mathbf{W}^{[l]}} + \underbrace{n_l}_{\text{Bias } \mathbf{b}^{[l]}}$$

*ឧទាហរណ៍៖* MLP ដែលមានរចនាសម្ព័ន្ធ `Input(10) -> Hidden1(64) -> Hidden2(32) -> Output(3)` មានប៉ារ៉ាម៉ែត្រសរុប៖
$$(10 \times 64 + 64) + (64 \times 32 + 32) + (32 \times 3 + 3) = 704 + 2,080 + 99 = \mathbf{2,883 \text{ parameters}}$$

#### ៣. ហេតុអ្វីអនុគមន៍សកម្មមិនមែនលីនែអ៊ែរ ($g^{[l]}$) មានភាពចាំបាច់ដាច់ខាត? (Linear Collapse Proof)
ប្រសិនបើយើងភ្លេចដាក់អនុគមន៍សកម្មមិនមែនលីនែអ៊ែរ (ពោលគឺ $g(z) = z$) នោះបណ្តាញជ្រៅ $2$ ស្រទាប់ (ឬ $100$ ស្រទាប់!) នឹងរួមរលាយក្លាយជា **បម្លែងលីនែអ៊ែរតែ $1$ ស្រទាប់គត់**៖

$$\hat{\mathbf{y}} = \mathbf{W}^{[2]}\!\left(\mathbf{W}^{[1]}\mathbf{x} + \mathbf{b}^{[1]}\right) + \mathbf{b}^{[2]} = \underbrace{\left(\mathbf{W}^{[2]}\mathbf{W}^{[1]}\right)}_{\mathbf{W}_{\text{eff}}} \mathbf{x} + \underbrace{\left(\mathbf{W}^{[2]}\mathbf{b}^{[1]} + \mathbf{b}^{[2]}\right)}_{\mathbf{b}_{\text{eff}}}$$

ដូច្នេះ ដោយគ្មាន Non-Linear Activation បណ្តាញជ្រៅ $100$ ស្រទាប់គ្មានសមត្ថភាពអ្វីលើសពី Linear/Logistic Regression តែ $1$ ស្រទាប់ឡើយ!

---

### ២.៣ ទ្រឹស្ដីបទប៉ាន់ស្មានសកល (Universal Approximation Theorem) និង Depth vs. Width

> **Universal Approximation Theorem (Cybenko, 1989; Hornik, 1991)៖**
> បណ្តាញសរសៃប្រសាទ Feedforward ដែលមាន **ស្រទាប់លាក់កំបាំងតែ $1$ ស្រទាប់ (Single Hidden Layer)** ជាមួយអនុគមន៍សកម្មមិនមែនលីនែអ៊ែរមិនមែនពហុធា អាចប៉ាន់ស្មាន **គ្រប់អនុគមន៍ជាប់ (Continuous Function)** $f: [0, 1]^d \to \mathbb{R}^m$ ណាមួយក៏បានដោយភាពសុក្រឹតជិតឥតខ្ចោះ ($\epsilon > 0$) **ដរាបណាមានចំនួនណឺរ៉ូន (Width) គ្រប់គ្រាន់**។

**ប៉ុន្តែហេតុអ្វី Deep Learning ប្រើបណ្តាញ "ជ្រៅ (Deep)" ជំនួសឱ្យ "រាក់តែធំទូលាយ (Shallow & Wide)"?**
1. **ប្រសិទ្ធភាពអិចស្ប៉ូណង់ស្យែលនៃជម្រៅ (Exponential Expressivity of Depth)៖** ដើម្បីតំណាងអនុគមន៍ស្មុគស្មាញដូចរូបភាព ឬភាសា បណ្តាញរាក់ $1$ ស្រទាប់អាចត្រូវការណឺរ៉ូនរាប់ពាន់លាន ($O(2^d)$) និងទិន្នន័យហ្វឹកហាត់ច្រើនហួសហេតុ ខណៈបណ្តាញជ្រៅ ($L$ ស្រទាប់) រៀនបំបែកលក្ខណៈតាម **ឋានានុក្រម (Hierarchical Composition)** ដោយប្រើប៉ារ៉ាម៉ែត្រតិចជាងរាប់លានដង!
2. **សមត្ថភាព Generalization ល្អជាង៖** ទិន្នន័យពិភពពិតមានរចនាសម្ព័ន្ធជាឋានានុក្រមស្រាប់ (ពាក្យ $\to$ ឃ្លា $\to$ ប្រយោគ $\to$ កថាខណ្ឌ) ដែលត្រូវគ្នាដោយធម្មជាតិនឹងស្ថាបត្យកម្មជ្រៅៗ។

---

### ២.៤ អនុគមន៍សកម្ម (Activation Functions) សម្រាប់ Hidden Layers និង Output Layer

#### ១. តារាងប្រៀបធៀបអនុគមន៍សកម្មស្នូលទាំង ៦ សម្រាប់ Hidden Layers

| អនុគមន៍សកម្ម | រូបមន្ត $g(z)$ | ដេរីវេ $g'(z)$ | គុណសម្បត្តិ និងគុណវិបត្តិស្នូល | ការប្រើប្រាស់ក្នុង AI ទំនើប |
| :--- | :--- | :--- | :--- | :--- |
| **Sigmoid** | $\sigma(z) = \frac{1}{1 + e^{-z}}$ | $\sigma(z)(1 - \sigma(z))$ | ទិន្នផល $(0, 1)$, **ឆ្អែតខ្លាំង (Saturation)** ពេល $\vert z \vert > 5$ និង $g'(z) \le 0.25 \implies$ **Vanishing Gradient**; មិន Zero-Centered | Output នៃ Binary Classification, Gates ក្នុង LSTM (កម្រប្រើក្នុង Hidden Layer ទៀតហើយ) |
| **Tanh** | $\frac{e^z - e^{-z}}{e^z + e^{-z}}$ | $1 - \tanh^2(z)$ | ទិន្នផល $(-1, 1)$, **Zero-Centered** (ល្អជាង Sigmoid), ប៉ុន្តែនៅតែមាន **Vanishing Gradient** ពេល $\vert z \vert$ ធំ | RNNs / LSTMs, អនុគមន៍គោលនយោបាយ RL |
| **ReLU** | $\max(0, z)$ | $\begin{cases} 1 & z > 0 \\ 0 & z < 0 \end{cases}$ | **លឿនបំផុត**, គ្មាន Saturation ផ្នែកវិជ្ជមាន, បង្កើត Sparsity; **គុណវិបត្តិ៖ Dying ReLU** (ណឺរ៉ូនងាប់ជាប់ $0$ រហូតបើ $z < 0$ គ្រប់គំរូ) | **Default ស្តង់ដារ** សម្រាប់ CNNs (ResNet) និង MLPs ទូទៅ |
| **Leaky ReLU** | $\max(\alpha z, z)$ ($\alpha = 0.01$) | $\begin{cases} 1 & z > 0 \\ \alpha & z < 0 \end{cases}$ | **ដោះស្រាយបញ្ហា Dying ReLU** ដោយរក្សាចំណោតតូច $\alpha$ ផ្នែកអវិជ្ជមាន (PReLU រៀន $\alpha$ ជាប៉ារ៉ាម៉ែត្រ) | GANs, Deep CNNs ពេលជួប Dying ReLU |
| **GELU** | $z \cdot \Phi(z) \approx \frac{z}{2}\!\left[1 + \tanh\!\left(\sqrt{\frac{2}{\pi}}(z + 0.044715z^3)\right)\right]$ | រលូនគ្រប់ទីកន្លែង | រលូន (Smooth Non-Monotonic), គ្មានជ្រុងស្រួចត្រង់ $0$, ផ្តល់លំហូរក្រាដ្យង់ល្អឥតខ្ចោះ | **Transformers (BERT, GPT-2/3/4, ViT)** |
| **SiLU / Swish** | $z \cdot \sigma(z) = \frac{z}{1 + e^{-z}}$ | $\sigma(z)\big(1 + z(1 - \sigma(z))\big)$ | រលូន, គ្មានព្រំដែនលើ មានព្រំដែនក្រោម, លឿនជាង GELU បន្តិច | **Modern LLMs (Llama 3, Qwen, Mistral — SwiGLU)** |

#### ២. ការជ្រើសរើស Output Layer Activation និង Loss Function ឱ្យត្រូវគូគ្នា (ស្តង់ដារ PyTorch)

| ភារកិច្ច (Task) | ចំនួន Output Neurons | Output Activation ក្នុង `forward()` | Loss Function ក្នុង PyTorch (Numerical Stability!) |
| :--- | :---: | :--- | :--- |
| **Regression** ($y \in \mathbb{R}$) | $1$ (ឬ $m$) | **គ្មាន (Identity / Raw Linear)** | `nn.MSELoss()` ឬ `nn.L1Loss()` / `nn.HuberLoss()` |
| **Binary Classification** | $1$ | **គ្មាន (Raw Logit)** *(ប្រើ `torch.sigmoid` តែពេល Inference!)* | **`nn.BCEWithLogitsLoss()`** (ផ្សំ Sigmoid + BCE មានស្ថិរភាពតួលេខខ្ពស់!) |
| **Multi-Class Classification** | $K$ | **គ្មាន (Raw Logits)** *(ប្រើ `F.softmax` តែពេល Inference!)* | **`nn.CrossEntropyLoss()`** (ផ្សំ LogSoftmax + NLLLoss!) |
| **Multi-Label Classification** | $K$ | **គ្មាន (Raw Logits)** | **`nn.BCEWithLogitsLoss()`** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install torch scikit-learn numpy`)*

### ៣.១ ការដោះស្រាយបញ្ហា XOR៖ Single Linear Perceptron (បរាជ័យ) ធៀបនឹង 2-Layer MLP (ជោគជ័យ ១០០%)

```python
import torch
import torch.nn as nn

torch.manual_seed(42)

# ១. ទិន្នន័យតក្កវិជ្ជា XOR (4 ចំណុចក្នុង 2D — មិនអាចបំបែកដោយបន្ទាត់ត្រង់ ១ បានទេ!)
X_xor = torch.tensor([[0.0, 0.0], [0.0, 1.0], [1.0, 0.0], [1.0, 1.0]], dtype=torch.float32)
y_xor = torch.tensor([[0.0], [1.0], [1.0], [0.0]], dtype=torch.float32)

# ម៉ូដែលទី ១៖ Single-Layer Linear Perceptron (គ្មាន Hidden Layer)
linear_model = nn.Linear(2, 1)

# ម៉ូដែលទី ២៖ 2-Layer MLP ជាមួយ Non-Linear Activation (GELU / Tanh / ReLU)
mlp_model = nn.Sequential(
    nn.Linear(2, 8),
    nn.GELU(),
    nn.Linear(8, 1),  # បញ្ចេញ Raw Logit (មិនដាក់ Sigmoid ព្រោះប្រើ BCEWithLogitsLoss!)
)

def train_xor(model: nn.Module, epochs: int = 1000, lr: float = 0.05) -> tuple[float, list[float]]:
    criterion = nn.BCEWithLogitsLoss()
    optimizer = torch.optim.Adam(model.parameters(), lr=lr)
    for _ in range(epochs):
        optimizer.zero_grad()
        logits = model(X_xor)
        loss = criterion(logits, y_xor)
        loss.backward()
        optimizer.step()

    with torch.no_grad():
        probs = torch.sigmoid(model(X_xor)).squeeze(1).tolist()
        preds = (torch.sigmoid(model(X_xor)) >= 0.5).float()
        acc = float((preds == y_xor).float().mean().item())
    return acc, [round(p, 3) for p in probs]

acc_lin, probs_lin = train_xor(linear_model)
acc_mlp, probs_mlp = train_xor(mlp_model)

print("=== XOR Problem: Single Linear Perceptron vs 2-Layer MLP ===")
print(f"Target y_xor           : [0, 1, 1, 0]")
print(f"1. Single Linear Model : Acc = {acc_lin*100:5.1f}% | Predicted Probs = {probs_lin} (ជាប់គាំង 50%!)")
print(f"2. 2-Layer MLP (GELU)  : Acc = {acc_mlp*100:5.1f}% | Predicted Probs = {probs_mlp} (ជោគជ័យ 100%!)")
```

---

### ៣.២ ការកសាង Custom `nn.Module` MLP, ការរាប់ប៉ារ៉ាម៉ែត្រ និងការប្រៀបធៀប Gradient Flow នៃ Activation Functions

ឧទាហរណ៍ខាងក្រោមបង្ហាញពីរបៀបសរសេរស្ថាបត្យកម្ម **Deep MLP (8 ស្រទាប់)** តាមស្តង់ដារ `nn.Module` និងវាស់ទំហំក្រាដ្យង់ត្រង់ស្រទាប់ទី ១ ($\Vert\nabla_{\mathbf{W}^{[1]}} L\Vert_2$) ដើម្បីឃើញផ្ទាល់ភ្នែកនូវបញ្ហា **Vanishing Gradient នៃ Sigmoid** ធៀបនឹង **ReLU, GELU និង SiLU**៖

```python
import torch
import torch.nn as nn

class DeepTabularMLP(nn.Module):
    """ស្ថាបត្យកម្ម Modular Deep MLP តាមស្តង់ដារ PyTorch nn.Module។"""

    def __init__(
        self,
        in_features: int,
        hidden_dim: int,
        num_classes: int,
        num_hidden_layers: int = 6,
        activation: str = "gelu",
    ) -> None:
        super().__init__()
        act_map: dict[str, type[nn.Module]] = {
            "sigmoid": nn.Sigmoid,
            "tanh": nn.Tanh,
            "relu": nn.ReLU,
            "leaky_relu": nn.LeakyReLU,
            "gelu": nn.GELU,
            "silu": nn.SiLU,
        }
        if activation not in act_map:
            raise ValueError(f"Unsupported activation: {activation}")
        act_cls = act_map[activation]

        layers: list[nn.Module] = []
        curr_dim = in_features
        for _ in range(num_hidden_layers):
            layers.append(nn.Linear(curr_dim, hidden_dim))
            layers.append(act_cls())
            curr_dim = hidden_dim

        self.backbone = nn.Sequential(*layers)
        self.head = nn.Linear(curr_dim, num_classes)  # Raw Logits សម្រាប់ CrossEntropyLoss

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        features = self.backbone(x)
        return self.head(features)

def count_trainable_parameters(model: nn.Module) -> int:
    return sum(p.numel() for p in model.parameters() if p.requires_grad)

# ពិសោធន៍ប្រៀបធៀប Gradient Flow ទៅកាន់ស្រទាប់ដំបូង (Layer 1) លើបណ្តាញជ្រៅ 8 Hidden Layers!
torch.manual_seed(42)
X_dummy = torch.randn(64, 20)
y_dummy = torch.randint(0, 3, (64,))
criterion = nn.CrossEntropyLoss()

print("=== Gradient Flow Audit on an 8-Hidden-Layer Deep MLP (Layer 1 Weight Grad Norm) ===")
for act_name in ["sigmoid", "tanh", "relu", "leaky_relu", "gelu", "silu"]:
    torch.manual_seed(42)
    net = DeepTabularMLP(in_features=20, hidden_dim=64, num_classes=3, num_hidden_layers=8, activation=act_name)
    logits = net(X_dummy)
    loss = criterion(logits, y_dummy)
    loss.backward()

    first_layer_w = net.backbone[0].weight
    last_layer_w = net.head.weight
    g1_norm = float(first_layer_w.grad.norm().item())
    g_last_norm = float(last_layer_w.grad.norm().item())
    print(
        f"  Activation: {act_name:10} | Params: {count_trainable_parameters(net):,} | "
        f"Layer-1 Grad Norm: {g1_norm:.2e} | Head Grad Norm: {g_last_norm:.2e}"
    )
```

* **ការសង្កេតដ៏សំខាន់បំផុត៖** នៅលើបណ្តាញជ្រៅ $8$ ស្រទាប់, **Sigmoid** មាន `Layer-1 Grad Norm` ធ្លាក់ចុះជិតសូន្យ ($\sim 10^{-8}$ — **Vanishing Gradient!**) ធ្វើឱ្យស្រទាប់ដំបូងមិនអាចរៀនបានឡើយ ខណៈ **ReLU, Leaky ReLU, GELU និង SiLU** រក្សាក្រាដ្យង់បានរឹងមាំជាងរាប់ពាន់ដង!

---

### ៣.៣ ការហ្វឹកហាត់ PyTorch MLP ពេញលេញលើទិន្នន័យ Non-Linear (`make_moons`) ជាមួយ `DataLoader`

```python
import numpy as np
import torch
import torch.nn as nn
from sklearn.datasets import make_moons
from sklearn.metrics import accuracy_score, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from torch.utils.data import DataLoader, TensorDataset

# ១. រៀបចំទិន្នន័យ Non-Linear និងធ្វើ Standardization តែលើ Train Set (គ្មាន Leakage!)
X, y = make_moons(n_samples=1_200, noise=0.22, random_state=42)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.25, stratify=y, random_state=42)

scaler = StandardScaler()
X_tr_s = scaler.fit_transform(X_tr)
X_te_s = scaler.transform(X_te)

train_ds = TensorDataset(torch.tensor(X_tr_s, dtype=torch.float32), torch.tensor(y_tr, dtype=torch.float32).unsqueeze(1))
train_loader = DataLoader(train_ds, batch_size=32, shuffle=True)

X_te_t = torch.tensor(X_te_s, dtype=torch.float32)

# ២. បង្កើតម៉ូដែល MLP (2 -> 32 -> 32 -> 1) ប្រើ SiLU (Swish)
torch.manual_seed(42)
device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
mlp = DeepTabularMLP(in_features=2, hidden_dim=32, num_classes=1, num_hidden_layers=2, activation="silu").to(device)

criterion = nn.BCEWithLogitsLoss()
optimizer = torch.optim.Adam(mlp.parameters(), lr=1e-2)

# ៣. វដ្តហ្វឹកហាត់ (Training Loop)
mlp.train()
for epoch in range(1, 51):
    for xb, yb in train_loader:
        xb, yb = xb.to(device), yb.to(device)
        optimizer.zero_grad()
        loss = criterion(mlp(xb), yb)
        loss.backward()
        optimizer.step()

# ៤. វាយតម្លៃលើ Hold-out Test Set (ប្រើ model.eval() និង torch.no_grad() ជានិច្ច!)
mlp.eval()
with torch.no_grad():
    te_logits = mlp(X_te_t.to(device))
    te_probs = torch.sigmoid(te_logits).cpu().numpy().ravel()
    te_preds = (te_probs >= 0.5).astype(int)

print(f"\n=== PyTorch MLP (SiLU, {count_trainable_parameters(mlp):,} params) on make_moons ({device}) ===")
print(f"  Hold-out Test Accuracy : {accuracy_score(y_te, te_preds) * 100:.2f}%")
print(f"  Hold-out Test ROC-AUC  : {roc_auc_score(y_te, te_probs):.4f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Perceptron** តែមួយស្រទាប់អាចបំបែកបានតែទិន្នន័យលីនែអ៊ែរ (បរាជ័យលើ **XOR**) ចំណែក **Multi-Layer Perceptron (MLP)** ផ្គុំស្រទាប់លាក់កំបាំងជាមួយ **Non-Linear Activations** ដើម្បីរៀនព្រំដែនមិនមែនលីនែអ៊ែរគ្រប់ប្រភេទ។
* ប្រសិនបើគ្មាន Non-Linear Activation ទេ បណ្តាញជ្រៅ $L$ ស្រទាប់នឹងរលាយក្លាយជាម៉ូដែលលីនែអ៊ែរតែ $1$ ស្រទាប់គត់ (**Linear Collapse**)!
* **Universal Approximation Theorem** បញ្ជាក់ថា MLP មានសមត្ថភាពប៉ាន់ស្មានគ្រប់អនុគមន៍ជាប់ ប៉ុន្តែក្នុងការអនុវត្តជាក់ស្តែង **ជម្រៅ (Depth)** មានប្រសិទ្ធភាពតំណាងខ្ពស់ជាងទទឹង (Width) តាមអត្រាអិចស្ប៉ូណង់ស្យែល។
* **Activation Functions ស្តង់ដារទំនើប៖** ជៀសវាង Sigmoid/Tanh ក្នុង Hidden Layers ជ្រៅៗ (Vanishing Gradient) ហើយប្រើ **ReLU / Leaky ReLU** (CNNs/MLPs) ឬ **GELU / SiLU** (Transformers/LLMs)។ នៅ Output Layer ត្រូវបញ្ចេញ **Raw Logits** សម្រាប់ `nn.BCEWithLogitsLoss()` និង `nn.CrossEntropyLoss()`។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវ **ចំនួនប៉ារ៉ាម៉ែត្រសរុប (Weights + Biases)** នៃបណ្តាញ MLP ដែលមានរចនាសម្ព័ន្ធ៖
   `Input(784) -> Linear(256) -> ReLU -> Linear(128) -> ReLU -> Linear(10)` (សម្រាប់រូបភាព MNIST $28 \times 28$)។
2. ស្រាយបញ្ជាក់តាមពិជគណិតលីនែអ៊ែរថា បណ្តាញ $3$ ស្រទាប់ដែលគ្មានអនុគមន៍សកម្ម ($\mathbf{y} = \mathbf{W}_3(\mathbf{W}_2(\mathbf{W}_1\mathbf{x}))$) មិនអាចដោះស្រាយបញ្ហា XOR បានឡើយ។
3. ពន្យល់ពីបញ្ហា **Dying ReLU**៖ តើវាកើតឡើងនៅពេលណា ហេតុអ្វីបានជាណឺរ៉ូននោះមិនអាចកែទម្ងន់វិញបាន (Dead Neuron) ហើយតើ **Leaky ReLU**, **GELU** ឬ **SiLU** ជួយដោះស្រាយបញ្ហានេះយ៉ាងដូចម្តេច?
4. ហេតុអ្វីបានជានៅក្នុង PyTorch យើងនិយមប្រើ **`nn.BCEWithLogitsLoss()`** (ដោយបញ្ចេញ Raw Logit ពីម៉ូដែល) ជំនួសឱ្យការដាក់ `nn.Sigmoid()` នៅចុងម៉ូដែលរួចប្រើ `nn.BCELoss()`?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Linear Collapse Bug ដោយភ្លេច Activation Functions ក្នុង `nn.Sequential`)៖** និស្សិតម្នាក់បង្កើតបណ្តាញជ្រៅ $4$ ស្រទាប់ដើម្បីដោះស្រាយបញ្ហា `make_circles` ប៉ុន្តែ Accuracy ជាប់គាំងត្រឹម `50%` ទោះបីហ្វឹកហាត់ដល់ $500$ Epochs ក៏ដោយ៖

```python
import torch.nn as nn

bad_net = nn.Sequential(
    nn.Linear(2, 64),
    nn.Linear(64, 64),
    nn.Linear(64, 32),
    nn.Linear(32, 1),
)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `bad_net` ដែលមានដល់ទៅ $6,401$ ប៉ារ៉ាម៉ែត្រ នៅតែទទួលបាន Accuracy ត្រឹម $50\%$ លើ `make_circles`? ចូរកែសម្រួលកូដនេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (Double-Sigmoid Bug ជាមួយ `nn.BCEWithLogitsLoss`)៖** និស្សិតម្នាក់ដាក់ `nn.Sigmoid()` នៅស្រទាប់ចុងក្រោយនៃ MLP ហើយយកទៅហ្វឹកហាត់ជាមួយ `nn.BCEWithLogitsLoss()` ធ្វើឱ្យ Loss មិនព្រមចុះក្រោម `0.50` និងទស្សន៍ទាយខុសប្រក្រតី៖

```python
model = nn.Sequential(nn.Linear(10, 32), nn.ReLU(), nn.Linear(32, 1), nn.Sigmoid())
criterion = nn.BCEWithLogitsLoss()
loss = criterion(model(X_batch), y_batch)
```

* **សំណួរ៖** ហេតុអ្វីបានជាការផ្សំ `nn.Sigmoid()` + `nn.BCEWithLogitsLoss()` បង្កកំហុសគណិតវិទ្យា (Double-Sigmoid) ហើយតើត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ Forward Pass នៃ 2-Layer MLP ពីសូន្យដោយ NumPy និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch)៖**
   * បង្កើតម៉ាទ្រីសទិន្នន័យ `X` ទំហំ `(5, 4)` និងបង្កើតម៉ូដែល PyTorch `nn.Sequential(nn.Linear(4, 6), nn.SiLU(), nn.Linear(6, 2))`។
   * ទាញយកទម្ងន់ `W1, b1, W2, b2` ជា NumPy Arrays រួចសរសេរអនុគមន៍ `numpy_mlp_forward(X, W1, b1, W2, b2)` ដោយប្រើតែ **NumPy** (រួមទាំងសរសេរអនុគមន៍ $\text{SiLU}(z) = z \cdot \frac{1}{1 + e^{-z}}$ ដោយដៃ)។
   * ផ្ទៀងផ្ទាត់ដោយ `np.allclose` ថាលទ្ធផល NumPy ស្មើនឹង PyTorch `model(X_t)` បេះបិទ!
2. **លំហាត់ទី ២ (ការពិសោធន៍ Depth vs. Width លើទិន្នន័យស្មុគស្មាញ `make_circles`)៖**
   * បង្កើតទិន្នន័យ `make_circles(n_samples=1500, noise=0.12, factor=0.45, random_state=42)` រួចបំបែក Train/Test (75/25) និងធ្វើ `StandardScaler`។
   * ប្រៀបធៀប **Test ROC-AUC** និង **ចំនួនប៉ារ៉ាម៉ែត្រ** រវាង៖
     1. **Linear Model** (`num_hidden_layers=0` ឬ `nn.Linear(2, 1)`)
     2. **Shallow Wide MLP** ($1$ Hidden Layer, `hidden_dim=16`, GELU)
     3. **Deep Narrow MLP** ($3$ Hidden Layers, `hidden_dim=16`, GELU)

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនាចំនួនប៉ារ៉ាម៉ែត្រសរុប (`784 -> 256 -> 128 -> 10`)៖
   * Layer 1 (`784 -> 256`): $784 \times 256 + 256 = 200,704 + 256 = 200,960$
   * Layer 2 (`256 -> 128`): $256 \times 128 + 128 = 32,768 + 128 = 32,896$
   * Layer 3 (`128 -> 10`): $128 \times 10 + 10 = 1,280 + 10 = 1,290$
   * **សរុប៖** $200,960 + 32,896 + 1,290 = \mathbf{235,146 \text{ parameters}}$។
2. ដោយសារផលគុណម៉ាទ្រីសមានលក្ខណៈផ្តុំ (Associative)៖ $\mathbf{y} = \mathbf{W}_3(\mathbf{W}_2(\mathbf{W}_1\mathbf{x})) = (\mathbf{W}_3\mathbf{W}_2\mathbf{W}_1)\mathbf{x} = \mathbf{W}_{\text{eff}}\mathbf{x}$។ នេះជាអនុគមន៍លីនែអ៊ែរតែ $1$ ដែលបង្កើតបានតែព្រំដែនបន្ទាត់ត្រង់ ដូច្នេះមិនអាចបំបែក XOR បានឡើយ។
3. **Dying ReLU** កើតឡើងនៅពេលទម្ងន់ ឬ Learning Rate ធំពេករុញឱ្យ $z = \mathbf{w}^T\mathbf{x} + b < 0$ សម្រាប់គ្រប់គំរូទិន្នន័យទាំងអស់។ ដោយសារដេរីវេនៃ ReLU ស្មើ $0$ ចំពោះ $z < 0$ នោះក្រាដ្យង់ $\nabla_{\mathbf{w}} L = \mathbf{0}$ ធ្វើឱ្យទម្ងន់ណឺរ៉ូននោះមិនអាចកែសម្រួលឡើងវិញបានជារៀងរហូត។ **Leaky ReLU** ($\alpha = 0.01$), **GELU** និង **SiLU** រក្សាដេរីវេមិនសូន្យនៅផ្នែកអវិជ្ជមាន ជួយឱ្យក្រាដ្យង់នៅតែអាចហូរកាត់ និងស្តារណឺរ៉ូនឡើងវិញបាន។
4. **`nn.BCEWithLogitsLoss()`** ប្រើ **Log-Sum-Exp Trick** ផ្ទៃក្នុងដើម្បីគណនា $\ln(1 + e^{-z})$ ដោយផ្ទាល់ពី Raw Logit $z$ ជៀសវាងបញ្ហា Floating-Point Underflow/Overflow និង `log(0) = -inf / nan` ដែលងាយកើតឡើងនៅពេលគណនា `Sigmoid` និង `BCELoss` ដាច់ដោយឡែកពីគ្នា។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Linear Collapse)៖** គ្មាន Non-Linear Activation រវាងស្រទាប់ `nn.Linear` ទាំង $4$ ទេ ដូច្នេះវារលាយក្លាយជាបន្ទាត់ត្រង់តែ $1$ មិនអាចបំបែករង្វង់ត្រួតគ្នានៃ `make_circles` បានឡើយ។ **កូដកែសម្រួល៖** បន្ថែម `nn.GELU()` (ឬ `nn.ReLU()`) បន្ទាប់ពីស្រទាប់ Hidden `nn.Linear` នីមួយៗ (លើកលែងតែស្រទាប់ចុងក្រោយ)។
2. **ករណីទី ២ (Double-Sigmoid)៖** `nn.BCEWithLogitsLoss()` អនុវត្ត Sigmoid នៅខាងក្នុងម្តងទៀតលើទិន្នផល `[0, 1]` របស់ `nn.Sigmoid()` ដែលធ្វើឱ្យប្រូបាប៊ីលីតេត្រូវបានបង្ហាប់ចូលចន្លោះ $[\sigma(0), \sigma(1)] = [0.50, 0.73]$ មិនអាចឈានដល់ $0$ ឬ $1$ បានឡើយ! **កូដកែសម្រួល៖** លុប `nn.Sigmoid()` ចេញពី `model` (ប្រើ `torch.sigmoid(model(x))` តែពេល Inference ប៉ុណ្ណោះ)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch
import torch.nn as nn
from sklearn.datasets import make_circles
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Vectorized 2-Layer MLP Forward Pass ដោយ NumPy vs PyTorch ---
torch.manual_seed(42)
X_np = np.random.default_rng(42).standard_normal((5, 4)).astype(np.float32)

pt_mlp = nn.Sequential(nn.Linear(4, 6), nn.SiLU(), nn.Linear(6, 2))
with torch.no_grad():
    out_pt = pt_mlp(torch.from_numpy(X_np)).numpy()

W1 = pt_mlp[0].weight.detach().numpy()  # Shape: (6, 4)
b1 = pt_mlp[0].bias.detach().numpy()    # Shape: (6,)
W2 = pt_mlp[2].weight.detach().numpy()  # Shape: (2, 6)
b2 = pt_mlp[2].bias.detach().numpy()    # Shape: (2,)

def silu_np(z: np.ndarray) -> np.ndarray:
    return z * (1.0 / (1.0 + np.exp(-z)))

def numpy_mlp_forward(X: np.ndarray, W1: np.ndarray, b1: np.ndarray, W2: np.ndarray, b2: np.ndarray) -> np.ndarray:
    Z1 = X @ W1.T + b1
    A1 = silu_np(Z1)
    Z2 = A1 @ W2.T + b2
    return Z2

out_np = numpy_mlp_forward(X_np, W1, b1, W2, b2)
print("=== Lab 1: From-Scratch NumPy 2-Layer MLP (SiLU) vs PyTorch ===")
print(f"Output Shape       : {out_np.shape}")
print(f"Exact Match PyTorch: {np.allclose(out_np, out_pt, atol=1e-6)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Linear vs Shallow MLP vs Deep MLP លើ make_circles ---
X_c, y_c = make_circles(n_samples=1_500, noise=0.12, factor=0.45, random_state=42)
X_tr, X_te, y_tr, y_te = train_test_split(X_c, y_c, test_size=0.25, stratify=y_c, random_state=42)
sc = StandardScaler()
X_tr_t = torch.tensor(sc.fit_transform(X_tr), dtype=torch.float32)
X_te_t = torch.tensor(sc.transform(X_te), dtype=torch.float32)
y_tr_t = torch.tensor(y_tr, dtype=torch.float32).unsqueeze(1)

architectures = {
    "1. Linear Only (0 Hidden)": nn.Linear(2, 1),
    "2. Shallow MLP (1x16)    ": nn.Sequential(nn.Linear(2, 16), nn.GELU(), nn.Linear(16, 1)),
    "3. Deep MLP    (3x16)    ": nn.Sequential(
        nn.Linear(2, 16), nn.GELU(),
        nn.Linear(16, 16), nn.GELU(),
        nn.Linear(16, 16), nn.GELU(),
        nn.Linear(16, 1),
    ),
}

print("=== Lab 2: Depth Comparison on make_circles (150 Epochs, Adam lr=0.02) ===")
for name, net in architectures.items():
    torch.manual_seed(42)
    opt = torch.optim.Adam(net.parameters(), lr=0.02)
    loss_fn = nn.BCEWithLogitsLoss()
    for _ in range(150):
        opt.zero_grad()
        loss_fn(net(X_tr_t), y_tr_t).backward()
        opt.step()

    net.eval()
    with torch.no_grad():
        probs = torch.sigmoid(net(X_te_t)).numpy().ravel()
    n_params = sum(p.numel() for p in net.parameters())
    print(f"  {name} | Params: {n_params:4d} | Test ROC-AUC: {roc_auc_score(y_te, probs):.4f}")
```