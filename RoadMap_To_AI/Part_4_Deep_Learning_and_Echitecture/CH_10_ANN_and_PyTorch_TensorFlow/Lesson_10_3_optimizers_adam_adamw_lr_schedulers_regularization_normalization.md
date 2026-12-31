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

### មេរៀនទី ១០.៣៖ ក្បួនដោះស្រាយ Optimization កម្រិតខ្ពស់, LR Schedulers, Regularization និង Normalization

*(Advanced Optimizers: SGD+Momentum, RMSprop, Adam, AdamW, LR Schedulers, Regularization, and Normalization: BatchNorm, LayerNorm, RMSNorm)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`torch.optim`, `torch.optim.lr_scheduler`, `nn.BatchNorm1d`, `nn.LayerNorm`, `nn.Dropout`), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ស្រាយបញ្ជាក់ និងប្រៀបធៀបក្បួនដោះស្រាយ Optimization កម្រិតខ្ពស់** រួមមាន **SGD+Momentum**, **RMSprop**, **Adam** និង **AdamW** (Decoupled Weight Decay) ព្រមទាំងយល់ដឹងពីតម្លៃអង្គចងចាំ GPU VRAM នៃ Optimizer States ($2\times$–$3\times$ នៃទំហំប៉ារ៉ាម៉ែត្រ)។
2. **រចនា និងអនុវត្តយុទ្ធសាស្ត្រ Learning Rate Scheduling** កម្រិតឧស្សាហកម្ម រួមមាន **Linear Warmup + Cosine Annealing**, **OneCycleLR** និង **ReduceLROnPlateau** ដើម្បីឱ្យការហ្វឹកហាត់រួមគ្នាលឿន និងមានស្ថិរភាព។
3. **អនុវត្តបច្ចេកទេស Regularization ក្នុង Deep Learning** បានត្រឹមត្រូវ រួមមាន **Inverted Dropout**, **Decoupled Weight Decay** (ដោយមិនដាក់ Weight Decay លើ Biases និង Normalization Parameters), **Label Smoothing** និង **Early Stopping**។
4. **ពន្យល់ និងអនុវត្តស្រទាប់ Normalization ទាំង ៣** គឺ **BatchNorm**, **LayerNorm** និង **RMSNorm** ព្រមទាំងដឹងពីភាពខុសគ្នារវាង `model.train()` និង `model.eval()` និងមូលហេតុដែល CNNs ប្រើ BatchNorm ចំណែក Transformers/LLMs ប្រើ LayerNorm / RMSNorm។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១០.២ យើងបានរៀនពីរបៀបគណនាក្រាដ្យង់ $\mathbf{g}_t = \nabla_{\boldsymbol{\theta}} \mathcal{L}(\boldsymbol{\theta}_{t-1})$ តាម Backpropagation និងការកំណត់ទម្ងន់ដំបូង (Xavier/He Init)។ ប៉ុន្តែដើម្បីហ្វឹកហាត់បណ្តាញសរសៃប្រសាទជ្រៅៗ ឬម៉ូដែល LLMs ឱ្យរួមគ្នាបានលឿន មិនផ្ទុះ `NaN` និងមិន Overfit យើងត្រូវការសសរស្តម្ភវិស្វកម្មទាំង $3$ គឺ **Adaptive Optimizers + LR Schedulers**, **Deep Regularization** និង **Normalization Layers**។

### ២.១ ការវិវត្តនៃ Optimizers៖ ពី SGD+Momentum ទៅ RMSprop, Adam និង AdamW

#### ១. RMSprop (Root Mean Square Propagation)
ក្នុង SGD ធម្មតា គ្រប់ប៉ារ៉ាម៉ែត្រទាំងអស់ប្រើ Learning Rate $\eta$ ដូចគ្នា ធ្វើឱ្យប៉ារ៉ាម៉ែត្រដែលមានក្រាដ្យង់ធំញឹកញាប់លោតរេខ្លាំង ខណៈប៉ារ៉ាម៉ែត្រកម្រ (Sparse Features) រៀនយឺតណាស់។ **RMSprop** រក្សាទុក **Exponential Moving Average (EMA) នៃការ៉េក្រាដ្យង់** $\mathbf{v}_t$ ដើម្បីកែសម្រួល Learning Rate **ដាច់ដោយឡែកសម្រាប់ប៉ារ៉ាម៉ែត្រនីមួយៗ**៖

$$\mathbf{v}_t = \beta_2 \mathbf{v}_{t-1} + (1 - \beta_2)\mathbf{g}_t^2, \qquad \boldsymbol{\theta}_t = \boldsymbol{\theta}_{t-1} - \frac{\eta}{\sqrt{\mathbf{v}_t} + \varepsilon}\mathbf{g}_t$$

#### ២. Adam (Adaptive Moment Estimation — Kingma & Ba, 2015)
**Adam** រួមបញ្ចូលគុណសម្បត្តិទាំងពីរគឺ **Momentum (First Moment $\mathbf{m}_t$)** និង **RMSprop (Second Moment $\mathbf{v}_t$)** បូកនឹង **Bias Correction** ដើម្បីកែតម្រូវតម្លៃដំបូងដែលចាប់ផ្តើមពី $\mathbf{m}_0 = \mathbf{0}, \mathbf{v}_0 = \mathbf{0}$ (ស្តង់ដារ៖ $\beta_1 = 0.9, \; \beta_2 = 0.999, \; \varepsilon = 10^{-8}$)៖

