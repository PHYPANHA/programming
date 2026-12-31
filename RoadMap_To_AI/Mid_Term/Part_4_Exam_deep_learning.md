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

# វិញ្ញាសាប្រឡងបញ្ចប់ផ្នែកទី ៤៖ Deep Learning និងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត

*(Part 4 Comprehensive Final Examination: Deep Learning and Artificial Neural Networks)*

* **កម្មវិធីសិក្សា៖** វិស្វកម្ម Machine Learning និងការកសាងប្រព័ន្ធ AI Agent
* **វិសាលភាពប្រឡង៖** ផ្នែកទី ៤ ($100$ ម៉ោង) — ជំពូកទី ១០ (មេរៀន ១០.១–១០.៥), ជំពូកទី ១១ (មេរៀន ១១.១–១១.៥) និង ជំពូកទី ១២ (មេរៀន ១២.១–១២.៥)
* **រយៈពេលប្រឡង៖** $3$ ម៉ោង ($180$ នាទី)
* **ពិន្ទុសរុប៖** **$100$ ពិន្ទុ** (ពិន្ទុជាប់អប្បបរមា៖ $70/100$)
* **បច្ចេកវិទ្យាអនុវត្ត៖** Python 3.10+, **PyTorch 2.x**, NumPy

---

## រចនាសម្ព័ន្ធវិញ្ញាសា និងការបែងចែកពិន្ទុ (Exam Blueprint)

| ផ្នែកនៃវិញ្ញាសា | ប្រភេទសំណួរ | ចំនួនសំណួរ | ពិន្ទុ | ពេលវេលាណែនាំ |
| :--- | :--- | :---: | :---: | :---: |
| **ផ្នែកទី ១** | សំណួរពហុជ្រើសរើស (Multiple Choice Questions) | $15$ សំណួរ | $30$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ២** | លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម (Analytical & Architecture Problems) | $3$ លំហាត់ | $30$ ពិន្ទុ | $55$ នាទី |
| **ផ្នែកទី ៣** | ការវិភាគ និងកែកំហុសកូដ PyTorch (Code Debugging & Troubleshooting) | $4$ ករណី | $20$ ពិន្ទុ | $35$ នាទី |
| **ផ្នែកទី ៤** | លំហាត់វិស្វកម្មសំយោគ (Applied Multimodal PyTorch Capstone) | $1$ ប្រធានបទធំ | $20$ ពិន្ទុ | $55$ នាទី |
| **សរុប** | | | **$100$ ពិន្ទុ** | **$180$ នាទី** |

**សេចក្តីណែនាំសម្រាប់បេក្ខជន៖**
1. សម្រាប់ផ្នែកទី ១ និងទី ២ ត្រូវបង្ហាញជំហានគណនាឱ្យបានច្បាស់លាស់។ ហាមប្រើជំនួយ AI ក្នុងពេលប្រឡង។
2. សម្រាប់ផ្នែកទី ៣ និងទី ៤ កូដ PyTorch ត្រូវគោរពតាមស្តង់ដារ Vectorization, ស្ថិរភាពតួលេខ (`BCEWithLogitsLoss`/`CrossEntropyLoss`, `-inf` Masking) និងសុវត្ថិភាព Inference (`model.eval()`, `weights_only=True`)។

---

## ផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ — $2$ ពិន្ទុក្នុងមួយសំណួរ)

*ជ្រើសរើសចម្លើយដែលត្រឹមត្រូវបំផុតតែមួយគត់ (ក, ខ, គ ឬ ឃ) សម្រាប់សំណួរនីមួយៗ៖*

### ជំពូកទី ១០៖ គ្រឹះនៃបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត, MLP, Backpropagation និង PyTorch (សំណួរ ១–៥)

**១.** បណ្តាញ Multi-Layer Perceptron (MLP) មួយមានរចនាសម្ព័ន្ធ `Input(128) -> Linear(64) -> GELU -> Linear(32) -> GELU -> Linear(5)` (គ្រប់ស្រទាប់ `Linear` សុទ្ធតែមាន `bias=True`)។ តើចំនួនប៉ារ៉ាម៉ែត្រដែលត្រូវហ្វឹកហាត់សរុបស្មើប៉ុន្មាន?
* ក) $10,400$
* ខ) $10,501$
* គ) $12,352$
* ឃ) $8,256$

**២.** នៅពេលប្រើអនុគមន៍សកម្ម ReLU លើស្រទាប់ `nn.Linear(in_features=512, out_features=256)` តើរូបមន្តវ៉ារ្យង់នៃ **He (Kaiming) Normal Initialization** ($\text{Var}(W)$) ស្មើប៉ុន្មាន?
* ក) $\frac{1}{512}$
* ខ) $\frac{2}{512 + 256} = \frac{1}{384}$
* គ) $\frac{2}{512} = \frac{1}{256}$
* ឃ) $\frac{2}{256} = \frac{1}{128}$

**៣.** ហេតុអ្វីបានជា **AdamW** ផ្តល់សមត្ថភាព Generalization ល្អជាង **Adam** ធម្មតានៅពេលកំណត់ `weight_decay > 0`?
* ក) ព្រោះ AdamW លុបចោលការប្រើប្រាស់ Momentum ($\mathbf{m}_t$) ដើម្បីសន្សំអង្គចងចាំ GPU VRAM
* ខ) ព្រោះ AdamW ញែកតួ Weight Decay ចេញពី Adaptive Gradient Step ($\boldsymbol{\theta}_t = \boldsymbol{\theta}_{t-1} - \eta\lambda\boldsymbol{\theta}_{t-1} - \eta \frac{\hat{\mathbf{m}}_t}{\sqrt{\hat{\mathbf{v}}_t} + \varepsilon}$) ដោយមិនឱ្យ $\sqrt{\hat{\mathbf{v}}_t}$ បន្ថយឥទ្ធិពល Regularization លើប៉ារ៉ាម៉ែត្រដែលមានក្រាដ្យង់ធំ
* គ) ព្រោះ AdamW គណនាម៉ាទ្រីស Hessian ពេញលេញនៅរាល់ជំហាន
* ឃ) ព្រោះ AdamW បំប្លែងទិន្នន័យទាំងអស់ទៅជា `FP16` ដោយស្វ័យប្រវត្តិ

**៤.** ក្នុងការហ្វឹកហាត់ Mixed Precision (AMP) លើ GPU ទំនើប ហេតុអ្វីបានជា **`BF16` (Brain Float 16)** មិនចាំបាច់ប្រើ `GradScaler` ខណៈ **`FP16`** ត្រូវការ `GradScaler` ជាកំហិត?
* ក) ព្រោះ `BF16` មាន $8$ Exponent Bits ដែលផ្តល់ដែនតម្លៃ (Dynamic Range) ធំដូច `FP32` ការពារបញ្ហា Gradient Underflow និង Overflow
* ខ) ព្រោះ `BF16` មាន $23$ Mantissa Bits ដូច `FP32` ឥតខ្ចោះ
* គ) ព្រោះ `BF16` ដំណើរការបានតែលើ CPU ប៉ុណ្ណោះ
* ឃ) ព្រោះ `GradScaler` គាំទ្រតែ Optimizer `SGD` ប៉ុណ្ណោះ

