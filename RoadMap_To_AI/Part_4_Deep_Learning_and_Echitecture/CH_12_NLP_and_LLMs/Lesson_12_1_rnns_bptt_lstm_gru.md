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

### មេរៀនទី ១២.១៖ ការដំណើរការទិន្នន័យលំដាប់៖ Recurrent Neural Networks (RNNs), BPTT, LSTM និង GRU

*(Sequence Modeling: Recurrent Neural Networks, Backpropagation Through Time — BPTT, Long Short-Term Memory — LSTM, and Gated Recurrent Units — GRU)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x** (`nn.RNN`, `nn.LSTM`, `nn.GRU`, `pack_padded_sequence`, `pad_packed_sequence`), **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីលក្ខណៈពិសេសនៃទិន្នន័យលំដាប់ (Sequential Data)**, លំនាំស្ថាបត្យកម្ម Sequence Modeling ទាំង $5$ ប្រភេទ និងមូលហេតុដែល MLP និង CNN ធម្មតាមិនគ្រប់គ្រាន់សម្រាប់ការចងចាំបរិបទរយៈពេលវែង (**Long-Range Dependencies**)។
2. **ស្រាយបញ្ជាក់គណិតវិទ្យានៃ Vanilla RNN (Elman Network) និង Backpropagation Through Time (BPTT)** ព្រមទាំងបង្ហាញពីមូលហេតុដែលផលគុណម៉ាទ្រីសជាន់គ្នាតាមពេលវេលា $\left(\mathbf{W}_{hh}^T\right)^{t-k}$ បង្កជាបញ្ហា **Vanishing Gradients** (បំភ្លេចបរិបទឆ្ងាយ) និង **Exploding Gradients**។
3. **វិភាគស្ថាបត្យកម្ម Gated Recurrent Networks គឺ LSTM និង GRU** (Cell State $\mathbf{c}_t$ ជា Gradient Highway, Forget/Input/Output Gates នៃ LSTM និង Reset/Update Gates នៃ GRU) ព្រមទាំងគណនាចំនួនប៉ារ៉ាម៉ែត្រសរុប ($4\times$ និង $3\times$ នៃ Vanilla RNN)។
4. **សរសេរកូដ PyTorch ពីសូន្យ និងកម្រិតផលិតកម្ម** ដើម្បីអនុវត្ត `RNNCell` / `LSTMCell` ដោយដៃ, ពិសោធន៍ការចងចាំរយៈពេលវែង (RNN vs. LSTM) និងដំណើរការលំដាប់ប្រវែងខុសគ្នាដោយប្រើ **`pack_padded_sequence`** និង **Bidirectional LSTM**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងជំពូកទី ១០ និងទី ១១ យើងបានសិក្សាពី **MLP** (សម្រាប់ទិន្នន័យតារាងទំហំថេរ) និង **CNN** (សម្រាប់រូបភាព $2\text{D}$ ដែលមាន Spatial Locality)។ ប៉ុន្តែទិន្នន័យសំខាន់ៗជាច្រើនក្នុងពិភព AI គឺជា **ទិន្នន័យលំដាប់ (Sequential Data)** ដែលមានប្រវែងប្រែប្រួល ($T$) និងមាន **ភាពអាស្រ័យតាមលំដាប់ពេលវេលា (Temporal / Sequential Order)** ដូចជា អត្ថបទភាសាធម្មជាតិ (Text Tokens), សំឡេងនិយាយ (Speech Audio), ទិន្នន័យស៊េរីពេលវេលាហិរញ្ញវត្ថុ (Time-Series) និងប្រវត្តិសកម្មភាពអ្នកប្រើប្រាស់។

---

### ២.១ លក្ខណៈនៃទិន្នន័យលំដាប់ និងលំនាំ Sequence Modeling

1. **ហេតុអ្វី MLP មិនសមស្របសម្រាប់ទិន្នន័យលំដាប់?**
   * **ប្រវែងមិនថេរ (Variable Length)៖** ប្រយោគមួយអាចមាន $5$ ពាក្យ ឯប្រយោគមួយទៀតមាន $500$ ពាក្យ ខណៈ MLP ទាមទារទំហំបញ្ចូលថេរ។
   * **គ្មានការចែករំលែកទម្ងន់តាមពេលវេលា (No Temporal Weight Sharing)៖** ក្នុងប្រយោគ *"ម្សិលមិញខ្ញុំទៅភ្នំពេញ"* និង *"ខ្ញុំទៅភ្នំពេញម្សិលមិញ"* ពាក្យ *"ភ្នំពេញ"* មានអត្ថន័យដូចគ្នា ទោះស្ថិតនៅទីតាំងសន្ទស្សន៍ $t$ ខុសគ្នាក៏ដោយ។

2. **លំនាំស្ថាបត្យកម្ម Sequence Modeling ទាំង ៥ ប្រភេទ៖**
   * **One-to-One:** បញ្ចូល $1 \to$ បញ្ចេញ $1$ (MLP/CNN ស្តង់ដារ ឧ. Image Classification)។
   * **One-to-Many:** បញ្ចូល $1 \to$ បញ្ចេញលំដាប់ $T$ (ឧ. Image Captioning: រូបភាព $1$ សន្លឹក $\to$ ប្រយោគពិពណ៌នា)។
   * **Many-to-One:** បញ្ចូលលំដាប់ $T \to$ បញ្ចេញ $1$ (ឧ. Sentiment Analysis, Fraud Sequence Scoring)។
   * **Many-to-Many (Synchronized):** បញ្ចូល $T \to$ បញ្ចេញ $T$ ស្មើគ្នា (ឧ. Named Entity Recognition — NER, Video Frame Labeling)។
   * **Many-to-Many (Encoder–Decoder / Seq2Seq):** បញ្ចូល $T_{\text{in}} \to$ បញ្ចេញ $T_{\text{out}}$ ប្រវែងខុសគ្នា (ឧ. Machine Translation: ភាសាអង់គ្លេស $\to$ ភាសាខ្មែរ)។

---

### ២.២ Vanilla Recurrent Neural Network (Elman RNN) និង BPTT

