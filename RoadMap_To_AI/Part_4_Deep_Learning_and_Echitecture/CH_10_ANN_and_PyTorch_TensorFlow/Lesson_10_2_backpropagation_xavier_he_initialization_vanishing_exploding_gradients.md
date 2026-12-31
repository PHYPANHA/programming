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

### មេរៀនទី ១០.២៖ ក្បួនដោះស្រាយ Backpropagation, ការកំណត់ទម្ងន់ដំបូង (Xavier/He Initialization) និងបញ្ហា Vanishing / Exploding Gradients

*(Backpropagation Algorithm, Weight Initialization Strategies, and Vanishing / Exploding Gradients)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`torch`, `torch.nn`, `torch.nn.init`, `torch.nn.utils.clip_grad_norm_`), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ស្រាយបញ្ជាក់ និងគណនាសមីការគ្រឹះទាំង ៤ នៃ Vectorized Backpropagation** លើបណ្តាញ Multi-Layer Perceptron (MLP) សម្រាប់ Mini-Batch ទំហំ $B$ និងពន្យល់ពីតម្លៃអង្គចងចាំ VRAM ក្នុងការរក្សាទុក Intermediate Activations។
2. **ពន្យល់ពីបញ្ហាស៊ីមេទ្រីនៃការកំណត់ទម្ងន់ស្មើសូន្យ (Zero Initialization Symmetry Problem)** និងស្រាយបញ្ជាក់រូបមន្តគណិតវិទ្យានៃ **Xavier (Glorot) Initialization** និង **He (Kaiming) Initialization** ដើម្បីរក្សាវ៉ារ្យង់នៃ Activations និង Gradients ឱ្យមានស្ថិរភាពឆ្លងកាត់ស្រទាប់ជ្រៅៗ។
3. **វិភាគមូលហេតុគណិតវិទ្យានៃបញ្ហា Vanishing Gradients និង Exploding Gradients** ព្រមទាំងអនុវត្តដំណោះស្រាយស្តង់ដារឧស្សាហកម្ម រួមមាន **He Initialization**, **Modern Activations (ReLU/GELU/SiLU)**, **Gradient Clipping (`clip_grad_norm_`)** និងគោលគំនិតនៃ **Residual Connections ($\mathbf{h} + F(\mathbf{h})$)**។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch** ដើម្បីអនុវត្ត Vectorized Backpropagation ពីសូន្យ (ផ្ទៀងផ្ទាត់ជាមួយ PyTorch Autograd), ពិសោធន៍ការរក្សាវ៉ារ្យង់លើបណ្តាញជ្រៅ $20$ ស្រទាប់ និងទប់ស្កាត់ Exploding Gradients ដោយ Gradient Clipping។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១០.១ យើងបានរៀនពីរបៀបគណនា **Forward Pass** នៃបណ្តាញ MLP ដើម្បីបម្លែងទិន្នន័យ $\mathbf{X}$ ទៅជាការទស្សន៍ទាយ $\hat{\mathbf{Y}}$។ ប៉ុន្តែសំណួរដ៏សំខាន់បំផុតក្នុងប្រវត្តិសាស្ត្រ AI គឺ៖ **តើយើងត្រូវកែសម្រួលទម្ងន់រាប់លានក្នុងស្រទាប់លាក់កំបាំង (Hidden Layers) យ៉ាងដូចម្តេច នៅពេលយើងដឹងតែកំហុសនៅស្រទាប់ចុងក្រោយ?** ចម្លើយគឺក្បួនដោះស្រាយ **Backpropagation** (Rumelhart, Hinton & Williams, 1986) រួមជាមួយការកំណត់ទម្ងន់ដំបូងឱ្យត្រឹមត្រូវ។

### ២.១ សមីការគ្រឹះទាំង ៤ នៃ Vectorized Backpropagation ក្នុង MLP

រំឭកឡើងវិញនូវ Forward Pass សម្រាប់ Mini-Batch ទំហំ $B$ នៅស្រទាប់ទី $l \in \{1, \dots, L\}$ (ដោយ $\mathbf{A}^{[0]} = \mathbf{X} \in \mathbb{R}^{B \times d_{\text{in}}}$, $\mathbf{W}^{[l]} \in \mathbb{R}^{n_l \times n_{l-1}}$, $\mathbf{b}^{[l]} \in \mathbb{R}^{n_l}$)៖

$$\mathbf{Z}^{[l]} = \mathbf{A}^{[l-1]} \left(\mathbf{W}^{[l]}\right)^T + \mathbf{b}^{[l]} \in \mathbb{R}^{B \times n_l}, \qquad \mathbf{A}^{[l]} = g^{[l]}\!\left(\mathbf{Z}^{[l]}\right) \in \mathbb{R}^{B \times n_l}$$

តាង $\mathcal{L}$ ជាតម្លៃស្កាលែ Loss សរុបជាមធ្យមលើ Mini-Batch និងតាង **Error Signal (Upstream Gradient ធៀបនឹង Pre-activation)** នៅស្រទាប់ទី $l$ ដោយ៖

$$\boldsymbol{\delta}^{[l]} \triangleq \frac{\partial \mathcal{L}}{\partial \mathbf{Z}^{[l]}} \in \mathbb{R}^{B \times n_l}$$

ដោយអនុវត្ត **វិធានច្រវាក់ពហុអថេរ (Chain Rule)** ពីស្រទាប់ចុងក្រោយ $L$ ត្រឡប់មកស្រទាប់ទី $1$ យើងទទួលបាន **សមីការគ្រឹះទាំង ៤ នៃ Vectorized Backpropagation**៖

