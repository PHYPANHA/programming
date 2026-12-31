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

### មេរៀនទី ១២.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១២ និងផ្នែកទី ៤៖ ការកសាង End-to-End Transformer Intent Routing & Autoregressive Language Modeling Pipeline

*(Chapter 12 & Part 4 Capstone Lab: Building an End-to-End Transformer Pipeline with Custom BPE Tokenization, RoPE/SwiGLU Architecture, LoRA Fine-Tuning, and Nucleus Generation)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`nn.Module`, `F.scaled_dot_product_attention`, `nn.GRU`, `Dataset`, `DataLoader`), **NumPy**, **Scikit-Learn**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ១២ និងផ្នែកទី ៤ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម End-to-End NLP & LLM Pipeline ពីសូន្យ** ដែលផ្សំបញ្ចូលគ្នានូវ **Custom BPE Subword Tokenizer**, **Dynamic Batch Padding (`collate_fn`)**, **Pre-Norm RoPE + SwiGLU Transformer Backbone**, **LoRA Parameter-Efficient Adaptation** និង **Nucleus (Top-$p$) Decoding**។
2. **ប្រៀបធៀបដោយផ្ទាល់នូវប្រសិទ្ធភាព និងល្បឿន** រវាង **Bidirectional GRU Baseline** (មេរៀន ១២.១) និង **Bidirectional RoPE Transformer Encoder** (មេរៀន ១២.២–១២.៣) លើភារកិច្ច **AI Agent Intent Routing** ដោយប្រើ Masked Mean Pooling។
3. **អនុវត្តវដ្តជីវិតនៃ Autoregressive Causal LLM** ចាប់ពី **Next-Token Pretraining** (វាស់ដោយ **Perplexity**) $\to$ **Automatic LoRA Injection** (កកទម្ងន់ដើម $\mathbf{W}_0$, ហ្វឹកហាត់តែ Low-Rank $\mathbf{A}, \mathbf{B}$ ដែល $\mathbf{B} = \mathbf{0}$ នៅ $t = 0$) $\to$ **Zero-Latency Weight Merging** ($\mathbf{W}_{\text{merged}} = \mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$) $\to$ **Temperature + Top-$k$ + Top-$p$ Text Generation**។
4. **វេចខ្ចប់ Production Transformer Artifact** (`state_dict` + BPE Vocabulary/Merges + Architecture Config) និងផ្ទៀងផ្ទាត់ការ Reload Inference ដោយសុវត្ថិភាព (`weights_only=True`) គ្មាន Training–Serving Skew។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (System Architecture) — ១.៥ ម៉ោង

នៅក្នុងជំពូកទី ១២ ទាំងមូល (មេរៀន ១២.១–១២.៤) យើងបានសិក្សាពីការវិវត្តនៃ Sequence Modeling ចាប់ពី **RNN / LSTM / GRU** រហូតដល់ **Scaled Dot-Product Attention**, **Multi-Head / Grouped-Query Attention**, **Positional Encodings (RoPE)**, **Pre-Norm / SwiGLU Transformer** និង **BPE Tokenization + LoRA + Decoding Strategies**។ នៅក្នុងគម្រោងបញ្ចប់ជំពូកទី ១២ និងផ្នែកទី ៤ នេះ យើងនឹងផ្គុំសមាសភាគទាំងអស់នោះចូលជា **ប្រព័ន្ធ AI Agent Intent Router & Command Generator ពេញលេញ**។

### ២.១ ស្ថាបត្យកម្ម End-to-End Transformer Dual-Task System

```
  Raw Text Corpus (Intent Queries & Agent Action Templates)
                            │
                            ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ STAGE 1: Custom BPE Subword Tokenizer & Dynamic Batch Padding       │
  │   • Special Tokens: <pad>=0, <bos>=1, <eos>=2, <unk>=3              │
  │   • collate_fn -> input_ids (B, T_max) + attention_mask (B, T_max)  │
  └─────────────────────────┬───────────────────────────────────────────┘
                            │
        ┌───────────────────┴───────────────────┐
        ▼                                       ▼
┌───────────────────────────────┐   ┌───────────────────────────────────┐
│ TRACK A: Intent Classification│   │ TRACK B: Causal LLM + LoRA        │
│ • BiGRU Baseline vs.          │   │ • Causal Pre-Norm RoPE Transformer│
│   Bidirectional RoPE Encoder  │   │ • Weight-Tied LM Head (Perplexity)│
│ • Masked Mean Pooling         │   │ • LoRA Fine-Tuning (B=0 init)     │
│ • Multi-Class Cross-Entropy   │   │ • Merge Weights + Top-k/Top-p Gen │
└───────────────────────────────┘   └───────────────────────────────────┘
                            │
                            ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ STAGE 3: Production Artifact Bundle (weights_only=True Safe)        │
  │   • Save BPE Merges/Vocab + Model Config + Merged state_dict()      │
  └─────────────────────────────────────────────────────────────────────┘
```

### ២.២ វិធានវិស្វកម្មសំខាន់ៗទាំង ៤ ក្នុងគម្រោង Capstone នេះ

1. **Dynamic Batch Padding ជាមួយ `attention_mask` (គ្មាន Padding Pollution)៖**
   នៅក្នុង Encoder-Only Intent Classification ប្រយោគក្នុង Batch មានប្រវែងខុសគ្នា ហើយត្រូវបានបំពេញដោយ `<pad> = 0`។ យើងត្រូវបញ្ជូន `attention_mask` (`True` = Real Token, `False` = Pad) ចូលទាំង **Self-Attention** (បំបាំង $-\infty$ លើទីតាំង Pad) និង **Masked Mean Pooling** (គណនាមធ្យមភាគតែលើ Tokens ពិតប្រាកដ)។
2. **Next-Token Prediction Shift ក្នុង Autoregressive Pretraining & LoRA Fine-Tuning៖**
   សម្រាប់លំដាប់ប្រវែង $T$ ពាក្យ $[w_0, w_1, \dots, w_{T-1}]$, ម៉ូដែលទទួល `input_ids = seq[:, :-1]` ហើយទស្សន៍ទាយ `targets = seq[:, 1:]` ដោយប្រើ Causal Mask ($j \le i$) និងវាយតម្លៃតាម **Perplexity**: $\text{PPL} = \exp(\mathcal{L}_{\text{CE}})$។
