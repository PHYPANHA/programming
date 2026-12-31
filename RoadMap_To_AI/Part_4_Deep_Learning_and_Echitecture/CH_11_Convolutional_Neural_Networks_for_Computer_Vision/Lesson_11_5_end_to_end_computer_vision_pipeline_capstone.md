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

### មេរៀនទី ១១.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១១៖ ការកសាង End-to-End Computer Vision Pipeline

*(Chapter 11 Capstone Lab: Building an End-to-End Computer Vision Pipeline with Two-Stage Fine-Tuning, MixUp/CutMix, Temperature Calibration, Grad-CAM Audit, and Production Inference)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៤.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`nn.Module`, `Dataset`, `DataLoader`, `F.interpolate`, Forward/Backward Hooks), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ១១ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម End-to-End Computer Vision Pipeline កម្រិតផលិតកម្ម** ដែលភ្ជាប់គ្រប់ដំណាក់កាលយ៉ាងរលូន៖ Leak-Free Data Splitting & Channel Normalization $\to$ Online Train-Only Spatial & MixUp/CutMix Augmentation $\to$ Two-Stage Differential Fine-Tuning $\to$ Post-Training Calibration & Grad-CAM Audit $\to$ Production Inference Wrapper។
2. **អនុវត្តយុទ្ធសាស្ត្រ Two-Stage Fine-Tuning** (**Stage 1: Linear Probing** ដោយកក Backbone + **Stage 2: Differential Learning Rates** ជាមួយ Cosine Annealing) ដើម្បីការពារបញ្ហា **Catastrophic Forgetting** នៅពេលដាក់បញ្ចូល Classification Head ថ្មី។
3. **ធ្វើសវនកម្មតម្លាភាព និងភាពទុកចិត្តនៃម៉ូដែល Vision (Model Governance)** ដោយប្រើ **Temperature Scaling** (កាត់បន្ថយ Overconfidence ដោយមិនប៉ះពាល់ Accuracy) និង **Grad-CAM Visual Sanity Check** ដើម្បីផ្ទៀងផ្ទាត់ថាម៉ូដែលផ្តោតលើវត្ថុគោលដៅពិតប្រាកដ មិនមែនផ្ទៃខាងក្រោយ (**Shortcut Learning / Clever Hans Effect**)។
4. **វេចខ្ចប់ Production Vision Artifact (`state_dict` + Normalization Stats + Temperature + Schema)** និងសរសេរ Inference Engine ដែលអាចទទួលរូបភាពឆៅ `(H, W, 3) uint8` **គ្រប់ទំហំ** ដោយគ្មាន Training–Serving Skew។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (CV System Architecture) — ១.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១១.១–១១.៤ យើងបានសិក្សាពីប្រមាណវិធី Convolution, ស្ថាបត្យកម្ម ResNet/MobileNet/ConvNeXt, Transfer Learning, Augmentation, Grad-CAM និង Object Detection/Segmentation/ViT។ នៅក្នុងគម្រោងបញ្ចប់ជំពូកទី ១១ នេះ យើងនឹងផ្គុំបច្ចេកទេសទាំងអស់នោះចូលជា **ប្រព័ន្ធត្រួតពិនិត្យគុណភាពផលិតផលរោងចក្រដោយស្វ័យប្រវត្តិ (Automated Visual Quality Inspection System)**។

---

### ២.១ ស្ថាបត្យកម្ម End-to-End Computer Vision Pipeline

```
  Raw Images (N, H, W, 3) uint8 + Labels y
                    │
        ┌───────────┼───────────┐
        ▼           ▼           ▼
   [Train 60%]  [Val 20%]  [Test 20% Locked]
        │           │           │
        ▼           │           │
  Compute Channel   │           │
  Mean & Std (3,1,1)│           │  ◄── គណនាតែលើ Train Set ប៉ុណ្ណោះ (គ្មាន Data Leakage!)
        │           │           │
        ▼           ▼           ▼
  [Train Loader]  [Val Loader] [Test Loader]
  • Spatial Flip  • Deterministic Resize & Normalize ONLY (គ្មាន Augmentation!)
  • CutMix/MixUp
        │
        ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ TWO-STAGE DIFFERENTIAL FINE-TUNING (IndustrialVisionNet)            │
  │  • Stage 1 (Linear Probing): Freeze Backbone, Train Head Only       │
  │  • Stage 2 (Differential LR): Unfreeze Backbone (lr_bb << lr_head)  │
  │             + CosineAnnealingLR + Best Val Checkpoint               │
  └──────────────────────────────────┬──────────────────────────────────┘
                                     ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ POST-TRAINING CALIBRATION & GOVERNANCE AUDIT                        │
  │  • Temperature Scaling (T*) on Val Logits (Minimize NLL / Brier)    │
  │  • Grad-CAM Spatial Sanity Check (Verify Object Focus vs Background)│
  └──────────────────────────────────┬──────────────────────────────────┘
                                     ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ PRODUCTION INFERENCE BUNDLE (vision_bundle.pt, weights_only=True)   │
  │  • HWC uint8 (Any Size) -> Resize -> Normalize -> Eval -> Softmax/T │
  └─────────────────────────────────────────────────────────────────────┘
```

---

### ២.២ យុទ្ធសាស្ត្រ Two-Stage Fine-Tuning និងការការពារ Shortcut Learning

