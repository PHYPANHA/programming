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

### មេរៀនទី ១១.៣៖ Transfer Learning, Fine-Tuning, Data Augmentation និងបច្ចេកទេស Computer Vision កម្រិតផលិតកម្ម

*(Transfer Learning, Fine-Tuning, Data Augmentation — MixUp/CutMix, and Grad-CAM Explainability)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch**, `torchvision` (with safe offline fallback), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីគោលការណ៍នៃ Transfer Learning និង Domain Alignment Matrix** (ទំហំទិន្នន័យគោលដៅ Target Dataset Size ធៀបនឹងភាពស្រដៀងគ្នានៃ Domain ជាមួយ ImageNet) និងជ្រើសរើសយុទ្ធសាស្ត្រ **Feature Extraction** ឬ **End-to-End / Differential Fine-Tuning** បានត្រឹមត្រូវ។
2. **អនុវត្តបច្ចេកទេស Data Augmentation** ទាំងបែប Spatial/Photometric (`RandomHorizontalFlip`, `RandomResizedCrop`, `ColorJitter`, `RandomErasing`) និងបែប **MixUp** ($\tilde{\mathbf{x}} = \lambda \mathbf{x}_i + (1 - \lambda)\mathbf{x}_j$) ព្រមទាំង **CutMix** ដើម្បីកាត់បន្ថយ Overfitting និងបង្កើន Robustness។
3. **ពន្យល់ពីគណិតវិទ្យានៃ Grad-CAM (Gradient-weighted Class Activation Mapping)** ($\alpha_k^c = \frac{1}{Z}\sum_{i,j}\frac{\partial Y^c}{\partial A_{i,j}^k}$, $L_{\text{Grad-CAM}}^c = \text{ReLU}\!\left(\sum_k \alpha_k^c A^k\right)$) ដើម្បីមើលឃើញតំបន់លើរូបភាពដែល CNN ប្រើសម្រាប់ធ្វើការសម្រេចចិត្ត។
4. **សរសេរកូដ PyTorch កម្រិតផលិតកម្ម** សម្រាប់ប្តូរ Classification Head, ប្រើ **Differential Learning Rates** (Backbone LR តូចជាង Head LR $10\times$–$100\times$), គណនា **MixUp / CutMix Loss** និងបង្កើត **Grad-CAM Heatmap** ដោយប្រើ PyTorch Hooks។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ១១.១ និង ១១.២ យើងបានសិក្សាពីប្រមាណវិធី Convolution និងស្ថាបត្យកម្ម CNN (ResNet, MobileNet, ConvNeXt)។ នៅក្នុងការអនុវត្តជាក់ស្តែង យើងកម្រមានរូបភាពរាប់លានសន្លឹក និងកម្រមាន GPU Cluster រាប់សិបគ្រឿងដើម្បីហ្វឹកហាត់ម៉ូដែល **ពីសូន្យ (From Scratch)** ណាស់។ **Transfer Learning** អនុញ្ញាតឱ្យយើងខ្ចីចំណេះដឹងមូលដ្ឋាននៃបណ្តាញ CNN ដែលបានហ្វឹកហាត់រួចលើសំណុំទិន្នន័យធំដូចជា **ImageNet** (រូបភាពជាង $1.2$ លានសន្លឹកក្នុង $1,000$ ថ្នាក់) មកដោះស្រាយបញ្ហាជាក់លាក់របស់យើងដោយប្រើទិន្នន័យតិចជាង និងពេលវេលាលឿនជាងរាប់សិបដង។

---

### ២.១ Transfer Learning, Feature Extraction និង Fine-Tuning

នៅក្នុងបណ្តាញ CNN ជ្រៅមួយ៖
* **ស្រទាប់ដំបូងៗ (Early Layers):** រៀនលក្ខណៈទូទៅបំផុត (គែម Edge, ពណ៌, វាយនភាព Texture) ដែលមានប្រយោជន៍សម្រាប់ **គ្រប់រូបភាពទាំងអស់**។
* **ស្រទាប់កណ្តាល (Middle Layers):** រៀនផ្នែករចនាសម្ព័ន្ធ (Parts / Motifs)។
* **ស្រទាប់ជ្រៅចុងក្រោយ (Late Layers & Classifier Head):** រៀនលក្ខណៈជាក់លាក់តាមថ្នាក់នៃសំណុំទិន្នន័យដើម (ឧ. ពូជឆ្កែ ឬរថយន្តក្នុង ImageNet)។

#### យុទ្ធសាស្ត្រ ៣ នៃការប្រើ Pretrained Models