3. **LoRA Injection & Zero-Latency Weight Merging៖**
   នៅពេល Fine-Tune Causal LLM ទៅកាន់ Domain ថ្មី (ឧ. ទម្រង់ពាក្យបញ្ជា API ពិសេស) យើងកកប៉ារ៉ាម៉ែត្រដើមទាំងអស់ (`requires_grad = False`), បញ្ចូលស្រទាប់ `LoRALinear` ($\mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$, $\mathbf{B} = \mathbf{0}$) លើ `w_q` និង `w_v`, ហ្វឹកហាត់ត្រឹម $\sim 5\%$–$10\%$ នៃប៉ារ៉ាម៉ែត្រ រួចបូកបញ្ចូលទម្ងន់ (`merge_weights()`) ដើម្បីឱ្យ Inference មានល្បឿន $100\%$ ដូចម៉ូដែលដើម!
4. **Controlled Nucleus (Top-$p$) + Top-$k$ Autoregressive Decoding៖**
   បញ្ឈប់ការបង្កើតអត្ថបទភ្លាមៗនៅពេលម៉ូដែលបញ្ចេញ `<eos>` Token ឬឈានដល់ `max_new_tokens`។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

កូដខាងក្រោមដំណើរការបានរលូន ១០០% ដោយប្រើ PyTorch (ទាំងលើ CPU និង CUDA GPU ដោយមិនពឹងផ្អែកលើអ៊ីនធឺណិត) ដោយបង្ហាញពីលំហូរទាំងមូលនៃ **Stage 1 $\to$ Track A $\to$ Track B $\to$ Stage 3**។

### ៣.១ Stage 1៖ Custom BPE Subword Tokenizer & Dynamic Batch Padding `collate_fn`

```python
import copy
import math
import random
import tempfile
import time
from collections import Counter
from pathlib import Path
from typing import Any

import torch
import torch.nn as nn
import torch.nn.functional as F
from torch.nn.utils.rnn import pad_sequence
from torch.utils.data import DataLoader, Dataset

def seed_everything(seed: int = 42) -> None:
    random.seed(seed)
    torch.manual_seed(seed)
    if torch.cuda.is_available():
        torch.cuda.manual_seed_all(seed)

# ==============================================================================
# STAGE 1: Custom BPE Subword Tokenizer (Serializable to Dict for Production)
# ==============================================================================
class CustomBPETokenizer:
    PAD_ID, BOS_ID, EOS_ID, UNK_ID = 0, 1, 2, 3

    def __init__(self) -> None:
        self.merges: list[tuple[str, str]] = []
        self.vocab: dict[str, int] = {"<pad>": 0, "<bos>": 1, "<eos>": 2, "<unk>": 3}
        self.id_to_token: dict[int, str] = {v: k for k, v in self.vocab.items()}

    def train(self, texts: list[str], num_merges: int = 45) -> "CustomBPETokenizer":
        word_freqs: Counter[tuple[str, ...]] = Counter()
        for text in texts:
            for word in text.lower().strip().split():
                syms = tuple(list(word) + ["</w>"])
                word_freqs[syms] += 1
                for ch in syms:
                    if ch not in self.vocab:
                        idx = len(self.vocab)
                        self.vocab[ch] = idx
                        self.id_to_token[idx] = ch

        for _ in range(num_merges):
            pair_freqs: Counter[tuple[str, str]] = Counter()
            for syms, freq in word_freqs.items():
                for i in range(len(syms) - 1):
                    pair_freqs[(syms[i], syms[i + 1])] += freq
            if not pair_freqs:
                break

            best_pair = max(pair_freqs, key=pair_freqs.get)
            merged = "".join(best_pair)
            self.merges.append(best_pair)
            if merged not in self.vocab:
                idx = len(self.vocab)
                self.vocab[merged] = idx
                self.id_to_token[idx] = merged

            new_word_freqs: Counter[tuple[str, ...]] = Counter()
            for syms, freq in word_freqs.items():
                updated: list[str] = []
                i = 0
                while i < len(syms):
                    if i < len(syms) - 1 and (syms[i], syms[i + 1]) == best_pair:
                        updated.append(merged)
                        i += 2
                    else:
                        updated.append(syms[i])
                        i += 1
                new_word_freqs[tuple(updated)] = freq
            word_freqs = new_word_freqs
        return self

    def encode(self, text: str, add_bos: bool = True, add_eos: bool = True) -> list[int]:
        ids: list[int] = [self.BOS_ID] if add_bos else []
        for word in text.lower().strip().split():
            syms = list(word) + ["</w>"]
            for pair in self.merges:
                merged = "".join(pair)
                i = 0
                updated: list[str] = []
                while i < len(syms):
                    if i < len(syms) - 1 and (syms[i], syms[i + 1]) == pair:
                        updated.append(merged)
                        i += 2
                    else:
                        updated.append(syms[i])
                        i += 1
                syms = updated
            ids.extend(self.vocab.get(s, self.UNK_ID) for s in syms)
        if add_eos:
            ids.append(self.EOS_ID)
        return ids

    def decode(self, token_ids: list[int]) -> str:
        pieces: list[str] = []
        for tid in token_ids:
            if tid in (self.PAD_ID, self.BOS_ID):
                continue
            if tid == self.EOS_ID:
                break
            pieces.append(self.id_to_token.get(tid, "<unk>"))
        return "".join(pieces).replace("</w>", " ").strip()

    def to_dict(self) -> dict[str, Any]:
        return {"merges": self.merges, "vocab": self.vocab}

    @classmethod
    def from_dict(cls, data: dict[str, Any]) -> "CustomBPETokenizer":
        tok = cls()
        tok.merges = [tuple(p) for p in data["merges"]]
        tok.vocab = dict(data["vocab"])
        tok.id_to_token = {v: k for k, v in tok.vocab.items()}
        return tok
```

### ៣.២ Track A៖ RoPE + SwiGLU Transformer Encoder ធៀបនឹង BiGRU Baseline (Intent Routing)

