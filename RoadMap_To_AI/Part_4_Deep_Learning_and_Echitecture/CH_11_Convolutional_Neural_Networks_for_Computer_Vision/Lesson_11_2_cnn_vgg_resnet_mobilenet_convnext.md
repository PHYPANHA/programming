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

### មេរៀនទី ១១.២៖ ស្ថាបត្យកម្ម CNN ក្លាស៊ីក និងទំនើប៖ LeNet, AlexNet, VGG, ResNet, MobileNet និង ConvNeXt

*(Classic & Modern CNN Architectures: LeNet, AlexNet, VGG, ResNet, Depthwise Separable Convolutions — MobileNet, and ConvNeXt)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`nn.Conv2d`, `groups`, `nn.BatchNorm2d`, `nn.LayerNorm`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **វិភាគការវិវត្តប្រវត្តិសាស្ត្រនៃស្ថាបត្យកម្ម CNN ក្លាស៊ីក** (**LeNet-5**, **AlexNet**, **VGGNet**, **Inception**) និងកំណត់គំនិតរចនាដ៏សំខាន់ដែលបន្សល់ទុករហូតដល់បច្ចុប្បន្ន (ReLU, GPU Training, ការជំនួស Kernel ធំដោយ $3 \times 3$ ច្រើនជាន់, $1 \times 1$ Bottlenecks)។
2. **ពន្យល់ពីបញ្ហា Degradation Problem** លើបណ្តាញ CNN ជ្រៅៗ និងរបៀបដែល **ResNet** (`BasicBlock` និង `BottleneckBlock`, Identity vs. Projection Shortcut) ដោះស្រាយបញ្ហានេះដោយ **Residual Learning** ($\mathcal{H}(\mathbf{x}) = \mathcal{F}(\mathbf{x}) + \mathbf{x}$)។
3. **គណនា និងស្រាយបញ្ជាក់ការសន្សំប៉ារ៉ាម៉ែត្រ និង FLOPs** នៃ **Depthwise Separable Convolution** (ក្នុង **MobileNet**) ធៀបនឹង Standard 2D Convolution ព្រមទាំងយល់ដឹងពី **Inverted Residual Block** សម្រាប់ឧបករណ៍ចល័ត (Edge AI)។
4. **រចនា និងសរសេរកូដ PyTorch ពីសូន្យ** សម្រាប់ **ResNet Block**, **MobileNet Depthwise Separable Block** និង **ConvNeXt Block** ($7 \times 7$ Depthwise Conv + LayerNorm + GELU) ដើម្បីប្រៀបធៀបប៉ារ៉ាម៉ែត្រ ល្បឿន និងលំហូរក្រាដ្យង់។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ១១.១ យើងបានរៀនពីដុំឥដ្ឋគ្រឹះនៃ CNN (`Conv2d`, `Padding`, `Stride`, `Pooling`, `GAP`)។ នៅក្នុងមេរៀននេះ យើងនឹងសិក្សាពីរបៀបដែលអ្នកស្រាវជ្រាវ និងវិស្វករ AI ផ្គុំដុំឥដ្ឋទាំងនោះបង្កើតជា **ស្ថាបត្យកម្ម CNN ដ៏មានឥទ្ធិពល** ចាប់តាំងពីឆ្នាំ ១៩៩៨ រហូតដល់សម័យទំនើប ដែលជំរុញឱ្យវិស័យ Computer Vision ឈានដល់ភាពត្រឹមត្រូវលើសភ្នែកមនុស្ស។

---

### ២.១ ការវិវត្តនៃ CNN ក្លាស៊ីក៖ LeNet-5, AlexNet និង VGGNet

1. **LeNet-5 (Yann LeCun et al., 1998) — បិតានៃ CNN៖**
   * រចនាសម្ព័ន្ធដំបូងគេបង្អស់សម្រាប់អានលេខសរសេរដោយដៃលើសែកធនាគារ ($32 \times 32$ Grayscale) ដោយប្រើលំនាំ `Conv -> Pool -> Conv -> Pool -> FC` និងប្រើ `Tanh`/`AvgPool` ($\approx 60\text{K}$ ប៉ារ៉ាម៉ែត្រ)។
2. **AlexNet (Krizhevsky, Sutskever & Hinton, 2012) — ការផ្ទុះនៃ Deep Learning ទំនើប៖**
   * ឈ្នះការប្រកួត ImageNet 2012 ដោយកាត់បន្ថយ Top-5 Error ពី $26\%$ មកត្រឹម $15.3\%$!
   * *នវានុវត្តន៍សំខាន់ៗ៖* (១) ហ្វឹកហាត់លើ **GPUs (CUDA)**, (២) ជំនួស Tanh/Sigmoid ដោយ **ReLU** (លឿនជាង $6\times$), (៣) ប្រើ **Dropout** និង **Data Augmentation** ដើម្បីទប់ស្កាត់ Overfitting ($\approx 60\text{M}$ ប៉ារ៉ាម៉ែត្រ)។
