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

## ជំពូកទី ១២៖ Recurrent Neural Networks (RNNs), យន្តការ Attention និងស្ថាបត្យកម្ម Transformers (៣៥ ម៉ោង)

### មេរៀនទី ១២.៣៖ ស្ថាបត្យកម្ម Transformer ពេញលេញ៖ Positional Encodings (Sinusoidal, RoPE, ALiBi), Encoder, Decoder និង Pre-Norm vs. Post-Norm

*(Complete Transformer Architecture: Positional Encodings — Sinusoidal, RoPE, ALiBi; Pre-Norm vs. Post-Norm; SwiGLU FFN; Encoder-Only, Decoder-Only, and Encoder–Decoder Models)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`torch.nn`, `F.scaled_dot_product_attention`, `F.silu`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីលក្ខណៈ Permutation Equivariance នៃ Self-Attention** និងមូលហេតុដែល Transformer ត្រូវការ **Positional Encodings** ព្រមទាំងប្រៀបធៀប និងស្រាយបញ្ជាក់គណិតវិទ្យានៃ **Sinusoidal PE**, **Learned Absolute PE**, **RoPE (Rotary Position Embedding)** និង **ALiBi**។
2. **វិភាគស្ថាបត្យកម្មខាងក្នុងនៃ Transformer Block ទំនើប** រួមមានភាពខុសគ្នារវាង **Post-Norm** និង **Pre-Norm** (Residual Gradient Highway), ការវិវត្តនៃ Feed-Forward Network ទៅជា **SwiGLU** និងយន្តការ **Weight Tying** រវាង Input Embedding និង LM Head។
3. **បែងចែក និងជ្រើសរើសគ្រួសារស្ថាបត្យកម្ម Transformer ទាំង $3$** គឺ **Encoder-Only (BERT)**, **Decoder-Only (GPT / Llama / Gemini)** និង **Encoder–Decoder (T5 / Whisper)** សម្រាប់ភារកិច្ច AI ជាក់ស្តែង។
4. **សរសេរកូដ PyTorch ពីសូន្យ** ដើម្បីអនុវត្ត **Sinusoidal Positional Encoding**, **Rotary Position Embedding (RoPE)**, **SwiGLU FFN** និង **Mini Decoder-Only Language Model (Llama-Style)** ព្រមទាំងផ្ទៀងផ្ទាត់ Relative Position Property របស់ RoPE និង Autoregressive Next-Token Generation។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១២.២ យើងបានសិក្សាពីបេះដូងនៃ Transformer គឺ **Scaled Dot-Product Self-Attention** និង **Multi-Head / Grouped-Query Attention (MHA / GQA)**។ នៅក្នុងមេរៀននេះ យើងនឹងផ្គុំយន្តការ Attention ជាមួយ **Positional Encodings**, **Residual Connections**, **Normalization** និង **Feed-Forward Networks (FFN)** ដើម្បីបង្កើតជា **ស្ថាបត្យកម្ម Transformer ពេញលេញ** ដែលជាគ្រឹះនៃ Large Language Models (LLMs) និង Multimodal AI ទំនើបទាំងអស់។

---

### ២.១ ហេតុអ្វី Transformer ត្រូវការ Positional Encoding? (Permutation Equivariance)

ខុសពី RNN/LSTM ដែលអានពាក្យម្តងមួយៗតាមលំដាប់ពេលវេលា ($t = 1, 2, \dots, T$), **Self-Attention គណនាផលគុណស្កាលែរវាងគ្រប់គូ Tokens ព្រមគ្នាដោយគ្មានព័ត៌មានទីតាំង** (Set Operation)។

* តាមគណិតវិទ្យា ប្រសិនបើគ្មាន Positional Encoding ទេ Self-Attention មានលក្ខណៈ **Permutation Equivariant** ពោលគឺប្រយោគ *"ឆ្កែខាំមនុស្ស"* និង *"មនុស្សខាំឆ្កែ"* នឹងបង្កើតតំណាងវ៉ិចទ័រដូចគ្នាបេះបិទ (គ្រាន់តែប្តូរលំដាប់ជួរដេក)!
* ដើម្បីឱ្យម៉ូដែលយល់ពី **លំដាប់ពាក្យ (Word Order)** និង **ចម្ងាយធៀបរវាងពាក្យ (Relative Distance)** យើងប្រើបច្ចេកទេស Positional Encoding ចំនួន $4$ ជំនាន់៖

#### ១. Sinusoidal Positional Encoding (Vaswani et al., 2017 — Fixed Absolute PE)
បន្ថែមវ៉ិចទ័ររលកស៊ីនុស និងកូស៊ីនុសដែលមានប្រេកង់ផ្សេងៗគ្នាដោយផ្ទាល់ទៅលើ Input Token Embeddings ($\mathbf{X} + \mathbf{PE}$)៖

$$\text{PE}_{(pos, 2i)} = \sin\!\left(\frac{pos}{10000^{2i / d_{\text{model}}}}\right), \qquad \text{PE}_{(pos, 2i+1)} = \cos\!\left(\frac{pos}{10000^{2i / d_{\text{model}}}}\right)$$