1. **ហេតុអ្វីត្រូវប្រើ Two-Stage Fine-Tuning?**
   នៅពេលយើងភ្ជាប់ Classification Head ថ្មី (ដែលមានទម្ងន់ចៃដន្យ) ទៅលើ Pretrained Backbone ប្រសិនបើយើងហ្វឹកហាត់ទាំងមូលភ្លាមៗ ក្រាដ្យង់ធំៗខុសប្រក្រតីពី Head ថ្មីនៅប៉ុន្មាន Epochs ដំបូងនឹងហូរត្រឡប់ទៅបំផ្លាញតម្រង (Filters) ល្អៗរបស់ Backbone (**Catastrophic Forgetting**):
   * **Stage 1 — Linear Probing ($3$–$5$ Epochs):** កក Backbone (`requires_grad = False`) ហើយហ្វឹកហាត់តែ Head ថ្មីដោយប្រើ Learning Rate ធំល្មម ($\eta_{\text{head}} = 10^{-3}$) រហូតដល់ Head សម្របខ្លួនបានល្អ។
   * **Stage 2 — Differential Fine-Tuning:** ដោះសោ Backbone (`requires_grad = True`) ហើយហ្វឹកហាត់រួមគ្នាដោយប្រើ $\eta_{\text{backbone}} \ll \eta_{\text{head}}$ (ឧ. $10\times$ តូចជាង) ជាមួយ `CosineAnnealingLR`។
2. **Shortcut Learning (Clever Hans Effect) និង Grad-CAM Audit:**
   បណ្តាញ CNN មាននិន្នាការរៀនផ្លូវកាត់ងាយៗ (**Spurious Correlations**) ប្រសិនបើមានវត្តមានក្នុងទិន្នន័យ (ឧ. រូបភាព X-Ray អ្នកជំងឺធ្ងន់តែងថតដោយម៉ាស៊ីនចល័តដែលមានអក្សរ `"PORTABLE"` នៅជ្រុងលើ — CNN អាចរៀនអានតែអក្សរ `"PORTABLE"` ជំនួសឱ្យការមើលសួត!)។ ការពិនិត្យ **Grad-CAM Heatmap** លើសំណាក Validation/Test ជួយឱ្យវិស្វកររកឃើញ Shortcut Learning មុននឹងដាក់ម៉ូដែលចូល Production។

---

### ២.៣ Post-Training Temperature Scaling (Guo et al., 2017)

បណ្តាញ Deep CNNs ទំនើបជារឿយៗមានទំនុកចិត្តជ្រុល (**Overconfident** — ឧ. ទស្សន៍ទាយប្រូបាប៊ីលីតេ $99.5\%$ ទាំងដែលភាពត្រឹមត្រូវពិតមានត្រឹម $85\%$)។ **Temperature Scaling** គឺជាវិធីក្រិតប្រូបាប៊ីលីតេដ៏សាមញ្ញ និងមានប្រសិទ្ធភាពបំផុត ដោយបន្ថែមប៉ារ៉ាម៉ែត្រស្កាលែតែ **$1$ ខ្ទង់គត់ ($T > 0$)** ទៅលើ Raw Logits $\mathbf{z}$ ក្រោយពេលហ្វឹកហាត់ម៉ូដែលចប់៖

$$\hat{\mathbf{p}}_{\text{cal}} = \text{Softmax}\!\left(\frac{\mathbf{z}}{T}\right)$$

* $T$ ត្រូវបានរៀននៅលើ **Validation Set** ដោយបង្រួម **Negative Log-Likelihood (Cross-Entropy Loss)**។
* **លក្ខណៈពិសេសដ៏អស្ចារ្យ៖** ដោយសារ $T > 0$ ជាចំនួនវិជ្ជមាន ការចែក $\frac{z_k}{T}$ **មិនផ្លាស់ប្តូរលំដាប់ $\arg\max_k z_k$ ឡើយ** ដូច្នេះ **Accuracy នៃម៉ូដែលនៅរក្សាបាន $100\%$ ដូចដើម** ខណៈ **Log-Loss និង Brier Score ប្រសើរឡើងយ៉ាងច្បាស់**!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣ ម៉ោង

កូដខាងក្រោមជា **End-to-End Computer Vision Capstone System** ដែលដំណើរការបានរលូន ១០០% ដោយប្រើ PyTorch (ទាំងលើ CPU និង GPU ដោយគ្មានការទាញយកឯកសារពីអ៊ីនធឺណិត) លើសំណុំទិន្នន័យរូបភាពត្រួតពិនិត្យគុណភាពផលិតផល $3$ ថ្នាក់ (`0: Cross_Defect`, `1: Ring_Defect`, `2: Stripe_Defect`)។

### ៣.១ បង្កើតសំណុំទិន្នន័យរូបភាព & Leak-Free `VisionDataset` (Train-Only Augmentation)

