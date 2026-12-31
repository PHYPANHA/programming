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

### មេរៀនទី ១២.២៖ យន្តការ Attention៖ Seq2Seq Attention, Scaled Dot-Product Self-Attention និង Multi-Head Attention (MHA, MQA & GQA)

*(Attention Mechanisms: Seq2Seq Bahdanau/Luong Attention, Scaled Dot-Product Self-Attention, Masking, Multi-Head Attention — MHA, MQA, and GQA)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`torch.nn`, `F.scaled_dot_product_attention`, `nn.MultiheadAttention`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីបញ្ហា Seq2Seq Information Bottleneck** ក្នុង Encoder–Decoder RNNs និងរបៀបដែល **Bahdanau (Additive)** និង **Luong (Multiplicative) Attention** ដោះស្រាយបញ្ហានេះតាមរយៈ Context Vector ថាមវន្ត និង Alignment Weights។
2. **ស្រាយបញ្ជាក់សមីការ Scaled Dot-Product Self-Attention** ($\text{Attention}(\mathbf{Q}, \mathbf{K}, \mathbf{V}) = \text{softmax}\!\left(\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}} + \mathbf{M}\right)\mathbf{V}$) រួមទាំងមូលហេតុគណិតវិទ្យានៃការចែកនឹង $\sqrt{d_k}$ (ការពារ Softmax Saturation និង Vanishing Gradients នៅពេល $\text{Var}(\mathbf{q} \cdot \mathbf{k}) = d_k$)។
3. **វិភាគស្ថាបត្យកម្ម Multi-Head Attention (MHA)** (Parameter Counting $4 d_{\text{model}}^2$, Parallel Representation Subspaces), ប្រភេទនៃ **Attention Masks** (**Padding Mask** និង **Causal / Look-Ahead Mask**), ភាពស្មុគស្មាញ $O(T^2 d)$ និងការវិវត្តទំនើបសម្រាប់ LLMs គឺ **Multi-Query Attention (MQA)** និង **Grouped-Query Attention (GQA)** ដើម្បីកាត់បន្ថយ **KV Cache**។
4. **សរសេរកូដ PyTorch ពីសូន្យ និងកម្រិតផលិតកម្ម** (`F.scaled_dot_product_attention` / FlashAttention) ដើម្បីអនុវត្ត Scaled Dot-Product Attention, Multi-Head Causal Self-Attention និង Grouped-Query Attention (GQA) ព្រមទាំងផ្ទៀងផ្ទាត់ភាពត្រឹមត្រូវនៃ Attention Masks និង KV Cache។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១២.១ យើងបានសិក្សាពី **LSTM** និង **GRU** ដែលដំណើរការលំដាប់ទិន្នន័យម្តងមួយជំហានតាមពេលវេលា។ ទោះបីជា LSTM ប្រសើរជាង Vanilla RNN ក៏ដោយ ប៉ុន្តែវានៅតែជួបដែនកំណត់ធ្ងន់ធ្ងរ $2$៖ **(១) ការបង្ហាប់ប្រយោគវែងទាំងមូលចូលទៅក្នុងវ៉ិចទ័រទំហំថេរតែមួយ (Information Bottleneck)** និង **(២) មិនអាចគណនាស្របគ្នាលើ GPU ក្នុងពេលហ្វឹកហាត់បានទេ ($O(T)$ Sequential Steps)**។ **យន្តការ Attention** បានដោះស្រាយបញ្ហាទាំងពីរនេះ និងក្លាយជាបេះដូងនៃស្ថាបត្យកម្ម **Transformers** និង **Large Language Models (LLMs)** ទំនើបទាំងអស់!

---

### ២.១ បញ្ហា Seq2Seq Information Bottleneck និងកំណើតនៃ Attention

#### ១. បញ្ហា Encoder–Decoder Bottleneck (Sutskever et al., 2014)
ក្នុងការបកប្រែភាសាដោយម៉ាស៊ីន (Machine Translation) ស្ថាបត្យកម្ម Encoder–Decoder RNN បុរាណអានប្រយោគបញ្ចូលប្រវែង $T_{\text{in}}$ ពាក្យ រួចបង្ហាប់អត្ថន័យទាំងមូលចូលទៅក្នុង **វ៉ិចទ័រចុងក្រោយតែមួយគត់** $\mathbf{c} = \mathbf{h}_{T_{\text{in}}}^{\text{enc}} \in \mathbb{R}^{d_h}$។ នៅពេលប្រយោគមានប្រវែងវែង ($30$–$100$ ពាក្យ) វ៉ិចទ័រ $\mathbf{c}$ តែមួយមិនអាចផ្ទុកព័ត៌មានលម្អិតគ្រប់ពាក្យបានទេ ធ្វើឱ្យគុណភាពបកប្រែធ្លាក់ចុះយ៉ាងខ្លាំង។

#### ២. Bahdanau (Additive) និង Luong (Multiplicative) Attention
**Attention Mechanism** (Bahdanau et al., 2015; Luong et al., 2015) អនុញ្ញាតឱ្យ Decoder នៅរាល់ជំហានបង្កើតពាក្យទី $t$ អាច **ក្រឡេកមើលដោយផ្ទាល់ទៅកាន់គ្រប់ Hidden States ទាំងអស់របស់ Encoder** $\{\mathbf{h}_1^{\text{enc}}, \dots, \mathbf{h}_{T_{\text{in}}}^{\text{enc}}\}$ ដោយគណនា **Context Vector ថាមវន្ត** $\mathbf{c}_t$៖

$$e_{t,s} = \text{score}(\mathbf{s}_t, \mathbf{h}_s^{\text{enc}}), \qquad \alpha_{t,s} = \frac{\exp(e_{t,s})}{\sum_{j=1}^{T_{\text{in}}} \exp(e_{t,j})}, \qquad \mathbf{c}_t = \sum_{s=1}^{T_{\text{in}}} \alpha_{t,s} \mathbf{h}_s^{\text{enc}}$$