3. **VGG-16 / VGG-19 (Simonyan & Zisserman, 2014) — ភាពសាមញ្ញ និងជម្រៅ៖**
   * ជំនួស Kernels ធំៗ ($11 \times 11, 5 \times 5$) របស់ AlexNet ដោយ **ការដាក់ $3 \times 3$ Conv តូចៗជាប់ៗគ្នា** (ផ្តល់ Receptive Field ធំដូចគ្នា តែប៉ារ៉ាម៉ែត្រតិចជាង និងមាន Non-Linearity ច្រើនជាង)។
   * ប្រើច្បាប់រចនាដ៏ស្អាត៖ រាល់ពេល `MaxPool(2)` បង្រួមទំហំលំហ $(H, W)$ ចុះពាក់កណ្តាល គេ **គុណចំនួន Channels នឹង $2$** ($64 \to 128 \to 256 \to 512$)។
   * *គុណវិបត្តិធំបំផុត៖* ប្រើ `Flatten -> FC(4096) -> FC(4096) -> FC(1000)` នៅចុងក្រោយ ដែលមានប៉ារ៉ាម៉ែត្រសរុបដល់ **$138\text{M}$** (ក្នុងនោះជិត $123\text{M}$ ស្ថិតនៅក្នុងស្រទាប់ FC ចុងក្រោយតែ $3$ ស្រទាប់!)។ *(ក្រោយមកត្រូវបានជំនួសដោយ **Global Average Pooling**)*។

---

### ២.២ បញ្ហា Degradation Problem និងបដិវត្តន៍ ResNet (He et al., 2015)

នៅពេលអ្នកស្រាវជ្រាវព្យាយាមដាក់ស្រទាប់ CNN កាន់តែជ្រៅ (ឧ. ពី $20$ ស្រទាប់ ទៅ $56$ ស្រទាប់ ទោះមាន `BatchNorm` និង `He Init` ក៏ដោយ) ពួកគេជួបបាតុភូតដ៏ចម្លែកមួយហៅថា **Degradation Problem**៖
* បណ្តាញ $56$ ស្រទាប់មាន **Training Error ខ្ពស់ជាង (អន់ជាង)** បណ្តាញ $20$ ស្រទាប់! *(នេះ **មិនមែន** Overfitting ទេ ព្រោះទាំង Training Error ក៏អន់ជាងដែរ — វាជាការលំបាកផ្នែក Optimization ក្នុងការរៀនអនុគមន៍ឯកតា $\mathcal{H}(\mathbf{x}) = \mathbf{x}$ ឆ្លងកាត់ស្រទាប់ Non-Linear ជាច្រើន)*។

#### ដំណោះស្រាយដ៏អស្ចារ្យ៖ Residual Learning (Skip Connections)
ជំនួសឱ្យការបង្ខំឱ្យប្លុកស្រទាប់រៀនអនុគមន៍គោលដៅ $\mathcal{H}(\mathbf{x})$ ដោយផ្ទាល់ **ResNet** បង្រៀនវាឱ្យរៀនតែ **កំហុសសំណល់ (Residual Mapping)** $\mathcal{F}(\mathbf{x}) = \mathcal{H}(\mathbf{x}) - \mathbf{x}$ រួចបូក $\mathbf{x}$ ត្រឡប់វិញតាម **Skip Connection**៖

$$\mathbf{y} = \mathcal{F}(\mathbf{x}, \{W_i\}) + \mathbf{x}$$

```
  1. BasicBlock (ResNet-18 / ResNet-34):           2. BottleneckBlock (ResNet-50 / 101 / 152):
               x (C_in)                                            x (256)
            ┌──┴──────────────┐                                 ┌──┴────────────────┐
            │                 │                                 │                   │
       [Conv 3x3 + BN]        │                         [Conv 1x1 (256->64) + BN]   │
            │ (ReLU)          │ Identity                        │ (ReLU)            │
       [Conv 3x3 + BN]        │ Shortcut                [Conv 3x3 (64->64) + BN]    │ Shortcut
            │                 │ (ឬ 1x1 Conv                     │ (ReLU)            │
            └────► ( + ) ◄────┘  បើ stride=2            [Conv 1x1 (64->256) + BN]   │
                     │           ឬ C_in!=C_out)                 │                   │
                  (ReLU)                                        └────► ( + ) ◄──────┘
                     ▼                                                   │ (ReLU)
                   y_out                                                 ▼
                                                                       y_out
```

* **ហេតុអ្វី ResNet អាចហ្វឹកហាត់ដល់ $50, 101, 152$ ស្រទាប់បានយ៉ាងរលូន?**
  1. បើស្រទាប់បន្ថែមណាមួយមិនចាំបាច់ បណ្តាញគ្រាន់តែរុញទម្ងន់ $\mathcal{F}(\mathbf{x}) \to \mathbf{0}$ នោះវាក្លាយជា $\mathbf{y} = \mathbf{x}$ (Identity Mapping) ដោយងាយស្រួល!
  2. ពេល Backpropagation, $\frac{\partial \mathbf{y}}{\partial \mathbf{x}} = \mathbf{I} + \frac{\partial \mathcal{F}}{\partial \mathbf{x}}$ បង្កើត **Gradient Highway** លុបបំបាត់ Vanishing Gradients!
* **Projection Shortcut៖** នៅពេលប្លុកធ្វើ Downsampling (`stride=2`, $H, W$ រួមពាក់កណ្តាល) ឬប្តូរចំនួន Channels ($C_{\text{in}} \neq C_{\text{out}}$), ផ្លូវ Skip Connection មិនអាចបូក $\mathbf{x}$ ផ្ទាល់បានទេ ដូច្នេះត្រូវដាក់ **`Conv2d(C_in, C_out, kernel_size=1, stride=stride, bias=False) + BatchNorm2d`** ដើម្បីតម្រឹមទ្រង់ទ្រាយឱ្យស្មើគ្នា!

---

### ២.៣ CNN ស្រាលសម្រាប់ឧបករណ៍ចល័ត៖ MobileNet & Depthwise Separable Convolution

