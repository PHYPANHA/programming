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

### មេរៀនទី ៣.២៖ អថេរចៃដន្យ និងរបាយប្រូបាប៊ីលីតេ
*(Random Variables and Probability Distributions: Gaussian, Bernoulli, Binomial, and Poisson)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, SciPy (`scipy.stats`), PyTorch

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **បែងចែកឱ្យបានច្បាស់លាស់** រវាង **អថេរចៃដន្យដាច់ (Discrete Random Variables)** និង **អថេរចៃដន្យជាប់ (Continuous Random Variables)** ព្រមទាំងពន្យល់ពីតួនាទី និងភាពខុសគ្នារវាង **PMF**, **PDF** និង **CDF**។
2. **គណនាតម្លៃរំពឹងទុក (Expectation $\mathbb{E}[X]$) និងវ៉ារ្យង់ (Variance $\text{Var}(X)$)** ព្រមទាំងវិភាគលក្ខណៈសម្បត្តិនៃរបាយប្រូបាប៊ីលីតេសំខាន់ៗទាំង $4$ គឺ **Bernoulli**, **Binomial**, **Poisson** និង **Gaussian (Normal)** រួមទាំងការតភ្ជាប់ទៅនឹងប្រព័ន្ធ AI។
3. **ពន្យល់ពីទ្រឹស្ដីបទលីមីតកណ្តាល (Central Limit Theorem — CLT)**, **វិធាន 68–95–99.7** និងមូលហេតុដែលរបាយ Gaussian ជាឆ្អឹងខ្នងនៃ Machine Learning និង Deep Learning។
4. **សរសេរកូដ Python ដោយប្រើ SciPy, NumPy និង PyTorch** ដើម្បីគណនាប្រូបាប៊ីលីតេ បង្កើតទិន្នន័យសំណាក (Sampling), ផ្ទៀងផ្ទាត់ CLT, កំណត់ទម្ងន់ដំបូង (Weight Initialization) និងអនុវត្ត Dropout / Reparameterization Trick ក្នុងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

នៅក្នុងមេរៀនទី ៣.១ យើងបានសិក្សាពីប្រូបាប៊ីលីតេនៃព្រឹត្តិការណ៍នីមួយៗដាច់ដោយឡែក។ ដើម្បីធ្វើការគណនាស្ថិតិ និងបង្កើតម៉ូដែល AI ប្រកបដោយប្រសិទ្ធភាព យើងត្រូវបម្លែងលទ្ធផលនៃការពិសោធន៍ចៃដន្យទៅជាតួលេខតាមរយៈ **អថេរចៃដន្យ (Random Variables)** និងសិក្សាពីលំនាំនៃការបែងចែកប្រូបាប៊ីលីតេរបស់វាហៅថា **របាយប្រូបាប៊ីលីតេ (Probability Distributions)**។

---

### ២.១ អថេរចៃដន្យ និងអនុគមន៍របាយ (Random Variables, PMF, PDF, CDF)

**អថេរចៃដន្យ (Random Variable $X$)** គឺជាអនុគមន៍ $X: \Omega \to \mathbb{R}$ ដែលភ្ជាប់លទ្ធផលនីមួយៗក្នុងលំហសំណាក $\Omega$ ទៅនឹងចំនួនពិតមួយ។ អថេរចៃដន្យចែកជា $2$ ប្រភេទស្នូល៖

#### ១. អថេរចៃដន្យដាច់ (Discrete Random Variable) និង PMF
ទទួលតម្លៃដែលអាចរាប់បាន (ឧ. ចំនួនដងចេញក្បាល, ចំនួនសំណើ API ក្នុង $1$ វិនាទី, លេខថ្នាក់ $y \in \{0, 1, 2\}$)។ វាត្រូវបានកំណត់ដោយ **អនុគមន៍ម៉ាសប្រូបាប៊ីលីតេ (Probability Mass Function — PMF)**៖

$$p(x) = P(X = x), \qquad \text{ដែល } 0 \le p(x) \le 1 \text{ និង } \sum_{x} p(x) = 1$$

#### ២. អថេរចៃដន្យជាប់ (Continuous Random Variable) និង PDF
ទទួលគ្រប់តម្លៃចំនួនពិតក្នុងចន្លោះណាមួយ (ឧ. កម្ពស់, សីតុណ្ហភាព, ពេលវេលាឆ្លើយតប Latency, តម្លៃទម្ងន់ម៉ូដែល)។ វាត្រូវបានកំណត់ដោយ **អនុគមន៍ដង់ស៊ីតេប្រូបាប៊ីលីតេ (Probability Density Function — PDF)** $f(x)$៖

$$f(x) \ge 0, \qquad \int_{-\infty}^{+\infty} f(x)\,dx = 1, \qquad \text{និង } P(a \le X \le b) = \int_{a}^{b} f(x)\,dx$$

> **ចំណាំគណិតវិទ្យាដ៏សំខាន់បំផុតអំពី PDF៖**
> 1. សម្រាប់អថេរជាប់ ប្រូបាប៊ីលីតេត្រង់ចំណុចជាក់លាក់តែមួយ **តែងតែស្មើសូន្យ** ($P(X = c) = \int_c^c f(x)\,dx = 0$) ដូច្នេះ $P(a \le X \le b) = P(a < X < b)$។
> 2. តម្លៃដង់ស៊ីតេ $f(x)$ **មិនមែនជាប្រូបាប៊ីលីតេទេ** ហើយវា **អាចធំជាង $1$ បាន** ដរាបណាផ្ទៃក្រឡាសរុបក្រោមខ្សែកោងស្មើ $1$ (ឧ. របាយ Uniform លើ $[0, 0.5]$ មាន $f(x) = 2$)។

