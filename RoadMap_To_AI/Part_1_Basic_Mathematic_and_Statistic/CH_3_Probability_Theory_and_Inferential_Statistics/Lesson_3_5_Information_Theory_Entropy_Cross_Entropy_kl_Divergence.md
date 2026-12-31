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
## ជំពូកទី ៣៖ ទ្រឹស្ដីប្រូបាប៊ីលីតេ និងស្ថិតិសន្និដ្ឋាន (៣៥ ម៉ោង)

### មេរៀនទី ៣.៥៖ ទ្រឹស្ដីព័ត៌មានសម្រាប់ ML៖ Entropy, Cross-Entropy និង KL Divergence
*(Information Theory for Machine Learning: Entropy, Cross-Entropy, and KL Divergence)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, SciPy (`scipy.special`, `scipy.stats`), PyTorch (`nn.CrossEntropyLoss`, `F.kl_div`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីគោលគំនិតនៃបរិមាណព័ត៌មាន (Self-Information)** និងគណនា **អង់ត្រូពីសាណុន (Shannon Entropy $H(P)$)** និង **Information Gain** ដើម្បីវាស់វែងកម្រិតភាពមិនប្រាកដប្រជា (Uncertainty) នៃរបាយប្រូបាប៊ីលីតេ និងការបំបែកមែកធាងក្នុង Decision Trees។
2. **គណនា និងពន្យល់ពីតួនាទីស្នូលនៃ Cross-Entropy ($H(P, Q)$)** ក្នុងនាមជាអនុគមន៍កំហុសស្តង់ដារសម្រាប់ការធ្វើចំណាត់ថ្នាក់ (Classification), ឥទ្ធិពលនៃ **Softmax Temperature ($T$)** និងការវាស់ស្ទង់គុណភាពម៉ូដែលភាសាធំៗ (**Perplexity** ក្នុង LLMs)។
3. **វិភាគលក្ខណៈគណិតវិទ្យានៃ Kullback-Leibler (KL) Divergence ($D_{\text{KL}}(P \parallel Q)$)** រួមមាន ភាពមិនអវិជ្ជមាន (Gibbs' Inequality), ភាពមិនស៊ីមេទ្រី (Forward vs. Reverse KL), **Jensen-Shannon Divergence (JSD)** និងការអនុវត្តក្នុង **VAE**, **Knowledge Distillation** និង **RLHF / GRPO**។
4. **សរសេរកូដ Python ដោយប្រើ NumPy, SciPy និង PyTorch (`nn.CrossEntropyLoss`, `F.kl_div`)** ដោយផ្ទៀងផ្ទាត់ទំនាក់ទំនង $H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$ និងជៀសវាងកំហុសបច្ចេកទេសញឹកញាប់ដូចជា Double-Softmax និងការច្រឡំលំដាប់ប៉ារ៉ាម៉ែត្រ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

**ទ្រឹស្ដីព័ត៌មាន (Information Theory)** ដែលបង្កើតឡើងដោយ Claude Shannon ក្នុងឆ្នាំ ១៩៤៨ គឺជាមុខវិជ្ជាគណិតវិទ្យាដែលវាស់វែងបរិមាណព័ត៌មាន ការបង្រួមទិន្នន័យ និងភាពមិនប្រាកដប្រជាក្នុងសញ្ញា និងរបាយប្រូបាប៊ីលីតេ។ នៅក្នុងប្រព័ន្ធ AI ទំនើប ទ្រឹស្ដីព័ត៌មានដើរតួជាគ្រឹះផ្ទាល់សម្រាប់ការបង្កើតអនុគមន៍កំហុស (Loss Functions), ការវាយតម្លៃម៉ូដែលភាសាធំៗ (LLMs), ការបង្រួមម៉ូដែល (Distillation) និងការតម្រឹមឥរិយាបថ AI Agents។

---

### ២.១ បរិមាណព័ត៌មាន អង់ត្រូពីសាណុន និង Information Gain

#### ១. បរិមាណព័ត៌មាន (Self-Information / Surprisal)
ព្រឹត្តិការណ៍ដែលកើតឡើងជាប្រចាំ (ប្រូបាប៊ីលីតេខ្ពស់ជិត $1$) ផ្តល់ព័ត៌មានថ្មីតិចតួចណាស់ ផ្ទុយទៅវិញព្រឹត្តិការណ៍ដែលកម្រកើតឡើង (ប្រូបាប៊ីលីតេទាបជិត $0$) ផ្តល់ព័ត៌មាន ឬ "ភាពភ្ញាក់ផ្អើល (Surprisal)" ច្រើន។ សម្រាប់ព្រឹត្តិការណ៍ $x$ ដែលមានប្រូបាប៊ីលីតេ $P(x) > 0$៖

$$I(x) = -\log_b P(x) = \log_b \left(\frac{1}{P(x)}\right)$$

* **លក្ខណៈបូកបន្ថែមនៃព័ត៌មានឯករាជ្យ៖** ប្រសិនបើ $x$ និង $y$ ឯករាជ្យពីគ្នា ($P(x, y) = P(x)P(y)$) នោះព័ត៌មានសរុបគឺជាផលបូក៖
  $$I(x, y) = -\log_b(P(x)P(y)) = I(x) + I(y)$$
* **ខ្នាតរង្វាស់តាមគោលលោការីត ($b$)៖**
  * ប្រើ $\log_2$ $\implies$ ខ្នាតគិតជា **Bits** (និយមប្រើក្នុងវិទ្យាសាស្ត្រកុំព្យូទ័រ, ការបង្រួមទិន្នន័យ និង Decision Trees)។
  * ប្រើ $\ln$ (គោល $e$) $\implies$ ខ្នាតគិតជា **Nats** (ស្តង់ដារក្នុង Deep Learning / PyTorch ព្រោះដេរីវេនៃ $\ln$ គ្មានមេគុណបន្ថែម)។

#### ២. អង់ត្រូពីសាណុន (Shannon Entropy — $H(P)$)
**អង់ត្រូពី** គឺជា **តម្លៃមធ្យមរំពឹងទុកនៃបរិមាណព័ត៌មាន** (ឬកម្រិតភាពមិនប្រាកដប្រជា/ភាពរញ៉េរញ៉ៃជាមធ្យម) នៃរបាយប្រូបាប៊ីលីតេដាច់ $P$ លើលទ្ធផលចំនួន $K$៖

$$H(P) = \mathbb{E}_{x \sim P}[I(x)] = -\sum_{i=1}^{K} P(x_i) \log P(x_i)$$

*(ដោយសន្មតតាមលីមីត $\lim_{p \to 0^+} p \log p = 0$ ថា $0 \log 0 = 0$)*។

* **ដែនតម្លៃ និងលក្ខណៈធរណីមាត្រ៖**
  $$0 \le H(P) \le \log(K)$$
  * **$H(P) = 0$ (អប្បបរមា)៖** កើតមានលុះត្រាតែព្រឹត្តិការណ៍នោះប្រាកដប្រជា $100\%$ (ឧ. $P = [1, 0, \dots, 0]$ — គ្មានភាពមិនប្រាកដប្រជាសោះ)។
  * **$H(P) = \log(K)$ (អតិបរមា)៖** កើតមានលុះត្រាតែគ្រប់លទ្ធផលទាំង $K$ មានប្រូបាប៊ីលីតេស្មើគ្នាទាំងស្រុង (**Uniform Distribution** ពោលគឺ $P(x_i) = \frac{1}{K}$ — ពិបាកទស្សន៍ទាយបំផុត)។
* **Binary Entropy (សម្រាប់អថេរ Bernoulli($p$))៖** $H_b(p) = -p\log_2 p - (1 - p)\log_2(1 - p)$ ដែលឈានដល់តម្លៃអតិបរមា $1\text{ bit}$ ត្រង់ $p = 0.5$។

#### ៣. Information Gain ក្នុង Decision Trees
ក្បួនដោះស្រាយ **Decision Trees (ID3, C4.5)** ជ្រើសរើសលក្ខណៈពិសេស $A$ ណាដែលកាត់បន្ថយភាពរញ៉េរញ៉ៃ (Entropy) នៃទិន្នន័យបានច្រើនបំផុត (**Information Gain — $\text{IG}$**) បន្ទាប់ពីបំបែក Parent Node $S$ ជា Child Nodes $\{S_1, S_2, \dots, S_m\}$៖

$$\text{IG}(S, A) = H(S) - \sum_{v=1}^{m} \frac{\vert S_v \vert}{\vert S \vert} H(S_v)$$

*(តាមទ្រឹស្ដីព័ត៌មាន $\text{IG}(S, A)$ គឺជា **Mutual Information** $I(Y; A) = H(Y) - H(Y \mid A)$ រវាងថ្នាក់គោលដៅ $Y$ និងលក្ខណៈពិសេស $A$)*។

---

### ២.២ Cross-Entropy, Softmax Temperature និង Perplexity ក្នុង Deep Learning

ឧបមាថា $P$ ជារបាយប្រូបាប៊ីលីតេពិតប្រាកដ (Ground Truth / Target Distribution) ហើយ $Q$ ជារបាយប្រូបាប៊ីលីតេដែលម៉ូដែល AI ទស្សន៍ទាយបាន (Model Predicted Distribution)។ **Cross-Entropy** វាស់វែងបរិមាណព័ត៌មានជាមធ្យមដែលត្រូវការដើម្បីអ៊ិនកូដព្រឹត្តិការណ៍ពីរបាយពិត $P$ ដោយប្រើប្រាស់កូដដែលបង្កើតតាមរបាយទស្សន៍ទាយ $Q$៖

$$H(P, Q) = -\mathbb{E}_{x \sim P}[\log Q(x)] = -\sum_{i=1}^{K} P(x_i) \log Q(x_i)$$

#### ១. Cross-Entropy Loss ក្នុង Multi-Class Classification
ក្នុងភារកិច្ចចំណាត់ថ្នាក់ $K$ ថ្នាក់ ដែលស្លាកពិតជា **One-Hot Vector** (មាន $P(y) = 1$ ត្រង់ថ្នាក់ពិត $y$ និង $0$ នៅថ្នាក់ផ្សេងទៀត) រូបមន្ត Cross-Entropy បង្រួមមកត្រឹម **Negative Log-Likelihood (NLL)**៖

$$\mathcal{L}_{\text{CE}} = -\ln Q(y)$$

* បើម៉ូដែលទស្សន៍ទាយត្រូវដោយទំនុកចិត្តខ្ពស់ ($Q(y) = 0.99$) $\implies \mathcal{L}_{\text{CE}} = -\ln(0.99) \approx 0.010$ (កំហុសតូចណាស់)។
* បើម៉ូដែលទស្សន៍ទាយខុសដោយទំនុកចិត្តខ្ពស់ ($Q(y) = 0.01$) $\implies \mathcal{L}_{\text{CE}} = -\ln(0.01) \approx 4.605$ (ពិន័យយ៉ាងធ្ងន់ធ្ងរ)។
* *(សម្រាប់ **Label Smoothing** ក្នុង Deep Learning គេជំនួស One-Hot $[1, 0, 0]$ ដោយ Soft Target ដូចជា $[0.92, 0.04, 0.04]$ ដើម្បីការពារកុំឱ្យម៉ូដែលមានទំនុកចិត្តជ្រុល ឬ Overconfident)*។

#### ២. Softmax Temperature ($T$) និង Entropy ក្នុងម៉ូដែល LLMs
មុននឹងជ្រើសរើសពាក្យបន្ទាប់ (Next Token) ម៉ូដែល LLM បម្លែងវ៉ិចទ័រពិន្ទុដើម (**Logits** $\mathbf{z} \in \mathbb{R}^{\vert V \vert}$) ទៅជារបាយប្រូបាប៊ីលីតេតាមរយៈ **Softmax with Temperature ($T > 0$)**៖

$$Q_T(w_i) = \frac{\exp(z_i / T)}{\sum_{j=1}^{\vert V \vert} \exp(z_j / T)}$$

* **$T \to 0^+$ (ទាប)៖** របាយកាន់តែស្រួច ($H(Q_T) \to 0$) ម៉ូដែលជ្រើសរើសតែពាក្យដែលមានពិន្ទុខ្ពស់បំផុត (Greedy / Deterministic — ល្អសម្រាប់សរសេរកូដ ឬគណិតវិទ្យា)។
* **$T = 1.0$ (ស្តង់ដារ)៖** របាយប្រូបាប៊ីលីតេដើមរបស់ម៉ូដែល។
* **$T > 1.0$ (ខ្ពស់)៖** របាយកាន់តែរាបស្មើខិតទៅរក Uniform ($H(Q_T) \to \ln\vert V \vert$) ធ្វើឱ្យម៉ូដែលបង្កើតអត្ថបទចម្រុះ និងច្នៃប្រឌិតខ្ពស់ (ប៉ុន្តែបើ $T$ ខ្ពស់ពេកអាចឆ្លើយរវើរវាយ/Hallucination)។

#### ៣. Perplexity ($\text{PPL}$) សម្រាប់វាយតម្លៃម៉ូដែលភាសា (LLMs)
**Perplexity** គឺជាអិចស្ប៉ូណង់ស្យែលនៃ Cross-Entropy Loss ជាមធ្យមលើលំដាប់ពាក្យប្រវែង $T$ ពាក្យ $(w_1, w_2, \dots, w_T)$៖

$$\text{PPL} = \exp\left( -\frac{1}{T} \sum_{t=1}^{T} \ln Q(w_t \mid w_{<t}) \right) = e^{H(P, Q)}$$

* **ការបកស្រាយ៖** $\text{PPL}$ តំណាងឱ្យ "ចំនួនជម្រើសពាក្យប្រហាក់ប្រហែលដែលម៉ូដែលស្ទាក់ស្ទើរនៅជំហាននីមួយៗ"។ $\text{PPL}$ កាន់តែទាប (ខិតជិត $1$) ម៉ូដែលភាសាកាន់តែឆ្លាត (ឧ. ម៉ូដែលទស្សន៍ទាយពាក្យពិតដោយប្រូបាប៊ីលីតេ $100\%$ មាន $\text{PPL} = e^0 = 1$)។

---

### ២.៣ គម្លាត Kullback-Leibler (KL Divergence) និង Jensen-Shannon Divergence

**KL Divergence** (ឬ Relative Entropy) វាស់វែងបរិមាណព័ត៌មានបន្ថែម (Extra Bits/Nats) ដែលត្រូវបាត់បង់នៅពេលយើងប្រើរបាយប្រហាក់ប្រហែល $Q$ ជំនួសឱ្យរបាយពិតប្រាកដ $P$៖

$$D_{\text{KL}}(P \parallel Q) = \sum_{i=1}^{K} P(x_i) \log\left( \frac{P(x_i)}{Q(x_i)} \right) = \sum_{i=1}^{K} P(x_i)\log P(x_i) - \sum_{i=1}^{K} P(x_i)\log Q(x_i)$$

ដោយប្រៀបធៀបនឹងនិយមន័យ Entropy និង Cross-Entropy ខាងលើ យើងទទួលបាន **សមីការគ្រឹះនៃទ្រឹស្ដីព័ត៌មាន**៖

$$H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$$

> **ហេតុអ្វីការបង្រួម Cross-Entropy Loss សមមូលនឹងការបង្រួម KL Divergence?**
> ក្នុងពេលហ្វឹកហាត់ម៉ូដែល AI របាយទិន្នន័យពិត $P$ មានតម្លៃថេរមិនអាស្រ័យលើប៉ារ៉ាម៉ែត្រ $\theta$ នៃម៉ូដែលទេ ដូច្នេះ $\nabla_\theta H(P) = \mathbf{0}$។ ហេតុនេះ៖
> $$\arg\min_\theta H(P, Q_\theta) = \arg\min_\theta \left[ H(P) + D_{\text{KL}}(P \parallel Q_\theta) \right] = \arg\min_\theta D_{\text{KL}}(P \parallel Q_\theta)$$

#### លក្ខណៈសម្បត្តិគណិតវិទ្យាស្នូលទាំង ៣ នៃ KL Divergence
1. **ភាពមិនអវិជ្ជមាន (Gibbs' Inequality)៖** $D_{\text{KL}}(P \parallel Q) \ge 0$ ជានិច្ច ហើយ $D_{\text{KL}}(P \parallel Q) = 0 \iff P(x) = Q(x)$ គ្រប់ទីកន្លែង (ដែលមានន័យថា $H(P, Q) \ge H(P)$ ជានិច្ច)។
2. **ភាពមិនស៊ីមេទ្រី (Asymmetry)៖** ជាទូទៅ $D_{\text{KL}}(P \parallel Q) \neq D_{\text{KL}}(Q \parallel P)$ និងមិនផ្ទៀងផ្ទាត់វិសមភាពត្រីកោណទេ ដូច្នេះ KL Divergence **មិនមែនជាចម្ងាយគណិតវិទ្យាពិតប្រាកដ (Not a Distance Metric)** ឡើយ។
   * **Forward KL ($D_{\text{KL}}(P \parallel Q)$ — Mean-Seeking / Mass-Covering)៖** ដាក់ទណ្ឌកម្មធ្ងន់ធ្ងរប្រសិនបើ $P(x) > 0$ ប៉ុន្តែ $Q(x) \to 0$ ដូច្នេះ $Q$ ត្រូវលាតសន្ធឹងគ្របដណ្តប់គ្រប់តំបន់ដែល $P$ មានតម្លៃ (ប្រើក្នុង MLE និង Supervised Learning)។
   * **Reverse KL ($D_{\text{KL}}(Q \parallel P)$ — Mode-Seeking)៖** ដាក់ទណ្ឌកម្មប្រសិនបើ $Q(x) > 0$ នៅតំបន់ដែល $P(x) \to 0$ ដូច្នេះ $Q$ ចាប់ផ្តោតលើកំពូល (Mode) ណាមួយនៃ $P$ (ប្រើក្នុង Variational Inference និង RLHF)។
3. **Jensen-Shannon Divergence (JSD — ទម្រង់ស៊ីមេទ្រី និងមានព្រំដែន)៖** ប្រសិនបើត្រូវការរង្វាស់ស៊ីមេទ្រីរវាង $P$ និង $Q$ គេប្រើ JSD ដោយតាងរបាយមធ្យម $M = \frac{1}{2}(P + Q)$៖
   $$\text{JSD}(P \parallel Q) = \frac{1}{2} D_{\text{KL}}(P \parallel M) + \frac{1}{2} D_{\text{KL}}(Q \parallel M)$$
   * លក្ខណៈពិសេស៖ $\text{JSD}(P \parallel Q) = \text{JSD}(Q \parallel P)$ ហើយតម្លៃតែងតែស្ថិតក្នុងចន្លោះ $[0, \ln 2]$ (ឬ $[0, 1]$ បើប្រើ $\log_2$) ហើយ $\sqrt{\text{JSD}}$ គឺជា Distance Metric ពិតប្រាកដ។

---

### ២.៤ ការប្រើប្រាស់ KL Divergence ក្នុងប្រព័ន្ធ AI ជំនាន់ថ្មី និងតារាងសង្ខេប

1. **Variational Autoencoders (VAE)៖** បង្រួម KL Divergence រវាងរបាយ Latent Gaussian $q(\mathbf{z} \mid \mathbf{x}) = \mathcal{N}(\boldsymbol{\mu}, \text{diag}(\boldsymbol{\sigma}^2))$ និង Prior ស្តង់ដារ $p(\mathbf{z}) = \mathcal{N}(\mathbf{0}, \mathbf{I})$ តាមរូបមន្តវិភាគ៖
   $$D_{\text{KL}}\big(\mathcal{N}(\boldsymbol{\mu}, \boldsymbol{\sigma}^2) \parallel \mathcal{N}(\mathbf{0}, \mathbf{I})\big) = -\frac{1}{2} \sum_{j=1}^{d} \left( 1 + \ln(\sigma_j^2) - \mu_j^2 - \sigma_j^2 \right)$$
2. **Knowledge Distillation៖** បង្រៀនម៉ូដែលតូចលឿន (Student Model $Q$) ឱ្យរៀនត្រាប់តាមរបាយ Soft Probabilities នៃម៉ូដែលធំឆ្លាត (Teacher Model $P$) ដោយបង្រួម $D_{\text{KL}}(P_T \parallel Q_T)$ នៅសីតុណ្ហភាព $T > 1$។
3. **RLHF / PPO / GRPO (ការតម្រឹមម៉ូដែល LLMs ទំនើប)៖** នៅពេលហ្វឹកហាត់ម៉ូដែលគោលនយោបាយ $\pi_\theta$ ឱ្យឆ្លើយតាមចំណង់ចំណូលចិត្តមនុស្ស ឬដោះស្រាយបញ្ហា Reasoning គេបន្ថែមតួពិន័យ $-\beta D_{\text{KL}}(\pi_\theta \parallel \pi_{\text{ref}})$ ដើម្បីការពារកុំឱ្យម៉ូដែលឃ្លាតឆ្ងាយពេកពីម៉ូដែលដើម $\pi_{\text{ref}}$ (ការពារ Reward Hacking និងការភ្លេចភាសា)។

#### តារាងសង្ខេបរង្វាស់ទ្រឹស្ដីព័ត៌មានសម្រាប់ AI

| រង្វាស់ | រូបមន្តគណិតវិទ្យា | ដែនតម្លៃ | ស៊ីមេទ្រី? | តួនាទីស្នូលក្នុង ML / Deep Learning / LLMs |
| :--- | :--- | :---: | :---: | :--- |
| **Entropy $H(P)$** | $-\sum P(x)\log P(x)$ | $[0, \log K]$ | N/A | វាស់ភាពមិនប្រាកដប្រជា, Decision Trees (Info Gain) |
| **Cross-Entropy $H(P, Q)$** | $-\sum P(x)\log Q(x)$ | $[H(P), \infty)$ | ទេ | អនុគមន៍កំហុសស្តង់ដារសម្រាប់ Classification & LLMs |
| **KL Divergence $D_{\text{KL}}(P \parallel Q)$** | $\sum P(x)\log \frac{P(x)}{Q(x)}$ | $[0, \infty)$ | ទេ | VAE, Knowledge Distillation, ការតម្រឹម LLMs (RLHF/GRPO) |
| **JS Divergence $\text{JSD}(P \parallel Q)$** | $\frac{1}{2}D_{\text{KL}}(P \parallel M) + \frac{1}{2}D_{\text{KL}}(Q \parallel M)$ | $[0, \ln 2]$ | **បាទ/ចាស** | ប្រៀបធៀបរបាយទិន្នន័យ (Data Drift Monitoring), GANs |
| **Perplexity ($\text{PPL}$)** | $\exp\big(H(P, Q)\big)$ | $[1, \infty)$ | N/A | វាយតម្លៃគុណភាពម៉ូដែលភាសា (Language Models) |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនា Entropy, Cross-Entropy, KL Divergence និង JSD ពីសូន្យជាមួយ NumPy និង SciPy

```python
import numpy as np
from scipy.special import rel_entr
from scipy.spatial.distance import jensenshannon

def shannon_entropy(p: np.ndarray, eps: float = 1e-12) -> float:
    """គណនា Shannon Entropy H(P) ជាខ្នាត Nats។"""
    p_safe = np.clip(p, eps, 1.0)
    return float(-np.sum(p * np.log(p_safe)))

def cross_entropy(p: np.ndarray, q: np.ndarray, eps: float = 1e-12) -> float:
    """គណនា Cross-Entropy H(P, Q) ជាខ្នាត Nats។"""
    q_safe = np.clip(q, eps, 1.0)
    return float(-np.sum(p * np.log(q_safe)))

def kl_divergence(p: np.ndarray, q: np.ndarray, eps: float = 1e-12) -> float:
    """គណនា KL Divergence D_KL(P || Q) ជាខ្នាត Nats។"""
    p_safe = np.clip(p, eps, 1.0)
    q_safe = np.clip(q, eps, 1.0)
    # ប្រើរបាំង p > 0 ដើម្បីអនុវត្ត 0 * log(0 / q) = 0 យ៉ាងត្រឹមត្រូវ
    mask = p > 0
    return float(np.sum(p[mask] * np.log(p_safe[mask] / q_safe[mask])))

def js_divergence(p: np.ndarray, q: np.ndarray) -> float:
    """គណនា Jensen-Shannon Divergence (ស៊ីមេទ្រី) ជាខ្នាត Nats។"""
    m = 0.5 * (p + q)
    return 0.5 * kl_divergence(p, m) + 0.5 * kl_divergence(q, m)

# របាយប្រូបាប៊ីលីតេពិត P និងរបាយទស្សន៍ទាយ Q (3 ថ្នាក់)
P = np.array([0.70, 0.20, 0.10], dtype=np.float64)
Q = np.array([0.50, 0.30, 0.20], dtype=np.float64)

h_p = shannon_entropy(P)
ce_pq = cross_entropy(P, Q)
kl_pq = kl_divergence(P, Q)
kl_qp = kl_divergence(Q, P)
jsd_pq = js_divergence(P, Q)

# ផ្ទៀងផ្ទាត់ជាមួយ SciPy (ចំណាំ៖ jensenshannon របស់ SciPy ត្រឡប់ sqrt(JSD))
scipy_kl = float(np.sum(rel_entr(P, Q)))
scipy_jsd = float(jensenshannon(P, Q) ** 2)

print("=== ១. ការគណនារង្វាស់ទ្រឹស្ដីព័ត៌មាន (Nats) ===")
print(f"Entropy H(P)              : {h_p:.6f}")
print(f"Cross-Entropy H(P, Q)     : {ce_pq:.6f}")
print(f"KL Divergence D_KL(P || Q): {kl_pq:.6f} (SciPy: {scipy_kl:.6f})")
print(f"KL Divergence D_KL(Q || P): {kl_qp:.6f} (ខុសពី D_KL(P || Q) -> មិនស៊ីមេទ្រី!)")
print(f"JS Divergence JSD(P || Q) : {jsd_pq:.6f} (SciPy: {scipy_jsd:.6f} -> ស៊ីមេទ្រី)")
print(f"ផ្ទៀងផ្ទាត់ H(P, Q) == H(P) + D_KL(P || Q): {np.isclose(ce_pq, h_p + kl_pq)}")
```

---

### ៣.២ ការប្រើប្រាស់ `nn.CrossEntropyLoss`, `F.kl_div` និង Perplexity ក្នុង PyTorch

> **វិធានបច្ចេកទេសសំខាន់បំផុតទាំង ២ ក្នុង PyTorch (ត្រូវចងចាំជានិច្ច)៖**
> 1. **`nn.CrossEntropyLoss` ទទួលយក Raw Logits** (តម្លៃមុនឆ្លងកាត់ Softmax) ព្រោះវាធ្វើ `LogSoftmax + NLLLoss` រួមគ្នាខាងក្នុងដើម្បីស្ថិរភាពតួលេខ។ **ហាមបំពាក់ Softmax មុនបញ្ជូនចូល!**
> 2. **`F.kl_div(input, target, reduction='batchmean')` ដាក់ប៉ារ៉ាម៉ែត្របញ្ច្រាសលំដាប់ពីរូបមន្តគណិតវិទ្យា៖** ដើម្បីគណនា $D_{\text{KL}}(P \parallel Q)$ ត្រូវដាក់ `input = log Q` (`F.log_softmax`) នៅទី ១ និង `target = P` (`F.softmax`) នៅទី ២។

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

# 1. Cross-Entropy Loss និង Language Model Perplexity
# ឧបមាថាជា Logits សម្រាប់លំដាប់ប្រវែង 3 Tokens ក្នុងវចនានុក្រមទំហំ 4 ពាក្យ
logits = torch.tensor([
    [2.8,  0.5, -1.0,  0.1],  # Token 1: ពាក្យពិត index 0
    [0.2,  3.2,  0.4,  0.1],  # Token 2: ពាក្យពិត index 1
    [-0.5, 0.3,  2.4,  0.0],  # Token 3: ពាក្យពិត index 2
], dtype=torch.float32)
target_token_ids = torch.tensor([0, 1, 2], dtype=torch.long)

criterion = nn.CrossEntropyLoss()
ce_loss = criterion(logits, target_token_ids)
perplexity = torch.exp(ce_loss)

print("=== ១. PyTorch Cross-Entropy Loss & LLM Perplexity ===")
print(f"Average Cross-Entropy Loss : {ce_loss.item():.4f} nats")
print(f"Language Model Perplexity  : {perplexity.item():.4f}\n")

# 2. Knowledge Distillation KL Loss: D_KL(Teacher_T || Student_T) នៅសីតុណ្ហភាព T = 2.0
teacher_logits = torch.tensor([[3.5, 1.2, 0.2], [0.5, 2.8, -0.4]])
student_logits = torch.tensor([[2.1, 1.5, 0.4], [0.8, 2.0,  0.1]])
T = 2.0

p_teacher = F.softmax(teacher_logits / T, dim=-1)          # Target P
log_q_student = F.log_softmax(student_logits / T, dim=-1)  # Input log(Q)

# reduction='batchmean' គឺជាស្តង់ដារគណិតវិទ្យាត្រឹមត្រូវបំផុត (មធ្យមភាគតាម Batch Size)
# ក្នុង Knowledge Distillation គេគុណនឹង T^2 ដើម្បីរក្សាខ្នាតក្រាដ្យង់ឱ្យស្មើដើម
kl_distill = F.kl_div(log_q_student, p_teacher, reduction="batchmean") * (T ** 2)
print("=== ២. Knowledge Distillation KL Loss ===")
print(f"Distillation KL Loss (T={T}): {kl_distill.item():.4f}")
```

---

### ៣.៣ ការពិសោធន៍ឥទ្ធិពលនៃ Softmax Temperature ($T$) លើ Entropy ក្នុងម៉ូដែល LLMs

```python
import torch
import torch.nn.functional as F

# វ៉ិចទ័រ Logits នៃពាក្យបន្ទាប់ដែលអាចកើតមាន 4 ពាក្យ (ឧ. ["AI", "ML", "Data", "Cat"])
vocab_words = ["AI", "ML", "Data", "Cat"]
raw_logits = torch.tensor([2.5, 1.5, 0.2, -1.0], dtype=torch.float32)
max_entropy = float(torch.log(torch.tensor(len(vocab_words))))

print(f"=== ឥទ្ធិពលនៃ Temperature (T) លើរបាយពាក្យ និង Entropy (Max Entropy = {max_entropy:.4f} nats) ===")
for T in [0.2, 0.5, 1.0, 2.0, 5.0]:
    probs = F.softmax(raw_logits / T, dim=0)
    ent = float(-torch.sum(probs * torch.log(probs + 1e-12)))
    probs_str = ", ".join(f"{w}:{p:.3f}" for w, p in zip(vocab_words, probs.tolist()))
    print(f"T = {T:3.1f} | Entropy = {ent:.4f} nats | Probs: [{probs_str}]")
```

* **ការសង្កេត៖** នៅពេល $T = 0.2$ ប្រូបាប៊ីលីតេស្ទើរតែទាំងអស់ ($99.3\%$) ប្រមូលផ្តុំលើពាក្យ `"AI"` ហើយ Entropy ចុះទាបណាស់ ($\approx 0.04\text{ nats}$)។ ផ្ទុយទៅវិញ នៅពេល $T = 5.0$ របាយរីករាបស្មើស្ទើរក្លាយជា Uniform Distribution ហើយ Entropy កើនឡើងជិតតម្លៃអតិបរមា ($1.34\text{ nats}$ ធៀបនឹង $\ln 4 \approx 1.386\text{ nats}$)។

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន ជំពូកទី ៣ និងផ្នែកទី ១ (Lesson 3.5, Chapter 3 & Part 1 Summary)

* **Shannon Entropy ($H(P)$)** វាស់កម្រិតភាពមិនប្រាកដប្រជានៃរបាយប្រូបាប៊ីលីតេមួយ និងជាគ្រឹះនៃ **Information Gain** ក្នុង Decision Trees។
* **Cross-Entropy ($H(P, Q)$)** គឺជាអនុគមន៍កំហុសស្តង់ដារសម្រាប់ Classification និងការហ្វឹកហាត់ LLMs (ដែលវាយតម្លៃតាម **Perplexity $= e^{H(P, Q)}$**)។
* **KL Divergence ($D_{\text{KL}}(P \parallel Q)$)** វាស់គម្លាតព័ត៌មានរវាងរបាយពីរ មានភាពមិនអវិជ្ជមាន និងមិនស៊ីមេទ្រី ភ្ជាប់តាមសមីការ $H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$ និងជាឆ្អឹងខ្នងនៃ **VAE**, **Knowledge Distillation** និង **RLHF/GRPO**។

### សង្ខេបរួមនៃផ្នែកទី ១៖ គ្រឹះគណិតវិទ្យា និងស្ថិតិសម្រាប់ AI (១០០ ម៉ោង)
ការបញ្ចប់មេរៀនទី ៣.៥ នេះ គឺជាការបិទបញ្ចប់ **ផ្នែកទី ១ ទាំងមូល ($100$ ម៉ោង)** ដែលផ្តល់នូវសសរស្តម្ភគណិតវិទ្យាទាំង $3$ សម្រាប់វិស្វកម្ម Machine Learning និងការកសាងប្រព័ន្ធ AI Agent៖
1. **ជំពូកទី ១ (ពិជគណិតលីនែអ៊ែរ — ៣៥ ម៉ោង)៖** ការតំណាងទិន្នន័យជា Tensors, ការគណនា Vectorized, Cosine Similarity (RAG), Least Squares, Eigendecomposition និង SVD (PCA/LoRA)។
2. **ជំពូកទី ២ (កាល់គុលុសពហុអថេរ និងការធ្វើឱ្យប្រសើរឡើង — ៣០ ម៉ោង)៖** វិធានច្រវាក់ (Backpropagation), Gradient/Jacobian/Hessian, Convexity, Lagrange Multipliers ($L_1/L_2$ Regularization) និង Gradient Descent ពីសូន្យ។
3. **ជំពូកទី ៣ (ប្រូបាប៊ីលីតេ និងស្ថិតិ — ៣៥ ម៉ោង)៖** ទ្រឹស្ដីបទ Bayes (Naive Bayes), របាយប្រូបាប៊ីលីតេ (Gaussian/CLT), ម៉ាទ្រីសកូវ៉ារ្យង់, MLE/MAP, ការធ្វើតេស្តសម្មតិកម្ម (A/B Testing) និងទ្រឹស្ដីព័ត៌មាន (Entropy/Cross-Entropy/KL Divergence)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវ Shannon Entropy គិតជា **Bits** ($\log_2$) នៃការបោះកាក់ $2$ ប្រភេទ៖
   * ក) កាក់ស្មើសាច់ ($P(\text{Head}) = 0.5, \; P(\text{Tail}) = 0.5$)
   * ខ) កាក់លម្អៀង ($P(\text{Head}) = 0.75, \; P(\text{Tail}) = 0.25$ ដោយប្រើ $\log_2(3) \approx 1.585$)
   * តើកាក់មួយណាមានភាពមិនប្រាកដប្រជាខ្ពស់ជាង?
2. ស្រាយបញ្ជាក់ដោយដៃនូវសមីការគ្រឹះ $H(P, Q) = H(P) + D_{\text{KL}}(P \parallel Q)$ រួចពន្យល់ពីមូលហេតុដែលការបង្រួម Cross-Entropy Loss ពេលហ្វឹកហាត់ Neural Network គឺដូចគ្នានឹងការបង្រួម KL Divergence។
3. ហេតុអ្វីបានជា **KL Divergence** មិនអាចចាត់ទុកជា "ចម្ងាយគណិតវិទ្យា (Distance Metric)" ដូច Euclidean Distance បាន? តើវាបំពានលើលក្ខខណ្ឌអ្វីខ្លះនៃ Metric ហើយតើគេប្រើរង្វាស់ណាជំនួសវិញប្រសិនបើត្រូវការភាពស៊ីមេទ្រី?
4. ម៉ូដែល LLM មួយត្រូវបានវាយតម្លៃលើសំណុំអត្ថបទ Test Set ហើយទទួលបាន Average Cross-Entropy Loss ស្មើ $2.3026\text{ nats}$ (ដោយ $\ln(10) \approx 2.3026$)។ តើ **Perplexity ($\text{PPL}$)** នៃម៉ូដែលនេះស្មើប៉ុន្មាន ហើយតួលេខនេះមានអត្ថន័យយ៉ាងដូចម្តេច?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Double-Softmax Bug ក្នុង `nn.CrossEntropyLoss`)៖** និស្សិតម្នាក់បង្កើតម៉ូដែល Neural Network ចំណាត់ថ្នាក់ $3$ ថ្នាក់ក្នុង PyTorch ប៉ុន្តែទោះបីម៉ូដែលទស្សន៍ទាយ **ត្រូវ $100\%$** ក៏ដោយ ក៏តម្លៃ Loss មិនព្រមចុះក្រោម `0.55` ទាល់តែសោះ៖

```python
import torch
import torch.nn as nn
import torch.nn.functional as F

logits = torch.tensor([[10.0, -5.0, -5.0]])  # ទស្សន៍ទាយថ្នាក់ 0 ដោយទំនុកចិត្តស្ទើរ 100%
target = torch.tensor([0])

# កំហុសរបស់និស្សិត៖ បំពាក់ Softmax មុនបញ្ជូនទៅ nn.CrossEntropyLoss!
probs = F.softmax(logits, dim=-1)
loss = nn.CrossEntropyLoss()(probs, target)
print(f"Loss: {loss.item():.4f}")  # Output: 0.5514 ជំនួសឱ្យ ~0.0000!
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដខាងលើផ្តល់ `Loss = 0.5514` ទាំងដែល `probs` គឺ `[1.0, 0.0, 0.0]`? ចូរគណនាផ្ទៀងផ្ទាត់តម្លៃ $0.5514$ នេះដោយដៃ និងកែសម្រួលកូដឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (KL Divergence អវិជ្ជមានក្នុង PyTorch `F.kl_div`)៖** និស្សិតម្នាក់គណនា $D_{\text{KL}}(P \parallel Q)$ ដោយប្រើ `F.kl_div` ប៉ុន្តែទទួលបានលទ្ធផល **អវិជ្ជមាន (`-0.6190`)** ដែលបំពានលើ Gibbs' Inequality ($D_{\text{KL}} \ge 0$)៖

```python
import torch
import torch.nn.functional as F

P = torch.tensor([[0.7, 0.2, 0.1]])
Q = torch.tensor([[0.5, 0.3, 0.2]])

kl_wrong = F.kl_div(Q, P, reduction="batchmean")
print(f"KL Divergence: {kl_wrong.item():.4f}")  # Output: -1.1707 (អវិជ្ជមាន ខុស!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `F.kl_div(Q, P, ...)` ផ្តល់តម្លៃអវិជ្ជមាន? ចូរកែសម្រួលបន្ទាត់កូដនេះឱ្យត្រឹមត្រូវតាមស្តង់ដារ PyTorch។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនា Information Gain សម្រាប់ Decision Tree)៖**
   * ឱ្យ Parent Node $S$ មាន $10$ គំរូ៖ $6$ គំរូជា Class `1` និង $4$ គំរូជា Class `0`។
   * លក្ខណៈពិសេស $A$ បំបែកទិន្នន័យជា $2$ មែក៖ មែកឆ្វេង ($4$ គំរូ៖ `1` ចំនួន $4$, `0` ចំនួន $0$) និងមែកស្តាំ ($6$ គំរូ៖ `1` ចំនួន $2$, `0` ចំនួន $4$)។
   * លក្ខណៈពិសេស $B$ បំបែកទិន្នន័យជា $2$ មែក៖ មែកឆ្វេង ($5$ គំរូ៖ `1` ចំនួន $3$, `0` ចំនួន $2$) និងមែកស្តាំ ($5$ គំរូ៖ `1` ចំនួន $3$, `0` ចំនួន $2$)។
   * សរសេរអនុគមន៍ Python `information_gain(parent_counts, children_counts)` គណនា **Entropy** និង **Information Gain** (គិតជា **Bits**) សម្រាប់លក្ខណៈពិសេសទាំងពីរ រួចកំណត់ថាតើ Decision Tree នឹងជ្រើសរើសបំបែកតាម $A$ ឬ $B$។
2. **លំហាត់ទី ២ (ផ្ទៀងផ្ទាត់រូបមន្ត VAE Analytical KL Divergence តាម Monte Carlo Simulation)៖**
   * ឱ្យរបាយ Latent Gaussian $1\text{D}$ $q(z) = \mathcal{N}(\mu = 1.5, \sigma^2 = 0.64)$ (ពោលគឺ $\sigma = 0.8$) និង Prior ស្តង់ដារ $p(z) = \mathcal{N}(0, 1)$។
   * **ភារកិច្ចទី ១៖** គណនា $D_{\text{KL}}(q \parallel p)$ តាមរូបមន្តវិភាគ VAE៖ $-\frac{1}{2}(1 + \ln(\sigma^2) - \mu^2 - \sigma^2)$។
   * **ភារកិច្ចទី ២៖** ផ្ទៀងផ្ទាត់រូបមន្តនេះតាម **Monte Carlo Simulation** ដោយទាញសំណាក $N = 200,000$ ចំណុចពី $z_i \sim q(z)$ រួចគណនាមធ្យមភាគ $\frac{1}{N}\sum_{i=1}^{N} [\ln q(z_i) - \ln p(z_i)]$ ដោយប្រើ `scipy.stats.norm.logpdf` ហើយប្រៀបធៀបលទ្ធផលទាំងពីរ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ការគណនា Shannon Entropy (គិតជា Bits)៖
   * **ក) កាក់ស្មើសាច់ ($0.5, 0.5$)៖**
     $$H = -\big(0.5 \log_2(0.5) + 0.5 \log_2(0.5)\big) = -\big(0.5(-1) + 0.5(-1)\big) = 1.000\text{ bit}$$
   * **ខ) កាក់លម្អៀង ($0.75, 0.25$)៖**
     $$H = -\left(\frac{3}{4}\log_2\frac{3}{4} + \frac{1}{4}\log_2\frac{1}{4}\right) = -\left(\frac{3}{4}(\log_2 3 - 2) + \frac{1}{4}(-2)\right) \approx -(0.75(-0.415) - 0.5) \approx 0.811\text{ bits}$$
   * **សន្និដ្ឋាន៖** កាក់ស្មើសាច់មានភាពមិនប្រាកដប្រជាខ្ពស់ជាង ($1.000 > 0.811\text{ bits}$)។
2. ការស្រាយបញ្ជាក់៖
   $$H(P) + D_{\text{KL}}(P \parallel Q) = -\sum_{x} P(x)\log P(x) + \sum_{x} P(x)\log\frac{P(x)}{Q(x)} = -\sum_{x} P(x)\log P(x) + \sum_{x} P(x)\log P(x) - \sum_{x} P(x)\log Q(x) = -\sum_{x} P(x)\log Q(x) = H(P, Q)$$
   ដោយសាររបាយស្លាកពិត $P$ មានតម្លៃថេរមិនអាស្រ័យលើទម្ងន់ម៉ូដែល $\theta$ នោះ $H(P)$ ជាចំនួនថេរ ($\nabla_\theta H(P) = 0$) ដូច្នេះការបង្រួម $H(P, Q_\theta)$ ផ្តល់ប៉ារ៉ាម៉ែត្រ $\theta^*$ ដូចគ្នាបេះបិទនឹងការបង្រួម $D_{\text{KL}}(P \parallel Q_\theta)$។
3. KL Divergence បំពានលើលក្ខខណ្ឌ $2$ នៃ Distance Metric គឺ៖ **(១) ភាពស៊ីមេទ្រី** ($D_{\text{KL}}(P \parallel Q) \neq D_{\text{KL}}(Q \parallel P)$) និង **(២) វិសមភាពត្រីកោណ** (Triangle Inequality)។ ប្រសិនបើត្រូវការរង្វាស់ស៊ីមេទ្រី គេប្រើ **Jensen-Shannon Divergence (JSD)** (ឬ $\sqrt{\text{JSD}}$ ដែលជា Metric ពិតប្រាកដ)។
4. $\text{PPL} = \exp(2.3026) \approx 10.0$។ អត្ថន័យ៖ ជាមធ្យម នៅរាល់ជំហានទស្សន៍ទាយពាក្យបន្ទាប់ ម៉ូដែល LLM នេះមានភាពស្ទាក់ស្ទើរស្មើនឹងការជ្រើសរើសដោយចៃដន្យក្នុងចំណោមពាក្យចំនួន $10$ ពាក្យ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Double-Softmax)៖** `nn.CrossEntropyLoss` អនុវត្ត `Softmax` នៅខាងក្នុងម្តងទៀតទៅលើវ៉ិចទ័រ `probs = [1.0, 0.0, 0.0]`។ លទ្ធផលនៃ Softmax លើកទី $2$ ត្រង់ថ្នាក់ទី $0$ គឺ៖
   $$p_0^{(2)} = \frac{e^{1.0}}{e^{1.0} + e^{0.0} + e^{0.0}} = \frac{2.7183}{4.7183} \approx 0.5761 \implies \text{Loss} = -\ln(0.5761) \approx 0.5514$$
   * **កូដកែសម្រួល៖** បញ្ជូន Raw `logits` ដោយផ្ទាល់ទៅក្នុង `nn.CrossEntropyLoss`៖
     ```python
     loss = nn.CrossEntropyLoss()(logits, target)  # Output: ~0.0000
     ```
2. **ករណីទី ២ (`F.kl_div` ខ្វះ `log`)៖** អនុគមន៍ `F.kl_div(input, target)` រំពឹងថា `input` គឺជា **Log-Probabilities ($\ln Q$)** ដូច្នេះវាគណនា $\sum P(\ln P - \text{input})$។ ការបញ្ជូន `Q` (ប្រូបាប៊ីលីតេវិជ្ជមាន) ជំនួសឱ្យ `torch.log(Q)` (ចំនួនអវិជ្ជមាន) ធ្វើឱ្យរូបមន្តគណនា $\sum P(\ln P - Q)$ ដែលចេញលទ្ធផលអវិជ្ជមានខុសគណិតវិទ្យា។
   * **កូដកែសម្រួល៖** `kl_correct = F.kl_div(torch.log(Q), P, reduction="batchmean")` (ផ្តល់ `0.0853` ត្រឹមត្រូវ)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from scipy import stats

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Information Gain សម្រាប់ Decision Tree (Bits) ---
def entropy_bits(counts: list[int]) -> float:
    total = sum(counts)
    if total == 0:
        return 0.0
    probs = np.array([c / total for c in counts if c > 0], dtype=np.float64)
    return float(-np.sum(probs * np.log2(probs)))

def information_gain(parent_counts: list[int], children_counts: list[list[int]]) -> float:
    total_n = sum(parent_counts)
    h_parent = entropy_bits(parent_counts)
    weighted_h_children = sum((sum(child) / total_n) * entropy_bits(child) for child in children_counts)
    return h_parent - weighted_h_children

parent = [6, 4]
split_A = [[4, 0], [2, 4]]  # Feature A
split_B = [[3, 2], [3, 2]]  # Feature B

ig_A = information_gain(parent, split_A)
ig_B = information_gain(parent, split_B)

print("=== Lab 1: Decision Tree Information Gain (Bits) ===")
print(f"Parent Entropy H(S)      : {entropy_bits(parent):.4f} bits")
print(f"Information Gain (Feat A): {ig_A:.4f} bits")
print(f"Information Gain (Feat B): {ig_B:.4f} bits")
print(f"--> Decision Tree ជ្រើសរើសបំបែកតាម៖ {'Feature A' if ig_A > ig_B else 'Feature B'}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ VAE Gaussian KL Divergence (Analytical vs Monte Carlo) ---
mu_q, sigma_q = 1.5, 0.8
var_q = sigma_q ** 2

# 1. រូបមន្តវិភាគ VAE: -0.5 * (1 + ln(sigma^2) - mu^2 - sigma^2)
kl_analytical = float(-0.5 * (1.0 + np.log(var_q) - mu_q**2 - var_q))

# 2. ផ្ទៀងផ្ទាត់ដោយ Monte Carlo Sampling: E_{z ~ q}[ln q(z) - ln p(z)]
rng = np.random.default_rng(42)
z_samples = rng.normal(loc=mu_q, scale=sigma_q, size=200_000)
log_q = stats.norm.logpdf(z_samples, loc=mu_q, scale=sigma_q)
log_p = stats.norm.logpdf(z_samples, loc=0.0, scale=1.0)
kl_monte_carlo = float(np.mean(log_q - log_p))

print("=== Lab 2: VAE Gaussian KL Divergence D_KL(N(1.5, 0.64) || N(0, 1)) ===")
print(f"Analytical Formula  : {kl_analytical:.6f} nats")
print(f"Monte Carlo (200k)  : {kl_monte_carlo:.6f} nats")
print(f"Absolute Difference : {abs(kl_analytical - kl_monte_carlo):.2e} nats")
```