ResNet-50 មានប៉ារ៉ាម៉ែត្រ $\approx 25.6\text{M}$ ដែលធ្ងន់ពេកសម្រាប់ទូរស័ព្ទដៃ កាមេរ៉ាសុវត្ថិភាព ឬរ៉ូបូត (**Edge AI** ត្រូវការ Latency $< 10\text{ ms}$)។ **MobileNet (Howard et al., Google, 2017)** កាត់បន្ថយប៉ារ៉ាម៉ែត្រ និងការគណនា (FLOPs) ដល់ **$8\times$–$9\times$** ដោយបំបែក Standard Convolution ជា $2$ ជំហានហៅថា **Depthwise Separable Convolution**៖

1. **ជំហានទី ១ — Depthwise Convolution (`groups=C_in`)៖** អនុវត្ត $K \times K$ Filter ដាច់ដោយឡែកលើ **Channel នីមួយៗរៀងខ្លួន** (មិនលាយ Channels ចូលគ្នាទេ!) $\implies$ ទម្ងន់ត្រឹម $C_{\text{in}} \times K \times K$។
2. **ជំហានទី ២ — Pointwise Convolution ($1 \times 1$ Conv)៖** លាយព័ត៌មានឆ្លងកាត់ Channels ($C_{\text{in}} \to C_{\text{out}}$) $\implies$ ទម្ងន់ត្រឹម $C_{\text{in}} \times C_{\text{out}}$។

#### ការស្រាយបញ្ជាក់គណិតវិទ្យានៃការសន្សំប៉ារ៉ាម៉ែត្រ និង FLOPs
សមាមាត្ររវាងប៉ារ៉ាម៉ែត្រ (និង FLOPs) នៃ Depthwise Separable Conv ធៀបនឹង Standard Conv2d គឺ៖

$$\frac{\text{Params}_{\text{DW-Sep}}}{\text{Params}_{\text{Std}}} = \frac{C_{\text{in}} \cdot K^2 + C_{\text{in}} \cdot C_{\text{out}}}{C_{\text{in}} \cdot C_{\text{out}} \cdot K^2} = \frac{1}{C_{\text{out}}} + \frac{1}{K^2}$$

* **ឧទាហរណ៍ជាក់ស្តែង ($K = 3, \; C_{\text{out}} = 256$)៖**
  $$\frac{1}{256} + \frac{1}{9} \approx 0.0039 + 0.1111 = \mathbf{0.115} \quad (\text{ប្រើត្រឹម } 11.5\% \text{ — សន្សំបាន } \mathbf{88.5\%} \text{ ឬលឿនជាង } \mathbf{8.7\times}!)$$

*(ក្នុង **MobileNetV2**, គេបានបន្ថែម **Inverted Residual Block** ដែលពង្រីក Channels ឱ្យធំជាមុនដោយ $1 \times 1$ Conv (ឧ. $6\times$) $\to$ $3 \times 3$ Depthwise Conv $\to$ បង្រួមត្រឡប់មកវិញដោយ $1 \times 1$ Linear Bottleneck គ្មាន ReLU ដើម្បីការពារការបាត់បង់ព័ត៌មាន)*។

---

### ២.៤ ស្ថាបត្យកម្ម CNN ទំនើប៖ ConvNeXt (Liu et al., Meta AI, 2022)

បន្ទាប់ពី **Vision Transformers (ViT)** និង **Swin Transformer** ចាប់ផ្តើមយកឈ្នះ ResNet ក្នុងឆ្នាំ ២០២០–២០២១ ក្រុមអ្នកស្រាវជ្រាវ Meta AI បានសួរសំណួរថា៖ *"តើ ViT ឈ្នះដោយសារ Self-Attention ឬដោយសារបច្ចេកទេសរចនាទំនើប (Macro/Micro Design)?"* ពួកគេបានយក **ResNet-50** មកធ្វើទំនើបកម្មជាជំហានៗ បង្កើតបានជា **ConvNeXt (Pure CNN 100%)** ដែល **ឈ្នះទាំង Swin Transformer និង ViT**!

#### កំណែទម្រង់សំខាន់ៗទាំង ៥ នៃ ConvNeXt Block
1. **Patchify Stem ($4 \times 4$ Conv, `stride=4`)៖** ជំនួស Stem $7 \times 7$ + MaxPool របស់ ResNet ដោយ Non-overlapping Patch Stem ដូច ViT។
2. **Large Kernel Depthwise Conv ($7 \times 7$ `groups=C`)៖** ពង្រីក Receptive Field ឱ្យធំដូច Local Window នៃ Swin Transformer ដោយចំណាយប៉ារ៉ាម៉ែត្រតិចបំផុត។
3. **Inverted Bottleneck ($C \to 4C \to C$ ដោយ $1 \times 1$ Conv / Linear)៖** ដូច Feed-Forward Sublayer ($4\times$ expansion) ក្នុង Transformer Block!
4. **ជំនួស `BatchNorm` ដោយ `LayerNorm`** និងជំនួស **`ReLU` ដោយ `GELU`**។
5. **កាត់បន្ថយចំនួន Activation & Normalization Layers (Fewer Norms/Acts)៖** ប្រើ `LayerNorm` តែ $1$ ដង និង `GELU` តែ $1$ ដងក្នុង $1$ Block (ដូច Transformer)!

#### តារាងប្រៀបធៀបស្ថាបត្យកម្ម CNN ពីអតីតកាលដល់បច្ចុប្បន្ន