#### ៣. អនុគមន៍របាយបង្គរ (Cumulative Distribution Function — CDF)
អនុវត្តបានទាំងលើអថេរដាច់ និងអថេរជាប់ ដោយផ្តល់ប្រូបាប៊ីលីតេដែល $X$ មានតម្លៃតូចជាង ឬស្មើ $x$៖

$$F(x) = P(X \le x) = \begin{cases} \sum_{t \le x} p(t) & \text{(អថេរដាច់)} \\ \int_{-\infty}^{x} f(t)\,dt & \text{(អថេរជាប់)} \end{cases}$$

* **លក្ខណៈសម្បត្តិ៖** $F(x)$ ជាអនុគមន៍មិនចុះ (Non-decreasing), $\lim_{x \to -\infty} F(x) = 0$, $\lim_{x \to +\infty} F(x) = 1$ និងសម្រាប់អថេរជាប់ $F'(x) = f(x)$ ព្រមទាំង $P(a < X \le b) = F(b) - F(a)$។

#### ៤. តម្លៃរំពឹងទុក (Expectation) និងវ៉ារ្យង់ (Variance)
* **តម្លៃរំពឹងទុក ($\mu = \mathbb{E}[X]$)៖** ជាមធ្យមភាគទម្ងន់ទ្រឹស្តីនៃគ្រប់តម្លៃអាចកើតមាន៖
  $$\mathbb{E}[X] = \sum_{x} x\,p(x) \quad \text{(ដាច់)} \qquad \text{ឬ} \qquad \mathbb{E}[X] = \int_{-\infty}^{+\infty} x\,f(x)\,dx \quad \text{(ជាប់)}$$
  *លក្ខណៈលីនែអ៊ែរ (Linearity of Expectation)៖* $\mathbb{E}[aX + bY + c] = a\mathbb{E}[X] + b\mathbb{E}[Y] + c$ *(ពិតជានិច្ច ទោះបី $X$ និង $Y$ មិនឯករាជ្យពីគ្នាក៏ដោយ)*។
* **វ៉ារ្យង់ ($\sigma^2 = \text{Var}(X)$)៖** វាស់កម្រិតពង្រាយជុំវិញតម្លៃមធ្យម៖
  $$\text{Var}(X) = \mathbb{E}\left[(X - \mu)^2\right] = \mathbb{E}[X^2] - (\mathbb{E}[X])^2$$
  *លក្ខណៈសំខាន់៖* $\text{Var}(aX + b) = a^2\text{Var}(X)$ និងបើ $X \perp Y$ (ឯករាជ្យពីគ្នា) នោះ $\text{Var}(X + Y) = \text{Var}(X) + \text{Var}(Y)$។ គម្លាតស្តង់ដារគឺ $\sigma = \sqrt{\text{Var}(X)}$។

---

### ២.២ របាយប្រូបាប៊ីលីតេដាច់សំខាន់ៗ (Discrete Probability Distributions)

#### ១. របាយ Bernoulli — $X \sim \text{Bernoulli}(p)$
តំណាងឱ្យការពិសោធន៍តែ **$1$ ដង** ដែលមានលទ្ធផលតែ $2$ ប៉ុណ្ណោះគឺ "ជោគជ័យ" ($X = 1$ ដោយប្រូបាប៊ីលីតេ $p \in [0, 1]$) ឬ "បរាជ័យ" ($X = 0$ ដោយប្រូបាប៊ីលីតេ $1 - p$)៖

$$P(X = k) = p^k (1 - p)^{1 - k}, \qquad k \in \{0, 1\}$$

* **មធ្យម និងវ៉ារ្យង់៖** $\mathbb{E}[X] = p$ | $\text{Var}(X) = p(1 - p)$
* **ការប្រើប្រាស់ក្នុង AI៖** មូលដ្ឋាននៃ **Binary Classification** (Logistic Regression, Binary Cross-Entropy Loss) និង **Dropout Layer** (បិទ ឬបើកណឺរ៉ូននីមួយៗដោយចៃដន្យពេលហ្វឹកហាត់ Deep Neural Networks)។
* *(ការពង្រីកពហុថ្នាក់៖ **Categorical / Multinoulli Distribution** ប្រើសម្រាប់ Multi-Class Classification និងការជ្រើសរើស Token បន្ទាប់ក្នុងម៉ូដែល LLMs)*។

#### ២. របាយ Binomial — $X \sim \text{Binomial}(n, p)$
តំណាងឱ្យចំនួនដងដែលទទួលបានជោគជ័យ ($k$) ក្នុងចំណោមការពិសោធន៍ Bernoulli **ឯករាជ្យចំនួន $n$ ដង** ដែលមានប្រូបាប៊ីលីតេជោគជ័យដូចគ្នា $p$៖

$$P(X = k) = \binom{n}{k} p^k (1 - p)^{n - k} = \frac{n!}{k!(n - k)!} p^k (1 - p)^{n - k}, \qquad k \in \{0, 1, \dots, n\}$$

* **មធ្យម និងវ៉ារ្យង់៖** $\mathbb{E}[X] = np$ | $\text{Var}(X) = np(1 - p)$
* **ការប្រើប្រាស់ក្នុង AI៖** ការវិភាគអត្រាចុចផ្សព្វផ្សាយ (CTR), ការធ្វើតេស្ត A/B Testing និងការគណនាប្រូបាប៊ីលីតេនៃចំនួនការទស្សន៍ទាយត្រឹមត្រូវក្នុង Test Set ទំហំ $n$។