1. **បច្ចុប្បន្នភាព First & Second Moments៖**
   $$\mathbf{m}_t = \beta_1 \mathbf{m}_{t-1} + (1 - \beta_1)\mathbf{g}_t, \qquad \mathbf{v}_t = \beta_2 \mathbf{v}_{t-1} + (1 - \beta_2)\mathbf{g}_t^2$$
2. **Bias Correction (សំខាន់ខ្លាំងនៅជំហានដំបូងៗ $t = 1, 2, \dots, 20$)៖**
   $$\hat{\mathbf{m}}_t = \frac{\mathbf{m}_t}{1 - \beta_1^t}, \qquad \hat{\mathbf{v}}_t = \frac{\mathbf{v}_t}{1 - \beta_2^t}$$
3. **Parameter Update៖**
   $$\boldsymbol{\theta}_t = \boldsymbol{\theta}_{t-1} - \eta \frac{\hat{\mathbf{m}}_t}{\sqrt{\hat{\mathbf{v}}_t} + \varepsilon}$$

#### ៣. AdamW (Decoupled Weight Decay — Loshchilov & Hutter, 2019 — ស្តង់ដារលេខ ១ សម្រាប់ Transformers/LLMs!)
* **កំហុសលាក់កំបាំងនៃ $L_2$ Regularization ក្នុង Adam ធម្មតា៖** ក្នុង SGD ធម្មតា ការបូក $L_2$ Penalty ($\mathbf{g}_t \leftarrow \mathbf{g}_t + \lambda \boldsymbol{\theta}_{t-1}$) ស្មើនឹង Weight Decay បេះបិទ។ ប៉ុន្តែក្នុង **Adam** ការបូក $\lambda \boldsymbol{\theta}_{t-1}$ ចូលក្នុង $\mathbf{g}_t$ ធ្វើឱ្យតួ Regularization ត្រូវបាន **ចែកនឹង $\sqrt{\hat{\mathbf{v}}_t}$**! ដូច្នេះទម្ងន់ដែលមានក្រាដ្យង់ធំទទួលការពិន័យតិចជាងទម្ងន់ដែលមានក្រាដ្យង់តូច ដែលបំផ្លាញប្រសិទ្ធភាព Regularization!
* **ដំណោះស្រាយរបស់ AdamW (Decoupled Weight Decay)៖** ញែកតួ Weight Decay ចេញពី Adaptive Gradient Step ដោយបង្រួមទម្ងន់ដោយផ្ទាល់៖

$$\boldsymbol{\theta}_t = \boldsymbol{\theta}_{t-1} - \eta \lambda \boldsymbol{\theta}_{t-1} - \eta \frac{\hat{\mathbf{m}}_t}{\sqrt{\hat{\mathbf{v}}_t} + \varepsilon}$$

| Optimizer | Adaptive LR? | Momentum? | VRAM States / Param | ពេលណាគួរប្រើ? |
| :--- | :---: | :---: | :---: | :--- |
| **SGD + Momentum** | ទេ | បាទ/ចាស | $1\times$ ($\mathbf{v}$) | Computer Vision (CNNs/ResNet) ជារឿយៗផ្តល់ Flat Minima & Generalization ល្អបំផុតពេល Tune LR ល្អ |
| **RMSprop** | បាទ/ចាស | Optional | $1\times$ ($\mathbf{v}$) | Reinforcement Learning (DQN), RNNs |
| **Adam** | បាទ/ចាស | បាទ/ចាស | $2\times$ ($\mathbf{m}, \mathbf{v}$) | Prototyping រហ័ស (តែមិនគួរប្រើជាមួយ `weight_decay > 0` ទេ!) |
| **AdamW** | **បាទ/ចាស** | **បាទ/ចាស** | $2\times$ ($\mathbf{m}, \mathbf{v}$) | **ស្តង់ដារឧស្សាហកម្មសម្រាប់ MLPs, ViTs, Transformers & LLMs!** |

---

### ២.២ Learning Rate Schedulers (Warmup + Cosine Annealing, OneCycleLR, ReduceLROnPlateau)

ការប្រើ Learning Rate ថេរតែមួយពេញការហ្វឹកហាត់មិនដែលផ្តល់លទ្ធផលល្អបំផុតឡើយ។ យុទ្ធសាស្ត្រស្តង់ដារទាំង $3$ ក្នុង Deep Learning៖

1. **Linear Warmup + Cosine Annealing (ស្តង់ដារដាច់ខាតសម្រាប់ Transformers & LLMs)៖**
   * **Warmup Phase ($t \le T_{\text{warm}}$, ឧ. $5\%$–$10\%$ នៃជំហានសរុប)៖** បង្កើន $\eta_t$ ជាលីនែអ៊ែរពី $0 \to \eta_{\max}$។ *ហេតុអ្វី?* នៅជំហានដំបូងៗ ទម្ងន់ចៃដន្យមានក្រាដ្យង់ធំ ហើយការប៉ាន់ស្មាន $\hat{\mathbf{v}}_t$ របស់ Adam នៅមានវ៉ារ្យង់ខ្ពស់ — Warmup ការពារកុំឱ្យជំហានដំបូងបំផ្លាញស្ថិរភាពបណ្តាញ!
   * **Cosine Decay Phase ($T_{\text{warm}} < t \le T_{\text{total}}$)៖** បន្ថយ $\eta_t$ យ៉ាងរលូនតាមខ្សែកោងកូស៊ីនុសពី $\eta_{\max} \to \eta_{\min}$ ដើម្បីចូលបាតជ្រលងយ៉ាងសុក្រឹត។
