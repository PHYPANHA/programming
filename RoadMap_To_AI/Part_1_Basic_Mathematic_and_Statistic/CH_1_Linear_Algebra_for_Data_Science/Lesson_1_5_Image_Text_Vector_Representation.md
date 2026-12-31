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

# ផ្នែកទី ១៖ គ្រឹះគណិតវិទ្យា និងស្ថិតិសម្រាប់ AI (១០០ ម៉ោង)
## ជំពូកទី ១៖ ពិជគណិតលីនែអ៊ែរសម្រាប់វិទ្យាសាស្ត្រទិន្នន័យ (៣៥ ម៉ោង)

### មេរៀនទី ១.៥៖ ការអនុវត្តជាក់ស្តែង៖ ការតំណាងទិន្នន័យរូបភាព និងអត្ថបទជាវ៉ិចទ័រក្នុងកុំព្យូទ័រ
*(Practical Application: Representing Image and Text Data as Vectors in Computers)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ២ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, Scikit-Learn, PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **បំប្លែងទិន្នន័យរូបភាព (Grayscale និង RGB)** ទៅជាម៉ាទ្រីស តង់ស័រ និងវ៉ិចទ័រ ព្រមទាំងអនុវត្តការធ្វើណម៉ាល់ (**Normalization**), ការប្តូរពណ៌ដោយផលគុណស្កាលែ និងការរៀបចំទ្រង់ទ្រាយទិន្នន័យ (`HWC` ធៀបនឹង `CHW`) សម្រាប់បណ្តាញសរសៃប្រសាទសិប្បនិម្មិត។
2. **ពន្យល់ និងអនុវត្តវិធីសាស្ត្របំប្លែងអត្ថបទបែបប្រពៃណី** ទៅជាវ៉ិចទ័រលេខ រួមមាន **One-Hot Encoding**, **Bag-of-Words (BoW)** និង **TF-IDF**។
3. **បែងចែកភាពខុសគ្នារវាង Sparse Vectors និង Dense Vector Embeddings** ព្រមទាំងភ្ជាប់ចំណេះដឹងពិជគណិតលីនែអ៊ែរ (Cosine Similarity និង SVD/LSA) ទៅនឹងដំណើរការនៃម៉ូដែលភាសាធំៗ (**LLMs**) និងប្រព័ន្ធ **RAG**។
4. **សរសេរកម្មវិធី Python ពេញលេញ** ដោយប្រើ **NumPy**, **Scikit-Learn** និង **PyTorch (`nn.Embedding`)** ដើម្បីដំណើរការទិន្នន័យរូបភាព និងកសាងប្រព័ន្ធស្វែងរកភាពស្រដៀងគ្នានៃរូបភាព និងឯកសារអត្ថបទខ្នាតតូច។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ២ ម៉ោង

ក្បួនដោះស្រាយ Machine Learning និង Deep Learning មិនអាចអានពាក្យ ឬមើលឃើញរូបភាពដោយផ្ទាល់ដូចមនុស្សបានឡើយ ពោលគឺវាធ្វើប្រមាណវិធីបានតែលើតួលេខប៉ុណ្ណោះ។ ហេតុនេះ ដំណាក់កាលដំបូងបំផុតនៃគ្រប់ប្រព័ន្ធ AI គឺការបំប្លែងទិន្នន័យមិនមានរចនាសម្ព័ន្ធ (**Unstructured Data** ដូចជារូបភាព សំឡេង និងអត្ថបទ) ទៅជា **វ៉ិចទ័រ ម៉ាទ្រីស ឬតង់ស័រ** ដោយរក្សាឱ្យបាននូវព័ត៌មានស្នូល និងអត្ថន័យដើមរបស់វា។

---

### ២.១ ការតំណាងទិន្នន័យរូបភាព (Image Representation)

រូបភាពឌីជីថលគឺជាក្រឡាចត្រង្គ $2\text{D}$ នៃចំណុចពណ៌ហៅថា **ភីកសែល (Pixels)**។ ជាទូទៅ កម្រិតពន្លឺនៃភីកសែលនីមួយៗត្រូវបានផ្ទុកជាចំនួនគត់មិនអវិជ្ជមាន $8$-bit (`uint8`) ដែលមានតម្លៃស្ថិតក្នុងចន្លោះ $[0, 255]$៖

1. **រូបភាពស-ខ្មៅ (Grayscale Image)៖** តំណាងដោយ **$2\text{D}$ Matrix** $\mathbf{I} \in \mathbb{R}^{H \times W}$ ដែល $0$ ជាពណ៌ខ្មៅសុទ្ធ, $255$ ជាពណ៌សសុទ្ធ និងតម្លៃនៅចន្លោះនោះជាកម្រិតពណ៌ប្រផេះ។
2. **រូបភាពពណ៌ (RGB Image)៖** តំណាងដោយ **$3\text{D}$ Tensor** ទំហំ $(H \times W \times 3)$ (ទម្រង់ `HWC` ក្នុង NumPy/OpenCV/Matplotlib) ឬ $(3 \times H \times W)$ (ទម្រង់ `CHW` ក្នុង PyTorch) ដែលស្រទាប់ទាំង $3$ តំណាងឱ្យកម្រិតពន្លឺពណ៌ក្រហម (Red), បៃតង (Green) និងខៀវ (Blue)។