1. **Frozen Backbone / Feature Extraction:** កកទម្ងន់ Backbone ទាំងមូល (`param.requires_grad = False`) ហើយហ្វឹកហាត់តែ **Linear Classifier Head** ថ្មីប៉ុណ្ណោះ។
   * *សមស្របពេល៖* ទិន្នន័យ Target **តិច** ហើយ Domain **ស្រដៀងនឹង ImageNet** (ឬត្រូវការហ្វឹកហាត់លឿនបំផុត / សន្សំ VRAM)។
2. **Full / Partial Fine-Tuning:** ដោះសោ (`requires_grad = True`) ស្រទាប់ Backbone ទាំងអស់ ឬស្រទាប់ផ្នែកខាងលើ/ចុងក្រោយ រួចហ្វឹកហាត់បន្តជាមួយ **Learning Rate តូច** (ឧ. `1e-4` ឬ `5e-5`) ដើម្បីកុំឱ្យបំផ្លាញទម្ងន់ដើម (**Catastrophic Forgetting**)។
3. **Differential Learning Rates (ស្តង់ដារឧស្សាហកម្មល្អបំផុត!):** ប្រើ Learning Rate **ធំជាង** សម្រាប់ Head ថ្មី (ឧ. `1e-3`) និង Learning Rate **តូចជាង $10\times$–$50\times$** សម្រាប់ Pretrained Backbone (ឧ. `1e-4` ឬ `3e-5`) ដើម្បីឱ្យ Head រៀនលឿន ខណៈ Backbone កែសម្រួលដោយប្រុងប្រយ័ត្ន។

#### ម៉ាទ្រីសសម្រេចចិត្តតាមទំហំទិន្នន័យ និងភាពស្រដៀងគ្នានៃ Domain

| ទំហំ Target Dataset | Domain ដូច/ជិត ImageNet | Domain ខុសឆ្ងាយ (ឧ. X-Ray, Satellite, Thermal) |
| :--- | :--- | :--- |
| **តិច (Small, ឧ. $< 2\text{K}$)** | Freeze Backbone + Train Linear Head (ឬ Regularized Head) | ប្រយ័ត្ន Overfit: Freeze Early Layers, Fine-tune Late Layers តិចៗ + Strong Augmentation |
| **ធំ (Large, ឧ. $> 20\text{K}$)** | Fine-tune ទាំងមូល (Differential LR + Cosine Schedule) | Fine-tune ទាំងមូល (ឬ Train ពីសូន្យបើទិន្នន័យធំមហាសាល និងខុសគ្នាខ្លាំង) |

*(ចំណាំអំពី `BatchNorm2d` ពេល Fine-Tuning ជាមួយ Batch Size តូច៖ បើ Batch Size តូចខ្លាំង ស្ថិតិ Batch នៃ `BatchNorm2d` អាចរង្គើ — ជួនកាលគេរក្សា `bn.eval()` ដើម្បីប្រើ Running Stats ដែលមានស្ថិរភាព)*។

---

### ២.២ Data Augmentation ទំនើប៖ Spatial/Photometric, MixUp និង CutMix

**Data Augmentation** ពង្រីកភាពចម្រុះនៃទិន្នន័យហ្វឹកហាត់ដោយមិនបាច់ថតរូបបន្ថែម ជួយកាត់បន្ថយ Overfitting និងបង្កើន Generalization។ *(ចំណាំ៖ អនុវត្ត Augmentation **តែលើ Training Set** ប៉ុណ្ណោះ — ហាមប្រើលើ Validation/Test Set!)*

#### ១. Spatial & Photometric Augmentations
* **Spatial:** `RandomHorizontalFlip`, `RandomResizedCrop` (Scale & Crop), `RandomRotation` *(ប្រយ័ត្ន Horizontal Flip លើអក្សរ/លេខ ឬទិសដៅឆ្វេង-ស្តាំដែលមានន័យដាច់ខាត!)*។
* **Photometric:** `ColorJitter` (Brightness, Contrast, Saturation, Hue), `RandomGrayscale`, `RandomErasing` (Cutout — លុបប្រអប់ភីកសែលចៃដន្យ $1$ ដើម្បីបង្ខំឱ្យម៉ូដែលមើលគ្រប់ផ្នែកនៃវត្ថុ មិនពឹងតែលើភ្នែកឆ្មាតែមួយកន្លែង)។