**៥.** ហេតុអ្វីបានជាស្ថាបត្យកម្ម **Transformers និង LLMs** ប្រើ **LayerNorm** ឬ **RMSNorm** ជំនួសឱ្យ **BatchNorm**?
* ក) ព្រោះ LayerNorm/RMSNorm គណនាស្ថិតិលើ Token/Sample នីមួយៗដាច់ដោយឡែក មិនអាស្រ័យលើទំហំ Batch Size និងមានឥរិយាបថដូចគ្នាទាំងក្នុង `train()` និង `eval()`
* ខ) ព្រោះ BatchNorm មិនមានដេរីវេសម្រាប់ Backpropagation ទេ
* គ) ព្រោះ LayerNorm បង្កើនចំនួនប៉ារ៉ាម៉ែត្រម៉ូដែលឡើងទ្វេដង
* ឃ) ព្រោះ RMSNorm ត្រូវការ Batch Size យ៉ាងតិច $128$ ទើបអាចគណនាបាន

### ជំពូកទី ១១៖ Convolutional Neural Networks (CNNs) និង Computer Vision (សំណួរ ៦–១០)

**៦.** តង់ស័ររូបភាពបញ្ចូលទ្រង់ទ្រាយ `(8, 3, 64, 64)` ឆ្លងកាត់ស្រទាប់ `nn.Conv2d(in_channels=3, out_channels=32, kernel_size=3, stride=2, padding=1, bias=False)`។ តើទ្រង់ទ្រាយទិន្នផល (Output Shape) និងចំនួនប៉ារ៉ាម៉ែត្រនៃស្រទាប់នេះស្មើប៉ុន្មាន?
* ក) `(8, 32, 32, 32)` និង $864$ ប៉ារ៉ាម៉ែត្រ
* ខ) `(8, 32, 31, 31)` និង $896$ ប៉ារ៉ាម៉ែត្រ
* គ) `(8, 32, 64, 64)` និង $864$ ប៉ារ៉ាម៉ែត្រ
* ឃ) `(8, 32, 32, 32)` និង $288$ ប៉ារ៉ាម៉ែត្រ

**៧.** ការបំប្លែងពី $C_{\text{in}} = 64$ Channels ទៅ $C_{\text{out}} = 128$ Channels ដោយប្រើ Kernel $3 \times 3$ (`bias=False`)៖ តើ **Depthwise Separable Convolution** (MobileNet) សន្សំប៉ារ៉ាម៉ែត្របានប្រហែលប៉ុន្មានភាគរយធៀបនឹង Standard 2D Convolution?
* ក) សន្សំបាន $\approx 50.0\%$
* ខ) សន្សំបាន $\approx 75.0\%$
* គ) សន្សំបាន $\approx 88.1\%$ (ប្រើត្រឹម $\frac{1}{128} + \frac{1}{9} \approx 11.9\%$)
* ឃ) សន្សំបាន $\approx 98.5\%$

**៨.** តើភាពខុសគ្នាស្នូលរវាង **CutMix** និង **MixUp** ក្នុង Data Augmentation សម្រាប់ Computer Vision គឺជាអ្វី?
* ក) MixUp កាត់ប្រអប់រូបភាពបិទពីលើគ្នា ចំណែក CutMix លាយភីកសែលរូបភាពទាំងមូលឱ្យស្រពិច
* ខ) CutMix កាត់បំណែកចតុកោណកែងពីរូបភាពមួយបិទលើរូបភាពមួយទៀត និងកែតម្រូវទម្ងន់ស្លាក $\lambda$ តាមផ្ទៃក្រឡាពិត ចំណែក MixUp លាយបញ្ចូលគ្នាតាមលីនែអ៊ែរ $\lambda \mathbf{x}_i + (1-\lambda)\mathbf{x}_j$
* គ) CutMix អនុវត្តនៅលើ Test Set ប៉ុណ្ណោះ
* ឃ) CutMix មិនផ្លាស់ប្តូរស្លាកគោលដៅ $y$ ឡើយ

**៩.** ក្នុងក្បួនដោះស្រាយ **Non-Maximum Suppression (NMS)** សម្រាប់ Object Detection ប្រសិនបើអ្នកកំណត់ `iou_threshold` **ទាបពេក** (ឧ. `0.10`) នៅលើរូបភាពដែលមានមនុស្សដើរជិតគ្នា តើនឹងមានផលវិបាកអ្វីកើតឡើង?
* ក) ប្រអប់ស្ទួនរាប់សិបលើមនុស្សតែម្នាក់មិនត្រូវបានលុបចោល (Precision ធ្លាក់ចុះខ្លាំង)
* ខ) ប្រអប់នៃមនុស្សផ្សេងគ្នាដែលឈរជិតគ្នាត្រូវបានលុបចោលខុស (Recall ធ្លាក់ចុះ / False Negatives កើនឡើង)
* គ) តម្លៃ IoU នឹងក្លាយជាអវិជ្ជមាន
* ឃ) ម៉ូដែលនឹងប្តូរទៅប្រើ Global Average Pooling ដោយស្វ័យប្រវត្តិ

**១០.** ម៉ូដែល **Vision Transformer (ViT)** ទទួលរូបភាពពណ៌ RGB ទំហំ $256 \times 256$ ជាមួយ `patch_size = 16`។ តើចំនួន Tokens សរុបដែលបញ្ជូនចូល Transformer Encoder (រួមបញ្ចូលទាំង `[CLS]` Token) ស្មើប៉ុន្មាន?
* ក) $197$ Tokens
* ខ) $256$ Tokens
* គ) $257$ Tokens
* ឃ) $513$ Tokens

### ជំពូកទី ១២៖ Recurrent Neural Networks (RNNs), យន្តការ Attention និង Transformers (សំណួរ ១១–១៥)

**១១.** តើចំនួនប៉ារ៉ាម៉ែត្រសរុបនៃស្រទាប់ `nn.RNN(32, 64)`, `nn.GRU(32, 64)` និង `nn.LSTM(32, 64)` (1 Layer, Unidirectional) រៀងគ្នាគឺជាអ្វី?
* ក) $6,272$ | $18,816$ | $25,088$
* ខ) $6,144$ | $18,432$ | $24,576$
* គ) $6,272$ | $12,544$ | $18,816$
* ឃ) $25,088$ | $18,816$ | $6,272$

**១២.** ក្នុងរូបមន្ត Scaled Dot-Product Attention $\text{softmax}\!\left(\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}}\right)\mathbf{V}$ ហេតុអ្វីបានជាត្រូវចែកនឹង $\sqrt{d_k}$?
* ក) ដើម្បីកាត់បន្ថយទំហំម៉ាទ្រីស $\mathbf{Q}\mathbf{K}^T$ ពី $(T \times T)$ មកត្រឹម $(T \times d_k)$
* ខ) ព្រោះនៅពេលសមាសភាគ $\mathbf{q}, \mathbf{k} \sim \mathcal{N}(0, 1)$, ផលគុណស្កាលែ $\mathbf{q}\cdot\mathbf{k}$ មានវ៉ារ្យង់ស្មើ $d_k$ ដូច្នេះការចែកនឹង $\sqrt{d_k}$ រក្សាវ៉ារ្យង់ស្មើ $1$ ការពារ Softmax Saturation និង Vanishing Gradients
* គ) ដើម្បីបំបាំង Tokens អនាគតក្នុង Causal Attention
* ឃ) ដើម្បីបំប្លែងទិន្នន័យទៅជា Byte-Pair Encoding