**Recurrent Neural Network (RNN)** (Elman, 1990) ដំណើរការលំដាប់ $\mathbf{x}_1, \mathbf{x}_2, \dots, \mathbf{x}_T$ ($\mathbf{x}_t \in \mathbb{R}^{d_x}$) ម្តងមួយជំហានពេលវេលា $t$ ដោយរក្សាទុក **ស្ថានភាពលាក់កំបាំង (Hidden State — អង្គចងចាំផ្ទៃក្នុង)** $\mathbf{h}_t \in \mathbb{R}^{d_h}$ ដែលសង្ខេបព័ត៌មានទាំងអស់តាំងពីជំហានទី $1$ រហូតដល់ $t$៖

$$\mathbf{h}_t = \tanh\!\left(\mathbf{W}_{ih}\mathbf{x}_t + \mathbf{b}_{ih} + \mathbf{W}_{hh}\mathbf{h}_{t-1} + \mathbf{b}_{hh}\right)$$

$$\hat{\mathbf{y}}_t = \mathbf{W}_{hy}\mathbf{h}_t + \mathbf{b}_{hy}$$

```
  Unrolled RNN Across Time Steps (ចែករំលែកទម្ងន់ W_ih, W_hh ដូចគ្នាគ្រប់ជំហាន t!):

        y_hat_1              y_hat_2                      y_hat_T
           ▲                    ▲                            ▲
       [W_hy]               [W_hy]                       [W_hy]
           │                    │                            │
  h_0 ──► [h_1] ──(W_hh)────► [h_2] ──(W_hh)──► ... ──► [h_T]
           ▲                    ▲                            ▲
       [W_ih]               [W_ih]                       [W_ih]
           │                    │                            │
          x_1                  x_2                          x_T
```

* **ការរាប់ចំនួនប៉ារ៉ាម៉ែត្រនៃ `nn.RNN(d_x, d_h)`៖**
  $$\text{Params}_{\text{RNN}} = \underbrace{d_h \cdot d_x}_{\mathbf{W}_{ih}} + \underbrace{d_h \cdot d_h}_{\mathbf{W}_{hh}} + \underbrace{2 d_h}_{\mathbf{b}_{ih}, \mathbf{b}_{hh}} = d_h(d_x + d_h + 2)$$

#### Backpropagation Through Time (BPTT) និងបញ្ហា Vanishing / Exploding Gradients

នៅពេលលាត RNN តាមពេលវេលា ($t = 1 \dots T$) ការគណនាក្រាដ្យង់ធៀបនឹងទម្ងន់រួម $\mathbf{W}_{hh}$ តម្រូវឱ្យបូកសរុបឥទ្ធិពលពីគ្រប់ជំហានអតីតកាល $k \le t$ តាមវិធានច្រវាក់ (**BPTT**)៖

$$\frac{\partial \mathcal{L}_t}{\partial \mathbf{W}_{hh}} = \sum_{k=1}^{t} \frac{\partial \mathcal{L}_t}{\partial \mathbf{h}_t} \left( \prod_{j=k+1}^{t} \frac{\partial \mathbf{h}_j}{\partial \mathbf{h}_{j-1}} \right) \frac{\partial \mathbf{h}_k}{\partial \mathbf{W}_{hh}}$$

ដោយសារ $\frac{\partial \mathbf{h}_j}{\partial \mathbf{h}_{j-1}} = \text{diag}\!\big(1 - \tanh^2(\mathbf{z}_j)\big) \mathbf{W}_{hh}$ ផលគុណតគ្នាចំនួន $(t - k)$ ដងបង្កើតជាស្វ័យគុណម៉ាទ្រីស $\left(\mathbf{W}_{hh}\right)^{t - k}$៖

1. **Vanishing Gradients ($\lambda_{\max}(\mathbf{W}_{hh}) < 1$ និង $1 - \tanh^2(z) \le 1$)៖** នៅពេលគម្លាតពេលវេលា $(t - k)$ ធំ (ឧ. $t - k = 30$), ក្រាដ្យង់រួមតូចអិចស្ប៉ូណង់ស្យែល $\to 0$។ លទ្ធផល៖ **ម៉ូដែលមិនអាចរៀនទំនាក់ទំនងពីពាក្យដើមប្រយោគបានទេ (Short-Term Memory Only)**!
2. **Exploding Gradients ($\lambda_{\max}(\mathbf{W}_{hh}) > 1$)៖** ក្រាដ្យង់ផ្ទុះធំមហាសាល $\to \infty / \text{NaN}$ (ត្រូវដោះស្រាយដោយ **`torch.nn.utils.clip_grad_norm_`** ជានិច្ច!)។

---

### ២.៣ Long Short-Term Memory (LSTM — Hochreiter & Schmidhuber, 1997)

**LSTM** ដោះស្រាយបញ្ហា Vanishing Gradient នៃ Vanilla RNN ដោយបន្ថែមខ្សែបញ្ជូនព័ត៌មានទី $2$ ហៅថា **Cell State ($\mathbf{c}_t \in \mathbb{R}^{d_h}$)** ដែលដើរតួជា **ខ្សែក្រវាត់ដឹកជញ្ជូនអង្គចងចាំរយៈពេលវែង (Constant Error Carousel / Gradient Highway)** គ្រប់គ្រងដោយច្រកទ្វារ (**Gates**) ចំនួន $3$៖

```
                    c_{t-1} ─────────( x )─────────( + )─────────► c_t
                                      ▲             ▲
                                      │             │
                                    [f_t]         ( x )
                                      │           /   \
                                   (σ)         [i_t]  [g_t]
                                    ▲           (σ)   (tanh)
                                    │            ▲      ▲
                    [h_{t-1}, x_t] ─┴────────────┴──────┴───► [o_t (σ)] ──( x )──► h_t
                                                                           ▲
                                                                       (tanh(c_t))
```

#### សមីការគណិតវិទ្យាទាំង ៦ នៃ LSTM Cell

1. **Forget Gate ($\mathbf{f}_t \in (0, 1)^{d_h}$) — សម្រេចថាតើត្រូវបំភ្លេចអ្វីខ្លះពីអង្គចងចាំចាស់ $\mathbf{c}_{t-1}$៖**
   $$\mathbf{f}_t = \sigma\!\left(\mathbf{W}_{if}\mathbf{x}_t + \mathbf{b}_{if} + \mathbf{W}_{hf}\mathbf{h}_{t-1} + \mathbf{b}_{hf}\right)$$
2. **Input Gate ($\mathbf{i}_t \in (0, 1)^{d_h}$) — សម្រេចថាតើត្រូវរក្សាទុកព័ត៌មានថ្មីកម្រិតណា៖**
   $$\mathbf{i}_t = \sigma\!\left(\mathbf{W}_{ii}\mathbf{x}_t + \mathbf{b}_{ii} + \mathbf{W}_{hi}\mathbf{h}_{t-1} + \mathbf{b}_{hi}\right)$$
