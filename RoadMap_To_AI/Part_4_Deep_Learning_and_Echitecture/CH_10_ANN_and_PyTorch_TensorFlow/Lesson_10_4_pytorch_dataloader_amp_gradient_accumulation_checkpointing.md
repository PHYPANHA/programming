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

### មេរៀនទី ១០.៤៖ វិស្វកម្ម PyTorch កម្រិតផលិតកម្ម៖ Custom `Dataset`/`DataLoader`, Mixed Precision (AMP), Gradient Accumulation, Checkpointing និង `torch.compile`

*(Production PyTorch Engineering: Custom `Dataset`/`DataLoader`, Mixed Precision Training — FP16/BF16, Gradient Accumulation, Checkpointing, Reproducibility, and `torch.compile`)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`Dataset`, `DataLoader`, `torch.amp`, `GradScaler`, `torch.compile`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាបំពង់ផ្ទុកទិន្នន័យល្បឿនលឿន (High-Throughput Data Pipelines)** ដោយប្រើ Custom `Dataset` (Map-style vs. Iterable-style), `DataLoader` (`num_workers`, `pin_memory`, `persistent_workers`, `drop_last`) និង Custom `collate_fn` សម្រាប់ទិន្នន័យប្រវែងខុសគ្នា (Variable-Length Sequences / NLP)។
2. **ពន្យល់ពីទម្រង់តួលេខទសភាគលើ GPU (`FP32`, `FP16`, `BF16`)** និងអនុវត្ត **Automatic Mixed Precision (AMP)** ជាមួយ **`torch.amp.autocast`** និង **`GradScaler`** ដើម្បីបង្កើនល្បឿនហ្វឹកហាត់ $2\times$–$3\times$ និងសន្សំ GPU VRAM ជិត $50\%$ ដោយមិនបាត់បង់ភាពសុក្រឹត។
3. **អនុវត្តបច្ចេកទេស Gradient Accumulation** ដើម្បីសម្រេចបាន **Effective Batch Size ធំ** ($B_{\text{eff}} = B_{\text{micro}} \times K$) លើ GPU ដែលមាន VRAM មានកំណត់ ដោយមិនភ្លេចការចែក Loss នឹង $K$ (`loss = loss / accum_steps`)។
4. **គ្រប់គ្រង Checkpointing (`state_dict`), Reproducibility និង `torch.compile`** ដើម្បីអាចផ្អាក និងបន្តការហ្វឹកហាត់ឡើងវិញ (Resume Training) ប្រកបដោយសុវត្ថិភាព និងបង្កើនល្បឿន Execution តាម Graph Fusion ក្នុង PyTorch 2.x។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១០.១–១០.៣ យើងបានរៀនពីគណិតវិទ្យា និងស្ថាបត្យកម្មស្នូលនៃបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត។ ប៉ុន្តែនៅពេលឈានដល់ការហ្វឹកហាត់ម៉ូដែលធំៗលើ GPU ពិតប្រាកដ (ឧ. ResNet, ViT ឬ LLMs) វិស្វករ Deep Learning តែងជួបបញ្ហាប្រព័ន្ធធំៗ $3$៖ **(១) GPU ទំនេររង់ចាំទិន្នន័យពី CPU/Disk (Data Starvation)**, **(២) គាំងអស់អង្គចងចាំ GPU VRAM (CUDA Out-of-Memory — OOM)** និង **(៣) ការហ្វឹកហាត់ចំណាយពេលយូរ ឬដាច់ភ្លើងកណ្តាលទីបាត់ទម្ងន់ទាំងអស់**។ មេរៀននេះផ្តល់ឧបករណ៍វិស្វកម្ម PyTorch 2.x កម្រិតផលិតកម្មដើម្បីដោះស្រាយបញ្ហាទាំង $3$ នេះ។

### ២.១ High-Throughput Data Loading: `Dataset`, `DataLoader` និង `collate_fn`

#### ១. Map-style `Dataset` ធៀបនឹង `IterableDataset`
* **Map-style `Dataset` (ប្រើញឹកញាប់បំផុត)៖** ស្នងមរតកពី `torch.utils.data.Dataset` ដោយសរសេរ `__len__()` និង `__getitem__(idx)`។ វាគាំទ្រ Random Shuffling (`shuffle=True`) និង Random Indexing។ *ស្តង់ដារវិស្វកម្ម៖* ផ្ទុកតែ **ផ្លូវឯកសារ (File Paths/Metadata)** ក្នុង `__init__()` ហើយអានរូបភាព/អត្ថបទពី Disk តែពេលហៅ `__getitem__(idx)` (Lazy Loading) ដើម្បីកុំឱ្យពេញ RAM!
* **`IterableDataset` (Streaming)៖** សរសេរ `__iter__()` ដោយប្រើ `yield` (មេរៀន ៤.២) សម្រាប់ទិន្នន័យខ្នាត Terabytes ដែលហូរពី Cloud Storage (S3/Parquet Shards) មិនអាចដឹង `len()` ជាមុនបាន។