#### ២. MixUp (Zhang et al., 2017)
បង្កើតគំរូសំយោគថ្មីដោយ **លាយបញ្ចូលគ្នាតាមលីនែអ៊ែរ (Convex Combination)** រវាងរូបភាពពីរ $(\mathbf{x}_i, \mathbf{y}_i)$ និង $(\mathbf{x}_j, \mathbf{y}_j)$ ដោយប្រើ $\lambda \sim \text{Beta}(\alpha, \alpha)$ (ឧ. $\alpha = 0.2$–$0.4$):

$$\tilde{\mathbf{x}} = \lambda \mathbf{x}_i + (1 - \lambda)\mathbf{x}_j, \qquad \tilde{\mathbf{y}} = \lambda \mathbf{y}_i + (1 - \lambda)\mathbf{y}_j$$

โดย Loss សម្រាប់ One-Hot / Soft Targets $\mathbf{y}_i, \mathbf{y}_j$ គឺ៖

$$\mathcal{L}_{\text{MixUp}} = \lambda \, \mathcal{L}(\hat{\mathbf{y}}, \mathbf{y}_i) + (1 - \lambda) \, \mathcal{L}(\hat{\mathbf{y}}, \mathbf{y}_j)$$

* **គុណសម្បត្តិ៖** ធ្វើឱ្យ Decision Boundary រលូនជាងមុន, កាត់បន្ថយ Overconfidence និងបង្កើនភាពធន់នឹង Adversarial / Label Noise។

#### ៣. CutMix (Yun et al., 2019)
ជំនួសឱ្យការលាយភីកសែលច្របូកច្របល់ដូច MixUp, **CutMix** **កាត់បំណែកចតុកោណកែង** នៃរូបភាព $\mathbf{x}_j$ មក **បិទពីលើ (Paste)** លើរូបភាព $\mathbf{x}_i$ ដោយផ្ទៃក្រឡាបំណែកកំណត់សមាមាត្រស្លាក $\lambda = 1 - \frac{W_{\text{box}} H_{\text{box}}}{W H}$ (ឬ $\lambda \sim \text{Beta}(\alpha, \alpha)$):

$$\tilde{\mathbf{x}} = \mathbf{M} \odot \mathbf{x}_i + (\mathbf{1} - \mathbf{M}) \odot \mathbf{x}_j, \qquad \tilde{\mathbf{y}} = \lambda \mathbf{y}_i + (1 - \lambda)\mathbf{y}_j$$

* **គុណសម្បត្តិ៖** គ្មានបញ្ហាភីកសែលស្រពិចស្រពិល/មិនធម្មជាតិដូច MixUp និងបង្ខំឱ្យ CNN រៀន **Localization** បានល្អជាងមុន (ព្រោះវត្ថុ $2$ អាចបង្ហាញខ្លួនក្នុងរូបភាពតែមួយ)។

---

### ២.៣ Grad-CAM (Gradient-weighted Class Activation Mapping — Selvaraju et al., 2017)

**Grad-CAM** គឺជាបច្ចេកទេស Explainable AI សម្រាប់ CNNs ដែលបង្កើត **Heatmap** បង្ហាញថាភីកសែលតំបន់ណាខ្លះលើរូបភាពដែលធ្វើឱ្យម៉ូដែលសម្រេចចិត្តទស្សន៍ទាយថ្នាក់ $c$ (ឧ. ពិនិត្យមើលថា CNN មើលមុខសត្វ ឬបែរជាទៅមើលស្មៅ/ផ្ទៃខាងក្រោយវិញ — **Clever Hans / Spurious Correlation Check**!)។

#### រូបមន្តគណិតវិទ្យានៃ Grad-CAM

តាង $A^k \in \mathbb{R}^{H' \times W'}$ ជា **Feature Map ទី $k$** នៃស្រទាប់ Convolution ចុងក្រោយ (ដែលរក្សាព័ត៌មាន Spatial $2\text{D}$ ល្អបំផុតមុន Global Average Pooling) និងតាង $Y^c$ ជា **Raw Logit (មុន Softmax)** នៃថ្នាក់គោលដៅ $c$:

1. **គណនាទម្ងន់សារៈសំខាន់ $\alpha_k^c$ នៃ Feature Map ទី $k$ សម្រាប់ថ្នាក់ $c$** (តាម Global Average Pooling នៃ Gradients):
   $$\alpha_k^c = \frac{1}{Z} \sum_{i=1}^{H'} \sum_{j=1}^{W'} \frac{\partial Y^c}{\partial A_{i,j}^k}, \qquad Z = H' \times W'$$
