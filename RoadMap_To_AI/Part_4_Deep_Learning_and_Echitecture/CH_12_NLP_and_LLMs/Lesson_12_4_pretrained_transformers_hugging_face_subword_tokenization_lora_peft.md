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

### មេរៀនទី ១២.៤៖ ការប្រើប្រាស់ Pretrained Transformers ជាមួយ Hugging Face, Subword Tokenization និង LoRA / PEFT

*(Pretrained Transformers with Hugging Face, Subword Tokenization — BPE, WordPiece, SentencePiece, Decoding Strategies, and Parameter-Efficient Fine-Tuning — LoRA / QLoRA)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៣.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **PyTorch 2.x**, **Hugging Face (`transformers`, `tokenizers`, `peft`)**, **NumPy**

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **ពន្យល់ពីគោលការណ៍នៃ Subword Tokenization ទំនើប** (**BPE — Byte-Pair Encoding**, **WordPiece** និង **SentencePiece / Unigram**), តួនាទីនៃ **Special Tokens** (`[CLS]`, `[SEP]`, `<pad>`, `<eos>`, `<unk>`) និងមូលហេតុដែល Subword Tokenization ដោះស្រាយបញ្ហា **Out-of-Vocabulary (OOV)** និងពហុភាសា (រួមទាំងភាសាខ្មែរ)។
2. **ប្រើប្រាស់ប្រព័ន្ធអេកូឡូស៊ី Hugging Face (`AutoTokenizer`, `AutoModel`, `AutoModelForSequenceClassification`, `AutoModelForCausalLM`, `DataCollatorWithPadding`)** ដើម្បីផ្ទុក Pretrained Transformers, បំប្លែងអត្ថបទជា Batch Tensors និងធ្វើ Feature Extraction ឬ Fine-Tuning។
3. **ស្រាយបញ្ជាក់គណិតវិទ្យា និងវិស្វកម្មនៃ LoRA (Low-Rank Adaptation)** ($\mathbf{W} = \mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$, ការកំណត់ទម្ងន់ដំបូង $\mathbf{B} = \mathbf{0}$, ការរាប់ប៉ារ៉ាម៉ែត្រ និង **Zero Inference Latency Merging**) ព្រមទាំងគោលការណ៍នៃ **QLoRA (4-bit NF4)**។
4. **អនុវត្តយុទ្ធសាស្ត្រ Autoregressive Decoding** (**Greedy**, **Beam Search**, **Temperature**, **Top-$k$** និង **Top-$p$ / Nucleus Sampling**) និងសរសេរកូដ PyTorch ពីសូន្យសម្រាប់ **BPE Tokenizer**, **LoRA Linear Layer** និង **Top-$k$ / Top-$p$ Text Generation**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣.៥ ម៉ោង

នៅក្នុងមេរៀនទី ១២.២ និង ១២.៣ យើងបានកសាងស្ថាបត្យកម្ម Transformer ពីសូន្យ។ ប៉ុន្តែនៅក្នុងឧស្សាហកម្មពិតប្រាកដ ការហ្វឹកហាត់ម៉ូដែល Large Language Model (LLM) ពីសូន្យ (Pretraining) ត្រូវការទិន្នន័យរាប់លានលាន Tokens និង GPU Cluster រាប់ពាន់គ្រឿង។ ជំនួសឱ្យការហ្វឹកហាត់ពីសូន្យ វិស្វករ AI ទាញយក **Pretrained Foundation Models** ពី **Hugging Face Hub** មកប្រើប្រាស់ ឬធ្វើ **Fine-Tuning** លើទិន្នន័យជាក់លាក់របស់អង្គភាពដោយចំណាយធនធានតិចបំផុត។

---

### ២.១ Subword Tokenization៖ BPE, WordPiece និង SentencePiece

ម៉ូដែល Transformer មិនអានអក្សរដោយផ្ទាល់ទេ ពោលគឺវាអានលេខសន្ទស្សន៍ **Token IDs** ពីវចនានុក្រម ($\mathcal{V}$)។ វិធីកាត់ពាក្យចាស់ៗមានដែនកំណត់ធ្ងន់ធ្ងរ $2$៖
* **Word-Level Tokenization:** វចនានុក្រមធំហួសហេតុ ($> 500,000$ ពាក្យ) ហើយរាល់ពាក្យថ្មី ឬពាក្យសរសេរខុសបន្តិចបន្តួចក្លាយជា `<UNK>` (**Out-of-Vocabulary — OOV** បាត់បង់អត្ថន័យទាំងស្រុង!)។
* **Character-Level Tokenization:** គ្មាន OOV ទេ ប៉ុន្តែប្រយោគខ្លីមួយក្លាយជាលំដាប់វែងអន្លាយ (ធ្វើឱ្យ Self-Attention $O(T^2)$ យឺតខ្លាំង) ហើយតួអក្សរទោលគ្មានអត្ថន័យច្បាស់។

**ដំណោះស្រាយស្តង់ដារ៖ Subword Tokenization** — រក្សាពាក្យដែលប្រើញឹកញាប់ជា Token ទាំងមូល ប៉ុន្តែបំបែកពាក្យកម្រ ឬពាក្យផ្សំទៅជា **បំណែកពាក្យរង (Subwords)** ដែលមានន័យ (ឧ. `"unhappiness"` $\to$ `["un", "happi", "ness"]`)។

#### ក្បួនដោះស្រាយ Subword Tokenization ស្នូលទាំង ៣