| ជំហាន | សមីការ Vectorized | ទ្រង់ទ្រាយ (Shape) | អត្ថន័យវិស្វកម្ម |
| :---: | :--- | :---: | :--- |
| **១** | $\boldsymbol{\delta}^{[L]} = \frac{\partial \mathcal{L}}{\partial \mathbf{Z}^{[L]}}$ | $(B, n_L)$ | កំហុសដើមនៅស្រទាប់ចុងក្រោយ *(សម្រាប់ Softmax + Cross-Entropy ឬ Sigmoid + BCE៖ $\boldsymbol{\delta}^{[L]} = \frac{1}{B}(\hat{\mathbf{P}} - \mathbf{Y})$!)* |
| **២** | $\boldsymbol{\delta}^{[l]} = \left(\boldsymbol{\delta}^{[l+1]} \mathbf{W}^{[l+1]}\right) \odot g'^{[l]}\!\left(\mathbf{Z}^{[l]}\right)$ | $(B, n_l)$ | បញ្ជូនកំហុសថយក្រោយពីស្រទាប់ $l+1$ មក $l$ ដោយគុណនឹងទម្ងន់ $\mathbf{W}^{[l+1]}$ និងដេរីវេ Activation $g'^{[l]}$ |
| **៣** | $\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[l]}} = \left(\boldsymbol{\delta}^{[l]}\right)^T \mathbf{A}^{[l-1]}$ | $(n_l, n_{l-1})$ | ក្រាដ្យង់នៃម៉ាទ្រីសទម្ងន់ $\mathbf{W}^{[l]}$ (ទម្រង់ដូច $\mathbf{W}^{[l]}$ បេះបិទ!) |
| **៤** | $\frac{\partial \mathcal{L}}{\partial \mathbf{b}^{[l]}} = \sum_{i=1}^{B} \boldsymbol{\delta}_i^{[l]}$ | $(n_l,)$ | ក្រាដ្យង់នៃវ៉ិចទ័រលម្អៀង $\mathbf{b}^{[l]}$ (បូកសរុបតាមអ័ក្ស Batch `axis=0`) |

```
  Forward Pass (រក្សាទុក A^[l-1] និង Z^[l] ក្នុង GPU VRAM!):
    X = A^[0] ──(W^[1])──► Z^[1] ──(g^[1])──► A^[1] ──(W^[2])──► Z^[2] ──► Loss L

  Backward Pass (បញ្ជូន Error Signal delta ពីស្តាំមកឆ្វេង):
    dL/dW^[1] ◄── delta^[1] ◄── [ * g'^[1](Z^[1]) ] ◄── (delta^[2] @ W^[2]) ◄── delta^[2]
```

> **ការតភ្ជាប់ទៅវិស្វកម្ម GPU (VRAM Memory Bottleneck)៖**
> សង្កេតសមីការទី ២ និងទី ៣៖ ដើម្បីគណនាក្រាដ្យង់ពេល Backward Pass, PyTorch **ត្រូវតែរក្សាទុកតង់ស័រ Activations ($\mathbf{A}^{[l-1]}$ និង $\mathbf{Z}^{[l]}$) ទាំងអស់ពី Forward Pass នៅក្នុង GPU VRAM**! នេះជាមូលហេតុដែលការហ្វឹកហាត់ Deep Neural Networks ឬ LLMs ស៊ី VRAM ច្រើនជាងការធ្វើ Inference (ដែលប្រើ `with torch.no_grad():` មិនបាច់រក្សាទុក Activations) ពី $4\times$ ដល់ $10\times$!

---

### ២.២ ការកំណត់ទម្ងន់ដំបូង (Weight Initialization: Symmetry Breaking, Xavier & He)

#### ១. ហេតុអ្វីហាមកំណត់ទម្ងន់ទាំងអស់ស្មើសូន្យ? (The Symmetry Problem)
ប្រសិនបើយើងកំណត់ $\mathbf{W}^{[l]} = \mathbf{0}$ (ឬចំនួនថេរដូចគ្នាទាំងអស់) នោះនៅក្នុង Hidden Layer ទី $1$៖
* គ្រប់ណឺរ៉ូនទាំង $n_1$ នឹងទទួលទិន្នផលដូចគ្នាបេះបិទ ($z_1 = z_2 = \dots = z_{n_1} = 0$)។
* ពេល Backward Pass គ្រប់ណឺរ៉ូនទាំង $n_1$ នឹងទទួលក្រាដ្យង់ដូចគ្នាបេះបិទ ($\nabla_{\mathbf{w}_1} \mathcal{L} = \nabla_{\mathbf{w}_2} \mathcal{L} = \dots$)។
* ជាលទ្ធផល ទោះហ្វឹកហាត់ $10,000$ Epochs ក៏ណឺរ៉ូនទាំង $64$ ក្នុងស្រទាប់នោះនៅតែ **ដូចគ្នាទាំងស្រុង** ប្រៀបដូចមានណឺរ៉ូនតែ **$1$ គ្រាប់គត់**!
* **ដំណោះស្រាយ៖** ត្រូវកំណត់ទម្ងន់ $\mathbf{W}^{[l]}$ ដោយ **ចៃដន្យ (Random Initialization — Symmetry Breaking)**។ *(ចំណាំ៖ វ៉ិចទ័រលម្អៀង $\mathbf{b}^{[l]}$ **អាច** កំណត់ស្មើ $\mathbf{0}$ បាន ព្រោះភាពចៃដន្យនៃ $\mathbf{W}^{[l]}$ បានបំបែកស៊ីមេទ្រីរួចហើយ)*។