#### ២. ប៉ារ៉ាម៉ែត្របង្កើនល្បឿនសំខាន់ៗនៃ `DataLoader`
```
  [Disk / SSD] ──(num_workers > 0: Parallel CPU Processes)──► [Pinned RAM (pin_memory=True)]
                                                                       │ (Fast DMA Transfer, non_blocking=True)
                                                                       ▼
                                                              [GPU VRAM -> Tensor Cores]
```

| ប៉ារ៉ាម៉ែត្រ `DataLoader` | តួនាទីវិស្វកម្ម | ការណែនាំសម្រាប់ Production GPU |
| :--- | :--- | :--- |
| **`num_workers`** | ចំនួន CPU Sub-processes អាន និងបំប្លែងទិន្នន័យស្របគ្នាជាមុន (Prefetching) | កំណត់ $2$–$8$ (អាស្រ័យលើ CPU Cores; កំណត់ `0` ពេល Debug) |
| **`pin_memory=True`** | ផ្ទុក Batch ក្នុង Page-Locked RAM ដើម្បីផ្ទេរទៅ GPU តាម DMA លឿនជាងមុន $2\times$ | បើក **`True`** ជានិច្ចពេលហ្វឹកហាត់លើ CUDA GPU (ភ្ជាប់ជាមួយ `.to(device, non_blocking=True)`) |
| **`persistent_workers=True`** | រក្សាទុក Worker Processes ឱ្យនៅរស់ឆ្លងកាត់ Epochs (មិនបិទបើកថ្មីរាល់ Epoch) | បើក **`True`** នៅពេល `num_workers > 0` |
| **`drop_last=True`** | បោះចោល Batch ចុងក្រោយបើមានចំនួនគំរូតិចជាង `batch_size` | ដាក់ **`True`** លើ Training Loader ដើម្បីការពារ `BatchNorm` Crash ពេល Batch ចុងក្រោយសល់ $1$ គំរូ! |
| **`collate_fn`** | អនុគមន៍ផ្គុំ List នៃគំរូ $B$ ទៅជា Batch Tensor តែមួយ | ចាំបាច់បំផុតសម្រាប់ **NLP / Audio** (ធ្វើ Dynamic Padding ឱ្យប្រយោគប្រវែងខុសគ្នាមានប្រវែងស្មើគ្នាក្នុង Batch!) |

---

### ២.២ ការហ្វឹកហាត់ Mixed Precision (AMP: `FP32` vs `FP16` vs `BF16`)

តាមលំនាំដើម PyTorch គណនាជា **`FP32` (32-bit Single Precision)**។ ប៉ុន្តែ GPU ទំនើប (NVIDIA Volta/Ampere/Hopper/Blackwell Tensor Cores) មានសមត្ថភាពគណនា **16-bit Matrix Multiplication** លឿនជាង FP32 ពី **$2\times$ ដល់ $8\times$** និងប្រើអង្គចងចាំ VRAM ត្រឹម **ពាក់កណ្តាល ($50\%$)**!

#### ប្រៀបធៀបរចនាសម្ព័ន្ធប៊ីត (IEEE 754 Floating-Point Formats)

| ទម្រង់ | ទំហំ | Sign Bit | Exponent Bits (ដែនតម្លៃ / Range) | Mantissa Bits (ភាពសុក្រឹត / Precision) | លក្ខណៈសំខាន់ក្នុង Deep Learning |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **`FP32`** | $32$-bit | $1$ | $8$ ($\sim 10^{-38}$ ដល់ $10^{38}$) | $23$ | ស្តង់ដារខ្ពស់បំផុត (ប្រើសម្រាប់ Master Weights & Loss) តែយឺត និងស៊ី VRAM |
| **`FP16`** | $16$-bit | $1$ | **$5$** ($\sim 6 \times 10^{-5}$ ដល់ $65,504$) | $10$ | លឿនខ្លាំង ប៉ុន្តែដែនតម្លៃតូច $\implies$ **ងាយ Overflow (`inf`) ឬ Gradient Underflow (`0.0`)!** ត្រូវការ **`GradScaler`**! |
| **`BF16`** *(Brain Float 16)* | $16$-bit | $1$ | **$8$** ($\sim 10^{-38}$ ដល់ $10^{38}$ — ដូច FP32!) | $7$ | **ស្តង់ដារដាច់ខាតសម្រាប់ LLMs ទំនើប!** មានដែនតម្លៃធំដូច FP32 $\implies$ **មិនងាយ Overflow និងមិនចាំបាច់ប្រើ `GradScaler` ទេ!** |