3. **Candidate Cell State ($\tilde{\mathbf{c}}_t \in (-1, 1)^{d_h}$) — បង្កើតព័ត៌មានថ្មីដែលអាចបញ្ចូល៖**
   $$\tilde{\mathbf{c}}_t = \tanh\!\left(\mathbf{W}_{ig}\mathbf{x}_t + \mathbf{b}_{ig} + \mathbf{W}_{hg}\mathbf{h}_{t-1} + \mathbf{b}_{hg}\right)$$
4. **Cell State Update (Linear Additive Highway — គន្លឹះសំខាន់បំផុត!)៖**
   $$\mathbf{c}_t = \mathbf{f}_t \odot \mathbf{c}_{t-1} + \mathbf{i}_t \odot \tilde{\mathbf{c}}_t$$
   *(សង្កេត៖ ប្រតិបត្តិការបូក $+$ លើ $\mathbf{c}_{t-1}$ ធ្វើឱ្យ $\frac{\partial \mathbf{c}_t}{\partial \mathbf{c}_{t-1}} \approx \mathbf{f}_t$! នៅពេល Forget Gate បើក $\mathbf{f}_t \approx \mathbf{1}$ ក្រាដ្យង់ហូរត្រឡប់ឆ្លងកាត់ $100+$ ជំហានដោយគ្មានការរលាយបាត់ឡើយ!)*
5. **Output Gate ($\mathbf{o}_t \in (0, 1)^{d_h}$) និង Hidden State Output ($\mathbf{h}_t$)៖**
   $$\mathbf{o}_t = \sigma\!\left(\mathbf{W}_{io}\mathbf{x}_t + \mathbf{b}_{io} + \mathbf{W}_{ho}\mathbf{h}_{t-1} + \mathbf{b}_{ho}\right), \qquad \mathbf{h}_t = \mathbf{o}_t \odot \tanh(\mathbf{c}_t)$$

* **ចំនួនប៉ារ៉ាម៉ែត្រនៃ `nn.LSTM(d_x, d_h)`៖** ដោយសារមានស្រទាប់ Linear ចំនួន $4$ ក្រុម ($\mathbf{f}, \mathbf{i}, \tilde{\mathbf{c}}, \mathbf{o}$), LSTM មានប៉ារ៉ាម៉ែត្រស្មើ **$4\times$ នៃ Vanilla RNN**៖
  $$\text{Params}_{\text{LSTM}} = 4 \times d_h(d_x + d_h + 2)$$

---

### ២.៤ Gated Recurrent Unit (GRU), Bidirectional & Stacked RNNs

#### ១. Gated Recurrent Unit (GRU — Cho et al., 2014)
**GRU** សម្រួលស្ថាបត្យកម្ម LSTM ដោយ **ច្របាច់ Cell State ($\mathbf{c}_t$) និង Hidden State ($\mathbf{h}_t$) ចូលគ្នាតែមួយ** និងប្រើ Gates តែ **$2$ គត់** គឺ **Reset Gate ($\mathbf{r}_t$)** និង **Update Gate ($\mathbf{z}_t$)**៖

$$\mathbf{r}_t = \sigma\!\left(\mathbf{W}_{ir}\mathbf{x}_t + \mathbf{b}_{ir} + \mathbf{W}_{hr}\mathbf{h}_{t-1} + \mathbf{b}_{hr}\right)$$

$$\mathbf{z}_t = \sigma\!\left(\mathbf{W}_{iz}\mathbf{x}_t + \mathbf{b}_{iz} + \mathbf{W}_{hz}\mathbf{h}_{t-1} + \mathbf{b}_{hz}\right)$$

$$\tilde{\mathbf{h}}_t = \tanh\!\left(\mathbf{W}_{in}\mathbf{x}_t + \mathbf{b}_{in} + \mathbf{r}_t \odot \left(\mathbf{W}_{hn}\mathbf{h}_{t-1} + \mathbf{b}_{hn}\right)\right)$$

$$\mathbf{h}_t = (1 - \mathbf{z}_t) \odot \mathbf{h}_{t-1} + \mathbf{z}_t \odot \tilde{\mathbf{h}}_t$$

* **ចំនួនប៉ារ៉ាម៉ែត្រនៃ `nn.GRU(d_x, d_h)`៖** ស្មើ **$3\times$ នៃ Vanilla RNN** ($\text{Params}_{\text{GRU}} = 3 \times d_h(d_x + d_h + 2)$ — សន្សំប៉ារ៉ាម៉ែត្រ និងលឿនជាង LSTM ប្រហែល $25\%$ ខណៈគុណភាពប្រហាក់ប្រហែលគ្នា!)។

#### ២. Bidirectional RNN/LSTM (`bidirectional=True`) និង Stacked Multi-Layer RNNs
* **Bidirectional RNN/LSTM៖** ដំណើរការលំដាប់ $2$ ទិសព្រមគ្នា គឺ **ពីឆ្វេងទៅស្តាំ** ($\overrightarrow{\mathbf{h}}_t$) និង **ពីស្តាំមកឆ្វេង** ($\overleftarrow{\mathbf{h}}_t$) រួចភ្ជាប់ចូលគ្នា $\mathbf{h}_t = [\overrightarrow{\mathbf{h}}_t; \, \overleftarrow{\mathbf{h}}_t] \in \mathbb{R}^{2 d_h}$ ដើម្បីឱ្យពាក្យនីមួយៗយល់បរិបទទាំងមុន និងក្រោយ។
  * *ការព្រមានដ៏សំខាន់៖* **ហាមដាច់ខាតប្រើ `bidirectional=True` សម្រាប់ Autoregressive Language Modeling / Next-Token Prediction ឬ Real-Time Time-Series Forecasting!** ព្រោះផ្លូវថយក្រោយ ($\overleftarrow{\mathbf{h}}_t$) នឹងមើលឃើញពាក្យអនាគត (**Look-ahead Data Leakage**)!
* **Stacked Multi-Layer RNNs (`num_layers=2` ឬ `3`)៖** ដាក់ស្រទាប់ LSTM/GRU ត្រួតលើគ្នាជាជាន់ៗ (បើ `num_layers >= 2` អាចបើក `dropout=0.2` នៅចន្លោះស្រទាប់)។

