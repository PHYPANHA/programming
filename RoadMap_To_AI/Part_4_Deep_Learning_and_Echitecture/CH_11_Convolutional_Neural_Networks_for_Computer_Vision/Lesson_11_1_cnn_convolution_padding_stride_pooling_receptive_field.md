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

## ជំពូកទី ១១៖ Convolutional Neural Networks (CNNs) និង Computer Vision (៣០ ម៉ោង)

### មេរៀនទី ១១.១៖ គ្រឹះនៃ Convolutional Neural Networks៖ ប្រមាណវិធី 2D Convolution, Padding, Stride, Pooling និង Receptive Field

*(Foundations of CNNs: 2D Convolution, Padding, Stride, Dilation, Pooling, Parameter Counting, and Receptive Fields)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`nn.Conv2d`, `nn.BatchNorm2d`, `nn.MaxPool2d`, `nn.AdaptiveAvgPool2d`), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីដែនកំណត់នៃ MLP លើទិន្នន័យរូបភាព** (ការផ្ទុះចំនួនប៉ារ៉ាម៉ែត្រ និងការបាត់បង់រចនាសម្ព័ន្ធទីតាំង $2\text{D}$) និង Inductive Biases ស្នូលទាំង $2$ នៃ CNN គឺ **Spatial Locality (ភាពជិតខាងក្នុងលំហ)** និង **Translation Equivariance (ភាពស្មើគ្នាក្រោមការរំកិលទីតាំង)** តាមរយៈ Weight Sharing។
2. **គណនាប្រមាណវិធី 2D Convolution (Cross-Correlation)** លើទិន្នន័យពហុស្រទាប់ពណ៌ (**Multi-Channel Input** $C_{\text{in}} \to C_{\text{out}}$), $1 \times 1$ **Convolution** និង **Feature Maps** ព្រមទាំងអនុវត្តរូបមន្តគណនាទំហំទិន្នផល (**Output Spatial Dimensions**) និងចំនួនប៉ារ៉ាម៉ែត្រសរុបបានយ៉ាងសុក្រឹត។
3. **វិភាគតួនាទីនៃ Padding, Stride, Dilation, Pooling (`MaxPool2d`, `AvgPool2d`, Global Average Pooling — GAP)** និងការពង្រីក **Receptive Field** នៅពេលបណ្តាញ CNN កាន់តែជ្រៅ។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង PyTorch (`nn.Conv2d`, `nn.BatchNorm2d`, `nn.AdaptiveAvgPool2d`)** ដើម្បីអនុវត្ត 2D Convolution ពីសូន្យ (Sobel Edge Filter), កសាង Modern Mini-CNN និងប្រៀបធៀបប្រសិទ្ធភាពប៉ារ៉ាម៉ែត្រធៀបនឹង MLP លើទិន្នន័យរូបភាព។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងជំពូកទី ១០ យើងបានរៀនកសាង **Multi-Layer Perceptron (MLP)** ដែលតភ្ជាប់គ្រប់ណឺរ៉ូនទាំងអស់ (Fully Connected)។ ប៉ុន្តែនៅពេលបញ្ចូលទិន្នន័យរូបភាពពណ៌ RGB ទំហំធម្មតាមួយសន្លឹក $224 \times 224 \times 3$ ទៅក្នុង MLP យើងជួបបញ្ហាធំៗ $2$ ភ្លាមៗ៖

### ២.១ ហេតុអ្វី MLP បរាជ័យលើទិន្នន័យរូបភាព? (Inductive Biases of CNNs)

1. **ការផ្ទុះចំនួនប៉ារ៉ាម៉ែត្រ (Parameter Explosion)៖**
   រូបភាព RGB ទំហំ $224 \times 224 \times 3$ មានភីកសែលសរុប $150,528$ ធាតុ។ ប្រសិនបើ Hidden Layer ទី $1$ នៃ MLP មានត្រឹម $1,000$ ណឺរ៉ូន នោះស្រទាប់តែ $1$ នេះត្រូវការប៉ារ៉ាម៉ែត្រដល់ទៅ៖
   $$150,528 \times 1,000 + 1,000 \approx \mathbf{150.5 \text{ Million Parameters!}}$$
   *(ស៊ី VRAM មហាសាល និងងាយ Overfit ធ្ងន់ធ្ងរ!)*
2. **ការបំផ្លាញរចនាសម្ព័ន្ធទីតាំង $2\text{D}$ (Loss of Spatial Structure)៖**
   ការ Flatten រូបភាពទៅជាវ៉ិចទ័រ $1\text{D}$ បំផ្លាញទំនាក់ទំនងរវាងភីកសែលលើ-ក្រោម-ឆ្វេង-ស្តាំ។ លើសពីនេះ បើរូបឆ្មារំកិលទៅស្តាំត្រឹម $5$ ភីកសែល MLP ត្រូវរៀនទម្ងន់ថ្មីទាំងស្រុងឡើងវិញ!