#### របៀបដំណើរការនៃ Automatic Mixed Precision (`torch.amp.autocast` + `GradScaler`)
1. **`autocast`៖** បំប្លែងប្រមាណវិធីធ្ងន់ៗដូច `nn.Linear` និង `nn.Conv2d` ទៅរត់ជា `BF16`/`FP16` ដោយស្វ័យប្រវត្តិ ខណៈរក្សាប្រមាណវិធីរសើបដូច `Softmax`, `LayerNorm`, `CrossEntropyLoss` និង Master Weights ឱ្យនៅជា **`FP32`** ដើម្បីរក្សាស្ថិរភាពតួលេខ!
2. **`GradScaler` (Dynamic Loss Scaling សម្រាប់ `FP16`)៖** ដោយសារក្រាដ្យង់តូចៗ ($\sim 10^{-6}$) នឹងរលាយក្លាយជា `0.0` ក្នុង `FP16` (Underflow), `GradScaler` គុណតម្លៃ Loss នឹងកត្តាធំមួយ $S$ (ឧ. $S = 65536$) មុនពេល `.backward()` ដើម្បីរុញក្រាដ្យង់ឱ្យស្ថិតក្នុងដែនសុវត្ថិភាពនៃ `FP16` រួចចែកត្រឡប់នឹង $S$ (`scaler.unscale_(optimizer)`) មុនពេលធ្វើ Gradient Clipping និង `scaler.step(optimizer)`! *(ប្រសិនបើរកឃើញ `inf`/`NaN` វានឹងរំលង Step នោះដោយស្វ័យប្រវត្តិ ហើយបន្ថយ $S$ ចុះពាក់កណ្តាល)*។

---

### ២.៣ Gradient Accumulation (ការហ្វឹកហាត់ Large Batch Size លើ GPU តូច)

ឧបមាថាការហ្វឹកហាត់ម៉ូដែលមួយត្រូវការ **Effective Batch Size** $B_{\text{eff}} = 128$ ដើម្បីឱ្យក្រាដ្យង់មានលំនឹងល្អ ប៉ុន្តែ GPU របស់អ្នកមាន VRAM ត្រឹម $8\text{ GB}$ ដែលអាចផ្ទុកបានត្រឹម **Micro-Batch Size** $B_{\text{micro}} = 32$ ប៉ុណ្ណោះ។

**ដំណោះស្រាយ — Gradient Accumulation ($K = 4$ ជំហាន)៖**
ដោយសារ PyTorch **បូកបង្គរ (Accumulate)** ក្រាដ្យង់ចូលក្នុង `.grad` ជាលំនាំដើម យើងអាចរត់ Forward + Backward ចំនួន $K$ Micro-Batches ជាប់ៗគ្នា **ដោយមិនទាន់ហៅ `optimizer.step()` និង `optimizer.zero_grad()`** រួចទើប Update ទម្ងន់ម្តងនៅជំហានទី $K$៖

$$
B_{\text{eff}} = B_{\text{micro}} \times K, \qquad \mathcal{L}_{\text{scaled}} = \frac{\mathcal{L}_{\text{micro}}}{K}
$$

$$\nabla_{\boldsymbol{\theta}} \mathcal{L}_{\text{eff}} = \frac{1}{K}\sum_{k=1}^{K} \nabla_{\boldsymbol{\theta}} \mathcal{L}_{\text{micro}}^{(k)} = \sum_{k=1}^{K} \nabla_{\boldsymbol{\theta}} \left(\frac{\mathcal{L}_{\text{micro}}^{(k)}}{K}\right)$$

> **កំហុសដែលវិស្វករភ្លេចញឹកញាប់បំផុតទាំង ២ ក្នុង Gradient Accumulation៖**
> 1. **ភ្លេចចែក Loss នឹង $K$ (`loss = criterion(...) / accum_steps`)៖** បើមិនចែក ក្រាដ្យង់សរុបនឹងធំជាងធម្មតា $K$ ដង (ស្មើនឹងការគុណ Learning Rate នឹង $K$!)។
> 2. **ភ្លេច Flush ក្រាដ្យង់ដែលនៅសល់ចុងបញ្ចប់នៃ Epoch** (ប្រសិនបើចំនួន Batches សរុបក្នុង `DataLoader` មិនចែកដាច់នឹង $K$ ត្រូវពិនិត្យ `if (step + 1) % accum_steps == 0 or (step + 1) == len(loader):`)!

---

### ២.៤ Checkpointing (`state_dict`), Reproducibility និង `torch.compile`

#### ១. ការរក្សាទុកម៉ូដែល៖ `state_dict()` ធៀបនឹង `torch.save(model)`
* ❌ **ហាមប្រើ `torch.save(model, "model.pt")`!** វាប្រើ Python `pickle` ចងភ្ជាប់ទៅនឹងឈ្មោះឯកសារ និងរចនាសម្ព័ន្ធ Directory — បើអ្នកប្តូរឈ្មោះថត ឬកែកូដ Class នោះឯកសារ `.pt` នឹងផ្ទុកលែងបាន!
* ✅ **ស្តង់ដារផលិតកម្ម (`state_dict` Full Checkpoint)៖** រក្សាទុកតែវចនានុក្រមតង់ស័រ `model.state_dict()` ភ្ជាប់ជាមួយ `optimizer.state_dict()`, `scheduler.state_dict()`, `epoch` និង `best_val_loss` ដើម្បីអាច **Resume Training** បន្តពីចំណុចដែលដាច់ភ្លើងបាន $100\%$ ដោយមិនបាត់បង់ Momentum/Adam States! (ហើយពេលផ្ទុកវិញ ប្រើ `torch.load(path, weights_only=True)` ដើម្បីការពារសុវត្ថិភាព Arbitrary Code Execution)។