| ស្ថាបត្យកម្ម | ឆ្នាំ | ប៉ារ៉ាម៉ែត្រ (ImageNet) | នវានុវត្តន៍ស្នូល (Key Innovation) | ការប្រើប្រាស់បច្ចុប្បន្ន |
| :--- | :---: | :---: | :--- | :--- |
| **LeNet-5** | 1998 | $\sim 0.06\text{M}$ | ស្ថាបត្យកម្ម CNN ដំបូង (`Conv -> Pool -> FC`) | សិក្សាគ្រឹះប្រវត្តិសាស្ត្រ |
| **AlexNet** | 2012 | $\sim 60\text{M}$ | ReLU, GPU Training, Dropout, Data Augmentation | ប្រវត្តិសាស្ត្រ Deep Learning |
| **VGG-16** | 2014 | $\sim 138\text{M}$ | ជំនួស Kernel ធំដោយ $3 \times 3$ Conv ជាប់គ្នា | Perceptual Loss (GANs/Style Transfer) |
| **ResNet-50** | 2015 | $\sim 25.6\text{M}$ | **Residual Skip Connections** + Bottleneck + GAP | **Baseline ស្តង់ដារបំផុតក្នុង Computer Vision** |
| **MobileNetV2/V3** | 2018–19 | $\sim 3.5\text{M}$ | **Depthwise Separable Conv** + Inverted Residuals | **Mobile Apps, Edge AI, Embedded Cameras** |
| **ConvNeXt-Tiny** | 2022 | $\sim 28.6\text{M}$ | **$7 \times 7$ DW Conv + LayerNorm + GELU + Inverted Bottleneck** | **SOTA Pure CNN (ប្រកួតប្រជែងផ្ទាល់ជាមួយ ViT/Swin)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការសរសេរ ResNet `BasicBlock` (ជាមួយ Projection Shortcut) និង `BottleneckBlock` ក្នុង PyTorch

```python
import torch
import torch.nn as nn

class ResNetBasicBlock(nn.Module):
    """ResNet-18/34 BasicBlock: 2x (3x3 Conv + BN) ជាមួយ Identity ឬ 1x1 Projection Shortcut។"""

    def __init__(self, in_ch: int, out_ch: int, stride: int = 1) -> None:
        super().__init__()
        self.conv1 = nn.Conv2d(in_ch, out_ch, kernel_size=3, stride=stride, padding=1, bias=False)
        self.bn1 = nn.BatchNorm2d(out_ch)
        self.relu = nn.ReLU(inplace=True)
        self.conv2 = nn.Conv2d(out_ch, out_ch, kernel_size=3, stride=1, padding=1, bias=False)
        self.bn2 = nn.BatchNorm2d(out_ch)

        # បើ stride != 1 ឬ in_ch != out_ch ត្រូវប្រើ 1x1 Projection Shortcut ដើម្បីតម្រឹម Shape!
        if stride != 1 or in_ch != out_ch:
            self.shortcut = nn.Sequential(
                nn.Conv2d(in_ch, out_ch, kernel_size=1, stride=stride, bias=False),
                nn.BatchNorm2d(out_ch),
            )
        else:
            self.shortcut = nn.Identity()

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        out = self.relu(self.bn1(self.conv1(x)))
        out = self.bn2(self.conv2(out))
        out = self.relu(out + self.shortcut(x))  # Residual Addition!
        return out

class ResNetBottleneckBlock(nn.Module):
    """ResNet-50/101 BottleneckBlock: 1x1 Compress -> 3x3 Spatial -> 1x1 Expand (expansion=4)។"""
    expansion: int = 4

    def __init__(self, in_ch: int, mid_ch: int, stride: int = 1) -> None:
        super().__init__()
        out_ch = mid_ch * self.expansion
        self.net = nn.Sequential(
            nn.Conv2d(in_ch, mid_ch, kernel_size=1, bias=False),
            nn.BatchNorm2d(mid_ch),
            nn.ReLU(inplace=True),
            nn.Conv2d(mid_ch, mid_ch, kernel_size=3, stride=stride, padding=1, bias=False),
            nn.BatchNorm2d(mid_ch),
            nn.ReLU(inplace=True),
            nn.Conv2d(mid_ch, out_ch, kernel_size=1, bias=False),
            nn.BatchNorm2d(out_ch),
        )
        self.shortcut = (
            nn.Sequential(
                nn.Conv2d(in_ch, out_ch, kernel_size=1, stride=stride, bias=False),
                nn.BatchNorm2d(out_ch),
            )
            if (stride != 1 or in_ch != out_ch)
            else nn.Identity()
        )
        self.relu = nn.ReLU(inplace=True)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.relu(self.net(x) + self.shortcut(x))

# ផ្ទៀងផ្ទាត់ Shape និង Parameter Count
x_in = torch.randn(4, 64, 32, 32)
b_same = ResNetBasicBlock(64, 64, stride=1)
b_down = ResNetBasicBlock(64, 128, stride=2)
b_neck = ResNetBottleneckBlock(in_ch=256, mid_ch=64, stride=1)

print("=== ១. ResNet Building Blocks Verification ===")
print(f"BasicBlock (stride=1) -> Out: {tuple(b_same(x_in).shape)} | Params: {sum(p.numel() for p in b_same.parameters()):,}")
print(f"BasicBlock (stride=2) -> Out: {tuple(b_down(x_in).shape)} | Params: {sum(p.numel() for p in b_down.parameters()):,}")
print(f"Bottleneck (256->256) -> Out: {tuple(b_neck(torch.randn(4, 256, 16, 16)).shape)} | Params: {sum(p.numel() for p in b_neck.parameters()):,}")
```