* **Bahdanau Attention (Additive):** $e_{t,s} = \mathbf{v}_a^T \tanh\!\left(\mathbf{W}_a \mathbf{s}_{t-1} + \mathbf{U}_a \mathbf{h}_s^{\text{enc}}\right)$
* **Luong Attention (Multiplicative / Dot-Product):** $e_{t,s} = \mathbf{s}_t^T \mathbf{h}_s^{\text{enc}}$ ឬ $\mathbf{s}_t^T \mathbf{W}_a \mathbf{h}_s^{\text{enc}}$ *(លឿនជាង Bahdanau ច្រើន ព្រោះអាចគណនាដោយ Matrix Multiplication តែមួយលើ GPU!)*

---

### ២.២ Scaled Dot-Product Self-Attention (Vaswani et al., 2017)

នៅឆ្នាំ ២០១៧ ក្រុមអ្នកស្រាវជ្រាវ Google បានបោះពុម្ពអត្ថបទដ៏ល្បីល្បាញ **"Attention Is All You Need"** ដោយលុបចោល RNN/LSTM ទាំងស្រុង ហើយប្រើតែ **Self-Attention (Intra-Attention)** ដែលអនុញ្ញាតឱ្យគ្រប់ Token ទាំង $T$ ក្នុងប្រយោគតែមួយប្រាស្រ័យទាក់ទងគ្នាដោយផ្ទាល់ក្នុងប្រវែងផ្លូវ $O(1)$!

#### ១. អត្ថន័យនៃ Query ($\mathbf{Q}$), Key ($\mathbf{K}$) និង Value ($\mathbf{V}$)
យើងបម្លែងម៉ាទ្រីសតំណាងបញ្ចូល $\mathbf{X} \in \mathbb{R}^{T \times d_{\text{model}}}$ ទៅជាម៉ាទ្រីស $3$ តាមរយៈ Linear Projections ដែលរៀនបាន៖

$$\mathbf{Q} = \mathbf{X}\mathbf{W}_Q \in \mathbb{R}^{T \times d_k}, \qquad \mathbf{K} = \mathbf{X}\mathbf{W}_K \in \mathbb{R}^{T \times d_k}, \qquad \mathbf{V} = \mathbf{X}\mathbf{W}_V \in \mathbb{R}^{T \times d_v}$$

* **Query ($\mathbf{Q}$ — សំណួរស្វែងរក)៖** *"តើ Token នេះកំពុងស្វែងរកបរិបទអ្វី?"* (ឧ. ពាក្យ *"វា"* សួររកនាមដែលនៅពីមុខ)។
* **Key ($\mathbf{K}$ — ស្លាកសម្គាល់)៖** *"តើ Token នីមួយៗមានលក្ខណៈសម្បត្តិអ្វីខ្លះសម្រាប់ផ្គូផ្គង?"*
* **Value ($\mathbf{V}$ — ខ្លឹមសារព័ត៌មាន)៖** *"តើព័ត៌មានអត្ថន័យអ្វីដែល Token នីមួយៗនឹងបញ្ជូនទៅឱ្យអ្នកដែលយកចិត្តទុកដាក់លើវា?"*

#### ២. សមីការ Scaled Dot-Product Attention និងការស្រាយបញ្ជាក់ $\frac{1}{\sqrt{d_k}}$

$$\text{Attention}(\mathbf{Q}, \mathbf{K}, \mathbf{V}) = \text{softmax}\!\left(\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}} + \mathbf{M}\right)\mathbf{V} \in \mathbb{R}^{T \times d_v}$$

```
  Q (T x d_k)   K^T (d_k x T)
       \             /
        ▼           ▼
     [ MatMul: Q @ K^T ] ──► (T x T) Raw Compatibility Scores
              │
     [ Scale: / sqrt(d_k) ] ──► រក្សា Variance = 1 ការពារ Softmax Saturation!
              │
     [ Mask: + M (-inf) ]   ──► បិទ Padding ឬ Future Tokens (Causal Mask)
              │
     [ Softmax(dim=-1) ]    ──► (T x T) Attention Weights Matrix (Row Sum = 1.0)
              │
     [ MatMul: @ V ]        ──► (T x d_v) Contextualized Token Representations

```

> **ហេតុអ្វីត្រូវចែកនឹង $\sqrt{d_k}$? (Mathematical Proof of Scaling):**
> ឧបមាថាសមាសភាគនៃវ៉ិចទ័រ $\mathbf{q}, \mathbf{k} \in \mathbb{R}^{d_k}$ ជាអថេរចៃដន្យឯករាជ្យដែលមានមធ្យម $0$ និងវ៉ារ្យង់ $1$។ នោះផលគុណស្កាលែ $s = \mathbf{q} \cdot \mathbf{k} = \sum_{i=1}^{d_k} q_i k_i$ មានមធ្យម $\mathbb{E}[s] = 0$ និងវ៉ារ្យង់៖
> $$\text{Var}(s) = \sum_{i=1}^{d_k} \text{Var}(q_i k_i) = \sum_{i=1}^{d_k} 1 = d_k \implies \text{Std}(s) = \sqrt{d_k}$$
> នៅពេល $d_k$ ធំ (ឧ. $d_k = 64$ ឬ $128$) តម្លៃ $s$ រីកធំខ្លាំង (ឧ. $[-20, +20]$) ដែលរុញឱ្យ $\text{softmax}$ ធ្លាក់ចូល **តំបន់ឆ្អែត (Saturation)** ពោលគឺទិន្នផលក្លាយជា $[1, 0, \dots, 0]$ ហើយ **ក្រាដ្យង់រលាយបាត់ជិតសូន្យ (Vanishing Gradients)**! ការចែកនឹង $\sqrt{d_k}$ ធ្វើឱ្យ $\text{Var}\!\left(\frac{s}{\sqrt{d_k}}\right) = \frac{d_k}{d_k} = 1$ រក្សាក្រាដ្យង់ឱ្យរឹងមាំជានិច្ច!

