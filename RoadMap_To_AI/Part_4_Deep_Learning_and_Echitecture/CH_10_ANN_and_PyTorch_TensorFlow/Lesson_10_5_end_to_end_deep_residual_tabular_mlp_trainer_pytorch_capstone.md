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

### មេរៀនទី ១០.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១០៖ ការកសាង End-to-End Deep Residual Tabular MLP Trainer ជាមួយ PyTorch

*(Chapter 10 Capstone Lab: Building an End-to-End Deep Residual Tabular MLP with Entity Embeddings, Selective AdamW, AMP, Early Stopping, and Production Artifact Persistence)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`nn.Module`, `nn.Embedding`, `Dataset`, `DataLoader`, `torch.amp`), **Scikit-Learn**, **NumPy**, **Pandas**, `joblib`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ១០ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម Deep Learning ទំនើបសម្រាប់ទិន្នន័យតារាងចម្រុះ (Tabular Deep Learning)** ដោយផ្សំ **Entity Embeddings (`nn.Embedding`)** សម្រាប់ជួរឈរ Categorical មាន Cardinality ខ្ពស់ និង **Pre-Norm Residual MLP Blocks** ($\mathbf{y} = \mathbf{x} + \text{FFN}(\text{LayerNorm}(\mathbf{x}))$)។
2. **សំយោគជំនាញវិស្វកម្ម PyTorch ទាំងអស់នៃជំពូកទី ១០ (មេរៀន ១០.១–១០.៤)** រួមមាន Custom `Dataset`/`DataLoader`, He Initialization, Selective `AdamW` (គ្មាន Weight Decay លើ Biases/Norms/Embeddings), Linear Warmup + Cosine Annealing, Gradient Clipping, Mixed Precision (`torch.amp`) និង Early Stopping។
3. **រៀបចំបំពង់ Preprocessing + PyTorch Inference ដោយគ្មាន Data Leakage និងគ្មាន Training-Serving Skew** (រក្សាទុកទាំង `StandardScaler`, Vocabulary Mappings, Model Hyperparameters និង `model.state_dict()` ជា Production Bundle)។
4. **ធ្វើរោគវិនិច្ឆ័យ និងប្រៀបធៀបសមត្ថភាព** រវាង Deep Residual MLP និងម៉ូដែល GBDT (`HistGradientBoostingClassifier`) លើទិន្នន័យតារាងដូចគ្នា ដើម្បីយល់ច្បាស់ពីភាពខ្លាំង និងពេលណាគួរប្រើ Deep Learning ធៀបនឹង Tree Ensembles។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (Architecture & Theory) — ១.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១០.១–១០.៤ យើងបានរៀនសមាសភាគនីមួយៗនៃ Deep Learning ដាច់ដោយឡែកពីគ្នា។ នៅក្នុងគម្រោងបញ្ចប់ជំពូកទី ១០ នេះ យើងនឹងផ្គុំសមាសភាគទាំងអស់នោះចូលជា **Reusable PyTorch Trainer Framework** តាមស្តង់ដារផលិតកម្ម ដើម្បីដោះស្រាយបញ្ហា **Mixed-Type Tabular Classification** (មានទាំងជួរឈរលេខ ជួរឈរប្រភេទ High-Cardinality និងទិន្នន័យបាត់បង់)។

### ២.១ Entity Embeddings សម្រាប់ទិន្នន័យប្រភេទ (Categorical Features in Deep Learning)

នៅក្នុងម៉ូដែលលីនែអ៊ែរ យើងប្រើ One-Hot Encoding ប៉ុន្តែនៅពេលជួរឈរ `merchant_id` មាន $200$ ប្រភេទ (ឬ `product_id` មាន $50,000$ ប្រភេទ) One-Hot Encoding បង្កើតម៉ាទ្រីស Sparse ធំមហាសាលដែលគ្មានទំនាក់ទំនងអត្ថន័យ។

**Entity Embeddings (`nn.Embedding`)** (Guo & Berkhahn, 2016 — វិធីឈ្នះការប្រកួត Kaggle Rossmann!) ជំនួសប្រភេទនីមួយៗ $c \in \{0, 1, \dots, K\}$ ដោយ **Dense Learnable Vector** $\mathbf{e}_c \in \mathbb{R}^{d_c}$ ដែលរៀនតាម Backpropagation!
* **រូបមន្តកំណត់វិមាត្រ Embedding ($d_c$) តាមស្តង់ដារ Fast.ai / Kaggle៖**
  $$d_c = \min\!\left(50, \; \left\lfloor \frac{K + 1}{2} \right\rfloor\right) \quad \text{ឬ} \quad d_c = \min\!\left(64, \; \left\lceil 1.6 \cdot K^{0.56} \right\rceil\right)$$
* **ការការពារប្រភេទថ្មីក្នុង Production (`<UNK>` Token Index = `0`)៖** យើងតែងតែបម្រុងលេខសន្ទស្សន៍ **`0`** សម្រាប់ **`<UNK>` (Unknown / Unseen Category)** ជានិច្ច ដូច្នេះពេល Production ជួបខេត្ត ឬហាងថ្មីដែលមិនធ្លាប់មានក្នុង Training Set ប្រព័ន្ធនឹងទាញយកវ៉ិចទ័រ `Embedding[0]` ដោយ **មិនគាំងកម្មវិធីឡើយ**!