---

### ៣.២ MobileNet Depthwise Separable Conv & ConvNeXt Block (Parameter & Speed Comparison)

```python
import time
import torch
import torch.nn as nn

class DepthwiseSeparableConv(nn.Module):
    """MobileNet Block: Depthwise Conv (groups=in_ch) + Pointwise 1x1 Conv (សន្សំ ~88% Params!)។"""

    def __init__(self, in_ch: int, out_ch: int, kernel_size: int = 3, stride: int = 1) -> None:
        super().__init__()
        pad = kernel_size // 2
        self.depthwise = nn.Conv2d(in_ch, in_ch, kernel_size=kernel_size, stride=stride, padding=pad, groups=in_ch, bias=False)
        self.bn1 = nn.BatchNorm2d(in_ch)
        self.pointwise = nn.Conv2d(in_ch, out_ch, kernel_size=1, bias=False)
        self.bn2 = nn.BatchNorm2d(out_ch)
        self.act = nn.ReLU6(inplace=True)  # ReLU6 ស្តង់ដារ MobileNet (កម្រិតពិដាន 6 សម្រាប់ Fixed-Point Edge Quantization)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        h = self.act(self.bn1(self.depthwise(x)))
        return self.act(self.bn2(self.pointwise(h)))

class ConvNeXtBlock(nn.Module):
    """ConvNeXt Block (Meta AI, 2022): 7x7 Depthwise Conv -> LayerNorm -> 4x Inverted Bottleneck (GELU) + Residual។"""

    def __init__(self, dim: int, expand_ratio: int = 4) -> None:
        super().__init__()
        self.dwconv = nn.Conv2d(dim, dim, kernel_size=7, padding=3, groups=dim)  # Large 7x7 Depthwise Kernel!
        self.norm = nn.LayerNorm(dim, eps=1e-6)
        self.pwconv1 = nn.Linear(dim, dim * expand_ratio)  # 1x1 Conv ក្នុងទម្រង់ NHWC Linear (លឿនជាងលើ GPU!)
        self.act = nn.GELU()
        self.pwconv2 = nn.Linear(dim * expand_ratio, dim)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        residual = x
        h = self.dwconv(x)
        h = h.permute(0, 2, 3, 1)  # (B, C, H, W) -> (B, H, W, C) សម្រាប់ LayerNorm & Linear
        h = self.norm(h)
        h = self.pwconv2(self.act(self.pwconv1(h)))
        h = h.permute(0, 3, 1, 2)  # (B, H, W, C) -> (B, C, H, W)
        return residual + h

# ប្រៀបធៀប Standard 3x3 Conv vs MobileNet Depthwise Separable Conv (256 -> 256 Channels)
x_feat = torch.randn(8, 256, 32, 32)
std_conv = nn.Sequential(nn.Conv2d(256, 256, kernel_size=3, padding=1, bias=False), nn.BatchNorm2d(256), nn.ReLU())
dw_sep = DepthwiseSeparableConv(256, 256, kernel_size=3)
convnext_blk = ConvNeXtBlock(dim=256)

p_std = sum(p.numel() for p in std_conv.parameters())
p_dw = sum(p.numel() for p in dw_sep.parameters())
p_cnx = sum(p.numel() for p in convnext_blk.parameters())

print("=== ២. Standard Conv2d vs MobileNet DW-Sep vs ConvNeXt Block (256 -> 256 Channels) ===")
print(f"Standard 3x3 Conv      -> Out: {tuple(std_conv(x_feat).shape)} | Params: {p_std:7,}")
print(f"MobileNet DW-Sep 3x3   -> Out: {tuple(dw_sep(x_feat).shape)} | Params: {p_dw:7,} (សន្សំបាន {(1 - p_dw/p_std)*100:.1f}%!)")
print(f"ConvNeXt Block (7x7 DW)-> Out: {tuple(convnext_blk(x_feat).shape)} | Params: {p_cnx:7,} (រួមបញ្ចូល 4x FFN!)")
```

---

### ៣.៣ ការបង្ហាញ Degradation / Gradient Flow៖ Plain Deep CNN ធៀបនឹង Mini-ResNet លើរូបភាព (`load_digits`)