---

### ២.៣ Multi-Head Attention (MHA) និង Attention Masking

#### ១. Multi-Head Attention (MHA)
Attention តែ $1$ ក្បាលគណនាមធ្យមភាគទម្ងន់តែ $1$ ប្រភេទប៉ុណ្ណោះ។ **Multi-Head Attention (MHA)** បំបែកលំហ $d_{\text{model}}$ ជា $H$ ក្បាល (`num_heads`, ដែល $d_k = d_v = d_{\text{model}} / H$) ដើម្បីឱ្យក្បាលនីមួយៗរៀនទំនាក់ទំនងផ្សេងៗគ្នា **ស្របគ្នា (Parallel Subspaces)** រួចភ្ជាប់ចូលគ្នាវិញតាម $\mathbf{W}_O \in \mathbb{R}^{d_{\text{model}} \times d_{\text{model}}}$៖

$$\text{head}_h = \text{Attention}\!\left(\mathbf{X}\mathbf{W}_Q^{(h)}, \, \mathbf{X}\mathbf{W}_K^{(h)}, \, \mathbf{X}\mathbf{W}_V^{(h)}\right), \qquad \text{MHA}(\mathbf{X}) = \text{Concat}(\text{head}_1, \dots, \text{head}_H)\mathbf{W}_O$$

* **ការរាប់ចំនួនប៉ារ៉ាម៉ែត្រនៃ MHA (គ្មាន Bias):**
  ម៉ាទ្រីស Projection ទាំង $4$ ($\mathbf{W}_Q, \mathbf{W}_K, \mathbf{W}_V, \mathbf{W}_O$) សុទ្ធតែមានទំហំ $d_{\text{model}} \times d_{\text{model}}$ ដូច្នេះ៖
  $$\text{Params}_{\text{MHA}} = 4 \, d_{\text{model}}^2$$
  *(ឧ. សម្រាប់ $d_{\text{model}} = 512$, MHA មានប៉ារ៉ាម៉ែត្រ $4 \times 512^2 = 1,048,576$ — មិនអាស្រ័យលើចំនួន Heads $H$ ទេ!)*

#### ២. Attention Masks ទាំង ២ ប្រភេទ ($\mathbf{M}$ បូក $-\infty$ មុន Softmax)
1. **Padding Mask (សម្រាប់ Encoder & Decoder):** បំបាំងទីតាំង `<PAD>` Tokens ($M_{i,j} = -\infty$ ត្រង់ទីតាំង $j$ ជា Padding) ដើម្បីឱ្យ $\exp(-\infty) = 0$ (Tokens ពិតមិនខ្ជះខ្ជាយ Attention លើ Padding ឡើយ)។
2. **Causal / Look-Ahead Mask (សម្រាប់ Autoregressive Decoder / LLMs):** បំបាំងត្រីកោណខាងលើ ($j > i$) ដោយ $-\infty$ ដើម្បីឱ្យ Token ទី $i$ អាចមើលឃើញ **តែ Tokens ទី $1, \dots, i$ ប៉ុណ្ណោះ** (ការពារ Look-ahead Data Leakage ពេលហ្វឹកហាត់ Parallel)។

#### ៣. Self-Attention vs. Cross-Attention
* **Self-Attention:** ទាំង $\mathbf{Q}, \mathbf{K}, \mathbf{V}$ គណនាចេញពីលំដាប់តែមួយ $\mathbf{X}$។
* **Cross-Attention:** $\mathbf{Q}$ មកពី Decoder (ប្រយោគគោលដៅ) ចំណែក $\mathbf{K}$ និង $\mathbf{V}$ មកពី Encoder (ប្រយោគប្រភព ឬ Image Patches ក្នុង Vision-Language Models)!

---

### ២.៤ ការវិវត្តនៃ Attention ក្នុង LLMs ទំនើប៖ MHA, MQA, GQA និង KV Cache

* **ភាពស្មុគស្មាញគណនា Self-Attention៖** ការគណនាម៉ាទ្រីស $\mathbf{Q}\mathbf{K}^T$ ទំហំ $(T \times T)$ ចំណាយពេល **$O(T^2 d)$** និងអង្គចងចាំ **$O(T^2)$**។ *(នៅពេល Inference ទំនើប PyTorch ប្រើ **FlashAttention** តាម `F.scaled_dot_product_attention` ដែលប្រើ Tiling ក្នុង GPU SRAM ដើម្បីកាត់អង្គចងចាំមកត្រឹម $O(T)$ ដោយគ្មានការប៉ាន់ស្មានប្រហាក់ប្រហែលឡើយ!)*
* **បញ្ហា KV Cache Memory Bottleneck ពេល LLM Inference៖** នៅពេល LLM បង្កើតអត្ថបទម្តង $1$ Token វារក្សាទុក $\mathbf{K}$ និង $\mathbf{V}$ នៃ Tokens មុនៗក្នុង VRAM ហៅថា **KV Cache**។ ក្នុង MHA ស្តង់ដារ KV Cache ស៊ី VRAM ធំណាស់! ដើម្បីដោះស្រាយបញ្ហានេះ គេបង្កើត **MQA** និង **GQA**：