#### ២. ការស្រាយបញ្ជាក់គណិតវិទ្យានៃការរក្សាវ៉ារ្យង់ (Variance Preservation Derivation)
តើទម្ងន់ចៃដន្យគួរមានវ៉ារ្យង់ $\text{Var}(W)$ ប៉ុន្មាន?
* បើ $\text{Var}(W)$ **តូចពេក** (ឧ. $\sigma = 0.01$)៖ តម្លៃ Activations នឹងរួមតូចទៅរក $0$ ពេលឆ្លងកាត់ស្រទាប់ជ្រៅៗ $\implies$ **Vanishing Activations & Gradients**!
* បើ $\text{Var}(W)$ **ធំពេក** (ឧ. $\sigma = 1.0$)៖ តម្លៃ Activations នឹងផ្ទុះធំទៅរក $\infty$ $\implies$ **Saturation / Exploding Gradients (`NaN`)**!

ពិនិត្យណឺរ៉ូន $1$ គ្រាប់ $z = \sum_{j=1}^{n_{\text{in}}} w_j a_j$ ដោយសន្មតថា $w_j$ និង $a_j$ ឯករាជ្យពីគ្នា និងមានមធ្យម $0$៖

$$\text{Var}(z) = \sum_{j=1}^{n_{\text{in}}} \text{Var}(w_j a_j) = n_{\text{in}} \cdot \text{Var}(W) \cdot \text{Var}(a)$$

1. **Xavier / Glorot Initialization (Glorot & Bengio, 2010 — សម្រាប់ Linear, Tanh, Sigmoid)៖**
   ដើម្បីឱ្យ $\text{Var}(z) = \text{Var}(a)$ ក្នុង Forward Pass ត្រូវមាន $n_{\text{in}}\text{Var}(W) = 1 \implies \text{Var}(W) = \frac{1}{n_{\text{in}}}$។ ហើយដើម្បីរក្សាវ៉ារ្យង់ក្រាដ្យង់ក្នុង Backward Pass ត្រូវមាន $\text{Var}(W) = \frac{1}{n_{\text{out}}}$។ ជាការសម្របសម្រួលទាំង Forward & Backward, Xavier យកមធ្យមភាគ Harmonic៖

   $$\text{Var}(W) = \frac{2}{n_{\text{in}} + n_{\text{out}}} \quad \Longrightarrow \quad W \sim \mathcal{N}\!\left(0, \, \frac{2}{n_{\text{in}} + n_{\text{out}}}\right) \quad \text{ឬ} \quad \mathcal{U}\!\left[-\sqrt{\frac{6}{n_{\text{in}} + n_{\text{out}}}}, \, \sqrt{\frac{6}{n_{\text{in}} + n_{\text{out}}}}\right]$$

2. **He / Kaiming Initialization (He et al., 2015 — ស្តង់ដារសម្រាប់ ReLU, Leaky ReLU, GELU, SiLU)៖**
   នៅពេលប្រើ $\text{ReLU}(z) = \max(0, z)$ វាកាត់ផ្នែកអវិជ្ជមាន ($50\%$ នៃទិន្នន័យ) ចោលទៅជា $0$ ដែលធ្វើឱ្យវ៉ារ្យង់ថយចុះ **ពាក់កណ្តាល** ($\mathbb{E}[a^2] = \frac{1}{2}\text{Var}(z)$)។ ដូច្នេះដើម្បីរក្សាវ៉ារ្យង់ឱ្យស្ថិតស្ថេរ យើងត្រូវ **គុណវ៉ារ្យង់នឹង $2$**៖

   $$\text{Var}(W) = \frac{2}{n_{\text{in}}} \quad \Longrightarrow \quad W \sim \mathcal{N}\!\left(0, \, \frac{2}{n_{\text{in}}}\right) \quad \text{ឬ} \quad \mathcal{U}\!\left[-\sqrt{\frac{6}{n_{\text{in}}}}, \, \sqrt{\frac{6}{n_{\text{in}}}}\right]$$

| វិធី Initialization | រូបមន្ត $\text{Var}(W)$ | PyTorch API | Activation សមស្របបំផុត |
| :--- | :---: | :--- | :--- |
| **Zeros / Constant** | $0$ | `nn.init.zeros_` | **ហាមប្រើលើ Weights!** (ប្រើបានតែលើ Biases) |
| **Xavier / Glorot** | $\frac{2}{n_{\text{in}} + n_{\text{out}}}$ | `nn.init.xavier_normal_` / `xavier_uniform_` | **Tanh**, **Sigmoid**, Linear |
| **He / Kaiming** | $\frac{2}{n_{\text{in}}}$ | `nn.init.kaiming_normal_` / `kaiming_uniform_` | **ReLU**, **Leaky ReLU**, **GELU**, **SiLU** *(Default ក្នុង PyTorch!)* |
| **Orthogonal** | $\mathbf{W}^T\mathbf{W} = \mathbf{I}$ | `nn.init.orthogonal_` | **RNNs / LSTMs**, បណ្តាញជ្រៅខ្លាំង |

---

### ២.៣ បញ្ហា Vanishing និង Exploding Gradients (ការវិភាគ និងដំណោះស្រាយ)

តាមសមីការ Backpropagation ក្រាដ្យង់ដែលហូរពីស្រទាប់ចុងក្រោយ $L$ ត្រឡប់មកស្រទាប់ដំបូង $1$ ត្រូវឆ្លងកាត់ផលគុណម៉ាទ្រីសចំនួន $L - 1$ ដង៖