**Convolutional Neural Networks (CNNs)** (LeCun et al., 1989/1998) ដោះស្រាយបញ្ហាទាំងពីរនេះដោយបញ្ចូល **Inductive Biases ដ៏ឆ្លាតវៃចំនួន $2$**៖
* **Spatial Locality (Local Connectivity)៖** ណឺរ៉ូននីមួយៗភ្ជាប់តែទៅកាន់តំបន់តូចជិតខាងមួយប៉ុណ្ណោះ (ឧ. ប្រអប់ $3 \times 3$ ភីកសែល) ព្រោះគែម ឬជ្រុងនៃវត្ថុត្រូវបានកំណត់ដោយភីកសែលជិតៗគ្នា។
* **Weight Sharing & Translation Equivariance៖** តម្រង (**Filter / Kernel**) តែមួយ ($3 \times 3$) ត្រូវបានរំកិលស្កេន (Slide) ពាសពេញផ្ទៃរូបភាពទាំងមូលដោយប្រើ **ទម្ងន់ដូចគ្នាបេះបិទ!**
  * *លទ្ធផលទី ១ (Parameter Efficiency)៖* Filter ទំហំ $3 \times 3$ ប្រើទម្ងន់ត្រឹម $9$ ខ្ទង់ (មិនខ្វល់ថារូបភាពធំ $224 \times 224$ ឬ $4K$ ឡើយ!)។
  * *លទ្ធផលទី ២ (Translation Equivariance)៖* បើវត្ថុក្នុងរូបភាពរំកិលទីតាំង លទ្ធផលក្នុង Feature Map ក៏រំកិលតាមដែរ — ដូច្នេះ Filter ចាប់ភ្នែកឆ្មាដែលរៀននៅជ្រុងឆ្វេងលើ អាចចាប់ភ្នែកឆ្មានៅជ្រុងស្តាំក្រោមបានដោយស្វ័យប្រវត្តិ!

---

### ២.២ ប្រមាណវិធី 2D Convolution, Multi-Channel Kernels និង $1 \times 1$ Convolution

#### ១. 2D Convolution លើរូបភាព $1$-Channel (Cross-Correlation)
ក្នុង Deep Learning (PyTorch, TensorFlow), ប្រមាណវិធី `Conv2d` តាមគណិតវិទ្យាពិតប្រាកដគឺជា **2D Cross-Correlation** (មិនបង្វិល Kernel $180^\circ$ ទេ ព្រោះទម្ងន់ Kernel ត្រូវបានរៀនដោយ Backpropagation ស្រាប់!)។ សម្រាប់រូបភាព $\mathbf{X}$ និង Kernel $\mathbf{K} \in \mathbb{R}^{k_H \times k_W}$ ធាតុទិន្នផលត្រង់ទីតាំង $(i, j)$ កំណត់ដោយ៖

$$(\mathbf{X} \star \mathbf{K})_{i, j} = \sum_{m=0}^{k_H - 1} \sum_{n=0}^{k_W - 1} X_{i + m, \, j + n} \cdot K_{m, n} + b$$

```
  Input Feature Map (4x4)       3x3 Kernel (Filter)         Output Feature Map (2x2)
  ┌───┬───┬───┬───┐             ┌────┬────┬────┐            ┌────┬────┐
  │ 1 │ 0 │ 2 │ 1 │             │  1 │  0 │ -1 │            │  ? │  ? │
  ├───┼───┼───┼───┤      ★      ├────┼────┼────┤     =      ├────┼────┤
  │ 0 │ 1 │ 3 │ 0 │             │  1 │  0 │ -1 │            │  ? │  ? │
  ├───┼───┼───┼───┤             ├────┼────┼────┤            └────┴────┘
  │ 2 │ 1 │ 0 │ 2 │             │  1 │  0 │ -1 │       (រំកិល Kernel ពីឆ្វេង->ស្តាំ,
  ├───┼───┼───┼───┤             └────┴────┴────┘        លើ->ក្រោម ហើយគណនា Dot Product!)
  │ 1 │ 2 │ 1 │ 0 │
  └───┴───┴───┴───┘
```

#### ២. Multi-Channel 2D Convolution (ទម្រង់ពិតក្នុង PyTorch `NCHW`)
ក្នុង PyTorch តង់ស័ររូបភាពមានទ្រង់ទ្រាយ **`(B, C_in, H_in, W_in)`**។
* ដើម្បីបម្លែងពី $C_{\text{in}}$ Channels (ឧ. RGB $= 3$) ទៅជា $C_{\text{out}}$ Output Feature Maps (ឧ. $64$ Filters) នោះ **Filter នីមួយៗ** ត្រូវតែមានជម្រៅស្មើនឹង $C_{\text{in}}$ ពោលគឺ $\mathbf{K}^{(c_{\text{out}})} \in \mathbb{R}^{C_{\text{in}} \times k_H \times k_W}$។
* ទិន្នផលនៃ Channel $c_{\text{out}}$ ត្រង់ទីតាំង $(i, j)$ គឺជាផលបូកឆ្លងកាត់គ្រប់ Input Channels ទាំង $C_{\text{in}}$៖
  $$Y_{c_{\text{out}}, \, i, \, j} = b_{c_{\text{out}}} + \sum_{c=0}^{C_{\text{in}} - 1} \sum_{m=0}^{k_H - 1} \sum_{n=0}^{k_W - 1} X_{c, \, i \cdot s + m, \, j \cdot s + n} \cdot W_{c_{\text{out}}, \, c, \, m, \, n}$$
* **ទ្រង់ទ្រាយម៉ាទ្រីសទម្ងន់ក្នុង `nn.Conv2d`៖** `weight.shape = (C_out, C_in, k_H, k_W)` និង `bias.shape = (C_out,)`។

#### ៣. ការរាប់ចំនួនប៉ារ៉ាម៉ែត្រនៃស្រទាប់ `nn.Conv2d`
$$\text{Params}(\text{Conv2d}) = \underbrace{C_{\text{out}} \times (C_{\text{in}} \times k_H \times k_W)}_{\text{Weights}} + \underbrace{C_{\text{out}}}_{\text{Biases (បើ bias=True)}}$$