2. **OneCycleLR (Super-Convergence — Leslie Smith)៖** បង្កើន $\eta$ ឡើងខ្ពស់រួចទម្លាក់ចុះជ្រៅក្នុង $1$ វដ្ត (បញ្ច្រាសជាមួយ Momentum) ជួយឱ្យបណ្តាញរួមគ្នាលឿនជាងធម្មតា $3\times$–$5\times$ (ត្រូវហៅ `scheduler.step()` **រៀងរាល់ Batch/Step**!)។
3. **ReduceLROnPlateau៖** តាមដាន Validation Loss ហើយបន្ថយ $\eta \leftarrow \gamma \cdot \eta$ (ឧ. `factor=0.5`) នៅពេល Validation Loss ជាប់គាំងអស់ `patience` Epochs (ហៅ `scheduler.step(val_loss)` ចុងបញ្ចប់នៃ Epoch)។

---

### ២.៣ បច្ចេកទេស Regularization ក្នុង Deep Learning

បណ្តាញ Deep Neural Networks មានប៉ារ៉ាម៉ែត្ររាប់សែនដល់រាប់ពាន់លាន ដូច្នេះវាងាយ **Overfit** ខ្លាំង។ វិធីទប់ស្កាត់ស្នូលទាំង $4$៖

1. **Inverted Dropout (`nn.Dropout(p=0.2)`)៖** ក្នុងពេលហ្វឹកហាត់ (`model.train()`) បិទណឺរ៉ូននីមួយៗដោយចៃដន្យតាមប្រូបាប៊ីលីតេ $p$ រួចចែកតម្លៃណឺរ៉ូនដែលនៅសល់នឹង $(1 - p)$ ដើម្បីរក្សាតម្លៃរំពឹងទុកឱ្យនៅដដែល (ដូចការហ្វឹកហាត់ Ensemble នៃបណ្តាញរង $2^n$ ព្រមគ្នា!)។ នៅពេល Inference (`model.eval()`) Dropout ត្រូវបាន **បិទទាំងស្រុង** (ប្រើគ្រប់ណឺរ៉ូន $100\%$)។
2. **Decoupled Weight Decay (Best Practice: Selective Parameter Groups)៖** ក្នុង `AdamW`, **ហាមដាក់ Weight Decay លើ Biases និង Normalization Parameters ($\gamma, \beta$ — 1D Tensors)!** ត្រូវដាក់ `weight_decay` តែលើ Weight Matrices ($2\text{D}+$ Tensors) ប៉ុណ្ណោះ។
3. **Label Smoothing (`nn.CrossEntropyLoss(label_smoothing=0.1)`)៖** បម្លែង Hard One-Hot Target $[1, 0, 0]$ ទៅជា Soft Target $\tilde{y}_k = (1 - \varepsilon)y_k + \frac{\varepsilon}{K}$ ដើម្បីការពារ Overconfidence និងកែលម្អ Probability Calibration។
4. **Early Stopping៖** រក្សាទុក `state_dict` នៃម៉ូដែលដែលមាន Validation Loss ទាបបំផុត ហើយបញ្ឈប់ការហ្វឹកហាត់នៅពេល Validation Loss ឈប់ប្រសើរឡើង។

---

### ២.៤ Normalization Layers៖ BatchNorm, LayerNorm និង RMSNorm

នៅពេលហ្វឹកហាត់បណ្តាញជ្រៅ របាយនៃ Activations ចូលទៅស្រទាប់នីមួយៗប្រែប្រួលឥតឈប់ឈរ ធ្វើឱ្យផ្ទៃកំហុសមិនរលូន និងពិបាកប្រើ Learning Rate ធំ។ **Normalization Layers** ធ្វើឱ្យ Activations មានមធ្យម $0$ និងវ៉ារ្យង់ $1$ រួចអនុវត្ត Affine Transform ដែលអាចរៀនបាន ($\gamma, \beta$) ដើម្បីកុំឱ្យបាត់បង់សមត្ថភាពតំណាង៖

$$\hat{\mathbf{h}} = \frac{\mathbf{h} - \boldsymbol{\mu}}{\sqrt{\boldsymbol{\sigma}^2 + \varepsilon}}, \qquad \mathbf{y} = \boldsymbol{\gamma} \odot \hat{\mathbf{h}} + \boldsymbol{\beta}$$

ភាពខុសគ្នាស្នូលរវាង **BatchNorm**, **LayerNorm** និង **RMSNorm** ស្ថិតនៅលើ **អ័ក្សណាដែលវាគណនា $\boldsymbol{\mu}$ និង $\boldsymbol{\sigma}^2$**!

```
  Input Tensor Shape (Batch B, Features D):
  
    BatchNorm (គណនាតាមជួរឈរ — ឆ្លងកាត់ Batch B):     LayerNorm / RMSNorm (គណនាតាមជួរដេក — ក្នុង 1 Sample):
        Feat 1   Feat 2   Feat 3                          Feat 1   Feat 2   Feat 3
      ┌────────┐                                        ┌──────────────────────────┐
    B1│  x11   │  x12     x13                         B1│  x11     x12     x13     │ <-- ឯករាជ្យពី Batch Size!
    B2│  x21   │  x22     x23                         B2│  x21     x22     x23     │
    B3│  x31   │  x32     x33                         B3│  x31     x32     x33     │
      └────────┘
         ▲ ត្រូវការ Batch Size ធំល្មម!
```