#### ៣. របាយ Poisson — $X \sim \text{Poisson}(\lambda)$
តំណាងឱ្យចំនួនព្រឹត្តិការណ៍ដែលកើតឡើងដោយឯករាជ្យក្នុងចន្លោះពេលវេលា ឬទីតាំងកំណត់មួយ ដោយស្គាល់អត្រាកើតឡើងជាមធ្យម $\lambda > 0$៖

$$P(X = k) = \frac{\lambda^k e^{-\lambda}}{k!}, \qquad k = 0, 1, 2, \dots$$

* **មធ្យម និងវ៉ារ្យង់៖** $\mathbb{E}[X] = \lambda$ | $\text{Var}(X) = \lambda$ *(លក្ខណៈពិសេស៖ មធ្យមស្មើនឹងវ៉ារ្យង់)*។
* **ទំនាក់ទំនងជាមួយ Binomial (Poisson Limit Theorem)៖** នៅពេល $n$ ធំខ្លាំង ($n \ge 100$) និង $p$ តូចខ្លាំង ($p \le 0.05$) របាយ $\text{Binomial}(n, p)$ អាចប៉ាន់ស្មានបានយ៉ាងសុក្រឹតដោយ $\text{Poisson}(\lambda = np)$។
* **ការប្រើប្រាស់ក្នុង AI៖** ការព្យាករណ៍ចំនួនសំណើ API / AI Agent Traffic ក្នុងមួយវិនាទី, ចំនួនកំហុសប្រព័ន្ធក្នុងមួយថ្ងៃ និង Poisson Regression។

---

### ២.៣ របាយ Gaussian (Normal Distribution) និងរបាយជាប់សំខាន់ៗ

#### ១. របាយ Uniform — $X \sim \mathcal{U}(a, b)$
គ្រប់តម្លៃទាំងអស់ក្នុងចន្លោះ $[a, b]$ មានដង់ស៊ីតេស្មើគ្នា៖ $f(x) = \frac{1}{b - a}$ ចំពោះ $a \le x \le b$ ដោយ $\mathbb{E}[X] = \frac{a+b}{2}$ និង $\text{Var}(X) = \frac{(b-a)^2}{12}$។ ប្រើក្នុង Random Hyperparameter Search និង Xavier Uniform Weight Initialization។

#### ២. របាយ Gaussian (Normal Distribution) — $X \sim \mathcal{N}(\mu, \sigma^2)$
ជារបាយជាប់ដែលមានរាងដូចជួងស៊ីមេទ្រី (Bell Curve) និងសំខាន់បំផុតក្នុងវិទ្យាសាស្ត្រទិន្នន័យ កំណត់ដោយប៉ារ៉ាម៉ែត្រ $2$ គឺ **មធ្យម ($\mu \in \mathbb{R}$)** និង **វ៉ារ្យង់ ($\sigma^2 > 0$)**៖

$$f(x \mid \mu, \sigma^2) = \frac{1}{\sqrt{2\pi\sigma^2}} \exp\left( -\frac{(x - \mu)^2}{2\sigma^2} \right)$$

* **របាយណម៉ាល់ស្តង់ដារ (Standard Normal Distribution)៖** ករណី $\mu = 0, \sigma = 1$ តាងដោយ $Z \sim \mathcal{N}(0, 1)$។ គ្រប់អថេរ Gaussian $X \sim \mathcal{N}(\mu, \sigma^2)$ អាចបម្លែងជា $Z$-Score តាមរូបមន្ត៖
  $$Z = \frac{X - \mu}{\sigma} \sim \mathcal{N}(0, 1)$$
* **វិធាន 68–95–99.7 (Empirical Rule)៖**
  * $\approx 68.27\%$ នៃទិន្នន័យស្ថិតក្នុងចន្លោះ $[\mu - \sigma, \; \mu + \sigma]$
  * $\approx 95.45\%$ នៃទិន្នន័យស្ថិតក្នុងចន្លោះ $[\mu - 2\sigma, \; \mu + 2\sigma]$
  * $\approx 99.73\%$ នៃទិន្នន័យស្ថិតក្នុងចន្លោះ $[\mu - 3\sigma, \; \mu + 3\sigma]$
* **របាយ Gaussian ពហុអថេរ (Multivariate Gaussian — $\mathbf{x} \sim \mathcal{N}(\boldsymbol{\mu}, \mathbf{\Sigma})$)៖** ក្នុងលំហ $d$ វិមាត្រ របាយ Gaussian ត្រូវបានកំណត់ដោយវ៉ិចទ័រមធ្យម $\boldsymbol{\mu} \in \mathbb{R}^d$ និងម៉ាទ្រីសកូវ៉ារ្យង់ $\mathbf{\Sigma} \in \mathbb{R}^{d \times d}$ (Positive Definite)៖
  $$f(\mathbf{x} \mid \boldsymbol{\mu}, \mathbf{\Sigma}) = \frac{1}{(2\pi)^{d/2} \vert\mathbf{\Sigma}\vert^{1/2}} \exp\left( -\frac{1}{2} (\mathbf{x} - \boldsymbol{\mu})^T \mathbf{\Sigma}^{-1} (\mathbf{x} - \boldsymbol{\mu}) \right)$$
  *(ជាគ្រឹះនៃ Gaussian Mixture Models (GMM), Variational Autoencoders (VAE) និង Diffusion Models សម្រាប់បង្កើតរូបភាព)*។

---

### ២.៤ ទ្រឹស្ដីបទលីមីតកណ្តាល (Central Limit Theorem — CLT)