#### តារាងប្រៀបធៀបស្ថាបត្យកម្ម Sequence Models

| លក្ខណៈវិនិច្ឆ័យ | Vanilla RNN | LSTM | GRU | Transformer (ជំពូក ១២.២–១២.៣) |
| :--- | :---: | :---: | :---: | :---: |
| **States ផ្ទៃក្នុង** | $\mathbf{h}_t$ តែ $1$ | $\mathbf{h}_t$ និង $\mathbf{c}_t$ ($2$ States) | $\mathbf{h}_t$ តែ $1$ | គ្មាន State (Parallel Attention) |
| **ចំនួន Gates & Params** | $0$ Gates ($1\times$) | $3$ Gates ($4\times$) | $2$ Gates ($3\times$) | Multi-Head Attention + FFN |
| **ចងចាំរយៈពេលវែង** | ខ្សោយខ្លាំង (Vanishing Grad) | **ល្អ** ($100$–$500$ Steps) | **ល្អ** ($100$–$500$ Steps) | **ល្អបំផុត ($O(1)$ Direct Path)** |
| **Parallelization ពេល Train** | ទេ (Sequential $O(T)$) | ទេ (Sequential $O(T)$) | ទេ (Sequential $O(T)$) | **ពេញលេញ ($100\%$ Parallel)** |
| **Inference Latency / Step** | ថេរ $O(1)$ | ថេរ $O(1)$ | ថេរ $O(1)$ | កើនតាមប្រវែង $O(T)$ (KV Cache) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការសរសេរ `LSTMCell` ពីសូន្យដោយ PyTorch Tensors និងផ្ទៀងផ្ទាត់ជាមួយ `nn.LSTM`

កូដខាងក្រោមអនុវត្តសមីការទាំង $6$ នៃ LSTM ដោយដៃ និងផ្ទៀងផ្ទាត់រូបមន្តរាប់ប៉ារ៉ាម៉ែត្រ $4 \times d_h(d_x + d_h + 2)$ ធៀបនឹង `torch.nn.LSTM` ផ្លូវការ៖

```python
import torch
import torch.nn as nn

torch.manual_seed(42)
B, T, d_x, d_h = 4, 6, 5, 8
X_seq = torch.randn(B, T, d_x)

# ១. PyTorch Official nn.LSTM (batch_first=True ជាស្តង់ដារត្រូវប្រើជានិច្ច!)
pt_lstm = nn.LSTM(input_size=d_x, hidden_size=d_h, batch_first=True)
out_pt, (h_n_pt, c_n_pt) = pt_lstm(X_seq)

# ផ្ទៀងផ្ទាត់រូបមន្តរាប់ប៉ារ៉ាម៉ែត្រ: 4 * d_h * (d_x + d_h + 2)
expected_params = 4 * d_h * (d_x + d_h + 2)
actual_params = sum(p.numel() for p in pt_lstm.parameters())
print("=== ១. LSTM Parameter Count & From-Scratch Cell Verification ===")
print(f"Expected Params: {expected_params} | Actual PyTorch nn.LSTM Params: {actual_params}")

# ២. ទាញយកទម្ងន់ពី pt_lstm (លំដាប់ Gates ក្នុង PyTorch គឺ i, f, g, o)
W_ii, W_if, W_ig, W_io = pt_lstm.weight_ih_l0.detach().chunk(4, dim=0)
W_hi, W_hf, W_hg, W_ho = pt_lstm.weight_hh_l0.detach().chunk(4, dim=0)
b_ii, b_if, b_ig, b_io = pt_lstm.bias_ih_l0.detach().chunk(4, dim=0)
b_hi, b_hf, b_hg, b_ho = pt_lstm.bias_hh_l0.detach().chunk(4, dim=0)

# ៣. អនុវត្ត Forward Loop តាមជំហានពេលវេលា t = 0 .. T-1 ដោយដៃ!
h_t = torch.zeros(B, d_h)
c_t = torch.zeros(B, d_h)
outputs_manual = []

for t in range(T):
    x_t = X_seq[:, t, :]
    i_t = torch.sigmoid(x_t @ W_ii.T + b_ii + h_t @ W_hi.T + b_hi)
    f_t = torch.sigmoid(x_t @ W_if.T + b_if + h_t @ W_hf.T + b_hf)
    g_t = torch.tanh(x_t @ W_ig.T + b_ig + h_t @ W_hg.T + b_hg)
    o_t = torch.sigmoid(x_t @ W_io.T + b_io + h_t @ W_ho.T + b_ho)

    c_t = f_t * c_t + i_t * g_t
    h_t = o_t * torch.tanh(c_t)
    outputs_manual.append(h_t)

out_manual = torch.stack(outputs_manual, dim=1)  # Shape: (B, T, d_h)
print(f"Sequence Outputs Match PyTorch : {torch.allclose(out_pt, out_manual, atol=1e-6)}")
print(f"Final Hidden h_T Match PyTorch : {torch.allclose(h_n_pt.squeeze(0), h_t, atol=1e-6)}")
print(f"Final Cell   c_T Match PyTorch : {torch.allclose(c_n_pt.squeeze(0), c_t, atol=1e-6)}")
```

---

### ៣.២ ពិសោធន៍ Vanishing Gradient ក្នុង BPTT៖ Vanilla RNN ធៀបនឹង LSTM លើបញ្ហាចងចាំរយៈពេលវែង

នៅក្នុងពិសោធន៍នេះ Token សំខាន់ (ថ្នាក់ $0, 1, 2, 3$) ស្ថិតនៅ **ជំហានដំបូងបំផុត ($t = 0$)** ហើយត្រូវបានបន្តដោយ Tokens រំខានចៃដន្យចំនួន $34$ ជំហាន ($T = 35$) មុននឹងម៉ូដែលត្រូវឆ្លើយនៅជំហានចុងក្រោយ ($t = 34$)៖