```python
import copy
import random
import tempfile
from pathlib import Path
from typing import Any

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F
from sklearn.metrics import accuracy_score, classification_report, roc_auc_score
from sklearn.model_selection import train_test_split
from torch.utils.data import DataLoader, Dataset

def seed_everything(seed: int = 42) -> None:
    random.seed(seed)
    np.random.seed(seed)
    torch.manual_seed(seed)
    if torch.cuda.is_available():
        torch.cuda.manual_seed_all(seed)

# ១. បង្កើតសំណុំទិន្នន័យរូបភាពពណ៌ RGB ទំហំ (N, 48, 48, 3) uint8 + Ground-Truth Bounding Boxes
# ថ្នាក់ 0: Cross_Defect (សញ្ញាបូកពណ៌ក្រហម), ថ្នាក់ 1: Ring_Defect (រង្វង់ពណ៌បៃតង), ថ្នាក់ 2: Stripe_Defect (ឆ្នូតអង្កត់ទ្រូងពណ៌ខៀវ)
def generate_visual_inspection_dataset(
    n_samples: int = 540, img_size: int = 48, seed: int = 42
) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    rng = np.random.default_rng(seed)
    images = rng.normal(loc=115.0, scale=18.0, size=(n_samples, img_size, img_size, 3))
    labels = np.zeros(n_samples, dtype=np.int64)
    bboxes = np.zeros((n_samples, 4), dtype=np.int64)  # [x1, y1, x2, y2]

    yy, xx = np.meshgrid(np.arange(img_size), np.arange(img_size), indexing="ij")
    half = 7

    for i in range(n_samples):
        cls_id = i % 3
        labels[i] = cls_id
        # ដាក់ទីតាំងស្នាមខូចដោយចៃដន្យក្នុងរូបភាព (Translation Variation!)
        cx = int(rng.integers(11, img_size - 11))
        cy = int(rng.integers(11, img_size - 11))
        bboxes[i] = [cx - half, cy - half, cx + half, cy + half]

        in_box = (np.abs(xx - cx) <= half) & (np.abs(yy - cy) <= half)
        if cls_id == 0:
            # Cross (+) Pattern លើ Red Channel
            cross_mask = in_box & ((np.abs(xx - cx) <= 1) | (np.abs(yy - cy) <= 1))
            images[i, cross_mask, 0] += 110.0
            images[i, cross_mask, 1] -= 40.0
        elif cls_id == 1:
            # Ring (O) Pattern លើ Green Channel
            dist = np.sqrt((xx - cx) ** 2 + (yy - cy) ** 2)
            ring_mask = (dist >= 4.0) & (dist <= 6.8)
            images[i, ring_mask, 1] += 110.0
            images[i, ring_mask, 2] -= 40.0
        else:
            # Diagonal Stripe (\) Pattern លើ Blue Channel
            diag_mask = in_box & (np.abs((xx - cx) - (yy - cy)) <= 1)
            images[i, diag_mask, 2] += 115.0
            images[i, diag_mask, 0] -= 40.0

    images_uint8 = np.clip(images, 0, 255).astype(np.uint8)
    return images_uint8, labels, bboxes

# ២. Custom PyTorch VisionDataset (អនុវត្ត Spatial/Photometric Augmentation តែពេល is_train=True!)
class DefectVisionDataset(Dataset):
    def __init__(
        self,
        images_hwc: np.ndarray,
        labels: np.ndarray,
        mean: torch.Tensor,
        std: torch.Tensor,
        is_train: bool = False,
    ) -> None:
        self.images_hwc = images_hwc
        self.labels = torch.from_numpy(labels).long()
        self.mean = mean  # Shape: (3, 1, 1)
        self.std = std    # Shape: (3, 1, 1)
        self.is_train = is_train

    def __len__(self) -> int:
        return len(self.labels)

    def __getitem__(self, idx: int) -> tuple[torch.Tensor, torch.Tensor]:
        # HWC uint8 -> CHW float32 in [0.0, 1.0]
        img = torch.from_numpy(self.images_hwc[idx]).permute(2, 0, 1).float() / 255.0

        if self.is_train:
            # Online Spatial & Photometric Augmentation (តែលើ Training Set!)
            if torch.rand(1).item() < 0.5:
                img = torch.flip(img, dims=[2])  # Horizontal Flip
            if torch.rand(1).item() < 0.5:
                img = torch.flip(img, dims=[1])  # Vertical Flip
            brightness = 1.0 + (torch.rand(1).item() - 0.5) * 0.2
            img = torch.clamp(img * brightness + torch.randn_like(img) * 0.02, 0.0, 1.0)

        img_norm = (img - self.mean) / self.std
        return img_norm, self.labels[idx]

```

### ៣.២ ស្ថាបត្យកម្ម `IndustrialVisionNet` (ResNet + DW-Sep), CutMix/MixUp & Two-Stage Trainer