**១៣.** ស្ថាបត្យកម្ម LLM មួយប្រើ **Grouped-Query Attention (GQA)** ដែលមាន `num_q_heads = 32` និង `num_kv_heads = 4`។ តើទំហំអង្គចងចាំ **KV Cache** ក្នុងពេល Inference ថយចុះប៉ុន្មានភាគរយបើធៀបនឹង Multi-Head Attention (MHA) ស្តង់ដារ?
* ក) សន្សំបាន $50.0\%$
* ខ) សន្សំបាន $75.0\%$
* គ) សន្សំបាន $87.5\%$ (KV Cache នៅសល់ត្រឹម $\frac{4}{32} = 12.5\%$)
* ឃ) សន្សំបាន $96.875\%$

**១៤.** ដើម្បីឱ្យ **SwiGLU Feed-Forward Network** ($\big(\text{SiLU}(\mathbf{x}\mathbf{W}_{\text{gate}}) \odot (\mathbf{x}\mathbf{W}_{\text{up}})\big)\mathbf{W}_{\text{down}}$) មានចំនួនប៉ារ៉ាម៉ែត្រសរុបស្មើនឹង Standard 2-Layer FFN ($8 d_{\text{model}}^2$) តើវិមាត្រកណ្តាល $d_{\text{ff}}$ ត្រូវកំណត់ស្មើប៉ុន្មាន?
* ក) $4 \, d_{\text{model}}$
* ខ) $\frac{8}{3} \, d_{\text{model}}$
* គ) $2 \, d_{\text{model}}$
* ឃ) $\frac{3}{2} \, d_{\text{model}}$

**១៥.** នៅក្នុងបច្ចេកទេស **LoRA (Low-Rank Adaptation)** ($\mathbf{h} = \mathbf{W}_0\mathbf{x} + \frac{\alpha}{r}\mathbf{B}\mathbf{A}\mathbf{x}$) ហេតុអ្វីបានជាគេកំណត់ទម្ងន់ដំបូង $\mathbf{B} = \mathbf{0}$ និង $\mathbf{A} \sim \mathcal{N}(0, \sigma^2)$?
* ក) ដើម្បីឱ្យ $\Delta\mathbf{W} = \frac{\alpha}{r}\mathbf{B}\mathbf{A} = \mathbf{0}$ នៅជំហាន $t = 0$ (រក្សាឥរិយាបថ Pretrained Model ដើម) ខណៈនៅតែអនុញ្ញាតឱ្យក្រាដ្យង់ $\frac{\partial \mathcal{L}}{\partial \mathbf{B}} \neq \mathbf{0}$ ចាប់ផ្តើមរៀនភ្លាមៗ
* ខ) ដើម្បីឱ្យម៉ាទ្រីស $\mathbf{W}_0$ ក្លាយជាម៉ាទ្រីសឯកតា
* គ) ដើម្បីបង្កើន Inference Latency ឡើងទ្វេដង
* ឃ) ដើម្បីបំប្លែង LoRA ទៅជា Beam Search Decoding

---

## ផ្នែកទី ២៖ លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម ($30$ ពិន្ទុ — $10$ ពិន្ទុក្នុងមួយលំហាត់)

### លំហាត់ទី ១៖ ជំពូកទី ១០ — Vectorized Backpropagation និង AdamW Update Step ($10$ ពិន្ទុ)

**១. ($6$ ពិន្ទុ)** ពិនិត្យបណ្តាញ $2$-Layer MLP ($B = 2$ គំរូ, $d_{\text{in}} = 2$, $d_{\text{hid}} = 2$, $d_{\text{out}} = 1$) ដែលប្រើ **ReLU** នៅស្រទាប់លាក់កំបាំង និង **Sigmoid + Binary Cross-Entropy Mean Loss** នៅស្រទាប់ចុងក្រោយ៖
$$\mathbf{X} = \begin{bmatrix} 1 & 2 \\ -1 & 1 \end{bmatrix}, \quad \mathbf{y} = \begin{bmatrix} 1 \\ 0 \end{bmatrix}, \quad \mathbf{W}^{[1]} = \begin{bmatrix} 1 & 0 \\ -1 & 1 \end{bmatrix}, \quad \mathbf{b}^{[1]} = \begin{bmatrix} 0 \\ 0 \end{bmatrix}, \quad \mathbf{W}^{[2]} = \begin{bmatrix} 1 & -1 \end{bmatrix}, \quad b^{[2]} = 0$$
*(កំណត់៖ សម្រាប់ Forward Pass ប្រើតម្លៃប្រហាក់ប្រហែល $\sigma(0) = 0.50$ និង $\sigma(-2) \approx 0.12$)*។
ចូរគណនាដោយដៃតាមជំហាន Vectorized៖
* ក) $\mathbf{Z}^{[1]}$, $\mathbf{A}^{[1]}$, $\mathbf{Z}^{[2]}$ និង $\hat{\mathbf{p}}$។
* ខ) ក្រាដ្យង់ $\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[2]}}, \frac{\partial \mathcal{L}}{\partial b^{[2]}}$ និង $\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[1]}}, \frac{\partial \mathcal{L}}{\partial \mathbf{b}^{[1]}}$។

**២. ($4$ ពិន្ទុ)** ប៉ារ៉ាម៉ែត្រទម្ងន់ទោល $w_0 = 2.0$ ត្រូវបានកែសម្រួលនៅជំហានទី $1$ ($t = 1$) ដោយ Optimizer **AdamW** ដែលមានក្រាដ្យង់ $g_1 = 0.4$, $\eta = 0.01$, $\beta_1 = 0.9$, $\beta_2 = 0.999$, $\varepsilon = 10^{-8}$ និង Decoupled Weight Decay $\lambda = 0.05$។ គណនាដោយដៃនូវ $m_1, v_1, \hat{m}_1, \hat{v}_1$ និងតម្លៃទម្ងន់ថ្មី $w_1$។

### លំហាត់ទី ២៖ ជំពូកទី ១១ — CNN Architecture Dimensions, Parameter Count និង Object Detection IoU ($10$ ពិន្ទុ)

**១. ($6$ ពិន្ទុ)** តង់ស័ររូបភាពពណ៌ RGB ទ្រង់ទ្រាយ `(4, 3, 128, 128)` ឆ្លងកាត់បណ្តាញ $3$ ស្រទាប់បន្តបន្ទាប់គ្នាដូចខាងក្រោម (គ្រប់ស្រទាប់ `Conv2d` សុទ្ធតែកំណត់ `bias=False` ហើយគ្រប់ `BatchNorm2d(C)` មានប៉ារ៉ាម៉ែត្រ Affine $\gamma, \beta$ សរុប $2C$)៖
* **Layer 1:** `Conv2d(3, 32, kernel_size=3, stride=2, padding=1, bias=False)` $\to$ `BatchNorm2d(32)` $\to$ `ReLU`
* **Layer 2 (Depthwise Separable):** `Conv2d(32, 32, kernel_size=3, stride=1, padding=1, groups=32, bias=False)` $\to$ `BatchNorm2d(32)` $\to$ `ReLU` $\to$ `Conv2d(32, 64, kernel_size=1, stride=1, padding=0, bias=False)` $\to$ `BatchNorm2d(64)` $\to$ `ReLU`
* **Layer 3:** `MaxPool2d(kernel_size=2, stride=2)`