* **គុណសម្បត្តិ៖** គ្មានប៉ារ៉ាម៉ែត្របន្ថែម ហើយ $\text{PE}_{pos + k}$ អាចសរសេរជាបម្លែងលីនែអ៊ែរនៃ $\text{PE}_{pos}$។
* **គុណវិបត្តិ៖** គុណភាពធ្លាក់ចុះនៅពេល Inference លើប្រយោគវែងជាងប្រវែងដែលធ្លាប់ហ្វឹកហាត់។

#### ២. Learned Absolute Positional Embeddings (BERT, GPT-2)
ប្រើតារាង `nn.Embedding(max_seq_len, d_model)` ដើម្បីរៀនវ៉ិចទ័រទីតាំងនីមួយៗពីទិន្នន័យ។
* **គុណវិបត្តិធំបំផុត៖** **មិនអាចទទួលប្រយោគវែងលើស `max_seq_len` បានទេ** (ឧ. បើ `max_seq_len = 512` ហើយបញ្ចូល $513$ Tokens កម្មវិធីនឹងលោត `IndexError` ភ្លាមៗ!)។

#### ៣. RoPE — Rotary Position Embedding (Su et al., 2021 — ស្តង់ដារ LLMs ទំនើប Llama 3, Gemma, Qwen, Mistral)
ជំនួសឱ្យការបូក $\mathbf{PE}$ ទៅលើ Input Embeddings, **RoPE** បង្វិល (Rotate) វ៉ិចទ័រ **Query ($\mathbf{q}_m$)** ត្រង់ទីតាំង $m$ និង **Key ($\mathbf{k}_n$)** ត្រង់ទីតាំង $n$ នៅក្នុងប្លង់រង $2\text{D}$ ចំនួន $d_{\text{head}} / 2$ គូ ដោយមុំ $m\theta_i$ និង $n\theta_i$ ($\theta_i = 10000^{-2i / d_{\text{head}}}$)៖

$$\begin{bmatrix} q_{2i}^{(m)} \\ q_{2i+1}^{(m)} \end{bmatrix}_{\text{rot}} = \begin{bmatrix} \cos(m\theta_i) & -\sin(m\theta_i) \\ \sin(m\theta_i) & \cos(m\theta_i) \end{bmatrix} \begin{bmatrix} q_{2i} \\ q_{2i+1} \end{bmatrix}$$

> **លក្ខណៈគណិតវិទ្យាដ៏អស្ចារ្យរបស់ RoPE (Relative Distance Invariance)៖**
> ដោយសារផលគុណម៉ាទ្រីសបង្វិលមានលក្ខណៈ $\left(\mathbf{R}_{m\theta}\right)^T \mathbf{R}_{n\theta} = \mathbf{R}_{(n - m)\theta}$ នោះផលគុណស្កាលែ Attention Score រវាង Query ទី $m$ និង Key ទី $n$ គឺ៖
> $$\left(\mathbf{R}_{\Theta, m} \mathbf{q}\right)^T \left(\mathbf{R}_{\Theta, n} \mathbf{k}\right) = \mathbf{q}^T \mathbf{R}_{\Theta, n - m} \mathbf{k}$$
> នេះមានន័យថា Attention Score អាស្រ័យ **តែលើចម្ងាយធៀប $(n - m)$ រវាងពាក្យទាំងពីរប៉ុណ្ណោះ** (មិនអាស្រ័យលើទីតាំងដាច់ខាត $m$ ឬ $n$ ទេ) ហើយអាចពង្រីក Context Window បានដល់ $128\text{K}$–$1\text{M}$ Tokens (តាមរយៈ RoPE Base Scaling / YaRN)!

#### ៤. ALiBi — Attention with Linear Biases (Press et al., 2022)
មិនបន្ថែមអ្វីលើ Embeddings ឬ $\mathbf{Q}, \mathbf{K}$ ឡើយ ប៉ុន្តែបូកតួពិន័យលីនែអ៊ែរថេរ $-m_h \cdot \vert i - j \vert$ (ដែល $m_h$ ជាជម្រាលប្រចាំ Head នីមួយៗ) ដោយផ្ទាល់ទៅលើ Attention Scores មុន Softmax ដើម្បីឱ្យ Tokens នៅជិតគ្នាមានពិន្ទុខ្ពស់ជាង និងងាយ Extrapolate Context វែង។

---

### ២.២ Post-Norm vs. Pre-Norm និង Feed-Forward Networks (Standard FFN vs. SwiGLU)

#### ១. ភាពខុសគ្នារវាង Post-Norm និង Pre-Norm
```
  POST-NORM (Original Transformer 2017):          PRE-NORM (Modern LLMs: Llama, GPT, ViT):
             x_l                                             x_l
          ┌───┴───┐                                       ┌───┴───────────┐
          │   [Sublayer: MHA / FFN]                       │         [RMSNorm / LayerNorm]
          └───► ( + )                                     │               │
                 │                                        │         [Sublayer: MHA / FFN]
         [LayerNorm]  <-- ក្រាដ្យង់ត្រូវឆ្លងកាត់ Norm          └───► ( + ) ◄───┘  <-- Clean Residual
                 ▼        នៅគ្រប់ស្រទាប់!                          ▼        Gradient Highway!
               x_{l+1}                                         x_{l+1}
```