```python
class ResidualConvBlock(nn.Module):
    def __init__(self, channels: int) -> None:
        super().__init__()
        self.block = nn.Sequential(
            nn.Conv2d(channels, channels, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(channels),
            nn.ReLU(inplace=True),
            nn.Conv2d(channels, channels, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(channels),
        )
        self.relu = nn.ReLU(inplace=True)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.relu(x + self.block(x))

class DepthwiseSepDownsample(nn.Module):
    def __init__(self, in_ch: int, out_ch: int) -> None:
        super().__init__()
        self.net = nn.Sequential(
            nn.Conv2d(in_ch, in_ch, kernel_size=3, stride=2, padding=1, groups=in_ch, bias=False),
            nn.BatchNorm2d(in_ch),
            nn.ReLU(inplace=True),
            nn.Conv2d(in_ch, out_ch, kernel_size=1, bias=False),
            nn.BatchNorm2d(out_ch),
            nn.ReLU(inplace=True),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.net(x)

class IndustrialVisionNet(nn.Module):
    """ស្ថាបត្យកម្ម Vision CNN ផ្សំ ResNet + Depthwise Separable Conv + GAP + Grad-CAM Target Layer។"""

    def __init__(self, num_classes: int = 3, base_ch: int = 24) -> None:
        super().__init__()
        self.stem = nn.Sequential(
            nn.Conv2d(3, base_ch, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(base_ch),
            nn.ReLU(inplace=True),
        )
        self.stage1 = nn.Sequential(
            ResidualConvBlock(base_ch),
            DepthwiseSepDownsample(base_ch, base_ch * 2),  # 48x48 -> 24x24
        )
        self.stage2 = nn.Sequential(
            ResidualConvBlock(base_ch * 2),
            DepthwiseSepDownsample(base_ch * 2, base_ch * 4),  # 24x24 -> 12x12
        )
        # ស្រទាប់ Convolution ចុងក្រោយរក្សា Spatial Map (12x12) សម្រាប់ Grad-CAM!
        self.final_conv = nn.Sequential(
            nn.Conv2d(base_ch * 4, base_ch * 4, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(base_ch * 4),
            nn.ReLU(inplace=True),
        )
        self.gap = nn.AdaptiveAvgPool2d((1, 1))
        self.dropout = nn.Dropout(0.2)
        self.head = nn.Linear(base_ch * 4, num_classes)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        h = self.stem(x)
        h = self.stage1(h)
        h = self.stage2(h)
        h = self.final_conv(h)
        h = self.gap(h).flatten(1)
        return self.head(self.dropout(h))

def apply_batch_cutmix_or_mixup(
    x: torch.Tensor, y: torch.Tensor, num_classes: int = 3, prob: float = 0.5
) -> tuple[torch.Tensor, torch.Tensor]:
    """អនុវត្ត CutMix ឬ MixUp ដោយចៃដន្យលើ Training Mini-Batch (ត្រឡប់ Soft Targets)។"""
    y_oh = F.one_hot(y, num_classes=num_classes).float()
    if torch.rand(1).item() > prob:
        return x, y_oh

    B, _, H, W = x.size()
    perm = torch.randperm(B, device=x.device)
    lam = float(torch.distributions.Beta(0.4, 0.4).sample().item())

    if torch.rand(1).item() < 0.5:
        # MixUp
        x_aug = lam * x + (1.0 - lam) * x[perm]
        y_aug = lam * y_oh + (1.0 - lam) * y_oh[perm]
        return x_aug, y_aug
    else:
        # CutMix
        cut_ratio = (1.0 - lam) ** 0.5
        cw, ch = max(1, int(W * cut_ratio)), max(1, int(H * cut_ratio))
        cx, cy = int(torch.randint(0, W, (1,)).item()), int(torch.randint(0, H, (1,)).item())
        x1, y1 = max(0, cx - cw // 2), max(0, cy - ch // 2)
        x2, y2 = min(W, cx + cw // 2), min(H, cy + ch // 2)
        x_aug = x.clone()
        x_aug[:, :, y1:y2, x1:x2] = x[perm, :, y1:y2, x1:x2]
        lam_exact = 1.0 - ((x2 - x1) * (y2 - y1)) / float(H * W)
        y_aug = lam_exact * y_oh + (1.0 - lam_exact) * y_oh[perm]
        return x_aug, y_aug

def soft_ce_loss(logits: torch.Tensor, soft_targets: torch.Tensor) -> torch.Tensor:
    return -(soft_targets * F.log_softmax(logits, dim=-1)).sum(dim=-1).mean()

def train_two_stage_vision(
    model: IndustrialVisionNet,
    train_loader: DataLoader,
    val_loader: DataLoader,
    num_classes: int = 3,
    stage1_epochs: int = 5,
    stage2_epochs: int = 18,
) -> tuple[IndustrialVisionNet, dict[str, Any]]:
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    model = model.to(device)

    backbone_params = [p for n, p in model.named_parameters() if not n.startswith("head.")]
    head_params = list(model.head.parameters())

    best_val_acc = -1.0
    best_state = copy.deepcopy(model.state_dict())

    def evaluate_val() -> float:
        model.eval()
        correct, total = 0, 0
        with torch.no_grad():
            for xb, yb in val_loader:
                preds = model(xb.to(device)).argmax(dim=-1).cpu()
                correct += int((preds == yb).sum().item())
                total += len(yb)
        return correct / total

    # --- STAGE 1: Linear Probing (Freeze Backbone, Train Head Only) ---
    for p in backbone_params:
        p.requires_grad = False
    opt_s1 = torch.optim.AdamW(head_params, lr=5e-3, weight_decay=1e-2)

    for _ in range(stage1_epochs):
        model.train()
        for xb, yb in train_loader:
            xb, yb = xb.to(device), yb.to(device)
            opt_s1.zero_grad(set_to_none=True)
            loss = F.cross_entropy(model(xb), yb)
            loss.backward()
            opt_s1.step()

    # --- STAGE 2: Differential Fine-Tuning (Unfreeze All + CutMix/MixUp + Cosine Annealing) ---
    for p in backbone_params:
        p.requires_grad = True
    # Backbone LR តូចជាង Head LR (ក្នុង Pretrained ImageNet គួរប្រើ 1e-4 vs 1e-3; នៅទីនេះប្រើ 2e-3 vs 5e-3)
    opt_s2 = torch.optim.AdamW(
        [
            {"params": backbone_params, "lr": 2e-3, "weight_decay": 1e-2},
            {"params": head_params, "lr": 5e-3, "weight_decay": 1e-2},
        ]
    )
    scheduler = torch.optim.lr_scheduler.CosineAnnealingLR(opt_s2, T_max=stage2_epochs, eta_min=1e-4)

    for ep in range(1, stage2_epochs + 1):
        model.train()
        for xb, yb in train_loader:
            xb, yb = xb.to(device), yb.to(device)
            xb_aug, yb_soft = apply_batch_cutmix_or_mixup(xb, yb, num_classes=num_classes, prob=0.5)
            opt_s2.zero_grad(set_to_none=True)
            loss = soft_ce_loss(model(xb_aug), yb_soft)
            loss.backward()
            torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
            opt_s2.step()
        scheduler.step()

        val_acc = evaluate_val()
        if val_acc >= best_val_acc:
            best_val_acc = val_acc
            best_state = copy.deepcopy(model.state_dict())

    model.load_state_dict(best_state)
    return model, {"best_val_acc": best_val_acc, "device": str(device)}

```

### ៣.៣ Post-Training Temperature Calibration, Grad-CAM Sanity Audit & Production Inference Wrapper