*(ចំណាំវិស្វកម្ម៖ នៅពេលដាក់ `nn.BatchNorm2d` ភ្លាមៗបន្ទាប់ពី `nn.Conv2d` គេតែងតែកំណត់ **`bias=False`** ក្នុង `nn.Conv2d` ព្រោះ Mean-Centering របស់ `BatchNorm2d` នឹងដកលុបតួ Bias នោះចោលទាំងស្រុង!)*

#### ៤. $1 \times 1$ Convolution (Pointwise Convolution — Network-in-Network)
$1 \times 1$ Convolution ($k_H = k_W = 1$) មិនមើលភីកសែលជិតខាងទេ ប៉ុន្តែវាអនុវត្ត **Linear Combination ឆ្លងកាត់អ័ក្ស Channel** នៅរាល់ទីតាំង $(i, j)$ នីមួយៗដាច់ដោយឡែក។ វាមានតួនាទីសំខាន់បំផុតក្នុង ResNet Bottlenecks និង MobileNet ដើម្បី **កាត់បន្ថយ ឬពង្រីកចំនួន Channels ($C_{\text{in}} \to C_{\text{out}}$)** ដោយរក្សាទំហំ $(H, W)$ ឱ្យនៅដដែល និងប្រើប៉ារ៉ាម៉ែត្រតិចបំផុត!

---

### ២.៣ Padding, Stride, Dilation និងរូបមន្តគណនា Output Spatial Dimensions

1. **Padding ($P$)៖** ការបន្ថែមស៊ុមលេខ `0` (Zero-Padding) ជុំវិញគែមរូបភាព។
   * *អត្ថប្រយោជន៍ $2$៖* (១) ការពារកុំឱ្យរូបភាពរួមតូចលឿនពេកតាមស្រទាប់ជ្រៅៗ និង (២) ការពារកុំឱ្យបាត់បង់ព័ត៌មាននៅគែមរូបភាព។
   * **Same Padding** (រក្សា $H_{\text{out}} = H_{\text{in}}$ ពេល $S = 1, D = 1$ និង $K$ ជាលេខសេស)៖ $P = \frac{K - 1}{2}$ (ឧ. $K = 3 \implies P = 1$; $K = 5 \implies P = 2$)។
   * **Valid Padding** ($P = 0$)៖ គ្មានការបន្ថែមស៊ុម ទិន្នផលរួមតូច។
2. **Stride ($S$)៖** ចំនួនភីកសែលដែល Kernel លោតរំកិលក្នុង $1$ ជំហាន។ $S = 2$ កាត់បន្ថយទទឹង និងកម្ពស់ចុះពាក់កណ្តាល (**Downsampling** ដោយប្រើ Learnable Weights ជំនួស MaxPool)។
3. **Dilation ($D$, លំនាំដើម $D = 1$)៖** ការដកឃ្លាចន្លោះរវាងធាតុនៃ Kernel (Atrous Convolution) ដើម្បី **ពង្រីក Receptive Field ដោយមិនបង្កើនចំនួនប៉ារ៉ាម៉ែត្រ** (ប្រើញឹកញាប់ក្នុង Semantic Segmentation ដូច DeepLab)។

#### រូបមន្តសកលគណនាទំហំទិន្នផលនៃ `nn.Conv2d` (ត្រូវចាំឱ្យស្ទាត់!)
$$H_{\text{out}} = \left\lfloor \frac{H_{\text{in}} + 2P - D \cdot (K - 1) - 1}{S} \right\rfloor + 1$$

*(សម្រាប់ករណីស្តង់ដារ $D = 1$ វាបង្រួមមកជារូបមន្តសាមញ្ញ៖)*
$$H_{\text{out}} = \left\lfloor \frac{H_{\text{in}} + 2P - K}{S} \right\rfloor + 1, \qquad W_{\text{out}} = \left\lfloor \frac{W_{\text{in}} + 2P - K}{S} \right\rfloor + 1$$

---

### ២.៤ Pooling Layers, Global Average Pooling (GAP) និង Receptive Field

#### ១. ប្រភេទ Pooling Layers ទាំង ៣
Pooling ធ្វើការបង្រួមទំហំលំហ (Spatial Downsampling) ដោយ **គ្មាន Learnable Parameters** (0 params) ដើម្បីកាត់បន្ថយបន្ទុកគណនា និងបង្កើតភាពធន់នឹងការរំកិលទីតាំងតូចតាច (**Local Translation Invariance**)៖

| ប្រភេទ Pooling | ដំណើរការគណិតវិទ្យា | លក្ខណៈសំខាន់ និងការប្រើប្រាស់ |
| :--- | :--- | :--- |
| **`nn.MaxPool2d(2, stride=2)`** | យកតម្លៃ **ធំបំផុត** ក្នុងបង្អួច $2 \times 2$ | រក្សា Feature ខ្លាំងបំផុត (គែម/វាយនភាពច្បាស់) — ប្រើញឹកញាប់បំផុតក្នុង CNNs |
| **`nn.AvgPool2d(2, stride=2)`** | យកតម្លៃ **មធ្យមភាគ** ក្នុងបង្អួច $2 \times 2$ | ធ្វើឱ្យ Feature Map រលូនជាង MaxPool |
| **Global Average Pooling (`nn.AdaptiveAvgPool2d((1, 1))`)** | បង្រួម Feature Map $(B, C, H, W) \to (B, C, 1, 1)$ ដោយយកមធ្យមភាគពេញផ្ទៃ $H \times W$ | **ស្តង់ដារ CNN ទំនើប (ResNet, MobileNet, ConvNeXt)!** ជំនួសការ `Flatten` ធំៗដែលងាយ Overfit និងអនុញ្ញាតឱ្យម៉ូដែលទទួលរូបភាព **គ្រប់ទំហំ $(H, W)$** ដោយមិនគាំង! |