> **ទ្រឹស្ដីបទលីមីតកណ្តាល (CLT)៖**
> ឱ្យ $X_1, X_2, \dots, X_n$ ជាសំណាកអថេរចៃដន្យឯករាជ្យ និងមានរបាយដូចគ្នា (**i.i.d.**) ទាញចេញពីរបាយប្រូបាប៊ីលីតេ **ណាមួយក៏ដោយ** (មិនចាំបាច់ជា Gaussian ទេ ដូចជា Uniform, Exponential ឬ Bernoulli) ដែលមានមធ្យម $\mu$ និងវ៉ារ្យង់កំណត់ $\sigma^2 < \infty$។ នៅពេលទំហំសំណាក $n$ ធំល្មម (ជាទូទៅ $n \ge 30$) របាយនៃមធ្យមភាគសំណាក $\bar{X}_n = \frac{1}{n}\sum_{i=1}^{n} X_i$ នឹងខិតទៅជិត **របាយ Gaussian** ជានិច្ច៖
> $$\bar{X}_n \approx \mathcal{N}\left(\mu, \; \frac{\sigma^2}{n}\right) \iff \frac{\bar{X}_n - \mu}{\sigma / \sqrt{n}} \xrightarrow{d} \mathcal{N}(0, 1)$$

* **ហេតុអ្វី CLT មានសារៈសំខាន់ខ្លាំងក្នុងវិទ្យាសាស្ត្រទិន្នន័យ និង AI?**
  1. វាពន្យល់ពីមូលហេតុដែលសំឡេងរំខានធម្មជាតិ (Measurement Noise) ដែលកើតពីផលបូកនៃកត្តាតូចៗឯករាជ្យជាច្រើនតែងតែមានរាងជារបាយ Gaussian។
  2. វាផ្តល់គ្រឹះគណិតវិទ្យាសម្រាប់ការគណនា **ចន្លោះទំនុកចិត្ត (Confidence Intervals)** និង **ការធ្វើតេស្តសម្មតិកម្ម (Hypothesis Testing / A/B Testing)** ទោះបីយើងមិនស្គាល់របាយដើមនៃទិន្នន័យក៏ដោយ។

### ២.៥ តារាងសង្ខេបរបាយប្រូបាប៊ីលីតេ និងការប្រើប្រាស់ស្នូលក្នុង AI

| របាយប្រូបាប៊ីលីតេ | ប្រភេទ | ប៉ារ៉ាម៉ែត្រ | មធ្យម $\mathbb{E}[X]$ | វ៉ារ្យង់ $\text{Var}(X)$ | ការប្រើប្រាស់ស្នូលក្នុង ML / Deep Learning |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Bernoulli** | ដាច់ | $p \in [0, 1]$ | $p$ | $p(1 - p)$ | Binary Classification, Dropout Layer Mask |
| **Binomial** | ដាច់ | $n \in \mathbb{N}, p$ | $np$ | $np(1 - p)$ | A/B Testing, Click-Through Rate, Model Accuracy |
| **Poisson** | ដាច់ | $\lambda > 0$ | $\lambda$ | $\lambda$ | API Request Rate, Event Count Prediction |
| **Uniform** | ជាប់ | $a < b$ | $\frac{a+b}{2}$ | $\frac{(b-a)^2}{12}$ | Random Search, Xavier Uniform Initialization |
| **Gaussian** | ជាប់ | $\mu, \sigma^2$ | $\mu$ | $\sigma^2$ | Regression Noise, He/Kaiming Init, VAE, Diffusion Models |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនា PMF, PDF, CDF, Survival Function និង PPF ជាមួយ `scipy.stats`

បណ្ណាល័យ `scipy.stats` ប្រើវិធីសាស្ត្រស្តង់ដារឯកភាពគ្នាសម្រាប់គ្រប់របាយប្រូបាប៊ីលីតេ៖
* `.pmf(k)` / `.pdf(x)`៖ តម្លៃម៉ាស ឬដង់ស៊ីតេប្រូបាប៊ីលីតេ។
* `.cdf(x)`៖ ប្រូបាប៊ីលីតេបង្គរ $P(X \le x)$។
* `.sf(x)` (Survival Function)៖ $P(X > x) = 1 - F(x)$ (សុក្រឹតជាង `1 - cdf(x)` ពេលប្រូបាប៊ីលីតេតូចខ្លាំង)។
* `.ppf(q)` (Percent Point Function / Inverse CDF)៖ រកតម្លៃ $x$ ដែល $P(X \le x) = q$។
* `.rvs(size=...)`៖ បង្កើតទិន្នន័យសំណាកចៃដន្យ (Random Variates)។