```python
class GradCAMAuditor:
    def __init__(self, model: nn.Module, target_layer: nn.Module) -> None:
        self.model = model
        self.acts: torch.Tensor | None = None
        self.grads: torch.Tensor | None = None
        self._h1 = target_layer.register_forward_hook(lambda m, i, o: setattr(self, "acts", o.detach()))
        self._h2 = target_layer.register_full_backward_hook(lambda m, gi, go: setattr(self, "grads", go[0].detach()))

    def compute_heatmap(self, x_single: torch.Tensor, class_idx: int) -> torch.Tensor:
        self.model.eval()
        self.model.zero_grad(set_to_none=True)
        logits = self.model(x_single)
        logits[0, class_idx].backward()
        assert self.acts is not None and self.grads is not None
        weights = self.grads.mean(dim=(2, 3), keepdim=True)
        cam = F.relu((weights * self.acts).sum(dim=1, keepdim=True))
        cam_up = F.interpolate(cam, size=x_single.shape[2:], mode="bilinear", align_corners=False).squeeze()
        denom = cam_up.max() - cam_up.min()
        return (cam_up - cam_up.min()) / (denom + 1e-8)

    def close(self) -> None:
        self._h1.remove()
        self._h2.remove()

def fit_temperature_scaling(val_logits: torch.Tensor, val_labels: torch.Tensor) -> float:
    """ស្វែងរក Optimal Temperature T* លើ Validation Logits ដើម្បីបង្រួម NLL (Cross-Entropy)។"""
    log_temp = nn.Parameter(torch.zeros(1))
    opt = torch.optim.LBFGS([log_temp], lr=0.05, max_iter=50)

    def closure():
        opt.zero_grad()
        loss = F.cross_entropy(val_logits / torch.exp(log_temp), val_labels)
        loss.backward()
        return loss

    opt.step(closure)
    return float(torch.exp(log_temp).clamp(0.1, 10.0).item())

class ProductionVisionPredictor:
    """Production Inference Engine៖ ទទួលរូបភាព HWC uint8 គ្រប់ទំហំ និងបញ្ចេញ Calibrated Probabilities។"""

    def __init__(self, bundle_path: Path) -> None:
        bundle = torch.load(bundle_path, map_location="cpu", weights_only=True)
        self.cfg = bundle["model_cfg"]
        self.mean = bundle["mean"]          # (3, 1, 1)
        self.std = bundle["std"]            # (3, 1, 1)
        self.temperature = float(bundle["temperature"])
        self.class_names: list[str] = bundle["class_names"]
        self.img_size = int(bundle["img_size"])

        self.model = IndustrialVisionNet(**self.cfg)
        self.model.load_state_dict(bundle["model_state_dict"])
        self.model.eval()

    @torch.inference_mode()
    def predict_single_hwc(self, raw_img_hwc: np.ndarray) -> dict[str, Any]:
        # ១. HWC uint8 -> CHW float32 [0, 1] -> Resize -> Train Channel Normalize
        t = torch.from_numpy(raw_img_hwc).permute(2, 0, 1).float().unsqueeze(0) / 255.0
        if t.shape[2:] != (self.img_size, self.img_size):
            t = F.interpolate(t, size=(self.img_size, self.img_size), mode="bilinear", align_corners=False)
        t_norm = (t - self.mean.unsqueeze(0)) / self.std.unsqueeze(0)

        # ២. Forward Pass + Temperature Calibration
        logits = self.model(t_norm)
        probs = F.softmax(logits / self.temperature, dim=-1)[0].numpy()
        pred_id = int(np.argmax(probs))
        return {
            "predicted_class": self.class_names[pred_id],
            "confidence": round(float(probs[pred_id]), 4),
            "all_probs": {name: round(float(p), 4) for name, p in zip(self.class_names, probs)},
        }

# ==============================================================================
# ដំណើរការ End-to-End Computer Vision Capstone Pipeline ទាំងមូល
# ==============================================================================
if __name__ == "__main__":
    seed_everything(42)
    class_names = ["Cross_Defect", "Ring_Defect", "Stripe_Defect"]

    # ១. បង្កើតទិន្នន័យ និងបំបែក Train (60%) / Val (20%) / Test (20%)
    imgs_all, y_all, bboxes_all = generate_visual_inspection_dataset(n_samples=540, img_size=48, seed=42)
    idx_all = np.arange(len(y_all))
    idx_tr, idx_tmp, y_tr, y_tmp = train_test_split(idx_all, y_all, test_size=0.40, stratify=y_all, random_state=42)
    idx_val, idx_te, y_val, y_te = train_test_split(idx_tmp, y_tmp, test_size=0.50, stratify=y_tmp, random_state=42)

    # គណនា Channel Mean & Std តែលើ Train Set ប៉ុណ្ណោះ!
    train_imgs_float = torch.from_numpy(imgs_all[idx_tr]).permute(0, 3, 1, 2).float() / 255.0
    train_mean = train_imgs_float.mean(dim=(0, 2, 3), keepdim=False).view(3, 1, 1)
    train_std = train_imgs_float.std(dim=(0, 2, 3), keepdim=False).view(3, 1, 1) + 1e-6

    train_loader = DataLoader(DefectVisionDataset(imgs_all[idx_tr], y_tr, train_mean, train_std, is_train=True), batch_size=32, shuffle=True)
    val_loader = DataLoader(DefectVisionDataset(imgs_all[idx_val], y_val, train_mean, train_std, is_train=False), batch_size=64, shuffle=False)
    test_loader = DataLoader(DefectVisionDataset(imgs_all[idx_te], y_te, train_mean, train_std, is_train=False), batch_size=64, shuffle=False)

    # ២. ហ្វឹកហាត់ Two-Stage Vision Pipeline
    model_cfg = {"num_classes": 3, "base_ch": 24}
    vision_net = IndustrialVisionNet(**model_cfg)
    vision_net, train_info = train_two_stage_vision(vision_net, train_loader, val_loader, stage1_epochs=5, stage2_epochs=18)

    # ៣. ទាញ Logits លើ Val & Test រួចក្រិត Temperature Scaling
    device = torch.device(train_info["device"])
    vision_net.eval()

    def collect_logits(loader: DataLoader) -> tuple[torch.Tensor, torch.Tensor]:
        l_list, y_list = [], []
        with torch.no_grad():
            for xb, yb in loader:
                l_list.append(vision_net(xb.to(device)).cpu())
                y_list.append(yb)
        return torch.cat(l_list), torch.cat(y_list)

    val_logits, val_y_t = collect_logits(val_loader)
    test_logits, test_y_t = collect_logits(test_loader)

    opt_temp = fit_temperature_scaling(val_logits, val_y_t)
    raw_nll = float(F.cross_entropy(test_logits, test_y_t).item())
    cal_nll = float(F.cross_entropy(test_logits / opt_temp, test_y_t).item())
    cal_probs = F.softmax(test_logits / opt_temp, dim=-1).numpy()
    te_preds = np.argmax(cal_probs, axis=1)

    print("=== ១. End-to-End Vision Pipeline Hold-out Test Evaluation ===")
    print(f"Best Val Accuracy   : {train_info['best_val_acc']*100:.2f}%")
    print(f"Hold-out Test Acc   : {accuracy_score(y_te, te_preds)*100:.2f}% | Macro ROC-AUC: {roc_auc_score(y_te, cal_probs, multi_class='ovr'):.4f}")
    print(f"Temperature T*={opt_temp:.3f} -> Test NLL improved from {raw_nll:.4f} to {cal_nll:.4f}\n")
    print(classification_report(y_te, te_preds, target_names=class_names))

    # ៤. Grad-CAM Spatial Localization Sanity Audit លើ Test Sample #0
    auditor = GradCAMAuditor(vision_net, vision_net.final_conv)
    x_sample0, y_sample0 = test_loader.dataset[0]
    hm0 = auditor.compute_heatmap(x_sample0.unsqueeze(0).to(device), int(y_sample0.item())).cpu().numpy()
    auditor.close()

    x1, y1, x2, y2 = bboxes_all[idx_te[0]]
    inside_energy = float(hm0[y1 : y2 + 1, x1 : x2 + 1].mean())
    outside_energy = float(hm0.mean())
    print("=== ២. Grad-CAM Governance Audit (Test Sample #0) ===")
    print(f"True Defect BBox: [{x1}, {y1}, {x2}, {y2}] | Mean CAM Inside Box: {inside_energy:.3f} vs Global Mean: {outside_energy:.3f}")

    # ៥. រក្សាទុក Production Bundle & សាកល្បង Inference លើរូបភាពទំហំថ្មី (96x128x3 uint8)!
    with tempfile.TemporaryDirectory() as tmpdir:
        bundle_file = Path(tmpdir) / "industrial_vision_bundle.pt"
        torch.save(
            {
                "model_cfg": model_cfg,
                "model_state_dict": vision_net.state_dict(),
                "mean": train_mean,
                "std": train_std,
                "temperature": opt_temp,
                "class_names": class_names,
                "img_size": 48,
            },
            bundle_file,
        )

        predictor = ProductionVisionPredictor(bundle_file)
        # សាកល្បងរូបភាព Test ទី 0 ដែលពង្រីកទំហំខុសពីដើម (96x128x3 uint8) -> មិនគាំង!
        resized_raw_img = np.repeat(np.repeat(imgs_all[idx_te[0]], 2, axis=0), 3, axis=1)  # (96, 144, 3)
        pred_result = predictor.predict_single_hwc(resized_raw_img)
        print(f"\n=== ៣. Production Reload Inference (Arbitrary Size {resized_raw_img.shape} uint8) ===")
        print(f"  True Class: {class_names[y_te[0]]} | Prediction: {pred_result}")

```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ១១ (Lesson 11.5 & Chapter 11 Summary)