* **Post-Norm:** $\mathbf{x}_{l+1} = \text{LayerNorm}(\mathbf{x}_l + \text{Sublayer}(\mathbf{x}_l))$ — ក្រាដ្យង់ត្រូវឆ្លងកាត់ LayerNorm នៅគ្រប់ស្រទាប់ ធ្វើឱ្យមានអស្ថិរភាពក្រាដ្យង់ពេលបណ្តាញជ្រៅ ($32$–$128$ ស្រទាប់)។
* **Pre-Norm (ស្តង់ដារបច្ចុប្បន្ន)៖** $\mathbf{x}_{l+1} = \mathbf{x}_l + \text{Sublayer}(\text{RMSNorm}(\mathbf{x}_l))$ — ផ្លូវ Residual ស្អាតគ្មានអ្វីរារាំង អនុញ្ញាតឱ្យក្រាដ្យង់ហូរត្រង់ពីស្រទាប់ចុងក្រោយមកស្រទាប់ទី $1$ ដោយរលូន។

#### ២. Feed-Forward Network (FFN): ពី Standard GELU FFN ទៅជា SwiGLU
បន្ទាប់ពីស្រទាប់ Attention ប្រមូលព័ត៌មានបរិបទរួច ស្រទាប់ **Position-Wise FFN** ដំណើរការលើ Token នីមួយៗដាច់ដោយឡែកដើម្បីគណនា និងទាញយកចំណេះដឹង (Knowledge Storage)៖

* **Standard FFN (GPT-2 / BERT / ViT)៖** ពង្រីកវិមាត្រ $4\times$ ($d_{\text{ff}} = 4 d_{\text{model}}$) រួចបង្រួមមកវិញ (ប៉ារ៉ាម៉ែត្រសរុបគ្មាន Bias $= 2 \cdot d_{\text{model}} \cdot (4 d_{\text{model}}) = 8 d_{\text{model}}^2$)៖
  $$\text{FFN}(\mathbf{x}) = \text{GELU}(\mathbf{x}\mathbf{W}_1)\mathbf{W}_2$$
* **SwiGLU FFN (Shazeer, 2020 — ស្តង់ដារ Llama 3, Gemma 2, Qwen, Mistral)៖** ប្រើម៉ាទ្រីសទម្ងន់ $3$ គឺ $\mathbf{W}_{\text{gate}}, \mathbf{W}_{\text{up}} \in \mathbb{R}^{d_{\text{model}} \times d_{\text{ff}}}$ និង $\mathbf{W}_{\text{down}} \in \mathbb{R}^{d_{\text{ff}} \times d_{\text{model}}}$ ដែលមាន Gating Mechanism ដោយគុណតាមធាតុ ($\odot$)៖
  $$\text{SwiGLU}(\mathbf{x}) = \Big(\text{SiLU}(\mathbf{x}\mathbf{W}_{\text{gate}}) \odot (\mathbf{x}\mathbf{W}_{\text{up}})\Big)\mathbf{W}_{\text{down}}$$
  *(ដើម្បីរក្សាចំនួនប៉ារ៉ាម៉ែត្រសរុបឱ្យស្មើ Standard FFN គឺ $8 d_{\text{model}}^2$, គេកំណត់ $d_{\text{ff}} = \frac{2}{3}(4 d_{\text{model}}) = \frac{8}{3} d_{\text{model}}$, ព្រោះ $3 \times d_{\text{model}} \times \frac{8}{3} d_{\text{model}} = 8 d_{\text{model}}^2$!)*

---

### ២.៣ គ្រួសារស្ថាបត្យកម្ម Transformer ទាំង ៣ និង Weight Tying

| គ្រួសារស្ថាបត្យកម្ម | ប្រភេទ Attention Mask | ម៉ូដែលល្បីៗ | ភារកិច្ច AI ដែលសមស្របបំផុត |
| :--- | :--- | :--- | :--- |
| **Encoder-Only** | Bidirectional (មើលឃើញគ្រប់ Tokens ទាំងឆ្វេង-ស្តាំ) | **BERT, RoBERTa, BGE-M3** | **Text Embeddings (RAG)**, Classification, NER |
| **Decoder-Only** | **Causal Mask** (មើលឃើញតែអតីតកាល $j \le i$) | **GPT-4, Llama 3, Claude, Gemini, Qwen** | **Generative LLMs, Chatbots, Code & Reasoning Agents** |
| **Encoder–Decoder** | Encoder Bidirectional + Decoder Causal + **Cross-Attention** | **Original Transformer, T5, BART, Whisper** | Machine Translation, Summarization, Speech-to-Text |

* **Weight Tying (Press & Wolf, 2017)៖** ក្នុង Language Model តារាង Input Token Embedding ($\mathbf{W}_{\text{emb}} \in \mathbb{R}^{\vert V \vert \times d_{\text{model}}}$) និងម៉ាទ្រីស Output LM Head ($\mathbf{W}_{\text{head}} \in \mathbb{R}^{\vert V \vert \times d_{\text{model}}}$) សុទ្ធតែបំប្លែងរវាង Token IDs និង Vector Space តែមួយ។ ការចងភ្ជាប់ទម្ងន់រួមគ្នា (`lm_head.weight = token_emb.weight`) ជួយសន្សំប៉ារ៉ាម៉ែត្ររាប់សិបលាន និងធ្វើឱ្យការហ្វឹកហាត់រួមគ្នាលឿនជាងមុន!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការសរសេរ Sinusoidal PE និង Rotary Position Embedding (RoPE) ពីសូន្យ + ផ្ទៀងផ្ទាត់ Relative Distance Property