```python
import torch
import torch.nn as nn
from torch.utils.data import DataLoader, TensorDataset

torch.manual_seed(42)

# ១. បង្កើតទិន្នន័យ Long-Range Dependency (T = 35): ត្រូវចាំ Token ទី 0 ឆ្លងកាត់ 34 ជំហាន!
def generate_long_memory_data(n_samples: int = 1_200, seq_len: int = 35) -> tuple[torch.Tensor, torch.Tensor]:
    # ថ្នាក់គោលដៅ y in {0, 1, 2, 3} ដាក់នៅទីតាំង t = 0
    y = torch.randint(0, 4, (n_samples,))
    # ទីតាំង t = 1 .. T-1 ជា Tokens រំខានចៃដន្យក្នុង {4, 5, 6, 7}
    distractors = torch.randint(4, 8, (n_samples, seq_len - 1))
    X = torch.cat([y.unsqueeze(1), distractors], dim=1)
    return X, y

X_all, y_all = generate_long_memory_data(n_samples=1_200, seq_len=35)
train_loader = DataLoader(TensorDataset(X_all[:900], y_all[:900]), batch_size=64, shuffle=True)
X_test, y_test = X_all[900:], y_all[900:]

class SequenceMemoryClassifier(nn.Module):
    def __init__(self, arch: str = "rnn", vocab_size: int = 8, emb_dim: int = 16, hidden_dim: int = 32) -> None:
        super().__init__()
        self.emb = nn.Embedding(vocab_size, emb_dim)
        if arch == "rnn":
            self.seq_net = nn.RNN(emb_dim, hidden_dim, batch_first=True)
        elif arch == "gru":
            self.seq_net = nn.GRU(emb_dim, hidden_dim, batch_first=True)
        else:
            self.seq_net = nn.LSTM(emb_dim, hidden_dim, batch_first=True)
        self.head = nn.Linear(hidden_dim, 4)

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        e = self.emb(x)            # (B, T, emb_dim)
        out, _ = self.seq_net(e)   # (B, T, hidden_dim)
        return self.head(out[:, -1, :])  # ទស្សន៍ទាយនៅជំហានចុងក្រោយ t = T - 1

print("=== Long-Range Dependency Benchmark (T = 35 Steps, 4 Classes -> Random = 25.0%) ===")
for arch in ["rnn", "gru", "lstm"]:
    torch.manual_seed(42)
    model = SequenceMemoryClassifier(arch=arch)
    opt = torch.optim.Adam(model.parameters(), lr=5e-3)
    crit = nn.CrossEntropyLoss()

    model.train()
    for _ in range(30):
        for xb, yb in train_loader:
            opt.zero_grad(set_to_none=True)
            loss = crit(model(xb), yb)
            loss.backward()
            torch.nn.utils.clip_grad_norm_(model.parameters(), max_norm=1.0)
            opt.step()

    model.eval()
    with torch.no_grad():
        test_acc = float((model(X_test).argmax(dim=-1) == y_test).float().mean().item())
    print(f"  Architecture: {arch.upper():4} | Hold-out Test Accuracy: {test_acc * 100:6.2f}%")
```

* **ការសង្កេតដ៏ច្បាស់លាស់៖** **Vanilla RNN** ជាប់គាំងក្បែរកម្រិតទស្សន៍ទាយចៃដន្យ ($\sim 25\%$–$35\%$) ព្រោះក្រាដ្យង់រលាយបាត់អស់ពេលឆ្លងកាត់ $34$ ជំហាន BPTT ខណៈ **GRU និង LSTM** រក្សាព័ត៌មានពី $t = 0$ រហូតដល់ $t = 34$ ហើយទទួលបានភាពត្រឹមត្រូវជិត **$100\%$**!

---

### ៣.៣ ការដំណើរការលំដាប់ប្រវែងខុសគ្នាក្នុង Production (`pack_padded_sequence` & Bidirectional LSTM)

នៅក្នុង NLP ពិតប្រាកដ ប្រយោគក្នុង Batch តែមួយមានប្រវែងខុសៗគ្នា ហើយត្រូវបានបំពេញដោយ `pad_id = 0`។ ប្រសិនបើមិនប្រើ **`pack_padded_sequence`** ទេ RNN/LSTM នឹងបន្តធ្វើបច្ចុប្បន្នភាព Hidden State លើ Padding Tokens `0` ធ្វើឱ្យបំភ្លៃការទស្សន៍ទាយ!