* **End-to-End Computer Vision Pipeline** ត្រូវការការគ្រប់គ្រង Data Leakage យ៉ាងតឹងរ៉ឹង៖ គណនា Channel `mean`/`std` តែលើ Training Set, ដាក់ Spatial & MixUp/CutMix Augmentation តែលើ Training Set, ហ្វឹកហាត់តាម **Two-Stage Differential Fine-Tuning**, ក្រិតប្រូបាប៊ីលីតេដោយ **Temperature Scaling** និងធ្វើសវនកម្ម **Grad-CAM** មុនដាក់ឱ្យដំណើរការក្នុង Production។

### សង្ខេបរួមនៃជំពូកទី ១១៖ Convolutional Neural Networks (CNNs) និង Computer Vision (៣០ ម៉ោង)

1. **មេរៀន ១១.១៖** ប្រមាណវិធី 2D Convolution (Cross-Correlation), Padding, Stride, Dilation, Pooling, Global Average Pooling និង Receptive Field។
2. **មេរៀន ១១.២៖** ស្ថាបត្យកម្ម CNN ក្លាស៊ីក និងទំនើប៖ LeNet, AlexNet, VGG, **ResNet** (Degradation Problem & Skip Connections), **MobileNet** (Depthwise Separable Conv) និង **ConvNeXt**។
3. **មេរៀន ១១.៣៖** Transfer Learning, Differential Learning Rates, Spatial/Photometric Augmentation, **MixUp**, **CutMix** និង **Grad-CAM** Explainability។
4. **មេរៀន ១១.៤៖** Object Detection (IoU, NMS, mAP, YOLO vs. Faster R-CNN vs. DETR), Semantic Segmentation (**U-Net** + Hybrid BCE/Dice Loss) និង **Vision Transformers (ViT)**។
5. **មេរៀន ១១.៥៖** End-to-End Computer Vision Pipeline Capstone (Two-Stage Fine-Tuning + CutMix/MixUp + Temperature Scaling + Grad-CAM Audit + Production Bundle)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១១ (Chapter 11 Capstone Assessment) — ១.៥ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីគោលការណ៍នៃ **Two-Stage Fine-Tuning** (Linear Probing + Differential Learning Rates) និងមូលហេតុដែលវាការពារបញ្ហា **Catastrophic Forgetting** នៅពេលប្រើ Pretrained Vision Backbone លើទិន្នន័យថ្មី។
2. តើបាតុភូត **Shortcut Learning (Clever Hans Effect)** ក្នុង Computer Vision គឺជាអ្វី? ចូរពន្យល់ពីរបៀបដែលវិស្វករប្រើ **Grad-CAM** ដើម្បីរកឃើញបញ្ហានេះ។
3. ហេតុអ្វីបានជាការធ្វើ **Post-Training Temperature Scaling** ($\hat{\mathbf{p}} = \text{Softmax}(\mathbf{z} / T)$ ដោយ $T > 0$) ធ្វើឱ្យប្រសើរឡើងនូវ **Cross-Entropy Loss (NLL)** និង **Brier Score** ប៉ុន្តែ **មិនផ្លាស់ប្តូរ Accuracy** នៃម៉ូដែលសូម្បីតែ $0.01\%$?
4. ហេតុអ្វីបានជានៅក្នុង `ProductionVisionPredictor` (ផ្នែក ៣.៣) យើងត្រូវរក្សាទុក `mean` និង `std` ដែលគណនាពី **Training Set** ចូលទៅក្នុងឯកសារ `industrial_vision_bundle.pt` ជំនួសឱ្យការគណនា `img.mean()` លើរូបភាពថ្មីនីមួយៗពេល Inference?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Random Augmentation លេចធ្លាយចូល Validation និង Test Loaders!)៖** និស្សិតម្នាក់បង្កើត `DefectVisionDataset` តែមួយដោយដាក់ `is_train=True` ទាំងសម្រាប់ `train_loader`, `val_loader` និង `test_loader`។ ជាលទ្ធផល ពិន្ទុ `val_acc` និង `test_acc` ប្រែប្រួលឡើងចុះខុសគ្នារៀងរាល់ពេលវាយតម្លៃ ហើយទាបជាងសមត្ថភាពពិតរបស់ម៉ូដែល!