#### ប្រមាណវិធីពិជគណិតលីនែអ៊ែរស្នូលលើរូបភាព
* **ការធ្វើណម៉ាល់ (Pixel Normalization)៖** មុនបញ្ចូលក្នុងម៉ូដែល AI គេបំប្លែងប្រភេទទិន្នន័យពី `uint8` ទៅ `float32` រួចចែកនឹង $255.0$ ដើម្បីបង្រួមតម្លៃមកចន្លោះ $[0.0, 1.0]$ (ឬធ្វើ Standardization តាមរូបមន្ត $\frac{x - \mu}{\sigma}$ ដូចស្តង់ដារ ImageNet) ដើម្បីឱ្យការហ្វឹកហាត់ Gradient Descent មានស្ថិរភាព។
* **ការបំប្លែង RGB ទៅ Grayscale តាមផលគុណស្កាលែ៖** ភ្នែកមនុស្សមានភាពរសើបចំពោះពណ៌បៃតងខ្លាំងជាងគេ និងខៀវតិចជាងគេ។ ដូច្នេះ ស្តង់ដារអន្តរជាតិ **ITU-R BT.601** ប្រើផលគុណស្កាលែរវាងវ៉ិចទ័រពណ៌ $[R, G, B]^T$ និងវ៉ិចទ័រទម្ងន់ $\mathbf{w} = [0.299, 0.587, 0.114]^T$៖
  $$Y = \mathbf{w}^T \begin{bmatrix} R \\ G \\ B \end{bmatrix} = 0.299R + 0.587G + 0.114B$$
* **ការបំប្លែងជាវ៉ិចទ័រ (Flattening)៖** សម្រាប់ម៉ូដែលប្រពៃណី (Logistic Regression, SVM, PCA) ឬស្រទាប់ Fully Connected Layer រូបភាពទំហំ $(H, W, C)$ ត្រូវបានលាតជាវ៉ិចទ័រ $1\text{D}$ ប្រវែង $d = H \times W \times C$។ *(ចំណាំ៖ សម្រាប់ CNN យើងរក្សាទម្រង់តង់ស័រ $3\text{D}/4\text{D}$ ដដែល ដើម្បីរក្សាព័ត៌មានទីតាំងភីកសែលជិតខាង ឬ Spatial Locality)*។

---

### ២.២ ការតំណាងអត្ថបទបែបប្រពៃណី (Classical Text Vectorization)

ដើម្បីបំប្លែងសំណុំឯកសារអត្ថបទ (**Corpus**) ទៅជាម៉ាទ្រីសលេខ គេត្រូវឆ្លងកាត់ដំណាក់កាលសម្អាតអក្សរ ការកាត់ប្រយោគជាពាក្យ ឬឯកតាពាក្យ (**Tokenization**) និងការបង្កើតវចនានុក្រម (**Vocabulary** $V$) ដែលមានចំនួនពាក្យសរុប $\vert V \vert$។

#### ១. One-Hot Encoding
ពាក្យនីមួយៗ $w_k \in V$ ត្រូវបានតំណាងដោយវ៉ិចទ័រប្រវែង $\vert V \vert$ ដែលមានតម្លៃ $1$ ត្រង់សន្ទស្សន៍ $k$ និង $0$ នៅគ្រប់ទីតាំងផ្សេងទៀត៖
$$\mathbf{e}_k = [0, \dots, 0, \underbrace{1}_{\text{index } k}, 0, \dots, 0]^T \in \{0, 1\}^{\vert V \vert}$$
* **ដែនកំណត់ធ្ងន់ធ្ងរ $2$៖**
  1. **វិមាត្រធំពេក និងមានសូន្យច្រើន (High-Dimensional & Sparse)៖** បើវចនានុក្រមមាន $50,000$ ពាក្យ ពាក្យមួយត្រូវការវ៉ិចទ័រប្រវែង $50,000$ ដែលមានលេខ $0$ ដល់ $49,999$ ខ្ទង់។
  2. **គ្មានទំនាក់ទំនងអត្ថន័យ (No Semantic Meaning)៖** គ្រប់គូពាក្យខុសគ្នាទាំងអស់សុទ្ធតែកែងគ្នា ($\mathbf{e}_i^T \mathbf{e}_j = 0$ ចំពោះ $i \neq j$) ធ្វើឱ្យកុំព្យូទ័រមើលឃើញថាពាក្យ `"king"` និង `"queen"` មានភាពស្រដៀងគ្នាស្មើ $0$ ដូចគ្នានឹង `"king"` និង `"banana"` ដែរ។