2. **ផ្សំ Feature Maps តាមទម្ងន់ $\alpha_k^c$ រួចដាក់ `ReLU`** (យកតែឥទ្ធិពល **វិជ្ជមាន** ដែលជំរុញថ្នាក់ $c$ ពិតប្រាកដ!):
   $$L_{\text{Grad-CAM}}^c = \text{ReLU}\!\left( \sum_{k} \alpha_k^c \, A^k \right)$$
3. ពង្រីកទំហំ $L_{\text{Grad-CAM}}^c$ ពី $(H', W')$ ត្រឡប់ទៅទំហំរូបភាពដើម $(H, W)$ (ដោយ Bilinear Interpolation) និងធ្វើ Normalization ទៅ $[0, 1]$ ដើម្បីត្រួតពីលើរូបភាពដើម។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ Transfer Learning ជាមួយ Differential Learning Rates (`torchvision` + Safe Offline Fallback)

```python
import torch
import torch.nn as nn
from torch.utils.data import DataLoader, TensorDataset

def build_transfer_resnet18(num_classes: int = 5, freeze_backbone: bool = False):
    """ផ្ទុក ResNet-18 Pretrained (បើមានអ៊ីនធឺណិត/Cache) ឬប្រើ Fallback Backbone បើគ្មានបណ្តាញ។"""
    try:
        from torchvision.models import ResNet18_Weights, resnet18
        try:
            model = resnet18(weights=ResNet18_Weights.DEFAULT)
        except Exception:
            model = resnet18(weights=None)
        in_feats = model.fc.in_features
        model.fc = nn.Linear(in_feats, num_classes)
        backbone_params = [p for n, p in model.named_parameters() if not n.startswith("fc.")]
        head_params = list(model.fc.parameters())
    except ImportError:
        class FallbackCNN(nn.Module):
            def __init__(self) -> None:
                super().__init__()
                self.features = nn.Sequential(
                    nn.Conv2d(3, 32, kernel_size=3, padding=1, bias=False),
                    nn.BatchNorm2d(32),
                    nn.ReLU(inplace=True),
                    nn.AdaptiveAvgPool2d((1, 1)),
                    nn.Flatten(),
                )
                self.fc = nn.Linear(32, num_classes)

            def forward(self, x: torch.Tensor) -> torch.Tensor:
                return self.fc(self.features(x))

        model = FallbackCNN()
        backbone_params = list(model.features.parameters())
        head_params = list(model.fc.parameters())

    if freeze_backbone:
        for p in backbone_params:
            p.requires_grad = False

    return model, backbone_params, head_params

torch.manual_seed(42)
tl_model, bb_params, hd_params = build_transfer_resnet18(num_classes=4, freeze_backbone=False)

# Differential Learning Rates: Backbone LR តូចជាង Head LR 10 ដង (ការពារ Catastrophic Forgetting)
optimizer = torch.optim.AdamW(
    [
        {"params": [p for p in bb_params if p.requires_grad], "lr": 1e-4, "weight_decay": 1e-2},
        {"params": hd_params, "lr": 1e-3, "weight_decay": 1e-2},
    ]
)
criterion = nn.CrossEntropyLoss()

X_demo = torch.randn(16, 3, 64, 64)
y_demo = torch.randint(0, 4, (16,))
loader = DataLoader(TensorDataset(X_demo, y_demo), batch_size=8, shuffle=True)

tl_model.train()
for ep in range(1, 4):
    ep_loss = 0.0
    for xb, yb in loader:
        optimizer.zero_grad(set_to_none=True)
        loss = criterion(tl_model(xb), yb)
        loss.backward()
        optimizer.step()
        ep_loss += loss.item()
    print(f"Transfer Learning Epoch {ep}/3 | Avg Loss: {ep_loss / len(loader):.4f}")
```

---

### ៣.២ MixUp និង CutMix ពីសូន្យក្នុង PyTorch + Soft-Target Cross-Entropy Loss

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

def mixup_batch(
    x: torch.Tensor, y_onehot: torch.Tensor, alpha: float = 0.4
) -> tuple[torch.Tensor, torch.Tensor, float]:
    """អនុវត្ត MixUp លើ Batch រូបភាព (B, C, H, W) និង Soft/One-Hot Labels (B, num_classes)។"""
    lam = float(torch.distributions.Beta(alpha, alpha).sample().item()) if alpha > 0 else 1.0
    perm = torch.randperm(x.size(0), device=x.device)
    x_mixed = lam * x + (1.0 - lam) * x[perm]
    y_mixed = lam * y_onehot + (1.0 - lam) * y_onehot[perm]
    return x_mixed, y_mixed, lam