```python
import torch
import torch.nn as nn
from torch.nn.utils.rnn import pack_padded_sequence, pad_packed_sequence, pad_sequence

class BiLSTMTextClassifier(nn.Module):
    """Bidirectional LSTM Classifier កម្រិតផលិតកម្ម ដែលមិនរងការបំពុលពី Padding Tokens!"""

    def __init__(self, vocab_size: int = 100, emb_dim: int = 32, hidden_dim: int = 64, num_classes: int = 3) -> None:
        super().__init__()
        self.embedding = nn.Embedding(vocab_size, emb_dim, padding_idx=0)
        self.bilstm = nn.LSTM(
            input_size=emb_dim,
            hidden_size=hidden_dim,
            num_layers=1,
            batch_first=True,
            bidirectional=True,
        )
        # Bidirectional បញ្ចេញ 2 * hidden_dim (Forward + Backward)
        self.classifier = nn.Linear(hidden_dim * 2, num_classes)

    def forward(self, input_ids: torch.Tensor, lengths: torch.Tensor) -> torch.Tensor:
        embeds = self.embedding(input_ids)  # (B, T_max, emb_dim)

        # ១. Pack លំដាប់ដើម្បីឱ្យ LSTM រំលង Padding Tokens (pad_id=0) ទាំងស្រុង!
        packed = pack_padded_sequence(embeds, lengths.cpu(), batch_first=True, enforce_sorted=False)
        packed_out, (h_n, _) = self.bilstm(packed)

        # ២. ទាញយក Hidden State ចុងក្រោយពិតប្រាកដនៃទិសទៅមុខ (h_n[-2]) និងទិសថយក្រោយ (h_n[-1])
        h_forward_last = h_n[-2]   # (B, hidden_dim) -> ត្រង់ទីតាំង lengths[i] - 1 ពិតប្រាកដ!
        h_backward_last = h_n[-1]  # (B, hidden_dim) -> ត្រង់ទីតាំង t = 0!
        combined = torch.cat([h_forward_last, h_backward_last], dim=-1)  # (B, 2 * hidden_dim)

        # (ជម្រើសបន្ថែម) ប្រសិនបើត្រូវការ Token-level Output (NER):
        # unpacked_out, _ = pad_packed_sequence(packed_out, batch_first=True)
        return self.classifier(combined)

# សាកល្បងលើប្រយោគ ៣ ប្រវែងខុសៗគ្នា (ប្រវែង 2, 5, និង 3)
seqs = [torch.tensor([12, 45]), torch.tensor([7, 8, 9, 10, 11]), torch.tensor([3, 19, 22])]
lengths = torch.tensor([len(s) for s in seqs], dtype=torch.long)
padded_batch = pad_sequence(seqs, batch_first=True, padding_value=0)  # Shape: (3, 5)

torch.manual_seed(42)
bilstm_clf = BiLSTMTextClassifier()
logits = bilstm_clf(padded_batch, lengths)

# ផ្ទៀងផ្ទាត់ថាការបន្ថែម Padding នៅខាងស្តាំមិនធ្វើឱ្យលទ្ធផលប្រែប្រួលសូម្បី 0.00001!
extra_padded = torch.cat([padded_batch, torch.zeros((3, 10), dtype=torch.long)], dim=1)  # Shape: (3, 15)
logits_extra_pad = bilstm_clf(extra_padded, lengths)

print("=== BiLSTM + pack_padded_sequence Padding Invariance Audit ===")
print(f"Logits Shape (T_max=5)           : {tuple(logits.shape)}")
print(f"Identical Output with T_max=15?  : {torch.allclose(logits, logits_extra_pad, atol=1e-6)} (Zero Padding Pollution!)")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Vanilla RNN** ចែករំលែកទម្ងន់ $(\mathbf{W}_{ih}, \mathbf{W}_{hh})$ ឆ្លងកាត់គ្រប់ជំហានពេលវេលា ប៉ុន្តែការហ្វឹកហាត់តាម **BPTT** បង្កើតស្វ័យគុណម៉ាទ្រីស $\left(\mathbf{W}_{hh}\right)^{t-k}$ ដែលបណ្តាលឱ្យកើតបញ្ហា **Vanishing Gradients** (បំភ្លេចបរិបទឆ្ងាយ) និង **Exploding Gradients** (ត្រូវការ Gradient Clipping)។
* **LSTM** ដោះស្រាយ Vanishing Gradients ដោយប្រើ **Cell State ($\mathbf{c}_t$)** ជា **Additive Gradient Highway** គ្រប់គ្រងដោយ **Forget**, **Input** និង **Output Gates** ($4\times$ ប៉ារ៉ាម៉ែត្រនៃ RNN)។
* **GRU** សម្រួល LSTM ដោយប្រើ **Reset** និង **Update Gates** តែ $2$ ដោយគ្មាន Cell State ដាច់ដោយឡែក ($3\times$ ប៉ារ៉ាម៉ែត្រនៃ RNN, លឿនជាង LSTM)។
* **Bidirectional LSTM** ភ្ជាប់បរិបទមុខ-ក្រោយ ($2 d_h$) សម្រាប់ Sequence Classification / NER (តែហាមប្រើសម្រាប់ Autoregressive Generation) ហើយ **`pack_padded_sequence`** ការពារមិនឱ្យ Padding Tokens បំពុល Hidden States។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ស្រទាប់មួយមាន `input_size = 64` និង `hidden_size = 128` (1 Layer, Unidirectional)។ ចូរគណនាដោយដៃនូវ **ចំនួនប៉ារ៉ាម៉ែត្រសរុប** សម្រាប់៖
   * ក) `nn.RNN(64, 128)`
   * ខ) `nn.GRU(64, 128)`
   * គ) `nn.LSTM(64, 128)`
2. ពន្យល់ពីមូលហេតុគណិតវិទ្យាដែល **Cell State ($\mathbf{c}_t = \mathbf{f}_t \odot \mathbf{c}_{t-1} + \mathbf{i}_t \odot \tilde{\mathbf{c}}_t$)** របស់ LSTM អាចរក្សាព័ត៌មាន និងក្រាដ្យង់ឆ្លងកាត់ $100+$ ជំហានពេលវេលាបានប្រសើរជាង Hidden State ($\mathbf{h}_t = \tanh(\mathbf{W}_{hh}\mathbf{h}_{t-1} + \dots)$) នៃ Vanilla RNN។
3. ហេតុអ្វីបានជាវិស្វករ AI **ហាមដាច់ខាត** មិនឱ្យប្រើ **Bidirectional LSTM (`bidirectional=True`)** ដើម្បីបង្កើតម៉ូដែលទស្សន៍ទាយពាក្យបន្ទាប់ (Next-Token Autoregressive Language Model)?
4. ប្រៀបធៀប **LSTM / GRU** ជាមួយ **Transformers** (ដែលនឹងសិក្សាក្នុងមេរៀនបន្ទាប់) លើចំណុច $2$៖ **(ក) សមត្ថភាពគណនាស្របគ្នា (Parallelization) ក្នុងពេល Training** និង **(ខ) តម្លៃគណនា Per-Step ក្នុងពេល Inference**។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`batch_first=False` Default Shape Trap ក្នុង PyTorch `nn.LSTM`!)៖** និស្សិតម្នាក់បញ្ជូន Tensor ទំហំ `(Batch=32, Seq_Len=10, Features=16)` ចូលទៅក្នុង `nn.LSTM(16, 64)` ដោយភ្លេចដាក់ `batch_first=True` រួចយក `out[:, -1, :]` ទៅបញ្ជូនចូល `nn.Linear(64, 2)` ធ្វើឱ្យទិន្នផលមានទំហំ `(32, 2)` ដូចត្រឹមត្រូវ (មិនលោត Error!) ប៉ុន្តែម៉ូដែលរៀនមិនចូលសោះ (Accuracy ជាប់គាំង $50\%$)!

```python
import torch
import torch.nn as nn

x = torch.randn(32, 10, 16)          # (Batch=32, Seq_Len=10, Features=16)
lstm = nn.LSTM(16, 64)               # កំហុសធ្ងន់ធ្ងរ៖ batch_first=False ជាលំនាំដើម!
out, _ = lstm(x)                     # out មាន shape (32, 10, 64) -> PyTorch ចាត់ទុក 32 ជា Seq_Len និង 10 ជា Batch!
logits = nn.Linear(64, 2)(out[:, -1, :])  # shape (32, 2) -> Silent Bug!
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដខាងលើជា **Silent Bug** (មិនលោត Error តែខុសតក្កវិជ្ជាទាំងស្រុង)? តើ PyTorch បានបកស្រាយវិមាត្រ `32` និង `10` យ៉ាងដូចម្តេច ហើយត្រូវកែយ៉ាងដូចម្តេច?