$$\frac{\partial \mathcal{L}}{\partial \mathbf{Z}^{[1]}} = \boldsymbol{\delta}^{[L]} \prod_{l=L-1}^{1} \left( \mathbf{W}^{[l+1]} \cdot \text{diag}\!\left(g'^{[l]}(\mathbf{Z}^{[l]})\right) \right)$$

* **Vanishing Gradients (ក្រាដ្យង់រលាយបាត់ជិតសូន្យ)៖** ប្រសិនបើតម្លៃមធ្យមនៃ $\Vert\mathbf{W}^{[l+1]} g'^{[l]}\Vert < 1$ (ឧ. ប្រើ Sigmoid ដែល $g'(z) \le 0.25$ ឬ Initialization តូចពេក) នោះក្រោយ $30$ ស្រទាប់ $0.25^{30} \approx 10^{-18} \approx 0$! ស្រទាប់ដំបូងៗមិនអាចរៀនអ្វីបានសោះ ហើយ Loss ជាប់គាំង។
* **Exploding Gradients (ក្រាដ្យង់ផ្ទុះទៅអនន្ត)៖** ប្រសិនបើតម្លៃមធ្យមនៃ $\Vert\mathbf{W}^{[l+1]} g'^{[l]}\Vert > 1$ (ឧ. $1.5^{30} \approx 1.9 \times 10^5$) នោះការកែសម្រួលទម្ងន់នឹងលោតផ្ទុះដល់ **`NaN` / `inf`** ក្នុងតែប៉ុន្មានជំហាន (ញឹកញាប់ខ្លាំងក្នុង RNNs និង Deep Transformers)!

#### ដំណោះស្រាយកម្រិតឧស្សាហកម្មទាំង ៥
1. **ប្រើ Non-Saturating Activations៖** ជំនួស Sigmoid/Tanh ដោយ **ReLU / Leaky ReLU / GELU / SiLU**។
2. **ប្រើ He / Xavier Initialization៖** រក្សាវ៉ារ្យង់ Forward/Backward ឱ្យស្មើ $1$។
3. **Gradient Clipping (`torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)`) — ស្តង់ដារដាច់ខាតសម្រាប់ Exploding Gradients ក្នុង LLMs & RNNs៖**
   គណនា Global $L_2$ Norm នៃក្រាដ្យង់គ្រប់ប៉ារ៉ាម៉ែត្រទាំងអស់ $G = \sqrt{\sum_p \Vert \mathbf{g}_p \Vert_2^2}$។ បើ $G > c$ (`max_norm`) ត្រូវបង្រួមគ្រប់ក្រាដ្យង់ដោយកត្តាដូចគ្នា (រក្សាទិសដៅដដែល!)៖
   $$\mathbf{g}_p \leftarrow \mathbf{g}_p \cdot \frac{c}{G}$$
4. **Normalization Layers (`BatchNorm` / `LayerNorm` / `RMSNorm`)៖** ធ្វើឱ្យរបាយ Activations មានស្ថិរភាពនៅគ្រប់ស្រទាប់ *(សិក្សាលម្អិតក្នុងមេរៀនទី ១០.៣)*។
5. **Residual / Skip Connections ($\mathbf{y} = \mathbf{x} + F(\mathbf{x})$ — ResNet & Transformers)៖** ដេរីវេគឺ $\frac{\partial \mathbf{y}}{\partial \mathbf{x}} = \mathbf{I} + \frac{\partial F(\mathbf{x})}{\partial \mathbf{x}}$! តួម៉ាទ្រីសឯកតា $+\mathbf{I}$ បង្កើតជា **"ផ្លូវល្បឿនលឿនសម្រាប់ក្រាដ្យង់ (Gradient Highway)"** ដែលអនុញ្ញាតឱ្យក្រាដ្យង់ហូរត្រឡប់ឆ្លងកាត់ $100+$ ស្រទាប់ដោយមិនរលាយបាត់ឡើយ!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការសរសេរ Vectorized Backpropagation នៃ 2-Layer MLP ពីសូន្យដោយ NumPy និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch

កូដខាងក្រោមអនុវត្ត **សមីការគ្រឹះទាំង ៤ នៃ Backpropagation** ដោយប្រើតែ **NumPy** សម្រាប់បណ្តាញ $2$ ស្រទាប់ (`Linear -> ReLU -> Linear -> BCEWithLogits`) រួចផ្ទៀងផ្ទាត់ថាគ្រប់ក្រាដ្យង់ទាំង $4$ ($\nabla \mathbf{W}_1, \nabla \mathbf{b}_1, \nabla \mathbf{W}_2, \nabla \mathbf{b}_2$) ស្មើនឹង PyTorch Autograd បេះបិទ!

```python
import numpy as np
import torch
import torch.nn as nn

# ១. បង្កើតទិន្នន័យ Mini-Batch (B=16, d_in=5, hidden=8, d_out=1) ជា float64 ដើម្បីភាពសុក្រឹតអតិបរមា
torch.manual_seed(42)
B, d_in, d_hid, d_out = 16, 5, 8, 1
X_t = torch.randn(B, d_in, dtype=torch.float64)
y_t = torch.randint(0, 2, (B, d_out), dtype=torch.float64)

# ២. PyTorch Forward + Autograd Backward
pt_net = nn.Sequential(
    nn.Linear(d_in, d_hid, dtype=torch.float64),
    nn.ReLU(),
    nn.Linear(d_hid, d_out, dtype=torch.float64),
)
loss_pt = nn.BCEWithLogitsLoss()(pt_net(X_t), y_t)
loss_pt.backward()

# ទាញយកទម្ងន់ និងទិន្នន័យជា NumPy Arrays
X = X_t.numpy()
y = y_t.numpy()
W1 = pt_net[0].weight.detach().numpy()  # (8, 5)
b1 = pt_net[0].bias.detach().numpy()    # (8,)
W2 = pt_net[2].weight.detach().numpy()  # (1, 8)
b2 = pt_net[2].bias.detach().numpy()    # (1,)

# ៣. Manual Vectorized Forward Pass ក្នុង NumPy (រក្សាទុក Z1, A1 សម្រាប់ Backward!)
Z1 = X @ W1.T + b1                      # (16, 8)
A1 = np.maximum(0.0, Z1)                # ReLU: (16, 8)
Z2 = A1 @ W2.T + b2                     # Raw Logits: (16, 1)
P_hat = 1.0 / (1.0 + np.exp(-Z2))       # Sigmoid Probabilities
loss_np = float(-np.mean(y * np.log(P_hat + 1e-12) + (1.0 - y) * np.log(1.0 - P_hat + 1e-12)))

# ៤. Manual Vectorized Backpropagation តាមសមីការគ្រឹះទាំង ៤!
# សមីការ ១៖ Output Error Signal សម្រាប់ Sigmoid + BCE (Mean over Batch B)
delta2 = (P_hat - y) / B                # (16, 1)

# សមីការ ៣ & ៤ (Layer 2)៖
dW2 = delta2.T @ A1                     # (1, 8)
db2 = np.sum(delta2, axis=0)            # (1,)

# សមីការ ២៖ Backprop ពី Layer 2 មក Layer 1 ដោយគុណនឹងដេរីវេ ReLU (Z1 > 0)
relu_deriv = (Z1 > 0.0).astype(np.float64)
delta1 = (delta2 @ W2) * relu_deriv     # (16, 8)

# សមីការ ៣ & ៤ (Layer 1)៖
dW1 = delta1.T @ X                      # (8, 5)
db1 = np.sum(delta1, axis=0)            # (8,)

print("=== From-Scratch NumPy Vectorized Backprop vs PyTorch Autograd ===")
print(f"Loss Match  : {np.isclose(loss_np, loss_pt.item())} ({loss_np:.6f} vs {loss_pt.item():.6f})")
print(f"dW2  Match  : {np.allclose(dW2, pt_net[2].weight.grad.numpy())}")
print(f"db2  Match  : {np.allclose(db2, pt_net[2].bias.grad.numpy())}")
print(f"dW1  Match  : {np.allclose(dW1, pt_net[0].weight.grad.numpy())}")
print(f"db1  Match  : {np.allclose(db1, pt_net[0].bias.grad.numpy())}")
```

---

### ៣.២ ពិសោធន៍ការរក្សាវ៉ារ្យង់លើបណ្តាញ ReLU ជ្រៅ 20 ស្រទាប់ (Small vs. Large vs. Xavier vs. He Init)

```python
import torch
import torch.nn as nn

def test_activation_variance(init_strategy: str, n_layers: int = 20, dim: int = 256) -> tuple[float, float]:
    """បញ្ជូនទិន្នន័យ X ~ N(0, 1) ឆ្លងកាត់បណ្តាញ ReLU ជ្រៅ 20 ស្រទាប់ រួចវាស់ Std នៅស្រទាប់ចុងក្រោយ។"""
    torch.manual_seed(42)
    x = torch.randn(512, dim)
    layers = nn.ModuleList([nn.Linear(dim, dim, bias=False) for _ in range(n_layers)])

    for layer in layers:
        if init_strategy == "too_small":
            nn.init.normal_(layer.weight, mean=0.0, std=0.01)
        elif init_strategy == "too_large":
            nn.init.normal_(layer.weight, mean=0.0, std=1.0)
        elif init_strategy == "xavier":
            nn.init.xavier_normal_(layer.weight)
        elif init_strategy == "he_kaiming":
            nn.init.kaiming_normal_(layer.weight, nonlinearity="relu")

    with torch.no_grad():
        h = x
        for layer in layers:
            h = torch.relu(layer(h))
        return float(h.mean().item()), float(h.std().item())

print("=== 20-Layer Deep ReLU Network Activation Audit (Input Std = 1.000) ===")
for strat in ["too_small", "too_large", "xavier", "he_kaiming"]:
    m, s = test_activation_variance(strat)
    print(f"  Init: {strat:12} -> Layer-20 Mean: {m:10.3e} | Layer-20 Std: {s:10.3e}")
```

* **ការសង្កេតដ៏ច្បាស់លាស់៖**
  * `too_small` ($\sigma = 0.01$) $\implies$ Layer-20 Std $= 0.0$ (**Vanished!**)
  * `too_large` ($\sigma = 1.0$) $\implies$ Layer-20 Std $\sim 10^{20}$ (**Exploded!**)
  * `xavier` $\implies$ Layer-20 Std ថយចុះមក $\sim 10^{-3}$ (ព្រោះ ReLU កាត់ពាក់កណ្តាលរៀងរាល់ស្រទាប់!)
  * **`he_kaiming`** $\implies$ Layer-20 Std រក្សាបានស្ថិរភាពជុំវិញ **`~0.7–1.0`** ឆ្លងកាត់ទាំង $20$ ស្រទាប់!

---

### ៣.៣ ការបង្ហាញបញ្ហា Zero-Init Symmetry និងការប្រើប្រាស់ Gradient Clipping (`clip_grad_norm_`)

```python
import torch
import torch.nn as nn

# ១. ពិសោធន៍ Zero Initialization Symmetry Problem (គ្រប់ណឺរ៉ូនដូចគ្នាទាំងស្រុងក្រោយ 50 ជំហាន!)
torch.manual_seed(42)
X_s = torch.randn(32, 4)
y_s = torch.randint(0, 2, (32, 1), dtype=torch.float32)

zero_net = nn.Sequential(nn.Linear(4, 6), nn.Tanh(), nn.Linear(6, 1))
for m in zero_net.modules():
    if isinstance(m, nn.Linear):
        nn.init.zeros_(m.weight)
        nn.init.zeros_(m.bias)

opt = torch.optim.SGD(zero_net.parameters(), lr=0.1)
for _ in range(50):
    opt.zero_grad()
    nn.BCEWithLogitsLoss()(zero_net(X_s), y_s).backward()
    opt.step()

w1_rows = zero_net[0].weight.detach()
all_rows_identical = all(torch.allclose(w1_rows[0], w1_rows[i]) for i in range(1, len(w1_rows)))
print("=== ១. Zero Initialization Symmetry Trap ===")
print(f"  After 50 SGD steps, are ALL 6 hidden neurons still 100% identical? {all_rows_identical}!")

# ២. ការប្រើប្រាស់ Global Gradient Norm Clipping (clip_grad_norm_) ដើម្បីការពារ Exploding Gradients
torch.manual_seed(42)
deep_net = nn.Sequential(*[nn.Linear(64, 64) for _ in range(12)])
for m in deep_net.modules():
    if isinstance(m, nn.Linear):
        nn.init.normal_(m.weight, std=0.4)  # ធំបន្តិចដើម្បីបង្ក Exploding Gradient!

loss = deep_net(torch.randn(16, 64)).pow(2).mean()
loss.backward()

# ហៅ clip_grad_norm_ បន្ទាប់ពី loss.backward() និងមុន optimizer.step() ជានិច្ច!
max_norm = 1.0
norm_before = float(torch.nn.utils.clip_grad_norm_(deep_net.parameters(), max_norm=max_norm).item())
norm_after = float(torch.sqrt(sum(p.grad.pow(2).sum() for p in deep_net.parameters() if p.grad is not None)).item())

print("\n=== ២. Global Gradient Clipping (torch.nn.utils.clip_grad_norm_) ===")
print(f"  Global Grad Norm BEFORE Clipping : {norm_before:,.2f} (Exploding!)")
print(f"  Global Grad Norm AFTER  Clipping : {norm_after:.4f} (Safely capped at <= {max_norm}!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Vectorized Backpropagation** អនុវត្ត Chain Rule ពីស្រទាប់ចុងក្រោយ $L$ ត្រឡប់មកស្រទាប់ទី $1$ តាមសមីការគ្រឹះទាំង $4$ ($\boldsymbol{\delta}^{[l]}$, $\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[l]}}$, $\frac{\partial \mathcal{L}}{\partial \mathbf{b}^{[l]}}$) ដោយតម្រូវឱ្យរក្សាទុក Intermediate Activations ពី Forward Pass ក្នុង VRAM។
* **ហាមកំណត់ Weights ស្មើ $0$** ព្រោះវាបង្ក **Symmetry Problem** (ណឺរ៉ូនទាំងអស់ក្នុងស្រទាប់ដូចគ្នាជារៀងរហូត)។ ត្រូវប្រើ **Xavier Initialization** ($\frac{2}{n_{\text{in}} + n_{\text{out}}}$) សម្រាប់ Tanh/Sigmoid និង **He/Kaiming Initialization** ($\frac{2}{n_{\text{in}}}$) សម្រាប់ ReLU/GELU/SiLU។
* **Vanishing Gradients** ត្រូវបានដោះស្រាយដោយ ReLU/GELU/SiLU + He Init + Normalization + Residual Connections ($\mathbf{x} + F(\mathbf{x})$) ចំណែក **Exploding Gradients** ត្រូវបានទប់ស្កាត់ដោយ **Gradient Clipping (`clip_grad_norm_`)** មុន `optimizer.step()`។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាការហ្វឹកហាត់បណ្តាញសរសៃប្រសាទសិប្បនិម្មិត (`model.train()`) ប្រើប្រាស់អង្គចងចាំ GPU VRAM ច្រើនជាងការធ្វើ Inference (`with torch.no_grad():`) ដល់ $4\times$–$10\times$? ចូរពន្យល់ដោយយោងទៅលើសមីការទី ២ និងទី ៣ នៃ Backpropagation។
2. ហេតុអ្វីបានជារូបមន្តវ៉ារ្យង់នៃ **He/Kaiming Initialization** ($\text{Var}(W) = \frac{2}{n_{\text{in}}}$) មានមេគុណ **$2$** ធំជាង **Xavier Initialization** ($\text{Var}(W) = \frac{1}{n_{\text{in}}}$)?
3. ប្រសិនបើយើងកំណត់ **Weights** $\mathbf{W}^{[l]}$ ដោយ He Initialization ប៉ុន្តែកំណត់ **Biases** $\mathbf{b}^{[l]} = \mathbf{0}$ តើបណ្តាញនឹងជួបបញ្ហា **Symmetry Problem** ដែរឬទេ? ពន្យល់មូលហេតុ។
4. ពន្យល់តាមដេរីវេពីមូលហេតុដែល **Residual Connection ($\mathbf{y} = \mathbf{x} + F(\mathbf{x})$)** អាចជួយដោះស្រាយបញ្ហា Vanishing Gradients លើបណ្តាញជ្រៅ $50$–$100$ ស្រទាប់បាន។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Zero Weight Initialization ធ្វើឱ្យ MLP រៀនមិនចូល)៖** និស្សិតម្នាក់ចង់ឱ្យលទ្ធផលហ្វឹកហាត់ MLP មានភាពប្រាកដប្រជា $100\%$ ដូច្នេះគាត់កំណត់គ្រប់ `layer.weight` ស្មើ `0.0`។ ក្រោយហ្វឹកហាត់ $200$ Epochs លើ `make_moons` កំហុស Loss ជាប់គាំងត្រឹម `0.6931` ($\ln 2$) និង Accuracy ត្រឹម $50\%$!
* **សំណួរ៖** ហេតុអ្វីបានជា Loss ជាប់គាំងត្រឹម $\ln 2 \approx 0.6931$ ហើយតើត្រូវកែសម្រួលវិធីកំណត់ទម្ងន់យ៉ាងដូចម្តេចដើម្បីឱ្យលទ្ធផលនៅតែប្រាកដប្រជា (Reproducible) តែបំបែកស៊ីមេទ្រីបាន?

**ករណីទី ២ (`clip_grad_norm_` ដាក់ខុសទីតាំងក្នុង PyTorch Training Loop!)៖** វិស្វករម្នាក់ជួបបញ្ហា Exploding Gradients (`NaN` Loss) រួចបន្ថែម `clip_grad_norm_` ចូលក្នុង Training Loop ប៉ុន្តែ Loss នៅតែផ្ទុះ `NaN` ដដែល៖

```python
optimizer.zero_grad()
loss = criterion(model(xb), yb)
loss.backward()
optimizer.step()
torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)  # កំហុសទីតាំង!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `clip_grad_norm_` នៅបន្ទាត់ចុងក្រោយមិនជួយការពារ `NaN` ទាល់តែសោះ? តើត្រូវផ្លាស់ប្តូរលំដាប់បន្ទាត់កូដយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Manual Vectorized Backprop ជាមួយ Leaky ReLU និង Gradient Verification)៖**
   * កែសម្រួលកូដផ្នែក ៣.១ ដោយប្តូរ Activation ពី `ReLU` ទៅជា **`LeakyReLU(negative_slope=0.1)`** ($\alpha = 0.1$)។
   * សរសេរដេរីវេនៃ Leaky ReLU (`np.where(Z1 > 0, 1.0, 0.1)`) ក្នុង NumPy Backpropagation រួចផ្ទៀងផ្ទាត់ដោយ `np.allclose` ថា `dW1, db1, dW2, db2` ស្មើនឹង PyTorch Autograd (`nn.LeakyReLU(0.1)`) បេះបិទ!