#### ២. Receptive Field (ដែនមើលឃើញនៃណឺរ៉ូន)
**Receptive Field ($R_l$)** គឺជាទំហំតំបន់លើ **រូបភាពដើមបញ្ចូល** ដែលជះឥទ្ធិពលដល់តម្លៃភីកសែលតែ $1$ ក្នុង Feature Map នៃស្រទាប់ទី $l$។
* ស្រទាប់ទី $1$ ប្រើ $3 \times 3$ Conv ($S = 1$) $\implies R_1 = 3 \times 3$។
* ស្រទាប់ទី $2$ ប្រើ $3 \times 3$ Conv ($S = 1$) លើស្រទាប់ទី $1$ $\implies R_2 = \mathbf{5 \times 5}$!
* ស្រទាប់ទី $3$ ប្រើ $3 \times 3$ Conv ($S = 1$) លើស្រទាប់ទី $2$ $\implies R_3 = \mathbf{7 \times 7}$!

> **ទ្រឹស្ដីបទរចនា CNN ទំនើប (VGG Insight)៖**
> ការដាក់ស្រទាប់ $3 \times 3$ Conv ចំនួន $2$ ជាន់ជាប់គ្នាផ្តល់ **Receptive Field $5 \times 5$ ដូចគ្នា** នឹង $5 \times 5$ Conv តែ $1$ ជាន់ ប៉ុន្តែ៖
> 1. **ប្រើប៉ារ៉ាម៉ែត្រតិចជាង៖** $2 \times (3 \times 3) = 18 C^2$ ធៀបនឹង $5 \times 5 = 25 C^2$ (សន្សំ $28\%$!)។
> 2. **មាន Non-Linearity ច្រើនជាង** (មាន ReLU ចំនួន $2$ ដងជំនួសឱ្យ $1$ ដង) ធ្វើឱ្យម៉ូដែលរៀនលំនាំស្មុគស្មាញបានល្អជាង!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការសរសេរ 2D Convolution (Sobel Edge Detector) ពីសូន្យដោយ NumPy និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch

កូដខាងក្រោមអនុវត្ត 2D Convolution ដោយដៃក្នុង NumPy (គាំទ្រ Padding និង Stride) ដើម្បីចាប់គែមបញ្ឈរ (Vertical Edges) នៃរូបភាព ដោយប្រើ **Sobel Filter** រួចផ្ទៀងផ្ទាត់ថាស្មើនឹង `torch.nn.functional.conv2d` បេះបិទ!

```python
import numpy as np
import torch
import torch.nn.functional as F

def conv2d_numpy(image: np.ndarray, kernel: np.ndarray, padding: int = 0, stride: int = 1) -> np.ndarray:
    """អនុវត្ត 2D Cross-Correlation (Convolution) ពីសូន្យលើរូបភាព 1-Channel ជាមួយ Padding & Stride។"""
    if padding > 0:
        img_pad = np.pad(image, ((padding, padding), (padding, padding)), mode="constant", constant_values=0.0)
    else:
        img_pad = image

    H_in, W_in = image.shape
    k_H, k_W = kernel.shape
    H_out = (H_in + 2 * padding - k_H) // stride + 1
    W_out = (W_in + 2 * padding - k_W) // stride + 1

    out = np.zeros((H_out, W_out), dtype=np.float32)
    for i in range(H_out):
        for j in range(W_out):
            r_start, c_start = i * stride, j * stride
            patch = img_pad[r_start : r_start + k_H, c_start : c_start + k_W]
            out[i, j] = float(np.sum(patch * kernel))
    return out

# ១. បង្កើតរូបភាព 6x6 ដែលពាក់កណ្តាលឆ្វេងពណ៌ស (1.0) និងពាក់កណ្តាលស្តាំពណ៌ខ្មៅ (0.0) -> មានគែមបញ្ឈរចំកណ្តាល!
img = np.zeros((6, 6), dtype=np.float32)
img[:, :3] = 1.0

# Sobel Vertical Edge Detection Kernel (3x3)
sobel_x = np.array([
    [1.0, 0.0, -1.0],
    [2.0, 0.0, -2.0],
    [1.0, 0.0, -1.0],
], dtype=np.float32)

# ២. គណនាដោយ NumPy ពីសូន្យ (Same Padding=1, Stride=1 -> Output Shape នៅតែ 6x6!)
out_np = conv2d_numpy(img, sobel_x, padding=1, stride=1)

# ៣. ផ្ទៀងផ្ទាត់ជាមួយ PyTorch F.conv2d (ត្រូវបម្លែងជា 4D Tensor: (B=1, C=1, H=6, W=6))
img_t = torch.from_numpy(img).unsqueeze(0).unsqueeze(0)
ker_t = torch.from_numpy(sobel_x).unsqueeze(0).unsqueeze(0)
out_pt = F.conv2d(img_t, ker_t, padding=1, stride=1).squeeze().numpy()

print("=== ១. From-Scratch NumPy 2D Convolution (Sobel Vertical Edge Filter) vs PyTorch ===")
print(f"Input Shape: {img.shape} -> Output Shape: {out_np.shape} | Exact Match PyTorch: {np.allclose(out_np, out_pt)}")
print("Feature Map (តម្លៃធំ +4.0 ចំកណ្តាលជួរឈរទី 2-3 បង្ហាញពីគែមបញ្ឈរ!):\n", out_np)
```