1. **Batch Normalization (`nn.BatchNorm1d` / `nn.BatchNorm2d` — Ioffe & Szegedy, 2015)៖**
   * គណនា $\mu_j, \sigma_j^2$ ឆ្លងកាត់ **Mini-Batch ($B$ គំរូ)** សម្រាប់ Feature/Channel $j$ នីមួយៗ។
   * ក្នុងពេលហ្វឹកហាត់ (`model.train()`): ប្រើស្ថិតិនៃ Batch បច្ចុប្បន្ន និងរក្សាទុក **Running Mean / Running Variance** (EMA)។ ក្នុងពេល Inference (`model.eval()`): ប្រើ Running Mean / Variance ថេរ (ដូច្នេះអាចទស្សន៍ទាយម្តង $1$ គំរូបាន!)។
   * *ដែនកំណត់៖* ខ្សោយនៅពេល Batch Size តូច ($B \le 4$) និងពិបាកប្រើលើលំដាប់អត្ថបទប្រវែងខុសគ្នា (Variable-Length Sequences)។
2. **Layer Normalization (`nn.LayerNorm` — Ba et al., 2016)៖**
   * គណនា $\mu_i, \sigma_i^2$ ឆ្លងកាត់ **គ្រប់ Features ទាំង $D$ នៃគំរូ/Token តែ $1$** ដាច់ដោយឡែកពីគ្នា!
   * **ឥរិយាបថដូចគ្នា $100\%$ ទាំងក្នុង `train()` និង `eval()`** ហើយមិនអាស្រ័យលើ Batch Size ទេ $\implies$ ស្តង់ដារសម្រាប់ **Transformers (BERT, GPT)** និង **RNNs**!
3. **RMSNorm (`nn.RMSNorm` — Zhang & Sennrich, 2019 — ស្តង់ដារ LLMs ជំនាន់ថ្មី Llama 3 / Gemma / Qwen!)៖**
   * កាត់ចោលការគណនា Mean-Centering ($\mu$) និង Bias ($\beta$) ដោយប្រើតែ **Root Mean Square** នៃវ៉ិចទ័រគំរូនីមួយៗ៖
     $$\text{RMS}(\mathbf{x}) = \sqrt{\frac{1}{D}\sum_{j=1}^{D} x_j^2 + \varepsilon}, \qquad \mathbf{y} = \frac{\mathbf{x}}{\text{RMS}(\mathbf{x})} \odot \boldsymbol{\gamma}$$
   * **គុណសម្បត្តិ៖** លឿនជាង LayerNorm ពី $10\%$–$40\%$ លើ GPU ដោយរក្សាគុណភាពហ្វឹកហាត់ដូចគ្នាបេះបិទ!

| ស្រទាប់ Normalization | អ័ក្សគណនាស្ថិតិ | អាស្រ័យលើ Batch Size? | ខុសគ្នារវាង `train()` vs `eval()`? | ការប្រើប្រាស់ស្នូលក្នុង AI |
| :--- | :--- | :---: | :---: | :--- |
| **BatchNorm** | តាមជួរឈរ (ឆ្លង Batch $B$) | **បាទ/ចាស (ត្រូវការ $B \ge 16$)** | **បាទ/ចាស (Running Stats)** | **CNNs (ResNet, EfficientNet), Tabular MLPs** |
| **LayerNorm** | តាមជួរដេក (ក្នុង $1$ Token/Sample) | **ទេ ($B=1$ ក៏បាន!)** | **ទេ (ដូចគ្នា ១០០%)** | **Transformers (BERT, GPT, ViT), RNNs** |
| **RMSNorm** | តាមជួរដេក (គ្មាន Mean Centering) | **ទេ ($B=1$ ក៏បាន!)** | **ទេ (ដូចគ្នា ១០០%)** | **Modern LLMs (Llama 3, Gemma, Qwen, DeepSeek)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការកសាង `ModernMLP` (LayerNorm + GELU + Dropout), Selective AdamW & Warmup + Cosine Scheduler