#### ២. Bag-of-Words (BoW)
តំណាងឯកសារ $d$ មួយជាវ៉ិចទ័រប្រវែង $\vert V \vert$ ដោយរាប់ចំនួនដងដែលពាក្យនីមួយៗលេចឡើងក្នុងឯកសារនោះ។ វិធីនេះមិនគិតពីលំដាប់ពាក្យក្នុងប្រយោគទេ (ហេតុនេះទើបហៅថា "ថង់ពាក្យ") ហើយងាយរងឥទ្ធិពលពីពាក្យដែលលេចឡើងញឹកញាប់ពេកតែគ្មានន័យស្នូល (Stopwords ដូចជា `"the"`, `"is"`, `"and"`)។

#### ៣. TF-IDF (Term Frequency – Inverse Document Frequency)
**TF-IDF** កែលម្អលើ BoW ដោយផ្តល់ទម្ងន់ខ្ពស់ដល់ពាក្យដែលលេចឡើងញឹកញាប់ក្នុងឯកសារជាក់លាក់មួយ ប៉ុន្តែកម្រលេចឡើងក្នុងឯកសារផ្សេងទៀតនៃ Corpus៖

$$\text{TF-IDF}(t, d) = \text{TF}(t, d) \times \text{IDF}(t)$$

ដែល៖
* **Term Frequency ($\text{TF}(t, d)$)៖** ប្រេកង់នៃពាក្យ $t$ ក្នុងឯកសារ $d$ (ឧទាហរណ៍៖ $\frac{\text{count}(t, d)}{\text{total words in } d}$ ឬចំនួនដងផ្ទាល់)។
* **Inverse Document Frequency ($\text{IDF}(t)$)៖** វាស់ភាពកម្រនៃពាក្យ $t$ ទូទាំងឯកសារសរុបចំនួន $N$ (ទម្រង់ Smooth IDF ស្តង់ដារក្នុង Scikit-Learn ដើម្បីការពារការចែកនឹងសូន្យ)៖
  $$\text{IDF}(t) = \ln\left( \frac{1 + N}{1 + \text{DF}(t)} \right) + 1$$
  ដែល $\text{DF}(t)$ ជាចំនួនឯកសារដែលមានពាក្យ $t$។ ក្រោយមក គេធ្វើ **$L_2$ Normalization** លើវ៉ិចទ័រឯកសារនីមួយៗ ដើម្បីកាត់បន្ថយភាពលម្អៀងនៃប្រវែងឯកសារ។

---

### ២.៣ ការតំណាងអត្ថបទទំនើប៖ Dense Vector Embeddings និង LSA

នៅក្នុងប្រព័ន្ធ AI ទំនើប (Word2Vec, BERT, GPT, Gemini និងប្រព័ន្ធ RAG) គេបំប្លែងពាក្យ ឬប្រយោគទៅជា **Dense Vector Embeddings** ដែលជាវ៉ិចទ័រចំនួនពិតមានវិមាត្រតូច និងថេរ (ឧទាហរណ៍ $d \in \{128, 384, 768, 1536, 3072\}$)។

* **អត្ថន័យធរណីមាត្រក្នុងចន្លោះ Embedding៖** ម៉ូដែលរៀនដាក់ពាក្យ ឬឯកសារដែលមានអត្ថន័យស្រដៀងគ្នាឱ្យស្ថិតនៅជិតគ្នា ($\text{Cosine Similarity} \to 1$) និងអាចធ្វើប្រមាណវិធីពិជគណិតលើអត្ថន័យបាន ឧទាហរណ៍ដ៏ល្បីល្បាញ៖
  $$\mathbf{v}_{\text{king}} - \mathbf{v}_{\text{man}} + \mathbf{v}_{\text{woman}} \approx \mathbf{v}_{\text{queen}}$$
* **ការភ្ជាប់ជាមួយ SVD (Latent Semantic Analysis — LSA)៖** ដោយអនុវត្ត **Truncated SVD** (មេរៀនទី ១.៤) ទៅលើម៉ាទ្រីស TF-IDF ទំហំ $(N \times \vert V \vert)$ យើងអាចបង្រួមវ៉ិចទ័រ Sparse ដ៏ធំទៅជា **Dense Concept Vectors** ទំហំ $(N \times k)$ ដែលអាចចាប់យកប្រធានបទលាក់កំបាំង (Latent Topics) និងពាក្យមានន័យដូចគ្នា (Synonyms) បាន។

#### តារាងប្រៀបធៀបវិធីសាស្ត្រតំណាងអត្ថបទជាវ៉ិចទ័រ