| ស្ថាបត្យកម្ម Attention | Query Heads ($H_q$) | Key/Value Heads ($H_{kv}$) | ទំហំ KV Cache ធៀបនឹង MHA | គុណភាព និងការប្រើប្រាស់ក្នុង LLMs ទំនើប |
| :--- | :---: | :---: | :---: | :--- |
| **MHA (Multi-Head)** | $H$ | $H$ | $1\times$ ($100\%$) | ខ្ពស់បំផុត តែស៊ី VRAM ធំពេល Context វែង (GPT-3, BERT) |
| **MQA (Multi-Query)** | $H$ | $1$ | $\frac{1}{H}$ (ឧ. $32\times$ តូចជាង!) | លឿនបំផុត តែអាចធ្លាក់ចុះគុណភាពបន្តិច (PaLM, Falcon) |
| **GQA (Grouped-Query)** | $H$ | $G$ ($1 < G < H$) | $\frac{G}{H}$ (ឧ. $4\times$–$8\times$ តូចជាង!) | **ស្តង់ដារឧស្សាហកម្មបច្ចុប្បន្ន (Llama 3, Gemma 2, Mistral, Qwen)** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ពិសោធន៍ Scaling Factor $\frac{1}{\sqrt{d_k}}$ និង Scaled Dot-Product Attention ពីសូន្យ

```python
import math
import torch
import torch.nn.functional as F

# ១. ពិសោធន៍បង្ហាញពីមូលហេតុដែលត្រូវចែកនឹង sqrt(d_k) (Softmax Saturation & Vanishing Gradient!)
torch.manual_seed(42)
d_k = 128
q_vec = torch.randn(1, d_k, requires_grad=True)
k_mat = torch.randn(10, d_k)  # 10 Keys

# គ្មាន Scaling (/ 1.0) vs មាន Scaling (/ sqrt(d_k))
scores_unscaled = q_vec @ k_mat.T
scores_scaled = (q_vec @ k_mat.T) / math.sqrt(d_k)

probs_unscaled = torch.softmax(scores_unscaled, dim=-1)
probs_scaled = torch.softmax(scores_scaled, dim=-1)

# វាស់ទំហំក្រាដ្យង់នៃ Softmax ធៀបនឹង q_vec ត្រង់ធាតុទី 0
probs_unscaled[0, 0].backward(retain_graph=True)
grad_unscaled_norm = float(q_vec.grad.norm().item())
q_vec.grad.zero_()

probs_scaled[0, 0].backward()
grad_scaled_norm = float(q_vec.grad.norm().item())

print("=== ១. Impact of 1/sqrt(d_k) Scaling (d_k = 128) ===")
print(f"Unscaled Dot-Product Std : {scores_unscaled.std().item():.2f} (Theoretical sqrt(128) = {math.sqrt(d_k):.2f})")
print(f"Unscaled Max Softmax Prob: {probs_unscaled.max().item():.4f} | Grad Norm: {grad_unscaled_norm:.2e} (Saturated / Vanished!)")
print(f"Scaled   Max Softmax Prob: {probs_scaled.max().item():.4f} | Grad Norm: {grad_scaled_norm:.2e} (Healthy Gradient!)\n")

# ២. សរសេរ Scaled Dot-Product Attention ពីសូន្យ និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch F.scaled_dot_product_attention
def manual_scaled_dot_product_attention(
    Q: torch.Tensor,
    K: torch.Tensor,
    V: torch.Tensor,
    attn_mask: torch.Tensor | None = None,
) -> tuple[torch.Tensor, torch.Tensor]:
    """Q, K: (B, H, T, d_k), V: (B, H, T, d_v), attn_mask: Additive float mask (-inf for masked)."""
    d_head = Q.size(-1)
    scores = (Q @ K.transpose(-2, -1)) / math.sqrt(d_head)  # (B, H, T, T)
    if attn_mask is not None:
        scores = scores + attn_mask
    weights = torch.softmax(scores, dim=-1)
    output = weights @ V                                     # (B, H, T, d_v)
    return output, weights

B, H, T, d_h = 2, 4, 6, 16
Q = torch.randn(B, H, T, d_h)
K = torch.randn(B, H, T, d_h)
V = torch.randn(B, H, T, d_h)

# បង្កើត Causal Mask (Upper Triangular = -inf)
causal_mask = torch.triu(torch.full((T, T), float("-inf")), diagonal=1)

out_man, w_man = manual_scaled_dot_product_attention(Q, K, V, attn_mask=causal_mask)
out_pt = F.scaled_dot_product_attention(Q, K, V, is_causal=True)

print("=== ២. Manual Causal SDPA vs PyTorch F.scaled_dot_product_attention ===")
print(f"Exact Output Match : {torch.allclose(out_man, out_pt, atol=1e-5)}")
print(f"Causal Weights[0,0] (Upper Triangle Must Be 0.00):\n{w_man[0, 0].round(decimals=2)}")
```

---

### ៣.២ ការកសាង `MultiHeadSelfAttention` (MHA) ពីសូន្យក្នុង PyTorch និងផ្ទៀងផ្ទាត់ប៉ារ៉ាម៉ែត្រ ($4 d_{\text{model}}^2$)