| ក្បួនដោះស្រាយ | គោលការណ៍ដំណើរការ | ម៉ូដែលល្បីៗដែលប្រើ | លក្ខណៈសំខាន់ |
| :--- | :--- | :--- | :--- |
| **BPE (Byte-Pair Encoding)** *(Byte-Level BPE)* | ចាប់ផ្តើមពីតួអក្សរ/Bytes ទោល រួចច្របាច់បញ្ចូល (Merge) គូ Tokens ជាប់គ្នាដែល **លេចឡើងញឹកញាប់ជាងគេបំផុត** ម្តង $1$ គូ រហូតគ្រប់ទំហំ $\vert \mathcal{V} \vert$ | **GPT-2/3/4, Llama 3, Qwen, Mistral** | **គ្មាន `<UNK>` សោះ (0% OOV)** ព្រោះ Byte-Level BPE អាចតំណាងគ្រប់តួអក្សរ UTF-8 (រួមទាំងខ្មែរ Emoji និងកូដ) តាមរយៈ $256$ Bytes មូលដ្ឋាន! |
| **WordPiece** | ស្រដៀង BPE ប៉ុន្តែជ្រើសរើសច្របាច់គូ $(A, B)$ ដែលបង្កើន **Likelihood នៃភាសា** ខ្ពស់បំផុត៖ $\text{score}(A, B) = \frac{\text{freq}(AB)}{\text{freq}(A) \cdot \text{freq}(B)}$ | **BERT, DistilBERT, Electra** | ប្រើសញ្ញា `##` នៅពីមុខបំណែកពាក្យខាងក្រោយ (ឧ. `["play", "##ing"]`) |
| **SentencePiece (Unigram LM)** | ដំណើរការផ្ទាល់លើអត្ថបទឆៅ (ចាត់ទុកដកឃ្លាជាតួអក្សរពិសេស `▁`) និងប្រើ Unigram Probability ដើម្បីកាត់ពាក្យ | **Gemma, T5, XLNet, Llama 1/2** | **ល្អបំផុតសម្រាប់ភាសាដែលគ្មានដកឃ្លារវាងពាក្យ** ដូចជា **ភាសាខ្មែរ**, ជប៉ុន និងចិន! |

#### Special Tokens និង Attention Mask

* **Encoder Models (BERT):** ប្រើ `[CLS]` នៅខាងដើម (សម្រាប់ Classification Embedding), `[SEP]` ខណ្ឌចែកប្រយោគ និង `[PAD]` សម្រាប់បំពេញប្រវែង Batch។
* **Decoder Models (GPT / Llama / Gemma):** ប្រើ `<|begin_of_text|>` (BOS) និង `<|end_of_text|>` (EOS — ប្រាប់ម៉ូដែលឱ្យឈប់សរសេរ!)។
* **`attention_mask`៖** វ៉ិចទ័រ Binary (`1` = Real Token, `0` = Padding Token) ដែលប្រាប់ Self-Attention ឱ្យបំបាំងទីតាំង Padding (`0`) ចោល។

---

### ២.២ ប្រព័ន្ធអេកូឡូស៊ី Hugging Face (`transformers`)

បណ្ណាល័យ `transformers` ផ្តល់ API ឯកភាពគ្នាសម្រាប់ម៉ូដែលរាប់សែននៅលើ Hugging Face Hub៖

1. **`AutoTokenizer.from_pretrained(model_id)`៖** ផ្ទុក Tokenizer និង Merge Rules ត្រឹមត្រូវតាមម៉ូដែលដោយស្វ័យប្រវត្តិ ហើយបម្លែងអត្ថបទទៅជា `{"input_ids": ..., "attention_mask": ...}`។
2. **Model AutoClasses (Task-Specific Heads)៖**
   * `AutoModel`៖ ត្រឡប់ Hidden States ឆៅ (`last_hidden_state` ទំហំ `(B, T, d_model)` — ប្រើសម្រាប់ទាញយក **Text Embeddings** ក្នុង RAG)។
   * `AutoModelForSequenceClassification`៖ បន្ថែម Classification Head នៅលើកំពូល (Sentiment Analysis, Intent Routing)។
   * `AutoModelForTokenClassification`៖ ទស្សន៍ទាយស្លាកតាម Token នីមួយៗ (Named Entity Recognition — NER)។
   * `AutoModelForCausalLM`៖ បន្ថែម LM Head នៅលើកំពូលសម្រាប់ **Generative Text / Chatbots** (`.generate()`)។
3. **`DataCollatorWithPadding(tokenizer)`៖** ធ្វើ **Dynamic Padding** នៅពេលបង្កើត Batch (បំពេញ `<pad>` ត្រឹមប្រវែងប្រយោគវែងបំផុតក្នុង Batch នីមួយៗ មិនមែន `max_length=512` ថេរទេ $\implies$ លឿនជាងមុន $2\times$–$4\times$!)។

---

### ២.៣ Parameter-Efficient Fine-Tuning (PEFT): LoRA និង QLoRA

នៅពេល Fine-Tune ម៉ូដែល LLM ទំហំ $8\text{ Billion}$ Parameters ដោយវិធី **Full Fine-Tuning** (ជាមួយ `FP32` AdamW) យើងត្រូវការ GPU VRAM ប្រហែល **$120\text{ GB}$+** (ត្រូវការ GPU A100 $80\text{GB}$ ចំនួន $2$ គ្រឿង!) ហើយរាល់ភារកិច្ចថ្មីត្រូវរក្សាទុកឯកសារម៉ូដែលថ្មីទំហំ $16\text{ GB}$–$32\text{ GB}$។

#### ១. LoRA — Low-Rank Adaptation (Hu et al., 2021)

ដោយផ្អែកលើទ្រឹស្ដី **SVD / Low-Rank Matrix Factorization** (ជំពូកទី ១ មេរៀនទី ១.៤), **LoRA** សន្មតថាការផ្លាស់ប្តូរទម្ងន់ $\Delta \mathbf{W}$ នៅពេលសម្របម៉ូដែលទៅកាន់ភារកិច្ចថ្មី មាន **Intrinsic Rank ទាបខ្លាំង ($r \ll d$)**៖