ចូរគណនាដោយដៃ៖
* ក) ទ្រង់ទ្រាយទិន្នផល (Output Tensor Shape) បន្ទាប់ពីស្រទាប់នីមួយៗ (Layer 1, Layer 2 និង Layer 3)។
* ខ) ចំនួនប៉ារ៉ាម៉ែត្រសរុប (Learnable Parameters) នៃបណ្តាញទាំង $3$ ស្រទាប់នេះ។

**២. ($4$ ពិន្ទុ)** ក្នុងភារកិច្ច Object Detection (កូអរដោនេ `xyxy`) ប្រអប់ទស្សន៍ទាយគឺ $A = (10, 20, 50, 60)$ និងប្រអប់ពិតប្រាកដគឺ $B = (30, 40, 70, 80)$។ គណនាផ្ទៃប្រសព្វ ($\text{Area}_{\text{inter}}$), ផ្ទៃប្រជុំ ($\text{Area}_{\text{union}}$) និងតម្លៃ **IoU**។

### លំហាត់ទី ៣៖ ជំពូកទី ១២ — Modern Transformer Block & LoRA Parameter Architecture ($10$ ពិន្ទុ)

**១. ($6$ ពិន្ទុ)** ពិនិត្យ **Modern Decoder-Only Transformer Block (Llama-Style)** ចំនួន $1$ ស្រទាប់ដែលមាន `d_model = 1024`, `num_q_heads = 16`, `num_kv_heads = 4` (Grouped-Query Attention), `d_ff = 2816` (SwiGLU FFN) និង `RMSNorm` ចំនួន $2$ (គ្រប់ស្រទាប់ `nn.Linear` ទាំងអស់កំណត់ `bias=False`)។ ចូរគណនាដោយដៃនូវ៖
* ក) ចំនួនប៉ារ៉ាម៉ែត្រនៃផ្នែក **GQA Attention** ($\mathbf{W}_Q, \mathbf{W}_K, \mathbf{W}_V, \mathbf{W}_O$)។
* ខ) ចំនួនប៉ារ៉ាម៉ែត្រនៃផ្នែក **SwiGLU FFN** ($\mathbf{W}_{\text{gate}}, \mathbf{W}_{\text{up}}, \mathbf{W}_{\text{down}}$) និង `RMSNorm` ទាំង $2$ ព្រមទាំងផលបូកប៉ារ៉ាម៉ែត្រសរុបនៃ Block ទាំងមូល។

**២. ($4$ ពិន្ទុ)** វិស្វករម្នាក់បង្កកប៉ារ៉ាម៉ែត្រដើមទាំងអស់នៃ Block ខាងលើ ហើយភ្ជាប់ **LoRA** ជាមួយ `rank = 8` ទៅលើម៉ាទ្រីស $\mathbf{W}_Q$ និង $\mathbf{W}_V$ ប៉ុណ្ណោះ។ គណនាចំនួនប៉ារ៉ាម៉ែត្រដែលត្រូវហ្វឹកហាត់សរុប និងភាគរយនៃប៉ារ៉ាម៉ែត្រដែលបានសន្សំធៀបនឹង Block ពេញលេញ។

---

## ផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ PyTorch ($20$ ពិន្ទុ — $5$ ពិន្ទុក្នុងមួយករណី)

*សម្រាប់ករណីនីមួយៗ ចូរ (១) កំណត់កំហុសទាំង $2$ ចំណុច និងពន្យល់មូលហេតុបច្ចេកទេស ($3$ ពិន្ទុ) និង (២) សរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ ($2$ ពិន្ទុ)៖*

### ករណីទី ១៖ Mixed Precision (`FP16`) & Gradient Accumulation Training Loop ($5$ ពិន្ទុ)

```python
scaler = torch.amp.GradScaler("cuda")
accum_steps = 4
optimizer.zero_grad()

for step, (xb, yb) in enumerate(train_loader):
    with torch.amp.autocast(device_type="cuda", dtype=torch.float16):
        loss = criterion(model(xb), yb)   # កំហុសទី ១
    scaler.scale(loss).backward()

    if (step + 1) % accum_steps == 0:
        torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)  # កំហុសទី ២
        scaler.step(optimizer)
        scaler.update()
        optimizer.zero_grad()
```

### ករណីទី ២៖ Production CNN Inference API ($5$ ពិន្ទុ)

```python
# ម៉ូដែលមាន BatchNorm2d និង Dropout; raw_img មកពី OpenCV មាន shape (224, 224, 3) float32
model.train()                                       # កំហុសទី ១
x = torch.from_numpy(raw_img).unsqueeze(0)          # កំហុសទី ២: shape (1, 224, 224, 3)
logits = model(x)
probs = torch.softmax(logits, dim=-1)
```

### ករណីទី ៣៖ Autoregressive Next-Token Language Model ជាមួយ LSTM ($5$ ពិន្ទុ)

```python
class BadLSTMGenerator(nn.Module):
    def __init__(self, vocab_size: int = 1000, emb_dim: int = 64, hidden_dim: int = 128) -> None:
        super().__init__()
        self.emb = nn.Embedding(vocab_size, emb_dim)
        # កំហុសទី ១ និងទី ២ នៅក្នុងស្រទាប់ nn.LSTM ខាងក្រោម!
        self.lstm = nn.LSTM(emb_dim, hidden_dim, bidirectional=True)
        self.head = nn.Linear(hidden_dim * 2, vocab_size)

    def forward(self, input_ids: torch.Tensor) -> torch.Tensor:
        # input_ids មាន shape (Batch=32, Seq_Len=20)
        out, _ = self.lstm(self.emb(input_ids))
        return self.head(out)
```

### ករណីទី ៤៖ Causal Self-Attention Mask និង LoRA Layer Initialization ($5$ ពិន្ទុ)

```python
# ផ្នែកទី ១៖ Causal Attention Mask
scores = (Q @ K.transpose(-2, -1)) / math.sqrt(d_k)
causal_mask = torch.tril(torch.ones(T, T))          # កំហុសទី ១
attn_weights = torch.softmax(scores + causal_mask, dim=-1)

# ផ្នែកទី ២៖ LoRA Layer Initialization
class BrokenLoRA(nn.Module):
    def __init__(self, base: nn.Linear, r: int = 8) -> None:
        super().__init__()
        self.base = base
        self.lora_A = nn.Parameter(torch.randn(r, base.in_features) * 0.02)
        self.lora_B = nn.Parameter(torch.randn(base.out_features, r) * 0.02)  # កំហុសទី ២
```

---

## ផ្នែកទី ៤៖ លំហាត់វិស្វកម្មសំយោគ — Applied Multimodal PyTorch Capstone ($20$ ពិន្ទុ)

**ប្រធានបទ៖ ការកសាងស្ថាបត្យកម្ម Multimodal Vision + Text Fusion Classifier ក្នុង PyTorch**