```python
import numpy as np
from scipy import stats

# 1. Binomial Distribution: ម៉ូដែល AI មានភាពត្រឹមត្រូវ p = 0.80 លើសំណួរឯករាជ្យ n = 10
n, p = 10, 0.80
p_exact_8 = stats.binom.pmf(k=8, n=n, p=p)            # P(X = 8)
p_at_least_8 = 1.0 - stats.binom.cdf(k=7, n=n, p=p)   # P(X >= 8) = 1 - P(X <= 7)
p_at_least_8_sf = stats.binom.sf(k=7, n=n, p=p)       # P(X > 7) == P(X >= 8)
print(f"Binomial(10, 0.8) -> P(X=8): {p_exact_8:.4f} | P(X>=8): {p_at_least_8:.4f} (sf: {p_at_least_8_sf:.4f})")

# 2. Poisson Distribution: ម៉ាស៊ីនមេ AI ទទួលសំណើជាមធ្យម lambda = 4.0 ក្នុង ១ នាទី
lam = 4.0
p_zero = stats.poisson.pmf(k=0, mu=lam)               # P(X = 0)
p_more_than_6 = stats.poisson.sf(k=6, mu=lam)         # P(X > 6) = P(X >= 7)
print(f"Poisson(lambda=4) -> P(X=0): {p_zero:.4f} | P(X>6) : {p_more_than_6:.4f}")

# 3. Gaussian Distribution: ពិន្ទុប្រឡង X ~ N(mu=70, sigma^2=100 => sigma=10)
# ប្រយ័ត្នសំខាន់៖ ប៉ារ៉ាម៉ែត្រ scale ក្នុង scipy.stats.norm គឺជា Standard Deviation (sigma) មិនមែន Variance ទេ!
mu, sigma = 70.0, 10.0
p_60_to_80 = stats.norm.cdf(80, loc=mu, scale=sigma) - stats.norm.cdf(60, loc=mu, scale=sigma)
top_5_cutoff = stats.norm.ppf(0.95, loc=mu, scale=sigma)
print(f"Gaussian(70, 10^2)-> P(60<=X<=80): {p_60_to_80 * 100:.2f}% | Top 5% Score Cutoff: {top_5_cutoff:.2f}")
```

---

### ៣.២ ការផ្ទៀងផ្ទាត់ទ្រឹស្ដីបទលីមីតកណ្តាល (CLT) តាម Monte Carlo Simulation

ឧទាហរណ៍នេះទាញសំណាកពីរបាយ **Exponential** (ដែលមានរាងទេរខ្លាំង មិនមែនជា Gaussian ទាល់តែសោះ) រួចផ្ទៀងផ្ទាត់ថារបាយនៃមធ្យមភាគសំណាក $\bar{X}_n$ ក្លាយជា Gaussian $\mathcal{N}(\mu, \sigma^2 / n)$៖

```python
import numpy as np
from scipy import stats

rng = np.random.default_rng(42)

# របាយដើម Exponential(scale=2.0) មានមធ្យមពិត mu = 2.0 និងគម្លាតស្តង់ដារពិត sigma = 2.0 (Skewed ខ្លាំង)
true_mu, true_sigma = 2.0, 2.0
num_trials = 10_000
sample_size = 50  # n = 50 >= 30

# បង្កើតម៉ាទ្រីស (10000, 50) រួចគណនាមធ្យមភាគតាមជួរដេកនីមួយៗ
raw_samples = rng.exponential(scale=true_mu, size=(num_trials, sample_size))
sample_means = np.mean(raw_samples, axis=1)

# តម្លៃទ្រឹស្តីតាម CLT
clt_mean = true_mu
clt_std = true_sigma / np.sqrt(sample_size)

# ផ្ទៀងផ្ទាត់ Skewness (Exponential ដើមមាន Skewness = 2.0 ចំណែក Gaussian មាន Skewness ≈ 0.0)
print("=== ផ្ទៀងផ្ទាត់ Central Limit Theorem (Exponential -> Gaussian) ===")
print(f"Raw Data Skewness     : {stats.skew(raw_samples.ravel()):.4f} (Expected: ~2.0000)")
print(f"Sample Means Skewness : {stats.skew(sample_means):.4f} (ខិតជិត 0.0 ដូច Gaussian!)")
print(f"Empirical Mean vs CLT : {np.mean(sample_means):.4f} vs {clt_mean:.4f}")
print(f"Empirical Std  vs CLT : {np.std(sample_means, ddof=1):.4f} vs {clt_std:.4f}")
```

---

### ៣.៣ ការប្រើប្រាស់របាយប្រូបាប៊ីលីតេក្នុង Deep Learning (PyTorch)

កូដខាងក្រោមបង្ហាញពីការអនុវត្តជាក់ស្តែងទាំង $3$ នៃរបាយ Gaussian និង Bernoulli ក្នុងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត៖