```python
import math
import torch
import torch.nn as nn

# ១. Sinusoidal Positional Encoding (Vaswani et al., 2017)
class SinusoidalPositionalEncoding(nn.Module):
    def __init__(self, d_model: int, max_len: int = 2048) -> None:
        super().__init__()
        pe = torch.zeros(max_len, d_model)
        position = torch.arange(0, max_len, dtype=torch.float32).unsqueeze(1)  # (max_len, 1)
        div_term = torch.exp(torch.arange(0, d_model, 2, dtype=torch.float32) * (-math.log(10000.0) / d_model))
        pe[:, 0::2] = torch.sin(position * div_term)
        pe[:, 1::2] = torch.cos(position * div_term)
        # register_buffer រក្សាទុកក្នុង state_dict និងផ្លាស់ទីទៅ GPU ជាមួយ model ដោយមិនមែនជា Learnable Parameter
        self.register_buffer("pe", pe.unsqueeze(0))  # Shape: (1, max_len, d_model)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return x + self.pe[:, : x.size(1), :]

# ២. Rotary Position Embedding (RoPE — Llama 3 / Gemma / Qwen Standard!)
def precompute_rope_freqs(head_dim: int, max_seq_len: int, base: float = 10000.0) -> tuple[torch.Tensor, torch.Tensor]:
    assert head_dim % 2 == 0, "head_dim ត្រូវតែជាលេខគូសម្រាប់ RoPE!"
    theta = 1.0 / (base ** (torch.arange(0, head_dim, 2, dtype=torch.float32) / head_dim))
    positions = torch.arange(max_seq_len, dtype=torch.float32)
    freqs = torch.outer(positions, theta)  # (max_seq_len, head_dim // 2)
    # ពង្រីកជា (1, 1, max_seq_len, head_dim) ដើម្បីងាយ Broadcast ជាមួយ (B, H, T, head_dim)
    emb = torch.cat([freqs, freqs], dim=-1)
    return emb.cos()[None, None, :, :], emb.sin()[None, None, :, :]

def rotate_half(x: torch.Tensor) -> torch.Tensor:
    """បំបែកវ៉ិចទ័រ [x1, x2] ទៅជា [-x2, x1] សម្រាប់ការបង្វិល 2D។"""
    x1, x2 = x.chunk(2, dim=-1)
    return torch.cat([-x2, x1], dim=-1)

def apply_rope(
    q: torch.Tensor, k: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor
) -> tuple[torch.Tensor, torch.Tensor]:
    """អនុវត្ត RoPE លើ Query និង Key ទ្រង់ទ្រាយ (B, H, T, head_dim)។"""
    T = q.size(2)
    c = cos[:, :, :T, :]
    s = sin[:, :, :T, :]
    q_rot = (q * c) + (rotate_half(q) * s)
    k_rot = (k * c) + (rotate_half(k) * s)
    return q_rot, k_rot

# ផ្ទៀងផ្ទាត់គណិតវិទ្យាដ៏អស្ចារ្យរបស់ RoPE: Dot Product អាស្រ័យតែលើ Relative Distance (n - m)!
torch.manual_seed(42)
cos_cache, sin_cache = precompute_rope_freqs(head_dim=16, max_seq_len=32)

# បង្កើត q និង k ដូចគ្នា តែដាក់នៅទីតាំងខុសគ្នា (គូទី 1: m=2, n=5 => ឃ្លាតគ្នា 3; គូទី 2: m=14, n=17 => ឃ្លាតគ្នា 3!)
q_base = torch.randn(1, 1, 20, 16)
k_base = torch.randn(1, 1, 20, 16)
q_vec = torch.randn(1, 16)
k_vec = torch.randn(1, 16)
q_base[0, 0, 2] = q_vec
k_base[0, 0, 5] = k_vec
q_base[0, 0, 14] = q_vec
k_base[0, 0, 17] = k_vec

q_r, k_r = apply_rope(q_base, k_base, cos_cache, sin_cache)
dot_pair1 = float(torch.dot(q_r[0, 0, 2], k_r[0, 0, 5]).item())
dot_pair2 = float(torch.dot(q_r[0, 0, 14], k_r[0, 0, 17]).item())

print("=== RoPE Relative Distance Property Verification ===")
print(f"Dot Product at (m=2,  n=5)  [offset = +3]: {dot_pair1:.6f}")
print(f"Dot Product at (m=14, n=17) [offset = +3]: {dot_pair2:.6f}")
print(f"Exact Relative Invariance Match          : {torch.isclose(torch.tensor(dot_pair1), torch.tensor(dot_pair2)).item()}")
```

---

### ៣.២ ការកសាង Modern Decoder-Only Transformer Block (Llama-Style: RMSNorm + RoPE + SwiGLU)

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

class RMSNorm(nn.Module):
    def __init__(self, dim: int, eps: float = 1e-6) -> None:
        super().__init__()
        self.eps = eps
        self.weight = nn.Parameter(torch.ones(dim))

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        rms = torch.sqrt(x.pow(2).mean(dim=-1, keepdim=True) + self.eps)
        return (x / rms) * self.weight

