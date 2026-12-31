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

### មេរៀនទី ១១.៤៖ Object Detection, Semantic Segmentation និង Vision Transformers (ViT)

*(Object Detection — IoU, NMS, mAP, YOLO/Faster R-CNN; Semantic Segmentation — U-Net, Dice Loss; and Vision Transformers — ViT)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch** (`nn.Conv2d`, `nn.ConvTranspose2d`, `nn.TransformerEncoder`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **បែងចែកឋានានុក្រមភារកិច្ច Computer Vision ទាំង ៤** (**Image Classification**, **Object Detection**, **Semantic Segmentation** និង **Instance Segmentation**) ព្រមទាំងជ្រើសរើសស្ថាបត្យកម្មសមស្របសម្រាប់បញ្ហាជាក់ស្តែង (រថយន្តស្វ័យប្រវត្តិ, វេជ្ជសាស្ត្រ, រោងចក្រ)។
2. **គណនា និងពន្យល់ពីស្នូលគណិតវិទ្យានៃ Object Detection** រួមមាន **Intersection over Union (IoU)**, **Non-Maximum Suppression (NMS)**, **Mean Average Precision (`mAP@0.5` និង `mAP@0.5:0.95`)** និងភាពខុសគ្នារវាង **Two-Stage (Faster R-CNN)**, **One-Stage (YOLO)** និង **DETR**។
3. **រចនាស្ថាបត្យកម្ម Semantic Segmentation ជាមួយ U-Net** (Encoder–Decoder + Spatial Skip Connections + Upsampling/`ConvTranspose2d`) និងពន្យល់ពី **Dice Coefficient / Soft Dice Loss** ដើម្បីដោះស្រាយបញ្ហា Class Imbalance លើភីកសែលតូចៗ។
4. **ពន្យល់ និងសរសេរកូដ PyTorch ពីសូន្យ** សម្រាប់ **IoU + NMS**, **Mini U-Net + Hybrid BCE/Dice Loss** និង **Vision Transformer (ViT)** (`Patch Embedding` + `[CLS]` Token + Positional Embedding + Self-Attention) ព្រមទាំងប្រៀបធៀប Inductive Bias រវាង CNN និង ViT។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ១១.១–១១.៣ យើងបានផ្តោតលើ **Image Classification** (ផ្តល់ស្លាកតែ $1$ សម្រាប់រូបភាពទាំងមូល)។ ប៉ុន្តែក្នុងកម្មវិធីពិភពពិត ដូចជារថយន្តបើកបរស្វ័យប្រវត្តិ (Autonomous Driving), ការស្កេនដុំសាច់មហារីកលើរូបភាព MRI ឬកាមេរ៉ាត្រួតពិនិត្យសុវត្ថិភាព AI ត្រូវដឹង **ទាំង "មានវត្ថុអ្វីខ្លះ?" និង "ស្ថិតនៅទីតាំង/ភីកសែលណាខ្លះ?"**។

---

### ២.១ ឋានានុក្រមភារកិច្ច Computer Vision

| ភារកិច្ច (CV Task) | ទិន្នផល (Output) | សំណួរដែលម៉ូដែលឆ្លើយ | ម៉ូដែលស្តង់ដារឧស្សាហកម្ម |
| :--- | :--- | :--- | :--- |
| **Image Classification** | ស្លាកថ្នាក់ $c$ ($1$ ក្នុង $1$ រូប) | តើក្នុងរូបភាពនេះមានអ្វី? | ResNet, ConvNeXt, ViT |
| **Object Detection** | បញ្ជី Bounding Boxes $(x_1, y_1, x_2, y_2, c, \text{conf})$ | តើមានវត្ថុអ្វីខ្លះ ហើយនៅក្នុងប្រអប់ណា? | **YOLO (v8–v11)**, Faster R-CNN, RT-DETR |
| **Semantic Segmentation** | ផែនទីថ្នាក់តាមភីកសែល $(H, W)$ | តើភីកសែលនីមួយៗជាកម្មសិទ្ធិថ្នាក់ណា? *(មិនញែកវត្ថុដូចគ្នា)* | **U-Net**, DeepLabV3+, SegFormer |
| **Instance Segmentation** | របាំង Mask ដាច់ដោយឡែកសម្រាប់វត្ថុនីមួយៗ | តើភីកសែលណាជារបស់ឡានទី ១ និងឡានទី ២? | Mask R-CNN, YOLO-Seg, **SAM (Segment Anything)** |

---

### ២.២ Object Detection៖ IoU, Non-Maximum Suppression (NMS), mAP និង YOLO vs. Faster R-CNN

#### ១. Intersection over Union (IoU)
សម្រាប់ប្រអប់ទស្សន៍ទាយ $A = (x_{1a}, y_{1a}, x_{2a}, y_{2a})$ និងប្រអប់ពិត (Ground Truth) $B = (x_{1b}, y_{1b}, x_{2b}, y_{2b})$ (ប្រព័ន្ធកូអរដោនេ `xyxy` ដែល $(0,0)$ នៅជ្រុងឆ្វេងលើ) ផ្ទៃប្រសព្វ (Intersection) និង **IoU** កំណត់ដោយ៖

$$x_{1,\text{int}} = \max(x_{1a}, x_{1b}), \quad y_{1,\text{int}} = \max(y_{1a}, y_{1b}), \quad x_{2,\text{int}} = \min(x_{2a}, x_{2b}), \quad y_{2,\text{int}} = \min(y_{2a}, y_{2b})$$

$$\text{Area}_{\text{inter}} = \max(0, x_{2,\text{int}} - x_{1,\text{int}}) \times \max(0, y_{2,\text{int}} - y_{1,\text{int}})$$

$$\text{IoU}(A, B) = \frac{\text{Area}(A \cap B)}{\text{Area}(A \cup B)} = \frac{\text{Area}_{\text{inter}}}{\text{Area}(A) + \text{Area}(B) - \text{Area}_{\text{inter}}} \in [0, 1]$$

* $\text{IoU} = 1.0$: ប្រអប់ទាំងពីរត្រួតស៊ីគ្នា $100\%$។
* $\text{IoU} \ge 0.50$: ស្តង់ដារអប្បបរមាដើម្បីចាត់ទុកការចាប់វត្ថុមួយថាជា **True Positive (TP)** (កម្រិតតឹងរ៉ឹងក្នុង COCO ប្រើ $\text{IoU} \ge 0.75$)។

#### ២. Non-Maximum Suppression (NMS)
ម៉ូដែល Object Detector ជារឿយៗបង្កើតប្រអប់ត្រួតគ្នាជាច្រើន ($5$–$20$ ប្រអប់) លើវត្ថុតែ $1$។ ក្បួន **NMS** សម្អាតប្រអប់ស្ទួនទាំងនោះក្នុង $4$ ជំហាន (អនុវត្តដាច់ដោយឡែកតាមថ្នាក់នីមួយៗ)៖
1. លុបចោលគ្រប់ប្រអប់ដែលមានពិន្ទុទំនុកចិត្ត $\text{conf} < \tau_{\text{conf}}$ (ឧ. $0.25$)។
2. តម្រៀបប្រអប់ដែលនៅសល់ពី $\text{conf}$ **ខ្ពស់បំផុតទៅទាបបំផុត**។
3. ជ្រើសរើសប្រអប់ខ្ពស់បំផុត $B^*$ រក្សាទុកក្នុងបញ្ជីលទ្ធផល រួច **លុបចោល (Suppress)** គ្រប់ប្រអប់ផ្សេងទៀតដែលមាន $\text{IoU}(B^*, B_j) > \tau_{\text{nms}}$ (ឧ. $\tau_{\text{nms}} = 0.45$–$0.50$)។
4. ធ្វើឡើងវិញរហូតដល់អស់ប្រអប់ក្នុងបញ្ជី។

#### ៣. Mean Average Precision (mAP)
* **AP (Average Precision)** នៃថ្នាក់ទី $k$ គឺជាផ្ទៃក្រឡាក្រោមខ្សែកោង Precision–Recall (PR-AUC) នៅកម្រិត IoU ជាក់លាក់មួយ (ឧ. $\text{IoU} = 0.50$)។
* **mAP** គឺជាមធ្យមភាគនៃ AP ឆ្លងកាត់គ្រប់ថ្នាក់ទាំង $K$៖
  $$\text{mAP} = \frac{1}{K}\sum_{k=1}^{K} \text{AP}_k$$
* **ស្តង់ដារ COCO (`mAP@0.5:0.95`):** គណនាមធ្យមភាគ mAP ឆ្លងកាត់ $10$ កម្រិត IoU ចាប់ពី $0.50, 0.55, 0.60, \dots, 0.95$ (រង្វាស់តឹងរ៉ឹងបំផុតដែលទាមទារឱ្យប្រអប់ត្រឹមត្រូវទាំងថ្នាក់ និងទីតាំងគែមប្រអប់)។

#### ៤. គ្រួសារស្ថាបត្យកម្ម Object Detectors ទាំង ៣

| គ្រួសារស្ថាបត្យកម្ម | ឧទាហរណ៍ល្បីៗ | គោលការណ៍ដំណើរការ | ល្បឿន (FPS) vs ភាពសុក្រឹត |
| :--- | :--- | :--- | :--- |
| **Two-Stage Detectors** | **Faster R-CNN** | ដំណាក់កាល ១: Region Proposal Network (RPN) ស្នើតំបន់សង្ស័យ; ដំណាក់កាល ២: RoIAlign + Classify/Refine Box | យឺតជាង (១០–២០ FPS) តែសុក្រឹតខ្ពស់លើវត្ថុតូចៗ |
| **One-Stage Detectors** | **YOLO (v8–v11)**, RetinaNet | ទស្សន៍ទាយប្រអប់ និងថ្នាក់ក្នុង **Forward Pass តែ $1$ ដង** (Multi-Scale Feature Pyramid — FPN/PANet, Anchor-Free) | **លឿនបំផុត (៦០–៣០០+ FPS — Real-Time Production!)** |
| **Transformer Detectors** | **DETR**, **RT-DETR** | ប្រើ Encoder–Decoder Transformer + Hungarian Bipartite Matching ទស្សន៍ទាយសំណុំប្រអប់ផ្ទាល់ (**មិនចាំបាច់ប្រើ NMS!**) | ស្អាត End-to-End, RT-DETR ដំណើរការ Real-Time បាន |

---

### ២.៣ Semantic Segmentation៖ ស្ថាបត្យកម្ម U-Net និង Dice Loss

#### ១. ស្ថាបត្យកម្ម U-Net (Ronneberger et al., 2015)
**U-Net** (ដើមឡើយបង្កើតសម្រាប់រូបភាពវេជ្ជសាស្ត្រ ប៉ុន្តែឥឡូវប្រើទាំងក្នុង Satellite Imagery និង **Diffusion Models**!) មានរូបរាងដូចអក្សរ **`U`** ផ្សំឡើងពី $3$ សមាសធាតុ៖

```
  Input Image (B, C_in, H, W)                                  Output Mask Logits (B, K, H, W)
       │                                                                       ▲
  [Encoder Level 1: H x W] ══════════(Concat Skip Connection)══════════► [Decoder Level 1: H x W]
       │ (MaxPool 2x)                                                          ▲ (Upsample / ConvTranspose2d)
  [Encoder Level 2: H/2 x W/2] ══════(Concat Skip Connection)══════► [Decoder Level 2: H/2 x W/2]
       │ (MaxPool 2x)                                                          ▲ (Upsample / ConvTranspose2d)
       └────────────────────────► [Bottleneck: H/4 x W/4] ─────────────────────┘
```

1. **Contracting Path (Encoder):** បង្រួមទំហំលំហ ($H, W \div 2$) និងបង្កើន Channels ($\times 2$) ដើម្បីយល់ **"អត្ថន័យបរិបទ (What)"**។
2. **Expanding Path (Decoder):** ពង្រីកទំហំលំហត្រឡប់មកវិញ ($H, W \times 2$) ដោយប្រើ **`nn.ConvTranspose2d(stride=2)`** ឬ **`nn.Upsample(mode="bilinear") + Conv2d`** *(Bilinear Upsample + Conv2d ជួយជៀសវាង Checkerboard Artifacts នៃ ConvTranspose2d)*។
3. **Concatenation Skip Connections (`torch.cat([dec, enc], dim=1)`):** ផ្ទេរ Feature Maps លម្អិតកម្រិតខ្ពស់ពី Encoder មកភ្ជាប់ផ្ទាល់ជាមួយ Decoder ដើម្បីរក្សា **"ទីតាំងគែមភីកសែលច្បាស់លាស់ (Where)"**! *(ចំណាំ៖ ResNet ប្រើ **Addition** `x + F(x)` តែ U-Net ប្រើ **Channel Concatenation**)*។

#### ២. Dice Coefficient និង Soft Dice Loss (សម្រាប់ Imbalanced Segmentation)
ក្នុងរូបភាពវេជ្ជសាស្ត្រ ដុំសាច់ (Foreground) អាចគ្របដណ្តប់ត្រឹម $1\%$ នៃភីកសែលសរុប ចំណែក $99\%$ ជាផ្ទៃខាងក្រោយ (Background)។ Pixel-wise Cross-Entropy តែមួយមុខងាយលម្អៀងទៅផ្ទៃខាងក្រោយ។ **Dice Coefficient** (សមមូល $F_1$-Score លើភីកសែល!) និង **Soft Dice Loss** (ដែលមានដេរីវេរលូនសម្រាប់ Backprop ដោយប្រើប្រូបាប៊ីលីតេ $p_i = \sigma(z_i)$) កំណត់ដោយ៖

$$\text{Dice}(P, Y) = \frac{2 \sum_{i=1}^{N} p_i y_i + \varepsilon}{\sum_{i=1}^{N} p_i + \sum_{i=1}^{N} y_i + \varepsilon}, \qquad \mathcal{L}_{\text{Dice}} = 1 - \text{Dice}(P, Y)$$

* **ស្តង់ដារផលិតកម្ម (Hybrid Loss):** ផ្សំ $\mathcal{L}_{\text{Total}} = 0.5 \, \mathcal{L}_{\text{BCEWithLogits}} + 0.5 \, \mathcal{L}_{\text{Dice}}$ ដើម្បីទទួលបានទាំងស្ថិរភាពក្រាដ្យង់ (ពី BCE) និងភាពសុក្រឹតលើវត្ថុតូចៗ Imbalanced (ពី Dice)!

---

### ២.៤ Vision Transformers (ViT — Dosovitskiy et al., Google Research, 2020)

**"An Image is Worth 16x16 Words":** **Vision Transformer (ViT)** បង្ហាញថា យើងអាចដោះស្រាយ Computer Vision ដោយមិនបាច់ប្រើ Convolution សូម្បី $1$ ស្រទាប់នៅក្នុង Backbone តាមរយៈការបម្លែងរូបភាពទៅជា **លំដាប់នៃបំណែករូបភាព (Sequence of Image Patches — Visual Tokens)** រួចបញ្ជូនចូលស្ថាបត្យកម្ម **Transformer Encoder** (ជំពូកទី ១២)៖

1. **Patchify & Linear Projection (អនុវត្តដោយ `nn.Conv2d(C, D, kernel_size=P, stride=P)`):**
   កាត់រូបភាពទំហំ $(C, H, W)$ ជាបំណែកការ៉េទំហំ $P \times P$ មិនត្រួតគ្នា បង្កើតបានចំនួន Tokens៖
   $$N = \frac{H \times W}{P^2}$$
   *(ឧទាហរណ៍៖ រូបភាព $224 \times 224$ ជាមួយ Patch Size $P = 16 \implies N = \frac{224}{16} \times \frac{224}{16} = 14 \times 14 = \mathbf{196}$ Visual Tokens!)*
2. **Prepend Learnable `[CLS]` Token & Add Positional Embeddings:**
   បន្ថែម Token ពិសេស `[CLS]` នៅខាងមុខ (សរុប $N + 1$ Tokens) និងបូកវ៉ិចទ័រទីតាំង $\mathbf{E}_{\text{pos}} \in \mathbb{R}^{(N+1) \times D}$ ដើម្បីឱ្យ Self-Attention ដឹងថា Patch ណាស្ថិតនៅលើ-ក្រោម-ឆ្វេង-ស្តាំ៖
   $$\mathbf{Z}_0 = [\mathbf{x}_{\text{cls}}; \, \mathbf{x}_p^1\mathbf{E}; \, \dots; \, \mathbf{x}_p^N\mathbf{E}] + \mathbf{E}_{\text{pos}} \in \mathbb{R}^{B \times (N+1) \times D}$$
3. **Transformer Encoder Blocks ($\times L$ ស្រទាប់):** Multi-Head Self-Attention (រៀនទំនាក់ទំនង Global គ្រប់គូ Patches តាំងពីស្រទាប់ទី $1$!) + Pre-Norm Residual MLP (GELU)។
4. **Classification Head:** យកតំណាង `[CLS]` Token ចុងក្រោយ $\mathbf{Z}_L[:, 0]$ បញ្ជូនចូល `LayerNorm -> Linear(D, num_classes)`។

#### តារាងប្រៀបធៀប CNN (ResNet / ConvNeXt) ធៀបនឹង Vision Transformer (ViT)

| លក្ខណៈវិនិច្ឆ័យ | CNN (ResNet / ConvNeXt) | Vision Transformer (ViT) |
| :--- | :--- | :--- |
| **Inductive Bias** | **ខ្លាំង** (Spatial Locality & Translation Equivariance) | **ខ្សោយ** (ត្រូវរៀនទំនាក់ទំនងទីតាំងពីទិន្នន័យដោយខ្លួនឯង!) |
| **Receptive Field នៅស្រទាប់ទី ១** | ក្នុងតំបន់តូច ($3 \times 3$ ឬ $7 \times 7$) — ពង្រីកតាមជម្រៅ | **Global ពេញរូបភាពទាំងមូល** តាំងពីស្រទាប់ទី $1$! |
| **ប្រសិទ្ធភាពពេលទិន្នន័យតិច (Train ពីសូន្យ)** | **ល្អជាង ViT ច្រើន** | ងាយ Overfit (ត្រូវការ Pretraining លើទិន្នន័យធំ ឬ Transfer Learning!) |
| **ការរីកចម្រើនពេលទិន្នន័យធំ (Data Scaling)** | ឈប់ឡើងលឿនជាង ViT | **Scaling ល្អបំផុត** + ភ្ជាប់ផ្ទាល់ជាមួយ LLMs (**CLIP, Gemini Vision, Multimodal VLMs!**) |
| **ភាពស្មុគស្មាញតាមទំហំរូបភាព** | Linear តាមចំនួនភីកសែល $O(H \cdot W)$ | Quadratic តាមចំនួន Patches $O(N^2)$ (ដោះស្រាយដោយ Swin / FlashAttention) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការសរសេរ Vectorized IoU និង Non-Maximum Suppression (NMS) ពីសូន្យក្នុង PyTorch

```python
import torch

def compute_iou_1_to_many(box: torch.Tensor, boxes: torch.Tensor) -> torch.Tensor:
    """គណនា IoU រវាងប្រអប់ ១ [x1, y1, x2, y2] និងប្រអប់ M ផ្សេងទៀត (M, 4) ដោយ Vectorization។"""
    x1 = torch.maximum(box[0], boxes[:, 0])
    y1 = torch.maximum(box[1], boxes[:, 1])
    x2 = torch.minimum(box[2], boxes[:, 2])
    y2 = torch.minimum(box[3], boxes[:, 3])

    inter_w = torch.clamp(x2 - x1, min=0.0)
    inter_h = torch.clamp(y2 - y1, min=0.0)
    inter_area = inter_w * inter_h

    area_box = torch.clamp(box[2] - box[0], min=0.0) * torch.clamp(box[3] - box[1], min=0.0)
    area_boxes = torch.clamp(boxes[:, 2] - boxes[:, 0], min=0.0) * torch.clamp(boxes[:, 3] - boxes[:, 1], min=0.0)
    union_area = area_box + area_boxes - inter_area + 1e-8
    return inter_area / union_area

def non_maximum_suppression(
    boxes: torch.Tensor,
    scores: torch.Tensor,
    iou_threshold: float = 0.50,
    conf_threshold: float = 0.25,
) -> torch.Tensor:
    """អនុវត្តក្បួន Non-Maximum Suppression (NMS) ពីសូន្យ ត្រឡប់ Indices នៃប្រអប់ដែលរក្សាទុក។"""
    valid_mask = scores >= conf_threshold
    valid_indices = torch.where(valid_mask)[0]
    if valid_indices.numel() == 0:
        return torch.empty(0, dtype=torch.long)

    # តម្រៀបប្រអប់ពីពិន្ទុ Confidence ខ្ពស់ទៅទាប
    order = valid_indices[torch.argsort(scores[valid_indices], descending=True)]
    keep: list[int] = []

    while order.numel() > 0:
        best_idx = int(order[0].item())
        keep.append(best_idx)
        if order.numel() == 1:
            break
        remaining = order[1:]
        ious = compute_iou_1_to_many(boxes[best_idx], boxes[remaining])
        # រក្សាទុកតែប្រអប់ដែលមាន IoU <= iou_threshold (លុបប្រអប់ត្រួតគ្នាស្ទួន!)
        order = remaining[ious <= iou_threshold]

    return torch.tensor(keep, dtype=torch.long)

# សាកល្បងលើប្រអប់ ៥ (៣ ប្រអប់ត្រួតគ្នាលើវត្ថុទី ១, ១ ប្រអប់លើវត្ថុទី ២, និង ១ ប្រអប់មាន conf ទាប)
demo_boxes = torch.tensor([
    [10.0, 10.0, 50.0, 50.0],  # 0: វត្ថុ A (conf ខ្ពស់បំផុត 0.92)
    [12.0, 11.0, 52.0, 49.0],  # 1: ត្រួតលើវត្ថុ A (IoU ~ 0.82 -> ត្រូវលុប!)
    [14.0, 12.0, 48.0, 51.0],  # 2: ត្រួតលើវត្ថុ A (IoU ~ 0.78 -> ត្រូវលុប!)
    [80.0, 80.0, 120.0, 120.0],# 3: វត្ថុ B ដាច់ដោយឡែក (conf 0.85 -> រក្សាទុក!)
    [82.0, 81.0, 118.0, 119.0],# 4: conf 0.15 < 0.25 -> ត្រូវលុបតាំងពីដើម!
])
demo_scores = torch.tensor([0.92, 0.88, 0.75, 0.85, 0.15])

kept_ids = non_maximum_suppression(demo_boxes, demo_scores, iou_threshold=0.50, conf_threshold=0.25)
print("=== ១. From-Scratch Vectorized IoU & NMS ===")
print(f"Input Boxes: {len(demo_boxes)} -> Kept Box Indices after NMS: {kept_ids.tolist()} (Expected: [0, 3])")
```

---

### ៣.២ ការកសាង Mini U-Net (Semantic Segmentation) និង Hybrid BCE + Soft Dice Loss

```python
import torch
import torch.nn as nn

class DoubleConv(nn.Module):
    """ប្លុកស្តង់ដារ U-Net: 2x (Conv3x3 + BatchNorm2d + ReLU)។"""

    def __init__(self, in_ch: int, out_ch: int) -> None:
        super().__init__()
        self.net = nn.Sequential(
            nn.Conv2d(in_ch, out_ch, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(out_ch),
            nn.ReLU(inplace=True),
            nn.Conv2d(out_ch, out_ch, kernel_size=3, padding=1, bias=False),
            nn.BatchNorm2d(out_ch),
            nn.ReLU(inplace=True),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.net(x)

class MiniUNet(nn.Module):
    """ស្ថាបត្យកម្ម Mini U-Net (2 Encoder Stages -> Bottleneck -> 2 Decoder Stages + Skip Concat)។"""

    def __init__(self, in_channels: int = 3, num_classes: int = 1, base_ch: int = 16) -> None:
        super().__init__()
        # Encoder (Contracting Path)
        self.enc1 = DoubleConv(in_channels, base_ch)
        self.pool1 = nn.MaxPool2d(2)
        self.enc2 = DoubleConv(base_ch, base_ch * 2)
        self.pool2 = nn.MaxPool2d(2)

        # Bottleneck
        self.bottleneck = DoubleConv(base_ch * 2, base_ch * 4)

        # Decoder (Expanding Path)
        self.up2 = nn.ConvTranspose2d(base_ch * 4, base_ch * 2, kernel_size=2, stride=2)
        self.dec2 = DoubleConv(base_ch * 4, base_ch * 2)  # base_ch*2 (up) + base_ch*2 (skip) = base_ch*4
        self.up1 = nn.ConvTranspose2d(base_ch * 2, base_ch, kernel_size=2, stride=2)
        self.dec1 = DoubleConv(base_ch * 2, base_ch)      # base_ch (up) + base_ch (skip) = base_ch*2

        self.out_conv = nn.Conv2d(base_ch, num_classes, kernel_size=1)  # 1x1 Conv បញ្ចេញ Pixel Logits!

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        e1 = self.enc1(x)                       # (B, C,   H,   W)
        e2 = self.enc2(self.pool1(e1))          # (B, 2C,  H/2, W/2)
        b = self.bottleneck(self.pool2(e2))     # (B, 4C,  H/4, W/4)

        d2 = self.up2(b)                        # (B, 2C,  H/2, W/2)
        d2 = self.dec2(torch.cat([d2, e2], dim=1))  # Channel Concatenation Skip Connection!
        d1 = self.up1(d2)                       # (B, C,   H,   W)
        d1 = self.dec1(torch.cat([d1, e1], dim=1))
        return self.out_conv(d1)                # (B, num_classes, H, W)

class HybridBCEDiceLoss(nn.Module):
    """ផ្សំ BCEWithLogitsLoss + Soft Dice Loss (ស្តង់ដារសម្រាប់ Imbalanced Binary Segmentation)។"""

    def __init__(self, smooth: float = 1.0) -> None:
        super().__init__()
        self.bce = nn.BCEWithLogitsLoss()
        self.smooth = smooth

    def forward(self, logits: torch.Tensor, targets: torch.Tensor) -> torch.Tensor:
        bce_loss = self.bce(logits, targets)
        probs = torch.sigmoid(logits)
        # គណនា Dice តាមគំរូនីមួយៗក្នុង Batch (dim=(1, 2, 3)) ដើម្បីកុំឱ្យ Batch ធំលុបរូបតូច
        dims = (1, 2, 3)
        inter = (probs * targets).sum(dim=dims)
        denom = probs.sum(dim=dims) + targets.sum(dim=dims)
        dice_score = (2.0 * inter + self.smooth) / (denom + self.smooth)
        dice_loss = 1.0 - dice_score.mean()
        return 0.5 * bce_loss + 0.5 * dice_loss

torch.manual_seed(42)
unet = MiniUNet(in_channels=3, num_classes=1, base_ch=16)
imgs_seg = torch.randn(4, 3, 64, 64)
masks_seg = torch.randint(0, 2, (4, 1, 64, 64)).float()
seg_logits = unet(imgs_seg)
seg_loss = HybridBCEDiceLoss()(seg_logits, masks_seg)

print("=== ២. Mini U-Net & Hybrid BCE + Dice Loss Verification ===")
print(f"Input Image: {tuple(imgs_seg.shape)} -> Output Mask Logits: {tuple(seg_logits.shape)}")
print(f"MiniUNet Params: {sum(p.numel() for p in unet.parameters()):,} | Initial Hybrid Loss: {seg_loss.item():.4f}")
```

---

### ៣.៣ ការកសាង Mini Vision Transformer (ViT) ពីសូន្យក្នុង PyTorch

```python
import torch
import torch.nn as nn

class MiniViT(nn.Module):
    """ស្ថាបត្យកម្ម Vision Transformer (ViT) ពីសូន្យ៖ Patchify Conv2d + [CLS] + PosEmb + TransformerEncoder។"""

    def __init__(
        self,
        img_size: int = 32,
        patch_size: int = 4,
        in_channels: int = 3,
        num_classes: int = 10,
        embed_dim: int = 64,
        depth: int = 4,
        num_heads: int = 4,
        dropout: float = 0.1,
    ) -> None:
        super().__init__()
        assert img_size % patch_size == 0, "img_size ត្រូវតែចែកដាច់នឹង patch_size!"
        num_patches = (img_size // patch_size) ** 2

        # ១. Patch Embedding: Conv2d(kernel_size=P, stride=P) កាត់រូបភាពជា Patches មិនត្រួតគ្នា + Linear Proj!
        self.patch_embed = nn.Conv2d(in_channels, embed_dim, kernel_size=patch_size, stride=patch_size)

        # ២. Learnable [CLS] Token និង Positional Embeddings សម្រាប់ (num_patches + 1) Tokens
        self.cls_token = nn.Parameter(torch.zeros(1, 1, embed_dim))
        self.pos_embed = nn.Parameter(torch.randn(1, num_patches + 1, embed_dim) * 0.02)
        self.pos_drop = nn.Dropout(dropout)

        # ៣. Transformer Encoder Stack (Pre-Norm + GELU + Multi-Head Self-Attention)
        encoder_layer = nn.TransformerEncoderLayer(
            d_model=embed_dim,
            nhead=num_heads,
            dim_feedforward=embed_dim * 4,
            dropout=dropout,
            activation="gelu",
            batch_first=True,
            norm_first=True,  # Pre-Norm ស្តង់ដារ ViT!
        )
        self.encoder = nn.TransformerEncoder(encoder_layer, num_layers=depth)

        # ៤. Classification Head លើ [CLS] Token
        self.norm = nn.LayerNorm(embed_dim)
        self.head = nn.Linear(embed_dim, num_classes)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        B = x.size(0)
        # (B, C, H, W) -> (B, D, H/P, W/P) -> (B, D, N) -> (B, N, D)
        tokens = self.patch_embed(x).flatten(2).transpose(1, 2)
        cls_tokens = self.cls_token.expand(B, -1, -1)
        x_seq = torch.cat([cls_tokens, tokens], dim=1) + self.pos_embed
        x_seq = self.pos_drop(x_seq)

        encoded = self.encoder(x_seq)
        cls_out = self.norm(encoded[:, 0])  # ទាញយកតែ [CLS] Token ទី 0!
        return self.head(cls_out)

torch.manual_seed(42)
vit = MiniViT(img_size=32, patch_size=4, in_channels=3, num_classes=10, embed_dim=64, depth=4, num_heads=4)
x_vit = torch.randn(4, 3, 32, 32)
vit_logits = vit(x_vit)

print("=== ៣. From-Scratch Mini Vision Transformer (ViT) Verification ===")
print(f"Image (32x32, P=4) -> Num Patches N = {(32//4)**2} (+1 [CLS] = 65 Tokens)")
print(f"ViT Output Shape   : {tuple(vit_logits.shape)} | Trainable Params: {sum(p.numel() for p in vit.parameters()):,}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Object Detection** ប្រើ **IoU** វាស់ភាពត្រួតគ្នានៃប្រអប់, **NMS** លុបប្រអប់ស្ទួន និង **mAP (`mAP@0.5:0.95`)** វាយតម្លៃគុណភាព។ **YOLO** ជាស្តង់ដារ Real-Time One-Stage, **Faster R-CNN** ជា Two-Stage និង **DETR/RT-DETR** ជា Transformer End-to-End មិនបាច់ប្រើ NMS។
* **Semantic Segmentation** ប្រើ **U-Net** (Encoder–Decoder + **Channel Concatenation Skip Connections** រក្សាព័ត៌មានគែមភីកសែល) និង **Hybrid BCE + Soft Dice Loss** ដើម្បីដោះស្រាយ Pixel Class Imbalance។
* **Vision Transformer (ViT)** បម្លែងរូបភាពជា Patches ($N = \frac{H W}{P^2}$) ដោយ `Conv2d(stride=P)` + `[CLS]` Token + Positional Embedding រួចដំណើរការតាម Self-Attention — មាន Inductive Bias ទាបជាង CNN តែរីកចម្រើន (Scale) ល្អបំផុតលើទិន្នន័យធំ និងជាគ្រឹះនៃ **Multimodal Vision-Language Models (VLMs)**!

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវ **IoU** រវាងប្រអប់ $A = (0, 0, 10, 10)$ និងប្រអប់ $B = (5, 5, 15, 15)$។ តើនៅកម្រិត $\text{IoU Threshold} = 0.50$, ប្រអប់ $A$ ត្រូវបានចាត់ទុកជា True Positive ឬ False Positive?
2. ក្នុងក្បួនដោះស្រាយ **NMS**, តើនឹងមានអ្វីកើតឡើងប្រសិនបើអ្នកកំណត់ `iou_threshold` **ទាបពេក** (ឧ. `0.10`) នៅលើរូបភាពហ្វូងមនុស្សដើរជិតគ្នា? ហើយតើនឹងមានអ្វីកើតឡើងប្រសិនបើកំណត់ **ខ្ពស់ពេក** (ឧ. `0.95`)?
3. ប្រៀបធៀប **Skip Connections ក្នុង ResNet** (`out + x`) និង **Skip Connections ក្នុង U-Net** (`torch.cat([dec, enc], dim=1)`)។ ហេតុអ្វីបានជា U-Net ត្រូវការ Skip Connections ដើម្បីបង្កើត Segmentation Mask ឱ្យមានគែមច្បាស់?
4. ម៉ូដែល **ViT-Base/16** ទទួលរូបភាពទំហំ $224 \times 224$ ជាមួយ `patch_size = 16`។
   * ក) តើចំនួន Visual Patch Tokens ($N$) សរុបស្មើប៉ុន្មាន (និងបូក `[CLS]` Token)?
   * ខ) ប្រសិនបើយើងបង្កើនទំហំរូបភាពបញ្ចូលពី $224 \times 224$ ទៅ $448 \times 448$ ($2\times$ តាមជ្រុងនីមួយៗ ដោយរក្សា `patch_size = 16`) តើចំនួន Tokens $N$ កើនប៉ុន្មានដង ហើយបន្ទុកគណនា Self-Attention ($O(N^2)$) កើនប៉ុន្មានដង?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`RuntimeError: Sizes of tensors must match except in dimension 1` ក្នុង U-Net Skip Connection!)៖** និស្សិតម្នាក់បញ្ជូនរូបភាពទំហំសេស `(4, 3, 50, 50)` ចូលក្នុង `MiniUNet` (ផ្នែក ៣.២) ដែលមាន `MaxPool2d(2)` ចំនួន $2$ ដង។ នៅពេល Decoder ធ្វើ `torch.cat([d2, e2], dim=1)` កម្មវិធីលោត Error ភ្លាមៗព្រោះ `d2` មានទំហំ `24x24` ចំណែក `e2` មានទំហំ `25x25`!

* **សំណួរ៖** ហេតុអ្វីបានជាទំហំ `50 -> 25 -> 12 -> 24` បង្កភាពខុសគ្នា $1$ ភីកសែល? តើត្រូវកែសម្រួលបន្ទាត់ `d2 = self.up2(b)` ក្នុង `MiniUNet.forward()` ដោយប្រើ `F.interpolate` យ៉ាងដូចម្តេចដើម្បីឱ្យ U-Net ទទួលរូបភាព **គ្រប់ទំហំ** ដោយមិនគាំង?

**ករណីទី ២ (`NaN` ឬ `0/0` ក្នុង Dice Loss នៅពេលរូបភាពគ្មានវត្ថុគោលដៅ / Empty Mask!)៖** និស្សិតម្នាក់សរសេរ Soft Dice Loss ដោយកំណត់ `smooth = 0.0`។ នៅពេល Batch មួយមានរូបភាពផ្ទៃខាងក្រោយសុទ្ធ (`targets == 0` គ្រប់ភីកសែល) ហើយម៉ូដែលទស្សន៍ទាយត្រូវជិត `0.0` ស្រាប់តែ Loss ផ្ទុះជា `NaN`!

* **សំណួរ៖** ពន្យល់ពីមូលហេតុដែល `smooth = 0.0` បង្កឱ្យមាន `0.0 / 0.0 = NaN` លើ Empty Mask និងតួនាទីនៃការដាក់ `smooth = 1.0` (Laplace Smoothing) ក្នុង Soft Dice Loss។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ Vectorized Pairwise IoU Matrix `(N, M)` ក្នុង PyTorch ដោយគ្មាន `for` loop!)៖**
   * សរសេរអនុគមន៍ `pairwise_iou(boxes1: torch.Tensor, boxes2: torch.Tensor) -> torch.Tensor` ដែលទទួល `boxes1` ទំហំ `(N, 4)` និង `boxes2` ទំហំ `(M, 4)` រួចត្រឡប់ម៉ាទ្រីស IoU ទំហំ `(N, M)` ដោយប្រើ Broadcasting (`[:, None, :]` និង `[None, :, :]`)។
   * ផ្ទៀងផ្ទាត់លើប្រអប់ $A = (0, 0, 10, 10)$ និង $B = (5, 5, 15, 15)$ ថាវាត្រឡប់តម្លៃដូចការគណនាដោយដៃក្នុងសំណួរទ្រឹស្តីទី $1$។
2. **លំហាត់ទី ២ (ហ្វឹកហាត់ `MiniUNet` លើរូបភាពរង្វង់សប្បនិម្មិត ១៥ ជំហាន និងផ្ទៀងផ្ទាត់កំណើន Dice Score!)៖**
   * បង្កើតសំណុំទិន្នន័យសប្បនិម្មិត $16$ រូបភាពទំហំ `(16, 1, 32, 32)` ដែលក្នុងរូបភាពនីមួយៗមានរង្វង់ភ្លឺ $1$ នៅទីតាំងចៃដន្យ (បូក Noise បន្តិច) និង Binary Mask គោលដៅ `(16, 1, 32, 32)`។
   * ហ្វឹកហាត់ `MiniUNet(in_channels=1, num_classes=1, base_ch=8)` ជាមួយ `HybridBCEDiceLoss` និង `AdamW(lr=1e-2)` ចំនួន $25$ ជំហាន រួចបង្ហាញថា **Binary Dice Score** កើនឡើងពីដំបូង ($< 0.30$) ទៅដល់ **$> 0.85$**!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា IoU រវាង $A = (0, 0, 10, 10)$ និង $B = (5, 5, 15, 15)$៖
   * $\text{Area}(A) = 10 \times 10 = 100$, $\text{Area}(B) = 10 \times 10 = 100$។
   * តំបន់ប្រសព្វ៖ $x \in [5, 10]$, $y \in [5, 10] \implies \text{Area}_{\text{inter}} = 5 \times 5 = 25$។
   * $\text{Area}_{\text{union}} = 100 + 100 - 25 = 175$។
   * $\text{IoU}(A, B) = \frac{25}{175} = \frac{1}{7} \approx \mathbf{0.1429}$។
   * ដោយសារ $0.1429 < 0.50$, ប្រអប់ $A$ ត្រូវបានចាត់ទុកជា **False Positive (FP)**!
2. ក្នុង NMS៖
   * បើ `iou_threshold` **ទាបពេក (`0.10`)៖** មនុស្ស $2$ នាក់ឈរជិតគ្នាដែលប្រអប់ត្រួតគ្នាត្រឹម $15\%$ នឹងត្រូវលុបបាត់ម្នាក់ (**Recall ធ្លាក់ចុះ — False Negatives កើនឡើង!**)។
   * បើ `iou_threshold` **ខ្ពស់ពេក (`0.95`)៖** ប្រអប់ស្ទួនច្រើនលើវត្ថុតែមួយ (ឧ. ត្រួតគ្នា $80\%$) មិនត្រូវបានលុបចោលទេ (**Precision ធ្លាក់ចុះ — False Positives កើនឡើង!**)។
3. **ResNet Skip Connection** ប្រើ **Addition** (`out + x`) ដើម្បីបង្កើត Gradient Highway កែសម្រួល Residual លើទំហំលំហដូចគ្នា។ ចំណែក **U-Net Skip Connection** ប្រើ **Channel Concatenation** (`torch.cat([dec, enc], dim=1)`) ដើម្បីផ្ទេរព័ត៌មានលម្អិតទីតាំងភីកសែល (High-Resolution Spatial Details) ពី Encoder ដែលបាត់បង់ពេលធ្វើ `MaxPool` មកឱ្យ Decoder វិញ ដើម្បីគូសគែម Segmentation Mask បានមុតច្បាស់!
4. ការគណនា ViT-Base/16៖
   * **ក)** $224 / 16 = 14 \implies N = 14 \times 14 = \mathbf{196}$ Visual Patches (បូក `[CLS]` Token សរុប **$197$ Tokens**)។
   * **ខ)** នៅទំហំ $448 \times 448$: $448 / 16 = 28 \implies N' = 28 \times 28 = 784$ Patches (**កើន $4\times$** នៃ $196$)។ ដោយសារ Self-Attention មានភាពស្មុគស្មាញ $O(N^2)$, បន្ទុកគណនានឹងកើនឡើង $4^2 = \mathbf{16\times}$!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (U-Net Odd Spatial Size Mismatch)៖** `MaxPool2d(2)` បង្គត់ចុះ (`floor(25 / 2) = 12`) ហើយ `ConvTranspose2d(stride=2)` គុណនឹង $2$ (`12 * 2 = 24 != 25`) ធ្វើឱ្យ `torch.cat` លោត Error! **ដំណោះស្រាយ៖** ពិនិត្យទំហំ និងតម្រឹម `d2` ឱ្យត្រូវនឹង `e2.shape[2:]` ដោយ `F.interpolate` មុនពេល `torch.cat`៖
   ```python
   if d2.shape[2:] != e2.shape[2:]:
       d2 = F.interpolate(d2, size=e2.shape[2:], mode="bilinear", align_corners=False)
   d2 = self.dec2(torch.cat([d2, e2], dim=1))
   ```
2. **ករណីទី ២ (`smooth = 0.0` លើ Empty Mask)៖** នៅពេល `targets = 0` និង `probs -> 0` ទាំងភាគយក ($2\sum p_i y_i$) និងភាគបែង ($\sum p_i + \sum y_i$) ក្លាយជា `0.0` បង្កជា `0/0 = NaN` (ឬក្រាដ្យង់ផ្ទុះ)។ ការបូក **`smooth = 1.0`** ធានាថាភាគបែង $\ge 1.0$ ជានិច្ច ហើយលើ Empty Mask ដែលម៉ូដែលទស្សន៍ទាយត្រូវ (`probs = 0`) វាផ្តល់ $\text{Dice} = \frac{0 + 1}{0 + 0 + 1} = 1.0 \implies \text{Loss} = 0.0$ យ៉ាងត្រឹមត្រូវ!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Vectorized Pairwise IoU Matrix (N, M) ---
def pairwise_iou(boxes1: torch.Tensor, boxes2: torch.Tensor) -> torch.Tensor:
    """គណនាម៉ាទ្រីស IoU ទំហំ (N, M) រវាង boxes1 (N, 4) និង boxes2 (M, 4) ដោយគ្មាន Loop។"""
    # Broadcasting: (N, 1, 2) vs (1, M, 2) -> (N, M, 2)
    lt = torch.maximum(boxes1[:, None, :2], boxes2[None, :, :2])  # left-top (x1, y1)
    rb = torch.minimum(boxes1[:, None, 2:], boxes2[None, :, 2:])  # right-bottom (x2, y2)

    wh = torch.clamp(rb - lt, min=0.0)                            # (N, M, 2)
    inter = wh[:, :, 0] * wh[:, :, 1]                             # (N, M)

    area1 = torch.clamp(boxes1[:, 2] - boxes1[:, 0], min=0.0) * torch.clamp(boxes1[:, 3] - boxes1[:, 1], min=0.0)
    area2 = torch.clamp(boxes2[:, 2] - boxes2[:, 0], min=0.0) * torch.clamp(boxes2[:, 3] - boxes2[:, 1], min=0.0)
    union = area1[:, None] + area2[None, :] - inter + 1e-8
    return inter / union

b1 = torch.tensor([[0.0, 0.0, 10.0, 10.0], [20.0, 20.0, 30.0, 30.0]])
b2 = torch.tensor([[5.0, 5.0, 15.0, 15.0], [0.0, 0.0, 10.0, 10.0]])
iou_mat = pairwise_iou(b1, b2)

print("=== Lab 1: Vectorized Pairwise IoU Matrix (2x2) ===")
print(iou_mat.round(decimals=4))
print(f"Check Box A vs B == 1/7 (~0.1429): {torch.isclose(iou_mat[0, 0], torch.tensor(1.0 / 7.0)).item()}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ហ្វឹកហាត់ MiniUNet លើ Synthetic Circle Masks ---
torch.manual_seed(42)
B, H, W = 16, 32, 32
yy, xx = torch.meshgrid(torch.arange(H), torch.arange(W), indexing="ij")

imgs_list, masks_list = [], []
for _ in range(B):
    cx = float(torch.randint(8, 24, (1,)).item())
    cy = float(torch.randint(8, 24, (1,)).item())
    radius = float(torch.randint(4, 8, (1,)).item())
    mask = (((xx - cx) ** 2 + (yy - cy) ** 2) <= radius ** 2).float()
    img = mask * 1.5 + torch.randn(H, W) * 0.35
    imgs_list.append(img.unsqueeze(0))
    masks_list.append(mask.unsqueeze(0))

X_seg = torch.stack(imgs_list)   # (16, 1, 32, 32)
Y_seg = torch.stack(masks_list)  # (16, 1, 32, 32)

unet_lab = MiniUNet(in_channels=1, num_classes=1, base_ch=8)
crit_seg = HybridBCEDiceLoss(smooth=1.0)
opt_seg = torch.optim.AdamW(unet_lab.parameters(), lr=1e-2)

def hard_dice_score(logits: torch.Tensor, targets: torch.Tensor) -> float:
    preds = (torch.sigmoid(logits) >= 0.5).float()
    inter = (preds * targets).sum().item()
    return float((2.0 * inter + 1e-6) / (preds.sum().item() + targets.sum().item() + 1e-6))

print("=== Lab 2: Training MiniUNet on Synthetic Circle Segmentation (25 Steps) ===")
unet_lab.train()
for step in range(1, 26):
    opt_seg.zero_grad(set_to_none=True)
    out_logits = unet_lab(X_seg)
    loss = crit_seg(out_logits, Y_seg)
    loss.backward()
    opt_seg.step()
    if step in (1, 10, 25):
        print(f"  Step {step:2d}/25 | Hybrid Loss: {loss.item():.4f} | Hard Dice Score: {hard_dice_score(out_logits, Y_seg):.4f}")
```