ក្នុងប្រព័ន្ធ AI ពិតប្រាកដ (ឧ. ការចាត់ថ្នាក់ផលិតផល E-Commerce ដោយប្រើ **ទាំងរូបភាពផលិតផល និងចំណងជើងអត្ថបទព្រមគ្នា**) វិស្វករត្រូវផ្សំ **Vision Backbone** និង **Transformer Text Encoder** ចូលគ្នា។ ចូរសរសេរកូដ Python / PyTorch ពេញលេញដើម្បីអនុវត្តភារកិច្ចទាំង $4$ ខាងក្រោម៖

1. **($5$ ពិន្ទុ) Vision Branch (`VisionEncoder`)៖**
   សរសេរថ្នាក់ `VisionEncoder(out_dim=32)` ដែលទទួលរូបភាព `(B, 3, 16, 16)` ឆ្លងកាត់ `Conv2d(3, 16, kernel_size=3, padding=1, bias=False) -> BatchNorm2d(16) -> ReLU` $\to$ Depthwise Separable Conv (`16 -> 32`, `stride=2`, `bias=False` + BN + ReLU) $\to$ `AdaptiveAvgPool2d((1, 1))` $\to$ `Flatten()` ត្រឡប់វ៉ិចទ័រទំហំ `(B, 32)`។
2. **($5$ ពិន្ទុ) Text Transformer Branch (`TextEncoder` ជាមួយ Masked Mean Pooling)៖**
   សរសេរថ្នាក់ `TextEncoder(vocab_size=50, d_model=32, num_heads=4, max_len=32)` ដែលទទួល `input_ids` `(B, T)` (ដោយ `pad_id = 0`) ឆ្លងកាត់ `nn.Embedding(vocab_size, d_model, padding_idx=0)` + Sinusoidal Positional Encoding + `nn.TransformerEncoderLayer(d_model=32, nhead=4, dim_feedforward=64, batch_first=True, norm_first=True)` រួចអនុវត្ត **Masked Mean Pooling** (គណនាមធ្យមភាគតែលើ Tokens ដែល `input_ids != 0`) ត្រឡប់វ៉ិចទ័រទំហំ `(B, 32)`។
3. **($5$ ពិន្ទុ) Multimodal Fusion Head & Selective `AdamW`៖**
   សរសេរថ្នាក់ `MultimodalClassifier(num_classes=3)` ដែលភ្ជាប់វ៉ិចទ័រ Vision និង Text (`torch.cat(..., dim=-1)` $\to$ `(B, 64)`) ឆ្លងកាត់ Pre-Norm Residual Block (`h + Linear(GELU(Linear(LayerNorm(h))))`) និង `Linear(64, num_classes)` បញ្ចេញ Raw Logits។ សរសេរអនុគមន៍ `build_selective_adamw(model, lr=3e-3, weight_decay=1e-2)` ដែលដាក់ `weight_decay` តែលើ Weights ($\ge 2\text{D}$) និង **មិនដាក់** លើ Biases, Norms និង Embeddings!
4. **($5$ ពិន្ទុ) Training Loop + Gradient Clipping + Safe Production Checkpointing：**
   សរសេរកូដហ្វឹកហាត់ `MultimodalClassifier` ចំនួន $5$ ជំហានលើទិន្នន័យសប្បនិម្មិត (`B = 8`), អនុវត្ត `clip_grad_norm_(..., max_norm=1.0)`, រក្សាទុក `state_dict()` ទៅឯកសារបណ្តោះអាសន្ន ហើយផ្ទុកមកវិញដោយ `weights_only=True` រួចផ្ទៀងផ្ទាត់ដោយ `torch.allclose` ថាលទ្ធផលក្នុង `eval()` mode ដូចគ្នាបេះបិទ។

---
---

# មគ្គុទ្ទេសក៍ចម្លើយ និងតារាងដាក់ពិន្ទុ (Official Answer Key & Solutions Guide)

## ចម្លើយផ្នែកទី ១៖ សំណួរពហុជ្រើសរើស ($30$ ពិន្ទុ)

| សំណួរ | ចម្លើយ | ការពន្យល់សង្ខេប |
| :---: | :---: | :--- |
| **១** | **ខ** | $(128 \times 64 + 64) + (64 \times 32 + 32) + (32 \times 5 + 5) = 8,256 + 2,080 + 165 = \mathbf{10,501}$។ |
| **២** | **គ** | រូបមន្ត He/Kaiming Init សម្រាប់ ReLU៖ $\text{Var}(W) = \frac{2}{n_{\text{in}}} = \frac{2}{512} = \mathbf{\frac{1}{256}}$។ |
| **៣** | **ខ** | AdamW ញែក Decoupled Weight Decay ចេញពី Adaptive Scaling $\sqrt{\hat{\mathbf{v}}_t}$។ |
| **៤** | **ក** | `BF16` មាន $8$ Exponent Bits (ដែនតម្លៃធំដូច `FP32` $\sim 10^{-38}$ ដល់ $10^{38}$) ទើបមិនងាយ Underflow/Overflow។ |
| **៥** | **ក** | LayerNorm/RMSNorm គណនាតាម Token នីមួយៗ មិនអាស្រ័យលើ Batch Size និងដំណើរការដូចគ្នាពេល `train()`/`eval()`។ |
| **៦** | **ក** | $H_{\text{out}} = \lfloor \frac{64 + 2(1) - 3}{2} \rfloor + 1 = 32 \implies (8, 32, 32, 32)$; Params $= 32 \times (3 \times 3 \times 3) = \mathbf{864}$។ |
| **៧** | **គ** | សមាមាត្រ $\frac{1}{C_{\text{out}}} + \frac{1}{K^2} = \frac{1}{128} + \frac{1}{9} \approx 0.1189 \implies$ សន្សំបាន $\mathbf{88.1\%}$។ |
| **៨** | **ខ** | CutMix កាត់បំណែកចតុកោណកែងបិទពីលើគ្នា និងគណនា $\lambda$ តាមផ្ទៃក្រឡាពិតប្រាកដ។ |
| **៩** | **ខ** | `iou_threshold` ទាបពេកលុបប្រអប់នៃវត្ថុផ្សេងគ្នាដែលនៅជិតគ្នា ធ្វើឱ្យ Recall ធ្លាក់ចុះ។ |
| **១០** | **គ** | $\left(\frac{256}{16}\right)^2 + 1 = 16^2 + 1 = 256 + 1 = \mathbf{257}$ Tokens។ |
| **១១** | **ក** | $\text{RNN} = 64(32+64+2) = 6,272$; $\text{GRU} = 3 \times 6,272 = 18,816$; $\text{LSTM} = 4 \times 6,272 = 25,088$។ |
| **១២** | **ខ** | ការចែកនឹង $\sqrt{d_k}$ រក្សា $\text{Var}(\frac{\mathbf{q}\cdot\mathbf{k}}{\sqrt{d_k}}) = 1$ ការពារ Softmax Saturation។ |
| **១៣** | **គ** | កាត់ KV Heads ពី $32$ មក $4 \implies$ KV Cache សល់ត្រឹម $\frac{4}{32} = 12.5\%$ (សន្សំបាន $\mathbf{87.5\%}$)។ |
| **១៤** | **ខ** | $3 \times d_{\text{model}} \times d_{\text{ff}} = 8 d_{\text{model}}^2 \implies d_{\text{ff}} = \mathbf{\frac{8}{3} d_{\text{model}}}$។ |
| **១៥** | **ក** | $\mathbf{B} = \mathbf{0}$ ធានាថា $\Delta\mathbf{W} = \mathbf{0}$ នៅ $t=0$ ខណៈ $\frac{\partial \mathcal{L}}{\partial \mathbf{B}} \propto \mathbf{A}\mathbf{x} \neq \mathbf{0}$ អាចរៀនបានភ្លាមៗ។ |