### ២.២ ស្ថាបត្យកម្ម Pre-Norm Residual Tabular MLP (ResNet-Style MLP)

ការស្រាវជ្រាវស្តីពី Tabular Deep Learning (*Gorishniy et al., NeurIPS 2021 — "Revisiting Deep Learning Models for Tabular Data"*) បង្ហាញថា **Pre-Norm Residual MLP** ផ្តល់លទ្ធផលល្អ និងមានស្ថិរភាពជាង Plain MLP ខ្លាំងណាស់៖

```
  [Categorical IDs: (B, n_cat)]              [Continuous Features: (B, n_num)]
               │                                            │
    nn.Embedding(K_i + 1, d_i)                     StandardScaler + Imputer
               │                                            │
     Concatenate All Embeddings                             │
               └─────────────────────┬──────────────────────┘
                                     ▼
                     Concat Vector [E_1 || ... || X_num]
                                     │
                           Input Projection (Linear)
                                     │
              ┌──────────────────────┴──────────────────────┐
              │  Pre-Norm Residual Block (x N Blocks):      │
              │    h_norm = LayerNorm(h)                    │
              │    delta  = Dropout(Linear(GELU(Linear(h_norm))))
              │    h_out  = h + delta   (Gradient Highway!) │
              └──────────────────────┬──────────────────────┘
                                     ▼
                       Final LayerNorm -> Linear Head
                                     │
                                     ▼
                       Raw Logit (B, 1) -> BCEWithLogitsLoss
```

* **Pre-Norm Residual Block:**
  $$\mathbf{h}^{(l+1)} = \mathbf{h}^{(l)} + \text{Dropout}\!\Big(\mathbf{W}_2^{(l)} \, \text{GELU}\!\big(\mathbf{W}_1^{(l)} \, \text{LayerNorm}(\mathbf{h}^{(l)}) + \mathbf{b}_1^{(l)}\big) + \mathbf{b}_2^{(l)}\Big)$$
* **អត្ថប្រយោជន៍ទាំង ៣៖** (១) តួ $+\mathbf{h}^{(l)}$ បង្កើត Gradient Highway ការពារ Vanishing Gradients, (២) `LayerNorm` មិនអាស្រ័យលើ Batch Size និងដំណើរការដូចគ្នាក្នុង `train()`/`eval()` និង (៣) ស្ថាបត្យកម្មនេះជាគ្រឹះផ្ទាល់នៃ **Feed-Forward Sublayer ក្នុង Transformer Blocks** (ជំពូកទី ១២)!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

កូដខាងក្រោមជា **End-to-End Production PyTorch Capstone System** ដែលដំណើរការបានទាំងលើ **CPU និង CUDA GPU** ដោយបង្ហាញពីលំហូរទាំងមូល៖ ការរៀបចំទិន្នន័យគ្មាន Leakage $\to$ Custom `Dataset`/`DataLoader` $\to$ `TabularResNetMLP` (Entity Embeddings + Pre-Norm Residual Blocks) $\to$ `PyTorchTrainer` (Selective AdamW + Warmup/Cosine + AMP + Early Stopping) $\to$ ការប្រៀបធៀបជាមួយ GBDT និងការរក្សាទុក Production Bundle!

### ៣.១ ការបង្កើតទិន្នន័យតារាងចម្រុះ និង Leak-Free Preprocessor (`TabularPreprocessor`)