#### ២. ការបង្កើនល្បឿនដោយ `torch.compile` (PyTorch 2.x Compiler)
តាមលំនាំដើម PyTorch ដំណើរការតាម **Eager Mode** (ហៅ GPU Kernel ដាច់ដោយឡែកសម្រាប់រាល់ប្រមាណវិធី Python នីមួយៗ ដែលបង្ក Python Overhead និងអាន/សរសេរ VRAM ច្រើនដង)។
ការបន្ថែមតែ $1$ បន្ទាត់ **`model = torch.compile(model)`** ប្រើប្រាស់ **TorchDynamo + TorchInductor** ដើម្បី៖
1. ចាប់យក Computation Graph ដោយស្វ័យប្រវត្តិ (Zero Code Rewrite!)។
2. ធ្វើ **Operator Fusion** (ច្របាច់ប្រមាណវិធីជាប់ៗគ្នាដូច `Linear + Bias + GELU + Residual Add` ចូលជា **GPU Triton Kernel តែ $1$** ដើម្បីកាត់បន្ថយការអាន/សរសេរ VRAM!)។
3. ផ្តល់ល្បឿនលឿនជាង Eager Mode ពី **$30\%$ ដល់ $2\times$** ដោយគ្រាន់តែចំណាយពេល Compile ប៉ុន្មានវិនាទីនៅជំហានទី $1$!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ Custom `Dataset`, Dynamic Padding `collate_fn` និង `DataLoader` (NLP / Sequence Style)

កូដខាងក្រោមបង្ហាញពីរបៀបកសាង Custom `Dataset` សម្រាប់ប្រយោគអត្ថបទដែលមានប្រវែងខុសៗគ្នា និងសរសេរ `collate_fn` ដើម្បីធ្វើ **Dynamic Padding** តាមប្រវែងវែងបំផុតក្នុង Batch នីមួយៗ (សន្សំការគណនាបានច្រើនជាងការ Pad ទៅប្រវែងថេរ $512$ ទាំងអស់!)៖

```python
import torch
from torch.nn.utils.rnn import pad_sequence
from torch.utils.data import DataLoader, Dataset

class VariableLengthTextDataset(Dataset):
    """Custom Map-style Dataset សម្រាប់លំដាប់ Token IDs ដែលមានប្រវែងខុសៗគ្នា។"""

    def __init__(self, sequences: list[list[int]], labels: list[int]) -> None:
        self.sequences = sequences
        self.labels = labels

    def __len__(self) -> int:
        return len(self.sequences)

    def __getitem__(self, idx: int) -> tuple[torch.Tensor, torch.Tensor]:
        return (
            torch.tensor(self.sequences[idx], dtype=torch.long),
            torch.tensor(self.labels[idx], dtype=torch.long),
        )

def dynamic_pad_collate_fn(batch: list[tuple[torch.Tensor, torch.Tensor]]) -> dict[str, torch.Tensor]:
    """ផ្គុំគំរូប្រវែងខុសគ្នាជា Batch Tensor តែមួយដោយធ្វើ Dynamic Padding (pad_id=0) + Attention Mask!"""
    seqs, labels = zip(*batch)
    padded_seqs = pad_sequence(seqs, batch_first=True, padding_value=0)  # Shape: (B, max_len_in_batch)
    attention_mask = (padded_seqs != 0).long()                           # 1 = real token, 0 = padding
    return {
        "input_ids": padded_seqs,
        "attention_mask": attention_mask,
        "labels": torch.stack(labels),
    }

# សាកល្បងលើប្រយោគ 6 ប្រវែងខុសៗគ្នា (Batch Size = 3)
sample_seqs = [[5, 12], [7, 8, 9, 10, 11], [3, 4, 6], [2, 9, 1], [8], [4, 5, 6, 7]]
sample_labels = [0, 1, 0, 1, 0, 1]

ds = VariableLengthTextDataset(sample_seqs, sample_labels)
loader = DataLoader(ds, batch_size=3, shuffle=False, collate_fn=dynamic_pad_collate_fn)

print("=== ១. Custom Dataset + Dynamic Padding collate_fn ===")
for batch_i, batch in enumerate(loader, start=1):
    print(f"Batch {batch_i} -> input_ids shape: {tuple(batch['input_ids'].shape)} | labels: {batch['labels'].tolist()}")
    print(f"  input_ids:\n{batch['input_ids']}")
    print(f"  attention_mask:\n{batch['attention_mask']}\n")
```

---

### ៣.២ Production Training Loop៖ AMP (`autocast` + `GradScaler`), Gradient Accumulation, Checkpointing & Resume

កូដខាងក្រោមជា **Production PyTorch Training Template** ដែលដំណើរការបានរលូនទាំងលើ **CUDA GPU (ប្រើ BF16/FP16 AMP)** និង **CPU** ដោយបង្ហាញពីការផ្សំ Gradient Accumulation, Gradient Clipping, Full Checkpointing និងការផ្ទុកបន្ត (Resume)៖