class SwiGLUFFN(nn.Module):
    """SwiGLU Feed-Forward Network (Llama / Gemma / Qwen Standard)។"""

    def __init__(self, d_model: int, d_ff: int) -> None:
        super().__init__()
        self.w_gate = nn.Linear(d_model, d_ff, bias=False)
        self.w_up = nn.Linear(d_model, d_ff, bias=False)
        self.w_down = nn.Linear(d_ff, d_model, bias=False)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.w_down(F.silu(self.w_gate(x)) * self.w_up(x))

class CausalRoPESelfAttention(nn.Module):
    def __init__(self, d_model: int, num_heads: int) -> None:
        super().__init__()
        assert d_model % num_heads == 0
        self.num_heads = num_heads
        self.head_dim = d_model // num_heads
        self.w_q = nn.Linear(d_model, d_model, bias=False)
        self.w_k = nn.Linear(d_model, d_model, bias=False)
        self.w_v = nn.Linear(d_model, d_model, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

    def forward(self, x: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor) -> torch.Tensor:
        B, T, D = x.shape
        q = self.w_q(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        k = self.w_k(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        v = self.w_v(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)

        q, k = apply_rope(q, k, cos, sin)
        out = F.scaled_dot_product_attention(q, k, v, is_causal=True)
        return self.w_o(out.transpose(1, 2).contiguous().view(B, T, D))

class ModernDecoderBlock(nn.Module):
    """Pre-Norm Decoder-Only Transformer Block: RMSNorm -> RoPE Causal Attn -> RMSNorm -> SwiGLU FFN។"""

    def __init__(self, d_model: int, num_heads: int, d_ff: int) -> None:
        super().__init__()
        self.attn_norm = RMSNorm(d_model)
        self.attn = CausalRoPESelfAttention(d_model, num_heads)
        self.ffn_norm = RMSNorm(d_model)
        self.ffn = SwiGLUFFN(d_model, d_ff)

    def forward(self, x: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor) -> torch.Tensor:
        x = x + self.attn(self.attn_norm(x), cos, sin)
        x = x + self.ffn(self.ffn_norm(x))
        return x
```

---

### ៣.៣ ការកសាង Mini Decoder-Only Language Model (ជាមួយ Weight Tying) និង Autoregressive Generation

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

class MiniCausalLLM(nn.Module):
    """Decoder-Only Language Model ពេញលេញ (Token Emb + N Pre-Norm RoPE Blocks + Weight-Tied LM Head)។"""

    def __init__(
        self, vocab_size: int = 32, d_model: int = 64, num_heads: int = 4, num_layers: int = 2, max_seq_len: int = 64
    ) -> None:
        super().__init__()
        self.token_emb = nn.Embedding(vocab_size, d_model)
        d_ff = int((8 / 3) * d_model)
        self.blocks = nn.ModuleList([ModernDecoderBlock(d_model, num_heads, d_ff) for _ in range(num_layers)])
        self.final_norm = RMSNorm(d_model)
        self.lm_head = nn.Linear(d_model, vocab_size, bias=False)

        # Weight Tying: ចែករំលែកទម្ងន់រួមគ្នារវាង Token Embedding និង Output LM Head!
        self.lm_head.weight = self.token_emb.weight

        cos, sin = precompute_rope_freqs(d_model // num_heads, max_seq_len)
        self.register_buffer("rope_cos", cos)
        self.register_buffer("rope_sin", sin)

    def forward(self, input_ids: torch.Tensor) -> torch.Tensor:
        h = self.token_emb(input_ids)  # (B, T, d_model)
        for blk in self.blocks:
            h = blk(h, self.rope_cos, self.rope_sin)
        return self.lm_head(self.final_norm(h))  # (B, T, vocab_size)

    @torch.inference_mode()
    def generate(self, prompt_ids: torch.Tensor, max_new_tokens: int = 6) -> torch.Tensor:
        """Autoregressive Greedy Decoding: បង្កើតពាក្យបន្ទាប់ម្តង ១ Token។"""
        self.eval()
        idx = prompt_ids
        for _ in range(max_new_tokens):
            logits = self(idx)
            next_token = logits[:, -1, :].argmax(dim=-1, keepdim=True)  # យក Logit នៃ Token ចុងក្រោយ!
            idx = torch.cat([idx, next_token], dim=1)
        return idx

# ហ្វឹកហាត់ MiniCausalLLM ឱ្យរៀនលំនាំលេខបន្តបន្ទាប់ (Next-Token Prediction Shift: input[:, :-1] -> target[:, 1:])
torch.manual_seed(42)
llm = MiniCausalLLM(vocab_size=20, d_model=64, num_heads=4, num_layers=2, max_seq_len=32)
optimizer = torch.optim.AdamW(llm.parameters(), lr=3e-3, weight_decay=1e-2)

# បង្កើតទិន្នន័យលំដាប់កើនតាមម៉ូឌុល 20: [a, a+1, a+2, ..., a+9] mod 20
starts = torch.randint(0, 20, (256, 1))
offsets = torch.arange(10).unsqueeze(0)
seqs = (starts + offsets) % 20  # Shape: (256, 10)

llm.train()
for step in range(1, 81):
    optimizer.zero_grad(set_to_none=True)
    # Next-Token Prediction Shift: ទស្សន៍ទាយ Token ទី t+1 ពី Tokens 0..t
    logits = llm(seqs[:, :-1])  # (256, 9, 20)
    targets = seqs[:, 1:]       # (256, 9)
    loss = F.cross_entropy(logits.reshape(-1, 20), targets.reshape(-1))
    loss.backward()
    optimizer.step()

test_prompt = torch.tensor([[5, 6, 7, 8]])
generated = llm.generate(test_prompt, max_new_tokens=5)

print("=== MiniCausalLLM (RoPE + SwiGLU + Weight Tying) Autoregressive Test ===")
print(f"Weight Tying Active : {llm.lm_head.weight is llm.token_emb.weight}")
print(f"Final Train Loss    : {loss.item():.4f}")
print(f"Prompt              : {test_prompt[0].tolist()}")
print(f"Generated Sequence  : {generated[0].tolist()} (Expected: [5, 6, 7, 8, 9, 10, 11, 12, 13])")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Positional Encodings** ផ្តល់ព័ត៌មានលំដាប់ដល់ Self-Attention ដែលមានលក្ខណៈ Permutation Equivariant៖ **RoPE (Rotary Position Embedding)** បង្វិល $\mathbf{Q}$ និង $\mathbf{K}$ ជាគូ $2\text{D}$ ធ្វើឱ្យ Attention Score អាស្រ័យតែលើ **ចម្ងាយធៀប $(n - m)$** និងជាស្តង់ដារនៃ LLMs ទំនើប។
* **Pre-Norm** ($\mathbf{x} + \text{Sublayer}(\text{RMSNorm}(\mathbf{x}))$) បង្កើត **Clean Residual Gradient Highway** ធ្វើឱ្យការហ្វឹកហាត់ Transformer ជ្រៅៗមានស្ថិរភាពជាង Post-Norm ឆ្ងាយ។
* **SwiGLU FFN** ($\text{SiLU}(\mathbf{x}\mathbf{W}_{\text{gate}}) \odot (\mathbf{x}\mathbf{W}_{\text{up}})$) ជាមួយ $d_{\text{ff}} = \frac{8}{3}d_{\text{model}}$ ផ្តល់គុណភាពល្អជាង Standard FFN ក្នុងចំនួនប៉ារ៉ាម៉ែត្រស្មើគ្នា ($8 d_{\text{model}}^2$) ហើយ **Weight Tying** ចែករំលែកទម្ងន់រវាង Input Embedding និង LM Head។
* **គ្រួសារ Transformer ទាំង $3$៖** **Encoder-Only** (Embeddings/Classification), **Decoder-Only** (Generative LLMs) និង **Encoder–Decoder** (Translation/Whisper)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជាម៉ូដែល Transformer ដែលគ្មាន Positional Encoding មិនអាចបែងចែកភាពខុសគ្នារវាងប្រយោគ *"A ឈ្នះ B"* និង *"B ឈ្នះ A"* បាន? ពន្យល់ដោយយោងទៅលើលក្ខណៈ **Permutation Equivariance** នៃ Self-Attention។
2. ម៉ូដែល LLM មួយមានទំហំវចនានុក្រម $\vert V \vert = 100,000$ ពាក្យ និងវិមាត្រ $d_{\text{model}} = 2,048$ (គ្មាន Bias)។ តើបច្ចេកទេស **Weight Tying** រវាង Input Token Embedding និង Output LM Head ជួយសន្សំប៉ារ៉ាម៉ែត្រសរុបបានប៉ុន្មានលាន?
3. ពន្យល់ពីមូលហេតុដែល **Pre-Norm** ($\mathbf{x} + \text{Sublayer}(\text{Norm}(\mathbf{x}))$) អាចហ្វឹកហាត់បណ្តាញ Transformer ជ្រៅ $64$ ស្រទាប់បានរលូនជាង **Post-Norm** ($\text{Norm}(\mathbf{x} + \text{Sublayer}(\mathbf{x}))$)។
4. ហេតុអ្វីបានជានៅក្នុង **SwiGLU FFN** វិស្វករកំណត់ $d_{\text{ff}} = \frac{8}{3} d_{\text{model}}$ ជំនួសឱ្យ $4 d_{\text{model}}$ ដូច Standard FFN? ចូរបង្ហាញតាមការរាប់ចំនួនប៉ារ៉ាម៉ែត្រ។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`RuntimeError: The size of tensor a (600) must match the size of tensor b (512)` លើ Learned Positional Embeddings!)៖** វិស្វករម្នាក់ប្រើ Learned Absolute Positional Embeddings (`self.pos_emb = nn.Embedding(512, d_model)`) ហើយបញ្ជូនឯកសារប្រវែង $600$ Tokens ចូលក្នុង Production ធ្វើឱ្យកម្មវិធីគាំងភ្លាមៗ!

* **សំណួរ៖** ហេតុអ្វីបានជា Learned Absolute Positional Embeddings គាំងនៅពេលប្រវែងលើស `512`? តើ Positional Encoding ទំនើបណាខ្លះ (ចំនួន $2$) ដែលអាចពង្រីកប្រវែង Context បានដោយមិនគាំង?

**ករណីទី ២ (Off-by-One Next-Token Target Alignment Bug ក្នុង Decoder-Only LLM Training!)៖** និស្សិតម្នាក់សរសេរ Training Loss សម្រាប់ `MiniCausalLLM` ដោយបញ្ជូន `logits = llm(seqs)` ធៀបនឹង `targets = seqs` ដោយ **ភ្លេចរំកិល `seqs[:, :-1]` និង `seqs[:, 1:]`**! ជាលទ្ធផល Train Loss ធ្លាក់ដល់ `0.0001` ភ្លាមៗ តែពេលហៅ `.generate()` ម៉ូដែលបង្កើតពាក្យដដែលៗឥតឈប់ឈរ (`[5, 5, 5, 5, 5]`)!

* **សំណួរ៖** ពន្យល់ពីមូលហេតុដែលការមិនរំកិល `[:-1]` និង `[1:]` ធ្វើឱ្យម៉ូដែលរៀនចម្លង Token បច្ចុប្បន្នជំនួសឱ្យការទស្សន៍ទាយ Token បន្ទាប់។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ ALiBi — Attention with Linear Biases — ពីសូន្យក្នុង PyTorch)៖**
   * សរសេរអនុគមន៍ `build_alibi_mask(num_heads: int, seq_len: int) -> torch.Tensor` ដែលបង្កើត Causal ALiBi Bias Matrix ទំហំ `(1, num_heads, seq_len, seq_len)` តាមរូបមន្ត៖
     * ជម្រាលប្រចាំ Head $h \in \{1, \dots, H\}$៖ $m_h = 2^{-8h / H}$
     * តម្លៃត្រង់ $(i, j)$៖ $-m_h \cdot (i - j)$ ចំពោះ $j \le i$ និង $-\infty$ ចំពោះ $j > i$។
   * ផ្ទៀងផ្ទាត់ថាត្រង់ $j = i$ Bias ស្មើ `0.0` ហើយកាន់តែអវិជ្ជមាននៅពេល $j$ នៅឆ្ងាយពី $i$។
2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់ Permutation Equivariance នៃ Encoder-Only Transformer ពេលគ្មាន PE ធៀបនឹងពេលមាន PE)៖**
   * បង្កើត `nn.TransformerEncoderLayer(d_model=32, nhead=4, batch_first=True)` និងលំដាប់ Tokens `X` ទំហំ `(1, 5, 32)` រួចបង្កើត `X_shuffled = X[:, [2, 0, 4, 1, 3], :]`។
   * **(ក)** បញ្ជូន `X` និង `X_shuffled` ដោយគ្មាន Positional Encoding ហើយផ្ទៀងផ្ទាត់ដោយ `torch.allclose` ថាទិន្នផលគ្រាន់តែប្តូរលំដាប់តាម `[2, 0, 4, 1, 3]` ប៉ុណ្ណោះ (**Permutation Equivariance**)!
   * **(ខ)** បន្ថែម `SinusoidalPositionalEncoding(32)` រួចផ្ទៀងផ្ទាត់ថាទិន្នផលលែងដូចគ្នាទៀតហើយ (ម៉ូដែលស្គាល់លំដាប់ពាក្យ!)។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ដោយសារ Self-Attention គណនា $\text{softmax}\!\left(\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}}\right)\mathbf{V}$ ដោយគ្មានព័ត៌មានទីតាំង ប្រសិនបើយើងឆ្លាស់លំដាប់ជួរដេកនៃ $\mathbf{X}$ ដោយម៉ាទ្រីសឆ្លាស់ $\mathbf{P}$ នោះទិន្នផលនឹងគ្រាន់តែឆ្លាស់តាម $\mathbf{P}$ ដូចគ្នា (**Permutation Equivariance**)។ ដូច្នេះតំណាងវ៉ិចទ័រនៃពាក្យ *"A"* និង *"B"* ក្នុង *"A ឈ្នះ B"* និង *"B ឈ្នះ A"* នៅតែដូចគ្នាបេះបិទ។
2. ម៉ាទ្រីស Embedding មួយមានទំហំ $100,000 \times 2,048 = 204,800,000$ ($\mathbf{204.8\text{ Million}}$ ប៉ារ៉ាម៉ែត្រ)។ ការប្រើ **Weight Tying** ចែករំលែកម៉ាទ្រីសតែមួយជំនួសឱ្យ $2$ ម៉ាទ្រីសដាច់ដោយឡែកពីគ្នា ជួយសន្សំបាន **$\mathbf{204.8\text{ Million}}$ ប៉ារ៉ាម៉ែត្រ** ($\approx 819\text{ MB}$ ជា `float32`)!
3. ក្នុង **Pre-Norm**, ដេរីវេនៃ Residual Stream $\mathbf{x}_L = \mathbf{x}_0 + \sum_{l=0}^{L-1} \text{Sublayer}_l(\text{Norm}(\mathbf{x}_l))$ មានតួម៉ាទ្រីសឯកតា $+\mathbf{I}$ ដោយផ្ទាល់ពីស្រទាប់ចុងក្រោយ $L$ មកស្រទាប់ទី $0$ (គ្មាន LayerNorm រារាំងផ្លូវ Residual មេទេ) ដូច្នេះក្រាដ្យង់មិនរលាយបាត់ ឬផ្ទុះនៅជំហានដំបូងៗឡើយ។
4. **Standard FFN** ប្រើម៉ាទ្រីស $2$ ទំហំ $(d \times 4d)$ និង $(4d \times d) \implies 4d^2 + 4d^2 = \mathbf{8d^2}$ ប៉ារ៉ាម៉ែត្រ។ **SwiGLU FFN** ប្រើម៉ាទ្រីស $3$ ($\mathbf{W}_{\text{gate}}, \mathbf{W}_{\text{up}}, \mathbf{W}_{\text{down}}$) ដូច្នេះដើម្បីឱ្យផលបូកប៉ារ៉ាម៉ែត្រស្មើ $8d^2$ ដែរ ត្រូវកំណត់ $3 \cdot d \cdot d_{\text{ff}} = 8d^2 \implies d_{\text{ff}} = \mathbf{\frac{8}{3} d_{\text{model}}}$។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`max_seq_len=512` Crash)៖** Learned Absolute Positional Embedding មានតារាងទំហំថេរ $512 \times d_{\text{model}}$ ដូច្នេះគ្មានវ៉ិចទ័រសម្រាប់ទីតាំងទី $513 \dots 600$ ឡើយ។ **ដំណោះស្រាយ៖** ប្រើ **RoPE (Rotary Position Embedding)** ឬ **ALiBi** (ឬ Sinusoidal PE) ដែលគណនាតាមរូបមន្តគណិតវិទ្យា និងអាចពង្រីកទៅប្រវែង Context វែងជាងពេលហ្វឹកហាត់បាន។
2. **ករណីទី ២ (Missing Shift `[:-1]` vs `[1:]`)៖** ក្នុង Causal Attention, Token ទី $t$ អាចមើលឃើញ Token ទី $t$ ខ្លួនឯង ($j \le t$)។ ប្រសិនបើ Target ត្រង់ទីតាំង $t$ គឺ Token ទី $t$ ដដែល ម៉ូដែលគ្រាន់តែរៀនអនុគមន៍ឯកតា (ចម្លង Input $x_t$ មកជា Output $x_t$ ដោយ $100\%$ Accuracy!) ដូច្នេះពេល Generate វាគ្រាន់តែចម្លងពាក្យចុងក្រោយដដែលៗ! **កូដកែសម្រួល៖** `logits = llm(seqs[:, :-1]); targets = seqs[:, 1:]`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ALiBi Causal Bias Matrix ពីសូន្យ ---
def build_alibi_mask(num_heads: int, seq_len: int) -> torch.Tensor:
    """បង្កើត ALiBi Causal Bias Matrix ទំហំ (1, num_heads, seq_len, seq_len)។"""
    # ជម្រាលប្រចាំ Head: m_h = 2^(-8 * h / H) សម្រាប់ h = 1..H
    slopes = 2.0 ** (-8.0 * torch.arange(1, num_heads + 1, dtype=torch.float32) / num_heads)  # (H,)

    # ម៉ាទ្រីសចម្ងាយធៀប (j - i): 0 លើអង្កត់ទ្រូងមេ, អវិជ្ជមាននៅត្រីកោណក្រោម (j < i)
    pos = torch.arange(seq_len)
    rel_dist = pos[None, :] - pos[:, None]  # (T, T), j - i <= 0 for causal part

    alibi = slopes[:, None, None] * rel_dist[None, :, :].float()  # (H, T, T)
    causal_inf = torch.triu(torch.full((seq_len, seq_len), float("-inf")), diagonal=1)
    return (alibi + causal_inf[None, :, :]).unsqueeze(0)          # (1, H, T, T)

alibi_m = build_alibi_mask(num_heads=4, seq_len=5)
print("=== Lab 1: ALiBi Causal Attention Bias Matrix ===")
print(f"Shape: {tuple(alibi_m.shape)} | Head 0 Bias Matrix:\n{alibi_m[0, 0].round(decimals=2)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Permutation Equivariance Audit (No PE vs Sinusoidal PE) ---
torch.manual_seed(42)
enc_layer = nn.TransformerEncoderLayer(d_model=32, nhead=4, dim_feedforward=64, dropout=0.0, batch_first=True)
enc_layer.eval()

perm = [2, 0, 4, 1, 3]
X_seq = torch.randn(1, 5, 32)
X_perm = X_seq[:, perm, :]

with torch.no_grad():
    # (ក) គ្មាន Positional Encoding -> Permutation Equivariant ១០០%!
    out_orig_no_pe = enc_layer(X_seq)
    out_perm_no_pe = enc_layer(X_perm)
    is_equivariant = torch.allclose(out_orig_no_pe[:, perm, :], out_perm_no_pe, atol=1e-5)

    # (ខ) មាន Sinusoidal Positional Encoding -> ស្គាល់លំដាប់ពាក្យ (លែង Equivariant ទៀតហើយ!)
    pe_mod = SinusoidalPositionalEncoding(d_model=32, max_len=32)
    out_orig_pe = enc_layer(pe_mod(X_seq))
    out_perm_pe = enc_layer(pe_mod(X_perm))
    still_same_with_pe = torch.allclose(out_orig_pe[:, perm, :], out_perm_pe, atol=1e-5)

print("=== Lab 2: Transformer Encoder Permutation Equivariance Audit ===")
print(f"Without PE -> Output just permutes identically (Order-Blind): {is_equivariant}")
print(f"With    PE -> Output changes with word order (Order-Aware): {not still_same_with_pe}")
```