```python
import numpy as np
import torch
import torch.nn as nn
from sklearn.datasets import load_digits
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from torch.utils.data import DataLoader, TensorDataset

class DeepVisionNet(nn.Module):
    """បណ្តាញ CNN ជ្រៅ 10 ស្រទាប់ Conv ដែលអាចបើក ឬបិទ Residual Skip Connections ដើម្បីប្រៀបធៀប។"""

    def __init__(self, use_residual: bool = True, num_blocks: int = 5, channels: int = 24) -> None:
        super().__init__()
        self.use_residual = use_residual
        self.stem = nn.Sequential(
            nn.Conv2d(1, channels, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(channels),
            nn.ReLU(inplace=True),
        )
        if use_residual:
            self.blocks = nn.Sequential(*[ResNetBasicBlock(channels, channels) for _ in range(num_blocks)])
        else:
            # Plain CNN ជ្រៅស្មើគ្នាបេះបិទ (10 Conv Layers) ប៉ុន្តែគ្មាន Skip Connections!
            plain_layers = []
            for _ in range(num_blocks * 2):
                plain_layers.extend([
                    nn.Conv2d(channels, channels, kernel_size=3, padding=1, bias=False),
                    nn.BatchNorm2d(channels),
                    nn.ReLU(inplace=True),
                ])
            self.blocks = nn.Sequential(*plain_layers)

        self.gap = nn.AdaptiveAvgPool2d((1, 1))
        self.fc = nn.Linear(channels, 10)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        h = self.stem(x)
        h = self.blocks(h)
        return self.fc(self.gap(h).flatten(1))

# ១. រៀបចំរូបភាព 8x8 ពី load_digits
digits = load_digits()
X_imgs = (digits.images / 16.0).astype(np.float32)[:, np.newaxis, :, :]
y_all = digits.target.astype(np.int64)
X_tr, X_te, y_tr, y_te = train_test_split(X_imgs, y_all, test_size=0.25, stratify=y_all, random_state=42)
loader = DataLoader(TensorDataset(torch.from_numpy(X_tr), torch.from_numpy(y_tr)), batch_size=64, shuffle=True)

print("=== ៣. Deep 11-Layer CNN Benchmark on load_digits: Plain CNN vs Mini-ResNet ===")
for label, is_res in [("Plain 11-Layer CNN", False), ("Mini-ResNet (11L) ", True)]:
    torch.manual_seed(42)
    net = DeepVisionNet(use_residual=is_res, num_blocks=5, channels=24)
    opt = torch.optim.AdamW(net.parameters(), lr=3e-3, weight_decay=1e-2)
    crit = nn.CrossEntropyLoss()

    net.train()
    stem_grad_step1 = 0.0
    for ep in range(1, 21):
        for step, (xb, yb) in enumerate(loader):
            opt.zero_grad(set_to_none=True)
            loss = crit(net(xb), yb)
            loss.backward()
            if ep == 1 and step == 0:
                stem_grad_step1 = float(net.stem[0].weight.grad.norm().item())
            opt.step()

    net.eval()
    with torch.no_grad():
        tr_acc = accuracy_score(y_tr, net(torch.from_numpy(X_tr)).argmax(dim=1).numpy())
        te_acc = accuracy_score(y_te, net(torch.from_numpy(X_te)).argmax(dim=1).numpy())
    print(f"  {label} | Step-1 Stem Grad: {stem_grad_step1:.4f} | Train Acc: {tr_acc*100:5.2f}% | Test Acc: {te_acc*100:5.2f}%")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **LeNet $\to$ AlexNet $\to$ VGG** បានបង្កើតគ្រឹះនៃ Deep CNN (ReLU, GPU Training, ការប្រើ $3 \times 3$ Conv ជាប់គ្នា និងការគុណ Channels $\times 2$ ពេលបង្រួម Spatial Size $\div 2$)។
* **ResNet** ដោះស្រាយ **Degradation Problem** ដោយបន្ថែម **Residual Skip Connections ($\mathcal{F}(\mathbf{x}) + \mathbf{x}$)** (ប្រើ `1x1` Projection Shortcut ពេលប្តូរទំហំ ឬ Channels) និងប្រើ **Bottleneck ($1 \times 1 \to 3 \times 3 \to 1 \times 1$)** ដើម្បីហ្វឹកហាត់ដល់ $152$ ស្រទាប់។
* **MobileNet** ប្រើ **Depthwise Separable Convolution** (`groups=C_in` + $1 \times 1$ Pointwise Conv) ដែលសន្សំប៉ារ៉ាម៉ែត្រ និង FLOPs បានជិត **$88\%$–$89\%$** ($\frac{1}{C_{\text{out}}} + \frac{1}{K^2}$) សម្រាប់ Edge AI។
* **ConvNeXt** ធ្វើទំនើបកម្ម ResNet ដោយយកគំនិតល្អៗពី Transformers ($7 \times 7$ Depthwise Conv, Inverted Bottleneck $4\times$, `LayerNorm`, `GELU`, Patchify Stem) ធ្វើឱ្យ Pure CNN មានអានុភាពស្មើ ឬលើស Vision Transformers!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នារវាង **Overfitting** និង **Degradation Problem** នៅពេលបង្កើនជម្រៅ Plain CNN ពី $20$ ស្រទាប់ទៅ $56$ ស្រទាប់។ ហេតុអ្វីបានជា ResNet Skip Connection អាចដោះស្រាយ Degradation Problem បាន?
2. គណនាដោយដៃនូវចំនួនប៉ារ៉ាម៉ែត្រ (`bias=False`) សម្រាប់ការបម្លែងពី $C_{\text{in}} = 128$ Channels ទៅ $C_{\text{out}} = 256$ Channels ដោយប្រើ Kernel $5 \times 5$ រវាង៖
   * ក) **Standard 2D Convolution** (`nn.Conv2d(128, 256, kernel_size=5, bias=False)`)
   * ខ) **Depthwise Separable Convolution** (Depthwise $5 \times 5$ + Pointwise $1 \times 1$)
   * គ) តើ Depthwise Separable Conv សន្សំប៉ារ៉ាម៉ែត្របានប៉ុន្មានភាគរយ?
3. នៅក្នុង **ResNet `BasicBlock`**, តើលក្ខខណ្ឌ $2$ អ្វីខ្លះដែលតម្រូវឱ្យប្រើ **`1x1` Projection Shortcut** ជំនួសឱ្យ **`nn.Identity()`**?
4. ចូររៀបរាប់ពីកំណែទម្រង់យ៉ាងតិច $3$ ដែល **ConvNeXt** បានខ្ចីពីស្ថាបត្យកម្ម **Vision Transformers (ViT/Swin)** ដើម្បីកែលម្អ ResNet។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`RuntimeError: The size of tensor a (16) must match the size of tensor b (32)` ក្នុង ResNet Residual Add!)៖** និស្សិតម្នាក់សរសេរ ResNet Block ដែលធ្វើ Downsampling (`stride=2`, `64 -> 128` Channels) ដោយភ្លេចដាក់ Projection Shortcut ហើយសរសេរ `return self.relu(out + x)` ផ្ទាល់៖

```python
# x មានទ្រង់ទ្រាយ (4, 64, 32, 32), out មានទ្រង់ទ្រាយ (4, 128, 16, 16)
out = self.bn2(self.conv2(self.relu(self.bn1(self.conv1(x)))))
return self.relu(out + x)  # RuntimeError: tensor shapes (4, 128, 16, 16) vs (4, 64, 32, 32)!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `out + x` គាំងទាំងលើអ័ក្ស Channel និងអ័ក្ស Spatial? ចូរសរសេរស្រទាប់ `self.shortcut` ត្រឹមត្រូវដើម្បីបម្លែង `x` ពី `(4, 64, 32, 32)` ទៅ `(4, 128, 16, 16)`។