```python
import random
import tempfile
from pathlib import Path
import numpy as np
import torch
import torch.nn as nn
from torch.utils.data import DataLoader, TensorDataset

def seed_everything(seed: int = 42) -> None:
    """កំណត់ Random Seeds គ្រប់ប្រភពទាំងអស់ដើម្បី Reproducibility។"""
    random.seed(seed)
    np.random.seed(seed)
    torch.manual_seed(seed)
    if torch.cuda.is_available():
        torch.cuda.manual_seed_all(seed)

class ProductionMLP(nn.Module):
    def __init__(self, in_dim: int = 32, hidden_dim: int = 128, num_classes: int = 4) -> None:
        super().__init__()
        self.net = nn.Sequential(
            nn.Linear(in_dim, hidden_dim),
            nn.LayerNorm(hidden_dim),
            nn.GELU(),
            nn.Dropout(0.2),
            nn.Linear(hidden_dim, num_classes),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.net(x)

def save_checkpoint(
    path: Path, model: nn.Module, optimizer: torch.optim.Optimizer, epoch: int, best_loss: float
) -> None:
    """រក្សាទុក Full Checkpoint (state_dict ទាំង Model, Optimizer និង Epoch Metadata)។"""
    torch.save(
        {
            "epoch": epoch,
            "best_val_loss": best_loss,
            "model_state_dict": model.state_dict(),
            "optimizer_state_dict": optimizer.state_dict(),
        },
        path,
    )

def load_checkpoint(
    path: Path, model: nn.Module, optimizer: torch.optim.Optimizer, device: torch.device
) -> tuple[int, float]:
    """ផ្ទុក Checkpoint ដោយសុវត្ថិភាព (weights_only=True) ដើម្បី Resume Training។"""
    ckpt = torch.load(path, map_location=device, weights_only=True)
    model.load_state_dict(ckpt["model_state_dict"])
    optimizer.load_state_dict(ckpt["optimizer_state_dict"])
    return int(ckpt["epoch"]), float(ckpt["best_val_loss"])

# --- រៀបចំបរិស្ថាន Device-Agnostic AMP + Gradient Accumulation ---
seed_everything(42)
device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
use_cuda = device.type == "cuda"
# ប្រើ BF16 បើ GPU គាំទ្រ (Ampere+); បើមិនគាំទ្រប្រើ FP16 ជាមួយ GradScaler
amp_dtype = torch.bfloat16 if (use_cuda and torch.cuda.is_bf16_supported()) else torch.float16
use_grad_scaler = use_cuda and (amp_dtype == torch.float16)

X_data = torch.randn(512, 32)
y_data = torch.randint(0, 4, (512,))
loader = DataLoader(
    TensorDataset(X_data, y_data),
    batch_size=32,          # Micro-Batch Size = 32
    shuffle=True,
    pin_memory=use_cuda,
    drop_last=False,
)

model = ProductionMLP().to(device)
optimizer = torch.optim.AdamW(model.parameters(), lr=3e-3, weight_decay=1e-2)
criterion = nn.CrossEntropyLoss()
scaler = torch.amp.GradScaler("cuda", enabled=use_grad_scaler)

accum_steps = 4  # Effective Batch Size = 32 * 4 = 128!

def train_one_epoch(
    model: nn.Module, loader: DataLoader, optimizer: torch.optim.Optimizer, accum_steps: int
) -> float:
    model.train()
    optimizer.zero_grad(set_to_none=True)  # set_to_none=True លឿនជាង និងសន្សំ VRAM ជាង zero_grad() ធម្មតា!
    running_loss = 0.0
    n_batches = len(loader)

    for step, (xb, yb) in enumerate(loader):
        xb = xb.to(device, non_blocking=use_cuda)
        yb = yb.to(device, non_blocking=use_cuda)

        # ១. Forward Pass ក្នុង AMP autocast context
        with torch.amp.autocast(device_type=device.type, dtype=amp_dtype, enabled=use_cuda):
            logits = model(xb)
            raw_loss = criterion(logits, yb)
            scaled_loss = raw_loss / accum_steps  # ចាំបាច់ត្រូវចែកនឹង accum_steps!

        # ២. Backward Pass (ប្រើ scaler សម្រាប់ FP16 ឬធម្មតាសម្រាប់ BF16/CPU)
        scaler.scale(scaled_loss).backward()
        running_loss += raw_loss.item()

        # ៣. ធ្វើ Optimizer Step រៀងរាល់ accum_steps ឬនៅ Batch ចុងក្រោយនៃ Epoch!
        if (step + 1) % accum_steps == 0 or (step + 1) == n_batches:
            scaler.unscale_(optimizer)  # ត្រូវ unscale មុនធ្វើ Gradient Clipping ជានិច្ច!
            torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
            scaler.step(optimizer)
            scaler.update()
            optimizer.zero_grad(set_to_none=True)

    return running_loss / n_batches

print(f"=== ២. Production Training Loop (Device={device}, AMP={use_cuda}, Eff_Batch={32 * accum_steps}) ===")
with tempfile.TemporaryDirectory() as tmpdir:
    ckpt_path = Path(tmpdir) / "prod_checkpoint.pt"
    best_loss = float("inf")

    for ep in range(1, 4):
        ep_loss = train_one_epoch(model, loader, optimizer, accum_steps=accum_steps)
        if ep_loss < best_loss:
            best_loss = ep_loss
            save_checkpoint(ckpt_path, model, optimizer, epoch=ep, best_loss=best_loss)
        print(f"  Epoch {ep} | Avg Loss: {ep_loss:.4f} | Saved Best Checkpoint ({ckpt_path.stat().st_size / 1024:.1f} KB)")

    # ផ្ទៀងផ្ទាត់ការ Resume Training ពី Checkpoint (weights_only=True)
    resumed_model = ProductionMLP().to(device)
    resumed_opt = torch.optim.AdamW(resumed_model.parameters(), lr=3e-3, weight_decay=1e-2)
    last_ep, loaded_best = load_checkpoint(ckpt_path, resumed_model, resumed_opt, device)
    print(f"  Resumed successfully from Epoch {last_ep} (Best Loss: {loaded_best:.4f})!")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **`Dataset` & `DataLoader`:** ប្រើ Lazy Loading ក្នុង `__getitem__`, កំណត់ `num_workers > 0`, `pin_memory=True`, `persistent_workers=True` ដើម្បីកុំឱ្យ GPU រង់ចាំទិន្នន័យ និងប្រើ **`collate_fn`** សម្រាប់ Dynamic Padding លើលំដាប់អត្ថបទ។
* **Mixed Precision (AMP):** ប្រើ `torch.amp.autocast` ដើម្បីរត់ Matrix Ops ជា **`BF16`** (ស្តង់ដារ LLMs មិនបាច់ប្រើ `GradScaler`) ឬ **`FP16` + `GradScaler`** (ត្រូវហៅ `scaler.unscale_(optimizer)` មុន Gradient Clipping) ដើម្បីបង្កើនល្បឿន $2\times$–$3\times$ និងសន្សំ VRAM $50\%$។
* **Gradient Accumulation:** សម្រេចបាន $B_{\text{eff}} = B_{\text{micro}} \times K$ លើ GPU តូច ដោយ **ចែក Loss នឹង $K$**, រត់ `.backward()` $K$ ដង និងហៅ `optimizer.step()` + `optimizer.zero_grad(set_to_none=True)` នៅជំហានទី $K$ និងជំហានចុងក្រោយនៃ Epoch។
* **Checkpointing & `torch.compile`:** រក្សាទុក Full Checkpoint (`model.state_dict()` + `optimizer.state_dict()` + `epoch`), ផ្ទុកដោយ `weights_only=True` និងប្រើ **`torch.compile(model)`** សម្រាប់ Operator Fusion ក្នុង PyTorch 2.x។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីភាពខុសគ្នាដ៏សំខាន់បំផុតរវាង **`FP16`** និង **`BF16` (Brain Float 16)** លើចំនួន Exponent Bits និង Mantissa Bits។ ហេតុអ្វីបានជាការហ្វឹកហាត់ជាមួយ `FP16` ត្រូវការ **`GradScaler`** ខណៈ `BF16` មិនចាំបាច់?
2. ហេតុអ្វីបានជាការប្រើ **`torch.save(model.state_dict(), "ckpt.pt")`** ល្អជាង `torch.save(model, "model.pt")` ក្នុងវិស្វកម្មផលិតកម្ម? ហើយហេតុអ្វីការ Resume Training ត្រូវរក្សាទុក `optimizer.state_dict()` ផងដែរ?
3. ក្នុង `DataLoader` ពន្យល់ពីតួនាទីនៃ **`pin_memory=True`**, **`num_workers=4`** និងមូលហេតុដែលគួរដាក់ **`drop_last=True`** លើ Training DataLoader នៅពេលស្ថាបត្យកម្មមានស្រទាប់ `BatchNorm1d`។
4. តើ **`torch.compile(model)`** បង្កើនល្បឿន PyTorch ដោយរបៀបណា (Operator Fusion)? ហេតុអ្វីបានជាជំហានហ្វឹកហាត់ទី $1$ ក្រោយ `torch.compile` ដំណើរការយឺតជាងធម្មតា ប៉ុន្តែជំហានទី $2$ តទៅលឿនជាង Eager Mode ច្រើន?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Gradient Accumulation ភ្លេចចែក Loss នឹង `accum_steps` និងភ្លេច Flush ចុង Epoch!)៖** និស្សិតម្នាក់សរសេរ Gradient Accumulation ($K = 4$) ដូចខាងក្រោម ប៉ុន្តែម៉ូដែលរៀនខុសប្រក្រតី (ក្រាដ្យង់ធំជាងធម្មតា $4$ ដង) ហើយនៅពេល `len(loader) = 10` បាច់ចុងក្រោយទាំង $2$ ត្រូវបានបោះចោលមិនបាន Update ទម្ងន់ឡើយ៖

```python
accum_steps = 4
for step, (xb, yb) in enumerate(loader):
    loss = criterion(model(xb), yb)   # កំហុសទី ១
    loss.backward()
    if (step + 1) % accum_steps == 0: # កំហុសទី ២ (ពេល len(loader)=10, ជំហាន 9 & 10 មិនបាន step!)
        optimizer.step()
        optimizer.zero_grad()