def cutmix_batch(
    x: torch.Tensor, y_onehot: torch.Tensor, alpha: float = 1.0
) -> tuple[torch.Tensor, torch.Tensor, float]:
    """អនុវត្ត CutMix ដោយកាត់បំណែកចតុកោណកែងពី x[perm] បិទលើ x និងកែតម្រូវ lam តាមផ្ទៃក្រឡាពិត។"""
    lam = float(torch.distributions.Beta(alpha, alpha).sample().item()) if alpha > 0 else 1.0
    B, _, H, W = x.size()
    perm = torch.randperm(B, device=x.device)

    # គណនាទំហំប្រអប់កាត់តាម sqrt(1 - lam)
    cut_ratio = (1.0 - lam) ** 0.5
    cut_w = max(1, int(W * cut_ratio))
    cut_h = max(1, int(H * cut_ratio))

    cx = int(torch.randint(0, W, (1,), device=x.device).item())
    cy = int(torch.randint(0, H, (1,), device=x.device).item())

    x1 = max(0, cx - cut_w // 2)
    y1 = max(0, cy - cut_h // 2)
    x2 = min(W, cx + cut_w // 2)
    y2 = min(H, cy + cut_h // 2)

    x_cutmixed = x.clone()
    x_cutmixed[:, :, y1:y2, x1:x2] = x[perm, :, y1:y2, x1:x2]

    # កែតម្រូវ lam ឱ្យត្រូវនឹងផ្ទៃក្រឡាដែលបានប្តូរពិតប្រាកដ
    actual_box_area = max(0, x2 - x1) * max(0, y2 - y1)
    lam_exact = 1.0 - (actual_box_area / float(H * W))
    y_mixed = lam_exact * y_onehot + (1.0 - lam_exact) * y_onehot[perm]
    return x_cutmixed, y_mixed, lam_exact

def soft_target_cross_entropy(logits: torch.Tensor, soft_targets: torch.Tensor) -> torch.Tensor:
    """Cross-Entropy Loss សម្រាប់ Soft Targets (MixUp / CutMix / Label Smoothing)។"""
    log_probs = F.log_softmax(logits, dim=-1)
    return -(soft_targets * log_probs).sum(dim=-1).mean()

torch.manual_seed(42)
imgs = torch.randn(4, 3, 16, 16)
labels_int = torch.tensor([0, 1, 2, 3])
labels_oh = F.one_hot(labels_int, num_classes=4).float()

x_mix, y_mix, lam_m = mixup_batch(imgs, labels_oh, alpha=0.4)
x_cut, y_cut, lam_c = cutmix_batch(imgs, labels_oh, alpha=1.0)
dummy_logits = torch.randn(4, 4, requires_grad=True)
loss_m = soft_target_cross_entropy(dummy_logits, y_mix)

print("=== MixUp & CutMix Verification ===")
print(f"MixUp  (lam={lam_m:.3f}) -> Out Shape: {tuple(x_mix.shape)} | Mixed Target[0]: {y_mix[0].round(decimals=2).tolist()}")
print(f"CutMix (lam={lam_c:.3f}) -> Out Shape: {tuple(x_cut.shape)} | Mixed Target[0]: {y_cut[0].round(decimals=2).tolist()}")
print(f"Soft-Target CE Loss -> {loss_m.item():.4f}")
```

---

### ៣.៣ ការសរសេរ Grad-CAM ពីសូន្យដោយប្រើ PyTorch Forward & Backward Hooks

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

class GradCAM:
    """គណនា Grad-CAM Spatial Heatmap (H, W) សម្រាប់ CNN Target Layer ណាមួយ។"""

    def __init__(self, model: nn.Module, target_conv_layer: nn.Module) -> None:
        self.model = model
        self.target_layer = target_conv_layer
        self._activations: torch.Tensor | None = None
        self._gradients: torch.Tensor | None = None

        self._fwd_handle = self.target_layer.register_forward_hook(self._save_activation)
        self._bwd_handle = self.target_layer.register_full_backward_hook(self._save_gradient)

    def _save_activation(self, module: nn.Module, inputs: tuple, output: torch.Tensor) -> None:
        self._activations = output.detach()

    def _save_gradient(self, module: nn.Module, grad_input: tuple, grad_output: tuple) -> None:
        if grad_output[0] is not None:
            self._gradients = grad_output[0].detach()

    def generate(self, input_tensor: torch.Tensor, target_class: int | None = None) -> torch.Tensor:
        """ត្រឡប់ Heatmap ទ្រង់ទ្រាយ (H_in, W_in) ក្នុងចន្លោះ [0.0, 1.0] សម្រាប់រូបភាព ១ សន្លឹក។"""
        self.model.eval()
        self.model.zero_grad(set_to_none=True)

        logits = self.model(input_tensor)
        if target_class is None:
            target_class = int(logits.argmax(dim=-1)[0].item())

        score = logits[0, target_class]
        score.backward()

        assert self._activations is not None and self._gradients is not None
        # alpha_k^c = mean_{i, j} (dY^c / dA^k_{i,j}) -> Shape: (1, C, 1, 1)
        weights = self._gradients.mean(dim=(2, 3), keepdim=True)
        # Weighted sum over channels + ReLU -> Shape: (1, 1, H', W')
        cam = F.relu((weights * self._activations).sum(dim=1, keepdim=True))

        # Upsample ទៅទំហំរូបភាពដើម (H_in, W_in) និង Normalize [0, 1]
        _, _, h_in, w_in = input_tensor.shape
        cam_upsampled = F.interpolate(cam, size=(h_in, w_in), mode="bilinear", align_corners=False)
        cam_2d = cam_upsampled.squeeze(0).squeeze(0)
        cam_min, cam_max = cam_2d.min(), cam_2d.max()
        if (cam_max - cam_min) > 1e-8:
            cam_2d = (cam_2d - cam_min) / (cam_max - cam_min)
        else:
            cam_2d = torch.zeros_like(cam_2d)
        return cam_2d

    def close(self) -> None:
        self._fwd_handle.remove()
        self._bwd_handle.remove()

torch.manual_seed(42)
last_conv = nn.Conv2d(16, 32, kernel_size=3, padding=1)
demo_cnn = nn.Sequential(
    nn.Conv2d(3, 16, kernel_size=3, padding=1),
    nn.ReLU(),
    last_conv,
    nn.ReLU(),
    nn.AdaptiveAvgPool2d((1, 1)),
    nn.Flatten(),
    nn.Linear(32, 5),
)

sample_img = torch.randn(1, 3, 24, 24)
cam_engine = GradCAM(demo_cnn, last_conv)
heatmap = cam_engine.generate(sample_img, target_class=2)
cam_engine.close()

print("=== Grad-CAM Heatmap Verification ===")
print(f"Heatmap Shape: {tuple(heatmap.shape)} | Min: {heatmap.min().item():.4f} | Max: {heatmap.max().item():.4f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Transfer Learning** ប្រើ Pretrained Backbone (ដូចជា ResNet / MobileNet / ConvNeXt) ហើយជ្រើសរើស **Freeze Backbone** (ពេលទិន្នន័យតិច ឬ Domain ជិតគ្នា) ឬ **Differential Learning Rates** (Backbone LR តូចជាង Head LR $10\times$–$50\times$ ដើម្បីការពារ Catastrophic Forgetting)។
* **Data Augmentation** (អនុវត្ត **តែលើ Training Set**): **MixUp** លាយរូបភាព និង Labels តាម $\lambda \sim \text{Beta}(\alpha, \alpha)$; **CutMix** បិទបំណែករូបភាពចតុកោណកែងជំនួសគ្នា និងកែតម្រូវ $\lambda$ តាមផ្ទៃក្រឡា។
* **Grad-CAM** គណនាទម្ងន់ $\alpha_k^c$ ពីមធ្យមភាគក្រាដ្យង់នៃ Feature Map ចុងក្រោយ ផ្សំជាមួយ `ReLU` ដើម្បីបង្ហាញតំបន់សំខាន់លើរូបភាពដែលជំរុញការសម្រេចចិត្តរបស់ CNN។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីបញ្ហា **Catastrophic Forgetting** នៅពេល Fine-Tuning Pretrained CNN។ ហេតុអ្វីបានជាការប្រើ **Differential Learning Rates** (ឧ. `backbone_lr = 1e-4`, `head_lr = 1e-3`) ជួយការពារបញ្ហានេះបានល្អជាងការប្រើ Learning Rate ធំស្មើគ្នាទាំងអស់ (`1e-2`)?
2. ប្រៀបធៀប **MixUp** និង **CutMix**៖ តើទាំងពីរខុសគ្នាដូចម្តេចលើការកែប្រែភីកសែលនៃរូបភាព និងការកំណត់តម្លៃ $\lambda$ នៃស្លាកគោលដៅ?
3. ក្នុងរូបមន្ត **Grad-CAM** ($L_{\text{Grad-CAM}}^c = \text{ReLU}\!\left(\sum_k \alpha_k^c A^k\right)$) ហេតុអ្វីបានជាយើងត្រូវដាក់ **`ReLU`** នៅខាងក្រៅផលបូកទម្ងន់នៃ Feature Maps?
4. ហេតុអ្វីបានជា **Data Augmentation** (ដូចជា `RandomHorizontalFlip`, `ColorJitter`, `MixUp`, `CutMix`) **ត្រូវតែអនុវត្តលើ Training Set ប៉ុណ្ណោះ** មិនត្រូវអនុវត្តលើ Validation ឬ Test Set?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`RuntimeError: element 0 of tensors does not require grad` ពេលហៅ `GradCAM.generate()` ក្រោម `torch.no_grad()`!)៖** និស្សិតម្នាក់រុំការហៅ `cam_engine.generate(img)` នៅខាងក្នុងប្លុក `with torch.no_grad():` ធ្វើឱ្យ `score.backward()` គាំងភ្លាមៗ!

* **សំណួរ៖** ហេតុអ្វីបានជា `GradCAM.generate()` មិនអាចដំណើរការក្រោម `torch.no_grad()` បាន? ចូរកែសម្រួលកូដឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (Horizontal Flip ធ្វើឱ្យខូចស្លាកក្នុង Traffic Sign Classification ឬ Digit Recognition!)៖** និស្សិតម្នាក់បង្កើតម៉ូដែលសម្គាល់សញ្ញាចរាចរណ៍ (ឧ. ផ្លាកសញ្ញាបត់ឆ្វេង `Turn Left` vs បត់ស្តាំ `Turn Right`) ដោយបន្ថែម `RandomHorizontalFlip(p=0.5)` លើរូបភាពទាំងអស់ដោយ **មិនប្តូរស្លាក**។

* **សំណួរ៖** ហេតុអ្វីបានជា `RandomHorizontalFlip` បង្ក Label Noise ធ្ងន់ធ្ងរក្នុងករណីនេះ? តើគួរជ្រើសរើស Augmentations ណាដែលសមស្របជាងសម្រាប់សញ្ញាចរាចរណ៍?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ពង្រីក `GradCAM` ឱ្យគាំទ្រ Batch ឬរក Top-K Most Activated Channels)៖**
   * ប្រើថ្នាក់ `GradCAM` ពីផ្នែក ៣.៣ លើបណ្តាញ `demo_cnn` និង `sample_img` ទំហំ `(1, 3, 32, 32)`។
   * សរសេរកូដរក **Channel index ($k$)** ដែលមានទម្ងន់ $\alpha_k^c$ ខ្ពស់បំផុតសម្រាប់ `target_class = 1` រួចផ្ទៀងផ្ទាត់ថា `heatmap` មានទំហំ `(32, 32)` និងតម្លៃស្ថិតក្នុង `[0.0, 1.0]`។
2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់ MixUp Linear Interpolation លើ Loss)៖**
   * បង្កើត `x1`, `x2` ពីរសន្លឹកទំហំ `(1, 3, 16, 16)` និងស្លាក One-Hot `y1 = [1, 0]`, `y2 = [0, 1]`។
   * ផ្ទៀងផ្ទាត់ថា `soft_target_cross_entropy(logits, lam * y1 + (1 - lam) * y2)` ស្មើនឹង `lam * cross_entropy(logits, y1) + (1 - lam) * cross_entropy(logits, y2)` ដោយប្រើ `torch.isclose`។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Catastrophic Forgetting** កើតឡើងពេលទម្ងន់ Pretrained Backbone ត្រូវបានកែប្រែខ្លាំងពេក ធ្វើឱ្យបាត់បង់លក្ខណៈទូទៅដែលរៀនបានពីទិន្នន័យធំដើម។ ការប្រើ **Differential Learning Rates** (Backbone LR តូច `1e-4` ដើម្បីកែប្រែយឺតៗដោយរក្សា Feature Representations ដើម; Head LR ធំជាង `1e-3` ដើម្បីរៀន Classification Boundary ថ្មីបានលឿន) ជួយការពារបញ្ហានេះបានយ៉ាងមានប្រសិទ្ធភាព។
2. **MixUp** លាយរូបភាពទាំងមូលតាម $\tilde{\mathbf{x}} = \lambda\mathbf{x}_i + (1-\lambda)\mathbf{x}_j$ (រូបភាពត្រួតគ្នា) និងកំណត់ $\lambda \sim \text{Beta}(\alpha, \alpha)$។ **CutMix** កាត់ប្រអប់រូបភាព $\mathbf{x}_j$ មកបិទលើ $\mathbf{x}_i$ ដោយផ្ទាល់ (រក្សាភីកសែលច្បាស់គ្មានការលាយស្រពិច) ហើយកែតម្រូវ $\lambda$ តាមផ្ទៃក្រឡាពិតនៃប្រអប់ដែលបានប្តូរ។
3. `ReLU` រក្សាតែតម្លៃវិជ្ជមាន ($> 0$) ដែលតំណាងឱ្យតំបន់ដែលជួយ **ជំរុញ ( positively support )** ការទស្សន៍ទាយថ្នាក់ $c$ ពិតប្រាកដ (លុបចោលតំបន់អវិជ្ជមានដែលទាញទៅរកថ្នាក់ផ្សេង) ធ្វើឱ្យ Heatmap ច្បាស់និងងាយបកស្រាយ។
4. Validation/Test Set ត្រូវតំណាងឱ្យ **ទិន្នន័យពិតប្រាកដដែលមិនទាន់កែប្រែ** ដើម្បីវាស់សមត្ថភាព Generalization ដោយស្មោះត្រង់។ ការដាក់ Augmentation លើ Test Set បំភ្លៃលទ្ធផលវាយតម្លៃ និងបង្ក Data Leakage នៃយុទ្ធសាស្ត្រ Augmentation។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`torch.no_grad()` + `GradCAM`)៖** `GradCAM.generate()` ត្រូវហៅ `score.backward()` ដើម្បីគណនាក្រាដ្យង់ $\frac{\partial Y^c}{\partial A^k}$។ បើរុំក្នុង `torch.no_grad()`, PyTorch មិនកត់ត្រា Computational Graph ទេ ដូច្នេះ `.backward()` នឹងបរាជ័យ! **ដំណោះស្រាយ៖** ហៅ `cam_engine.generate(img)` **នៅក្រៅ** `torch.no_grad()` (ទុកឱ្យ `generate()` គ្រប់គ្រង `model.eval()` និង `score.backward()` ដោយខ្លួនឯង)។
2. **ករណីទី ២ (`RandomHorizontalFlip` លើ Directional Signs)៖** ការត្រឡប់រូបភាពផ្លាកសញ្ញា `"Turn Left"` ទៅខាងស្តាំ បង្កើតជារូបភាពដែលមានរូបរាងដូច `"Turn Right"` ប៉ុន្តែស្លាកនៅតែជា `"Turn Left"` (**Corrupted Labels / Label Noise**)។ **ដំណោះស្រាយ៖** លុប `RandomHorizontalFlip` ចេញ ហើយប្រើ `ColorJitter` (ពន្លឺ/ពណ៌), `RandomRotation` តូចៗ ($\pm 10^\circ$) ឬ `RandomAffine` ជំនួសវិញ។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Grad-CAM Top Channel & Heatmap Verification ---
torch.manual_seed(42)
conv_target = nn.Conv2d(16, 32, kernel_size=3, padding=1)
net_lab1 = nn.Sequential(
    nn.Conv2d(3, 16, kernel_size=3, padding=1),
    nn.ReLU(),
    conv_target,
    nn.ReLU(),
    nn.AdaptiveAvgPool2d((1, 1)),
    nn.Flatten(),
    nn.Linear(32, 4),
)

img_32 = torch.randn(1, 3, 32, 32)
gc = GradCAM(net_lab1, conv_target)
hm_32 = gc.generate(img_32, target_class=1)
top_ch = int(gc._gradients.mean(dim=(2, 3)).squeeze(0).argmax().item())
gc.close()

print("=== Lab 1: Grad-CAM on 32x32 Input ===")
print(f"Heatmap Shape: {tuple(hm_32.shape)} | Range: [{hm_32.min().item():.2f}, {hm_32.max().item():.2f}] | Top Channel: #{top_ch}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ MixUp Linearity of Soft-Target Cross-Entropy ---
torch.manual_seed(42)
lam = 0.65
y1_oh = torch.tensor([[1.0, 0.0]], dtype=torch.float32)
y2_oh = torch.tensor([[0.0, 1.0]], dtype=torch.float32)
logits_1 = torch.tensor([[2.1, -0.7]], dtype=torch.float32)

loss_combined = soft_target_cross_entropy(logits_1, lam * y1_oh + (1.0 - lam) * y2_oh)
loss_weighted_sum = lam * soft_target_cross_entropy(logits_1, y1_oh) + (1.0 - lam) * soft_target_cross_entropy(logits_1, y2_oh)

print("=== Lab 2: MixUp Loss Linearity Check ===")
print(f"Combined Loss : {loss_combined.item():.6f}")
print(f"Weighted Sum  : {loss_weighted_sum.item():.6f}")
print(f"Exact Match   : {torch.isclose(loss_combined, loss_weighted_sum).item()}")
```