```python
import copy
import math
import random
import tempfile
import time
from pathlib import Path
from typing import Any

import joblib
import numpy as np
import pandas as pd
import torch
import torch.nn as nn
from sklearn.ensemble import HistGradientBoostingClassifier
from sklearn.metrics import average_precision_score, roc_auc_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from torch.utils.data import DataLoader, Dataset

def seed_everything(seed: int = 42) -> None:
    random.seed(seed)
    np.random.seed(seed)
    torch.manual_seed(seed)
    if torch.cuda.is_available():
        torch.cuda.manual_seed_all(seed)

# ១. បង្កើតទិន្នន័យតារាងចម្រុះ (N = 6,000, Imbalanced ~18%, មាន High-Cardinality Categoricals & NaN)
def generate_tabular_benchmark_data(n_samples: int = 6_000, seed: int = 42) -> tuple[pd.DataFrame, np.ndarray]:
    rng = np.random.default_rng(seed)
    regions = rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang", "Takeo"], size=n_samples)
    merchants = rng.choice([f"M_{i:03d}" for i in range(80)], size=n_samples)  # 80 ប្រភេទ!
    device_os = rng.choice(["iOS", "Android", "Web", "Desktop"], size=n_samples)

    amount = rng.lognormal(mean=4.2, sigma=0.85, size=n_samples)
    acct_age = rng.uniform(1.0, 1200.0, size=n_samples)
    tx_velocity = rng.exponential(scale=4.0, size=n_samples)
    risk_score = rng.beta(2.0, 5.0, size=n_samples)

    # បញ្ចូល Missing Values 5% លើ amount
    amount_obs = amount.copy()
    amount_obs[rng.random(n_samples) < 0.05] = np.nan

    # Non-Linear + High-Cardinality Interactions
    risky_merchants = {f"M_{i:03d}" for i in range(15)}
    logits = (
        0.55 * np.log1p(amount)
        + 1.65 * np.isin(merchants, list(risky_merchants)).astype(float)
        + 2.80 * risk_score
        + 0.14 * tx_velocity
        - 0.0015 * acct_age
        + 0.90 * ((risk_score > 0.45) & (device_os == "Web")).astype(float)
        - 4.6
    )
    y = (rng.random(n_samples) < 1.0 / (1.0 + np.exp(-logits))).astype(np.int64)

    df = pd.DataFrame({
        "region": regions,
        "merchant": merchants,
        "device_os": device_os,
        "amount": amount_obs,
        "acct_age": acct_age,
        "tx_velocity": tx_velocity,
        "risk_score": risk_score,
    })
    return df, y

# ២. Leak-Free Tabular Preprocessor (បំប្លែង Categoricals -> Integer IDs ដោយ 0=<UNK>, Numericals -> log1p/Median/Scale)
class TabularPreprocessor:
    def __init__(self, cat_cols: list[str], num_cols: list[str]) -> None:
        self.cat_cols = cat_cols
        self.num_cols = num_cols
        self.cat_maps_: dict[str, dict[str, int]] = {}
        self.cat_cardinalities_: list[int] = []
        self.num_medians_: dict[str, float] = {}
        self.scaler_ = StandardScaler()

    def fit(self, df: pd.DataFrame) -> "TabularPreprocessor":
        # បង្កើត Vocabulary Mapping (Index 0 ត្រូវបានបម្រុងទុកសម្រាប់ <UNK> ជានិច្ច!)
        self.cat_maps_ = {}
        self.cat_cardinalities_ = []
        for col in self.cat_cols:
            uniques = sorted(df[col].dropna().astype(str).unique().tolist())
            self.cat_maps_[col] = {val: idx + 1 for idx, val in enumerate(uniques)}
            self.cat_cardinalities_.append(len(uniques) + 1)  # +1 សម្រាប់ <UNK> = 0

        num_df = df[self.num_cols].copy()
        for col in self.num_cols:
            med = float(num_df[col].median())
            self.num_medians_[col] = med
            num_df[col] = num_df[col].fillna(med)

        self.scaler_.fit(num_df.to_numpy(dtype=np.float32))
        return self

    def transform(self, df: pd.DataFrame) -> tuple[np.ndarray, np.ndarray]:
        cat_arrays = []
        for col in self.cat_cols:
            mapping = self.cat_maps_[col]
            # ប្រភេទថ្មីមិនធ្លាប់ឃើញក្នុង Production នឹងទទួល Index 0 (<UNK>) ដោយមិនគាំង!
            ids = df[col].astype(str).map(lambda v: mapping.get(v, 0)).to_numpy(dtype=np.int64)
            cat_arrays.append(ids)
        X_cat = np.column_stack(cat_arrays)

        num_df = df[self.num_cols].copy()
        for col in self.num_cols:
            num_df[col] = num_df[col].fillna(self.num_medians_[col])
        X_num = self.scaler_.transform(num_df.to_numpy(dtype=np.float32)).astype(np.float32)
        return X_cat, X_num

# ៣. Custom PyTorch Dataset សម្រាប់ទិន្នន័យតារាងចម្រុះ (Categorical IDs + Numerical Floats)
class TabularDataset(Dataset):
    def __init__(self, X_cat: np.ndarray, X_num: np.ndarray, y: np.ndarray | None = None) -> None:
        self.X_cat = torch.from_numpy(X_cat).long()
        self.X_num = torch.from_numpy(X_num).float()
        self.y = torch.from_numpy(y).float().unsqueeze(1) if y is not None else None

    def __len__(self) -> int:
        return len(self.X_num)

    def __getitem__(self, idx: int) -> tuple[torch.Tensor, ...]:
        if self.y is None:
            return self.X_cat[idx], self.X_num[idx]
        return self.X_cat[idx], self.X_num[idx], self.y[idx]
```

---

### ៣.២ ស្ថាបត្យកម្ម `TabularResNetMLP` (Entity Embeddings + Pre-Norm Residual Blocks) & `PyTorchTrainer`