```

* **សំណួរ៖** ពន្យល់ពីកំហុសទាំង $2$ និងសរសេរកូដកែសម្រួលឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (ភ្លេច `scaler.unscale_(optimizer)` មុនធ្វើ Gradient Clipping ក្នុង `FP16` AMP!)៖** វិស្វករម្នាក់ហ្វឹកហាត់ម៉ូដែលជាមួយ `FP16` + `GradScaler` ហើយហៅ `clip_grad_norm_(model.parameters(), max_norm=1.0)` **ដោយផ្ទាល់មុន `scaler.unscale_`** ធ្វើឱ្យម៉ូដែលរៀនយឺតខ្លាំងស្ទើរជាប់គាំង!

* **សំណួរ៖** ឧបមាថា `GradScaler` កំពុងប្រើ Scale Factor $S = 65536$។ ប្រសិនបើអ្នកធ្វើ Clipping លើក្រាដ្យង់ដែលគុណនឹង $65536$ រួច (`max_norm = 1.0`) តើក្រោយពេល `scaler.step()` ចែកត្រឡប់នឹង $65536$ តម្លៃក្រាដ្យង់ពិតប្រាកដនឹងនៅសល់ប៉ុន្មាន? ចូរបង្ហាញលំដាប់កូដត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ផ្ទៀងផ្ទាត់គណិតវិទ្យាថា Gradient Accumulation ស្មើនឹង Full Batch ១០០%!)៖**
   * បង្កើតម៉ូដែល `nn.Linear(10, 2)` ចំនួន $2$ ដែលមានទម្ងន់ដំបូង **ដូចគ្នាបេះបិទ** (`model_full` និង `model_accum`) និងទិន្នន័យ `X` ទំហំ `(64, 10)`, `y` ទំហំ `(64,)`។
   * **(ក)** ហ្វឹកហាត់ `model_full` ១ ជំហានលើ Batch ពេញ `(64, 10)` ដោយ `nn.CrossEntropyLoss(reduction="mean")`។
   * **(ខ)** ហ្វឹកហាត់ `model_accum` ដោយបំបែក `X` ជា $4$ Micro-Batches ទំហំ `16` ហើយប្រើ Gradient Accumulation (`loss / 4`).
   * ផ្ទៀងផ្ទាត់ដោយ **`torch.allclose`** ថាក្រាដ្យង់ `.weight.grad` និង `.bias.grad` នៃ `model_accum` ស្មើនឹង `model_full` បេះបិទ!
2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់ `FP16` vs `BF16` Overflow/Underflow Limits ដោយ PyTorch)៖**
   * សរសេរកូដ PyTorch សាកល្បងបម្លែងតម្លៃធំ (`100_000.0`) និងតម្លៃតូច (`1e-7`) ទៅជា `torch.float32`, `torch.float16` និង `torch.bfloat16`។
   * បង្ហាញលទ្ធផលដើម្បីឃើញផ្ទាល់ភ្នែកថា `float16` ផ្ទុះជា `inf` លើ `100_000.0` និងរលាយជា `0.0` លើ `1e-7` ខណៈ **`bfloat16`** រក្សាតម្លៃទាំងពីរបានយ៉ាងសុវត្ថិភាព!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **`FP16`** មាន $5$ Exponent Bits (ដែនតម្លៃតូចត្រឹម $\approx 6 \times 10^{-5}$ ដល់ $65,504$) និង $10$ Mantissa Bits ចំណែក **`BF16`** មាន **$8$ Exponent Bits** (ដែនតម្លៃធំដូច `FP32` គឺ $\sim 10^{-38}$ ដល់ $10^{38}$) និង $7$ Mantissa Bits។ ដោយសារ `FP16` ងាយ Underflow (ក្រាដ្យង់តូចជាង $6 \times 10^{-5}$ ក្លាយជា $0$) ទើបត្រូវការ **`GradScaler`** គុណពង្រីក Loss ជាមុន ចំណែក `BF16` មានដែនតម្លៃធំដូច `FP32` ទើបមិនចាំបាច់ប្រើ `GradScaler` ឡើយ។
2. `model.state_dict()` រក្សាទុកតែវចនានុក្រមតង់ស័រទម្ងន់ មិនជាប់ចំណងជាមួយរចនាសម្ព័ន្ធ Class/File Path ដូច `pickle` ទេ ហើយអាចផ្ទុកដោយសុវត្ថិភាពតាម `weights_only=True`។ ការរក្សាទុក `optimizer.state_dict()` ចាំបាច់សម្រាប់ Resume Training ព្រោះ Optimizers ដូច AdamW រក្សាទុក Running Moments ($\mathbf{m}_t, \mathbf{v}_t$) — បើមិនរក្សាទុក ការបន្តហ្វឹកហាត់នឹងបាត់បង់ Momentum ហើយបង្ក Loss Spike!
3. `num_workers=4` ប្រើ CPU Sub-processes ទាញទិន្នន័យជាមុនស្របគ្នា; `pin_memory=True` ប្រើ Page-Locked RAM ដើម្បីផ្ទេរទិន្នន័យទៅ GPU តាម DMA លឿនជាងមុន; `drop_last=True` ការពារកុំឱ្យ Batch ចុងក្រោយសល់តែ $1$ គំរូ ដែលធ្វើឱ្យ `BatchNorm1d` លោត `ValueError` (ព្រោះគណនាវ៉ារ្យង់លើ $1$ គំរូមិនបាន)។
4. `torch.compile(model)` ចាប់យក Computation Graph ហើយធ្វើ **Operator Fusion** ផ្គុំប្រមាណវិធីជាប់គ្នាជា GPU Kernel តែ $1$ ដើម្បីកាត់បន្ថយការអាន/សរសេរ VRAM និង Python Overhead។ ជំហានទី $1$ យឺតព្រោះត្រូវចំណាយពេល Compile កូដម៉ាស៊ីន (Just-In-Time Compilation) តែជំហានទី $2$ តទៅប្រើ Kernel ដែល Compile រួច ទើបលឿនជាង Eager Mode ច្រើន។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Gradient Accumulation Bugs)៖**
   * *កំហុសទី ១៖* មិនបានចែក `loss / accum_steps` ធ្វើឱ្យក្រាដ្យង់សរុបធំជាងធម្មតា $4\times$។
   * *កំហុសទី ២៖* មិនបានពិនិត្យ Batch ចុងក្រោយនៃ Epoch (`(step + 1) == len(loader)`) ធ្វើឱ្យក្រាដ្យង់នៃ Batches ទី $9$ និងទី $10$ មិនត្រូវបាន Update និងបន្តហូរចូល Epoch បន្ទាប់!
   * **កូដកែសម្រួល៖**
     ```python
     optimizer.zero_grad(set_to_none=True)
     for step, (xb, yb) in enumerate(loader):
         loss = criterion(model(xb), yb) / accum_steps
         loss.backward()
         if (step + 1) % accum_steps == 0 or (step + 1) == len(loader):
             optimizer.step()
             optimizer.zero_grad(set_to_none=True)
     ```
2. **ករណីទី ២ (Missing `scaler.unscale_`)៖** ប្រសិនបើ Clip ក្រាដ្យង់ដែលគុណនឹង $65536$ មកត្រឹម `1.0` នោះនៅពេល `scaler.step()` ចែកត្រឡប់នឹង $65536$, ក្រាដ្យង់ពិតប្រាកដនឹងធ្លាក់ចុះមកត្រឹម $\frac{1.0}{65536} \approx \mathbf{1.5 \times 10^{-5}}$ ធ្វើឱ្យម៉ូដែលស្ទើរតែលែងរៀន! លំដាប់ត្រឹមត្រូវ៖ `scaler.scale(loss).backward()` $\to$ **`scaler.unscale_(optimizer)`** $\to$ `clip_grad_norm_(...)` $\to$ `scaler.step(optimizer)` $\to$ `scaler.update()`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import copy
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ផ្ទៀងផ្ទាត់ Gradient Accumulation == Full Batch ១០០% ---
torch.manual_seed(42)
X = torch.randn(64, 10)
y = torch.randint(0, 2, (64,))
criterion = nn.CrossEntropyLoss(reduction="mean")

model_full = nn.Linear(10, 2)
model_accum = copy.deepcopy(model_full)  # ទម្ងន់ដំបូងដូចគ្នាបេះបិទ!

# (ក) Full Batch (B = 64)
model_full.zero_grad()
criterion(model_full(X), y).backward()

# (ខ) Gradient Accumulation (4 Micro-Batches x 16)
accum_steps = 4
micro_bs = 16
model_accum.zero_grad()
for i in range(accum_steps):
    xb = X[i * micro_bs : (i + 1) * micro_bs]
    yb = y[i * micro_bs : (i + 1) * micro_bs]
    loss = criterion(model_accum(xb), yb) / accum_steps
    loss.backward()

print("=== Lab 1: Gradient Accumulation (4 x 16) vs Full Batch (64) ===")
print(f"Weight Grad Exact Match : {torch.allclose(model_full.weight.grad, model_accum.weight.grad, atol=1e-6)}")
print(f"Bias   Grad Exact Match : {torch.allclose(model_full.bias.grad, model_accum.bias.grad, atol=1e-6)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ FP32 vs FP16 vs BF16 Overflow & Underflow Limits ---
test_vals = [100_000.0, 1e-7, 3.1415926]
print("=== Lab 2: Floating-Point Range & Precision Comparison (FP32 vs FP16 vs BF16) ===")
print(f"{'Original':>12} | {'FP32':>14} | {'FP16':>14} | {'BF16':>14}")
print("-" * 64)
for v in test_vals:
    t32 = torch.tensor(v, dtype=torch.float32).item()
    t16 = torch.tensor(v, dtype=torch.float16).item()
    tbf = torch.tensor(v, dtype=torch.bfloat16).item()
    print(f"{v:12.7g} | {t32:14.7g} | {t16:14.7g} | {tbf:14.7g}")
```