2. **លំហាត់ទី ២ (ប្រៀបធៀប Gradient Flow លើបណ្តាញជ្រៅ 30 ស្រទាប់៖ Plain Deep MLP ធៀបនឹង Residual MLP!)៖**
   * បង្កើតបណ្តាញជ្រៅ $30$ ស្រទាប់ (`dim = 64`, ប្រើ Tanh + Xavier Init) ចំនួន $2$ កំណែ៖
     1. **Plain 30-Layer MLP:** $\mathbf{h}_{l} = \tanh(\mathbf{W}_l \mathbf{h}_{l-1})$
     2. **Residual 30-Layer MLP:** $\mathbf{h}_{l} = \mathbf{h}_{l-1} + 0.1 \cdot \tanh(\mathbf{W}_l \mathbf{h}_{l-1})$
   * គណនា Loss និងហៅ `.backward()` រួចប្រៀបធៀប **Layer-1 Weight Gradient Norm** រវាងបណ្តាញទាំងពីរ ដើម្បីឃើញផ្ទាល់ភ្នែកនូវអានុភាពនៃ **Gradient Highway** ក្នុង Residual Connections!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. តាមសមីការទី ២ និងទី ៣ នៃ Backpropagation ($\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[l]}} = (\boldsymbol{\delta}^{[l]})^T \mathbf{A}^{[l-1]}$ និង $\boldsymbol{\delta}^{[l]} = (\boldsymbol{\delta}^{[l+1]}\mathbf{W}^{[l+1]}) \odot g'^{[l]}(\mathbf{Z}^{[l]})$) ការគណនាក្រាដ្យង់តម្រូវឱ្យប្រើតង់ស័រ $\mathbf{A}^{[l-1]}$ និង $\mathbf{Z}^{[l]}$ ពី Forward Pass ដូច្នេះ PyTorch ត្រូវផ្ទុក Intermediate Activations គ្រប់ស្រទាប់ទាំងអស់ (បូកនឹង Optimizer States ដូច Adam) ក្នុង VRAM ទើបស៊ីអង្គចងចាំច្រើនជាង Inference ដល់ $4\times$–$10\times$។