```python
import math
import torch

torch.manual_seed(42)

# 1. He / Kaiming Normal Weight Initialization សម្រាប់ ReLU Layer: W ~ N(0, 2 / fan_in)
fan_in, fan_out = 256, 128
he_std = math.sqrt(2.0 / fan_in)
W = torch.randn(fan_out, fan_in) * he_std
print(f"1. He Initialization -> Target Std: {he_std:.4f} | Actual Std: {W.std().item():.4f}")

# 2. Inverted Dropout Layer ពីសូន្យដោយប្រើរបាយ Bernoulli (keep_prob = 0.8)
activations = torch.ones((4, 1000))  # Batch=4, 1000 ណឺរ៉ូន
keep_prob = 0.8
mask = torch.bernoulli(torch.full_like(activations, keep_prob))
# ចែកនឹង keep_prob ដើម្បីរក្សាតម្លៃរំពឹងទុក E[out] == E[activations] ឱ្យនៅដដែល
dropped_out = (activations * mask) / keep_prob
print(f"2. Inverted Dropout  -> Active Ratio: {mask.mean().item()*100:.1f}% | Mean Output: {dropped_out.mean().item():.4f} (Target: 1.0)")

# 3. Reparameterization Trick ក្នុង Variational Autoencoder (VAE)
# ជំនួសឱ្យការទាញ z ~ N(mu, sigma^2) ដោយផ្ទាល់ (ដែលធ្វើឱ្យដាច់ Gradient)
# យើងទាញ epsilon ~ N(0, 1) រួចគណនា z = mu + sigma * epsilon
mu_z = torch.tensor([1.5, -0.5], requires_grad=True)
log_var_z = torch.tensor([0.0, -1.0], requires_grad=True)
std_z = torch.exp(0.5 * log_var_z)

epsilon = torch.randn_like(std_z)
z = mu_z + std_z * epsilon
z.sum().backward()  # អាចគណនា Gradient ធៀបនឹង mu_z និង log_var_z បានយ៉ាងរលូន!
print(f"3. VAE Reparameterization -> z: {z.detach().round(decimals=3).tolist()} | d(sum z)/d(mu): {mu_z.grad.tolist()}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **អថេរចៃដន្យដាច់** ប្រើ **PMF** ($P(X = x)$) ចំណែក **អថេរចៃដន្យជាប់** ប្រើ **PDF** ($f(x)$ ដែលអាចធំជាង $1$ បាន ហើយប្រូបាប៊ីលីតេត្រូវគណនាជាផ្ទៃក្រឡាអាំងតេក្រាល ឬតាម **CDF** $F(x) = P(X \le x)$)។
* **Bernoulli ($p$)**, **Binomial ($n, p$)** និង **Poisson ($\lambda$)** ជារបាយដាច់ស្នូលសម្រាប់គំរូទិន្នន័យជោគជ័យ/បរាជ័យ ការធ្វើតេស្ត A/B និងចំនួនព្រឹត្តិការណ៍តាមពេលវេលា។
* **របាយ Gaussian ($\mathcal{N}(\mu, \sigma^2)$)** និង **ទ្រឹស្ដីបទលីមីតកណ្តាល (CLT)** គឺជាឆ្អឹងខ្នងនៃស្ថិតិ និង Deep Learning ដែលប្រើប្រាស់ចាប់ពី Linear Regression Noise និង Weight Initialization រហូតដល់ Variational Autoencoders និង Diffusion Models។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីមូលហេតុដែលតម្លៃអនុគមន៍ដង់ស៊ីតេ $f(x)$ (PDF) នៃរបាយ Gaussian $\mathcal{N}(0, 0.1^2)$ ត្រង់ $x = 0$ មានតម្លៃ $f(0) = \frac{1}{\sqrt{2\pi}(0.1)} \approx 3.99 > 1$ ដោយមិនបំពានលើស្វ័យសត្យប្រូបាប៊ីលីតេ $P(A) \le 1$។
2. ម៉ាស៊ីនមេ (Server) នៃប្រព័ន្ធ AI Agent មួយទទួលបានសំណើអ្នកប្រើប្រាស់ជាមធ្យម $\lambda = 3$ សំណើក្នុងមួយវិនាទី (តាមរបាយ Poisson)។ ចូរគណនាដោយដៃ (ទុកជាតម្លៃ $e^{-3} \approx 0.0498$) នូវ៖
   * ក) ប្រូបាប៊ីលីតេដែលគ្មានសំណើណាមួយចូលមកសោះក្នុង $1$ វិនាទី ($P(X = 0)$)។
   * ខ) ប្រូបាប៊ីលីតេដែលមានសំណើយ៉ាងហោចណាស់ $1$ ក្នុង $1$ វិនាទី ($P(X \ge 1)$)។
   * គ) ប្រូបាប៊ីលីតេដែលមានសំណើចំនួន $2$ គត់ក្នុង $1$ វិនាទី ($P(X = 2)$)។
3. ឧបមាថាពិន្ទុប្រឡង IQ ដើរតាមរបាយ Gaussian $X \sim \mathcal{N}(\mu = 100, \sigma^2 = 15^2)$។ ប្រើ **វិធាន 68–95–99.7** ដើម្បីប៉ាន់ស្មានដោយដៃនូវប្រូបាប៊ីលីតេ $P(85 \le X \le 130)$ ដោយមិនប្រើម៉ាស៊ីនគិតលេខ។
4. ហេតុអ្វីបានជានៅក្នុងស្រទាប់ **Inverted Dropout** (ផ្នែក ៣.៣) បន្ទាប់ពីគុណតម្លៃណឺរ៉ូននឹង Bernoulli Mask (`keep_prob = p`) យើងត្រូវ **ចែកនឹង `p`** ក្នុងពេលហ្វឹកហាត់? ចូរស្រាយបញ្ជាក់ដោយប្រើលក្ខណៈលីនែអ៊ែរនៃតម្លៃរំពឹងទុក $\mathbb{E}[\cdot]$។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (កំហុសប៉ារ៉ាម៉ែត្រ `scale` ក្នុង `scipy.stats.norm`)៖** វិស្វករម្នាក់ចង់បង្កើតទិន្នន័យសំណាកពីរបាយ Gaussian ដែលមានមធ្យម $\mu = 50$ និង **វ៉ារ្យង់ $\sigma^2 = 16$** ប៉ុន្តែនៅពេលពិនិត្យលទ្ធផល វ៉ារ្យង់ពិតប្រាកដនៃទិន្នន័យចេញមកប្រហែល `256` ជំនួសឱ្យ `16`៖

```python
import numpy as np
from scipy.stats import norm

mu = 50
variance = 16
samples = norm.rvs(loc=mu, scale=variance, size=100_000, random_state=42)
print(f"Sample Variance: {np.var(samples, ddof=1):.2f}")  # Output: ~256.00 (ខុសពី 16!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `np.var(samples)` ចេញតម្លៃប្រហែល `256` ជំនួសឱ្យ `16`? ចូរកែសម្រួលបន្ទាត់កូដ `norm.rvs(...)` ឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (Off-By-One Bug លើ Discrete CDF)៖** និស្សិតម្នាក់ចង់គណនាប្រូបាប៊ីលីតេដែលការបោះកាក់ស្មើសាច់ $10$ ដង ចេញក្បាល **យ៉ាងហោចណាស់ $6$ ដង** ($P(X \ge 6)$) ដោយប្រើ `1 - stats.binom.cdf(6, n=10, p=0.5)` ប៉ុន្តែចម្លើយដែលទទួលបាន (`0.1719`) តូចជាងចម្លើយពិតប្រាកដ (`0.3770`)៖