* **សំណួរ៖** ហេតុអ្វីបានជាការបើក `RandomFlip` និង `ColorJitter` លើ `val_loader` និង `test_loader` ធ្វើឱ្យការវាយតម្លៃម៉ូដែលមិនត្រឹមត្រូវ? ចូរកែសម្រួលការកំណត់ `is_train` សម្រាប់ Loaders ទាំង $3$។

**ករណីទី ២ (Production Inference Crash ពេលបញ្ជូនរូបភាពកាមេរ៉ាឆៅ `(1080, 1920, 3) uint8`!)៖** វិស្វករម្នាក់ផ្ទុកម៉ូដែល `IndustrialVisionNet` ក្នុង Production API ហើយបញ្ជូនរូបភាពពីកាមេរ៉ា OpenCV `(1080, 1920, 3) uint8` ចូល `model(img)` ដោយផ្ទាល់ ធ្វើឱ្យកម្មវិធីលោត Error ទាំងប្រភេទទិន្នន័យ និងទ្រង់ទ្រាយ Tensor!

* **សំណួរ៖** ចូររៀបរាប់ជំហានបំប្លែងទិន្នន័យទាំង $5$ តាមលំដាប់ ដែលត្រូវធ្វើលើរូបភាពឆៅ `(H, W, 3) uint8` មុននឹងបញ្ជូនចូល `model(x)` ក្នុង PyTorch។

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១១ (Chapter 11 Capstone Labs)

1. **លំហាត់ទី ១ (Quantitative Grad-CAM Pointing Game Audit លើ Test Set)៖**
   * ក្នុងការស្រាវជ្រាវ Computer Vision, **Pointing Game** វាស់ភាពសុក្រឹតនៃការពន្យល់ Grad-CAM ដោយពិនិត្យមើលថា តើ **ភីកសែលដែលមានតម្លៃ Heatmap ខ្ពស់បំផុត `(y_peak, x_peak)`** ស្ថិតនៅខាងក្នុង Ground-Truth Bounding Box `[x1, y1, x2, y2]` នៃវត្ថុគោលដៅដែរឬទេ។
   * សរសេរកូដរត់ `GradCAMAuditor` លើរូបភាព $30$ សន្លឹកដំបូងនៃ `test_loader` រួចគណនាភាគរយ **Pointing Game Accuracy** (`hits / 30 * 100%`) ដើម្បីផ្ទៀងផ្ទាត់ថាម៉ូដែលពិតជាមើលចំទីតាំងស្នាមខូចមែន!
2. **លំហាត់ទី ២ (Test-Time Augmentation — TTA — ដើម្បីបង្កើនភាពសុក្រឹតពេល Inference)៖**
   * **Test-Time Augmentation (TTA)** គឺជាបច្ចេកទេសស្តង់ដារក្នុង Kaggle Computer Vision ដោយធ្វើការទស្សន៍ទាយលើរូបភាព Test ក្នុង $4$ ទិដ្ឋភាព (**ដើម**, **Horizontal Flip**, **Vertical Flip**, និង **Both Flips**) រួចយកមធ្យមភាគនៃប្រូបាប៊ីលីតេ Calibrated ទាំង $4$!
   * សរសេរអនុគមន៍ `predict_with_tta(model, x_batch, temperature)` រួចប្រៀបធៀប **Test Accuracy** និង **Test NLL** រវាង Single-View Inference និង 4-View TTA!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. នៅពេលភ្ជាប់ Head ថ្មីដែលមានទម្ងន់ចៃដន្យ ក្រាដ្យង់ដំបូងៗមានទំហំធំ និងទិសដៅមិនទាន់ត្រឹមត្រូវ។ ការកក Backbone នៅ **Stage 1 (Linear Probing)** ការពារកុំឱ្យក្រាដ្យង់ទាំងនោះបំផ្លាញតម្រង Pretrained របស់ Backbone (**Catastrophic Forgetting**)។ បន្ទាប់មកនៅ **Stage 2** យើងដោះសោ Backbone ដោយប្រើ Learning Rate តូចជាង Head $10\times$ ដើម្បីកែសម្រួលតម្រងឱ្យសមនឹង Domain ថ្មីដោយរលូន។