```
         Input x (d_in)
           /         \
  [Frozen W_0]     [LoRA A: (r x d_in)]  <-- Trainable (r = 8 or 16)
   (d_out x d_in)         │
          │        [LoRA B: (d_out x r)] <-- Trainable (Initialized to 0!)
          │               │ (x alpha / r)
          └───► ( + ) ◄───┘
                  ▼
              Output h (d_out)
```

1. **កកទម្ងន់ដើមទាំងស្រុង (Freeze $\mathbf{W}_0$):** ម៉ាទ្រីសទម្ងន់ Pretrained $\mathbf{W}_0 \in \mathbb{R}^{d_{\text{out}} \times d_{\text{in}}}$ ត្រូវបានចាក់សោ (`requires_grad = False`)។
2. **បន្ថែមផ្លូវរងរ៉ង់ទាប $\Delta \mathbf{W} = \frac{\alpha}{r} \mathbf{B}\mathbf{A}$៖**
   $$\mathbf{h} = \mathbf{W}_0 \mathbf{x} + \frac{\alpha}{r} \mathbf{B}(\mathbf{A}\mathbf{x})$$
   ដែល $\mathbf{A} \in \mathbb{R}^{r \times d_{\text{in}}}$, $\mathbf{B} \in \mathbb{R}^{d_{\text{out}} \times r}$ ($r \in \{4, 8, 16, 32\}$) និង $\alpha$ (`lora_alpha`) ជា Scaling Hyperparameter។
3. **ការកំណត់ទម្ងន់ដំបូងដ៏សំខាន់បំផុត ($\mathbf{B} = \mathbf{0}, \; \mathbf{A} \sim \mathcal{N}(0, \sigma^2)$)៖**
   នៅជំហាន $t = 0$, $\mathbf{B}\mathbf{A} = \mathbf{0} \implies \mathbf{W}_0 + \Delta\mathbf{W} = \mathbf{W}_0$! នេះធានាថានៅពេលចាប់ផ្តើម Fine-Tuning ម៉ូដែលមានឥរិយាបថ **ដូច Pretrained Model ដើម $100\%$** ដោយមិនបំផ្លាញចំណេះដឹងចាស់ឡើយ!
4. **ការរាប់ប៉ារ៉ាម៉ែត្រ និង Zero Inference Latency Merging៖**
   * ចំនួនប៉ារ៉ាម៉ែត្រដែលហ្វឹកហាត់ថយពី $d_{\text{out}} \cdot d_{\text{in}}$ មកត្រឹម $r(d_{\text{in}} + d_{\text{out}})$ (**សន្សំបាន $> 99\%$ នៃ Trainable Parameters និង Optimizer VRAM!**)។
   * ពេលហ្វឹកហាត់ចប់ យើងអាចបូកបញ្ចូលទម្ងន់ $\mathbf{W}_{\text{merged}} = \mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$ ដោយផ្ទាល់ (`model.merge_and_unload()`) ធ្វើឱ្យ **គ្មាន Latency បន្ថែមសូម្បី $0\text{ ms}$ ពេល Inference**!

#### ២. QLoRA (Quantized LoRA — Dettmers et al., 2023)

**QLoRA** ផ្ទុកម៉ាទ្រីសទម្ងន់កក $\mathbf{W}_0$ ជាទម្រង់ **4-bit NormalFloat (`NF4`)** (សន្សំ VRAM នៃ $\mathbf{W}_0$ បាន $4\times$ ពី $16\text{ GB}$ មកត្រឹម $4\text{ GB}$!) រួមជាមួយ **Double Quantization** និង **Paged Optimizers** ហើយហ្វឹកហាត់ LoRA Adapters ($\mathbf{A}, \mathbf{B}$) ជា `BF16` — អនុញ្ញាតឱ្យ Fine-Tune ម៉ូដែល **Llama 8B ឬ 70B នៅលើ GPU តែ $1$ គ្រឿងបាន!**

---

### ២.៤ យុទ្ធសាស្ត្រ Decoding ក្នុង Autoregressive LLMs

នៅរាល់ជំហានបង្កើតពាក្យបន្ទាប់ ម៉ូដែល LLM បញ្ចេញ Logits $\mathbf{z} \in \mathbb{R}^{\vert \mathcal{V} \vert}$។ របៀបជ្រើសរើស Token បន្ទាប់កំណត់គុណភាពអត្ថបទ៖

| យុទ្ធសាស្ត្រ Decoding | យន្តការដំណើរការ | ពេលណាគួរប្រើ? |
| :--- | :--- | :--- |
| **Greedy Decoding** | ជ្រើសរើស $w_t = \arg\max_w P(w \mid w_{<t})$ ជានិច្ច ($T \to 0$) | សរសេរកូដ, គណិតវិទ្យា, JSON Extraction (ត្រូវការភាពប្រាកដប្រជា $100\%$) |
| **Beam Search** | រក្សាទុកប្រយោគកំពូលទាំង $B$ (`num_beams=4`) ដែលមានផលបូក Log-Prob ខ្ពស់បំផុត (ប្រើ `heapq`) | Machine Translation, Speech-to-Text (Whisper), Summarization |
| **Top-$k$ Sampling** | កាត់យកតែពាក្យកំពូលទាំង $k$ (ឧ. $k = 40$) រួចធ្វើ Renormalize Softmax និងទាញសំណាកចៃដន្យ | ការសន្ទនាទូទៅ (ការពារពាក្យមិនសមហេតុផលនៅកន្ទុយវែង) |
| **Top-$p$ (Nucleus Sampling)** | ជ្រើសរើសសំណុំពាក្យតូចបំផុត $\mathcal{V}_p$ ដែលផលបូកប្រូបាប៊ីលីតេ $\sum_{w \in \mathcal{V}_p} P(w) \ge p$ (ឧ. $p = 0.90$) | **ស្តង់ដារ Chatbots & Creative Writing** (សម្របចំនួនជម្រើសតាមភាពច្បាស់លាស់នៃបរិបទ!) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២.៥ ម៉ោង