---

### ៣.២ ការកសាង Modern Mini-CNN (`Conv -> BN -> ReLU -> MaxPool -> GAP`) និងការរាប់ប៉ារ៉ាម៉ែត្រ

```python
import torch
import torch.nn as nn

class ModernMiniCNN(nn.Module):
    """ស្ថាបត្យកម្ម CNN ទំនើបប្រើ Conv2d(bias=False) -> BatchNorm2d -> ReLU -> MaxPool2d -> GAP -> Linear។"""

    def __init__(self, in_channels: int = 1, num_classes: int = 10) -> None:
        super().__init__()
        # Block 1: (B, 1, 8, 8) -> Conv(3x3, pad=1) -> (B, 16, 8, 8) -> MaxPool(2) -> (B, 16, 4, 4)
        self.block1 = nn.Sequential(
            nn.Conv2d(in_channels, 16, kernel_size=3, stride=1, padding=1, bias=False),
            nn.BatchNorm2d(16),
            nn.ReLU(inplace=True),
            nn.MaxPool2d(kernel_size=2, stride=2),
        )
        # Block 2: (B, 16, 4, 4) -> Conv(3x3, pad=1) -> (B, 32, 4, 4) -> MaxPool(2) -> (B, 32, 2, 2)
        self.block2 = nn.Sequential(
            nn.Conv2d(16, 32, kernel_size=3, stride=1, padding=1, bias=False),
            nn.BatchNorm2d(32),
            nn.ReLU(inplace=True),
            nn.MaxPool2d(kernel_size=2, stride=2),
        )
        # Global Average Pooling: បង្រួម (B, 32, H, W) -> (B, 32, 1, 1) (ទទួលបានគ្រប់ទំហំរូបភាព!)
        self.gap = nn.AdaptiveAvgPool2d((1, 1))
        self.classifier = nn.Linear(32, num_classes)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        h = self.block1(x)
        h = self.block2(h)
        h = self.gap(h).flatten(1)  # (B, 32, 1, 1) -> (B, 32)
        return self.classifier(h)

# ផ្ទៀងផ្ទាត់រូបរាងទិន្នផល និងភាពបត់បែននៃ Global Average Pooling លើរូបភាព 2 ទំហំខុសគ្នា (8x8 និង 28x28)!
cnn_demo = ModernMiniCNN(in_channels=1, num_classes=10)
n_cnn_params = sum(p.numel() for p in cnn_demo.parameters() if p.requires_grad)

print("=== ២. ModernMiniCNN Architecture & Shape Audit ===")
print(f"Total Trainable Parameters : {n_cnn_params:,} (តូចខ្លាំងណាស់!)")
print(f"Output for (4, 1,  8,  8)  : {tuple(cnn_demo(torch.randn(4, 1, 8, 8)).shape)}")
print(f"Output for (4, 1, 28, 28)  : {tuple(cnn_demo(torch.randn(4, 1, 28, 28)).shape)} (GAP មិនគាំងពេលប្តូរទំហំរូបភាព!)")
```

---

### ៣.៣ ការប្រៀបធៀប CNN ធៀបនឹង MLP លើទិន្នន័យរូបភាព (`load_digits`)៖ Parameter Efficiency & Shift Robustness!

ឧទាហរណ៍ខាងក្រោមហ្វឹកហាត់ទាំង `MLP` និង `ModernMiniCNN` លើរូបភាពលេខ $8 \times 8$ រួចសាកល្បង **រំកិលរូបភាព Test ទៅស្តាំ $1$ ភីកសែល (`torch.roll`)** ដើម្បីឃើញផ្ទាល់ភ្នែកពីភាពធន់នឹងការរំកិលទីតាំង (**Translation Equivariance/Invariance**) របស់ CNN ធៀបនឹង MLP!

```python
import numpy as np
import torch
import torch.nn as nn
from sklearn.datasets import load_digits
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from torch.utils.data import DataLoader, TensorDataset

torch.manual_seed(42)

# ១. រៀបចំរូបភាព 8x8 ជា 4D Tensor (N, 1, 8, 8) និងធ្វើ Normalization [0, 1]
digits = load_digits()
X_imgs = (digits.images / 16.0).astype(np.float32)[:, np.newaxis, :, :]  # (1797, 1, 8, 8)
y_all = digits.target.astype(np.int64)

X_tr, X_te, y_tr, y_te = train_test_split(X_imgs, y_all, test_size=0.25, stratify=y_all, random_state=42)
train_loader = DataLoader(TensorDataset(torch.from_numpy(X_tr), torch.from_numpy(y_tr)), batch_size=64, shuffle=True)

X_te_t = torch.from_numpy(X_te)
# បង្កើត Test Set ដែលរំកិលរូបភាពទៅស្តាំ 1 ភីកសែល (1-Pixel Spatial Shift!)
X_te_shifted = torch.roll(X_te_t, shifts=1, dims=-1)

# ២. ប្រៀបធៀប MLP Baseline vs ModernMiniCNN
mlp_baseline = nn.Sequential(
    nn.Flatten(),
    nn.Linear(64, 128), nn.ReLU(),
    nn.Linear(128, 64), nn.ReLU(),
    nn.Linear(64, 10),
)
cnn_model = ModernMiniCNN(in_channels=1, num_classes=10)

def train_and_benchmark(model: nn.Module, epochs: int = 30) -> tuple[int, float, float]:
    opt = torch.optim.AdamW(model.parameters(), lr=3e-3, weight_decay=1e-2)
    crit = nn.CrossEntropyLoss()
    model.train()
    for _ in range(epochs):
        for xb, yb in train_loader:
            opt.zero_grad(set_to_none=True)
            crit(model(xb), yb).backward()
            opt.step()

    model.eval()
    with torch.no_grad():
        acc_clean = accuracy_score(y_te, model(X_te_t).argmax(dim=1).numpy())
        acc_shift = accuracy_score(y_te, model(X_te_shifted).argmax(dim=1).numpy())
    n_p = sum(p.numel() for p in model.parameters() if p.requires_grad)
    return n_p, acc_clean, acc_shift

print("=== ៣. Image Benchmark (load_digits 8x8): MLP vs ModernMiniCNN ===")
for name, net in [("MLP (Flatten 64->128->64->10)", mlp_baseline), ("ModernMiniCNN (Conv+BN+GAP) ", cnn_model)]:
    params, a_clean, a_shift = train_and_benchmark(net, epochs=30)
    print(f"  {name} | Params: {params:6,} | Clean Test Acc: {a_clean*100:5.2f}% | 1px-Shifted Acc: {a_shift*100:5.2f}%")
```