2. ដោយសារអនុគមន៍ $\text{ReLU}(z) = \max(0, z)$ កាត់តម្លៃអវិជ្ជមានពាក់កណ្តាលនៃរបាយស៊ីមេទ្រីចោលទៅជា $0$ វាធ្វើឱ្យវ៉ារ្យង់នៃ Activations ថយចុះពាក់កណ្តាល ($\frac{1}{2}$) នៅរាល់ស្រទាប់។ ដូច្នេះ He Initialization គុណវ៉ារ្យង់ទម្ងន់នឹង **$2$** ($\text{Var}(W) = \frac{2}{n_{\text{in}}}$) ដើម្បីទូទាត់ការបាត់បង់ពាក់កណ្តាលនោះ និងរក្សា $\text{Var}(a^{[l]}) \approx \text{Var}(a^{[l-1]})$។
3. **ទេ មិនជួបបញ្ហា Symmetry Problem ទេ!** ព្រោះទម្ងន់ $\mathbf{W}^{[l]}$ នៃណឺរ៉ូននីមួយៗមានតម្លៃចៃដន្យខុសៗគ្នា ធ្វើឱ្យ Pre-activations $z_j = \mathbf{w}_j^T\mathbf{a} + 0$ របស់ណឺរ៉ូននីមួយៗខុសគ្នាភ្លាមៗតាំងពីជំហានទី $1$ ហើយក្រាដ្យង់ធៀបនឹង $b_j$ ក៏ខុសគ្នាតាមដែរ។
4. សម្រាប់ Residual Block $\mathbf{y} = \mathbf{x} + F(\mathbf{x})$ តាមវិធានច្រវាក់៖
   $$\frac{\partial \mathcal{L}}{\partial \mathbf{x}} = \frac{\partial \mathcal{L}}{\partial \mathbf{y}} \left( \mathbf{I} + \frac{\partial F(\mathbf{x})}{\partial \mathbf{x}} \right) = \frac{\partial \mathcal{L}}{\partial \mathbf{y}} + \frac{\partial \mathcal{L}}{\partial \mathbf{y}} \frac{\partial F(\mathbf{x})}{\partial \mathbf{x}}$$
   ទោះបីជាក្រាដ្យង់ឆ្លងកាត់ $\frac{\partial F(\mathbf{x})}{\partial \mathbf{x}}$ រួមតូចជិតសូន្យក៏ដោយ តួ $\frac{\partial \mathcal{L}}{\partial \mathbf{y}}$ នៅតែអាចហូរត្រឡប់ទៅស្រទាប់មុនៗដោយផ្ទាល់តាមម៉ាទ្រីសឯកតា $\mathbf{I}$ ដោយមិនរលាយបាត់ឡើយ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Zero Initialization)៖** ការកំណត់ `weight = 0` បង្ក Symmetry Problem (ណឺរ៉ូនលាក់កំបាំងទាំងអស់ស្មើ $0$ ដូចគ្នា មិនអាចរៀន Features មិនមែនលីនែអ៊ែរបានទេ ដូច្នេះម៉ូដែលទស្សន៍ទាយ $\hat{p} = 0.5 \implies \text{BCE} = -\ln(0.5) = 0.6931$)។ **ដំណោះស្រាយ៖** ប្រើ `torch.manual_seed(42)` ដើម្បីធានាភាពប្រាកដប្រជា (Reproducibility) រួចប្រើ **`nn.init.kaiming_normal_`** (ឬ Default Init របស់ PyTorch) ជំនួស `zeros_`!