**ករណីទី ២ (Padding Token Pollution ពេលមិនប្រើ `pack_padded_sequence`)៖** និស្សិតម្នាក់មានប្រយោគខ្លីប្រវែង $3$ ពាក្យ ដែលត្រូវបាន Pad ដោយលេខ `0` រហូតដល់ប្រវែង $50$ (`[12, 45, 9, 0, 0, ..., 0]`)។ គាត់បញ្ជូនវាទៅ `nn.LSTM(batch_first=True)` ដោយផ្ទាល់ ហើយយក `out[:, -1, :]` (ជំហានទី $50$ ដែលសុទ្ធតែជា Padding `0`) ទៅធ្វើ Classification!

* **សំណួរ៖** ហេតុអ្វីបានជាការយក `out[:, -1, :]` ដោយគ្មាន `pack_padded_sequence` ធ្វើឱ្យគុណភាពម៉ូដែលធ្លាក់ចុះខ្លាំង? ចូរប្រាប់វិធីដោះស្រាយ $2$ យ៉ាង។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (សរសេរ `GRUCell` ពីសូន្យដោយ PyTorch Tensors និងផ្ទៀងផ្ទាត់ជាមួយ `nn.GRU`)៖**
   * បង្កើត `pt_gru = nn.GRU(input_size=5, hidden_size=8, batch_first=True)` និងទិន្នន័យ `X_seq` ទំហំ `(4, 6, 5)`។
   * ទាញយកទម្ងន់จาก `pt_gru` (ចំណាំ៖ លំដាប់ Gates ក្នុង PyTorch `nn.GRU` គឺ **Reset (`r`), Update (`z`), New (`n`)** ពោលគឺ `W_ir, W_iz, W_in = pt_gru.weight_ih_l0.chunk(3, dim=0)` និង `W_hr, W_hz, W_hn = pt_gru.weight_hh_l0.chunk(3, dim=0)`)។
   * សរសេរ Loop គណនាសមីការ GRU ទាំង $4$ ដោយដៃ ហើយផ្ទៀងផ្ទាត់ដោយ `torch.allclose` ថា `out_pt` និង `h_n_pt` ស្មើនឹង `nn.GRU` បេះបិទ!
2. **លំហាត់ទី ២ (Masked Mean Pooling លើ Variable-Length BiLSTM Sequence Outputs)៖**
   * ប្រើ `BiLSTMTextClassifier` (ផ្នែក ៣.៣) រួចប្តូរវិធីសង្ខេបទិន្នផលពីការយកតែជំហានចុងក្រោយ ទៅជា **Masked Mean Pooling** លើគ្រប់ Tokens ពិតប្រាកដ (មិនរាប់ Padding `0`!)៖
     $$\mathbf{h}_{\text{pool}} = \frac{\sum_{t=1}^{T_{\max}} m_t \mathbf{h}_t}{\sum_{t=1}^{T_{\max}} m_t}$$
   * ផ្ទៀងផ្ទាត់ដោយ `torch.allclose` ថា `h_pool` នៅតែមានភាពធន់នឹងការបន្ថែម Padding (`Padding Invariant`) ១០០%!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនាប៉ារ៉ាម៉ែត្រ ($d_x = 64, d_h = 128$)៖
   * **ក) `nn.RNN(64, 128)`:** $128 \times (64 + 128 + 2) = 128 \times 194 = \mathbf{24,832}$ ប៉ារ៉ាម៉ែត្រ។
   * **ខ) `nn.GRU(64, 128)`:** $3 \times 24,832 = \mathbf{74,496}$ ប៉ារ៉ាម៉ែត្រ។
   * **គ) `nn.LSTM(64, 128)`:** $4 \times 24,832 = \mathbf{99,328}$ ប៉ារ៉ាម៉ែត្រ។
2. ក្នុង Vanilla RNN ស្ថានភាព $\mathbf{h}_t$ ត្រូវបានគុណនឹង $\mathbf{W}_{hh}$ និងឆ្លងកាត់ $\tanh$ ឡើងវិញរៀងរាល់ជំហាន ធ្វើឱ្យក្រាដ្យង់ត្រូវគុណនឹង $\left(\mathbf{W}_{hh}\right)^{t-k}$ ដែលងាយរលាយបាត់។ ផ្ទុយទៅវិញ **Cell State ($\mathbf{c}_t = \mathbf{f}_t \odot \mathbf{c}_{t-1} + \mathbf{i}_t \odot \tilde{\mathbf{c}}_t$)** ប្រើ **Linear Additive Update** ដោយគ្មានការគុណម៉ាទ្រីសពេញលេញលើ $\mathbf{c}_{t-1}$ ទេ — នៅពេល Forget Gate $\mathbf{f}_t \approx \mathbf{1}$ ក្រាដ្យង់អាចហូរត្រឡប់ឆ្លងកាត់រាប់រយជំហានដោយគ្មានការរលាយបាត់។
3. ក្នុង **Bidirectional LSTM**, ផ្លូវថយក្រោយ ($\overleftarrow{\mathbf{h}}_t$) គណនាពីចុងប្រយោគ $t = T$ មក $t = 1$។ ដូច្នេះត្រង់ជំហាន $t$ តំណាង $\overleftarrow{\mathbf{h}}_t$ បានឃើញពាក្យអនាគត $x_{t+1}, x_{t+2}, \dots, x_T$ រួចទៅហើយ ដែលធ្វើឱ្យការទស្សន៍ទាយ $x_{t+1}$ ក្លាយជាការលួចមើលចម្លើយ (**Look-ahead Data Leakage** — Train Loss ធ្លាក់ជិតសូន្យ តែពេល Generate អត្ថបទពិតប្រាកដដែលមិនទាន់មានអនាគត វាបរាជ័យទាំងស្រុង!)។
4. **(ក) Training Parallelization:** RNN/LSTM ត្រូវគណនាតាមលំដាប់ $\mathbf{h}_1 \to \mathbf{h}_2 \to \dots \to \mathbf{h}_T$ (មិនអាចគណនាជំហាន $t$ ព្រមគ្នាបានទេ — $O(T)$ sequential steps) ខណៈ **Transformers** គណនា Self-Attention លើគ្រប់ Tokens ទាំង $T$ ព្រមគ្នាក្នុង Matrix Multiplication តែ $1$ ($100\%$ Parallel)។ **(ខ) Inference Latency:** LSTM/GRU រក្សាទុក State ទំហំថេរ $O(1)$ ដូច្នេះការបង្កើត Token នីមួយៗចំណាយពេលថេរ $O(1)$ មិនខ្វល់ពីប្រវែងប្រវែងអត្ថបទ ខណៈ Transformer ត្រូវមើល KV Cache ទាំងអស់ ($O(T)$)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (`batch_first=False` Silent Bug)៖** តាមលំនាំដើម PyTorch `nn.LSTM` រំពឹងទម្រង់ **`(Seq_Len, Batch, Features)`**! ដូច្នេះវាបកស្រាយ `(32, 10, 16)` ថាជាលំដាប់ប្រវែង $32$ ជំហាន និង Batch Size $= 10$ (លាយទិន្នន័យឆ្លងកាត់ Samples ផ្សេងៗគ្នាជាពេលវេលា!)។ **កូដកែសម្រួល៖** ត្រូវបន្ថែម **`batch_first=True`** ជានិច្ច៖ `lstm = nn.LSTM(16, 64, batch_first=True)`!
2. **ករណីទី ២ (Padding Pollution)៖** នៅពេលបញ្ជូន Padding `0` ចំនួន $47$ ជំហានបន្តពីក្រោយប្រយោគ $3$ ពាក្យ នោះ Hidden State នៅជំហានទី $50$ (`out[:, -1, :]`) ត្រូវបានបំភ្លៃ និងលុបបំបាំងដោយ Padding Tokens ទាំង $47$ នោះ។
   * **ដំណោះស្រាយទី ១៖** ប្រើ **`pack_padded_sequence`** និងទាញយក `h_n[-1]` (ឬ `torch.cat([h_n[-2], h_n[-1]], dim=-1)` សម្រាប់ BiLSTM)។
   * **ដំណោះស្រាយទី ២៖** ប្រើ Indexing តាមប្រវែងពិត `out[torch.arange(B), lengths - 1]` ឬ **Masked Mean Pooling** ដោយប្រើ Attention Mask!

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
import torch.nn as nn
from torch.nn.utils.rnn import pack_padded_sequence, pad_packed_sequence, pad_sequence