```python
class PreNormResidualBlock(nn.Module):
    """Pre-Norm Residual MLP Block: h + Dropout(Linear(GELU(Linear(LayerNorm(h)))))។"""

    def __init__(self, dim: int, hidden_mult: int = 2, dropout: float = 0.2) -> None:
        super().__init__()
        self.norm = nn.LayerNorm(dim)
        self.ffn = nn.Sequential(
            nn.Linear(dim, dim * hidden_mult),
            nn.GELU(),
            nn.Dropout(dropout),
            nn.Linear(dim * hidden_mult, dim),
            nn.Dropout(dropout),
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return x + self.ffn(self.norm(x))

class TabularResNetMLP(nn.Module):
    """Deep Residual Tabular Network ជាមួយ Entity Embeddings សម្រាប់ Categorical Features។"""

    def __init__(
        self,
        cat_cardinalities: list[int],
        num_features: int,
        d_model: int = 128,
        num_blocks: int = 3,
        dropout: float = 0.25,
    ) -> None:
        super().__init__()
        self.embeddings = nn.ModuleList([
            nn.Embedding(num_embeddings=card, embedding_dim=min(32, max(4, (card + 1) // 2)))
            for card in cat_cardinalities
        ])
        total_emb_dim = sum(e.embedding_dim for e in self.embeddings)
        self.emb_dropout = nn.Dropout(dropout * 0.5)

        self.input_proj = nn.Linear(total_emb_dim + num_features, d_model)
        self.blocks = nn.ModuleList([
            PreNormResidualBlock(dim=d_model, hidden_mult=2, dropout=dropout)
            for _ in range(num_blocks)
        ])
        self.final_norm = nn.LayerNorm(d_model)
        self.head = nn.Linear(d_model, 1)  # Raw Logit សម្រាប់ BCEWithLogitsLoss

        self._init_weights()

    def _init_weights(self) -> None:
        for m in self.modules():
            if isinstance(m, nn.Linear):
                nn.init.kaiming_normal_(m.weight, nonlinearity="relu")
                if m.bias is not None:
                    nn.init.zeros_(m.bias)
            elif isinstance(m, nn.Embedding):
                nn.init.normal_(m.weight, mean=0.0, std=0.05)

    def forward(self, x_cat: torch.Tensor, x_num: torch.Tensor) -> torch.Tensor:
        emb_list = [emb(x_cat[:, i]) for i, emb in enumerate(self.embeddings)]
        x_emb = self.emb_dropout(torch.cat(emb_list, dim=-1))
        h = self.input_proj(torch.cat([x_emb, x_num], dim=-1))
        for block in self.blocks:
            h = block(h)
        return self.head(self.final_norm(h))

def build_selective_adamw(model: nn.Module, lr: float = 2e-3, weight_decay: float = 1e-2) -> torch.optim.AdamW:
    """ដាក់ Weight Decay តែលើ Linear Weight Matrices (>=2D); មិនដាក់លើ Biases, LayerNorm និង Embeddings!"""
    decay, no_decay = [], []
    for name, param in model.named_parameters():
        if not param.requires_grad:
            continue
        if param.ndim < 2 or "embeddings" in name:
            no_decay.append(param)
        else:
            decay.append(param)
    return torch.optim.AdamW(
        [{"params": decay, "weight_decay": weight_decay}, {"params": no_decay, "weight_decay": 0.0}],
        lr=lr,
    )

# ៤. Production Trainer (Device-Agnostic AMP + Gradient Clipping + Warmup/Cosine + Early Stopping)
def train_tabular_resnet(
    model: nn.Module,
    train_loader: DataLoader,
    val_loader: DataLoader,
    pos_weight: float,
    epochs: int = 35,
    lr: float = 2e-3,
    patience: int = 7,
) -> tuple[nn.Module, dict[str, Any]]:
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    use_cuda = device.type == "cuda"
    amp_dtype = torch.bfloat16 if (use_cuda and torch.cuda.is_bf16_supported()) else torch.float16
    use_scaler = use_cuda and (amp_dtype == torch.float16)

    model = model.to(device)
    criterion = nn.BCEWithLogitsLoss(pos_weight=torch.tensor([pos_weight], device=device))
    optimizer = build_selective_adamw(model, lr=lr, weight_decay=2e-2)
    scaler = torch.amp.GradScaler("cuda", enabled=use_scaler)

    total_steps = epochs * len(train_loader)
    warmup_steps = int(0.10 * total_steps)

    def lr_lambda(step: int) -> float:
        if step < warmup_steps:
            return float(step + 1) / max(1, warmup_steps)
        prog = float(step - warmup_steps) / max(1, total_steps - warmup_steps)
        return 0.05 + 0.95 * 0.5 * (1.0 + math.cos(math.pi * prog))

    scheduler = torch.optim.lr_scheduler.LambdaLR(optimizer, lr_lambda=lr_lambda)

    best_val_auc = -1.0
    best_state = copy.deepcopy(model.state_dict())
    best_epoch = 0
    no_improve = 0

    for ep in range(1, epochs + 1):
        model.train()
        for x_cat, x_num, yb in train_loader:
            x_cat = x_cat.to(device, non_blocking=use_cuda)
            x_num = x_num.to(device, non_blocking=use_cuda)
            yb = yb.to(device, non_blocking=use_cuda)

            optimizer.zero_grad(set_to_none=True)
            with torch.amp.autocast(device_type=device.type, dtype=amp_dtype, enabled=use_cuda):
                loss = criterion(model(x_cat, x_num), yb)

            scaler.scale(loss).backward()
            scaler.unscale_(optimizer)
            torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
            scaler.step(optimizer)
            scaler.update()
            scheduler.step()

        # Validation Pass (model.eval() + torch.no_grad())
        model.eval()
        val_probs, val_targets = [], []
        with torch.no_grad():
            for x_cat, x_num, yb in val_loader:
                logits = model(x_cat.to(device), x_num.to(device))
                val_probs.append(torch.sigmoid(logits).cpu().numpy())
                val_targets.append(yb.numpy())
        y_v_prob = np.vstack(val_probs).ravel()
        y_v_true = np.vstack(val_targets).ravel()
        val_auc = float(roc_auc_score(y_v_true, y_v_prob))

        if val_auc > best_val_auc + 1e-4:
            best_val_auc = val_auc
            best_epoch = ep
            best_state = copy.deepcopy(model.state_dict())
            no_improve = 0
        else:
            no_improve += 1
            if no_improve >= patience:
                break

    model.load_state_dict(best_state)
    return model, {"best_epoch": best_epoch, "best_val_auc": best_val_auc, "device": str(device)}
```

---