```python
import math
import torch
import torch.nn as nn
import torch.nn.functional as F

class MultiHeadSelfAttention(nn.Module):
    """Multi-Head Self-Attention (MHA) កម្រិតផលិតកម្ម គាំទ្រ Causal Mask និង Padding Mask។"""

    def __init__(self, d_model: int, num_heads: int, dropout: float = 0.0, bias: bool = False) -> None:
        super().__init__()
        assert d_model % num_heads == 0, "d_model ត្រូវតែចែកដាច់នឹង num_heads!"
        self.d_model = d_model
        self.num_heads = num_heads
        self.head_dim = d_model // num_heads

        # 4 Projection Matrices: W_q, W_k, W_v, W_o (សរុប 4 * d_model^2 ប៉ារ៉ាម៉ែត្រ!)
        self.w_q = nn.Linear(d_model, d_model, bias=bias)
        self.w_k = nn.Linear(d_model, d_model, bias=bias)
        self.w_v = nn.Linear(d_model, d_model, bias=bias)
        self.w_o = nn.Linear(d_model, d_model, bias=bias)
        self.dropout_p = dropout

    def forward(
        self,
        x: torch.Tensor,
        is_causal: bool = False,
        key_padding_mask: torch.Tensor | None = None,
    ) -> torch.Tensor:
        """
        x: (B, T, d_model)
        key_padding_mask: Bool tensor (B, T) ដែល True = Valid Token, False = Padding Token
        """
        B, T, D = x.shape

        # ១. Project និងបំបែកជា num_heads: (B, T, D) -> (B, T, H, d_k) -> (B, H, T, d_k)
        q = self.w_q(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        k = self.w_k(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)
        v = self.w_v(x).view(B, T, self.num_heads, self.head_dim).transpose(1, 2)

        # ២. រៀបចំ Combined Additive Mask ប្រសិនបើមាន Padding Mask
        attn_mask: torch.Tensor | None = None
        if key_padding_mask is not None:
            # key_padding_mask: (B, T) -> (B, 1, 1, T)
            pad_mask = torch.zeros((B, 1, 1, T), dtype=x.dtype, device=x.device)
            pad_mask = pad_mask.masked_fill(~key_padding_mask[:, None, None, :], float("-inf"))
            attn_mask = pad_mask
            if is_causal:
                causal = torch.triu(torch.full((T, T), float("-inf"), dtype=x.dtype, device=x.device), diagonal=1)
                attn_mask = attn_mask + causal[None, None, :, :]

        # ៣. ប្រើ FlashAttention-enabled PyTorch SDPA
        if attn_mask is not None:
            context = F.scaled_dot_product_attention(
                q, k, v, attn_mask=attn_mask, dropout_p=self.dropout_p if self.training else 0.0
            )
        else:
            context = F.scaled_dot_product_attention(
                q, k, v, is_causal=is_causal, dropout_p=self.dropout_p if self.training else 0.0
            )

        # ៤. ផ្គុំ Heads ទាំងអស់ចូលគ្នាវិញ: (B, H, T, d_k) -> (B, T, H, d_k) -> (B, T, D)
        out = context.transpose(1, 2).contiguous().view(B, T, D)
        return self.w_o(out)

torch.manual_seed(42)
d_model, n_heads = 64, 8
mha = MultiHeadSelfAttention(d_model=d_model, num_heads=n_heads, bias=False)
x_seq = torch.randn(2, 5, d_model)
pad_mask = torch.tensor([[True, True, True, True, False], [True, True, True, False, False]])

y_mha = mha(x_seq, is_causal=True, key_padding_mask=pad_mask)
expected_p = 4 * (d_model ** 2)
actual_p = sum(p.numel() for p in mha.parameters())

print("=== Multi-Head Self-Attention (MHA) Verification ===")
print(f"Input Shape : {tuple(x_seq.shape)} -> Output Shape: {tuple(y_mha.shape)}")
print(f"Params Check: Actual = {actual_p:,} == 4 * d_model^2 = {expected_p:,} ({actual_p == expected_p})")
```

---

### ៣.៣ ការកសាង Grouped-Query Attention (GQA — Llama 3 / Modern LLMs) និងការវាស់ការសន្សំ KV Cache

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