2. **Shortcut Learning (Clever Hans Effect)** គឺជាការដែលម៉ូដែលរៀនពឹងផ្អែកលើសញ្ញាក្លែងក្លាយក្នុងផ្ទៃខាងក្រោយ (Background Artifacts ឬ Watermarks) ជំនួសឱ្យលក្ខណៈពិតនៃវត្ថុ។ **Grad-CAM** គូស Heatmap បង្ហាញតំបន់ដែលជំរុញការសម្រេចចិត្តរបស់ CNN ដូច្នេះប្រសិនបើ Heatmap ភ្លឺនៅជ្រុងរូបភាព ឬផ្ទៃខាងក្រោយជំនួសឱ្យវត្ថុគោលដៅ វិស្វករនឹងដឹងភ្លាមថាម៉ូដែលកំពុងរៀន Shortcut!
3. អនុគមន៍ Softmax រក្សាលំដាប់ធំ-តូចនៃធាតុបញ្ចូល ($\text{if } z_a > z_b \text{ and } T > 0 \implies \frac{z_a}{T} > \frac{z_b}{T}$) ដូច្នេះថ្នាក់ដែលមានប្រូបាប៊ីលីតេខ្ពស់បំផុត ($\arg\max$) មិនផ្លាស់ប្តូរឡើយ (**Accuracy នៅដដែល $100\%$**) ប៉ុន្តែ $T$ ជួយបន្ទន់ប្រូបាប៊ីលីតេ Overconfident ឱ្យត្រូវនឹងភាពពិតប្រាកដ កាត់បន្ថយ NLL និង Brier Score។
4. ក្នុងពេលហ្វឹកហាត់ គ្រប់រូបភាពទាំងអស់ត្រូវបានធ្វើ Standardization ដោយប្រើ `train_mean` និង `train_std` ថេរទូទាំង Dataset។ ប្រសិនបើពេល Inference យើងគណនា `img.mean()` លើរូបភាពនីមួយៗដាច់ដោយឡែក នោះរូបភាពងងឹត និងរូបភាពភ្លឺនឹងត្រូវបំប្លែងខុសខ្នាតពីអ្វីដែលម៉ូដែលបានរៀន (**Training–Serving Skew**)!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Augmentation in Val/Test)៖** Validation និង Test Set ត្រូវតំណាងឱ្យទិន្នន័យពិតប្រាកដដោយគ្មានភាពចៃដន្យ (Deterministic Evaluation)។ ការបើក `is_train=True` លើ Val/Test បណ្តាលឱ្យរូបភាពត្រូវបានត្រឡប់/កែពន្លឺចៃដន្យរៀងរាល់ពេលវាយតម្លៃ។ **កូដកែសម្រួល៖** ដាក់ `is_train=True` តែលើ `train_loader` ហើយដាក់ **`is_train=False`** លើទាំង `val_loader` និង `test_loader`។
2. **ករណីទី ២ (Raw Camera Image Preprocessing Sequence)៖** ជំហានទាំង $5$ តាមលំដាប់៖
   1. ប្តូរលំដាប់អ័ក្ស និងប្រភេទទិន្នន័យ + Scaling $[0, 1]$៖ `t = torch.from_numpy(img).permute(2, 0, 1).float() / 255.0`
   2. បន្ថែម Batch Dimension៖ `t = t.unsqueeze(0)` $\to$ `(1, 3, H, W)`
   3. Resize ទៅទំហំហ្វឹកហាត់៖ `t = F.interpolate(t, size=(48, 48), mode="bilinear", align_corners=False)`
   4. Channel Normalization ដោយ `train_mean` និង `train_std`៖ `t = (t - train_mean) / train_std`
   5. ដាក់ម៉ូដែលក្នុង `model.eval()` និងរុំក្នុង `with torch.inference_mode():`។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 11 Capstone Lab Solutions)

```python
import numpy as np
import torch
import torch.nn.functional as F
from sklearn.metrics import accuracy_score

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Quantitative Grad-CAM Pointing Game Audit (30 Test Samples) ---
# (ប្រើ vision_net, test_loader, bboxes_all, idx_te, device, opt_temp ពីផ្នែក ៣.៣)
auditor_lab = GradCAMAuditor(vision_net, vision_net.final_conv)
hits = 0
n_audit = 30

for i in range(n_audit):
    x_s, y_s = test_loader.dataset[i]
    hm = auditor_lab.compute_heatmap(x_s.unsqueeze(0).to(device), int(y_s.item())).cpu().numpy()
    # រកកូអរដោនេភីកសែល (y_peak, x_peak) ដែលមានតម្លៃ Heatmap ខ្ពស់បំផុត
    y_peak, x_peak = np.unravel_index(np.argmax(hm), hm.shape)
    x1, y1, x2, y2 = bboxes_all[idx_te[i]]
    # ពិនិត្យថាតើចំណុចកំពូលស្ថិតក្នុង Bounding Box (អនុគ្រោះគែម 2px ដោយសារ Feature Map Stride 4x)
    if (x1 - 2 <= x_peak <= x2 + 2) and (y1 - 2 <= y_peak <= y2 + 2):
        hits += 1

auditor_lab.close()
print("=== Lab 1: Quantitative Grad-CAM Pointing Game Audit (30 Test Images) ===")
print(f"Pointing Game Localization Accuracy: {hits}/{n_audit} ({hits / n_audit * 100:.1f}%)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ 4-View Test-Time Augmentation (TTA) ---
@torch.inference_mode()
def predict_with_tta(model: torch.nn.Module, loader: DataLoader, temperature: float) -> np.ndarray:
    model.eval()
    all_tta_probs = []
    for xb, _ in loader:
        xb = xb.to(device)
        # បង្កើត ៤ ទិដ្ឋភាព៖ ដើម, Horizontal Flip, Vertical Flip, Both Flips
        views = [
            xb,
            torch.flip(xb, dims=[3]),
            torch.flip(xb, dims=[2]),
            torch.flip(xb, dims=[2, 3]),
        ]
        probs_sum = sum(F.softmax(model(v) / temperature, dim=-1) for v in views) / len(views)
        all_tta_probs.append(probs_sum.cpu().numpy())
    return np.vstack(all_tta_probs)

tta_probs = predict_with_tta(vision_net, test_loader, temperature=opt_temp)
tta_preds = np.argmax(tta_probs, axis=1)
tta_nll = float(-np.mean(np.log(np.clip(tta_probs[np.arange(len(y_te)), y_te], 1e-12, 1.0))))

print("=== Lab 2: Single-View Inference vs 4-View Test-Time Augmentation (TTA) ===")
print(f"Single-View Test | Acc: {accuracy_score(y_te, te_preds)*100:.2f}% | NLL: {cal_nll:.4f}")
print(f"4-View TTA  Test | Acc: {accuracy_score(y_te, tta_preds)*100:.2f}% | NLL: {tta_nll:.4f}")
```