### ៣.៣ End-to-End Execution: ប្រៀបធៀប Deep ResNet MLP ធៀបនឹង GBDT និងការរក្សាទុក Production Bundle

```python
if __name__ == "__main__":
    seed_everything(42)
    cat_cols = ["region", "merchant", "device_os"]
    num_cols = ["amount", "acct_age", "tx_velocity", "risk_score"]

    df_all, y_all = generate_tabular_benchmark_data(n_samples=6_000, seed=42)

    # បំបែកជា 3 ផ្នែកដាច់ដោយឡែក៖ Train (60%), Val (20% សម្រាប់ Early Stopping), Test (20% Locked!)
    df_tr, df_tmp, y_tr, y_tmp = train_test_split(df_all, y_all, test_size=0.40, stratify=y_all, random_state=42)
    df_val, df_te, y_val, y_te = train_test_split(df_tmp, y_tmp, test_size=0.50, stratify=y_tmp, random_state=42)

    # Fit Preprocessor តែលើ Train Set ប៉ុណ្ណោះ (គ្មាន Data Leakage!)
    prep = TabularPreprocessor(cat_cols=cat_cols, num_cols=num_cols).fit(df_tr)
    Xc_tr, Xn_tr = prep.transform(df_tr)
    Xc_val, Xn_val = prep.transform(df_val)
    Xc_te, Xn_te = prep.transform(df_te)

    train_loader = DataLoader(TabularDataset(Xc_tr, Xn_tr, y_tr), batch_size=64, shuffle=True, drop_last=False)
    val_loader = DataLoader(TabularDataset(Xc_val, Xn_val, y_val), batch_size=256, shuffle=False)
    test_loader = DataLoader(TabularDataset(Xc_te, Xn_te), batch_size=256, shuffle=False)

    # ១. ហ្វឹកហាត់ Deep Residual Tabular MLP ជាមួយ PyTorch
    pos_w = float(np.sum(y_tr == 0) / np.sum(y_tr == 1))
    model_cfg = {
        "cat_cardinalities": prep.cat_cardinalities_,
        "num_features": len(num_cols),
        "d_model": 128,
        "num_blocks": 3,
        "dropout": 0.25,
    }
    resnet_mlp = TabularResNetMLP(**model_cfg)
    n_params = sum(p.numel() for p in resnet_mlp.parameters() if p.requires_grad)

    t0 = time.perf_counter()
    resnet_mlp, info = train_tabular_resnet(
        resnet_mlp, train_loader, val_loader, pos_weight=pos_w, epochs=35, lr=2e-3, patience=7
    )
    t_dl = time.perf_counter() - t0

    # វាយតម្លៃលើ Locked Hold-out Test Set
    device = torch.device(info["device"])
    resnet_mlp.eval()
    dl_probs_list = []
    with torch.no_grad():
        for xc, xn in test_loader:
            dl_probs_list.append(torch.sigmoid(resnet_mlp(xc.to(device), xn.to(device))).cpu().numpy())
    dl_te_probs = np.vstack(dl_probs_list).ravel()

    # ២. ប្រៀបធៀបជាមួយ Classical Tabular Benchmark (HistGradientBoostingClassifier)
    X_tr_gb = df_tr.astype({c: "category" for c in cat_cols})
    X_te_gb = df_te.astype({c: "category" for c in cat_cols})
    t0 = time.perf_counter()
    gbdt = HistGradientBoostingClassifier(
        max_iter=200, learning_rate=0.05, max_leaf_nodes=31,
        categorical_features="from_dtype", early_stopping=True, random_state=42,
    ).fit(X_tr_gb, y_tr)
    t_gb = time.perf_counter() - t0
    gb_te_probs = gbdt.predict_proba(X_te_gb)[:, 1]

    print(f"=== Chapter 10 Capstone Benchmark (Device={info['device']} | Test Pos Rate={y_te.mean()*100:.2f}%) ===")
    print(f"1. Deep ResNet MLP ({n_params:,} params, ep={info['best_epoch']:2d}) | ROC-AUC: {roc_auc_score(y_te, dl_te_probs):.4f} | PR-AUC: {average_precision_score(y_te, dl_te_probs):.4f} | Time: {t_dl:.2f}s")
    print(f"2. HistGradientBoosting (Native Cat)       | ROC-AUC: {roc_auc_score(y_te, gb_te_probs):.4f} | PR-AUC: {average_precision_score(y_te, gb_te_probs):.4f} | Time: {t_gb:.2f}s")

    # ៣. រក្សាទុក Production Bundle (Preprocessor + Model Config + Safe state_dict) & សាកល្បង Unseen Categories!
    with tempfile.TemporaryDirectory() as tmpdir:
        tmp = Path(tmpdir)
        joblib.dump({"preprocessor": prep, "model_cfg": model_cfg}, tmp / "metadata.joblib")
        torch.save(resnet_mlp.state_dict(), tmp / "resnet_mlp_weights.pt")

        # Reload Production Inference
        meta = joblib.load(tmp / "metadata.joblib")
        prod_model = TabularResNetMLP(**meta["model_cfg"])
        prod_model.load_state_dict(torch.load(tmp / "resnet_mlp_weights.pt", map_location="cpu", weights_only=True))
        prod_model.eval()

        # សំណាកថ្មីក្នុង Production ដែលមានខេត្តថ្មី "Kampot", ហាងថ្មី "M_999" និង amount=NaN -> មិនគាំង!
        unseen_df = pd.DataFrame([{
            "region": "Kampot", "merchant": "M_999", "device_os": "Web",
            "amount": np.nan, "acct_age": 120.0, "tx_velocity": 8.5, "risk_score": 0.65,
        }])
        xc_new, xn_new = meta["preprocessor"].transform(unseen_df)
        with torch.no_grad():
            prob_new = float(torch.sigmoid(prod_model(torch.from_numpy(xc_new), torch.from_numpy(xn_new))).item())
        print(f"\n=== Production Reload Inference (Unseen 'Kampot'/'M_999' & NaN) ===")
        print(f"  Predicted Risk Probability: {prob_new:.4f} (Zero Crash, weights_only=True Verified!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ១០ (Lesson 10.5 & Chapter 10 Summary)

* **Entity Embeddings (`nn.Embedding` + `<UNK>` Index `0`)** បំប្លែងជួរឈរ Categorical មាន Cardinality ខ្ពស់ទៅជា Dense Vectors ដែលអាចរៀនបាន និងការពារកុំឱ្យប្រព័ន្ធ Production គាំងពេលជួបប្រភេទថ្មី។
* **Pre-Norm Residual MLP** រួមផ្សំ `LayerNorm` + `GELU` + `Dropout` + Residual Skip Connections ជាមួយ Selective `AdamW`, Linear Warmup + Cosine Annealing, AMP និង Early Stopping។
* **ការយល់ដឹងផ្នែកឧស្សាហកម្ម (Deep Learning vs. GBDT លើ Tabular Data)៖** លើទិន្នន័យតារាងសុទ្ធខ្នាតតូច–មធ្យម, GBDT (`HistGBM`/`XGBoost`/`LightGBM`) ច្រើនតែហ្វឹកហាត់លឿនជាង និងមានពិន្ទុប្រកៀកឬខ្ពស់ជាង MLP ប៉ុន្តែ **PyTorch Residual MLP + Entity Embeddings** មានគុណសម្បត្តិដាច់ខាតនៅពេលត្រូវ **ផ្សំទិន្នន័យពហុទម្រង់ (Multimodal Fusion: Tabular + Image CNN + Text Transformer Embeddings)** ដើម្បីហ្វឹកហាត់ End-to-End ដោយ Backpropagation!

### សង្ខេបរួមនៃជំពូកទី ១០៖ គ្រឹះនៃបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត, MLP, Backpropagation និង PyTorch (៣៥ ម៉ោង)
1. **មេរៀន ១០.១៖** Perceptron, បញ្ហា XOR, MLP Forward Pass, Linear Collapse, Universal Approximation និង Modern Activations (ReLU, Leaky ReLU, GELU, SiLU)។
2. **មេរៀន ១០.២៖** Vectorized Backpropagation (4 Core Equations), Zero-Init Symmetry, Xavier/He Initialization, Vanishing/Exploding Gradients, Gradient Clipping និង Residual Connections។
3. **មេរៀន ១០.៣៖** Optimizers (SGD+Momentum, RMSprop, Adam, Selective AdamW), LR Schedulers (Warmup+Cosine, OneCycleLR), Regularization (Dropout, Label Smoothing) និង Normalization (BatchNorm, LayerNorm, RMSNorm)។
4. **មេរៀន ១០.៤៖** Production PyTorch Engineering (`Dataset`/`DataLoader`, Dynamic Padding `collate_fn`, Mixed Precision AMP `BF16`/`FP16` + `GradScaler`, Gradient Accumulation, Full Checkpointing & `torch.compile`)។
5. **មេរៀន ១០.៥៖** End-to-End Deep Residual Tabular MLP Trainer (Entity Embeddings + Pre-Norm ResNet + Production Bundle Capstone)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១០ (Chapter 10 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. នៅក្នុង `TabularPreprocessor` (ផ្នែក ៣.១) ហេតុអ្វីបានជាយើងបម្រុងទុកលេខសន្ទស្សន៍ **`0`** សម្រាប់ `<UNK>` ហើយកំណត់ `num_embeddings = len(uniques) + 1`? តើនឹងមានអ្វីកើតឡើងនៅក្នុង Production API ប្រសិនបើយើងមិនបានបម្រុងទុក Index `0`?
2. ពន្យល់ពីភាពខុសគ្នារវាង **Plain Deep MLP** និង **Pre-Norm Residual MLP Block** ($\mathbf{x} + \text{FFN}(\text{LayerNorm}(\mathbf{x}))$)។ ហេតុអ្វីបានជាយើងមិនដាក់ `weight_decay` ទៅលើ `LayerNorm`, `bias` និង `embeddings` ក្នុង `build_selective_adamw`?
3. ក្នុង `train_tabular_resnet` ហេតុអ្វីបានជាយើងប្រើ `copy.deepcopy(model.state_dict())` ដើម្បីរក្សាទុក `best_state` ជំនួសឱ្យការសរសេរ `best_state = model.state_dict()` ធម្មតា?
4. បើអ្នកត្រូវកសាងប្រព័ន្ធទស្សន៍ទាយតម្លៃផ្ទះដែលប្រើ **ទាំងតារាងលេខ (ទំហំ, បន្ទប់, ខេត្ត) + រូបភាពផ្ទះ + អត្ថបទពិពណ៌នា (Multimodal Data)** តើហេតុអ្វីបានជាស្ថាបត្យកម្ម **PyTorch Entity Embeddings + ResNet MLP** សមស្របជាង `XGBoost` តែមួយមុខ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`best_state = model.state_dict()` Shallow Reference Bug ក្នុង Early Stopping!)៖** និស្សិតម្នាក់សរសេរ Early Stopping ក្នុង PyTorch ដូចខាងក្រោម ប៉ុន្តែនៅពេលបញ្ចប់ការហ្វឹកហាត់ហើយហៅ `model.load_state_dict(best_state)` គាត់សង្កេតឃើញថា `best_state` មានទម្ងន់ដូច **Epoch ចុងក្រោយដែល Overfit** មិនមែន Epoch ល្អបំផុតទេ!

```python
if val_auc > best_val_auc:
    best_val_auc = val_auc
    best_state = model.state_dict()  # កំហុសធ្ងន់ធ្ងរ!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `best_state` ប្រែប្រួលទៅតាម Epoch ចុងក្រោយទោះបី `val_auc` មិនកើនឡើងក៏ដោយ? ចូរកែបន្ទាត់នេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (`IndexError: index out of range in self` ក្នុង `nn.Embedding`)៖** វិស្វករម្នាក់បង្កើត `nn.Embedding(num_embeddings=5, embedding_dim=4)` សម្រាប់ខេត្តទាំង $5$ ដោយដាក់លេខសម្គាល់ `1, 2, 3, 4, 5` (ភ្លេចថា Indexing ក្នុង PyTorch ចាប់ពី `0` ដល់ `num_embeddings - 1`) ធ្វើឱ្យកម្មវិធីលោត `IndexError` ភ្លាមៗ!