```python
import math
import torch
import torch.nn as nn
from sklearn.datasets import load_digits
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from torch.utils.data import DataLoader, TensorDataset

class ModernMLP(nn.Module):
    """MLP ទំនើបប្រើ Linear -> LayerNorm -> GELU -> Dropout (ស្តង់ដារឧស្សាហកម្ម)។"""

    def __init__(self, in_dim: int, hidden_dim: int, num_classes: int, dropout: float = 0.25) -> None:
        super().__init__()
        self.net = nn.Sequential(
            nn.Linear(in_dim, hidden_dim),
            nn.LayerNorm(hidden_dim),
            nn.GELU(),
            nn.Dropout(p=dropout),
            nn.Linear(hidden_dim, hidden_dim),
            nn.LayerNorm(hidden_dim),
            nn.GELU(),
            nn.Dropout(p=dropout),
            nn.Linear(hidden_dim, num_classes),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.net(x)

def build_selective_adamw(model: nn.Module, lr: float = 3e-3, weight_decay: float = 1e-2) -> torch.optim.AdamW:
    """បំបែក Parameter Groups៖ ដាក់ Weight Decay តែលើ Weights (>=2D), មិនដាក់លើ Biases/Norms (1D)!"""
    decay_params = [p for p in model.parameters() if p.requires_grad and p.ndim >= 2]
    no_decay_params = [p for p in model.parameters() if p.requires_grad and p.ndim < 2]
    return torch.optim.AdamW(
        [
            {"params": decay_params, "weight_decay": weight_decay},
            {"params": no_decay_params, "weight_decay": 0.0},
        ],
        lr=lr,
    )

# ១. រៀបចំទិន្នន័យ Digits (64 Features, 10 Classes)
digits = load_digits()
X_tr, X_te, y_tr, y_te = train_test_split(digits.data, digits.target, test_size=0.25, stratify=digits.target, random_state=42)
sc = StandardScaler()
X_tr_t = torch.tensor(sc.fit_transform(X_tr), dtype=torch.float32)
X_te_t = torch.tensor(sc.transform(X_te), dtype=torch.float32)
y_tr_t = torch.tensor(y_tr, dtype=torch.long)

loader = DataLoader(TensorDataset(X_tr_t, y_tr_t), batch_size=64, shuffle=True)

# ២. ប្រៀបធៀប SGD+Momentum vs AdamW + Linear Warmup + Cosine Annealing + Label Smoothing
def train_and_eval(opt_name: str, epochs: int = 35) -> tuple[float, float]:
    torch.manual_seed(42)
    model = ModernMLP(in_dim=64, hidden_dim=128, num_classes=10, dropout=0.25)
    criterion = nn.CrossEntropyLoss(label_smoothing=0.05)

    total_steps = epochs * len(loader)
    warmup_steps = int(0.10 * total_steps)

    if opt_name == "SGD+Momentum":
        optimizer = torch.optim.SGD(model.parameters(), lr=0.05, momentum=0.9, weight_decay=1e-3)
    else:
        optimizer = build_selective_adamw(model, lr=3e-3, weight_decay=2e-2)

    # Linear Warmup (10% steps) -> Cosine Annealing (90% steps) តាម LambdaLR
    def lr_lambda(step: int) -> float:
        if step < warmup_steps:
            return float(step + 1) / max(1, warmup_steps)
        progress = float(step - warmup_steps) / max(1, total_steps - warmup_steps)
        return 0.05 + 0.95 * 0.5 * (1.0 + math.cos(math.pi * progress))

    scheduler = torch.optim.lr_scheduler.LambdaLR(optimizer, lr_lambda=lr_lambda)

    model.train()
    for _ in range(epochs):
        for xb, yb in loader:
            optimizer.zero_grad()
            loss = criterion(model(xb), yb)
            loss.backward()
            torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
            optimizer.step()
            scheduler.step()  # Step-level Scheduler (ហៅរៀងរាល់ Batch!)

    model.eval()  # សំខាន់បំផុត៖ បិទ Dropout មុនពេលវាយតម្លៃ!
    with torch.no_grad():
        tr_acc = accuracy_score(y_tr, model(X_tr_t).argmax(dim=1).numpy())
        te_acc = accuracy_score(y_te, model(X_te_t).argmax(dim=1).numpy())
    return tr_acc, te_acc

print("=== ModernMLP (LayerNorm + GELU + Dropout + Label Smoothing + Warmup/Cosine) ===")
for name in ["SGD+Momentum", "AdamW (Selective)"]:
    tr_a, te_a = train_and_eval(name)
    print(f"  {name:18} | Train Acc: {tr_a*100:5.2f}% | Hold-out Test Acc: {te_a*100:5.2f}%")
```

---

### ៣.២ ការសរសេរ និងផ្ទៀងផ្ទាត់ BatchNorm1d, LayerNorm និង RMSNorm ពីសូន្យដោយ PyTorch