### ៣.១ ការសរសេរ Byte-Pair Encoding (BPE) Tokenizer ពីសូន្យក្នុង Python

កូដខាងក្រោមអនុវត្តក្បួនដោះស្រាយ **BPE Training & Encoding** ពីសូន្យ ដើម្បីបង្ហាញពីរបៀបដែល Tokenizer រៀនច្របាច់គូតួអក្សរដែលញឹកញាប់ជាងគេបង្កើតជា Subwords៖

```python
from collections import Counter

class MiniBPETokenizer:
    """Byte-Pair Encoding (BPE) Subword Tokenizer សរសេរពីសូន្យ។"""

    def __init__(self) -> None:
        self.merges: dict[tuple[str, str], str] = {}
        self.vocab: dict[str, int] = {"<pad>": 0, "<unk>": 1, "<eos>": 2}

    def train(self, corpus: list[str], num_merges: int = 8) -> None:
        # បំបែកពាក្យនីមួយៗជាបញ្ជីតួអក្សរ + សញ្ញាបញ្ចប់ពាក្យ '</w>'
        word_freqs: Counter[tuple[str, ...]] = Counter()
        for sentence in corpus:
            for word in sentence.lower().split():
                chars = tuple(list(word) + ["</w>"])
                word_freqs[chars] += 1
                for ch in chars:
                    if ch not in self.vocab:
                        self.vocab[ch] = len(self.vocab)

        for _ in range(num_merges):
            # ១. រាប់ប្រេកង់នៃគ្រប់គូ Tokens ដែលនៅជាប់គ្នា
            pair_freqs: Counter[tuple[str, str]] = Counter()
            for word_syms, freq in word_freqs.items():
                for i in range(len(word_syms) - 1):
                    pair_freqs[(word_syms[i], word_syms[i + 1])] += freq

            if not pair_freqs:
                break
            # ២. ជ្រើសរើសគូដែលញឹកញាប់បំផុត រួចច្របាច់បញ្ចូលជា Token ថ្មី!
            best_pair = max(pair_freqs, key=pair_freqs.get)
            merged_token = "".join(best_pair)
            self.merges[best_pair] = merged_token
            if merged_token not in self.vocab:
                self.vocab[merged_token] = len(self.vocab)

            # ៣. ធ្វើបច្ចុប្បន្នភាពវចនានុក្រមពាក្យ
            new_word_freqs: Counter[tuple[str, ...]] = Counter()
            for word_syms, freq in word_freqs.items():
                new_syms: list[str] = []
                i = 0
                while i < len(word_syms):
                    if i < len(word_syms) - 1 and (word_syms[i], word_syms[i + 1]) == best_pair:
                        new_syms.append(merged_token)
                        i += 2
                    else:
                        new_syms.append(word_syms[i])
                        i += 1
                new_word_freqs[tuple(new_syms)] = freq
            word_freqs = new_word_freqs

    def tokenize(self, text: str) -> list[str]:
        tokens: list[str] = []
        for word in text.lower().split():
            syms = list(word) + ["</w>"]
            for pair, merged in self.merges.items():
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
            tokens.extend(syms)
        return tokens

    def encode(self, text: str) -> list[int]:
        unk_id = self.vocab["<unk>"]
        return [self.vocab.get(tok, unk_id) for tok in self.tokenize(text)]

corpus = [
    "low low low low low",
    "lower lower newest newest newest",
    "widest widest widest",
]
bpe = MiniBPETokenizer()
bpe.train(corpus, num_merges=8)

test_phrase = "lowest newer"
print("=== ១. From-Scratch BPE Subword Tokenizer ===")
print(f"Learned Merges : {list(bpe.merges.values())}")
print(f"Input Text     : '{test_phrase}'")
print(f"Subword Tokens : {bpe.tokenize(test_phrase)}")
print(f"Encoded IDs    : {bpe.encode(test_phrase)}")
```

---

### ៣.២ ការសរសេរ `LoRALinear` ពីសូន្យក្នុង PyTorch (Parameter Savings & Zero-Latency Weight Merging)