2. **ករណីទី ២ (`clip_grad_norm_` ក្រោយ `optimizer.step()`)៖** `optimizer.step()` បានយកក្រាដ្យង់ដែលផ្ទុះធំមហាសាលទៅកែប្រែទម្ងន់ម៉ូដែល (ធ្វើឱ្យទម្ងន់ក្លាយជា `NaN`) **រួចទៅហើយ** មុនពេល `clip_grad_norm_` ត្រូវបានហៅ! **កូដកែសម្រួល៖** ត្រូវដាក់ `clip_grad_norm_` **នៅចន្លោះ `loss.backward()` និង `optimizer.step()` ជានិច្ច**៖
   ```python
   optimizer.zero_grad()
   loss = criterion(model(xb), yb)
   loss.backward()
   torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
   optimizer.step()
   ```

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Manual Vectorized Backprop ជាមួយ LeakyReLU(0.1) ---
torch.manual_seed(42)
B, d_in, d_hid, d_out = 16, 5, 8, 1
alpha = 0.1
X_t = torch.randn(B, d_in, dtype=torch.float64)
y_t = torch.randint(0, 2, (B, d_out), dtype=torch.float64)

pt_lrelu = nn.Sequential(
    nn.Linear(d_in, d_hid, dtype=torch.float64),
    nn.LeakyReLU(negative_slope=alpha),
    nn.Linear(d_hid, d_out, dtype=torch.float64),
)
nn.BCEWithLogitsLoss()(pt_lrelu(X_t), y_t).backward()