* **សំណួរ៖** តើជួរ Index ត្រឹមត្រូវសម្រាប់ `nn.Embedding(num_embeddings=5, ...)` គឺចាប់ពីលេខណាដល់លេខណា? បើចង់ដាក់ `<UNK> = 0` និងខេត្តទាំង $5$ ជា `1..5` តើត្រូវកំណត់ `num_embeddings` ស្មើប៉ុន្មាន?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១០ (Chapter 10 Capstone Labs)

1. **លំហាត់ទី ១ (បន្ថែម Multimodal Embedding Ensemble: ផ្សំ PyTorch `TabularResNetMLP` + `HistGradientBoosting`!)៖**
   * ក្នុងការប្រកួត Kaggle Tabular Competitions ការផ្សំ (**Soft Blending**) រវាង **Deep Neural Network** និង **GBDT** តែងតែឈ្នះម៉ូដែលនីមួយៗដាច់ដោយឡែក ព្រោះគ្រួសារទាំងពីរមាន **Model Diversity ខ្ពស់បំផុត**!
   * ប្រើ `dl_te_probs` និង `gb_te_probs` ពីផ្នែក ៣.៣ ដើម្បីគណនា `blend_probs = 0.5 * dl_te_probs + 0.5 * gb_te_probs` រួចប្រៀបធៀប **Test ROC-AUC** និង **Test PR-AUC** នៃ `ResNet MLP`, `HistGBM` និង `DL + GBDT Hybrid Blend`!