| វិធីសាស្ត្រ | ប្រភេទវ៉ិចទ័រ | វិមាត្រ | ចាប់យកអត្ថន័យ (Semantics) | ការប្រើប្រាស់ស្នូលក្នុងប្រព័ន្ធ AI |
| :--- | :---: | :---: | :---: | :--- |
| **One-Hot Encoding** | Sparse | $\vert V \vert$ (ធំណាស់) | ទេ ($\cos\theta = 0$ ជានិច្ច) | ការបញ្ចូលពាក្យដំបូង, Categorical Labels |
| **Bag-of-Words (BoW)** | Sparse | $\vert V \vert$ (ធំណាស់) | ទាប | Naive Bayes, ការវិភាគប្រេកង់ពាក្យមូលដ្ឋាន |
| **TF-IDF** | Sparse | $\vert V \vert$ (ធំណាស់) | មធ្យម | Keyword Search (BM25/TF-IDF), Hybrid RAG |
| **LSA (TF-IDF + SVD)** | Dense | $k \ll \vert V \vert$ | ល្អគួរសម | Topic Modeling, ការកាត់បន្ថយវិមាត្រអត្ថបទ |
| **Neural Embeddings** | Dense | $128 \text{ ដល់ } 4096$ | **ខ្ពស់បំផុត** | Transformers, LLMs, Vector Databases (Semantic RAG) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ៣ ម៉ោង

### ៣.១ ការដំណើរការទិន្នន័យរូបភាពជាតង់ស័រ និងវ៉ិចទ័រ (NumPy & PyTorch)

```python
import numpy as np
import torch

# 1. បង្កើតរូបភាពពណ៌ RGB សប្បនិម្មិតទំហំ 8x8 ភីកសែល (H=8, W=8, C=3, uint8)
rng = np.random.default_rng(42)
rgb_img = rng.integers(0, 256, size=(8, 8, 3), dtype=np.uint8)
print(f"Original RGB Shape : {rgb_img.shape} | Dtype: {rgb_img.dtype}")

# 2. ការបង្កើនពន្លឺដោយសុវត្ថិភាព (ការពារ Integer Overflow នៃ uint8 ដោយបម្លែងជា int16 + np.clip)
bright_img = np.clip(rgb_img.astype(np.int16) + 50, 0, 255).astype(np.uint8)

# 3. ការធ្វើ Normalization មកចន្លោះ [0.0, 1.0] (float32)
rgb_norm = rgb_img.astype(np.float32) / 255.0

# 4. បំប្លែង RGB ទៅ Grayscale តាមស្តង់ដារ ITU-R BT.601 ដោយប្រើ Dot Product (@)
gray_weights = np.array([0.299, 0.587, 0.114], dtype=np.float32)
gray_img = rgb_norm @ gray_weights  # (8, 8, 3) @ (3,) -> (8, 8)
print(f"Grayscale Shape    : {gray_img.shape} | Range: [{gray_img.min():.3f}, {gray_img.max():.3f}]")

# 5. បំប្លែងម៉ាទ្រីស 2D ទៅជា Feature Vector 1D (Flattening)
img_vector = gray_img.flatten()
print(f"Flattened 1D Vector: {img_vector.shape} (8 x 8 = {img_vector.size} features)")

# 6. បំប្លែងរូបភាព RGB ទៅជា PyTorch 4D Batch Tensor ទម្រង់ NCHW: (1, 3, 8, 8)
t_img_nchw = torch.from_numpy(rgb_norm).permute(2, 0, 1).unsqueeze(0)
print(f"PyTorch NCHW Tensor: {t_img_nchw.shape}")
```

### ៣.២ ការបំប្លែងអត្ថបទជាវ៉ិចទ័រ TF-IDF និងប្រព័ន្ធស្វែងរកឯកសារ (Mini Search Engine)

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# សំណុំឯកសារគំរូ (Corpus)
documents = [
    "linear algebra uses vectors matrices and dot product for machine learning",
    "deep learning convolutional neural networks process rgb image tensors",
    "ai agents use rag vector databases and cosine similarity for document search",
    "singular value decomposition svd compresses matrices and removes noise",
    "python numpy and pytorch accelerate scientific computing on gpus"
]

# 1. បង្កើតម៉ាទ្រីស TF-IDF (fit_transform លើឯកសារទាំងអស់ក្នុងប្រព័ន្ធ)
vectorizer = TfidfVectorizer(stop_words="english")
tfidf_matrix = vectorizer.fit_transform(documents).toarray()

vocab = vectorizer.get_feature_names_out()
print(f"Vocabulary Size: {len(vocab)}")
print(f"TF-IDF Matrix Shape (Docs x Vocab): {tfidf_matrix.shape}")

# ផ្ទៀងផ្ទាត់ថាវ៉ិចទ័រឯកសារនីមួយៗត្រូវបាន L2-Normalized រួចស្រេច (Norm == 1.0)
doc_norms = np.linalg.norm(tfidf_matrix, axis=1)
print(f"L2 Norms of Docs: {np.round(doc_norms, 4)}\n")

# 2. បំប្លែងសំណួរអ្នកប្រើប្រាស់ (Query) ដោយប្រើ .transform() (ហាមប្រើ .fit_transform()!)
query = "how do ai agents use cosine similarity and vector databases"
query_vec = vectorizer.transform([query]).toarray()[0]