```python
# ==============================================================================
# CORE ARCHITECTURE: RMSNorm + RoPE + SwiGLU + Dual-Mode Transformer Backbone
# ==============================================================================
class RMSNorm(nn.Module):
    def __init__(self, dim: int, eps: float = 1e-6) -> None:
        super().__init__()
        self.eps = eps
        self.weight = nn.Parameter(torch.ones(dim))

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        rms = torch.sqrt(x.pow(2).mean(dim=-1, keepdim=True) + self.eps)
        return (x / rms) * self.weight

def build_rope_cache(head_dim: int, max_len: int = 128, base: float = 10000.0) -> tuple[torch.Tensor, torch.Tensor]:
    theta = 1.0 / (base ** (torch.arange(0, head_dim, 2, dtype=torch.float32) / head_dim))
    pos = torch.arange(max_len, dtype=torch.float32)
    freqs = torch.outer(pos, theta)
    emb = torch.cat([freqs, freqs], dim=-1)
    return emb.cos()[None, None, :, :], emb.sin()[None, None, :, :]

def apply_rope(q: torch.Tensor, k: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor) -> tuple[torch.Tensor, torch.Tensor]:
    T = q.size(2)
    c, s = cos[:, :, :T, :], sin[:, :, :T, :]
    q1, q2 = q.chunk(2, dim=-1)
    k1, k2 = k.chunk(2, dim=-1)
    q_rot = (q * c) + (torch.cat([-q2, q1], dim=-1) * s)
    k_rot = (k * c) + (torch.cat([-k2, k1], dim=-1) * s)
    return q_rot, k_rot

class RoPESelfAttention(nn.Module):
    def __init__(self, d_model: int, num_heads: int) -> None:
        super().__init__()
        self.num_heads = num_heads
        self.head_dim = d_model // num_heads
        self.w_q = nn.Linear(d_model, d_model, bias=False)
        self.w_k = nn.Linear(d_model, d_model, bias=False)
        self.w_v = nn.Linear(d_model, d_model, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

    def forward(
        self,
        x: torch.Tensor,
        cos: torch.Tensor,
        sin: torch.Tensor,
        is_causal: bool = False,
        key_padding_mask: torch.Tensor | None = None,
    ) -> torch.Tensor:
        B, T, D = x.shape
        q = self.w_q(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        k = self.w_k(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        v = self.w_v(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)

        q, k = apply_rope(q, k, cos, sin)

        if key_padding_mask is not None:
            attn_mask = torch.zeros((B, 1, 1, T), dtype=x.dtype, device=x.device)
            attn_mask = attn_mask.masked_fill(~key_padding_mask[:, None, None, :], float("-inf"))
            if is_causal:
                c_mask = torch.triu(torch.full((T, T), float("-inf"), dtype=x.dtype, device=x.device), diagonal=1)
                attn_mask = attn_mask + c_mask[None, None, :, :]
            out = F.scaled_dot_product_attention(q, k, v, attn_mask=attn_mask)
        else:
            out = F.scaled_dot_product_attention(q, k, v, is_causal=is_causal)

        return self.w_o(out.transpose(1, 2).contiguous().view(B, T, D))

class SwiGLUFFN(nn.Module):
    def __init__(self, d_model: int, d_ff: int) -> None:
        super().__init__()
        self.w_gate = nn.Linear(d_model, d_ff, bias=False)
        self.w_up = nn.Linear(d_model, d_ff, bias=False)
        self.w_down = nn.Linear(d_ff, d_model, bias=False)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.w_down(F.silu(self.w_gate(x)) * self.w_up(x))

class TransformerBlock(nn.Module):
    def __init__(self, d_model: int, num_heads: int, d_ff: int) -> None:
        super().__init__()
        self.norm1 = RMSNorm(d_model)
        self.attn = RoPESelfAttention(d_model, num_heads)
        self.norm2 = RMSNorm(d_model)
        self.ffn = SwiGLUFFN(d_model, d_ff)

    def forward(
        self, x: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor, is_causal: bool, mask: torch.Tensor | None
    ) -> torch.Tensor:
        x = x + self.attn(self.norm1(x), cos, sin, is_causal=is_causal, key_padding_mask=mask)
        x = x + self.ffn(self.norm2(x))
        return x

class UnifiedTransformer(nn.Module):
    """គាំទ្រទាំង Encoder-Only Intent Classification និង Causal Decoder Language Modeling!"""

    def __init__(
        self, vocab_size: int, d_model: int = 64, num_heads: int = 4, num_layers: int = 2, num_classes: int = 3, max_len: int = 128
    ) -> None:
        super().__init__()
        self.token_emb = nn.Embedding(vocab_size, d_model, padding_idx=0)
        d_ff = int((8 / 3) * d_model)
        self.blocks = nn.ModuleList([TransformerBlock(d_model, num_heads, d_ff) for _ in range(num_layers)])
        self.final_norm = RMSNorm(d_model)

        # Heads សម្រាប់ភារកិច្ចទាំង ២
        self.cls_head = nn.Linear(d_model, num_classes)
        self.lm_head = nn.Linear(d_model, vocab_size, bias=False)
        self.lm_head.weight = self.token_emb.weight  # Weight Tying!

        cos, sin = build_rope_cache(d_model // num_heads, max_len=max_len)
        self.register_buffer("rope_cos", cos)
        self.register_buffer("rope_sin", sin)

    def encode_sequence(
        self, input_ids: torch.Tensor, is_causal: bool = False, attention_mask: torch.Tensor | None = None
    ) -> torch.Tensor:
        h = self.token_emb(input_ids)
        for blk in self.blocks:
            h = blk(h, self.rope_cos, self.rope_sin, is_causal=is_causal, mask=attention_mask)
        return self.final_norm(h)

    def forward_classify(self, input_ids: torch.Tensor, attention_mask: torch.Tensor) -> torch.Tensor:
        h = self.encode_sequence(input_ids, is_causal=False, attention_mask=attention_mask)
        # Masked Mean Pooling (គណនាមធ្យមភាគតែលើ Real Tokens មិនរាប់ <pad>=0!)
        mask_f = attention_mask.unsqueeze(-1).float()
        pooled = (h * mask_f).sum(dim=1) / mask_f.sum(dim=1).clamp(min=1.0)
        return self.cls_head(pooled)

    def forward_lm(self, input_ids: torch.Tensor) -> torch.Tensor:
        h = self.encode_sequence(input_ids, is_causal=True, attention_mask=None)
        return self.lm_head(h)

class BiGRUBaseline(nn.Module):
    """ម៉ូដែលប្រៀបធៀបពីមេរៀន ១២.១៖ Bidirectional GRU + Masked Mean Pooling។"""

    def __init__(self, vocab_size: int, emb_dim: int = 32, hidden_dim: int = 32, num_classes: int = 3) -> None:
        super().__init__()
        self.emb = nn.Embedding(vocab_size, emb_dim, padding_idx=0)
        self.gru = nn.GRU(emb_dim, hidden_dim, batch_first=True, bidirectional=True)
        self.head = nn.Linear(hidden_dim * 2, num_classes)

    def forward(self, input_ids: torch.Tensor, attention_mask: torch.Tensor) -> torch.Tensor:
        h, _ = self.gru(self.emb(input_ids))
        mask_f = attention_mask.unsqueeze(-1).float()
        pooled = (h * mask_f).sum(dim=1) / mask_f.sum(dim=1).clamp(min=1.0)
        return self.head(pooled)
```