---

## ចម្លើយផ្នែកទី ២៖ លំហាត់គណនា និងវិភាគស្ថាបត្យកម្ម ($30$ ពិន្ទុ)

### ដំណោះស្រាយលំហាត់ទី ១ ($10$ ពិន្ទុ)

**១. Vectorized Forward & Backpropagation ($6$ ពិន្ទុ)៖**
* **ក) Forward Pass ($2$ ពិន្ទុ)៖**
  $$\mathbf{Z}^{[1]} = \mathbf{X}(\mathbf{W}^{[1]})^T + \mathbf{b}^{[1]} = \begin{bmatrix} 1 & 2 \\ -1 & 1 \end{bmatrix}\begin{bmatrix} 1 & -1 \\ 0 & 1 \end{bmatrix} = \begin{bmatrix} 1 & 1 \\ -1 & 2 \end{bmatrix}$$
  $$\mathbf{A}^{[1]} = \text{ReLU}(\mathbf{Z}^{[1]}) = \begin{bmatrix} 1 & 1 \\ 0 & 2 \end{bmatrix}$$
  $$\mathbf{Z}^{[2]} = \mathbf{A}^{[1]}(\mathbf{W}^{[2]})^T + b^{[2]} = \begin{bmatrix} 1 & 1 \\ 0 & 2 \end{bmatrix}\begin{bmatrix} 1 \\ -1 \end{bmatrix} = \begin{bmatrix} 0 \\ -2 \end{bmatrix} \implies \hat{\mathbf{p}} = \begin{bmatrix} 0.50 \\ 0.12 \end{bmatrix}$$

* **ខ) Backward Pass ($4$ ពិន្ទុ)៖**
  * Output Error Signal ($B = 2$):
    $$\boldsymbol{\delta}^{[2]} = \frac{1}{2}(\hat{\mathbf{p}} - \mathbf{y}) = \frac{1}{2}\begin{bmatrix} 0.50 - 1.00 \\ 0.12 - 0.00 \end{bmatrix} = \begin{bmatrix} -0.25 \\ 0.06 \end{bmatrix}$$
  * Layer 2 Gradients:
    $$\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[2]}} = (\boldsymbol{\delta}^{[2]})^T \mathbf{A}^{[1]} = \begin{bmatrix} -0.25 & 0.06 \end{bmatrix}\begin{bmatrix} 1 & 1 \\ 0 & 2 \end{bmatrix} = \begin{bmatrix} -0.25 & -0.13 \end{bmatrix}, \qquad \frac{\partial \mathcal{L}}{\partial b^{[2]}} = -0.25 + 0.06 = -0.19$$
  * Hidden Error Signal ($\mathbb{I}(\mathbf{Z}^{[1]} > 0) = \begin{bmatrix} 1 & 1 \\ 0 & 1 \end{bmatrix}$):
    $$\boldsymbol{\delta}^{[1]} = \left(\boldsymbol{\delta}^{[2]}\mathbf{W}^{[2]}\right) \odot \mathbb{I}(\mathbf{Z}^{[1]} > 0) = \begin{bmatrix} -0.25 & 0.25 \\ 0.06 & -0.06 \end{bmatrix} \odot \begin{bmatrix} 1 & 1 \\ 0 & 1 \end{bmatrix} = \begin{bmatrix} -0.25 & 0.25 \\ 0 & -0.06 \end{bmatrix}$$
  * Layer 1 Gradients:
    $$\frac{\partial \mathcal{L}}{\partial \mathbf{W}^{[1]}} = (\boldsymbol{\delta}^{[1]})^T \mathbf{X} = \begin{bmatrix} -0.25 & 0 \\ 0.25 & -0.06 \end{bmatrix}\begin{bmatrix} 1 & 2 \\ -1 & 1 \end{bmatrix} = \begin{bmatrix} -0.25 & -0.50 \\ 0.31 & 0.44 \end{bmatrix}, \qquad \frac{\partial \mathcal{L}}{\partial \mathbf{b}^{[1]}} = \begin{bmatrix} -0.25 \\ 0.19 \end{bmatrix}$$

**២. AdamW Step នៅ $t = 1$ ($4$ ពិន្ទុ)៖**
* $m_1 = (1 - 0.9)(0.4) = 0.04 \implies \hat{m}_1 = \frac{0.04}{1 - 0.9^1} = \mathbf{0.4}$
* $v_1 = (1 - 0.999)(0.4^2) = 0.00016 \implies \hat{v}_1 = \frac{0.00016}{1 - 0.999^1} = \mathbf{0.16} \implies \sqrt{\hat{v}_1} = \mathbf{0.4}$
* Decoupled Update:
  $$w_1 = w_0 - \eta \lambda w_0 - \eta \frac{\hat{m}_1}{\sqrt{\hat{v}_1} + \varepsilon} = 2.0 - (0.01)(0.05)(2.0) - (0.01)\frac{0.4}{0.4} = 2.0 - 0.001 - 0.01 = \mathbf{1.989}$$

### ដំណោះស្រាយលំហាត់ទី ២ ($10$ ពិន្ទុ)

**១. CNN Output Shapes និង Parameter Count ($6$ ពិន្ទុ)៖**
* **ក) Output Shapes ($3$ ពិន្ទុ)៖**
  * **Layer 1:** $H_1 = W_1 = \lfloor \frac{128 + 2(1) - 3}{2} \rfloor + 1 = 64 \implies \mathbf{(4, 32, 64, 64)}$
  * **Layer 2:** $H_2 = W_2 = \lfloor \frac{64 + 2(1) - 3}{1} \rfloor + 1 = 64 \implies \mathbf{(4, 64, 64, 64)}$
  * **Layer 3 (`MaxPool2d(2, 2)`):** $H_3 = W_3 = 64 / 2 = 32 \implies \mathbf{(4, 64, 32, 32)}$
* **ខ) Total Learnable Parameters ($3$ ពិន្ទុ)៖**
  * Layer 1: $\text{Conv}(32 \times 3 \times 3 \times 3) + \text{BN}(2 \times 32) = 864 + 64 = \mathbf{928}$
  * Layer 2: $\text{DW-Conv}(32 \times 1 \times 3 \times 3) + \text{BN}(64) + \text{PW-Conv}(64 \times 32 \times 1 \times 1) + \text{BN}(128) = 288 + 64 + 2,048 + 128 = \mathbf{2,528}$
  * Layer 3 (`MaxPool2d`): $\mathbf{0}$
  * **សរុបទាំងអស់៖** $928 + 2,528 = \mathbf{3,456 \text{ parameters}}$។