* **ការសង្កេតដ៏អស្ចារ្យ៖** `ModernMiniCNN` ប្រើប៉ារ៉ាម៉ែត្រ **តិចជាង MLP ជិត $3\times$** ប៉ុន្តែទទួលបាន Clean Test Accuracy ខ្ពស់ជាង និងជាពិសេសនៅពេលរូបភាពរំកិល $1$ ភីកសែលទៅស្តាំ (`1px-Shifted Acc`) ភាពត្រឹមត្រូវរបស់ CNN ធន់ជាង MLP ខ្លាំងណាស់!

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **CNN** យកឈ្នះ MLP លើទិន្នន័យរូបភាពតាមរយៈ **Spatial Locality** និង **Weight Sharing (Translation Equivariance)** ដែលកាត់បន្ថយប៉ារ៉ាម៉ែត្ររាប់រយដង។
* **រូបមន្តស្នូលទាំង ២ ដែលត្រូវចាំឱ្យស្ទាត់៖**
  * Output Spatial Size: $H_{\text{out}} = \left\lfloor \frac{H_{\text{in}} + 2P - D(K - 1) - 1}{S} \right\rfloor + 1$
  * Parameter Count: $C_{\text{out}} \times (C_{\text{in}} \cdot k_H \cdot k_W + 1)$ *(ឬដក $+1$ ចោលបើ `bias=False` ពេលប្រើជាមួយ `BatchNorm2d`)*។
* **$1 \times 1$ Convolution** ប្តូរចំនួន Channels ដោយរក្សា $(H, W)$ ដដែល; **Global Average Pooling (`AdaptiveAvgPool2d((1, 1))`)** លុបបំបាត់ការ `Flatten` ធំៗដែលងាយ Overfit; ហើយការដាក់ស្រទាប់ $3 \times 3$ Conv ច្រើនជាន់ពង្រីក **Receptive Field** ដោយប្រើប៉ារ៉ាម៉ែត្រតិចជាង Kernel ធំៗ ($5 \times 5, 7 \times 7$)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ឱ្យតង់ស័ររូបភាពបញ្ចូលទ្រង់ទ្រាយ `(B=16, C_in=3, H=64, W=64)` ឆ្លងកាត់ស្រទាប់ `nn.Conv2d(in_channels=3, out_channels=32, kernel_size=5, stride=2, padding=2, bias=True)`។ ចូរគណនាដោយដៃនូវ៖
   * ក) ទ្រង់ទ្រាយទិន្នផល (**Output Tensor Shape**)។
   * ខ) ចំនួនប៉ារ៉ាម៉ែត្រសរុប (**Weights + Biases**) នៃស្រទាប់នេះ។
2. ប្រៀបធៀបស្រទាប់ $7 \times 7$ Convolution ចំនួន $1$ ជាន់ ធៀបនឹងការដាក់ស្រទាប់ $3 \times 3$ Convolution ចំនួន $3$ ជាន់ជាប់គ្នា (ដោយកំណត់ $C_{\text{in}} = C_{\text{out}} = C$, $S = 1$, Same Padding)៖
   * ក) តើជម្រើសទាំងពីរមាន **Receptive Field** ប៉ុន្មាន?
   * ខ) តើជម្រើសណាប្រើប៉ារ៉ាម៉ែត្រតិចជាង (គិតជាអនុគមន៍នៃ $C^2$) និងសន្សំបានប៉ុន្មានភាគរយ?
3. ហេតុអ្វីបានជាវិស្វករ CNN ទំនើបនិយមប្រើ **`nn.AdaptiveAvgPool2d((1, 1))` (Global Average Pooling)** មុនស្រទាប់ `nn.Linear` ចុងក្រោយ ជំនួសឱ្យការប្រើ `nn.Flatten()` ដោយផ្ទាល់លើ Feature Map ទំហំ `(B, 512, 7, 7)`?
4. ហេតុអ្វីបានជាគេកំណត់ **`bias=False`** នៅក្នុង `nn.Conv2d(...)` នៅពេលមានស្រទាប់ **`nn.BatchNorm2d(...)`** នៅជាប់ពីក្រោយ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Channel Dimension Mismatch `NHWC` vs `NCHW` ក្នុង PyTorch `Conv2d`!)៖** និស្សិតម្នាក់អានរូបភាព RGB ទំហំ `(32, 64, 64, 3)` ពី NumPy/OpenCV ហើយបញ្ជូនផ្ទាល់ចូល `nn.Conv2d(in_channels=3, out_channels=16, kernel_size=3)` ធ្វើឱ្យ PyTorch លោត `RuntimeError`៖