**ករណីទី ២ (`ValueError: in_channels must be divisible by groups` ក្នុង Depthwise Conv)៖** វិស្វករម្នាក់ចង់សរសេរ Depthwise Convolution សម្រាប់ `in_ch = 32, out_ch = 64` ដោយសរសេរ `nn.Conv2d(32, 64, kernel_size=3, padding=1, groups=64)` ធ្វើឱ្យ PyTorch លោត `ValueError`!

* **សំណួរ៖** ហេតុអ្វីបានជាកូដនេះលោត `ValueError`? ក្នុង Depthwise Convolution តើ `out_channels` និង `groups` ត្រូវកំណត់ស្មើអ្វី ហើយតើត្រូវផ្លាស់ប្តូរចំនួន Channels ពី `32 -> 64` នៅស្រទាប់ណា?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ MobileNetV2 `InvertedResidualBlock` ក្នុង PyTorch)៖**
   * សរសេរថ្នាក់ `InvertedResidualBlock(in_ch, out_ch, stride=1, expand_ratio=6)` តាមស្តង់ដារ MobileNetV2៖
     1. Expand: `1x1 Conv (in_ch -> hidden_ch)` + `BN` + `ReLU6` (ដែល `hidden_ch = in_ch * expand_ratio`)
     2. Depthwise: `3x3 Conv (hidden_ch -> hidden_ch, stride=stride, padding=1, groups=hidden_ch)` + `BN` + `ReLU6`
     3. Project (Linear Bottleneck — **គ្មាន ReLU6 ទេ!**): `1x1 Conv (hidden_ch -> out_ch)` + `BN`
     4. Residual Skip Connection: បូក `x + out` **លុះត្រាតែ `stride == 1 and in_ch == out_ch`**!
   * ផ្ទៀងផ្ទាត់លើ `(4, 32, 28, 28)` ទាំងករណី `stride=1, out_ch=32` និង `stride=2, out_ch=64`។
2. **លំហាត់ទី ២ (Benchmark ល្បឿន Inference និងប៉ារ៉ាម៉ែត្រ៖ ResNet BasicBlock vs. MobileNet InvertedResidual vs. ConvNeXt Block)៖**
   * បង្កើតតង់ស័រ `x = torch.randn(16, 128, 28, 28)`។
   * វាស់ចំនួនប៉ារ៉ាម៉ែត្រ និងពេលវេលា Forward Pass មធ្យម (លើ $20$ ជុំ ក្នុង `with torch.no_grad():`) សម្រាប់៖
     1. `ResNetBasicBlock(128, 128)`
     2. `DepthwiseSeparableConv(128, 128)`
     3. `ConvNeXtBlock(dim=128)`

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ក្នុង **Overfitting** តម្លៃ Training Error ទាបខ្លាំង ($\to 0\%$) ប៉ុន្តែ Validation/Test Error ខ្ពស់។ ផ្ទុយទៅវិញ ក្នុង **Degradation Problem** សូម្បីតែ **Training Error** នៃបណ្តាញ $56$ ស្រទាប់ក៏ **ខ្ពស់ជាង (អន់ជាង)** បណ្តាញ $20$ ស្រទាប់ដែរ ដោយសារបណ្តាញជ្រៅពិបាក Optimize ឱ្យរៀន Identity Mapping។ **ResNet** ដោះស្រាយដោយផ្តល់ផ្លូវ Skip Connection ($+\mathbf{x}$) ដែលធ្វើឱ្យការរៀន Identity Mapping ក្លាយជារឿងងាយ ($\mathcal{F}(\mathbf{x}) \to 0$) និងបង្កើត Gradient Highway ពេល Backprop។
2. ការគណនាប៉ារ៉ាម៉ែត្រ ($C_{\text{in}}=128, C_{\text{out}}=256, K=5, \text{bias=False}$)៖
   * **ក) Standard Conv2d:** $128 \times 256 \times 5 \times 5 = \mathbf{819,200}$ ប៉ារ៉ាម៉ែត្រ។
   * **ខ) Depthwise Separable Conv:**
     * Depthwise ($5 \times 5$): $128 \times 5 \times 5 = 3,200$
     * Pointwise ($1 \times 1$): $128 \times 256 \times 1 \times 1 = 32,768$
     * សរុប: $3,200 + 32,768 = \mathbf{35,968}$ ប៉ារ៉ាម៉ែត្រ។
   * **គ) ភាគរយសន្សំបាន៖** $\left(1 - \frac{35,968}{819,200}\right) \times 100\% = \mathbf{95.61\%}$! *(ផ្ទៀងផ្ទាត់តាមរូបមន្ត៖ $\frac{1}{256} + \frac{1}{25} = 0.0439 \implies$ សន្សំ $95.61\%$!)*