# 3. គណនា Cosine Similarity (ដោយសារ L2-Normalized រួច Dot Product = Cosine Similarity)
similarities = tfidf_matrix @ query_vec
ranked_indices = np.argsort(similarities)[::-1]

print(f"Query: '{query}'\n--- Top Search Results ---")
for rank, idx in enumerate(ranked_indices[:3], start=1):
    print(f"  Rank {rank} | Score: {similarities[idx]:.4f} | Doc {idx}: {documents[idx]}")
```

### ៣.៣ ការបំប្លែង Sparse ទៅ Dense៖ LSA (តាម SVD) និង PyTorch `nn.Embedding`

```python
import numpy as np
import torch
import torch.nn as nn

# ផ្នែកទី ១៖ Latent Semantic Analysis (LSA) ដោយប្រើ Truncated SVD លើម៉ាទ្រីស TF-IDF ខាងលើ
U, S, Vt = np.linalg.svd(tfidf_matrix, full_matrices=False)
k = 2  # បង្រួមពីវចនានុក្រមធំមកត្រឹម 2 Dense Semantic Dimensions
dense_doc_embeddings = U[:, :k] * S[:k]  # Shape: (5, 2)
print(f"Sparse TF-IDF Shape: {tfidf_matrix.shape} -> Dense LSA Shape: {dense_doc_embeddings.shape}")

# ផ្នែកទី ២៖ របៀបដែលម៉ូដែល Deep Learning / LLMs ប្រើ nn.Embedding (Lookup Table)
# ឧបមាថាវចនានុក្រមមាន 10 ពាក្យ ហើយយើងចង់តំណាងពាក្យនីមួយៗជា Dense Vector វិមាត្រ 4
torch.manual_seed(42)
vocab_size, embed_dim = 10, 4
embedding_layer = nn.Embedding(num_embeddings=vocab_size, embedding_dim=embed_dim)

# Token IDs នៃប្រយោគមួយដែលមាន 3 ពាក្យ (ឧ. "ai"->2, "agent"->5, "search"->8)
sentence_token_ids = torch.tensor([2, 5, 8], dtype=torch.long)
sentence_vectors = embedding_layer(sentence_token_ids)

print(f"\nToken IDs Shape        : {sentence_token_ids.shape}")
print(f"Dense Embeddings Shape : {sentence_vectors.shape} (3 tokens x 4 dims)")
print("Dense Token Vectors:\n", sentence_vectors.detach().round(decimals=3))
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ១ (Lesson 1.5 & Chapter 1 Summary)

* **ទិន្នន័យរូបភាព** ត្រូវបានតំណាងជា **$2\text{D}$ Matrix (Grayscale)** ឬ **$3\text{D}/4\text{D}$ Tensor (RGB / Image Batch)** ហើយត្រូវឆ្លងកាត់ការធ្វើ **Normalization** និងការប្តូរទ្រង់ទ្រាយ (`HWC` $\leftrightarrow$ `CHW` ឬ Flattening) មុននឹងបញ្ចូលទៅក្នុងម៉ូដែល AI។
* **ទិន្នន័យអត្ថបទ** ត្រូវបានបំប្លែងជា **Sparse Vectors** (One-Hot, BoW, TF-IDF) ឬ **Dense Vector Embeddings** (LSA, Word2Vec, Transformer Embeddings) ដែលអនុញ្ញាតឱ្យកុំព្យូទ័រគណនាភាពស្រដៀងគ្នាខាងអត្ថន័យតាមរយៈ **Cosine Similarity**។
* **ការតភ្ជាប់ជំពូកទី ១ ទាំងមូល (៣៥ ម៉ោង)៖** ជំពូកនេះបានបង្ហាញពីការផ្សារភ្ជាប់គ្នាទាំងស្រុងរវាងទ្រឹស្តីពិជគណិតលីនែអ៊ែរ និងការអនុវត្ត AI ពិតប្រាកដ៖
  * *មេរៀន ១.១ (Tensors)* $\to$ ផ្ទុកទិន្នន័យរូបភាព និងអត្ថបទ។
  * *មេរៀន ១.២ (Dot Product, Norms, Cosine Similarity)* $\to$ បំប្លែងពណ៌រូបភាព និងស្វែងរកឯកសារស្រដៀងគ្នា (RAG)។
  * *មេរៀន ១.៣ (Linear Systems & Rank)* $\to$ ដោះស្រាយ Least Squares និងរកឃើញ Multicollinearity។
  * *មេរៀន ១.៤ (Eigendecomposition & SVD)* $\to$ បង្រួមរូបភាព, PCA, LSA និង LoRA ក្នុង LLMs។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១ (Chapter 1 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ប្រសិនបើអ្នកមានរូបភាពពណ៌ RGB ទំហំ $128 \times 128$ ភីកសែល ហើយអ្នកធ្វើការ Flatten វាទៅជាវ៉ិចទ័រ $1\text{D}$៖
   * ក) តើវ៉ិចទ័រនោះមានធាតុ (Features) សរុបប៉ុន្មាន?
   * ខ) ប្រសិនបើមានរូបភាពប្រភេទនេះចំនួន $1,000$ សន្លឹក ផ្ទុកជាប្រភេទ `float32` ($4\text{ bytes}$ ក្នុងមួយធាតុ) តើម៉ាទ្រីសទិន្នន័យត្រូវការអង្គចងចាំប្រហែលប៉ុន្មាន Megabytes (MB)?