2. **លំហាត់ទី ២ (ការទាញយក និងវិភាគ Learned Entity Embeddings នៃ `merchant`!)៖**
   * ទាញយកម៉ាទ្រីសទម្ងន់ Embedding នៃជួរឈរ `merchant` (`resnet_mlp.embeddings[1].weight.detach().cpu().numpy()`) ដែលមានទ្រង់ទ្រាយ `(81, emb_dim)`។
   * គណនាចម្ងាយ **Cosine Similarity** មធ្យមរវាងក្រុមហាងមានហានិភ័យ (`M_000`..`M_014`) គ្នាឯង ធៀបនឹងក្រុមហាងធម្មតា (`M_015`..`M_079`) ដើម្បីផ្ទៀងផ្ទាត់ថា `nn.Embedding` ពិតជាបានរៀនដាក់ហាងដែលមានឥរិយាបថដូចគ្នាឱ្យស្ថិតនៅជិតគ្នាក្នុងលំហវ៉ិចទ័រមែន!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការបម្រុង Index `0` សម្រាប់ `<UNK>` ធានាថាគ្រប់ប្រភេទថ្មី (Unseen Categories) ក្នុង Production នឹងត្រូវបាន Map ទៅកាន់លេខ `0` ដែលមានវ៉ិចទ័រត្រឹមត្រូវក្នុង `nn.Embedding`。 បើមិនបម្រុង `0` ទេ ការជួបប្រភេទថ្មីអាចបង្ក `KeyError` ឬ `IndexError` ធ្វើឱ្យ Production API គាំងភ្លាមៗ។