```python
from scipy import stats

p_wrong = 1.0 - stats.binom.cdf(6, n=10, p=0.5)
print(f"Calculated P(X >= 6): {p_wrong:.4f}")  # Output: 0.1719 (ខុស!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `1.0 - stats.binom.cdf(6, ...)` មិនស្មើនឹង $P(X \ge 6)$ សម្រាប់អថេរចៃដន្យដាច់? តើវាបានគណនាប្រូបាប៊ីលីតេអ្វីពិតប្រាកដ ហើយត្រូវកែយ៉ាងដូចម្តេច?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការផ្ទៀងផ្ទាត់ការប៉ាន់ស្មាន Binomial ដោយ Poisson និង Gaussian)៖**
   * ឱ្យ $X \sim \text{Binomial}(n = 1000, p = 0.005)$។
   * ប្រើ `scipy.stats` ដើម្បីគណនាប្រូបាប៊ីលីតេពិត $P(X \le 7)$ និង $P(X = 5)$ តាមរបាយ Binomial។
   * គណនាប្រូបាប៊ីលីតេដដែលនេះដោយប្រើការប៉ាន់ស្មានតាមរបាយ **Poisson** ($\lambda = np = 5$) រួចរកកំហុសដាច់ខាត (Absolute Error) រវាងរបាយទាំងពីរ។
   * សាកល្បងម្តងទៀតសម្រាប់ $Y \sim \text{Binomial}(n = 100, p = 0.5)$ ដោយប្រៀបធៀប $P(Y \le 55)$ ជាមួយការប៉ាន់ស្មានដោយរបាយ **Gaussian** ($\mu = np, \sigma = \sqrt{np(1-p)}$ ជាមួយ Continuity Correction $55.5$)។
2. **លំហាត់ទី ២ (ការពិសោធន៍ទំហំសំណាក $n$ ក្នុងទ្រឹស្ដីបទលីមីតកណ្តាល — CLT Convergence)៖**
   * ជ្រើសរើសរបាយដើមដែលមានរាងដាច់ជា $2$ តម្លៃគឺ $\text{Bernoulli}(p = 0.2)$ (មាន $\mu = 0.2, \sigma = \sqrt{0.2 \times 0.8} = 0.4$)។
   * ធ្វើ Simulation ចំនួន $10,000$ ដងសម្រាប់ទំហំសំណាក $n \in \{2, 10, 30, 100\}$។
   * ចំពោះតម្លៃ $n$ នីមួយៗ ចូរគណនា **Mean**, **Std** (ប្រៀបធៀបនឹង $\sigma / \sqrt{n}$), **Skewness** និង **p-value នៃការធ្វើតេស្ត Normality (`stats.normaltest`)** ដើម្បីសង្កេតមើលពីរបៀបដែលរបាយមធ្យមភាគសំណាកវិវត្តទៅជារបាយ Gaussian នៅពេល $n$ កើនឡើង។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. តម្លៃ $f(x)$ គឺជា **ដង់ស៊ីតេប្រូបាប៊ីលីតេ (Probability Density — ប្រូបាប៊ីលីតេក្នុងមួយឯកតាប្រវែង)** មិនមែនជាប្រូបាប៊ីលីតេទេ។ នៅពេលគម្លាតស្តង់ដារតូច ($\sigma = 0.1$) ទិន្នន័យប្រមូលផ្តុំគ្នាយ៉ាងណែនក្នុងចន្លោះតូចចង្អៀតជុំវិញ $0$ (ប្រហែល $[-0.3, 0.3]$) ដូច្នេះកម្ពស់ខ្សែកោងត្រូវឡើងខ្ពស់លើស $1$ ដើម្បីឱ្យ **ផ្ទៃក្រឡាសរុបក្រោមខ្សែកោង** $\int_{-\infty}^{\infty} f(x)\,dx$ រក្សាបានស្មើ $1$។ ប្រូបាប៊ីលីតេលើចន្លោះណាមួយ $P(a \le X \le b) = \int_a^b f(x)\,dx$ នៅតែស្ថិតក្នុង $[0, 1]$ ជានិច្ច។
2. ចំពោះ $X \sim \text{Poisson}(\lambda = 3)$៖
   * **ក)** $P(X = 0) = \frac{3^0 e^{-3}}{0!} = e^{-3} \approx 0.0498$ ($4.98\%$)
   * **ខ)** $P(X \ge 1) = 1 - P(X = 0) = 1 - e^{-3} \approx 0.9502$ ($95.02\%$)
   * **គ)** $P(X = 2) = \frac{3^2 e^{-3}}{2!} = \frac{9}{2} e^{-3} = 4.5 \times 0.0498 \approx 0.2240$ ($22.40\%$)
3. ចំពោះ $X \sim \mathcal{N}(\mu = 100, \sigma = 15)$៖
   * $85 = 100 - 15 = \mu - 1\sigma$ និង $130 = 100 + 30 = \mu + 2\sigma$។
   * ដោយសារខ្សែកោង Gaussian ស៊ីមេទ្រីជុំវិញ $\mu = 100$៖
     * $P(85 \le X \le 100) = \frac{68.27\%}{2} \approx 34.13\%$ (ឬ $\approx 34\%$)
     * $P(100 \le X \le 130) = \frac{95.45\%}{2} \approx 47.72\%$ (ឬ $\approx 47.5\%$)
   * ដូច្នេះ $P(85 \le X \le 130) \approx 34.13\% + 47.72\% = 81.85\%$ (ឬ $81.5\%$ តាមតម្លៃប្រហាក់ប្រហែល 68–95)។
4. តាង $a$ ជាតម្លៃ Activation និង $M \sim \text{Bernoulli}(p)$ ជា Dropout Mask (ដែល $\mathbb{E}[M] = p$)។ ប្រសិនបើមិនចែកនឹង $p$ តម្លៃរំពឹងទុកក្នុងពេលហ្វឹកហាត់គឺ $\mathbb{E}[a \cdot M] = a \cdot \mathbb{E}[M] = p \cdot a$ ដែលខុសពីតម្លៃពេល Inference (ដែលប្រើគ្រប់ណឺរ៉ូនទាំងអស់គឺ $a$)។ ដោយចែកនឹង $p$ ក្នុងពេលហ្វឹកហាត់ (**Inverted Dropout**)៖
   $$\mathbb{E}\left[\frac{a \cdot M}{p}\right] = \frac{a}{p} \cdot \mathbb{E}[M] = \frac{a}{p} \cdot p = a$$
   ដូច្នេះ យើងមិនចាំបាច់កែសម្រួលទម្ងន់ម៉ូដែលនៅពេល Test / Inference ឡើយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** ប៉ារ៉ាម៉ែត្រ `scale` នៃ `scipy.stats.norm` តំណាងឱ្យ **គម្លាតស្តង់ដារ ($\sigma$)** មិនមែនវ៉ារ្យង់ ($\sigma^2$) ទេ។ ការដាក់ `scale = 16` បង្កើតរបាយដែលមានវ៉ារ្យង់ $\sigma^2 = 16^2 = 256$។
   * កូដកែសម្រួល៖ `samples = norm.rvs(loc=mu, scale=np.sqrt(variance), size=100_000, random_state=42)`។
2. **ករណីទី ២៖** ចំពោះអថេរដាច់ `cdf(6)` គណនា $P(X \le 6)$ ដែល **រាប់បញ្ចូលទាំង $X = 6$**។ ដូច្នេះ `1 - cdf(6)` គណនា $P(X > 6) = P(X \ge 7)$ (បាត់តម្លៃ $P(X = 6)$)។
   * កូដកែសម្រួល៖ `p_correct = 1.0 - stats.binom.cdf(5, n=10, p=0.5)` ឬ `stats.binom.sf(5, n=10, p=0.5)` (ផ្តល់ `0.3770` ត្រឹមត្រូវ)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from scipy import stats

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ការប៉ាន់ស្មាន Binomial ដោយ Poisson និង Gaussian ---
print("=== Lab 1A: Binomial(n=1000, p=0.005) vs Poisson(lambda=5) ===")
n1, p1 = 1000, 0.005
lam = n1 * p1

b_le7 = stats.binom.cdf(7, n=n1, p=p1)
p_le7 = stats.poisson.cdf(7, mu=lam)
b_eq5 = stats.binom.pmf(5, n=n1, p=p1)
p_eq5 = stats.poisson.pmf(5, mu=lam)

print(f"P(X <= 7) -> Binomial: {b_le7:.6f} | Poisson: {p_le7:.6f} | Abs Error: {abs(b_le7 - p_le7):.2e}")
print(f"P(X =  5) -> Binomial: {b_eq5:.6f} | Poisson: {p_eq5:.6f} | Abs Error: {abs(b_eq5 - p_eq5):.2e}")

print("\n=== Lab 1B: Binomial(n=100, p=0.5) vs Gaussian (with Continuity Correction) ===")
n2, p2 = 100, 0.5
mu_g = n2 * p2
sigma_g = np.sqrt(n2 * p2 * (1.0 - p2))

b_le55 = stats.binom.cdf(55, n=n2, p=p2)
g_le55_raw = stats.norm.cdf(55.0, loc=mu_g, scale=sigma_g)
g_le55_cc = stats.norm.cdf(55.5, loc=mu_g, scale=sigma_g)  # Continuity correction (+0.5)

print(f"Exact Binomial P(Y <= 55)     : {b_le55:.6f}")
print(f"Gaussian Raw (55.0)           : {g_le55_raw:.6f} | Error: {abs(b_le55 - g_le55_raw):.2e}")
print(f"Gaussian Continuity Corr(55.5): {g_le55_cc:.6f} | Error: {abs(b_le55 - g_le55_cc):.2e}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ CLT Convergence លើ Bernoulli(p=0.2) ---
print("=== Lab 2: CLT Convergence from Bernoulli(p=0.2) ===")
rng = np.random.default_rng(42)
p_bern = 0.2
sigma_bern = np.sqrt(p_bern * (1.0 - p_bern))
trials = 10_000

for n in [2, 10, 30, 100]:
    samples = rng.binomial(n=1, p=p_bern, size=(trials, n))
    means = np.mean(samples, axis=1)
    emp_mean = float(np.mean(means))
    emp_std = float(np.std(means, ddof=1))
    theo_std = sigma_bern / np.sqrt(n)
    skew_val = float(stats.skew(means))
    _, norm_p = stats.normaltest(means)
    print(
        f"n={n:3d} | Mean: {emp_mean:.4f} | Std: {emp_std:.4f} (Theo: {theo_std:.4f}) | "
        f"Skew: {skew_val:6.3f} | Normaltest p-val: {norm_p:.4f}"
    )
```