```python
import torch
import torch.nn as nn

imgs_nhwc = torch.randn(32, 64, 64, 3)
conv = nn.Conv2d(in_channels=3, out_channels=16, kernel_size=3, padding=1)
out = conv(imgs_nhwc)
# RuntimeError: Given groups=1, weight of size [16, 3, 3, 3], expected input[32, 64, 64, 3] to have 3 channels, but got 64 channels instead
```

* **សំណួរ៖** ហេតុអ្វីបានជា PyTorch ប្រាប់ថា `got 64 channels instead`? ចូរសរសេរកូដបំប្លែង `imgs_nhwc` ទៅជាទម្រង់ត្រឹមត្រូវមុនបញ្ជូនចូល `conv`។

**ករណីទី ២ (`RuntimeError: mat1 and mat2 shapes cannot be multiplied` ក្រោយ `Flatten`)៖** និស្សិតម្នាក់កសាង CNN ដោយសរសេរ Hardcode `nn.Linear(32 * 4 * 4, 10)` សម្រាប់រូបភាព `16x16` ប៉ុន្តែនៅពេលបញ្ចូលរូបភាព `28x28` កម្មវិធីគាំងភ្លាមៗ!

* **សំណួរ៖** តើត្រូវជំនួស `nn.Flatten()` ដោយស្រទាប់អ្វី (១ បន្ទាត់) ដើម្បីឱ្យ CNN នោះអាចទទួលរូបភាពទាំង `16x16` និង `28x28` ដោយមិនគាំង និងមានប៉ារ៉ាម៉ែត្រតិចជាងមុន?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Multi-Channel 2D Convolution ពីសូន្យដោយ NumPy vs. `nn.Conv2d`)៖**
   * បង្កើតតង់ស័ររូបភាពពណ៌ RGB ទំហំ `(1, 3, 8, 8)` និងស្រទាប់ `conv = nn.Conv2d(in_channels=3, out_channels=4, kernel_size=3, stride=2, padding=1)`។
   * សរសេរអនុគមន៍ `multi_channel_conv2d_numpy(X, W, b, padding=1, stride=2)` ដោយប្រើតែ **NumPy** ហើយផ្ទៀងផ្ទាត់ដោយ `np.allclose` ថាទិន្នផលទំហំ `(1, 4, 4, 4)` ស្មើនឹង `conv(X_t)` របស់ PyTorch បេះបិទ!
2. **លំហាត់ទី ២ (ពិសោធន៍ $1 \times 1$ Convolution Bottleneck និង Dilated Convolution Receptive Field)៖**
   * បង្កើត `x = torch.randn(4, 256, 14, 14)`។ ប្រៀបធៀបចំនួនប៉ារ៉ាម៉ែត្ររវាង៖
     1. ប្រើ `nn.Conv2d(256, 256, kernel_size=3, padding=1)` ដោយផ្ទាល់។
     2. ប្រើ **Bottleneck Block**៖ `Conv 1x1 (256 -> 64)` $\to$ `Conv 3x3 (64 -> 64, pad=1)` $\to$ `Conv 1x1 (64 -> 256)`!
   * បង្ហាញថា Bottleneck Block រក្សាទ្រង់ទ្រាយ `(4, 256, 14, 14)` ដូចគ្នាបេះបិទ ប៉ុន្តែសន្សំប៉ារ៉ាម៉ែត្របានជាង $85\%$!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. សម្រាប់ Input `(16, 3, 64, 64)` និង `Conv2d(3, 32, K=5, S=2, P=2, bias=True)`៖
   * **ក) Output Shape៖** $H_{\text{out}} = W_{\text{out}} = \left\lfloor \frac{64 + 2(2) - 5}{2} \right\rfloor + 1 = \left\lfloor \frac{63}{2} \right\rfloor + 1 = 31 + 1 = 32 \implies \mathbf{(16, 32, 32, 32)}$។
   * **ខ) Parameters៖** $32 \times (3 \times 5 \times 5) + 32 = 32 \times 75 + 32 = 2,400 + 32 = \mathbf{2,432 \text{ parameters}}$។
2. ប្រៀបធៀប $1 \times (7 \times 7)$ ធៀបនឹង $3 \times (3 \times 3)$៖
   * **ក)** ជម្រើសទាំងពីរមាន **Receptive Field ស្មើ $7 \times 7$ ដូចគ្នាបេះបិទ** ($3 \to 5 \to 7$)។
   * **ខ)** $7 \times 7$ ប្រើ $49 C^2$ ប៉ារ៉ាម៉ែត្រ; ចំណែក $3$ ស្រទាប់នៃ $3 \times 3$ ប្រើត្រឹម $3 \times (9 C^2) = \mathbf{27 C^2}$ ប៉ារ៉ាម៉ែត្រ $\implies$ សន្សំបាន $\frac{49 - 27}{49} \approx \mathbf{44.9\%}$ (ព្រមទាំងមាន ReLU ដល់ទៅ $3$ ដងជំនួស $1$ ដង!)។