3. ត្រូវប្រើ `1x1` Projection Shortcut នៅពេល៖ **(១) `stride != 1`** (ទំហំ Spatial $H, W$ ផ្លាស់ប្តូរ) ឬ **(២) `in_ch != out_ch`** (ចំនួន Channels ផ្លាស់ប្តូរ)។
4. កំណែទម្រង់របស់ **ConvNeXt** ពី Vision Transformers៖ (១) **Patchify Stem ($4 \times 4$, `stride=4`)**, (២) **Large Kernel $7 \times 7$ Depthwise Conv**, (៣) **Inverted Bottleneck ($4\times$)**, (៤) ជំនួស `BatchNorm` ដោយ **`LayerNorm`** និង `ReLU` ដោយ **`GELU`**, និង (៥) កាត់បន្ថយចំនួន Norms/Activations មកសល់តែ $1$ ក្នុង $1$ Block។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (ResNet Shape Mismatch)៖** ដោយសារ `conv1` មាន `stride=2` និងប្តូរ Channels ពី `64 -> 128`, តង់ស័រ `out` មានទ្រង់ទ្រាយ `(4, 128, 16, 16)` ខុសពី `x` `(4, 64, 32, 32)`។ **កូដកែសម្រួល៖**
   ```python
   self.shortcut = nn.Sequential(
       nn.Conv2d(64, 128, kernel_size=1, stride=2, bias=False),
       nn.BatchNorm2d(128),
   )
   # ក្នុង forward(): return self.relu(out + self.shortcut(x))
   ```
2. **ករណីទី ២ (Depthwise `groups` Error)៖** `groups` ត្រូវតែចែកដាច់ទាំង `in_channels` និង `out_channels`។ ក្នុង **Depthwise Convolution** ត្រូវកំណត់ `in_channels = out_channels = groups = 32` (`nn.Conv2d(32, 32, kernel_size=3, padding=1, groups=32, bias=False)`) រួចទើបប្តូរ Channels ពី `32 -> 64` នៅក្នុងស្រទាប់ **Pointwise $1 \times 1$ Convolution** (`nn.Conv2d(32, 64, kernel_size=1, bias=False)`)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import time
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ MobileNetV2 InvertedResidualBlock ---
class InvertedResidualBlock(nn.Module):
    """MobileNetV2 Inverted Residual: 1x1 Expand -> 3x3 DW -> 1x1 Linear Project (No ReLU6 at end!)."""

    def __init__(self, in_ch: int, out_ch: int, stride: int = 1, expand_ratio: int = 6) -> None:
        super().__init__()
        self.use_residual = (stride == 1 and in_ch == out_ch)
        hidden_ch = in_ch * expand_ratio

        self.conv = nn.Sequential(
            # 1. Expand (1x1)
            nn.Conv2d(in_ch, hidden_ch, kernel_size=1, bias=False),
            nn.BatchNorm2d(hidden_ch),
            nn.ReLU6(inplace=True),
            # 2. Depthwise (3x3)
            nn.Conv2d(hidden_ch, hidden_ch, kernel_size=3, stride=stride, padding=1, groups=hidden_ch, bias=False),
            nn.BatchNorm2d(hidden_ch),
            nn.ReLU6(inplace=True),
            # 3. Linear Bottleneck Project (1x1, គ្មាន Activation!)
            nn.Conv2d(hidden_ch, out_ch, kernel_size=1, bias=False),
            nn.BatchNorm2d(out_ch),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        out = self.conv(x)
        return (x + out) if self.use_residual else out

x_m = torch.randn(4, 32, 28, 28)
inv_same = InvertedResidualBlock(32, 32, stride=1, expand_ratio=6)
inv_down = InvertedResidualBlock(32, 64, stride=2, expand_ratio=6)

print("=== Lab 1: MobileNetV2 InvertedResidualBlock ===")
print(f"Stride=1 (32->32, Residual=True)  -> Out: {tuple(inv_same(x_m).shape)} | Params: {sum(p.numel() for p in inv_same.parameters()):,}")
print(f"Stride=2 (32->64, Residual=False) -> Out: {tuple(inv_down(x_m).shape)} | Params: {sum(p.numel() for p in inv_down.parameters()):,}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Parameter & Inference Speed Benchmark (128 -> 128 Channels) ---
x_bench = torch.randn(16, 128, 28, 28)
blocks = {
    "ResNetBasicBlock (3x3x2)": ResNetBasicBlock(128, 128),
    "MobileNet DW-Sep (3x3)  ": DepthwiseSeparableConv(128, 128),
    "ConvNeXt Block   (7x7DW)": ConvNeXtBlock(dim=128),
}

print("=== Lab 2: Forward Pass Benchmark (Input: (16, 128, 28, 28), Avg of 20 runs) ===")
for name, blk in blocks.items():
    blk.eval()
    n_p = sum(p.numel() for p in blk.parameters())
    with torch.no_grad():
        _ = blk(x_bench)  # Warmup
        t0 = time.perf_counter()
        for _ in range(20):
            _ = blk(x_bench)
        avg_ms = (time.perf_counter() - t0) * 1000 / 20
    print(f"  {name} | Params: {n_p:7,} | Avg Inference: {avg_ms:6.2f} ms")
```