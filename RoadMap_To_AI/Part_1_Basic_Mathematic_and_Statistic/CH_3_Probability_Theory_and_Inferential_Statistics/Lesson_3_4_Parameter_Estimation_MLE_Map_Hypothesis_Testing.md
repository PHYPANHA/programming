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

### មេរៀនទី ៣.៤៖ ការប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រ និងការធ្វើតេស្តសម្មតិកម្ម
*(Parameter Estimation: MLE, MAP, Hypothesis Testing, and p-values)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, SciPy (`scipy.optimize`, `scipy.stats`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ និងគណនាការប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រតាមវិធី Maximum Likelihood Estimation (MLE)** ព្រមទាំងបង្ហាញពីទំនាក់ទំនងគណិតវិទ្យាដ៏ស៊ីជម្រៅរវាងការបង្រួម **Negative Log-Likelihood (NLL)** និងអនុគមន៍កំហុស **MSE / Cross-Entropy** ក្នុង Machine Learning និង Deep Learning។
2. **ប្រៀបធៀប MLE ជាមួយ Maximum A Posteriori (MAP)** និងស្រាយបញ្ជាក់ពីរបៀបដែលការដាក់របាយជំនឿដើម (**Gaussian Prior / Laplace Prior**) ក្នុង MAP ក្លាយទៅជាបច្ចេកទេស **$L_2$ / $L_1$ Regularization** ដើម្បីទប់ស្កាត់ Overfitting។
3. **រៀបចំ និងអនុវត្តដំណើរការការធ្វើតេស្តសម្មតិកម្មស្ថិតិ (Statistical Hypothesis Testing)** ដោយកំណត់សម្មតិកម្មសូន្យ ($H_0$), សម្មតិកម្មជំនួស ($H_1$), កម្រិតន័យសំខាន់ ($\alpha$), តម្លៃ **$p$-value**, ការបែងចែក **Type I / Type II Error**, **Effect Size (Cohen's $d$)**, **ចន្លោះទំនុកចិត្ត ($95\%$ CI)** និងការការពារបញ្ហា **Multiple Testing ($p$-hacking)**។
4. **សរសេរកូដ Python ដោយប្រើ NumPy និង SciPy (`scipy.optimize`, `scipy.stats`)** ដើម្បីដោះស្រាយបញ្ហាប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រ និងអនុវត្តការធ្វើតេស្តប្រៀបធៀបប្រសិទ្ធភាពម៉ូដែល AI (Model Evaluation & A/B Testing) ប្រកបដោយវិទ្យាសាស្ត្រ។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

នៅក្នុងស្ថិតិសន្និដ្ឋាន (Inferential Statistics) និង Machine Learning យើងមានសំណុំទិន្នន័យសង្កេត $\mathcal{D} = \{x_1, x_2, \dots, x_n\}$ ដែលទាញចេញពីរបាយប្រូបាប៊ីលីតេមិនស្គាល់ប៉ារ៉ាម៉ែត្រ $\theta$។ ភារកិច្ចស្នូលរបស់វិស្វករ AI មានពីរ៖
1. **ការប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រ (Parameter Estimation)៖** ស្វែងរកតម្លៃប៉ារ៉ាម៉ែត្រ $\hat{\theta}$ ល្អបំផុតដែលពន្យល់ទិន្នន័យ $\mathcal{D}$ បានត្រឹមត្រូវបំផុត (**MLE** និង **MAP**)។
2. **ការធ្វើតេស្តសម្មតិកម្ម (Hypothesis Testing)៖** ផ្ទៀងផ្ទាត់ដោយភស្តុតាងស្ថិតិថាតើការកែលម្អម៉ូដែល AI ថ្មី (ឬ Prompt ថ្មី) ពិតជាមានប្រសិទ្ធភាពល្អជាងម៉ូដែលចាស់មែន ឬគ្រាន់តែជាភាពចៃដន្យនៃសំណាក។

---

### ២.១ ការប៉ាន់ស្មានអតិបរមា Likelihood (Maximum Likelihood Estimation — MLE)

**MLE** គឺជាវិធីសាស្ត្រតាមទស្សនៈ Frequentist ដែលស្វែងរកតម្លៃប៉ារ៉ាម៉ែត្រ $\hat{\theta}_{\text{MLE}}$ ដែលធ្វើឱ្យប្រូបាប៊ីលីតេ (ឬដង់ស៊ីតេ) នៃការសង្កេតឃើញទិន្នន័យ $\mathcal{D}$ (**Likelihood Function**) មានតម្លៃ **ខ្ពស់បំផុត**។

ក្រោមសម្មតិកម្មថាគំរូទិន្នន័យទាំង $n$ ឯករាជ្យ និងមានរបាយដូចគ្នា (**i.i.d.** — Independent and Identically Distributed) អនុគមន៍ Likelihood កំណត់ដោយ៖

$$L(\theta; \mathcal{D}) = P(\mathcal{D} \mid \theta) = \prod_{i=1}^{n} P(x_i \mid \theta)$$

ដើម្បីជៀសវាងបញ្ហា Floating-Point Underflow ពីការគុណតួលេខតូចៗជាច្រើន និងដើម្បីឱ្យងាយស្រួលធ្វើដេរីវេ គេបំពាក់លោការីតធម្មជាតិ (**Log-Likelihood** $\ell(\theta) = \ln L(\theta; \mathcal{D})$) ព្រោះ $\ln(\cdot)$ ជាអនុគមន៍កើនដាច់ខាតដែលរក្សាទីតាំងអតិបរមាដដែល។ ក្នុងការហ្វឹកហាត់ម៉ូដែល AI គេនិយមបម្លែងបញ្ហារកអតិបរមាទៅជាការបង្រួម **Negative Log-Likelihood (NLL)**៖

$$\hat{\theta}_{\text{MLE}} = \arg\max_{\theta} \sum_{i=1}^{n} \ln P(x_i \mid \theta) = \arg\min_{\theta} \underbrace{\left( -\sum_{i=1}^{n} \ln P(x_i \mid \theta) \right)}_{\text{Negative Log-Likelihood (NLL)}}$$

#### ឧទាហរណ៍ការគណនា MLE សម្រាប់របាយ Gaussian $\mathcal{N}(\mu, \sigma^2)$
សម្រាប់សំណាក i.i.d. $x_1, \dots, x_n \sim \mathcal{N}(\mu, \sigma^2)$ យើងមាន Log-Likelihood៖

$$\ell(\mu, \sigma^2) = -\frac{n}{2}\ln(2\pi) - \frac{n}{2}\ln(\sigma^2) - \frac{1}{2\sigma^2}\sum_{i=1}^{n}(x_i - \mu)^2$$

ដាក់ដេរីវេដោយផ្នែកស្មើសូន្យ ($\frac{\partial \ell}{\partial \mu} = 0$ និង $\frac{\partial \ell}{\partial \sigma^2} = 0$) យើងទទួលបាន៖

$$\hat{\mu}_{\text{MLE}} = \frac{1}{n}\sum_{i=1}^{n} x_i = \bar{x}, \qquad \hat{\sigma}^2_{\text{MLE}} = \frac{1}{n}\sum_{i=1}^{n} (x_i - \bar{x})^2$$

*(ចំណាំ៖* $\hat{\sigma}^2_{\text{MLE}}$ *ចែកនឹង* $n$ *ដូច្នេះវាជា Biased Estimator បន្តិចធៀបនឹង Sample Variance* $s^2$ *ដែលចែកនឹង* $n - 1$*)*។

#### ទំនាក់ទំនងស្នូលរវាង MLE និងអនុគមន៍កំហុសក្នុង Machine Learning
1. **Linear Regression (MSE Loss)៖** បើសន្មតថាទិន្នន័យគោលដៅមានសំឡេងរំខាន Gaussian ពោលគឺ $y_i \mid \mathbf{x}_i \sim \mathcal{N}(\mathbf{w}^T\mathbf{x}_i, \sigma^2)$ នោះ៖
   $$-\ln P(\mathbf{y} \mid \mathbf{X}, \mathbf{w}) = \frac{1}{2\sigma^2}\sum_{i=1}^{n}(y_i - \mathbf{w}^T\mathbf{x}_i)^2 + \text{const}$$
   ដូច្នេះ **ការបង្រួម Negative Log-Likelihood សមមូលទាំងស្រុងនឹងការបង្រួម Mean Squared Error (MSE)**។
2. **Logistic Regression & Deep Learning (Cross-Entropy Loss)៖** បើសន្មតថា $y_i \mid \mathbf{x}_i \sim \text{Bernoulli}(\hat{p}_i)$ នោះ៖
   $$-\ln P(\mathbf{y} \mid \mathbf{X}, \mathbf{w}) = -\sum_{i=1}^{n} \left[ y_i \ln(\hat{p}_i) + (1 - y_i)\ln(1 - \hat{p}_i) \right]$$
   ដែលជាអនុគមន៍កំហុស **Binary Cross-Entropy Loss** តែម្តង (និង **Categorical Cross-Entropy** សម្រាប់ពហុថ្នាក់)។

---

### ២.២ ការប៉ាន់ស្មានអតិបរមា Posterior (Maximum A Posteriori — MAP)

ដែនកំណត់ដ៏សំខាន់នៃ MLE គឺវាពឹងផ្អែកទាំងស្រុងលើទិន្នន័យសំណាក ដូច្នេះនៅពេលទិន្នន័យមានចំនួនតិច វាងាយ **Overfit** ខ្លាំង (ឧទាហរណ៍៖ បោះកាក់ $5$ ដង ចេញក្បាលទាំង $5$ ដង $\implies \hat{p}_{\text{MLE}} = \frac{5}{5} = 1.0$ ដែលអះអាងថាកាក់នោះគ្មានឱកាសចេញកន្ទុយទាល់តែសោះ)។

**MAP** កែលម្អលើ MLE ដោយប្រើ **ទ្រឹស្ដីបទ Bayes** ដើម្បីបញ្ចូល **របាយជំនឿដើម (Prior Distribution $P(\theta)$)** ទៅលើប៉ារ៉ាម៉ែត្រ $\theta$៖

$$\hat{\theta}_{\text{MAP}} = \arg\max_{\theta} P(\theta \mid \mathcal{D}) = \arg\max_{\theta} \frac{P(\mathcal{D} \mid \theta) P(\theta)}{P(\mathcal{D})} = \arg\max_{\theta} \left[ \underbrace{\sum_{i=1}^{n} \ln P(x_i \mid \theta)}_{\text{Log-Likelihood}} + \underbrace{\ln P(\theta)}_{\text{Log-Prior}} \right]$$

#### ការស្រាយបញ្ជាក់ទំនាក់ទំនងរវាង MAP និង $L_2$ / $L_1$ Regularization
នៅក្នុង Linear Regression ដែលមានសំឡេងរំខាន $y_i \sim \mathcal{N}(\mathbf{w}^T\mathbf{x}_i, \sigma^2)$ ប្រសិនបើយើងដាក់ **Gaussian Prior** លើវ៉ិចទ័រទម្ងន់ $\mathbf{w} \sim \mathcal{N}(\mathbf{0}, \tau^2 \mathbf{I})$ (ជំនឿដើមថាទម្ងន់គួរតែមានតម្លៃតូចៗជិតសូន្យ) នោះការបង្រួម Negative Log-Posterior ផ្តល់៖

$$\hat{\mathbf{w}}_{\text{MAP}} = \arg\min_{\mathbf{w}} \left[ \frac{1}{2\sigma^2} \|\mathbf{y} - \mathbf{X}\mathbf{w}\|_2^2 + \frac{1}{2\tau^2} \|\mathbf{w}\|_2^2 \right] = \arg\min_{\mathbf{w}} \left[ \|\mathbf{y} - \mathbf{X}\mathbf{w}\|_2^2 + \lambda \|\mathbf{w}\|_2^2 \right]$$

ដែល $\lambda = \frac{\sigma^2}{\tau^2}$។ នេះគឺជា **$L_2$ Regularization (Ridge Regression)** បេះបិទ!
* បើ $\tau^2$ តូច (ជឿជាក់ខ្លាំងថាទម្ងន់ត្រូវតូចជិតសូន្យ) $\implies \lambda$ ធំ (Regularization ខ្លាំង)។
* ដូចគ្នាដែរ ប្រសិនបើយើងដាក់ **Laplace Prior** ($P(w_j) = \frac{1}{2b}\exp(-\frac{|w_j|}{b})$) លើ $\mathbf{w}$ នោះ $-\ln P(\mathbf{w}) \propto \|\mathbf{w}\|_1$ ដែលនាំទៅរក **$L_1$ Regularization (Lasso Regression)**។

#### តារាងប្រៀបធៀប MLE និង MAP

| លក្ខណៈវិនិច្ឆ័យ | MLE (Maximum Likelihood) | MAP (Maximum A Posteriori) |
| :--- | :--- | :--- |
| **សមីការគោលដៅ** | $\arg\max_\theta P(\mathcal{D} \mid \theta)$ | $\arg\max_\theta P(\mathcal{D} \mid \theta) P(\theta)$ |
| **ទស្សនៈស្ថិតិ** | Frequentist (ពឹងតែលើទិន្នន័យ) | Bayesian (ផ្សំទិន្នន័យ + ជំនឿដើម Prior) |
| **សមមូលក្នុង ML** | Loss ធម្មតា (MSE, Cross-Entropy) | Loss + Regularization ($L_2$ សម្រាប់ Gaussian, $L_1$ សម្រាប់ Laplace) |
| **ឥរិយាបថពេល $n$ តូច** | ងាយ Overfit (វ៉ារ្យង់ខ្ពស់) | ធន់នឹង Overfitting (Prior ជួយទប់លំនឹង) |
| **ឥរិយាបថពេល $n \to \infty$** | រួមគ្នាទៅតម្លៃពិត $\theta^*$ | រួមគ្នាទៅដូច MLE (ទិន្នន័យគ្របដណ្តប់ Prior) |
| **ករណីពិសេស** | ជាករណីពិសេសនៃ MAP ពេលប្រើ Uniform Prior | ជាទម្រង់ទូទៅជាង MLE |

---

### ២.៣ ការធ្វើតេស្តសម្មតិកម្មស្ថិតិ (Statistical Hypothesis Testing)

ការធ្វើតេស្តសម្មតិកម្មគឺជាក្របខ័ណ្ឌវិទ្យាសាស្ត្រសម្រាប់ធ្វើការសម្រេចចិត្តដោយផ្អែកលើទិន្នន័យសំណាក (ឧទាហរណ៍៖ តើម៉ូដែល AI ជំនាន់ថ្មីពិតជាឆ្លើយលឿនជាង ឬត្រឹមត្រូវជាងម៉ូដែលចាស់មែន ឬគ្រាន់តែជាភាពចៃដន្យ?)។ ដំណើរការស្តង់ដារមាន $4$ ជំហាន៖

1. **កំណត់សម្មតិកម្មទាំងពីរ៖**
   * **សម្មតិកម្មសូន្យ ($H_0$ — Null Hypothesis)៖** សន្មតថា *គ្មានភាពខុសគ្នា* ឬ *គ្មានឥទ្ធិពល* (ឧ. $\mu_{\text{new}} = \mu_{\text{old}}$)។
   * **សម្មតិកម្មជំនួស ($H_1$ ឬ $H_a$ — Alternative Hypothesis)៖** អ្វីដែលយើងចង់ស្វែងរកភស្តុតាងបញ្ជាក់៖
     * *Two-Tailed Test (ស្តង់ដារប្រុងប្រយ័ត្ន)៖* $H_1: \mu_{\text{new}} \neq \mu_{\text{old}}$ (ពិនិត្យភាពខុសគ្នាទាំងសងខាង)។
     * *One-Tailed Test៖* $H_1: \mu_{\text{new}} > \mu_{\text{old}}$ ឬ $\mu_{\text{new}} < \mu_{\text{old}}$ (ប្រើតែពេលមានហេតុផលច្បាស់លាស់ជាមុន)។
2. **កំណត់កម្រិតន័យសំខាន់ ($\alpha$ — Significance Level)៖** ជាកម្រិតហានិភ័យអតិបរមាដែលយើងអាចទទួលយកបានចំពោះការបដិសេធ $H_0$ ដោយខុសឆ្គង (ស្តង់ដារទូទៅគឺ $\alpha = 0.05$ ឬ $\alpha = 0.01$ សម្រាប់ប្រព័ន្ធវេជ្ជសាស្ត្រ/ហិរញ្ញវត្ថុ)។
3. **ជ្រើសរើសតេស្តស្ថិតិ (Test Statistic) និងគណនាតម្លៃ $p$-value៖**

| ប្រភេទតេស្តស្ថិតិ | ពេលណាត្រូវប្រើ? | ឧទាហរណ៍ក្នុងវិស្វកម្ម AI |
| :--- | :--- | :--- |
| **Welch's Two-Sample $t$-test** | ប្រៀបធៀបមធ្យមភាគនៃក្រុមឯករាជ្យ $2$ (មិនចាំបាច់សន្មតវ៉ារ្យង់ស្មើគ្នា) | ប្រៀបធៀប Latency នៃ AI Agent A និង B លើអ្នកប្រើប្រាស់ $2$ ក្រុមផ្សេងគ្នា |
| **Paired $t$-test** | ប្រៀបធៀបមធ្យមភាគនៃការវាស់ $2$ ដងលើ **សំណាកដូចគ្នា** | ប្រៀបធៀបពិន្ទុ F1-Score នៃម៉ូដែល $2$ លើ **10-Fold Cross-Validation ដូចគ្នា** |
| **Chi-Square Test ($\chi^2$)** | ប្រៀបធៀបប្រេកង់ ឬអត្រាភាគរយនៃទិន្នន័យជាប្រភេទ (Categorical) | A/B Testing លើអត្រាចុច Like / Conversion Rate នៃ Prompt A និង B |
| **Mann-Whitney $U$ Test** | ជំនួស $t$-test ពេលទិន្នន័យមានភាពទេរខ្លាំង ឬមាន Outliers ច្រើន (Non-parametric) | ប្រៀបធៀបពេលវេលាឆ្លើយតប API ដែលមានកន្ទុយវែងខ្លាំង (Heavy-tailed Latency) |

4. **ធ្វើសេចក្តីសម្រេចចិត្តដោយប្រៀបធៀប $p$-value ជាមួយ $\alpha$៖**
   * បើ **$p\text{-value} < \alpha$** $\implies$ **បដិសេធ $H_0$ (Reject $H_0$)**៖ មានភស្តុតាងស្ថិតិគ្រប់គ្រាន់បង្ហាញថាភាពខុសគ្នាមានន័យសំខាន់ (**Statistically Significant**)។
   * បើ **$p\text{-value} \ge \alpha$** $\implies$ **មិនអាចបដិសេធ $H_0$ (Fail to Reject $H_0$)**៖ មិនមានភស្តុតាងគ្រប់គ្រាន់ដើម្បីបញ្ជាក់ភាពខុសគ្នាទេ *(ចំណាំ៖ យើងមិននិយាយថា "ទទួលយក $H_0$ ថាពិត $100\%$" ទេ)*។

---

### ២.៤ តម្លៃ $p$-value, កំហុស Type I / Type II, Effect Size និងការការពារ $p$-hacking

#### ១. និយមន័យត្រឹមត្រូវនៃ $p$-value
**$p$-value** គឺជាប្រូបាប៊ីលីតេដែលយើងសង្កេតឃើញតម្លៃស្ថិតិខ្លាំងស្មើ ឬខ្លាំងជាងទិន្នន័យបច្ចុប្បន្ន **ក្រោមលក្ខខណ្ឌសន្មតថា $H_0$ ជាការពិត**៖

$$p\text{-value} = P(\text{Data as extreme or more extreme} \mid H_0)$$

> **ការយល់ច្រឡំដ៏គ្រោះថ្នាក់ដែលត្រូវជៀសវាង៖** $p$-value **មិនមែនជា** ប្រូបាប៊ីលីតេដែល $H_0$ ជាការពិត ($P(H_0 \mid \text{Data})$) ទេ ហើយក៏មិនមែនជាទំហំនៃឥទ្ធិពល (Effect Size) ដែរ។

#### ២. តារាងកំហុសក្នុងការសម្រេចចិត្ត (Decision Matrix)

| សេចក្តីសម្រេចចិត្ត | ការពិត៖ $H_0$ ពិត (គ្មានភាពខុសគ្នា) | ការពិត៖ $H_0$ មិនពិត ($H_1$ ពិត) |
| :--- | :---: | :---: |
| **បដិសេធ $H_0$** | **Type I Error (False Positive, $\alpha$)** | សម្រេចត្រឹមត្រូវ (**Statistical Power $= 1 - \beta$**) |
| **មិនបដិសេធ $H_0$** | សម្រេចត្រឹមត្រូវ ($1 - \alpha$) | **Type II Error (False Negative, $\beta$)** |

* **Statistical Power ($1 - \beta$)៖** គឺជាប្រូបាប៊ីលីតេដែលតេស្តអាចចាប់យកភាពខុសគ្នាពិតប្រាកដបាន (ស្តង់ដារឧស្សាហកម្មកំណត់ $\text{Power} \ge 0.80$)។ ការបង្កើនទំហំសំណាក $n$ ជួយបង្កើន Power និងកាត់បន្ថយ Type II Error ($\beta$)។

#### ៣. Statistical Significance ធៀបនឹង Practical Significance (Effect Size & Confidence Interval)
ប្រសិនបើទំហំសំណាកធំខ្លាំង (ឧ. $n = 1,000,000$ ក្នុងប្រព័ន្ធ Web-Scale AI) ភាពខុសគ្នាដ៏តូចល្អិត (ឧ. Accuracy កើនពី $90.00\%$ ទៅ $90.02\%$) អាចផ្តល់ $p < 0.0001$ ប៉ុន្តែមិនមានតម្លៃជាក់ស្តែងគ្រប់គ្រាន់ដើម្បីចំណាយលើម៉ាស៊ីនមេថ្មីទេ។ ដូច្នេះ វិស្វករត្រូវរាយការណ៍បន្ថែមជានិច្ចនូវ៖
* **ចន្លោះទំនុកចិត្ត ($95\%$ Confidence Interval)៖** បង្ហាញដែនតម្លៃពិតប្រហាក់ប្រហែលនៃភាពខុសគ្នា ($\mu_B - \mu_A$)។
* **Effect Size (Cohen's $d$)៖** វាស់ទំហំភាពខុសគ្នាក្នុងខ្នាតគម្លាតស្តង់ដារ ($d \approx 0.2$: តូច, $d \approx 0.5$: មធ្យម, $d \ge 0.8$: ធំ)៖
  $$d = \frac{\bar{x}_B - \bar{x}_A}{s_{\text{pooled}}}, \qquad s_{\text{pooled}} = \sqrt{\frac{(n_A - 1)s_A^2 + (n_B - 1)s_B^2}{n_A + n_B - 2}}$$

#### ៤. បញ្ហាការធ្វើតេស្តច្រើនដង (Multiple Testing / $p$-hacking) និង Bonferroni Correction
ប្រសិនបើអ្នកធ្វើតេស្តសម្មតិកម្មឯករាជ្យចំនួន $m$ ដងលើអថេរ ឬ Hyperparameters ផ្សេងៗគ្នា នៅកម្រិត $\alpha = 0.05$ ទោះបីជា $H_0$ ពិតទាំងអស់ក៏ដោយ ប្រូបាប៊ីលីតេដែលជួបលទ្ធផល False Positive យ៉ាងតិច $1$ ដង (**Family-Wise Error Rate — FWER**) កើនឡើងដល់៖

$$\text{FWER} = 1 - (1 - \alpha)^m$$

*(ឧទាហរណ៍៖ សម្រាប់* $m = 20$ *តេស្ត និង* $\alpha = 0.05$ *នោះ* $\text{FWER} = 1 - 0.95^{20} \approx 64.15\%$*)*។ ដើម្បីការពារបញ្ហា **$p$-hacking** នេះ វិធីសាមញ្ញ និងតឹងរ៉ឹងបំផុតគឺ **Bonferroni Correction** ដែលបន្ថយកម្រិតន័យសំខាន់មកត្រឹម៖

$$\alpha_{\text{adjusted}} = \frac{\alpha}{m}$$

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនា Numerical MLE (តាម `scipy.optimize`) និងប្រៀបធៀប MLE ធៀបនឹង MAP

```python
import numpy as np
from scipy.optimize import minimize

# ផ្នែកទី ១៖ ប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រ Gaussian (mu, sigma) តាមវិធី Numerical MLE
rng = np.random.default_rng(42)
true_mu, true_sigma = 12.5, 3.2
data = rng.normal(loc=true_mu, scale=true_sigma, size=500)

def gaussian_nll(params: np.ndarray, x: np.ndarray) -> float:
    """អនុគមន៍ Negative Log-Likelihood សម្រាប់របាយ Gaussian។"""
    mu, sigma = params
    n = len(x)
    nll = 0.5 * n * np.log(2.0 * np.pi * sigma**2) + np.sum((x - mu) ** 2) / (2.0 * sigma**2)
    return float(nll)

# បង្រួម NLL ដោយប្រើ L-BFGS-B និងកំណត់ព្រំដែន sigma > 0
res = minimize(
    gaussian_nll,
    x0=np.array([0.0, 1.0]),
    args=(data,),
    method="L-BFGS-B",
    bounds=[(None, None), (1e-5, None)]
)
mu_mle_num, sigma_mle_num = res.x
mu_mle_ana, sigma_mle_ana = float(np.mean(data)), float(np.std(data, ddof=0))

print("=== ១. Gaussian MLE (Numerical Optimization vs Analytical Formula) ===")
print(f"Numerical MLE  -> mu: {mu_mle_num:.5f}, sigma: {sigma_mle_num:.5f}")
print(f"Analytical MLE -> mu: {mu_mle_ana:.5f}, sigma: {sigma_mle_ana:.5f}")
print(f"Exact Match    -> {np.isclose(mu_mle_num, mu_mle_ana, atol=1e-4) and np.isclose(sigma_mle_num, sigma_mle_ana, atol=1e-4)}\n")

# ផ្នែកទី ២៖ ប្រៀបធៀប MLE vs MAP លើការបោះកាក់ (Bernoulli Likelihood + Beta Prior)
# ប្រើ Beta(alpha=3, beta=3) ជា Prior (ជំនឿដើមថាកាក់មានតុល្យភាព p ≈ 0.5)
# Mode នៃ Posterior Beta(k + alpha, n - k + beta) គឺ (k + alpha - 1) / (n + alpha + beta - 2)
alpha_prior, beta_prior = 3, 3

print("=== ២. ប្រៀបធៀប MLE vs MAP តាមទំហំទិន្នន័យ (Beta(3, 3) Prior) ===")
for n_flips, k_heads in [(5, 5), (20, 16), (100, 80), (1000, 800)]:
    p_mle = k_heads / n_flips
    p_map = (k_heads + alpha_prior - 1) / (n_flips + alpha_prior + beta_prior - 2)
    print(f"  n={n_flips:4d}, k={k_heads:3d} | p_MLE = {p_mle:.4f} | p_MAP = {p_map:.4f}")
```

---

### ៣.២ ការផ្ទៀងផ្ទាត់ទំនាក់ទំនង MAP (Gaussian Prior) = Ridge Regression ($L_2$)

```python
import numpy as np
from scipy.optimize import minimize

rng = np.random.default_rng(42)
N, d = 60, 4
X = rng.standard_normal((N, d))
w_true = np.array([2.5, -1.5, 0.8, 0.0])
noise_sigma = 1.5
y = X @ w_true + rng.normal(0.0, noise_sigma, size=N)

# Gaussian Prior លើទម្ងន់: w ~ N(0, tau^2 * I)
prior_tau = 1.0

# 1. ដោះស្រាយដោយបង្រួម Negative Log-Posterior ដោយផ្ទាល់តាមទ្រឹស្ដីបទ Bayes
def neg_log_posterior(w: np.ndarray) -> float:
    neg_log_lik = np.sum((y - X @ w) ** 2) / (2.0 * noise_sigma**2)
    neg_log_prior = np.sum(w ** 2) / (2.0 * prior_tau**2)
    return float(neg_log_lik + neg_log_prior)

w_map_opt = minimize(neg_log_posterior, x0=np.zeros(d), method="BFGS").x

# 2. ដោះស្រាយតាមរូបមន្ត Ridge Regression Closed-Form ដោយ lambda = sigma^2 / tau^2
lam_ridge = (noise_sigma ** 2) / (prior_tau ** 2)
w_ridge_closed = np.linalg.solve(X.T @ X + lam_ridge * np.eye(d), X.T @ y)

print("=== ផ្ទៀងផ្ទាត់ MAP (Gaussian Prior) == Ridge Regression (L2) ===")
print(f"lambda = sigma^2 / tau^2 : {lam_ridge:.4f}")
print(f"MAP Weights (Optimizer)  : {np.round(w_map_opt, 5)}")
print(f"Ridge Weights (Closed)   : {np.round(w_ridge_closed, 5)}")
print(f"Exact Match              : {np.allclose(w_map_opt, w_ridge_closed, atol=1e-5)}")
```

---

### ៣.៣ ការធ្វើតេស្តសម្មតិកម្មសម្រាប់ប្រៀបធៀបម៉ូដែល AI និង A/B Testing (`scipy.stats`)

```python
import numpy as np
from scipy import stats

rng = np.random.default_rng(42)

# ករណីទី ១៖ Welch's Two-Sample t-test + 95% CI + Cohen's d (ប្រៀបធៀប Latency នៃ AI Agent A និង B)
latency_A = rng.normal(loc=420.0, scale=35.0, size=60)  # ម៉ូដែលចាស់ (~420 ms)
latency_B = rng.normal(loc=395.0, scale=30.0, size=60)  # ម៉ូដែលថ្មី (~395 ms)

t_stat, p_val = stats.ttest_ind(latency_B, latency_A, equal_var=False)

# គណនា 95% Confidence Interval (Welch-Satterthwaite df) និង Cohen's d Effect Size
nA, nB = len(latency_A), len(latency_B)
varA, varB = np.var(latency_A, ddof=1), np.var(latency_B, ddof=1)
diff_mean = float(np.mean(latency_B) - np.mean(latency_A))
se_diff = float(np.sqrt(varA / nA + varB / nB))
welch_df = (varA / nA + varB / nB) ** 2 / ((varA / nA) ** 2 / (nA - 1) + (varB / nB) ** 2 / (nB - 1))
t_crit = float(stats.t.ppf(0.975, df=welch_df))
ci_low, ci_high = diff_mean - t_crit * se_diff, diff_mean + t_crit * se_diff

pooled_std = float(np.sqrt(((nA - 1) * varA + (nB - 1) * varB) / (nA + nB - 2)))
cohens_d = diff_mean / pooled_std

print("=== ១. Welch's Two-Sample t-test (AI Agent Latency Comparison) ===")
print(f"Mean A: {np.mean(latency_A):.2f} ms | Mean B: {np.mean(latency_B):.2f} ms")
print(f"Difference (B - A): {diff_mean:.2f} ms | 95% CI: [{ci_low:.2f}, {ci_high:.2f}] ms")
print(f"t-statistic: {t_stat:.4f} | p-value: {p_val:.6f} | Cohen's d: {cohens_d:.3f}")
print("សេចក្តីសម្រេច៖", "បដិសេធ H0 (ម៉ូដែល B លឿនជាងយ៉ាងមានន័យសំខាន់)" if p_val < 0.05 else "មិនអាចបដិសេធ H0")

# ករណីទី ២៖ Chi-Square Test សម្រាប់ A/B Testing (អត្រាពេញចិត្តនៃ Prompt A vs Prompt B)
# តារាង Contingency: [[ចំនួនចុច Thumbs Up, ចំនួនមិនចុច]]
contingency_table = np.array([
    [120, 880],  # Prompt A: 12.0% (120 / 1000)
    [158, 842]   # Prompt B: 15.8% (158 / 1000)
])
chi2_stat, p_val_ab, dof, expected_freq = stats.chi2_contingency(contingency_table)

print("\n=== ២. Chi-Square Test (Prompt A/B Testing) ===")
print(f"Chi2 Statistic: {chi2_stat:.4f} | dof: {dof} | p-value: {p_val_ab:.5f}")
print("សេចក្តីសម្រេច៖", "បដិសេធ H0 (Prompt B ល្អជាងយ៉ាងមានន័យសំខាន់)" if p_val_ab < 0.05 else "មិនអាចបដិសេធ H0")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **MLE** ប៉ាន់ស្មានប៉ារ៉ាម៉ែត្រដោយបង្រួម **Negative Log-Likelihood (NLL)** ដែលជាមូលដ្ឋានគណិតវិទ្យានៃអនុគមន៍កំហុស **MSE** (Gaussian Noise) និង **Cross-Entropy** (Bernoulli/Categorical)។
* **MAP** បន្ថែមរបាយជំនឿដើម **Prior $P(\theta)$** ទៅលើ MLE ដែលជួយការពារ Overfitting ពេលទិន្នន័យតិច និងផ្តល់ការបកស្រាយបែបប្រូបាប៊ីលីតេដល់ **$L_2$ Regularization** (Gaussian Prior) និង **$L_1$ Regularization** (Laplace Prior)។
* **ការធ្វើតេស្តសម្មតិកម្ម** (Welch's $t$-test, Paired $t$-test, Chi-Square Test) ជួយវិស្វករ AI សម្រេចចិត្តលើការប្រៀបធៀបម៉ូដែល និង A/B Testing ដោយវិទ្យាសាស្ត្រ។
* ត្រូវបកស្រាយ **$p$-value** ឱ្យត្រឹមត្រូវ ($P(\text{Extreme Data} \mid H_0)$ មិនមែន $P(H_0 \mid \text{Data})$ ទេ), រាយការណ៍ **Effect Size (Cohen's $d$)** និង **$95\%$ CI** ជានិច្ច ព្រមទាំងប្រើ **Bonferroni Correction** ដើម្បីការពារបញ្ហា Multiple Testing ($p$-hacking)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ឱ្យសំណាកឯករាជ្យ $x_1, x_2, \dots, x_n$ ទាញចេញពីរបាយ $\text{Poisson}(\lambda)$ ដែលមាន PMF គឺ $P(X = x \mid \lambda) = \frac{\lambda^x e^{-\lambda}}{x!}$ ($\lambda > 0$)។ ចូរសរសេរអនុគមន៍ Log-Likelihood $\ell(\lambda)$ រួចធ្វើដេរីវេធៀបនឹង $\lambda$ ដើម្បីស្រាយបញ្ជាក់ដោយដៃថា $\hat{\lambda}_{\text{MLE}} = \frac{1}{n}\sum_{i=1}^{n} x_i = \bar{x}$។
2. ពន្យល់ពីភាពខុសគ្នារវាង **Type I Error ($\alpha$)** និង **Type II Error ($\beta$)** ដោយលើកឧទាហរណ៍ក្នុងប្រព័ន្ធ AI ត្រួតពិនិត្យជំងឺមហារីក ($H_0$: អ្នកជំងឺគ្មានជំងឺមហារីក)។ ក្នុងបរិបទវេជ្ជសាស្ត្រនេះ តើកំហុសប្រភេទណាដែលមានគ្រោះថ្នាក់ដល់អាយុជីវិតធ្ងន់ធ្ងរជាងគេ?
3. ហេតុអ្វីបានជាសេចក្តីថ្លែងការណ៍ *"ការធ្វើតេស្តផ្តល់ $p\text{-value} = 0.03$ មានន័យថាមានឱកាស $3\%$ ដែលសម្មតិកម្មសូន្យ $H_0$ ជាការពិត"* គឺជាការបកស្រាយ **ខុស** តាមស្ថិតិ? ចូរសរសេរការបកស្រាយត្រឹមត្រូវឡើងវិញ។
4. ប្រសិនបើវិស្វករម្នាក់ធ្វើតេស្តប្រៀបធៀប Prompts ចំនួន $m = 10$ ផ្សេងគ្នាទល់នឹង Baseline Prompt នៅកម្រិត $\alpha = 0.05$ ដោយមិនធ្វើការកែតម្រូវ៖
   * ក) គណនាប្រូបាប៊ីលីតេដែលគាត់ជួបកំហុស False Positive យ៉ាងតិច $1$ ដង (FWER) ប្រសិនបើ Prompts ទាំង $10$ មិនខុសពី Baseline សោះ។
   * ខ) តាមវិធី **Bonferroni Correction** តើគាត់ត្រូវប្រើកម្រិត $\alpha_{\text{adjusted}}$ ស្មើប៉ុន្មានដើម្បីគ្រប់គ្រង FWER ឱ្យនៅក្រោម $0.05$?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (ការបង្រួម Log-Likelihood ជំនួសឱ្យការពង្រីកក្នុង `scipy.optimize`)៖** និស្សិតម្នាក់ចង់ប្រើ `scipy.optimize.minimize` ដើម្បីរក $\hat{p}_{\text{MLE}}$ នៃរបាយ Bernoulli ដែលមានជោគជ័យ `k = 7` ក្នុងចំណោម `n = 10` ដង (ចម្លើយពិតគឺ `0.7000`) ប៉ុន្តែកម្មវិធីបែរជាត្រឡប់ចម្លើយ `0.0001` ទៅវិញ៖

```python
import numpy as np
from scipy.optimize import minimize

k, n = 7, 10

def log_likelihood(p):
    return k * np.log(p[0]) + (n - k) * np.log(1.0 - p[0])

res = minimize(log_likelihood, x0=[0.5], bounds=[(1e-4, 1.0 - 1e-4)])
print(f"Estimated p_MLE: {res.x[0]:.4f}")  # Output: 0.0001 (ខុសពី 0.7000!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `minimize` រុញតម្លៃ `p` ទៅព្រំដែនទាបបំផុត `0.0001` ជំនួសឱ្យ `0.7000`? ចូរកែសម្រួលកូដនេះឱ្យត្រឹមត្រូវ។

**ករណីទី ២ (ជ្រើសរើសប្រភេទ $t$-test ខុសលើទិន្នន័យ Cross-Validation)៖** វិស្វករម្នាក់ប្រៀបធៀបពិន្ទុ Accuracy នៃម៉ូដែលពីរ (`Model_A` និង `Model_B`) ដែលត្រូវបានវាយតម្លៃលើ **10-Fold Cross-Validation ដូចគ្នាបេះបិទ** ដោយប្រើ Independent $t$-test (`stats.ttest_ind`) ហើយទទួលបាន $p = 0.095$ (រកមិនឃើញភាពខុសគ្នា) ទោះបីជា `Model_B` ឈ្នះ `Model_A` លើ **គ្រប់ទាំង $10$ Folds** ក៏ដោយ៖

```python
from scipy import stats

model_A = [0.78, 0.85, 0.72, 0.90, 0.81, 0.76, 0.88, 0.74, 0.83, 0.79]
model_B = [0.80, 0.87, 0.74, 0.91, 0.83, 0.78, 0.89, 0.76, 0.85, 0.81]

_, p_ind = stats.ttest_ind(model_B, model_A)
print(f"Independent t-test p-value: {p_ind:.4f}")  # 0.4533 (> 0.05!)
```

* **សំណួរ៖** ហេតុអ្វីបានជា `ttest_ind` ផ្តល់ $p$-value ខ្ពស់ដល់ `0.4533` ទាំងដែល `model_B` ឈ្នះ `model_A` គ្រប់ Fold ទាំង $10$? តើត្រូវប្រើអនុគមន៍ណាមួយនៃ `scipy.stats` ជំនួសវិញ ហើយហេតុអ្វី?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (Monte Carlo Simulation ផ្ទៀងផ្ទាត់អត្រា Type I Error និង Multiple Testing)៖**
   * **ផ្នែក ក (Single Test)៖** បង្កើតរង្វិលជុំចំនួន $2,000$ ដង ដែលក្នុងរាល់ជុំនីមួយៗទាញសំណាកឯករាជ្យ $2$ ក្រុម (`group_A` និង `group_B` ទំហំ $50$ ដូចគ្នា) ពីរបាយ Gaussian **ដូចគ្នាបេះបិទ** $\mathcal{N}(0, 1)$ (ពោលគឺ $H_0$ ពិត)។ ប្រើ `stats.ttest_ind(..., equal_var=False)` ដើម្បីរាប់ភាគរយនៃជុំដែលមាន $p < 0.05$ ហើយផ្ទៀងផ្ទាត់ថាវាខិតជិត **$5\%$**។
   * **ផ្នែក ខ (Multiple Testing & Bonferroni)៖** ក្លែងធ្វើការពិសោធន៍ $1,000$ ដង ដែលក្នុងមួយដងអ្នកធ្វើតេស្ត $m = 20$ ក្រុមផ្សេងគ្នាក្រោម $H_0$ ពិត។ រាប់ភាគរយនៃការពិសោធន៍ដែលជួបយ៉ាងតិច $1$ False Positive នៅពេលប្រើ $\alpha = 0.05$ (គួរជិត $64\%$) ធៀបនឹងពេលប្រើ **Bonferroni Correction** ($\alpha_{\text{adj}} = 0.05 / 20 = 0.0025$ គួរជិត $\le 5\%$)។
2. **លំហាត់ទី ២ (ការប្រៀបធៀបម៉ូដែលលើ 10-Fold Cross-Validation ដោយ Paired $t$-test)៖**
   * ឱ្យពិន្ទុ F1-Score លើ 10 Folds ដូចគ្នានៃម៉ូដែលពីរ៖
     * `model_1 = [0.81, 0.83, 0.79, 0.84, 0.82, 0.80, 0.83, 0.81, 0.82, 0.84]`
     * `model_2 = [0.83, 0.85, 0.80, 0.86, 0.84, 0.82, 0.84, 0.83, 0.83, 0.86]`
   * សរសេរកូដ Python អនុវត្ត **Paired $t$-test (`stats.ttest_rel`)**, គណនាភាពខុសគ្នាជាមធ្យម (`mean_diff`) និង **$95\%$ Confidence Interval** នៃភាពខុសគ្នានោះ រួចសន្និដ្ឋាននៅកម្រិត $\alpha = 0.05$។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **ការស្រាយបញ្ជាក់ $\hat{\lambda}_{\text{MLE}}$ សម្រាប់របាយ Poisson៖**
   $$\ell(\lambda) = \ln \prod_{i=1}^{n} \frac{\lambda^{x_i} e^{-\lambda}}{x_i!} = \sum_{i=1}^{n} \left( x_i \ln\lambda - \lambda - \ln(x_i!) \right) = \left(\sum_{i=1}^{n} x_i\right)\ln\lambda - n\lambda - \sum_{i=1}^{n}\ln(x_i!)$$
   ដាក់ដេរីវេស្មើសូន្យ៖
   $$\frac{d\ell}{d\lambda} = \frac{\sum_{i=1}^{n} x_i}{\lambda} - n = 0 \implies \hat{\lambda}_{\text{MLE}} = \frac{1}{n}\sum_{i=1}^{n} x_i = \bar{x}$$
   *(ផ្ទៀងផ្ទាត់អតិបរមា៖* $\frac{d^2\ell}{d\lambda^2} = -\frac{\sum x_i}{\lambda^2} < 0$*)*។
2. ក្នុងការត្រួតពិនិត្យជំងឺមហារីក ($H_0$: គ្មានជំងឺ)៖
   * **Type I Error ($\alpha$ — False Positive)៖** ទស្សន៍ទាយថាអ្នកជំងឺមានមហារីក ទាំងដែលការពិតគាត់ **គ្មានជំងឺ** (បង្កការភ័យខ្លាច និងចំណាយធ្វើតេស្តបន្ថែម)។
   * **Type II Error ($\beta$ — False Negative)៖** ទស្សន៍ទាយថាអ្នកជំងឺគ្មានជំងឺ ទាំងដែលការពិតគាត់ **មានជំងឺមហារីក**។ កំហុស **Type II Error** មានគ្រោះថ្នាក់ដល់អាយុជីវិតធ្ងន់ធ្ងរជាងគេ ព្រោះអ្នកជំងឺខកខានការព្យាបាលទាន់ពេលវេលា។
3. ការបកស្រាយនោះច្រឡំ $P(\text{Data} \mid H_0)$ ទៅជា $P(H_0 \mid \text{Data})$ (ដូចកំហុស Base Rate Fallacy ក្នុងទ្រឹស្ដីបទ Bayes)។ ការបកស្រាយដែលត្រឹមត្រូវគឺ៖ **"ប្រសិនបើសម្មតិកម្មសូន្យ $H_0$ ជាការពិត នោះមានប្រូបាប៊ីលីតេ $3\%$ ដែលយើងនឹងសង្កេតឃើញលទ្ធផលខ្លាំងស្មើ ឬខ្លាំងជាងទិន្នន័យសំណាកបច្ចុប្បន្នដោយចៃដន្យ។"**
4. ការគណនា Multiple Testing ($m = 10, \alpha = 0.05$)៖
   * **ក)** $\text{FWER} = 1 - (1 - 0.05)^{10} = 1 - 0.95^{10} \approx 1 - 0.5987 = 0.4013$ ($40.13\%$)។
   * **ខ)** តាម Bonferroni Correction៖ $\alpha_{\text{adjusted}} = \frac{0.05}{10} = 0.005$។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** `scipy.optimize.minimize` ស្វែងរកតម្លៃ **អប្បបរមា (Minimum)** មិនមែនអតិបរមាទេ ដូច្នេះការបញ្ជូន `log_likelihood` ដោយផ្ទាល់ធ្វើឱ្យវារុញ `p` ទៅចំណុចដែលធ្វើឱ្យ Log-Likelihood តូចបំផុត (អវិជ្ជមានខ្លាំងបំផុត) គឺព្រំដែន `0.0001`។
   * កូដកែសម្រួល៖ ប្តូរទៅជា **Negative Log-Likelihood** (ដាក់សញ្ញាដក `-`)៖
     ```python
     def neg_log_likelihood(p):
         return -(k * np.log(p[0]) + (n - k) * np.log(1.0 - p[0]))
     ```
2. **ករណីទី ២៖** `ttest_ind` ចាត់ទុកក្រុមទាំងពីរថាឯករាជ្យពីគ្នា ដូច្នេះភាពខុសគ្នានៃភាពលំបាករវាង Fold នីមួយៗ (ពី `0.72` ដល់ `0.90`) បង្កើតវ៉ារ្យង់ដ៏ធំដែលលុបបំបាំងភាពខុសគ្នាដ៏ជាប់លាប់ `+0.02` រវាង `model_B` និង `model_A`។ ត្រូវប្រើ **Paired $t$-test (`stats.ttest_rel(model_B, model_A)`)** ជំនួសវិញ ព្រោះវាគណនាភាពខុសគ្នាត្រង់គូ Fold នីមួយៗ (`d_i = B_i - A_i`) ដោយលុបចោលភាពប្រែប្រួលរវាង Folds (ផ្តល់ $p \approx 6.9 \times 10^{-8} \ll 0.05$)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from scipy import stats

rng = np.random.default_rng(42)

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Type I Error & Multiple Testing (Bonferroni) ---
# ផ្នែក ក៖ Single Test ក្រោម H0 ពិត (2,000 ជុំ)
n_trials = 2_000
false_positives = 0
for _ in range(n_trials):
    gA = rng.normal(0.0, 1.0, size=50)
    gB = rng.normal(0.0, 1.0, size=50)
    _, p = stats.ttest_ind(gA, gB, equal_var=False)
    if p < 0.05:
        false_positives += 1

print("=== Lab 1A: Single Test Type I Error Rate (H0 True) ===")
print(f"Empirical False Positive Rate: {false_positives / n_trials * 100:.2f}% (Target: 5.00%)\n")

# ផ្នែក ខ៖ Multiple Testing (m = 20 តេស្តក្នុងមួយការពិសោធន៍, 1,000 ដង)
n_exps, m_tests = 1_000, 20
alpha = 0.05
alpha_bonf = alpha / m_tests

fwer_uncorrected = 0
fwer_bonferroni = 0
for _ in range(n_exps):
    # បង្កើត m_tests គូសំណាកព្រមគ្នាជាម៉ាទ្រីស (m_tests, 50) ដើម្បីល្បឿនលឿន
    A_mat = rng.normal(0.0, 1.0, size=(m_tests, 50))
    B_mat = rng.normal(0.0, 1.0, size=(m_tests, 50))
    _, p_vals = stats.ttest_ind(A_mat, B_mat, axis=1, equal_var=False)

    if np.any(p_vals < alpha):
        fwer_uncorrected += 1
    if np.any(p_vals < alpha_bonf):
        fwer_bonferroni += 1

theo_fwer = (1.0 - (1.0 - alpha) ** m_tests) * 100
print("=== Lab 1B: Multiple Testing FWER (m = 20 tests under H0) ===")
print(f"Uncorrected (alpha=0.05)   : {fwer_uncorrected / n_exps * 100:.2f}% (Theoretical: {theo_fwer:.2f}%)")
print(f"Bonferroni  (alpha=0.0025) : {fwer_bonferroni / n_exps * 100:.2f}% (Controlled <= 5.00%)\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Paired t-test លើ 10-Fold Cross-Validation ---
model_1 = np.array([0.81, 0.83, 0.79, 0.84, 0.82, 0.80, 0.83, 0.81, 0.82, 0.84])
model_2 = np.array([0.83, 0.85, 0.80, 0.86, 0.84, 0.82, 0.84, 0.83, 0.83, 0.86])

diffs = model_2 - model_1
mean_diff = float(np.mean(diffs))
se_diff = float(np.std(diffs, ddof=1) / np.sqrt(len(diffs)))
t_crit = float(stats.t.ppf(0.975, df=len(diffs) - 1))
ci_low, ci_high = mean_diff - t_crit * se_diff, mean_diff + t_crit * se_diff

t_stat, p_val = stats.ttest_rel(model_2, model_1)

print("=== Lab 2: Paired t-test on 10-Fold CV (Model 2 vs Model 1) ===")
print(f"Mean F1 Gain (M2 - M1): +{mean_diff:.4f} | 95% CI: [{ci_low:.4f}, {ci_high:.4f}]")
print(f"Paired t-statistic    : {t_stat:.4f} | p-value: {p_val:.6e}")
print("សេចក្តីសម្រេច៖", "បដិសេធ H0 (Model 2 ល្អជាង Model 1 យ៉ាងមានន័យសំខាន់)" if p_val < 0.05 else "មិនអាចបដិសេធ H0")
```