2. ហេតុអ្វីបានជាវិធី **One-Hot Encoding** មិនអាចប្រើដើម្បីវាស់វែងភាពស្រដៀងគ្នាខាងអត្ថន័យរវាងពាក្យ `"doctor"` និង `"hospital"` បាន? ចូរបង្ហាញតាមគណិតវិទ្យានៃផលគុណស្កាលែ។
3. ពន្យល់ពីតួនាទីនៃ **TF (Term Frequency)** និង **IDF (Inverse Document Frequency)**។ តើតម្លៃ IDF នៃពាក្យមួយដែលលេចឡើងក្នុង **គ្រប់ឯកសារទាំងអស់** នៃ Corpus មានតម្លៃខ្ពស់ ឬទាប? ហេតុអ្វី?
4. ហេតុអ្វីបានជាប្រព័ន្ធ **RAG (Retrieval-Augmented Generation)** ទំនើបនិយមប្រើ **Dense Neural Embeddings** ជំនួស (ឬផ្សំជាមួយ) **TF-IDF**? ចូរលើកឧទាហរណ៍សំណួរ និងឯកសារមួយគូដែល TF-IDF ស្វែងរកមិនឃើញ ប៉ុន្តែ Dense Embeddings អាចស្វែងរកឃើញ។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Image Integer Overflow)៖** និស្សិតម្នាក់ចង់បង្កើនពន្លឺរូបភាព RGB ទំហំ `(64, 64, 3)` ដោយបូកតម្លៃ `100` ទៅលើគ្រប់ភីកសែល ប៉ុន្តែរូបភាពដែលភ្លឺស្រាប់បែរជាប្រែទៅជាពណ៌ខ្មៅងងឹតវិញ៖

```python
import numpy as np

img = np.full((64, 64, 3), 200, dtype=np.uint8)
brighter_img = img + 100
print(brighter_img[0, 0, 0])  # Output: 44 (ជំនួសឱ្យ 255!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `200 + 100` ក្នុងប្រភេទទិន្នន័យ `np.uint8` ចេញលទ្ធផល `44`? ចូរសរសេរកូដកែសម្រួលឱ្យតម្លៃភីកសែលកំណត់ត្រឹមអតិបរមា `255` ដោយត្រឹមត្រូវ។

**ករណីទី ២ (TF-IDF Query Vectorizer Mismatch)៖** និស្សិតម្នាក់បង្កើតម៉ាស៊ីនស្វែងរកអត្ថបទជាមួយ `TfidfVectorizer` ប៉ុន្តែនៅពេលបំប្លែងសំណួរ (`query`) ដើម្បីគណនា Cosine Similarity កម្មវិធីលោត `ValueError`៖

```python
from sklearn.feature_extraction.text import TfidfVectorizer

docs = ["machine learning is powerful", "deep learning uses neural networks"]
vec = TfidfVectorizer()
X_docs = vec.fit_transform(docs).toarray()

query = "deep learning"
q_vec = vec.fit_transform([query]).toarray()[0]  # កំហុសនៅត្រង់នេះ!