**២. Object Detection IoU ($4$ ពិន្ទុ)៖**
* $\text{Area}(A) = (50 - 10)(60 - 20) = 40 \times 40 = 1,600$
* $\text{Area}(B) = (70 - 30)(80 - 40) = 40 \times 40 = 1,600$
* ប្រសព្វ៖ $x \in [\max(10,30), \min(50,70)] = [30, 50]$ (ទទឹង $20$), $y \in [\max(20,40), \min(60,80)] = [40, 60]$ (កម្ពស់ $20$) $\implies \text{Area}_{\text{inter}} = 20 \times 20 = \mathbf{400}$។
* $\text{Area}_{\text{union}} = 1,600 + 1,600 - 400 = \mathbf{2,800}$។
* $\text{IoU}(A, B) = \frac{400}{2,800} = \frac{1}{7} \approx \mathbf{0.1429}$។

### ដំណោះស្រាយលំហាត់ទី ៣ ($10$ ពិន្ទុ)

**១. Modern Decoder Block Parameter Count ($6$ ពិន្ទុ)៖**
* `head_dim` $= 1024 / 16 = 64$។
* **ក) GQA Attention ($3$ ពិន្ទុ)៖**
  * $\mathbf{W}_Q$: $1024 \times 1024 = 1,048,576$
  * $\mathbf{W}_K$: $1024 \times (4 \times 64) = 1024 \times 256 = 262,144$
  * $\mathbf{W}_V$: $1024 \times (4 \times 64) = 1024 \times 256 = 262,144$
  * $\mathbf{W}_O$: $1024 \times 1024 = 1,048,576$
  * **Subtotal Attention:** $\mathbf{2,621,440}$ ប៉ារ៉ាម៉ែត្រ។
* **ខ) SwiGLU FFN + RMSNorm ($3$ ពិន្ទុ)៖**
  * SwiGLU ($\mathbf{W}_{\text{gate}}, \mathbf{W}_{\text{up}}, \mathbf{W}_{\text{down}}$): $3 \times (1024 \times 2816) = 3 \times 2,883,584 = \mathbf{8,650,752}$
  * 2 `RMSNorm` layers: $2 \times 1024 = \mathbf{2,048}$
  * **សរុប Block ទាំងមូល៖** $2,621,440 + 8,650,752 + 2,048 = \mathbf{11,274,240 \text{ parameters}}$។

**២. LoRA Parameter Savings ($4$ ពិន្ទុ)៖**
* LoRA លើ $\mathbf{W}_Q$ ($1024 \times 1024$, $r=8$): $8 \times (1024 + 1024) = 16,384$
* LoRA លើ $\mathbf{W}_V$ ($256 \times 1024$, $r=8$): $8 \times (1024 + 256) = 10,240$
* **Trainable LoRA Params សរុប៖** $16,384 + 10,240 = \mathbf{26,624}$ ($\frac{26,624}{11,274,240} \times 100\% \approx \mathbf{0.236\%}$ — សន្សំបាន **$99.76\%$**!)។

---

## ចម្លើយផ្នែកទី ៣៖ ការវិភាគ និងកែកំហុសកូដ PyTorch ($20$ ពិន្ទុ)

### ករណីទី ១ ($5$ ពិន្ទុ)
* **កំហុសទី ១៖** មិនបានចែក `loss / accum_steps` ធ្វើឱ្យក្រាដ្យង់បូកបង្គរធំជាងធម្មតា $4$ ដង និងភ្លេច Flush ក្រាដ្យង់នៅ Batch ចុងក្រោយនៃ Epoch (`(step + 1) == len(train_loader)`)។
* **កំហុសទី ២៖** ហៅ `clip_grad_norm_` មុន `scaler.unscale_(optimizer)` ធ្វើឱ្យ Clipping កាត់ក្រាដ្យង់ដែលគុណនឹង Scale Factor ($S = 65536$) មកត្រឹម `1.0` បណ្តាលឱ្យក្រាដ្យង់ពិតរួមតូចជិតសូន្យ។
* **កូដកែសម្រួល៖**
```python
n_batches = len(train_loader)
optimizer.zero_grad(set_to_none=True)
for step, (xb, yb) in enumerate(train_loader):
    with torch.amp.autocast(device_type="cuda", dtype=torch.float16):
        loss = criterion(model(xb), yb) / accum_steps
    scaler.scale(loss).backward()

    if (step + 1) % accum_steps == 0 or (step + 1) == n_batches:
        scaler.unscale_(optimizer)
        torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
        scaler.step(optimizer)
        scaler.update()
        optimizer.zero_grad(set_to_none=True)
```

### ករណីទី ២ ($5$ ពិន្ទុ)
* **កំហុសទី ១៖** ទុក `model.train()` ពេល Inference ធ្វើឱ្យ `Dropout` បន្តបិទណឺរ៉ូនចៃដន្យ និង `BatchNorm2d` គាំងពេល `batch_size=1` (ព្រមទាំងគួរប្រើ `torch.inference_mode()`)។
* **កំហុសទី ២៖** រូបភាពពី OpenCV មានទម្រង់ `HWC` (`(224, 224, 3)`), ប៉ុន្តែ PyTorch `Conv2d` រំពឹងទម្រង់ `NCHW` (`(1, 3, 224, 224)`)។
* **កូដកែសម្រួល៖**
```python
model.eval()
with torch.inference_mode():
    x = torch.from_numpy(raw_img).permute(2, 0, 1).unsqueeze(0)  # (1, 3, 224, 224)
    logits = model(x)
    probs = torch.softmax(logits, dim=-1)
```

### ករណីទី ៣ ($5$ ពិន្ទុ)
* **កំហុសទី ១៖** ភ្លេចដាក់ `batch_first=True` ក្នុង `nn.LSTM` (លំនាំដើមគឺ `batch_first=False` ដែលបកស្រាយ `(32, 20, 64)` ថា `Seq_Len=32, Batch=20`)។
* **កំហុសទី ២៖** ប្រើ `bidirectional=True` សម្រាប់ Autoregressive Next-Token Generator ធ្វើឱ្យផ្លូវថយក្រោយលួចមើលពាក្យអនាគត (**Look-ahead Data Leakage**)។
* **កូដកែសម្រួល៖**
```python
class FixedLSTMGenerator(nn.Module):
    def __init__(self, vocab_size: int = 1000, emb_dim: int = 64, hidden_dim: int = 128) -> None:
        super().__init__()
        self.emb = nn.Embedding(vocab_size, emb_dim)
        self.lstm = nn.LSTM(emb_dim, hidden_dim, batch_first=True, bidirectional=False)
        self.head = nn.Linear(hidden_dim, vocab_size)

    def forward(self, input_ids: torch.Tensor) -> torch.Tensor:
        out, _ = self.lstm(self.emb(input_ids))
        return self.head(out)
```

### ករណីទី ៤ ($5$ ពិន្ទុ)
* **កំហុសទី ១៖** `torch.tril(torch.ones(T, T))` ដាក់ `0.0` លើត្រីកោណខាងលើ (អនាគត) ដូច្នេះ $\exp(s + 0) > 0$ មិនបានបិទបាំង Tokens អនាគតទេ (ត្រូវដាក់ `-inf` លើត្រីកោណខាងលើ)។
* **កំហុសទី ២៖** `lora_B` ត្រូវបានកំណត់ដោយតម្លៃចៃដន្យ `randn` ធ្វើឱ្យ $\Delta\mathbf{W} \neq \mathbf{0}$ នៅ $t = 0$ បំផ្លាញទិន្នផល Pretrained Model ដើម (ត្រូវកំណត់ `torch.zeros`)។
* **កូដកែសម្រួល៖**
```python
# ផ្នែកទី ១
causal_mask = torch.triu(torch.full((T, T), float("-inf"), device=scores.device), diagonal=1)
attn_weights = torch.softmax(scores + causal_mask, dim=-1)

# ផ្នែកទី ២
self.lora_B = nn.Parameter(torch.zeros(base.out_features, r))
```