### ៣.៣ Track B & Stage 3៖ LoRA Fine-Tuning, Zero-Latency Merging, Nucleus Generation & Production Bundle

```python
# ==============================================================================
# LoRA INJECTION, WEIGHT MERGING & TOP-K / TOP-P (NUCLEUS) DECODING
# ==============================================================================
class LoRALinear(nn.Module):
    def __init__(self, base: nn.Linear, rank: int = 4, alpha: float = 8.0) -> None:
        super().__init__()
        self.base = base
        for p in self.base.parameters():
            p.requires_grad = False
        self.scaling = alpha / rank
        self.lora_A = nn.Parameter(torch.empty(rank, base.in_features))
        self.lora_B = nn.Parameter(torch.zeros(base.out_features, rank))  # B = 0 នៅ t=0!
        nn.init.kaiming_uniform_(self.lora_A, a=math.sqrt(5))

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.base(x) + F.linear(F.linear(x, self.lora_A), self.lora_B) * self.scaling

    @torch.no_grad()
    def merge_weights(self) -> nn.Linear:
        self.base.weight.add_((self.lora_B @ self.lora_A) * self.scaling)
        return self.base

def inject_lora_adapters(model: nn.Module, targets: tuple[str, ...] = ("w_q", "w_v"), rank: int = 4) -> None:
    for p in model.parameters():
        p.requires_grad = False
    for name, mod in list(model.named_modules()):
        if isinstance(mod, nn.Linear) and any(t in name for t in targets):
            parts = name.split(".")
            parent = model
            for part in parts[:-1]:
                parent = getattr(parent, part)
            setattr(parent, parts[-1], LoRALinear(mod, rank=rank, alpha=rank * 2.0))

def merge_all_lora(model: nn.Module) -> None:
    for name, mod in list(model.named_modules()):
        if isinstance(mod, LoRALinear):
            parts = name.split(".")
            parent = model
            for part in parts[:-1]:
                parent = getattr(parent, part)
            setattr(parent, parts[-1], mod.merge_weights())

@torch.inference_mode()
def generate_nucleus(
    model: UnifiedTransformer,
    tokenizer: CustomBPETokenizer,
    prompt: str,
    max_new_tokens: int = 12,
    temperature: float = 0.7,
    top_k: int = 5,
    top_p: float = 0.90,
) -> str:
    model.eval()
    ids = tokenizer.encode(prompt, add_bos=True, add_eos=False)
    idx = torch.tensor([ids], dtype=torch.long)

    for _ in range(max_new_tokens):
        logits = model.forward_lm(idx)[:, -1, :].squeeze(0)  # (vocab_size,)
        if temperature <= 0.0:
            next_id = int(logits.argmax(dim=-1).item())
        else:
            scaled = logits / temperature
            if top_k > 0:
                kth = torch.topk(scaled, min(top_k, scaled.size(-1))).values[-1]
                scaled = scaled.masked_fill(scaled < kth, float("-inf"))
            if 0.0 < top_p < 1.0:
                s_logits, s_idx = torch.sort(scaled, descending=True)
                cum_probs = torch.cumsum(F.softmax(s_logits, dim=-1), dim=-1)
                rm = cum_probs > top_p
                rm[1:] = rm[:-1].clone()
                rm[0] = False
                scaled = scaled.scatter(0, s_idx[rm], float("-inf"))
            next_id = int(torch.multinomial(F.softmax(scaled, dim=-1), 1).item())

        idx = torch.cat([idx, torch.tensor([[next_id]], dtype=torch.long)], dim=1)
        if next_id == tokenizer.EOS_ID:
            break

    return tokenizer.decode(idx[0].tolist())

# ==============================================================================
# END-TO-END EXECUTION: BPE + BiGRU vs RoPE Transformer + LoRA + Bundle Save
# ==============================================================================
if __name__ == "__main__":
    seed_everything(42)

    # ១. បង្កើតទិន្នន័យ AI Agent Intent Routing (3 Intents) & Action Templates
    intent_samples = [
        # Intent 0: sql_analytics
        ("calculate total revenue for january", 0), ("show monthly sales growth report", 0),
        ("query top customers by order amount", 0), ("count completed transactions today", 0),
        ("get average order value by region", 0), ("check revenue trend in phnom penh", 0),
        # Intent 1: rag_search
        ("search refund policy for electronics", 1), ("find annual leave rules in handbook", 1),
        ("lookup return policy document details", 1), ("retrieve company guideline on remote work", 1),
        ("read hr policy for sick leave days", 1), ("search knowledge base for warranty terms", 1),
        # Intent 2: system_debug
        ("fix database lock error err-5012", 2), ("debug cuda out of memory crash", 2),
        ("resolve api timeout latency issue", 2), ("troubleshoot vector index search error", 2),
        ("diagnose server connection failure now", 2), ("fix rate limit 429 error in agent", 2),
    ]

    # បង្កើនទិន្នន័យដោយបន្ថែមពាក្យនាំមុខចម្រុះ (Data Augmentation សម្រាប់អត្ថបទ)
    prefixes = ["please ", "can you ", "agent ", ""]
    expanded_data = [(p + txt, lbl) for txt, lbl in intent_samples for p in prefixes]
    random.shuffle(expanded_data)

    train_data = expanded_data[:54]
    test_data = expanded_data[54:]

    # ហ្វឹកហាត់ Custom BPE Tokenizer តែលើ Training Texts (គ្មាន Data Leakage!)
    tokenizer = CustomBPETokenizer().train([t for t, _ in train_data], num_merges=40)
    V = len(tokenizer.vocab)
    print(f"=== STAGE 1: Custom BPE Tokenizer Trained (Vocab Size = {V}) ===")

    def collate_cls(batch: list[tuple[str, int]]) -> tuple[torch.Tensor, torch.Tensor, torch.Tensor]:
        seqs = [torch.tensor(tokenizer.encode(t), dtype=torch.long) for t, _ in batch]
        labels = torch.tensor([y for _, y in batch], dtype=torch.long)
        padded = pad_sequence(seqs, batch_first=True, padding_value=tokenizer.PAD_ID)
        mask = padded != tokenizer.PAD_ID
        return padded, mask, labels

    train_loader = DataLoader(train_data, batch_size=16, shuffle=True, collate_fn=collate_cls)
    test_ids, test_mask, test_labels = collate_cls(test_data)

    # ២. TRACK A: ប្រៀបធៀប BiGRU Baseline vs RoPE + SwiGLU Transformer Encoder
    model_cfg = {"vocab_size": V, "d_model": 64, "num_heads": 4, "num_layers": 2, "num_classes": 3, "max_len": 64}
    bigru = BiGRUBaseline(vocab_size=V, emb_dim=32, hidden_dim=32, num_classes=3)
    transformer = UnifiedTransformer(**model_cfg)

    print("\n=== TRACK A: Intent Routing Benchmark (BiGRU vs RoPE+SwiGLU Transformer) ===")
    for name, net in [("BiGRU Baseline      ", bigru), ("RoPE+SwiGLU Encoder ", transformer)]:
        seed_everything(42)
        opt = torch.optim.AdamW(net.parameters(), lr=5e-3, weight_decay=1e-2)
        t0 = time.perf_counter()
        net.train()
        for _ in range(35):
            for xb, mb, yb in train_loader:
                opt.zero_grad(set_to_none=True)
                loss = F.cross_entropy(net.forward_classify(xb, mb) if isinstance(net, UnifiedTransformer) else net(xb, mb), yb)
                loss.backward()
                opt.step()
        fit_ms = (time.perf_counter() - t0) * 1000
        net.eval()
        with torch.no_grad():
            logits = net.forward_classify(test_ids, test_mask) if isinstance(net, UnifiedTransformer) else net(test_ids, test_mask)
            acc = float((logits.argmax(dim=-1) == test_labels).float().mean().item())
        print(f"  {name} | Test Acc: {acc*100:6.2f}% | Fit Time: {fit_ms:6.1f} ms")

    # ៣. TRACK B: Causal Language Model Pretraining -> LoRA Fine-Tuning -> Zero-Latency Merge
    pretrain_corpus = [
        "intent sql_analytics -> action run_sql_query",
        "intent rag_search -> action search_vector_db",
        "intent system_debug -> action inspect_error_logs",
    ] * 16
    lm_seqs = pad_sequence([torch.tensor(tokenizer.encode(s), dtype=torch.long) for s in pretrain_corpus], batch_first=True)

    opt_lm = torch.optim.AdamW(transformer.parameters(), lr=5e-3)
    transformer.train()
    for _ in range(40):
        opt_lm.zero_grad(set_to_none=True)
        lm_logits = transformer.forward_lm(lm_seqs[:, :-1])
        lm_loss = F.cross_entropy(lm_logits.reshape(-1, V), lm_seqs[:, 1:].reshape(-1), ignore_index=0)
        lm_loss.backward()
        opt_lm.step()

    pretrain_ppl = float(torch.exp(lm_loss).item())

    # Inject LoRA Adapters លើ w_q និង w_v ដើម្បីសម្របទៅកាន់ពាក្យបញ្ជាថ្មីពិសេស (Domain Adaptation!)
    total_before = sum(p.numel() for p in transformer.parameters())
    inject_lora_adapters(transformer, targets=("w_q", "w_v"), rank=4)
    trainable_lora = sum(p.numel() for p in transformer.parameters() if p.requires_grad)

    finetune_corpus = [
        "intent security_audit -> action verify_zero_trust_token",
    ] * 20
    ft_seqs = pad_sequence([torch.tensor(tokenizer.encode(s), dtype=torch.long) for s in finetune_corpus], batch_first=True)
    opt_lora = torch.optim.AdamW([p for p in transformer.parameters() if p.requires_grad], lr=1e-2)

    transformer.train()
    for _ in range(35):
        opt_lora.zero_grad(set_to_none=True)
        ft_logits = transformer.forward_lm(ft_seqs[:, :-1])
        ft_loss = F.cross_entropy(ft_logits.reshape(-1, V), ft_seqs[:, 1:].reshape(-1), ignore_index=0)
        ft_loss.backward()
        opt_lora.step()

    # Merge LoRA Weights ត្រឡប់ចូល Base Linear Layers (Zero Inference Latency!)
    merge_all_lora(transformer)

    print("\n=== TRACK B: Causal Pretraining -> LoRA Fine-Tuning -> Weight Merging ===")
    print(f"Pretrained LM Perplexity   : {pretrain_ppl:.3f}")
    print(f"LoRA Trainable Params      : {trainable_lora:,} / {total_before:,} ({trainable_lora/total_before*100:.2f}% — Saved {(1-trainable_lora/total_before)*100:.1f}%!)")
    print(f"Generated (Greedy, T=0)    : '{generate_nucleus(transformer, tokenizer, 'intent security_audit ->', temperature=0.0)}'")
    print(f"Generated (Nucleus p=0.9)  : '{generate_nucleus(transformer, tokenizer, 'intent rag_search ->', temperature=0.6, top_k=5, top_p=0.9)}'")

    # ៤. STAGE 3: រក្សាទុក Production Bundle (Safe weights_only=True) និងផ្ទៀងផ្ទាត់ Reload!
    with tempfile.TemporaryDirectory() as tmpdir:
        bundle_path = Path(tmpdir) / "unified_transformer_bundle.pt"
        torch.save(
            {
                "model_cfg": model_cfg,
                "tokenizer_data": tokenizer.to_dict(),
                "model_state_dict": transformer.state_dict(),
            },
            bundle_path,
        )

        loaded_bundle = torch.load(bundle_path, map_location="cpu", weights_only=True)
        reloaded_tok = CustomBPETokenizer.from_dict(loaded_bundle["tokenizer_data"])
        reloaded_model = UnifiedTransformer(**loaded_bundle["model_cfg"])
        reloaded_model.load_state_dict(loaded_bundle["model_state_dict"])

        out_reloaded = generate_nucleus(reloaded_model, reloaded_tok, "intent sql_analytics ->", temperature=0.0)
        print(f"\n=== STAGE 3: Production Bundle Reloaded ({bundle_path.stat().st_size / 1024:.1f} KB) ===")
        print(f"Reloaded Inference Output  : '{out_reloaded}' (weights_only=True Verified!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន ជំពូកទី ១២ និងផ្នែកទី ៤ (Chapter 12 & Part 4 Summary)

* **End-to-End Transformer Pipeline** បង្ហាញពីការរួមបញ្ចូលគ្នាយ៉ាងស្អាតរវាង **Custom BPE Subword Tokenization** (ហ្វឹកហាត់តែលើ Training Set ដើម្បីការពារ Data Leakage), **Dynamic Batch Padding (`collate_fn` + `attention_mask`)**, **Pre-Norm RoPE + SwiGLU Transformer** (ដែលដំណើរការបានទាំង Bidirectional Encoder និង Causal Decoder), **LoRA Adaptation + Zero-Latency Weight Merging** និង **Nucleus (Top-$p$) Generation**។

### សង្ខេបរួមនៃជំពូកទី ១២៖ RNNs, Attention និង Transformers (៣៥ ម៉ោង)

1. **មេរៀន ១២.១៖** Sequence Modeling, Vanilla RNN & BPTT (Vanishing/Exploding Gradients), LSTM (Cell State Gradient Highway), GRU និង `pack_padded_sequence`។
2. **មេរៀន ១២.២៖** Seq2Seq Attention (Bahdanau/Luong), Scaled Dot-Product Self-Attention ($\frac{1}{\sqrt{d_k}}$), Multi-Head Attention (MHA), Padding/Causal Masks និង Grouped-Query Attention (GQA / KV Cache)។
3. **មេរៀន ១២.៣៖** ស្ថាបត្យកម្ម Transformer ពេញលេញ៖ Positional Encodings (Sinusoidal, RoPE, ALiBi), Pre-Norm vs. Post-Norm, SwiGLU FFN, Weight Tying និង Encoder/Decoder Variants។
4. **មេរៀន ១២.៤៖** Subword Tokenization (BPE, WordPiece, SentencePiece), Hugging Face `transformers`, LoRA/QLoRA និង Decoding Strategies (Greedy, Beam, Top-$k$, Top-$p$)។
5. **មេរៀន ១២.៥៖** End-to-End Transformer Intent Routing & Autoregressive Language Modeling Capstone।

### សង្ខេបរួមនៃផ្នែកទី ៤៖ Deep Learning និងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត (១០០ ម៉ោង — ជំពូកទី ១០, ១១ និង ១២)

ការបញ្ចប់មេរៀនទី ១២.៥ នេះ គឺជាការបិទបញ្ចប់ **ផ្នែកទី ៤ ទាំងមូល ($100$ ម៉ោង)** ដែលបំពាក់សមត្ថភាពពេញលេញផ្នែក Deep Learning ទំនើប៖

* **ជំពូកទី ១០ (៣៥ ម៉ោង)៖** Perceptron, MLP, Backpropagation, Xavier/He Init, AdamW, Warmup+Cosine, Dropout, LayerNorm/RMSNorm និង Production PyTorch (AMP, Gradient Accumulation, Checkpointing, `torch.compile`)។
* **ជំពូកទី ១១ (៣០ ម៉ោង)៖** CNNs (Conv2d, Pooling, Receptive Field), ResNet, MobileNet, ConvNeXt, Transfer Learning, MixUp/CutMix, Grad-CAM, Object Detection (IoU/NMS/YOLO), Segmentation (U-Net/Dice) និង Vision Transformers (ViT)។
* **ជំពូកទី ១២ (៣៥ ម៉ោង)៖** RNN/LSTM/GRU, Self-Attention & GQA, Complete RoPE/SwiGLU Transformer, Subword Tokenization, LoRA/PEFT និង Autoregressive Decoding។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១២ (Chapter 12 Capstone Assessment) — ១.៥ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. នៅក្នុង `UnifiedTransformer` (ផ្នែក ៣.២) យើងបានប្រើស្ថាបត្យកម្ម Backbone តែមួយ (`RoPESelfAttention` + `SwiGLUFFN` + `RMSNorm`) សម្រាប់ទាំង **Intent Classification** និង **Autoregressive Language Modeling**។ តើភាពខុសគ្នាស្នូលទាំង $2$ រវាងរបៀបដំណើរការទាំងពីរនេះគឺជាអ្វី? (ពិភាក្សាអំពី **Attention Mask** និង **Output Pooling / Token Position**)។
2. ហេតុអ្វីបានជាការហ្វឹកហាត់ `CustomBPETokenizer.train(...)` ត្រូវតែធ្វើឡើង **តែលើ `train_data` ប៉ុណ្ណោះ** មិនត្រូវបញ្ចូល `test_data`? តើអ្វីនឹងកើតឡើងនៅពេល `encode()` ជួបតួអក្សរថ្មីដែលមិនធ្លាប់មានក្នុង `train_data`?
3. ពន្យល់ពីដំណើរការទាំង $3$ ដំណាក់កាលនៃ **LoRA Lifecycle** ក្នុង Track B (`inject_lora_adapters` $\to$ Training $\to$ `merge_all_lora`)។ ហេតុអ្វីបានជាបន្ទាប់ពីហៅ `merge_all_lora(transformer)` យើងអាចរក្សាទុក `transformer.state_dict()` ដូច `nn.Linear` ធម្មតាដោយមិនចាំបាច់មានថ្នាក់ `LoRALinear` ពេល Reload Inference?
4. ហេតុអ្វីបានជានៅក្នុង `generate_nucleus(...)` យើងបញ្ឈប់រង្វិលជុំភ្លាមៗនៅពេល `next_id == tokenizer.EOS_ID`? តើនឹងមានអ្វីកើតឡើងប្រសិនបើភ្លេចពិនិត្យលក្ខខណ្ឌ `<eos>` នេះ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Padding Pollution ក្នុង Mean Pooling នៃ Encoder-Only Transformer!)៖** និស្សិតម្នាក់សង្ខេបទិន្នផលនៃ Encoder `h` ទំហំ `(B, T_max, d_model)` ដោយសរសេរ `pooled = h.mean(dim=1)` (គណនាមធ្យមភាគលើគ្រប់ទីតាំង រួមទាំង `<pad>` Tokens) ជំនួសឱ្យ Masked Mean Pooling។ ជាលទ្ធផល នៅពេលបញ្ជូនប្រយោគខ្លីតែឯង (`batch_size=1`, គ្មាន Pad) ធៀបនឹងពេលបញ្ជូនប្រយោគដដែលក្នុង Batch ជាមួយប្រយោគវែង (`T_max=20`, មាន $16$ Pads) លទ្ធផលទស្សន៍ទាយខុសគ្នាស្រឡះ!

* **សំណួរ៖** ពន្យល់ពីមូលហេតុដែល `h.mean(dim=1)` ធ្វើឱ្យ Batch Size $= 1$ ខុសពី Batch Size $> 1$ (Training–Serving Skew!) និងសរសេររូបមន្ត Masked Mean Pooling ត្រឹមត្រូវ។

**ករណីទី ២ (`RuntimeError: Error(s) in loading state_dict` ក្រោយ Inject LoRA ដោយភ្លេច `merge_all_lora`!)៖** វិស្វករម្នាក់ហ្វឹកហាត់ LoRA លើ `UnifiedTransformer` ហើយរក្សាទុក `torch.save(model.state_dict(), "ckpt.pt")` **ដោយភ្លេចហៅ `merge_all_lora(model)` ជាមុន**។ នៅពេល Reload ចូល `reloaded_model = UnifiedTransformer(...)`, PyTorch លោត Error ថា `Unexpected key(s) in state_dict: "blocks.0.attn.w_q.lora_A", "blocks.0.attn.w_q.lora_B", "blocks.0.attn.w_q.base.weight"`!

* **សំណួរ៖** ហេតុអ្វីបានជា Keys ក្នុង `state_dict` ផ្លាស់ប្តូរទៅជា `.base.weight`, `.lora_A`, `.lora_B` ហើយត្រូវដោះស្រាយយ៉ាងដូចម្តេចមុនពេល `torch.save`?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១២ (Chapter 12 Capstone Labs)

1. **លំហាត់ទី ១ (ពង្រីក `UnifiedTransformer` ដោយបន្ថែម Grouped-Query Attention — GQA `num_kv_heads = 2` ទល់នឹង `num_q_heads = 4`!)៖**

   * កែសម្រួលថ្នាក់ `RoPESelfAttention` (ផ្នែក ៣.២) ឱ្យទទួលប៉ារ៉ាម៉ែត្រ `num_kv_heads: int = 2` (ប្រើ `repeat_interleave` ដូចមេរៀន ១២.២)។
   * ប្រៀបធៀបចំនួនប៉ារ៉ាម៉ែត្រសរុបនៃ `UnifiedTransformer` រវាង **MHA (`num_kv_heads=4`)** និង **GQA (`num_kv_heads=2`)** ព្រមទាំងផ្ទៀងផ្ទាត់ថាទាំង `forward_classify` និង `forward_lm` ដំណើរការត្រឹមត្រូវ!

2. **លំហាត់ទី ២ (ការប្រៀបធៀប Perplexity នៃ Causal LLM នៅលើ Unseen Prompts និង Beam/Greedy vs. Nucleus Sampling Diversity)៖**

   * សរសេរអនុគមន៍ `compute_sequence_perplexity(model, tokenizer, text) -> float` ដែលគណនា Perplexity នៃប្រយោគមួយ។
   * ប្រៀបធៀប Perplexity នៃប្រយោគដែលម៉ូដែលធ្លាប់រៀន (`"intent security_audit -> action verify_zero_trust_token"`) ធៀបនឹងប្រយោគរញ៉េរញ៉ៃគ្មានន័យ (`"action intent -> security_audit verify_zero_trust_token"`) ដើម្បីផ្ទៀងផ្ទាត់ថាម៉ូដែលយល់វេយ្យាករណ៍ និងលំដាប់ពាក្យត្រឹមត្រូវ!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ភាពខុសគ្នាស្នូលទាំង $2$ រវាង Encoder-Only Classification និង Causal Decoder LM លើ Backbone តែមួយ៖
   * **(១) Attention Mask:** Classification ប្រើ **Bidirectional Self-Attention (`is_causal=False`)** ដើម្បីឱ្យគ្រប់ពាក្យមើលឃើញបរិបទទាំងមុខនិងក្រោយ ចំណែក Causal LM ប្រើ **Causal Mask (`is_causal=True`)** ដើម្បីបិទបាំងពាក្យអនាគត ($j > i$)។
   * **(២) Output Aggregation:** Classification ប្រើ **Masked Mean Pooling** ឆ្លងកាត់គ្រប់ Tokens បង្កើតជាវ៉ិចទ័រតែ $1$ សម្រាប់ `cls_head` ចំណែក Causal LM រក្សាគ្រប់ជំហាន $t = 0 \dots T-2$ ដើម្បីទស្សន៍ទាយ Token បន្ទាប់ $t+1$ តាម `lm_head`។
2. ការហ្វឹកហាត់ Tokenizer លើ `test_data` នឹងបង្ក **Vocabulary / Subword Leakage** (ធ្វើឱ្យពាក្យកម្រក្នុង Test Set ត្រូវបាន Merge ជា Token តែមួយជំនួសឱ្យការបំបែកជាតួអក្សរ/បំណែករងដូចក្នុងផលិតកម្មពិត)។ នៅពេល `encode()` ជួបតួអក្សរថ្មីដែលមិនស្គាល់ វានឹងបម្លែងតួអក្សរនោះទៅជា **`<unk>` (`UNK_ID = 3`)** ដោយមិនគាំងកម្មវិធីឡើយ។
3. ក្នុង **LoRA Lifecycle**: `inject_lora_adapters` កក $\mathbf{W}_0$ និងរុំវាក្នុង `LoRALinear` ដោយបន្ថែម $\mathbf{A}, \mathbf{B}$ ($\mathbf{B} = \mathbf{0}$ នៅ $t = 0$); ពេល Training មានតែ $\mathbf{A}, \mathbf{B}$ ប៉ុណ្ណោះដែលមាន `requires_grad=True`; ហើយនៅពេលហៅ `merge_all_lora(model)` វាគណនា $\mathbf{W}_0 \leftarrow \mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$ ហើយជំនួស `LoRALinear` ត្រឡប់ទៅជា `nn.Linear` ដើមវិញ ធ្វើឱ្យរចនាសម្ព័ន្ធ និង Keys នៃ `state_dict()` ដូច `UnifiedTransformer` ដើម $100\%$!
4. នៅពេលម៉ូដែលបញ្ចេញ `<eos>` (`EOS_ID`) វាមានន័យថាប្រយោគបានបញ្ចប់ពេញលេញហើយ។ ប្រសិនបើភ្លេច `if next_id == tokenizer.EOS_ID: break`, ម៉ូដែលនឹងបន្តបង្កើតពាក្យរវើរវាយ (Hallucination / Garbage Loops) រហូតដល់ពេញ `max_new_tokens`!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`h.mean(dim=1)` Padding Skew)៖** នៅពេលមាន `<pad>` Tokens ចំនួន $16$ ខ្ទង់, `h.mean(dim=1)` បូកបញ្ចូលវ៉ិចទ័រនៃ `<pad>` ទាំង $16$ នោះហើយចែកនឹង $20$ (ជំនួសឱ្យការចែកនឹង $4$ Tokens ពិត) ធ្វើឱ្យតម្លៃវ៉ិចទ័ររួមតូចខុសពីពេល `batch_size=1` ដែលគ្មាន Padding!
   * **កូដកែសម្រួល (Masked Mean Pooling)៖**
     ```python
     mask_f = attention_mask.unsqueeze(-1).float()  # (B, T, 1)
     pooled = (h * mask_f).sum(dim=1) / mask_f.sum(dim=1).clamp(min=1.0)
     ```
2. **ករណីទី ២ (Unmerged LoRA `state_dict` Mismatch)៖** មុនពេល `merge_all_lora`, ស្រទាប់ `w_q` ត្រូវបានជំនួសដោយ `LoRALinear` ដែលមាន Submodule `.base` និង Parameters `.lora_A`, `.lora_B` ដូច្នេះឈ្មោះ Keys ខុសពី `nn.Linear` ដើម។ **ដំណោះស្រាយ៖** ត្រូវហៅ **`merge_all_lora(model)`** ជាមុនសិនមុននឹង `torch.save(model.state_dict(), ...)` (ឬប្រើ `peft_model.merge_and_unload()` ក្នុង Hugging Face PEFT)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

# --- ដំណោះស្រាយលំហាត់ទី ១៖ UnifiedTransformer ជាមួយ Grouped-Query Attention (GQA) ---
class GQARoPESelfAttention(nn.Module):
    def __init__(self, d_model: int, num_q_heads: int, num_kv_heads: int) -> None:
        super().__init__()
        assert d_model % num_q_heads == 0 and num_q_heads % num_kv_heads == 0
        self.num_q_heads = num_q_heads
        self.num_kv_heads = num_kv_heads
        self.num_groups = num_q_heads // num_kv_heads
        self.head_dim = d_model // num_q_heads

        self.w_q = nn.Linear(d_model, num_q_heads * self.head_dim, bias=False)
        self.w_k = nn.Linear(d_model, num_kv_heads * self.head_dim, bias=False)
        self.w_v = nn.Linear(d_model, num_kv_heads * self.head_dim, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

    def forward(self, x: torch.Tensor, cos: torch.Tensor, sin: torch.Tensor, is_causal: bool = False) -> torch.Tensor:
        B, T, D = x.shape
        q = self.w_q(x).view(B, T, self.num_q_heads, self.head_dim).transpose(1, 2)
        k = self.w_k(x).view(B, T, self.num_kv_heads, self.head_dim).transpose(1, 2)
        v = self.w_v(x).view(B, T, self.num_kv_heads, self.head_dim).transpose(1, 2)

        q, k = apply_rope(q, k, cos, sin)
        k_rep = k.repeat_interleave(self.num_groups, dim=1)
        v_rep = v.repeat_interleave(self.num_groups, dim=1)

        out = F.scaled_dot_product_attention(q, k_rep, v_rep, is_causal=is_causal)
        return self.w_o(out.transpose(1, 2).contiguous().view(B, T, D))

mha_attn = GQARoPESelfAttention(d_model=64, num_q_heads=4, num_kv_heads=4)
gqa_attn = GQARoPESelfAttention(d_model=64, num_q_heads=4, num_kv_heads=2)
x_dummy = torch.randn(2, 8, 64)
cos_d, sin_d = build_rope_cache(16, 32)

print("=== Lab 1: MHA (4 KV Heads) vs GQA (2 KV Heads) Parameter & Output Check ===")
print(f"MHA Params: {sum(p.numel() for p in mha_attn.parameters()):,} | Out: {tuple(mha_attn(x_dummy, cos_d, sin_d, True).shape)}")
print(f"GQA Params: {sum(p.numel() for p in gqa_attn.parameters()):,} | Out: {tuple(gqa_attn(x_dummy, cos_d, sin_d, True).shape)} (50% Smaller KV Cache!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Sequence Perplexity Grammar & Order Audit ---
@torch.inference_mode()
def compute_sequence_perplexity(model: UnifiedTransformer, tok: CustomBPETokenizer, text: str) -> float:
    model.eval()
    ids = torch.tensor([tok.encode(text, add_bos=True, add_eos=True)], dtype=torch.long)
    logits = model.forward_lm(ids[:, :-1])
    targets = ids[:, 1:]
    nll = F.cross_entropy(logits.reshape(-1, logits.size(-1)), targets.reshape(-1))
    return float(torch.exp(nll).item())

# ប្រើ transformer និង tokenizer ដែលបានហ្វឹកហាត់រួចពីផ្នែក ៣.៣
valid_cmd = "intent security_audit -> action verify_zero_trust_token"
scrambled_cmd = "action intent -> security_audit verify_zero_trust_token"

ppl_valid = compute_sequence_perplexity(transformer, tokenizer, valid_cmd)
ppl_scrambled = compute_sequence_perplexity(transformer, tokenizer, scrambled_cmd)

print("=== Lab 2: Causal Language Model Perplexity Audit (Lower PPL = More Natural) ===")
print(f"Valid Command     : '{valid_cmd}'\n  -> Perplexity = {ppl_valid:.3f}")
print(f"Scrambled Command : '{scrambled_cmd}'\n  -> Perplexity = {ppl_scrambled:.3f} (ខ្ពស់ជាងឆ្ងាយ ព្រោះខុសលំដាប់ពាក្យ!)")
```