```python
import math
import torch
import torch.nn as nn
import torch.nn.functional as F

class LoRALinear(nn.Module):
    """ស្រទាប់ LoRA (Low-Rank Adaptation) រុំព័ទ្ធ nn.Linear ដែលកកទម្ងន់ដើម W_0។"""

    def __init__(self, base_linear: nn.Linear, rank: int = 8, lora_alpha: float = 16.0, dropout: float = 0.05) -> None:
        super().__init__()
        self.base = base_linear
        # ១. កកទម្ងន់ Pretrained ដើមទាំងស្រុង (requires_grad = False)
        for p in self.base.parameters():
            p.requires_grad = False

        in_features = base_linear.in_features
        out_features = base_linear.out_features
        self.rank = rank
        self.scaling = lora_alpha / rank
        self.lora_drop = nn.Dropout(dropout)

        # ២. បង្កើត Low-Rank Matrices A (r x d_in) និង B (d_out x r)
        self.lora_A = nn.Parameter(torch.empty(rank, in_features))
        self.lora_B = nn.Parameter(torch.zeros(out_features, rank))  # B = 0 ដើម្បីឱ្យ Delta_W = 0 នៅ t=0!
        nn.init.kaiming_uniform_(self.lora_A, a=math.sqrt(5))

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        base_out = self.base(x)
        lora_out = F.linear(F.linear(self.lora_drop(x), self.lora_A), self.lora_B) * self.scaling
        return base_out + lora_out

    @torch.no_grad()
    def merge_weights(self) -> nn.Linear:
        """បូកបញ្ចូល (alpha/r) * B @ A ទៅក្នុង W_0 ដើម្បីទទួលបាន Zero Inference Latency!"""
        delta_w = (self.lora_B @ self.lora_A) * self.scaling
        self.base.weight.add_(delta_w)
        return self.base

torch.manual_seed(42)
pretrained_proj = nn.Linear(1024, 1024, bias=False)
x_test = torch.randn(4, 16, 1024)

with torch.no_grad():
    out_before_lora = pretrained_proj(x_test)

# ភ្ជាប់ LoRA (rank=8, alpha=16)
lora_layer = LoRALinear(pretrained_proj, rank=8, lora_alpha=16.0, dropout=0.0)
lora_layer.eval()

with torch.no_grad():
    out_at_init = lora_layer(x_test)

total_p = sum(p.numel() for p in lora_layer.parameters())
trainable_p = sum(p.numel() for p in lora_layer.parameters() if p.requires_grad)

print("=== ២. From-Scratch PyTorch LoRA Layer Verification ===")
print(f"Total Params: {total_p:,} | Trainable LoRA Params: {trainable_p:,} ({trainable_p/total_p*100:.2f}% — Saved {(1-trainable_p/total_p)*100:.2f}%!)")
print(f"Output at t=0 matches Pretrained W_0 (B=0 check): {torch.allclose(out_before_lora, out_at_init, atol=1e-6)}")

# ក្លែងធ្វើការហ្វឹកហាត់ ១ ជំហាន រួចផ្ទៀងផ្ទាត់ថា Merge Weights ផ្តល់លទ្ធផលដូច LoRA បេះបិទ!
loss = lora_layer(x_test).pow(2).mean()
loss.backward()
with torch.no_grad():
    lora_layer.lora_B.sub_(0.1 * lora_layer.lora_B.grad)
    out_unmerged = lora_layer(x_test)
    merged_linear = lora_layer.merge_weights()
    out_merged = merged_linear(x_test)

print(f"Merged nn.Linear matches Unmerged LoRA (Zero Latency): {torch.allclose(out_unmerged, out_merged, atol=1e-5)}")
```

---

### ៣.៣ Top-$k$ & Top-$p$ (Nucleus) Sampling ពីសូន្យ និងស្តង់ដារ Hugging Face `peft` Workflow

```python
import torch
import torch.nn.functional as F

def sample_next_token(
    logits: torch.Tensor,
    temperature: float = 0.8,
    top_k: int = 0,
    top_p: float = 1.0,
) -> int:
    """ជ្រើសរើស Token បន្ទាប់ដោយប្រើ Temperature + Top-k + Top-p (Nucleus Sampling)។"""
    if temperature <= 0.0:
        return int(logits.argmax(dim=-1).item())

    scaled_logits = logits / temperature

    # ១. Top-k Filtering: រក្សាតែ k ពាក្យខ្ពស់បំផុត ហើយបំបាំងពាក្យផ្សេងទៀតដោយ -inf
    if top_k > 0:
        k = min(top_k, scaled_logits.size(-1))
        kth_val = torch.topk(scaled_logits, k).values[-1]
        scaled_logits = scaled_logits.masked_fill(scaled_logits < kth_val, float("-inf"))

    # ២. Top-p (Nucleus) Filtering: រក្សាសំណុំពាក្យតូចបំផុតដែលផលបូកប្រូបាប៊ីលីតេ >= top_p
    if 0.0 < top_p < 1.0:
        sorted_logits, sorted_indices = torch.sort(scaled_logits, descending=True)
        sorted_probs = F.softmax(sorted_logits, dim=-1)
        cumulative_probs = torch.cumsum(sorted_probs, dim=-1)

        # លុប Tokens ដែលធ្វើឱ្យផលបូកបង្គរលើស top_p (រំកិលស្តាំ 1 ខ្ទង់ដើម្បីរក្សា Token ដំបូងដែលឆ្លង top_p!)
        sorted_remove_mask = cumulative_probs > top_p
        sorted_remove_mask[1:] = sorted_remove_mask[:-1].clone()
        sorted_remove_mask[0] = False

        indices_to_remove = sorted_indices[sorted_remove_mask]
        scaled_logits = scaled_logits.scatter(0, indices_to_remove, float("-inf"))

    probs = F.softmax(scaled_logits, dim=-1)
    return int(torch.multinomial(probs, num_samples=1).item())

torch.manual_seed(42)
vocab = ["AI", "Models", "Learn", "Fast", "Banana", "Pizza", "Cloud", "Robot"]
raw_logits = torch.tensor([3.2, 2.8, 2.1, 1.4, -1.0, -1.5, 0.5, 0.2])

sampled_tokens = [vocab[sample_next_token(raw_logits, temperature=0.8, top_k=4, top_p=0.90)] for _ in range(8)]
print("=== ៣. Temperature + Top-k + Top-p (Nucleus) Sampling ===")
print(f"Greedy Token (T=0) : '{vocab[sample_next_token(raw_logits, temperature=0.0)]}'")
print(f"8 Nucleus Samples  : {sampled_tokens}")
```

*គំរូកូដស្តង់ដារឧស្សាហកម្មសម្រាប់ប្រើ `transformers` + `peft` ជាមួយ Pretrained Models ពិតប្រាកដ (`pip install transformers peft`)៖*