class GroupedQueryAttention(nn.Module):
    """Grouped-Query Attention (GQA): H_q Query Heads ចែករំលែក H_kv Key/Value Heads (H_kv < H_q)។"""

    def __init__(self, d_model: int, num_q_heads: int, num_kv_heads: int) -> None:
        super().__init__()
        assert d_model % num_q_heads == 0
        assert num_q_heads % num_kv_heads == 0, "num_q_heads ត្រូវតែចែកដាច់នឹង num_kv_heads!"

        self.d_model = d_model
        self.num_q_heads = num_q_heads
        self.num_kv_heads = num_kv_heads
        self.num_groups = num_q_heads // num_kv_heads
        self.head_dim = d_model // num_q_heads

        self.w_q = nn.Linear(d_model, num_q_heads * self.head_dim, bias=False)
        self.w_k = nn.Linear(d_model, num_kv_heads * self.head_dim, bias=False)
        self.w_v = nn.Linear(d_model, num_kv_heads * self.head_dim, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

    def forward(self, x: torch.Tensor, is_causal: bool = True) -> torch.Tensor:
        B, T, D = x.shape
        q = self.w_q(x).view(B, T, self.num_q_heads, self.head_dim).transpose(1, 2)     # (B, H_q,  T, d_h)
        k = self.w_k(x).view(B, T, self.num_kv_heads, self.head_dim).transpose(1, 2)    # (B, H_kv, T, d_h)
        v = self.w_v(x).view(B, T, self.num_kv_heads, self.head_dim).transpose(1, 2)    # (B, H_kv, T, d_h)

        # ចម្លង KV Heads តាមក្រុម (repeat_interleave) ឱ្យស្មើនឹង num_q_heads (ឬប្រើ enable_gqa=True ក្នុង PyTorch 2.5+)
        k_rep = k.repeat_interleave(self.num_groups, dim=1)  # (B, H_q, T, d_h)
        v_rep = v.repeat_interleave(self.num_groups, dim=1)  # (B, H_q, T, d_h)

        out = F.scaled_dot_product_attention(q, k_rep, v_rep, is_causal=is_causal)
        return self.w_o(out.transpose(1, 2).contiguous().view(B, T, D))

# ប្រៀបធៀប MHA (32 Q, 32 KV) vs GQA (32 Q, 8 KV) vs MQA (32 Q, 1 KV) សម្រាប់ d_model = 2048
d_m = 2048
print("=== Modern LLM Attention Comparison (d_model = 2048, num_q_heads = 32) ===")
for name, n_kv in [("MHA (32 KV Heads)", 32), ("GQA ( 8 KV Heads)", 8), ("MQA ( 1 KV Head )", 1)]:
    attn_layer = GroupedQueryAttention(d_model=d_m, num_q_heads=32, num_kv_heads=n_kv)
    n_params = sum(p.numel() for p in attn_layer.parameters())
    kv_cache_ratio = (n_kv / 32) * 100
    out_test = attn_layer(torch.randn(2, 10, d_m), is_causal=True)
    print(f"  {name} | Params: {n_params:10,} | KV Cache VRAM: {kv_cache_ratio:5.1f}% of MHA | Out: {tuple(out_test.shape)}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Seq2Seq Attention** (Bahdanau Additive & Luong Multiplicative) ដោះស្រាយ Information Bottleneck ដោយគណនា Context Vector ថាមវន្តលើគ្រប់ Hidden States របស់ Encoder។
* **Scaled Dot-Product Self-Attention** គណនា $\text{softmax}\!\left(\frac{\mathbf{Q}\mathbf{K}^T}{\sqrt{d_k}} + \mathbf{M}\right)\mathbf{V}$ ដែលការចែកនឹង $\sqrt{d_k}$ ការពារ Softmax Saturation និង Vanishing Gradients ហើយបង្កើតផ្លូវទំនាក់ទំនង $O(1)$ រវាងគ្រប់ Tokens។
* **Multi-Head Attention (MHA)** បំបែកលំហ $d_{\text{model}}$ ជា $H$ Subspaces ($4 d_{\text{model}}^2$ ប៉ារ៉ាម៉ែត្រ) ហើយប្រើ **Padding Mask** និង **Causal Mask** ($-\infty$ មុន Softmax)។
* **Grouped-Query Attention (GQA)** ចែករំលែក KV Heads ក្នុងចំណោមក្រុម Query Heads ជួយកាត់បន្ថយ **KV Cache VRAM** ដល់ $4\times$–$8\times$ ដោយរក្សាគុណភាពស្មើ MHA។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីមូលហេតុគណិតវិទ្យាដែលក្នុងរូបមន្ត Scaled Dot-Product Attention យើងត្រូវចែក $\mathbf{Q}\mathbf{K}^T$ នឹង **$\sqrt{d_k}$** មុនពេលបញ្ជូនចូលអនុគមន៍ Softmax។ តើនឹងមានអ្វីកើតឡើងចំពោះក្រាដ្យង់នៅពេល $d_k = 256$ បើយើងភ្លេចចែកនឹង $\sqrt{d_k}$?
2. ស្រទាប់ Attention មួយមាន `d_model = 4096` និង `num_q_heads = 32` (គ្មាន Bias លើ Projections)។ ចូរគណនាដោយដៃនូវ៖
   * ក) **ចំនួនប៉ារ៉ាម៉ែត្រសរុប** ($\mathbf{W}_Q, \mathbf{W}_K, \mathbf{W}_V, \mathbf{W}_O$) សម្រាប់ **MHA** ($H_{kv} = 32$)។
   * ខ) **ចំនួនប៉ារ៉ាម៉ែត្រសរុប** សម្រាប់ **GQA** ($H_{kv} = 8$) និងភាគរយនៃការសន្សំ **KV Cache Memory** ធៀបនឹង MHA។
3. ហេតុអ្វីបានជានៅក្នុង **Causal Mask** (សម្រាប់ Decoder / LLMs) យើងត្រូវដាក់តម្លៃ **`-inf` (ឬ `-1e9`)** នៅលើត្រីកោណខាងលើមុន Softmax ជំនួសឱ្យការដាក់តម្លៃ **`0.0`**?
4. ប្រៀបធៀប **Self-Attention** និង **Cross-Attention** លើប្រភពនៃម៉ាទ្រីស $\mathbf{Q}, \mathbf{K}, \mathbf{V}$ និងលើកឧទាហរណ៍ស្ថាបត្យកម្ម AI ចំនួន $2$ ដែលប្រើ Cross-Attention។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Look-Ahead Data Leakage ដោយដាក់ `0.0` ជំនួស `-inf` ក្នុង Causal Mask!)៖** និស្សិតម្នាក់សរសេរ Causal Mask ដោយប្រើ `torch.tril(torch.ones(T, T))` ហើយបូកវាទៅលើ `scores` មុន `softmax` ធ្វើឱ្យម៉ូដែលមាន Train Loss ធ្លាក់ជិតសូន្យភ្លាមៗ ប៉ុន្តែពេល Generate អត្ថបទពិតប្រាកដ ម៉ូដែលបរាជ័យទាំងស្រុង!

```python
# កំហុសធ្ងន់ធ្ងរ៖ បូក 0.0 លើទីតាំងអនាគត -> exp(0.0) = 1.0 > 0 (នៅតែមើលឃើញអនាគត!)
mask = torch.tril(torch.ones(T, T))
weights = torch.softmax(scores + mask, dim=-1)
```

* **សំណួរ៖** ហេតុអ្វីបានជាការបូក `0.0` (ឬគុណ `weights * mask` ដោយមិនធ្វើ Renormalize) មិនអាចបិទបាំង Tokens អនាគតបាន? ចូរសរសេរកូដត្រឹមត្រូវ។

**ករណីទី ២ (Transpose Axis Trap ក្នុង Multi-Head Attention!)៖** វិស្វករម្នាក់បំបែក `q = self.w_q(x).view(B, T, H, d_k)` រួច **ភ្លេចហៅ `.transpose(1, 2)`** មុនពេលគណនា `q @ k.transpose(-2, -1)` ធ្វើឱ្យ `q @ k.T` គណនាម៉ាទ្រីសទំហំ `(B, T, H, H)` ជំនួសឱ្យ `(B, H, T, T)`!