---

## ចម្លើយផ្នែកទី ៤៖ កូដដំណោះស្រាយលំហាត់វិស្វកម្មសំយោគ ($20$ ពិន្ទុ)

```python
import math
import tempfile
from pathlib import Path
import torch
import torch.nn as nn

# ១. Vision Encoder Branch (5 ពិន្ទុ)
class VisionEncoder(nn.Module):
    def __init__(self, out_dim: int = 32) -> None:
        super().__init__()
        self.net = nn.Sequential(
            nn.Conv2d(3, 16, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(16),
            nn.ReLU(inplace=True),
            # Depthwise Separable Conv (16 -> 32, stride=2)
            nn.Conv2d(16, 16, kernel_size=3, stride=2, padding=1, groups=16, bias=False),
            nn.BatchNorm2d(16),
            nn.ReLU(inplace=True),
            nn.Conv2d(16, out_dim, kernel_size=1, bias=False),
            nn.BatchNorm2d(out_dim),
            nn.ReLU(inplace=True),
            nn.AdaptiveAvgPool2d((1, 1)),
            nn.Flatten(),
        )

    def forward(self, img: torch.Tensor) -> torch.Tensor:
        return self.net(img)  # (B, 32)

# ២. Text Transformer Encoder Branch + Sinusoidal PE + Masked Mean Pooling (5 ពិន្ទុ)
class TextEncoder(nn.Module):
    def __init__(self, vocab_size: int = 50, d_model: int = 32, num_heads: int = 4, max_len: int = 32) -> None:
        super().__init__()
        self.emb = nn.Embedding(vocab_size, d_model, padding_idx=0)
        pe = torch.zeros(max_len, d_model)
        pos = torch.arange(0, max_len, dtype=torch.float32).unsqueeze(1)
        div = torch.exp(torch.arange(0, d_model, 2, dtype=torch.float32) * (-math.log(10000.0) / d_model))
        pe[:, 0::2] = torch.sin(pos * div)
        pe[:, 1::2] = torch.cos(pos * div)
        self.register_buffer("pe", pe.unsqueeze(0))

        enc_layer = nn.TransformerEncoderLayer(
            d_model=d_model, nhead=num_heads, dim_feedforward=64,
            dropout=0.1, activation="gelu", batch_first=True, norm_first=True,
        )
        self.encoder = nn.TransformerEncoder(enc_layer, num_layers=1)

    def forward(self, input_ids: torch.Tensor) -> torch.Tensor:
        pad_mask = (input_ids == 0)  # True = Padding ក្នុង PyTorch TransformerEncoder
        h = self.emb(input_ids) + self.pe[:, : input_ids.size(1), :]
        h = self.encoder(h, src_key_padding_mask=pad_mask)

        # Masked Mean Pooling (គណនាមធ្យមភាគតែលើ Valid Tokens: input_ids != 0)
        valid_mask = (~pad_mask).unsqueeze(-1).float()  # (B, T, 1)
        pooled = (h * valid_mask).sum(dim=1) / valid_mask.sum(dim=1).clamp(min=1.0)
        return pooled  # (B, 32)

# ៣. Multimodal Fusion Classifier & Selective AdamW (5 ពិន្ទុ)
class MultimodalClassifier(nn.Module):
    def __init__(self, vocab_size: int = 50, num_classes: int = 3) -> None:
        super().__init__()
        self.vision_enc = VisionEncoder(out_dim=32)
        self.text_enc = TextEncoder(vocab_size=vocab_size, d_model=32, num_heads=4, max_len=32)

        fusion_dim = 64
        self.norm = nn.LayerNorm(fusion_dim)
        self.res_ffn = nn.Sequential(
            nn.Linear(fusion_dim, fusion_dim),
            nn.GELU(),
            nn.Dropout(0.1),
            nn.Linear(fusion_dim, fusion_dim),
        )
        self.head = nn.Linear(fusion_dim, num_classes)  # Raw Logits

    def forward(self, img: torch.Tensor, input_ids: torch.Tensor) -> torch.Tensor:
        v_feat = self.vision_enc(img)
        t_feat = self.text_enc(input_ids)
        fused = torch.cat([v_feat, t_feat], dim=-1)  # (B, 64)
        fused = fused + self.res_ffn(self.norm(fused))
        return self.head(fused)

def build_selective_adamw(model: nn.Module, lr: float = 3e-3, weight_decay: float = 1e-2) -> torch.optim.AdamW:
    decay, no_decay = [], []
    for name, param in model.named_parameters():
        if not param.requires_grad:
            continue
        if param.ndim < 2 or "emb" in name:
            no_decay.append(param)
        else:
            decay.append(param)
    return torch.optim.AdamW(
        [{"params": decay, "weight_decay": weight_decay}, {"params": no_decay, "weight_decay": 0.0}],
        lr=lr,
    )

# ៤. Training Loop + Gradient Clipping + Safe Checkpointing & Reload Verification (5 ពិន្ទុ)
if __name__ == "__main__":
    torch.manual_seed(42)
    B = 8
    imgs = torch.randn(B, 3, 16, 16)
    token_ids = torch.tensor([
        [4, 12, 9, 0, 0], [7, 3, 15, 22, 1], [8, 0, 0, 0, 0], [19, 2, 6, 11, 0],
        [5, 14, 0, 0, 0], [21, 9, 3, 8, 17], [10, 4, 0, 0, 0], [6, 13, 2, 0, 0],
    ], dtype=torch.long)
    labels = torch.randint(0, 3, (B,))

    model = MultimodalClassifier(vocab_size=50, num_classes=3)
    optimizer = build_selective_adamw(model, lr=3e-3, weight_decay=1e-2)
    criterion = nn.CrossEntropyLoss()

    model.train()
    for step in range(1, 6):
        optimizer.zero_grad(set_to_none=True)
        logits = model(imgs, token_ids)
        loss = criterion(logits, labels)
        loss.backward()
        torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
        optimizer.step()
        print(f"Step {step}/5 | Multimodal Loss: {loss.item():.4f}")

    model.eval()
    with torch.inference_mode():
        orig_out = model(imgs, token_ids)

    with tempfile.TemporaryDirectory() as tmpdir:
        ckpt_path = Path(tmpdir) / "multimodal_weights.pt"
        torch.save(model.state_dict(), ckpt_path)

        reloaded = MultimodalClassifier(vocab_size=50, num_classes=3)
        reloaded.load_state_dict(torch.load(ckpt_path, map_location="cpu", weights_only=True))
        reloaded.eval()
        with torch.inference_mode():
            reloaded_out = reloaded(imgs, token_ids)

        print(f"Reloaded Output Exact Match (weights_only=True): {torch.allclose(orig_out, reloaded_out, atol=1e-6)}")
```