```python
# គំរូស្តង់ដារ Production Hugging Face + PEFT LoRA:
# from transformers import AutoTokenizer, AutoModelForSequenceClassification, DataCollatorWithPadding
# from peft import LoraConfig, TaskType, get_peft_model
#
# model_id = "distilbert-base-multilingual-cased"
# tokenizer = AutoTokenizer.from_pretrained(model_id)
# base_model = AutoModelForSequenceClassification.from_pretrained(model_id, num_labels=3)
#
# lora_config = LoraConfig(
#     task_type=TaskType.SEQ_CLS,
#     r=8,
#     lora_alpha=16,
#     lora_dropout=0.1,
#     target_modules=["q_lin", "v_lin"],  # ចំពោះ Llama/Qwen ប្រើ ["q_proj", "k_proj", "v_proj", "o_proj"]
# )
# peft_model = get_peft_model(base_model, lora_config)
# peft_model.print_trainable_parameters()  # บង្ហាញថាហ្វឹកហាត់ត្រឹម ~1% នៃប៉ារ៉ាម៉ែត្រសរុប!
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **Subword Tokenization** (**BPE**, **WordPiece**, **SentencePiece**) ដោះស្រាយបញ្ហា OOV និងរក្សាប្រវែងលំដាប់ឱ្យសមស្រប (ដោយ **SentencePiece** ល្អបំផុតសម្រាប់ភាសាគ្មានដកឃ្លាដូចភាសាខ្មែរ និង **Byte-Level BPE** គ្មាន OOV ១០០%)។
* **Hugging Face `transformers`** ផ្តល់ `AutoTokenizer`, Task-Specific `AutoModelFor...` និង `DataCollatorWithPadding` សម្រាប់ Dynamic Batch Padding។
* **LoRA** បង្កកទម្ងន់ $\mathbf{W}_0$ ហើយហ្វឹកហាត់តែ Low-Rank Matrices $\mathbf{A}, \mathbf{B}$ ($\mathbf{B} = \mathbf{0}$ នៅ $t=0$) ដែលសន្សំ Trainable Parameters និង VRAM បានជាង $99\%$ ហើយអាចបូកបញ្ចូលវិញ (`merge_and_unload()`) ដើម្បីទទួលបាន **Zero Inference Latency**។
* **Decoding Strategies:** ប្រើ **Greedy / Low Temperature** សម្រាប់កូដ និងទិន្នន័យរចនាសម្ព័ន្ធ, **Beam Search** សម្រាប់បកប្រែ និង **Top-$k$ / Top-$p$ (Nucleus Sampling)** សម្រាប់ការសន្ទនាចម្រុះ។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ប្រៀបធៀប **Byte-Level BPE**, **WordPiece** និង **SentencePiece**។ ហេតុអ្វីបានជា **SentencePiece** មានប្រសិទ្ធភាពខ្ពស់សម្រាប់អត្ថបទ **ភាសាខ្មែរ** ដែលសរសេរជាប់គ្នាដោយគ្មានដកឃ្លារវាងពាក្យ?
2. ស្រទាប់ Linear មួយក្នុងម៉ូដែល LLM មានទំហំ $\mathbf{W}_0 \in \mathbb{R}^{4096 \times 4096}$។ ប្រសិនបើយើងប្រើ **LoRA** ជាមួយរ៉ង់ $r = 16$៖
   * ក) គណនាដោយដៃនូវចំនួនប៉ារ៉ាម៉ែត្ររបស់ $\mathbf{A}$ និង $\mathbf{B}$ សរុប ហើយប្រៀបធៀបជាមួយ $\mathbf{W}_0$។
   * ខ) ហេតុអ្វីបានជាក្នុង LoRA គេកំណត់ $\mathbf{B} = \mathbf{0}$ និង $\mathbf{A} \sim \mathcal{N}(0, \sigma^2)$ នៅពេលចាប់ផ្តើម ជំនួសឱ្យការកំណត់ទាំង $\mathbf{A} = \mathbf{0}$ និង $\mathbf{B} = \mathbf{0}$?
3. ពន្យល់ពីមូលហេតុដែលបច្ចេកទេស **LoRA** មាន **Zero Additional Inference Latency** នៅពេលដាក់ឱ្យដំណើរការក្នុង Production ធៀបនឹង Adapters បុរាណដែលបន្ថែមស្រទាប់ Sequential ថ្មី។
4. ពន្យល់ពីភាពខុសគ្នារវាង **Top-$k$ Sampling** និង **Top-$p$ (Nucleus) Sampling**។ តើមួយណាអាចសម្របចំនួនពាក្យជម្រើសដោយស្វ័យប្រវត្តិនៅពេលម៉ូដែលមានទំនុកចិត្តខ្ពស់ ធៀបនឹងពេលម៉ូដែលមានជម្រើសច្រើន?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`ValueError: Asking to pad but the tokenizer does not have a padding token` ក្នុង Causal LM!)៖** និស្សិតម្នាក់ប្រើ `AutoTokenizer` សម្រាប់ម៉ូដែល Decoder-Only (ដូចជា GPT-2 ឬ Llama) រួចហៅ `tokenizer(["Hello world", "Hi"], padding=True, return_tensors="pt")` ហើយកម្មវិធីលោត `ValueError`!

* **សំណួរ៖** ហេតុអ្វីបានជា BERT/RoBERTa មាន `[PAD]` Token ស្រាប់ ប៉ុន្តែ GPT/Llama ជារឿយៗគ្មាន `pad_token` ជាលំនាំដើម? តើត្រូវកំណត់ `tokenizer.pad_token` យ៉ាងដូចម្តេច និងត្រូវកំណត់ `padding_side` ទៅខាងណា (`"left"` ឬ `"right"`) សម្រាប់ Batch Generation?

**ករណីទី ២ (LoRA Loss ផ្ទុះខ្ពស់ភ្លាមៗនៅជំហានទី ១ ដោយសារ Random Initialization លើទាំង `lora_A` និង `lora_B`!)៖** វិស្វករម្នាក់សរសេរ Custom LoRA Layer ដោយកំណត់ `nn.init.normal_(self.lora_A)` **និង** `nn.init.normal_(self.lora_B)` (មិនដាក់ `lora_B = 0`) ធ្វើឱ្យនៅជំហានដំបូងនៃ Fine-Tuning ម៉ូដែលបញ្ចេញចម្លើយរវើរវាយ (`Loss = 9.5`) និងបំផ្លាញគុណភាព Pretrained Model!

* **សំណួរ៖** ពន្យល់ពីមូលហេតុគណិតវិទ្យាដែលការដាក់ `lora_B != 0` នៅ $t = 0$ បំផ្លាញទិន្នផលដំបូងនៃ Pretrained Model និងវិធីកែសម្រួលត្រឹមត្រូវ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (អនុវត្ត `apply_lora_to_linear_layers` ដោយស្វ័យប្រវត្តិលើ Multi-Layer MLP/Transformer!)៖**
   * សរសេរអនុគមន៍ `inject_lora(model: nn.Module, target_names: list[str], rank: int = 4, alpha: float = 8.0) -> nn.Module` ដែលដើរត្រួតពិនិត្យគ្រប់ស្រទាប់ក្នុង `model` ហើយជំនួសស្រទាប់ `nn.Linear` ណាដែលឈ្មោះមានពាក្យក្នុង `target_names` (ឧ. `["w_q", "w_v"]`) ដោយ `LoRALinear` (ពីផ្នែក ៣.២) ខណៈកកប៉ារ៉ាម៉ែត្រផ្សេងទៀតទាំងអស់!
   * សាកល្បងលើបណ្តាញ Transformer Block ដែលមាន `w_q, w_k, w_v, w_o` ហើយបោះពុម្ពភាគរយនៃ Trainable Parameters មុន និងក្រោយ Inject LoRA។
2. **លំហាត់ទី ២ (ប្រៀបធៀប Top-$p$ Nucleus Sampling នៅកម្រិត `top_p = 0.50` vs `0.95`)៖**
   * ប្រើអនុគមន៍ `sample_next_token` ពីផ្នែក ៣.៣ ជាមួយ `raw_logits = torch.tensor([3.0, 2.5, 0.5, 0.2, -1.0, -2.0])` ($6$ ពាក្យ)។
   * ទាញសំណាកចំនួន $1,000$ ដងសម្រាប់ `top_p = 0.50` និង $1,000$ ដងសម្រាប់ `top_p = 0.95` រួចរាប់ចំនួនពាក្យប្លែកៗ (`len(set(samples))`) ដែលត្រូវបានជ្រើសរើសក្នុងករណីនីមួយៗ ដើម្បីផ្ទៀងផ្ទាត់ឥទ្ធិពលនៃ `top_p` លើភាពចម្រុះនៃអត្ថបទ!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Byte-Level BPE** ធ្វើការលើកម្រិត Bytes (គ្មាន OOV ១០០%), **WordPiece** ជ្រើសរើស Merges តាម Likelihood Ratio និង **SentencePiece** ដំណើរការលើអត្ថបទឆៅដោយចាត់ទុកដកឃ្លាជាតួអក្សរ `▁` ដោយមិនពឹងផ្អែកលើការកាត់ពាក្យតាមដកឃ្លា (Whitespace Pre-tokenization) ឡើយ។ ដោយសារ **ភាសាខ្មែរ** សរសេរពាក្យជាប់គ្នាឥតដកឃ្លា SentencePiece អាចរៀនកាត់ពាក្យ និងកន្សោមពាក្យខ្មែរបានដោយស្វ័យប្រវត្តិយ៉ាងសុក្រឹត។
2. ការគណនា LoRA ($\mathbf{W}_0 \in \mathbb{R}^{4096 \times 4096}, r = 16$)៖
   * **ក)** $\mathbf{A} \in \mathbb{R}^{16 \times 4096}$ និង $\mathbf{B} \in \mathbb{R}^{4096 \times 16} \implies \text{Params}_{\text{LoRA}} = 2 \times 16 \times 4096 = \mathbf{131,072}$ ប៉ារ៉ាម៉ែត្រ ធៀបនឹង $\mathbf{W}_0$ ដែលមាន $4096^2 = 16,777,216$ (ប្រើត្រឹម **$0.78\%$** — សន្សំបាន **$99.22\%$**!)។
   * **ខ)** ប្រសិនបើកំណត់ទាំង $\mathbf{A} = \mathbf{0}$ និង $\mathbf{B} = \mathbf{0}$ នោះក្រាដ្យង់ធៀបនឹងទាំង $\mathbf{A}$ និង $\mathbf{B}$ នឹងស្មើ $\mathbf{0}$ ទាំងអស់ (**Saddle Point / Symmetry Lock** — មិនអាចរៀនបានឡើយ!)។ ការកំណត់ $\mathbf{B} = \mathbf{0}$ និង $\mathbf{A} \sim \mathcal{N}(0, \sigma^2)$ ធានាថា $\mathbf{B}\mathbf{A} = \mathbf{0}$ នៅ $t = 0$ ផង និងធានាថា $\frac{\partial \mathcal{L}}{\partial \mathbf{B}} \propto \mathbf{A}\mathbf{x} \neq \mathbf{0}$ ដើម្បីចាប់ផ្តើមរៀនភ្លាមៗនៅជំហានទី $1$ ផង!
3. ដោយសារ LoRA គឺជាបន្សំលីនែអ៊ែរ $\mathbf{W}_0 \mathbf{x} + \frac{\alpha}{r}\mathbf{B}\mathbf{A}\mathbf{x} = \left(\mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}\right)\mathbf{x}$ ក្រោយពេលហ្វឹកហាត់ចប់ យើងអាចគណនាម៉ាទ្រីសតែមួយ $\mathbf{W}_{\text{merged}} = \mathbf{W}_0 + \frac{\alpha}{r}\mathbf{B}\mathbf{A}$ ម្តងគត់ (`merge_and_unload()`) ដូច្នេះពេល Inference វាដំណើរការជា `nn.Linear` ធម្មតាដោយគ្មានស្រទាប់បន្ថែម ($0\text{ ms}$ Overhead)។
4. **Top-$k$** កាត់ចំនួនពាក្យថេរ $k$ គ្រប់ជំហាន (ទោះម៉ូដែលប្រាកដ $99\%$ លើពាក្យទី $1$ ក៏នៅតែរក្សាពាក្យមិនសមហេតុផល $k-1$ ផ្សេងទៀត)។ ចំណែក **Top-$p$ (Nucleus Sampling)** ជ្រើសរើសចំនួនពាក្យថាមវន្តតាមប្រូបាប៊ីលីតេបង្គរ $\ge p$៖ ពេលម៉ូដែលប្រាកដចិត្ត វារើសតែ $1$–$2$ ពាក្យ; ពេលមានជម្រើសច្រើន វាបើកទូលាយដល់ $10$–$30$ ពាក្យ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Causal LM `pad_token` & `padding_side`)៖** ម៉ូដែល Causal LM (GPT/Llama) ត្រូវបាន Pretrain ដោយប្រើការតភ្ជាប់ឯកសារបន្តបន្ទាប់គ្នា (Packing) ដោយគ្មាន Padding ទើបគ្មាន `pad_token` ជាលំនាំដើម។
   * **កូដកែសម្រួល៖**
     ```python
     tokenizer.pad_token = tokenizer.eos_token
     tokenizer.padding_side = "left"  # ត្រូវប្រើ Left-Padding សម្រាប់ Decoder Batch Generation ដើម្បីឱ្យ Token ចុងក្រោយស្ថិតនៅជួរឈរចុងក្រោយដូចគ្នា!
     ```
2. **ករណីទី ២ (`lora_B` Random Init Bug)៖** នៅពេលទាំង $\mathbf{A}$ និង $\mathbf{B}$ មានតម្លៃចៃដន្យមិនសូន្យ ផលគុណ $\frac{\alpha}{r}\mathbf{B}\mathbf{A}\mathbf{x}$ បូកសំឡេងរំខានចៃដន្យធំទៅលើ $\mathbf{W}_0\mathbf{x}$ តាំងពីជំហានទី $0$ ធ្វើឱ្យទិន្នផល Pretrained Model ខូចខ្ទេច! **កូដកែសម្រួល៖** ត្រូវកំណត់ `self.lora_B = nn.Parameter(torch.zeros(out_features, rank))` ជានិច្ច។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
from collections import Counter
import torch
import torch.nn as nn

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Automatic LoRA Injection លើ Target Linear Layers ---
def inject_lora(model: nn.Module, target_names: list[str], rank: int = 4, alpha: float = 8.0) -> nn.Module:
    # ១. កកប៉ារ៉ាម៉ែត្រទាំងអស់នៃម៉ូដែលជាមុនសិន
    for p in model.parameters():
        p.requires_grad = False

    # ២. ស្វែងរក និងជំនួស nn.Linear ដែលត្រូវនឹង target_names ដោយ LoRALinear
    for name, module in list(model.named_modules()):
        if isinstance(module, nn.Linear) and any(t in name for t in target_names):
            parts = name.split(".")
            parent = model
            for part in parts[:-1]:
                parent = getattr(parent, part)
            setattr(parent, parts[-1], LoRALinear(module, rank=rank, lora_alpha=alpha))
    return model

class ToyAttentionBlock(nn.Module):
    def __init__(self, d_model: int = 256) -> None:
        super().__init__()
        self.w_q = nn.Linear(d_model, d_model, bias=False)
        self.w_k = nn.Linear(d_model, d_model, bias=False)
        self.w_v = nn.Linear(d_model, d_model, bias=False)
        self.w_o = nn.Linear(d_model, d_model, bias=False)

block = ToyAttentionBlock(d_model=256)
before_trainable = sum(p.numel() for p in block.parameters() if p.requires_grad)
inject_lora(block, target_names=["w_q", "w_v"], rank=4, alpha=8.0)
after_total = sum(p.numel() for p in block.parameters())
after_trainable = sum(p.numel() for p in block.parameters() if p.requires_grad)

print("=== Lab 1: Automatic LoRA Injection on w_q & w_v ===")
print(f"Before LoRA -> Trainable: {before_trainable:,} (100.0%)")
print(f"After  LoRA -> Trainable: {after_trainable:,} / {after_total:,} ({after_trainable/after_total*100:.2f}%)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Top-p (Nucleus Sampling) Diversity Experiment ---
torch.manual_seed(42)
vocab_6 = ["Code", "Data", "Math", "Tree", "Star", "Fish"]
logits_6 = torch.tensor([3.0, 2.5, 0.5, 0.2, -1.0, -2.0])

print("=== Lab 2: Top-p (Nucleus Sampling) Diversity (1,000 Samples) ===")
for p_val in [0.50, 0.95]:
    samples = [vocab_6[sample_next_token(logits_6, temperature=1.0, top_k=0, top_p=p_val)] for _ in range(1_000)]
    counts = Counter(samples)
    print(f"  top_p={p_val:.2f} -> Unique Tokens Sampled: {len(counts)}/6 | Distribution: {dict(counts.most_common())}")
```