* **សំណួរ៖** ហេតុអ្វីបានជា `.transpose(1, 2)` (`(B, T, H, d_k) -> (B, H, T, d_k)`) មានភាពចាំបាច់មុននឹងធ្វើ MatMul និង `softmax`?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ `MultiHeadCrossAttention` ពីសូន្យសម្រាប់ Encoder–Decoder / Multimodal VLM)៖**
   * សរសេរថ្នាក់ `MultiHeadCrossAttention(d_model, num_heads)` ដែលទទួល `q_input` ទំហំ `(B, T_dec, d_model)` និង `kv_input` ទំហំ `(B, T_enc, d_model)` ព្រមទាំង `enc_padding_mask` ទំហំ `(B, T_enc)` (`True` = Valid, `False` = Padding)។
   * ផ្ទៀងផ្ទាត់ដោយកូដថា Attention Weights លើគ្រប់ទីតាំង Encoder Padding (`False`) ស្មើ `0.0000` ពិតប្រាកដ!
2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់ KV-Cache Incremental Decoding ស្មើនឹង Full Causal Attention ១០០%!)៖**
   * សរសេរអនុគមន៍ដែលប្រៀបធៀបការគណនា Causal Self-Attention លើលំដាប់ប្រវែង $T = 6$ Tokens តាម $2$ របៀបដោយប្រើទម្ងន់ `w_q, w_k, w_v, w_o` ដូចគ្នាបេះបិទ៖
     1. **Full Sequence Parallel Pass:** បញ្ជូន `X` `(1, 6, 32)` ទាំងមូលម្តងជាមួយ Causal Mask។
     2. **Incremental KV-Cache Step-by-Step Pass:** បញ្ជូនម្តង $1$ Token `X[:, t:t+1, :]` ($t = 0 \dots 5$) ដោយរក្សាទុក និងភ្ជាប់ `k_cache` និង `v_cache` រៀងរាល់ជំហាន។
   * ផ្ទៀងផ្ទាត់ដោយ **`torch.allclose`** ថាលទ្ធផលទាំង $2$ ស្មើគ្នាបេះបិទ!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. នៅពេលសមាសភាគ $\mathbf{q}, \mathbf{k} \in \mathbb{R}^{d_k}$ មានមធ្យម $0$ និងវ៉ារ្យង់ $1$, ផលគុណស្កាលែ $\mathbf{q}\cdot\mathbf{k}$ មានវ៉ារ្យង់ស្មើ $d_k$ (គម្លាតស្តង់ដារ $\sqrt{d_k}$ — ត្រង់ $d_k = 256$, $\text{Std} = 16$)។ តម្លៃ Logits ធំៗបែបនេះរុញឱ្យ Softmax ធ្លាក់ចូលតំបន់ឆ្អែត (ប្រូបាប៊ីលីតេក្លាយជា $1$ ត្រង់ធាតុធំបំផុត និង $0$ នៅកន្លែងផ្សេងទៀត) ដែលធ្វើឱ្យដេរីវេនៃ Softmax ស្មើសូន្យ (**Vanishing Gradients**)។ ការចែកនឹង $\sqrt{d_k}$ រក្សាវ៉ារ្យង់ឱ្យស្មើ $1$ វិញ។
2. ការគណនា (`d_model = 4096, num_q_heads = 32` $\implies d_{\text{head}} = 4096 / 32 = 128$)៖
   * **ក) MHA ($H_{kv} = 32$):** $4 \times 4096^2 = 4 \times 16,777,216 = \mathbf{67,108,864}$ ($\approx 67.1\text{M}$ ប៉ារ៉ាម៉ែត្រ)។
   * **ខ) GQA ($H_{kv} = 8$):**
     * $\mathbf{W}_Q$ និង $\mathbf{W}_O$: $2 \times 4096^2 = 33,554,432$
     * $\mathbf{W}_K$ និង $\mathbf{W}_V$ (ទំហំ $4096 \times (8 \times 128) = 4096 \times 1024$): $2 \times (4096 \times 1024) = 8,388,608$
     * សរុប GQA: $33,554,432 + 8,388,608 = \mathbf{41,943,040}$ ($\approx 41.9\text{M}$ ប៉ារ៉ាម៉ែត្រ)។
     * **KV Cache VRAM សន្សំបាន៖** កាត់បន្ថយពី $32$ KV Heads មកត្រឹម $8$ KV Heads $\implies$ សន្សំបាន $1 - \frac{8}{32} = \mathbf{75\%}$ (តូចជាងដើម $4\times$)!
3. ក្នុង Softmax យើងគណនា $\frac{e^{s_{ij}}}{\sum_m e^{s_{im}}}$។ ប្រសិនបើដាក់ `0.0` មុន Softmax នោះ $e^0 = 1 \neq 0$ ដូច្នេះ Token ទី $i$ នៅតែផ្តល់ទម្ងន់ប្រូបាប៊ីលីតេវិជ្ជមានដល់ Token អនាគត $j > i$ (**Look-Ahead Leakage**)។ ត្រូវដាក់ **`-inf`** ព្រោះ $\lim_{x \to -\infty} e^x = 0$ ដែលធ្វើឱ្យប្រូបាប៊ីលីតេលើទីតាំងអនាគតស្មើ $0$ ពិតប្រាកដ ហើយផលបូកប្រូបាប៊ីលីតេលើទីតាំងអតីតកាល $1 \dots i$ នៅតែស្មើ $1.0$!
4. ក្នុង **Self-Attention**, $\mathbf{Q}, \mathbf{K}, \mathbf{V}$ មកពីលំដាប់បញ្ចូលតែមួយ $\mathbf{X}$។ ក្នុង **Cross-Attention**, $\mathbf{Q}$ មកពីលំដាប់គោលដៅ (Target Sequence) ឯ $\mathbf{K}, \mathbf{V}$ មកពីលំដាប់ប្រភព (Context Sequence)។ ឧទាហរណ៍៖ **(១) Encoder–Decoder Machine Translation / Whisper Speech-to-Text** និង **(២) Vision-Language Models (Flamingo / LLaVA) ឬ Text-to-Image Diffusion Models (Stable Diffusion U-Net)** ដែល Text Embeddings ជា $\mathbf{K}, \mathbf{V}$ និង Image Features ជា $\mathbf{Q}$។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Look-Ahead Leakage)៖** ការបូក `0.0` ធ្វើឱ្យ $e^{s + 0} = e^s > 0$ មិនបានបិទទីតាំងអនាគតទេ។ **កូដកែសម្រួល៖**
   ```python
   causal_mask = torch.triu(torch.full((T, T), float("-inf"), device=scores.device), diagonal=1)
   weights = torch.softmax(scores + causal_mask, dim=-1)
   ```