# --- ដំណោះស្រាយលំហាត់ទី ១៖ From-Scratch GRUCell Verification vs nn.GRU ---
torch.manual_seed(42)
B, T, d_x, d_h = 4, 6, 5, 8
X_seq = torch.randn(B, T, d_x)

pt_gru = nn.GRU(input_size=d_x, hidden_size=d_h, batch_first=True)
out_pt, h_n_pt = pt_gru(X_seq)

# លំដាប់ Gates ក្នុង PyTorch nn.GRU គឺ r (reset), z (update), n (new candidate)
W_ir, W_iz, W_in = pt_gru.weight_ih_l0.detach().chunk(3, dim=0)
W_hr, W_hz, W_hn = pt_gru.weight_hh_l0.detach().chunk(3, dim=0)
b_ir, b_iz, b_in = pt_gru.bias_ih_l0.detach().chunk(3, dim=0)
b_hr, b_hz, b_hn = pt_gru.bias_hh_l0.detach().chunk(3, dim=0)

h_t = torch.zeros(B, d_h)
gru_outs = []
for t in range(T):
    x_t = X_seq[:, t, :]
    r_t = torch.sigmoid(x_t @ W_ir.T + b_ir + h_t @ W_hr.T + b_hr)
    z_t = torch.sigmoid(x_t @ W_iz.T + b_iz + h_t @ W_hz.T + b_hz)
    n_t = torch.tanh(x_t @ W_in.T + b_in + r_t * (h_t @ W_hn.T + b_hn))
    h_t = (1.0 - z_t) * n_t + z_t * h_t  # ស្តង់ដារ PyTorch nn.GRU: (1 - z_t)*n_t + z_t*h_{t-1}
    gru_outs.append(h_t)

out_gru_manual = torch.stack(gru_outs, dim=1)
print("=== Lab 1: From-Scratch GRU Verification vs nn.GRU ===")
print(f"Sequence Outputs Match PyTorch : {torch.allclose(out_pt, out_gru_manual, atol=1e-6)}")
print(f"Final Hidden h_T Match PyTorch : {torch.allclose(h_n_pt.squeeze(0), h_t, atol=1e-6)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Masked Mean Pooling លើ Variable-Length BiLSTM ---
class MaskedMeanBiLSTMClassifier(nn.Module):
    def __init__(self, vocab_size: int = 100, emb_dim: int = 32, hidden_dim: int = 64, num_classes: int = 3) -> None:
        super().__init__()
        self.embedding = nn.Embedding(vocab_size, emb_dim, padding_idx=0)
        self.bilstm = nn.LSTM(emb_dim, hidden_dim, batch_first=True, bidirectional=True)
        self.head = nn.Linear(hidden_dim * 2, num_classes)

    def forward(self, input_ids: torch.Tensor, lengths: torch.Tensor) -> torch.Tensor:
        embeds = self.embedding(input_ids)
        packed = pack_padded_sequence(embeds, lengths.cpu(), batch_first=True, enforce_sorted=False)
        packed_out, _ = self.bilstm(packed)
        unpacked_out, _ = pad_packed_sequence(packed_out, batch_first=True)  # (B, max_len_in_batch, 2*H)

        # បង្កើត Binary Mask (B, max_len, 1) សម្រាប់ Tokens ពិតប្រាកដ
        max_len = unpacked_out.size(1)
        mask = (torch.arange(max_len, device=input_ids.device).unsqueeze(0) < lengths.unsqueeze(1)).unsqueeze(-1).float()
        pooled = (unpacked_out * mask).sum(dim=1) / mask.sum(dim=1).clamp(min=1.0)
        return self.head(pooled)

torch.manual_seed(42)
seqs = [torch.tensor([12, 45]), torch.tensor([7, 8, 9, 10, 11]), torch.tensor([3, 19, 22])]
lens = torch.tensor([len(s) for s in seqs], dtype=torch.long)
pad_short = pad_sequence(seqs, batch_first=True, padding_value=0)
pad_long = torch.cat([pad_short, torch.zeros((3, 12), dtype=torch.long)], dim=1)

masked_clf = MaskedMeanBiLSTMClassifier()
out_short = masked_clf(pad_short, lens)
out_long = masked_clf(pad_long, lens)

print("=== Lab 2: Masked Mean Pooling BiLSTM Padding Invariance ===")
print(f"Identical Logits with Extra Padding? {torch.allclose(out_short, out_long, atol=1e-6)}")
```