2. **Pre-Norm Residual Block** បូក $\mathbf{x}$ ត្រឡប់ចូលទិន្នផល $\text{FFN}(\text{LayerNorm}(\mathbf{x}))$ ដើម្បីបង្កើត Gradient Highway និងធ្វើឱ្យការហ្វឹកហាត់មានស្ថិរភាពជាង Plain MLP ឆ្ងាយ។ យើងមិនដាក់ `weight_decay` លើ `bias`, `LayerNorm` ($\gamma, \beta$) ព្រោះពួកវាជា $1\text{D}$ scale/shift parameters (ការបង្រួម $\gamma \to 0$ បំផ្លាញសញ្ញា LayerNorm!) និងជារឿយៗមិនដាក់លើ Sparse Embeddings ដើម្បីកុំឱ្យប្រភេទកម្រត្រូវបង្រួមទៅសូន្យលឿនពេក។
3. `model.state_dict()` ត្រឡប់វចនានុក្រមដែលមាន **Reference (Pointer)** ចង្អុលទៅកាន់ Tensor Weights ដើមរបស់ `model` ផ្ទាល់ (មិនមែនច្បាប់ចម្លងទេ!)។ ដូច្នេះបើមិនប្រើ `copy.deepcopy(...)` នៅពេល `optimizer.step()` កែប្រែទម្ងន់ In-place ក្នុង Epoch បន្ទាប់ តង់ស័រនៅក្នុង `best_state` ក៏ត្រូវបានកែប្រែតាមដែរ!
4. `XGBoost` ដំណើរការបានតែលើទិន្នន័យតារាង $2\text{D}$ ប៉ុណ្ណោះ មិនអាចធ្វើ Backpropagation ចូលទៅក្នុងរូបភាព CNN ឬអត្ថបទ Transformer បានទេ។ ចំណែក **PyTorch TabularResNetMLP** អាចភ្ជាប់ Concatenation ជាមួយ Image Encoder (CNN/ViT) និង Text Encoder (Transformer) ហើយហ្វឹកហាត់រួមគ្នា **End-to-End** ដោយ Loss Function តែមួយ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Shallow `state_dict()` Bug)៖** `model.state_dict()` រក្សាទុក References ទៅកាន់ Tensors របស់ `model` ដែលត្រូវបានកែប្រែ In-place រាល់ពេល `optimizer.step()`។ **កូដកែសម្រួល៖**
   ```python
   best_state = {k: v.detach().cpu().clone() for k, v in model.state_dict().items()}
   # ឬប្រើ copy.deepcopy(model.state_dict())
   ```
2. **ករណីទី ២ (`nn.Embedding` Index Out of Range)៖** សម្រាប់ `num_embeddings=5`, លេខសន្ទស្សន៍ត្រឹមត្រូវគឺ `0, 1, 2, 3, 4` ប៉ុណ្ណោះ (លេខ `5` លោត `IndexError`)។ ដើម្បីផ្ទុក `<UNK> = 0` និងខេត្តទាំង $5$ ជា `1..5` ត្រូវកំណត់ **`num_embeddings = 6`** (`len(uniques) + 1`)!

### កូដដំណោះស្រាយផ្នែក គ (Chapter 10 Capstone Lab Solutions)

```python
import numpy as np
from sklearn.metrics import average_precision_score, roc_auc_score

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Hybrid DL (ResNet MLP) + GBDT Soft Blend ---
# (ប្រើ dl_te_probs, gb_te_probs, y_te, resnet_mlp, prep ពីផ្នែក ៣.៣)
blend_probs = 0.5 * dl_te_probs + 0.5 * gb_te_probs

print("=== Lab 1: Heterogeneous Blending — Deep ResNet MLP + HistGradientBoosting ===")
for name, p in [
    ("PyTorch ResNet MLP", dl_te_probs),
    ("HistGBM (GBDT)    ", gb_te_probs),
    ("50/50 DL+GBDT Blend", blend_probs),
]:
    print(f"  {name:20} | Test ROC-AUC: {roc_auc_score(y_te, p):.4f} | Test PR-AUC: {average_precision_score(y_te, p):.4f}")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ វិភាគ Learned Entity Embeddings នៃជួរឈរ merchant ---
# merchant គឺជាជួរឈរទី 1 ក្នុង cat_cols = ["region", "merchant", "device_os"]
merchant_emb_matrix = resnet_mlp.embeddings[1].weight.detach().cpu().numpy()
merchant_map = prep.cat_maps_["merchant"]

risky_ids = [merchant_map[f"M_{i:03d}"] for i in range(15) if f"M_{i:03d}" in merchant_map]
safe_ids = [merchant_map[f"M_{i:03d}"] for i in range(15, 80) if f"M_{i:03d}" in merchant_map]

# ធ្វើ L2-Normalization ដើម្បីគណនា Mean Cosine Similarity
emb_norm = merchant_emb_matrix / (np.linalg.norm(merchant_emb_matrix, axis=1, keepdims=True) + 1e-12)
risky_vecs = emb_norm[risky_ids]
safe_vecs = emb_norm[safe_ids]

sim_risky_to_risky = float(np.mean(risky_vecs @ risky_vecs.T))
sim_risky_to_safe = float(np.mean(risky_vecs @ safe_vecs.T))

print("\n=== Lab 2: Semantic Geometry of Learned Merchant Entity Embeddings ===")
print(f"  Merchant Embedding Matrix Shape       : {merchant_emb_matrix.shape}")
print(f"  Avg Cosine Sim (Risky <-> Risky)      : {sim_risky_to_risky:+.4f} (ជិតគ្នាក្នុងលំហ Embedding!)")
print(f"  Avg Cosine Sim (Risky <-> Safe)       : {sim_risky_to_safe:+.4f} (នៅឆ្ងាយ ឬទិសដៅផ្ទុយគ្នា!)")
```