scores = X_docs @ q_vec
# ValueError: matmul: Input operand 1 has a mismatch in its core dimension 0
```

* **សំណួរ៖** ហេតុអ្វីបានជា `X_docs @ q_vec` លោត `ValueError`? តើការប្រើ `vec.fit_transform([query])` បានធ្វើអ្វីខុស ហើយត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ១ (Chapter 1 Capstone Labs)

1. **លំហាត់ទី ១ (ប្រព័ន្ធប្រៀបធៀបភាពស្រដៀងគ្នានៃរូបភាព — Image Similarity Matrix)៖**
   * បង្កើតរូបភាព Grayscale សប្បនិម្មិតចំនួន $5$ សន្លឹក ទំហំ $16 \times 16$ (`uint8` ចន្លោះ $[0, 255]$) ដោយឱ្យរូបភាពទី $0$ និងរូបភាពទី $1$ មានលំនាំប្រហាក់ប្រហែលគ្នា (`img_1 = clip(img_0 + small_noise)`) ចំណែករូបភាពផ្សេងទៀតចៃដន្យ។
   * អនុវត្ត **Normalization** ($\div 255.0$) និង **Flattening** រូបភាពទាំង $5$ ទៅជាម៉ាទ្រីស $\mathbf{M}$ ទំហំ `(5, 256)`។
   * ធ្វើ $L_2$ Normalization តាមជួរដេកនីមួយៗនៃ $\mathbf{M}$ រួចគណនា **Pairwise Cosine Similarity Matrix** ទំហំ `(5, 5)` ដោយប្រើផលគុណម៉ាទ្រីសតែមួយបន្ទាត់ (`M_norm @ M_norm.T`)។
   * សរសេរកូដរកគូរូបភាព $(i, j)$ ($i \neq j$) ដែលស្រដៀងគ្នាជាងគេបំផុតដោយស្វ័យប្រវត្តិ។
2. **លំហាត់ទី ២ (ប្រព័ន្ធស្វែងរកឯកសារអត្ថបទខ្នាតតូចជាមួយ TF-IDF និង LSA)៖**
   * បង្កើតបញ្ជីឯកសារអត្ថបទយ៉ាងតិច $6$ ប្រយោគអំពីប្រធានបទបច្ចេកវិទ្យាផ្សេងៗគ្នា (ឧ. AI/ML, Cybersecurity, Cloud Computing, Databases)។
   * សរសេរអនុគមន៍ `build_search_engine(documents)` និង `search_docs(query, vectorizer, doc_matrix, documents, top_k=2)` ដោយប្រើ `TfidfVectorizer` និង Cosine Similarity។
   * **ផ្នែកបន្ថែម (Bonus Challenge)៖** អនុវត្ត **SVD** លើ `doc_matrix` ដើម្បីទម្លាក់ចំណោលទាំងឯកសារ និងសំណួរទៅក្នុងលំហ **LSA វិមាត្រ $k = 3$** ($\mathbf{q}_{\text{lsa}} = \mathbf{q} \mathbf{V}_k$) រួចប្រៀបធៀបលំដាប់លទ្ធផលស្វែងរករវាង TF-IDF ដើម និង LSA។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **ក)** ចំនួនធាតុសរុបនៃវ៉ិចទ័រ $1\text{D}$៖ $128 \times 128 \times 3 = 49,152$ ធាតុ។
   **ខ)** ទំហំអង្គចងចាំសម្រាប់ $1,000$ រូបភាព (`float32` = $4\text{ bytes}$)៖
   $$\text{Memory} = \frac{1,000 \times 49,152 \times 4}{1024 \times 1024} = \frac{196,608,000}{1,048,576} \approx 187.50\text{ MB}$$
2. ក្នុង One-Hot Encoding ពាក្យពីរផ្សេងគ្នាមានតម្លៃ $1$ នៅទីតាំងសន្ទស្សន៍ខុសគ្នាទាំងស្រុង ($i \neq j$)។ ដូច្នេះផលគុណស្កាលែ $\mathbf{e}_{\text{doctor}} \cdot \mathbf{e}_{\text{hospital}} = 0$ និង $\text{Cosine Similarity} = 0$ ជានិច្ច ដែលធ្វើឱ្យមិនអាចវាស់វែងទំនាក់ទំនងអត្ថន័យបានឡើយ។
3. **TF** វាស់ភាពញឹកញាប់នៃពាក្យក្នុងឯកសារជាក់លាក់មួយ ចំណែក **IDF** វាស់ភាពកម្រ (សារៈសំខាន់បែងចែក) នៃពាក្យទូទាំង Corpus។ ពាក្យដែលលេចឡើងក្នុងគ្រប់ឯកសារទាំងអស់ ($\text{DF}(t) = N$) មានតម្លៃ IDF **ទាបបំផុត** ($\ln(1) = 0$ ឬស្មើ $1$ ក្នុង Smooth IDF) ព្រោះពាក្យនោះមិនជួយបែងចែកភាពខុសគ្នារវាងឯកសារមួយ និងឯកសារមួយទៀតទេ។
4. TF-IDF ផ្គូផ្គងតែ **ពាក្យដូចគ្នាបេះបិទ (Exact Lexical Match)** ប៉ុណ្ណោះ។ ឧទាហរណ៍៖ បើសំណួរសួរថា `"how to fix laptop battery"` ហើយឯកសារសរសេរថា `"troubleshooting notebook power cell issues"` នោះ TF-IDF នឹងផ្តល់ពិន្ទុស្មើ $0$ (គ្មានពាក្យដូចគ្នាសោះ) ខណៈ **Dense Neural Embeddings** យល់ថា `"laptop"` $\approx$ `"notebook"` និង `"battery"` $\approx$ `"power cell"` ហើយផ្តល់ Cosine Similarity ខ្ពស់។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** ប្រភេទទិន្នន័យ `np.uint8` ផ្ទុកបានតែចំនួនគត់ពី $0$ ដល់ $255$ ($2^8 = 256$ តម្លៃ)។ នៅពេលបូកលើស $255$ វាកើតបញ្ហា **Integer Overflow (Wrap-around)** តាមម៉ូឌុល $256$៖ $(200 + 100) \bmod 256 = 300 - 256 = 44$។
   * កូដកែសម្រួល៖ `brighter_img = np.clip(img.astype(np.int16) + 100, 0, 255).astype(np.uint8)`។
2. **ករណីទី ២៖** ការហៅ `vec.fit_transform([query])` បាន **លុបវចនានុក្រមដើមចោល** ហើយបង្កើតវចនានុក្រមថ្មីដែលមានតែ $2$ ពាក្យ (`"deep"`, `"learning"`) ធ្វើឱ្យ `q_vec` មានប្រវែង $2$ ខុសពីចំនួនជួរឈរនៃ `X_docs` ($8$ ពាក្យ)។
   * កូដកែសម្រួល៖ ត្រូវប្រើ `q_vec = vec.transform([query]).toarray()[0]` ដើម្បីប្រើវចនានុក្រម និងទម្ងន់ IDF ដែលបាន `fit` រួចពី `docs`។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 1 Capstone Lab Solutions)

```python
import numpy as np
from sklearn.feature_extraction.text import TfidfVectorizer

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Image Similarity Matrix ---
rng = np.random.default_rng(42)
img_0 = rng.integers(30, 220, size=(16, 16), dtype=np.uint8)
noise = rng.integers(-15, 16, size=(16, 16), dtype=np.int16)
img_1 = np.clip(img_0.astype(np.int16) + noise, 0, 255).astype(np.uint8)
other_imgs = [rng.integers(0, 256, size=(16, 16), dtype=np.uint8) for _ in range(3)]