2. **ករណីទី ២ (Missing `.transpose(1, 2)`)៖** យើងចង់គណនា Attention Scores រវាងគ្រប់គូ **Tokens ($T \times T$)** ដាច់ដោយឡែកសម្រាប់ **Head នីមួយៗ ($H$)**។ ដូច្នេះអ័ក្សទី $2$ និងទី $3$ (អ័ក្សចុងក្រោយទាំង $2$ សម្រាប់ Batched MatMul) ត្រូវតែជា `(T, d_k)` ពោលគឺទ្រង់ទ្រាយ `(B, H, T, d_k)` ដែលទទួលបានតាម `.transpose(1, 2)`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import math
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ MultiHeadCrossAttention ជាមួយ Encoder Padding Mask ---
class MultiHeadCrossAttention(nn.Module):
    def __init__(self, d_model: int, num_heads: int) -> None:
        super().__init__()
        assert d_model % num_heads == 0
        self.d_model = d_model
        self.num_heads = num_heads
        self.head_dim = d_model // num_heads

        self.w_q = nn.Linear(d_model, d_model, bias=False)
        self.w_k = nn.Linear(d_model, d_model, bias=False)
        self.w_v = nn.Linear(d_model, d_model, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

    def forward(
        self,
        q_input: torch.Tensor,
        kv_input: torch.Tensor,
        enc_padding_mask: torch.Tensor | None = None,
    ) -> tuple[torch.Tensor, torch.Tensor]:
        B, T_dec, D = q_input.shape
        T_enc = kv_input.size(1)

        q = self.w_q(q_input).view(B, T_dec, self.num_heads, self.head_dim).transpose(1, 2)
        k = self.w_k(kv_input).view(B, T_enc, self.num_heads, self.head_dim).transpose(1, 2)
        v = self.w_v(kv_input).view(B, T_enc, self.num_heads, self.head_dim).transpose(1, 2)

        scores = (q @ k.transpose(-2, -1)) / math.sqrt(self.head_dim)  # (B, H, T_dec, T_enc)
        if enc_padding_mask is not None:
            # enc_padding_mask: (B, T_enc), True=Valid, False=Pad
            scores = scores.masked_fill(~enc_padding_mask[:, None, None, :], float("-inf"))

        attn_weights = torch.softmax(scores, dim=-1)
        out = (attn_weights @ v).transpose(1, 2).contiguous().view(B, T_dec, D)
        return self.w_o(out), attn_weights

torch.manual_seed(42)
cross_attn = MultiHeadCrossAttention(d_model=32, num_heads=4)
q_dec = torch.randn(2, 3, 32)
kv_enc = torch.randn(2, 5, 32)
enc_mask = torch.tensor([[True, True, True, False, False], [True, True, True, True, False]])

cross_out, cross_w = cross_attn(q_dec, kv_enc, enc_padding_mask=enc_mask)
pad_weight_sum = float(cross_w[0, :, :, 3:].sum().item())
print("=== Lab 1: MultiHeadCrossAttention with Encoder Padding Mask ===")
print(f"Cross-Attn Output Shape: {tuple(cross_out.shape)} | Attention on Padding Tokens: {pad_weight_sum:.6f} (Zero!)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ផ្ទៀងផ្ទាត់ KV-Cache Incremental Decoding == Full Causal Attention ---
torch.manual_seed(42)
B, T, D = 2, 6, 32
X_seq = torch.randn(B, T, D)

w_q = nn.Linear(D, D, bias=False)
w_k = nn.Linear(D, D, bias=False)
w_v = nn.Linear(D, D, bias=False)
w_o = nn.Linear(D, D, bias=False)

with torch.no_grad():
    # ១. Full Sequence Parallel Causal Pass
    Q_all, K_all, V_all = w_q(X_seq), w_k(X_seq), w_v(X_seq)
    causal_m = torch.triu(torch.full((T, T), float("-inf")), diagonal=1)
    scores_full = (Q_all @ K_all.transpose(-2, -1)) / math.sqrt(D) + causal_m
    Y_full = w_o(torch.softmax(scores_full, dim=-1) @ V_all)

    # ២. Token-by-Token Incremental Pass with KV Cache (t = 0 .. T-1)
    k_cache_list: list[torch.Tensor] = []
    v_cache_list: list[torch.Tensor] = []
    cached_outputs: list[torch.Tensor] = []

    for t in range(T):
        x_t = X_seq[:, t : t + 1, :]  # (B, 1, D)
        q_t = w_q(x_t)
        k_cache_list.append(w_k(x_t))
        v_cache_list.append(w_v(x_t))

        K_curr = torch.cat(k_cache_list, dim=1)  # (B, t+1, D)
        V_curr = torch.cat(v_cache_list, dim=1)  # (B, t+1, D)
        scores_t = (q_t @ K_curr.transpose(-2, -1)) / math.sqrt(D)  # (B, 1, t+1)
        y_t = w_o(torch.softmax(scores_t, dim=-1) @ V_curr)
        cached_outputs.append(y_t)

    Y_cached = torch.cat(cached_outputs, dim=1)

print("=== Lab 2: Incremental KV-Cache Decoding vs Full Causal Attention ===")
print(f"Exact Output Match (atol=1e-5): {torch.allclose(Y_full, Y_cached, atol=1e-5)}")
```