3. ការ `Flatten()` លើ `(B, 512, 7, 7)` បង្កើតវ៉ិចទ័រប្រវែង $25,088$ ដូច្នេះ `Linear(25088, 1000)` ត្រូវការដល់ $25\text{ Million}$ ប៉ារ៉ាម៉ែត្រ (ងាយ Overfit និងចងជាប់ទំហំរូបភាពថេរ $224 \times 224$)។ **Global Average Pooling (`AdaptiveAvgPool2d((1, 1))`)** បង្រួមមកត្រឹម $512$ ធាតុ (ប្រើតែ $0.5\text{ Million}$ ប៉ារ៉ាម៉ែត្រ) និងអនុញ្ញាតឱ្យ CNN ទទួលរូបភាពគ្រប់ទំហំ $(H, W)$!
4. ក្នុង `BatchNorm2d` ជំហានដំបូងគឺដកមធ្យមភាគ $\mathbf{h} - \mu$។ ការបូកតួថេរ $b$ ក្នុង `Conv2d` គ្រាន់តែរំកិល $\mathbf{h}$ និង $\mu$ ឡើងចំនួន $b$ ដូចគ្នា ដូច្នេះ $(\mathbf{h} + b) - (\mu + b) = \mathbf{h} - \mu$ (តួ $b$ ត្រូវបានលុបចោលទាំងស្រុង និងជំនួសដោយ $\beta$ របស់ BatchNorm)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`NHWC` vs `NCHW`)៖** PyTorch `nn.Conv2d` រំពឹងទម្រង់ **`(Batch, Channels, Height, Width)` (`NCHW`)** ដូច្នេះវាអានអ័ក្សទី $1$ (`64`) ថាជាចំនួន Channels! **កូដកែសម្រួល៖**
   ```python
   imgs_nchw = imgs_nhwc.permute(0, 3, 1, 2)  # (32, 3, 64, 64)
   out = conv(imgs_nchw)
   ```
2. **ករណីទី ២ (Fixed Flatten Shape Crash)៖** បន្ថែម **`nn.AdaptiveAvgPool2d((1, 1))`** មុន `nn.Flatten()` ហើយប្តូរស្រទាប់ចុងក្រោយទៅជា `nn.Linear(32, 10)` (ប្រើតែ $C_{\text{out}} = 32$ មិនអាស្រ័យលើ $H \times W$ ឡើយ!)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Multi-Channel 2D Convolution ពីសូន្យដោយ NumPy vs PyTorch ---
def multi_channel_conv2d_numpy(
    X: np.ndarray, W: np.ndarray, b: np.ndarray, padding: int = 1, stride: int = 2
) -> np.ndarray:
    B, C_in, H_in, W_in = X.shape
    C_out, _, k_H, k_W = W.shape
    H_out = (H_in + 2 * padding - k_H) // stride + 1
    W_out = (W_in + 2 * padding - k_W) // stride + 1

    X_pad = np.pad(X, ((0, 0), (0, 0), (padding, padding), (padding, padding)), mode="constant")
    out = np.zeros((B, C_out, H_out, W_out), dtype=np.float32)

    for n in range(B):
        for co in range(C_out):
            for i in range(H_out):
                for j in range(W_out):
                    r0, c0 = i * stride, j * stride
                    patch = X_pad[n, :, r0 : r0 + k_H, c0 : c0 + k_W]  # (C_in, k_H, k_W)
                    out[n, co, i, j] = float(np.sum(patch * W[co]) + b[co])
    return out

torch.manual_seed(42)
X_t = torch.randn(1, 3, 8, 8)
conv_pt = nn.Conv2d(in_channels=3, out_channels=4, kernel_size=3, stride=2, padding=1)
with torch.no_grad():
    out_pt = conv_pt(X_t).numpy()

out_np = multi_channel_conv2d_numpy(
    X_t.numpy(), conv_pt.weight.detach().numpy(), conv_pt.bias.detach().numpy(), padding=1, stride=2
)
print("=== Lab 1: Multi-Channel Conv2d From Scratch vs PyTorch ===")
print(f"Output Shape       : {out_np.shape} (Expected: (1, 4, 4, 4))")
print(f"Exact Match PyTorch: {np.allclose(out_np, out_pt, atol=1e-5)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Direct 3x3 Conv vs 1x1 Bottleneck Block (Parameter Efficiency) ---
x_feat = torch.randn(4, 256, 14, 14)

direct_conv = nn.Conv2d(256, 256, kernel_size=3, padding=1, bias=False)
bottleneck = nn.Sequential(
    nn.Conv2d(256, 64, kernel_size=1, bias=False),           # Compress channels 256 -> 64
    nn.Conv2d(64, 64, kernel_size=3, padding=1, bias=False), # Cheap 3x3 spatial conv
    nn.Conv2d(64, 256, kernel_size=1, bias=False),           # Expand channels 64 -> 256
)

p_direct = sum(p.numel() for p in direct_conv.parameters())
p_bottle = sum(p.numel() for p in bottleneck.parameters())

print("=== Lab 2: Direct 3x3 Conv vs 1x1 Bottleneck Block (256 -> 256 Channels) ===")
print(f"Direct 3x3 Conv -> Out: {tuple(direct_conv(x_feat).shape)} | Params: {p_direct:,}")
print(f"1x1 Bottleneck  -> Out: {tuple(bottleneck(x_feat).shape)} | Params: {p_bottle:,} (សន្សំបាន {(1 - p_bottle/p_direct)*100:.1f}%!)")
```