all_imgs = [img_0, img_1] + other_imgs

# Normalize & Flatten ទៅជាម៉ាទ្រីស (5, 256)
M = np.stack([im.astype(np.float32).flatten() / 255.0 for im in all_imgs])
M_norm = M / (np.linalg.norm(M, axis=1, keepdims=True) + 1e-8)

# Pairwise Cosine Similarity Matrix (5x5)
sim_matrix = M_norm @ M_norm.T

# បំបាំងអង្កត់ទ្រូងមេ (ភាពដូចគ្នានឹងខ្លួនឯង = 1.0) ដើម្បីរកគូផ្សេងគ្នាដែលស្រដៀងបំផុត
sim_masked = sim_matrix.copy()
np.fill_diagonal(sim_masked, -1.0)
i_best, j_best = np.unravel_index(np.argmax(sim_masked), sim_masked.shape)

print("=== Lab 1: Pairwise Image Cosine Similarity Matrix ===")
print(np.round(sim_matrix, 3))
print(f"Most Similar Pair: Image {i_best} & Image {j_best} (Cosine Sim = {sim_matrix[i_best, j_best]:.4f})\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Mini Document Search Engine (TF-IDF + LSA) ---
docs = [
    "machine learning models use gradient descent and linear algebra",
    "deep neural networks and pytorch accelerate computer vision tasks",
    "network firewalls encryption and zero trust protect cybersecurity",
    "docker containers and kubernetes deploy scalable cloud applications",
    "relational sql databases store structured tables and support fast queries",
    "vector databases enable semantic retrieval for autonomous ai agents"
]

def build_search_engine(documents: list[str]):
    vectorizer = TfidfVectorizer(stop_words="english")
    doc_matrix = vectorizer.fit_transform(documents).toarray()
    return vectorizer, doc_matrix

def search_docs(query: str, vectorizer: TfidfVectorizer, doc_matrix: np.ndarray, documents: list[str], top_k: int = 2):
    q_vec = vectorizer.transform([query]).toarray()[0]
    scores = doc_matrix @ q_vec
    top_idx = np.argsort(scores)[::-1][:top_k]
    return [(int(idx), float(scores[idx]), documents[idx]) for idx in top_idx]

vec, X_tfidf = build_search_engine(docs)
query_text = "how to deploy containers in the cloud"

print(f"=== Lab 2: TF-IDF Search for '{query_text}' ===")
for idx, score, text in search_docs(query_text, vec, X_tfidf, docs, top_k=2):
    print(f"  [TF-IDF] Score: {score:.4f} | Doc {idx}: {text}")

# ផ្នែកបន្ថែម (LSA ដោយប្រើ SVD វិមាត្រ k = 3)
U, S, Vt = np.linalg.svd(X_tfidf, full_matrices=False)
k = 3
docs_lsa = U[:, :k] * S[:k]                       # (6, 3)
q_lsa = vec.transform([query_text]).toarray()[0] @ Vt[:k, :].T  # (3,)

# គណនា Cosine Similarity ក្នុងលំហ LSA
lsa_scores = (docs_lsa @ q_lsa) / (np.linalg.norm(docs_lsa, axis=1) * np.linalg.norm(q_lsa) + 1e-8)
top_lsa = np.argsort(lsa_scores)[::-1][:2]

print(f"\n=== Lab 2 Bonus: LSA (k={k}) Search Results ===")
for idx in top_lsa:
    print(f"  [LSA]    Score: {lsa_scores[idx]:.4f} | Doc {idx}: {docs[idx]}")
```