X, y = X_t.numpy(), y_t.numpy()
W1, b1 = pt_lrelu[0].weight.detach().numpy(), pt_lrelu[0].bias.detach().numpy()
W2, b2 = pt_lrelu[2].weight.detach().numpy(), pt_lrelu[2].bias.detach().numpy()

Z1 = X @ W1.T + b1
A1 = np.where(Z1 > 0.0, Z1, alpha * Z1)
P_hat = 1.0 / (1.0 + np.exp(-(A1 @ W2.T + b2)))

delta2 = (P_hat - y) / B
dW2, db2 = delta2.T @ A1, np.sum(delta2, axis=0)
lrelu_deriv = np.where(Z1 > 0.0, 1.0, alpha)
delta1 = (delta2 @ W2) * lrelu_deriv
dW1, db1 = delta1.T @ X, np.sum(delta1, axis=0)

print("=== Lab 1: Manual LeakyReLU(0.1) Vectorized Backprop vs PyTorch ===")
print(
    f"All 4 Grads Match PyTorch: "
    f"{np.allclose(dW1, pt_lrelu[0].weight.grad.numpy()) and np.allclose(db1, pt_lrelu[0].bias.grad.numpy()) and np.allclose(dW2, pt_lrelu[2].weight.grad.numpy()) and np.allclose(db2, pt_lrelu[2].bias.grad.numpy())}\n"
)

# --- ដំណោះស្រាយលំហាត់ទី ២៖ 30-Layer Plain Tanh MLP vs 30-Layer Residual MLP ---
class DeepCompareNet(nn.Module):
    def __init__(self, n_layers: int = 30, dim: int = 64, use_residual: bool = False) -> None:
        super().__init__()
        self.use_residual = use_residual
        self.layers = nn.ModuleList([nn.Linear(dim, dim) for _ in range(n_layers)])
        for layer in self.layers:
            nn.init.xavier_normal_(layer.weight)
            nn.init.zeros_(layer.bias)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        h = x
        for layer in self.layers:
            out = torch.tanh(layer(h))
            h = h + 0.1 * out if self.use_residual else out
        return h

torch.manual_seed(42)
X_in = torch.randn(32, 64)
y_target = torch.randn(32, 64)

print("=== Lab 2: 30-Layer Deep Tanh Network — Plain vs Residual Gradient Flow ===")
for name, is_res in [("Plain 30-Layer MLP   ", False), ("Residual 30-Layer MLP", True)]:
    torch.manual_seed(42)
    net = DeepCompareNet(n_layers=30, dim=64, use_residual=is_res)
    loss = nn.MSELoss()(net(X_in), y_target)
    loss.backward()
    g1 = float(net.layers[0].weight.grad.norm().item())
    g30 = float(net.layers[-1].weight.grad.norm().item())
    print(f"  {name} | Layer-1 Grad Norm: {g1:.2e} | Layer-30 Grad Norm: {g30:.2e} | Ratio (L1/L30): {g1/(g30+1e-12):.2e}")
```