```python
import torch
import torch.nn as nn

torch.manual_seed(42)
B, D = 8, 6
X = torch.randn(B, D) * 3.0 + 5.0  # Mean ~ 5, Std ~ 3
eps = 1e-5

# ១. BatchNorm1d ពីសូន្យ (គណនាតាម dim=0 ឆ្លងកាត់ Batch!)
bn_mean = X.mean(dim=0, keepdim=True)
bn_var = X.var(dim=0, unbiased=False, keepdim=True)
X_bn_manual = (X - bn_mean) / torch.sqrt(bn_var + eps)
X_bn_pt = nn.BatchNorm1d(D, eps=eps, affine=False)(X)

# ២. LayerNorm ពីសូន្យ (គណនាតាម dim=-1 ក្នុង Sample នីមួយៗ!)
ln_mean = X.mean(dim=-1, keepdim=True)
ln_var = X.var(dim=-1, unbiased=False, keepdim=True)
X_ln_manual = (X - ln_mean) / torch.sqrt(ln_var + eps)
X_ln_pt = nn.LayerNorm(D, eps=eps, elementwise_affine=False)(X)

# ៣. RMSNorm ពីសូន្យ (ស្តង់ដារ LLMs: គ្មាន Mean Centering!)
rms = torch.sqrt(X.pow(2).mean(dim=-1, keepdim=True) + eps)
X_rms_manual = X / rms

print("=== From-Scratch Verification of BatchNorm, LayerNorm & RMSNorm ===")
print(f"BatchNorm1d Match PyTorch : {torch.allclose(X_bn_manual, X_bn_pt, atol=1e-5)}")
print(f"LayerNorm   Match PyTorch : {torch.allclose(X_ln_manual, X_ln_pt, atol=1e-5)}")
print(f"BatchNorm Col Means (~0)  : {X_bn_manual.mean(dim=0).round(decimals=3).tolist()[:3]}")
print(f"LayerNorm Row Means (~0)  : {X_ln_manual.mean(dim=-1).round(decimals=3).tolist()[:3]}")
print(f"RMSNorm   Row RMS   (~1)  : {torch.sqrt(X_rms_manual.pow(2).mean(dim=-1)).round(decimals=3).tolist()[:3]}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **AdamW** (Decoupled Weight Decay) គឺជា Optimizer ស្តង់ដារសម្រាប់ Deep Learning និង Transformers (ដាក់ `weight_decay` តែលើ Weights $\ge 2\text{D}$ មិនដាក់លើ Biases/Norms) ដោយចំណាយ VRAM បន្ថែម $2\times$ សម្រាប់រក្សាទុក States $(\mathbf{m}_t, \mathbf{v}_t)$។
* **Linear Warmup + Cosine Annealing** និង **OneCycleLR** ជួយការពារអស្ថិរភាពនៅជំហានដំបូងៗ និងនាំម៉ូដែលចូលបាតជ្រលងយ៉ាងរលូន។
* **Regularization:** ប្រើ **Inverted Dropout** (`model.train()` vs `model.eval()`), **Decoupled Weight Decay**, **Label Smoothing** និង **Early Stopping**។
* **Normalization:** **BatchNorm** ធ្វើណម៉ាល់ឆ្លងកាត់ Batch (ល្អសម្រាប់ CNNs តែអាស្រ័យលើ Batch Size និងប្រើ Running Stats ពេល `eval()`); **LayerNorm** និង **RMSNorm** ធ្វើណម៉ាល់ក្នុង $1$ Sample/Token ដាច់ដោយឡែក (មិនអាស្រ័យលើ Batch Size និងជាស្តង់ដារដាច់ខាតសម្រាប់ Transformers/LLMs)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នាគណិតវិទ្យាដ៏សំខាន់រវាង **`Adam(weight_decay=0.01)`** ($L_2$ Regularization) និង **`AdamW(weight_decay=0.01)`** (Decoupled Weight Decay)។ ហេតុអ្វីបានជា AdamW ផ្តល់ Generalization ល្អជាង?
2. ឧបមាថាម៉ូដែល LLM មួយមានប៉ារ៉ាម៉ែត្រ $1\text{ Billion}$ ($10^9$ Parameters) ផ្ទុកជា `float32` ($4\text{ bytes}$)។ តើការប្រើ **AdamW** ត្រូវការ GPU VRAM សម្រាប់ផ្ទុក **(ក) Weights**, **(ខ) Gradients** និង **(គ) AdamW Optimizer States ($\mathbf{m}, \mathbf{v}$)** សរុបប៉ុន្មាន GB (មិនទាន់រាប់ Activations)?
3. ហេតុអ្វីបានជា **Transformers / LLMs** ប្រើ **LayerNorm** ឬ **RMSNorm** ជំនួសឱ្យ **BatchNorm**? ហើយតើ **RMSNorm** កាត់បន្ថយប្រមាណវិធីអ្វីពី LayerNorm ដើម្បីឱ្យរត់លឿនជាងលើ GPU?
4. ហេតុអ្វីបានជាការប្រើ **Linear Warmup** នៅ $5\%$–$10\%$ ជំហានដំបូងមានសារៈសំខាន់ខ្លាំងនៅពេលហ្វឹកហាត់បណ្តាញជ្រៅជាមួយ AdamW?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (ភ្លេចហៅ `model.eval()` ពេល Inference — លទ្ធផលប្រែប្រួលរាល់ពេលហៅ!)៖** វិស្វករម្នាក់ដាក់ម៉ូដែល `ModernMLP` (មាន `Dropout(0.3)` និង `BatchNorm1d`) ចូលក្នុង Production API។ នៅពេលអ្នកប្រើប្រាស់បាញ់សំណើ **ដូចគ្នាបេះបិទ** (`batch_size=1`) កម្មវិធីលោត `ValueError: Expected more than 1 value per channel when training` ឬបើ `batch_size=2` លទ្ធផលទស្សន៍ទាយប្រែប្រួលខុសគ្នារៀងរាល់វិនាទី!
* **សំណួរ៖** ពន្យល់ពីមូលហេតុទាំង $2$ (Dropout និង BatchNorm1d) ដែលបង្កកំហុសទាំងពីរនេះ ហើយបង្ហាញវិធីដោះស្រាយស្តង់ដារក្នុង PyTorch Inference។

**ករណីទី ២ (`OneCycleLR` មិនផ្លាស់ប្តូរ Learning Rate ត្រឹមត្រូវ)៖** និស្សិតម្នាក់ប្រើ `torch.optim.lr_scheduler.OneCycleLR(optimizer, max_lr=0.01, epochs=20, steps_per_epoch=len(loader))` ប៉ុន្តែគាត់ដាក់ `scheduler.step()` នៅ **ក្រៅ Batch Loop (ចុងបញ្ចប់នៃ Epoch)** ជំនួសឱ្យខាងក្នុង Batch Loop ធ្វើឱ្យ Learning Rate ជាប់នៅដំណាក់កាល Warmup រហូតចប់ 20 Epochs!
* **សំណួរ៖** ហេតុអ្វីបានជា `OneCycleLR` ត្រូវហៅ `scheduler.step()` ក្នុង Batch Loop ខណៈ `ReduceLROnPlateau` ហៅនៅចុង Epoch?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរក្បួន AdamW ១ ជំហានពីសូន្យដោយ NumPy និងផ្ទៀងផ្ទាត់ជាមួយ `torch.optim.AdamW`)៖**
   * កំណត់ប៉ារ៉ាម៉ែត្រដំបូង $\mathbf{w}_0 = [1.0, -2.0]$, ក្រាដ្យង់ $\mathbf{g}_1 = [0.5, -0.4]$, $\eta = 0.01, \; \beta_1 = 0.9, \; \beta_2 = 0.999, \; \varepsilon = 10^{-8}, \; \lambda = 0.1$។
   * សរសេរកូដ NumPy គណនា $\mathbf{m}_1, \mathbf{v}_1, \hat{\mathbf{m}}_1, \hat{\mathbf{v}}_1$ និង $\mathbf{w}_1$ តាមរូបមន្ត Decoupled Weight Decay នៃ AdamW រួចផ្ទៀងផ្ទាត់ដោយ `np.allclose` ថាវាស្មើនឹង `torch.optim.AdamW` ក្រោយ `.step()` ១ ជំហានបេះបិទ!
2. **លំហាត់ទី ២ (ប្រៀបធៀប Regularization លើទិន្នន័យតូចងាយ Overfit)៖**
   * បង្កើតទិន្នន័យ `make_classification(n_samples=350, n_features=30, n_informative=10, flip_y=0.10, random_state=42)` រួចបំបែក Train/Test (70/30)។
   * ហ្វឹកហាត់ `ModernMLP` ចំនួន $2$ កំណែអស់ $120$ Epochs៖
     1. **No Regularization:** `dropout=0.0, weight_decay=0.0, label_smoothing=0.0`
     2. **Regularized:** `dropout=0.4, weight_decay=0.05, label_smoothing=0.1`
   * ប្រៀបធៀប **Train Acc**, **Test Acc** និង **Test Log-Loss** ដើម្បីឃើញប្រសិទ្ធភាពនៃការផ្សំ Dropout + AdamW + Label Smoothing!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ក្នុង `Adam(weight_decay=0.01)`, $L_2$ Penalty ត្រូវបានបូកចូលក្នុងក្រាដ្យង់ ($\mathbf{g}_t + \lambda\boldsymbol{\theta}$) ដូច្នេះវាត្រូវបានចែកនឹង $\sqrt{\hat{\mathbf{v}}_t}$ ធ្វើឱ្យទម្ងន់ដែលមានក្រាដ្យង់ធំទទួលការបង្រួមតិចជាងទម្ងន់ក្រាដ្យង់តូច។ ចំណែក **`AdamW`** ញែក Weight Decay ចេញពី Gradient Step ដោយគុណបង្រួម $\boldsymbol{\theta} \leftarrow (1 - \eta\lambda)\boldsymbol{\theta}$ ដោយផ្ទាល់ស្មើភាពគ្នាគ្រប់ប៉ារ៉ាម៉ែត្រ ធ្វើឱ្យការលៃតម្រូវ `lr` និង `weight_decay` ឯករាជ្យពីគ្នា និងផ្តល់ Generalization ល្អជាង។
2. សម្រាប់ម៉ូដែល $1\text{ Billion}$ Parameters ($10^9 \times 4\text{ bytes} \approx 3.73\text{ GiB}$ ឬ $4\text{ GB}$ តាមគោល $10$)៖
   * Weights: $4\text{ GB}$ | Gradients: $4\text{ GB}$ | AdamW States ($\mathbf{m}$ និង $\mathbf{v}$): $8\text{ GB}$
   * **សរុប៖ $\mathbf{16\text{ GB}}$** ($4\times$ នៃទំហំ Weights! នេះជាមូលហេតុដែលការហ្វឹកហាត់ LLMs ត្រូវប្រើ Mixed Precision BF16/FP16 ឬ 8-bit AdamW / LoRA)។
3. **Transformers/LLMs** ដំណើរការលើលំដាប់ Tokens ដែលមានប្រវែងខុសៗគ្នា និងជារឿយៗប្រើ Micro-Batch Size តូច ($B = 1, 2, 4$) ដែលធ្វើឱ្យស្ថិតិ Batch នៃ BatchNorm មានសំឡេងរំខានខ្លាំង។ **LayerNorm / RMSNorm** ធ្វើណម៉ាល់លើ Token នីមួយៗដាច់ដោយឡែក មិនអាស្រ័យលើ Batch Size ឡើយ។ **RMSNorm** កាត់ចោលការគណនា **Mean ($\mu$)** និង **Bias ($\beta$)** ដោយគ្រាន់តែចែកនឹង Root Mean Square ប៉ុណ្ណោះ ទើបលឿនជាង LayerNorm លើ GPU។
4. នៅជំហានដំបូងៗ ទម្ងន់ចៃដន្យអាចបង្កើតក្រាដ្យង់ធំខុសប្រក្រតី ខណៈ $\mathbf{v}_t$ នៃ Adam ទើបតែប្រមូលសំណាកបាន $1$–$5$ Batches (វ៉ារ្យង់ខ្ពស់)។ **Linear Warmup** ចាប់ផ្តើមពី $\eta \approx 0$ ដើម្បីឱ្យ $\mathbf{m}_t, \mathbf{v}_t$ មានស្ថិរភាពសិន មុននឹងបង្កើនដល់ $\eta_{\max}$។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Missing `model.eval()`)៖**
   * ក្នុង Training Mode លំនាំដើម (`model.train()`), **`BatchNorm1d`** ព្យាយាមគណនាវ៉ារ្យង់លើ Batch Size $= 1$ ដែលមិនអាចគណនាបាន (លោត `ValueError`)!
   * ចំណែក **`Dropout`** បន្តបិទណឺរ៉ូនដោយចៃដន្យរាល់ពេលហៅ ធ្វើឱ្យលទ្ធផលទស្សន៍ទាយប្រែប្រួលរាល់វិនាទី!
   * **ដំណោះស្រាយ៖** ត្រូវហៅ **`model.eval()`** និងរុំក្នុង **`with torch.no_grad():`** ជានិច្ចពេលធ្វើ Validation/Inference (ហើយហៅ `model.train()` វិញពេលបន្តហ្វឹកហាត់)។
2. **ករណីទី ២ (`OneCycleLR` Step Placement)៖** `OneCycleLR` គណនាចំនួនជំហានសរុបស្មើ `epochs * steps_per_epoch` ដូច្នេះវាត្រូវការហៅ `scheduler.step()` **រៀងរាល់ Batch** ក្រោយ `optimizer.step()`។ ការហៅតែចុង Epoch ធ្វើឱ្យវាដើរបានតែ $20$ ជំហានក្នុងចំណោមរាប់រយជំហាន! ចំណែក `ReduceLROnPlateau` តាមដាន Validation Metric ប្រចាំ Epoch ទើបត្រូវហៅ `scheduler.step(val_loss)` នៅចុង Epoch។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch
import torch.nn as nn
from sklearn.datasets import make_classification
from sklearn.metrics import accuracy_score, log_loss
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler

# --- ដំណោះស្រាយលំហាត់ទី ១៖ From-Scratch AdamW 1-Step Verification vs PyTorch ---
w0 = np.array([1.0, -2.0], dtype=np.float64)
g1 = np.array([0.5, -0.4], dtype=np.float64)
lr, b1, b2, eps, wd = 0.01, 0.9, 0.999, 1e-8, 0.1

# ១. គណនាដោយដៃក្នុង NumPy (ជំហាន t = 1)
m1 = (1.0 - b1) * g1
v1 = (1.0 - b2) * (g1 ** 2)
m1_hat = m1 / (1.0 - b1 ** 1)
v1_hat = v1 / (1.0 - b2 ** 1)
w1_manual = w0 - lr * wd * w0 - lr * (m1_hat / (np.sqrt(v1_hat) + eps))

# ២. ផ្ទៀងផ្ទាត់ជាមួយ torch.optim.AdamW
w_pt = torch.tensor(w0, dtype=torch.float64, requires_grad=True)
opt = torch.optim.AdamW([w_pt], lr=lr, betas=(b1, b2), eps=eps, weight_decay=wd)
w_pt.grad = torch.tensor(g1, dtype=torch.float64)
opt.step()

print("=== Lab 1: From-Scratch AdamW (t=1) vs torch.optim.AdamW ===")
print(f"Manual NumPy w1 : {w1_manual}")
print(f"PyTorch AdamW w1: {w_pt.detach().numpy()}")
print(f"Exact Match     : {np.allclose(w1_manual, w_pt.detach().numpy())}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Regularization Effect on Noisy Small Dataset ---
X, y = make_classification(
    n_samples=350, n_features=30, n_informative=10, n_redundant=5, flip_y=0.10, random_state=42
)
X_tr, X_te, y_tr, y_te = train_test_split(X, y, test_size=0.30, stratify=y, random_state=42)
sc = StandardScaler()
X_tr_t = torch.tensor(sc.fit_transform(X_tr), dtype=torch.float32)
X_te_t = torch.tensor(sc.transform(X_te), dtype=torch.float32)
y_tr_t = torch.tensor(y_tr, dtype=torch.long)

print("=== Lab 2: Unregularized vs Regularized ModernMLP (N_train=245, 10% Label Noise) ===")
configs = [
    ("1. No Regularization", 0.0, 0.0,  0.0),
    ("2. Regularized MLP  ", 0.4, 0.05, 0.1),
]
for label, drop, wd_val, smooth in configs:
    torch.manual_seed(42)
    net = ModernMLP(in_dim=30, hidden_dim=128, num_classes=2, dropout=drop)
    opt = build_selective_adamw(net, lr=5e-3, weight_decay=wd_val)
    crit = nn.CrossEntropyLoss(label_smoothing=smooth)

    net.train()
    for _ in range(120):
        opt.zero_grad()
        crit(net(X_tr_t), y_tr_t).backward()
        opt.step()

    net.eval()
    with torch.no_grad():
        tr_acc = accuracy_score(y_tr, net(X_tr_t).argmax(dim=1).numpy())
        te_probs = torch.softmax(net(X_te_t), dim=1).numpy()
        te_acc = accuracy_score(y_te, te_probs.argmax(axis=1))
        te_ll = log_loss(y_te, te_probs)
    print(f"  {label} | Train Acc: {tr_acc*100:5.1f}% | Test Acc: {te_acc*100:5.1f}% | Test LogLoss: {te_ll:.4f}")
```