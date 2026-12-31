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

### មេរៀនទី ៣.១៖ ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ និងទ្រឹស្ដីបទ Bayes
*(Conditional Probability and Bayes' Theorem)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី ៤ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, Scikit-Learn

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីស្វ័យសត្យគ្រឹះនៃប្រូបាប៊ីលីតេ (Kolmogorov's Axioms)** ព្រមទាំងបែងចែក និងគណនា **ប្រូបាប៊ីលីតេរួម (Joint Probability)**, **ប្រូបាប៊ីលីតេគែម (Marginal Probability)** និង **ភាពឯករាជ្យនៃព្រឹត្តិការណ៍ (Statistical & Conditional Independence)**។
2. **គណនាប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ (Conditional Probability)** និងអនុវត្ត **វិធានច្រវាក់នៃប្រូបាប៊ីលីតេ (Chain Rule of Probability)** និង **ច្បាប់ប្រូបាប៊ីលីតេសរុប (Law of Total Probability)** លើបញ្ហា AI ជាក់ស្តែង។
3. **អនុវត្តទ្រឹស្ដីបទ Bayes (Bayes' Theorem)** ដើម្បីធ្វើបច្ចុប្បន្នភាពជំនឿ (Posterior Belief) នៅពេលទទួលបានភស្តុតាងថ្មី និងចេះវិភាគជៀសវាងកំហុសការបកស្រាយ **Base Rate Fallacy**។
4. **សរសេរកូដ Python ពីសូន្យ** ដើម្បីធ្វើ **Monte Carlo Simulation**, **Sequential Bayesian Updating** និងកសាងម៉ូដែល **Multinomial Naive Bayes Classifier** ដោយប្រើប្រាស់បច្ចេកទេសវិស្វកម្មស្នូលគឺ **Log-Probabilities**, **Laplace Smoothing** និង **Log-Sum-Exp Trick**។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៤ ម៉ោង

ពិភពពិតពោរពេញដោយភាពមិនប្រាកដប្រជា (Uncertainty) ព័ត៌មានមិនពេញលេញ និងសំឡេងរំខាន (Noise)។ ប្រព័ន្ធ AI ទំនើប—ចាប់ពីម៉ាស៊ីនស្វែងរកអ៊ីមែលឥតបានការ (Spam Filter), ប្រព័ន្ធរកឃើញការក្លែងបន្លំ (Fraud Detection), ម៉ូដែលភាសាធំៗ (LLMs) រហូតដល់ប្រព័ន្ធ AI Agents—សុទ្ធតែប្រើប្រាស់ **ទ្រឹស្ដីប្រូបាប៊ីលីតេ** ដើម្បីវាស់វែងកម្រិតទំនុកចិត្ត និងធ្វើការសម្រេចចិត្តដ៏ប្រសើរបំផុត។

---

### ២.១ គ្រឹះប្រូបាប៊ីលីតេ ប្រូបាប៊ីលីតេរួម និងប្រូបាប៊ីលីតេគែម

#### ១. ស្វ័យសត្យប្រូបាប៊ីលីតេរបស់ Kolmogorov (Kolmogorov's Axioms)
តាង $\Omega$ ជា **លំហសំណាក (Sample Space)** (សំណុំនៃគ្រប់លទ្ធផលអាចកើតមានទាំងអស់) និង $A, B \subseteq \Omega$ ជាព្រឹត្តិការណ៍ (Events)។ អនុគមន៍ប្រូបាប៊ីលីតេ $P$ ត្រូវតែផ្ទៀងផ្ទាត់លក្ខខណ្ឌ $3$៖
1. **ភាពមិនអវិជ្ជមាន៖** $0 \le P(A) \le 1$ ចំពោះគ្រប់ព្រឹត្តិការណ៍ $A$។
2. **ការធ្វើណម៉ាល់៖** $P(\Omega) = 1$ (និង $P(\emptyset) = 0$)។
3. **លក្ខណៈបូកបន្ថែម (Additivity)៖** ចំពោះព្រឹត្តិការណ៍ដែល **មិនអាចកើតឡើងដំណាលគ្នា (Mutually Exclusive / Disjoint)** ($A \cap B = \emptyset$)៖
   $$P(A \cup B) = P(A) + P(B)$$
   *(ជាទូទៅ ចំពោះព្រឹត្តិការណ៍ពីរណាមួយ៖ $P(A \cup B) = P(A) + P(B) - P(A \cap B)$ និងព្រឹត្តិការណ៍ផ្ទុយ $P(\neg A) = 1 - P(A)$)*។

#### ២. ប្រូបាប៊ីលីតេរួម (Joint Probability) និងប្រូបាប៊ីលីតេគែម (Marginal Probability)
* **ប្រូបាប៊ីលីតេរួម $P(A, B) = P(A \cap B)$៖** ជាប្រូបាប៊ីលីតេដែលព្រឹត្តិការណ៍ $A$ **និង** $B$ កើតឡើងព្រមគ្នា។
* **ប្រូបាប៊ីលីតេគែម $P(A)$ (Sum Rule / Marginalization)៖** ប្រសិនបើយើងស្គាល់តារាងប្រូបាប៊ីលីតេរួម $P(A, B)$ យើងអាចរកប្រូបាប៊ីលីតេនៃព្រឹត្តិការណ៍តែមួយ $A$ ដោយបូកសរុបលើគ្រប់តម្លៃទាំងអស់នៃ $B$៖
  $$P(A) = \sum_{b} P(A, B = b)$$

---

### ២.២ ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ វិធានច្រវាក់ និងភាពឯករាជ្យ

#### ១. ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ (Conditional Probability)
**ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ** $P(A \mid B)$ គឺជាប្រូបាប៊ីលីតេដែលព្រឹត្តិការណ៍ $A$ កើតឡើង **ដោយដឹងជាមុនថាព្រឹត្តិការណ៍ $B$ បានកើតឡើងរួចហើយ** (ចំពោះ $P(B) > 0$)។ ការដឹងថា $B$ កើតឡើង មានន័យថាយើងបង្រួមលំហសំណាកពី $\Omega$ មកត្រឹម $B$ ប៉ុណ្ណោះ៖

$$P(A \mid B) = \frac{P(A \cap B)}{P(B)}$$

#### ២. វិធានផលគុណ និងវិធានច្រវាក់នៃប្រូបាប៊ីលីតេ (Product Rule & Chain Rule)
ពីនិយមន័យខាងលើ យើងទាញបាន **វិធានផលគុណ (Product Rule)**៖

$$P(A, B) = P(A \mid B) P(B) = P(B \mid A) P(A)$$

ការពង្រីកវិធានផលគុណសម្រាប់ព្រឹត្តិការណ៍ចំនួន $n$ បន្តបន្ទាប់គ្នា បង្កើតបានជា **វិធានច្រវាក់នៃប្រូបាប៊ីលីតេ (Chain Rule of Probability)**៖

$$P(x_1, x_2, \dots, x_n) = P(x_1) \cdot P(x_2 \mid x_1) \cdot P(x_3 \mid x_1, x_2) \cdots P(x_n \mid x_1, \dots, x_{n-1}) = \prod_{t=1}^{n} P(x_t \mid x_{<t})$$

> **ការភ្ជាប់ផ្ទាល់ទៅនឹងម៉ូដែលភាសាធំៗ (LLMs)៖**
> សមីការ Chain Rule នេះគឺជាគ្រឹះគណិតវិទ្យាផ្ទាល់នៃម៉ូដែល **Autoregressive Language Models** (ដូចជា GPT, Gemini, Claude, Llama)។ នៅពេល LLM សរសេរប្រយោគមួយ វាគណនាប្រូបាប៊ីលីតេនៃពាក្យ (Token) បន្ទាប់ $x_t$ ដោយផ្អែកលើលក្ខខណ្ឌនៃពាក្យទាំងអស់ដែលបានសរសេររួច $x_{<t}$។

#### ៣. ភាពឯករាជ្យ និងភាពឯករាជ្យមានលក្ខខណ្ឌ (Independence & Conditional Independence)
* **ភាពឯករាជ្យស្ថិតិ (Statistical Independence — $A \perp B$)៖** ព្រឹត្តិការណ៍ $A$ និង $B$ ឯករាជ្យពីគ្នា លុះត្រាតែការដឹងថា $B$ កើតឡើងមិនផ្តល់ព័ត៌មានអ្វីបន្ថែមអំពី $A$ ឡើយ៖
  $$P(A \mid B) = P(A) \iff P(A \cap B) = P(A)P(B)$$
  *(ប្រយ័ត្នការយល់ច្រឡំ៖ ព្រឹត្តិការណ៍ **Mutually Exclusive** ($A \cap B = \emptyset$) **មិនមែន** ជាព្រឹត្តិការណ៍ឯករាជ្យទេ! ផ្ទុយទៅវិញ បើ $A$ កើតឡើង យើងដឹងច្បាស់ $100\%$ ថា $B$ មិនអាចកើតឡើងឡើយ ពោលគឺវាអាស្រ័យគ្នាខ្លាំងណាស់)*។
* **ភាពឯករាជ្យមានលក្ខខណ្ឌ (Conditional Independence — $A \perp B \mid C$)៖** $A$ និង $B$ អាចអាស្រ័យគ្នាធម្មតា ប៉ុន្តែក្លាយជាឯករាជ្យពីគ្នា **នៅពេលយើងដឹងតម្លៃនៃព្រឹត្តិការណ៍ $C$**៖
  $$P(A, B \mid C) = P(A \mid C) P(B \mid C)$$

---

### ២.៣ ច្បាប់ប្រូបាប៊ីលីតេសរុប និងទ្រឹស្ដីបទ Bayes (Law of Total Probability & Bayes' Theorem)

ប្រសិនបើសម្មតិកម្ម $\{H_1, H_2, \dots, H_k\}$ ចែកដាច់លំហសំណាក $\Omega$ ទាំងមូល (Mutually Exclusive and Exhaustive៖ $H_i \cap H_j = \emptyset$ និង $\bigcup_{i=1}^k H_i = \Omega$) នោះ **ច្បាប់ប្រូបាប៊ីលីតេសរុប (Law of Total Probability)** ចែងថា៖

$$P(E) = \sum_{i=1}^{k} P(E \mid H_i) P(H_i)$$

ដោយផ្សំវិធានផលគុណ $P(H \mid E) P(E) = P(E \mid H) P(H)$ យើងទទួលបាន **ទ្រឹស្ដីបទ Bayes (Bayes' Theorem)** ដែលជាសមីការដ៏មានឥទ្ធិពលបំផុតមួយក្នុងប្រវត្តិសាស្ត្រ AI និងវិទ្យាសាស្ត្រទិន្នន័យ៖

$$P(H \mid E) = \frac{P(E \mid H) \cdot P(H)}{P(E)} = \frac{P(E \mid H) \cdot P(H)}{\sum_{i=1}^{k} P(E \mid H_i) P(H_i)}$$

| សមាសធាតុ | ឈ្មោះបច្ចេកទេស | អត្ថន័យក្នុងវិស្វកម្ម AI និង Machine Learning |
| :--- | :--- | :--- |
| **$P(H)$** | **Prior Probability** | ជំនឿ ឬប្រូបាប៊ីលីតេដំបូងនៃសម្មតិកម្ម/ថ្នាក់ $H$ មុនពេលសង្កេតឃើញភស្តុតាង $E$ |
| **$P(E \mid H)$** | **Likelihood** | ប្រូបាប៊ីលីតេនៃការសង្កេតឃើញទិន្នន័យ/ភស្តុតាង $E$ ប្រសិនបើសម្មតិកម្ម $H$ ពិត |
| **$P(E)$** | **Evidence (Marginal Likelihood)** | ប្រូបាប៊ីលីតេសរុបនៃភស្តុតាង $E$ (ដើរតួជាមេគុណណម៉ាល់ឱ្យផលបូក Posterior ស្មើ $1$) |
| **$P(H \mid E)$** | **Posterior Probability** | ជំនឿថ្មីដែលបានធ្វើបច្ចុប្បន្នភាពក្រោយពីទទួលបានភស្តុតាង $E$ |

#### កំហុសការវិភាគញឹកញាប់៖ Base Rate Fallacy
មនុស្សជាច្រើនតែងតែច្រឡំរវាង $P(E \mid H)$ និង $P(H \mid E)$ ដោយភ្លេចគិតពី **អត្រាមូលដ្ឋាន (Prior / Base Rate $P(H)$)**។ ឧទាហរណ៍៖ នៅក្នុងប្រព័ន្ធ AI ត្រួតពិនិត្យជំងឺកម្រ ឬប្រតិបត្តិការធនាគារក្លែងបន្លំ ដែលមានអត្រាកើតឡើងពិតប្រាកដទាបខ្លាំង (ឧ. $0.5\%$) ទោះបីជាឧបករណ៍តេស្តមានភាពត្រឹមត្រូវ $98\%$ ក៏ដោយ ប៉ុន្តែនៅពេលលោតសញ្ញាអាសន្ន ឱកាសដែលជាករណីពិតអាចមានតិចជាង $20\%$ ដោយសារចំនួន False Positives ពីក្រុមធម្មតា ($99.5\%$) មានចំនួនច្រើនលើសលប់។

---

### ២.៤ ការអនុវត្តក្នុង Machine Learning៖ ក្បួនដោះស្រាយ Naive Bayes

សម្រាប់ភារកិច្ចចំណាត់ថ្នាក់ (Classification) ឧទាហរណ៍ការបែងចែកអ៊ីមែល `Spam` ឬ `Ham` ដោយផ្អែកលើវ៉ិចទ័រលក្ខណៈពិសេស $\mathbf{x} = (x_1, x_2, \dots, x_d)$ យើងចង់ជ្រើសរើសថ្នាក់ $y$ ដែលផ្តល់ប្រូបាប៊ីលីតេ Posterior ខ្ពស់បំផុត (**Maximum A Posteriori — MAP Decision Rule**)៖

$$\hat{y} = \arg\max_{y} P(y \mid \mathbf{x}) = \arg\max_{y} \frac{P(\mathbf{x} \mid y) P(y)}{P(\mathbf{x})} = \arg\max_{y} P(y) P(x_1, x_2, \dots, x_d \mid y)$$

*(យើងអាចលុបភាគបែង $P(\mathbf{x})$ ចោលក្នុង $\arg\max$ ព្រោះវាថេរមិនអាស្រ័យលើថ្នាក់ $y$ ទេ)*។

ដោយសារការប៉ាន់ស្មានប្រូបាប៊ីលីតេរួម $P(x_1, \dots, x_d \mid y)$ ត្រូវការទិន្នន័យធំមហាសាល (កើនឡើងអិចស្ប៉ូណង់ស្យែលតាម $d$) ក្បួនដោះស្រាយ **Naive Bayes** ដាក់សម្មតិកម្ម "សាមញ្ញ" (**Conditional Independence Assumption**) ថាលក្ខណៈពិសេសទាំងអស់ឯករាជ្យពីគ្នា **ក្រោមលក្ខខណ្ឌដឹងថ្នាក់ $y$**៖

$$P(x_1, x_2, \dots, x_d \mid y) \approx \prod_{j=1}^{d} P(x_j \mid y) \implies \hat{y} = \arg\max_{y} \left[ P(y) \prod_{j=1}^{d} P(x_j \mid y) \right]$$

#### បច្ចេកទេសវិស្វកម្មស្នូលទាំង ៣ ក្នុងការសរសេរកូដ Naive Bayes ពិតប្រាកដ
1. **ការប្រើប្រាស់លោការីត (Log-Probabilities ដើម្បីការពារ Underflow)៖**
   ការគុណប្រូបាប៊ីលីតេតូចៗរាប់រយដង ($0.002 \times 0.001 \times \dots$) នឹងធ្វើឱ្យតួលេខក្លាយជា `0.0` ក្នុងកុំព្យូទ័រ (**Floating-Point Underflow**)។ ដោយសារ $\ln(\cdot)$ ជាអនុគមន៍កើនដាច់ខាត យើងបម្លែងផលគុណទៅជាផលបូកលោការីត៖
   $$\hat{y} = \arg\max_{y} \left[ \ln P(y) + \sum_{j=1}^{d} \ln P(x_j \mid y) \right]$$
2. **Laplace / Additive Smoothing (ការពារបញ្ហា Zero-Frequency)៖**
   ប្រសិនបើពាក្យ $w_j \in V$ មិនធ្លាប់លេចឡើងក្នុងឯកសារនៃថ្នាក់ $y$ សោះ នោះ $\text{count}(w_j, y) = 0 \implies P(w_j \mid y) = 0$ និង $\ln(0) = -\infty$ ដែលលុបចោលភស្តុតាងនៃពាក្យផ្សេងទៀតទាំងអស់។ ដើម្បីដោះស្រាយ គេបូកប៉ារ៉ាម៉ែត្រ $\alpha > 0$ ($\alpha = 1$ ហៅថា **Laplace Smoothing**; $0 < \alpha < 1$ ហៅថា **Lidstone Smoothing**)៖
   $$P(w_j \mid y) = \frac{\text{count}(w_j, y) + \alpha}{\sum_{k=1}^{|V|} \text{count}(w_k, y) + \alpha |V|}$$
3. **Log-Sum-Exp Trick (ការបម្លែង Log-Scores ទៅជា Posterior Probabilities ដោយគ្មាន Overflow/Underflow)៖**
   តាង $s_c = \ln P(y=c) + \sum_j \ln P(x_j \mid y=c)$ និង $M = \max_c s_c$ នោះប្រូបាប៊ីលីតេ Posterior ត្រឹមត្រូវគឺ៖
   $$P(y = c \mid \mathbf{x}) = \frac{e^{s_c - M}}{\sum_{c'} e^{s_{c'} - M}}$$

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ទ្រឹស្ដីបទ Bayes និងការផ្ទៀងផ្ទាត់តាម Monte Carlo Simulation (Fraud Detection)

**សេណារីយ៉ូជាក់ស្តែង (Base Rate Fallacy)៖** ប្រព័ន្ធ AI ត្រួតពិនិត្យការក្លែងបន្លំប្រតិបត្តិការធនាគារមានលក្ខណៈ៖
* អត្រាក្លែងបន្លំពិតប្រាកដ (Base Rate / Prior)៖ $P(\text{Fraud}) = 0.005$ ($0.5\%$)
* ភាពរសើប (True Positive Rate / Sensitivity)៖ $P(\text{Alert} \mid \text{Fraud}) = 0.98$ ($98\%$)
* អត្រាប្រកាសអាសន្នខុស (False Positive Rate)៖ $P(\text{Alert} \mid \text{Normal}) = 0.02$ ($2\%$)

```python
import numpy as np

# 1. ការគណនាពិតតាមទ្រឹស្ដីបទ Bayes
p_fraud = 0.005
p_normal = 1.0 - p_fraud
p_alert_given_fraud = 0.98
p_alert_given_normal = 0.02

# Law of Total Probability: P(Alert)
p_alert = (p_alert_given_fraud * p_fraud) + (p_alert_given_normal * p_normal)

# Posterior Probability: P(Fraud | Alert)
p_fraud_given_alert = (p_alert_given_fraud * p_fraud) / p_alert

print("=== ១. ការគណនាតាមទ្រឹស្ដីបទ Bayes ===")
print(f"Total P(Alert)         : {p_alert:.5f} ({p_alert * 100:.2f}%)")
print(f"Exact P(Fraud | Alert) : {p_fraud_given_alert:.5f} ({p_fraud_given_alert * 100:.2f}%)")

# 2. ការផ្ទៀងផ្ទាត់ដោយ Monte Carlo Simulation (ក្លែងធ្វើប្រតិបត្តិការ 1,000,000 ដង)
rng = np.random.default_rng(42)
N = 1_000_000

is_fraud = rng.random(N) < p_fraud
alert_probs = np.where(is_fraud, p_alert_given_fraud, p_alert_given_normal)
is_alert = rng.random(N) < alert_probs

tp = int(np.sum(is_fraud & is_alert))
fp = int(np.sum((~is_fraud) & is_alert))
simulated_posterior = tp / (tp + fp)

print("\n=== ២. លទ្ធផល Monte Carlo Simulation (N = 1,000,000) ===")
print(f"True Positives (Fraud & Alert)   : {tp:,}")
print(f"False Positives (Normal & Alert) : {fp:,}")
print(f"Simulated P(Fraud | Alert)       : {simulated_posterior:.5f} ({simulated_posterior * 100:.2f}%)")
```

* **ការវិភាគលទ្ធផល៖** ទោះបីម៉ូដែលមានភាពត្រឹមត្រូវ $98\%$ ក៏ដោយ ប៉ុន្តែនៅពេលវាលោតសញ្ញា `Alert` ប្រូបាប៊ីលីតេដែលជាការក្លែងបន្លំពិតមានត្រឹមតែ **$\approx 19.76\%$** ប៉ុណ្ណោះ! នេះដោយសារចំនួន False Positives ($\approx 19,900$) ធំជាងចំនួន True Positives ($\approx 4,900$) ដល់ទៅ $4$ ដង។

---

### ៣.២ ការធ្វើបច្ចុប្បន្នភាពជំនឿជាបន្តបន្ទាប់ (Sequential Bayesian Updating)

នៅពេលមានភស្តុតាងឯករាជ្យថ្មីៗចូលមកជាបន្តបន្ទាប់ (ឧ. ប្រព័ន្ធ AI ទី ១ និងទី ២ ផ្ទៀងផ្ទាត់បន្ថែម) **Posterior នៃជំហានមុន ក្លាយជា Prior នៃជំហានបន្ទាប់**៖

```python
def bayesian_update(prior: float, likelihood_true: float, likelihood_false: float) -> float:
    """ធ្វើបច្ចុប្បន្នភាពជំនឿតាមទ្រឹស្ដីបទ Bayes សម្រាប់ភស្តុតាងវិជ្ជមាន ១ ដង។"""
    evidence = likelihood_true * prior + likelihood_false * (1.0 - prior)
    return (likelihood_true * prior) / evidence

# ឧទាហរណ៍៖ ជំងឺកម្រ P(D) = 0.001, Sensitivity = 0.99, False Positive Rate = 0.05
belief = 0.001
print(f"Prior ដំបូង (មុនពេលតេស្ត)     : {belief * 100:6.2f}%")

for test_num in range(1, 4):
    belief = bayesian_update(belief, likelihood_true=0.99, likelihood_false=0.05)
    print(f"Posterior ក្រោយតេស្តវិជ្ជមានលើកទី {test_num}: {belief * 100:6.2f}%")
```

* **ការសង្កេត៖** តេស្តវិជ្ជមានតែ $1$ ដងផ្តល់ប្រូបាប៊ីលីតេត្រឹម $1.94\%$ ប៉ុន្តែតេស្តវិជ្ជមានឯករាជ្យ $2$ ដងឡើងដល់ $28.18\%$ និង $3$ ដងឡើងដល់ $88.60\%$។ នេះជាគោលការណ៍គ្រឹះនៃការរៀនតាមបែប Bayesian (Bayesian Inference)។

---

### ៣.៣ ការកសាងម៉ូដែល `MultinomialNaiveBayes` ពីសូន្យ និងផ្ទៀងផ្ទាត់ជាមួយ Scikit-Learn

```python
import numpy as np
from collections import Counter
from sklearn.feature_extraction.text import CountVectorizer
from sklearn.naive_bayes import MultinomialNB

class MultinomialNaiveBayesScratch:
    """Multinomial Naive Bayes Classifier សរសេរពីសូន្យ (Log-Probs + Laplace Smoothing)។"""

    def __init__(self, alpha: float = 1.0) -> None:
        self.alpha = alpha
        self.vocab: set[str] = set()
        self.classes_: list[str] = []
        self.class_log_priors_: dict[str, float] = {}
        self.word_log_likelihoods_: dict[str, dict[str, float]] = {}

    @staticmethod
    def _tokenize(text: str) -> list[str]:
        return text.lower().split()

    def fit(self, texts: list[str], labels: list[str]) -> "MultinomialNaiveBayesScratch":
        n_docs = len(texts)
        self.classes_ = sorted(set(labels))
        word_counts: dict[str, Counter] = {c: Counter() for c in self.classes_}
        doc_counts: Counter = Counter(labels)

        for text, label in zip(texts, labels):
            tokens = self._tokenize(text)
            self.vocab.update(tokens)
            word_counts[label].update(tokens)

        vocab_size = len(self.vocab)

        for c in self.classes_:
            # 1. Log Prior: ln P(y = c)
            self.class_log_priors_[c] = float(np.log(doc_counts[c] / n_docs))
            total_words_c = sum(word_counts[c].values())
            denom = total_words_c + self.alpha * vocab_size

            # 2. Log Likelihoods ជាមួយ Laplace Smoothing: ln P(w | y = c)
            self.word_log_likelihoods_[c] = {
                word: float(np.log((word_counts[c][word] + self.alpha) / denom))
                for word in self.vocab
            }
        return self

    def predict_proba(self, text: str) -> dict[str, float]:
        tokens = self._tokenize(text)
        log_scores: dict[str, float] = {}

        for c in self.classes_:
            score = self.class_log_priors_[c]
            for token in tokens:
                # ព្រងើយកន្តើយចំពោះពាក្យក្រៅវចនានុក្រម (OOV) ដូចស្តង់ដារ Scikit-Learn
                if token in self.vocab:
                    score += self.word_log_likelihoods_[c][token]
            log_scores[c] = score

        # Log-Sum-Exp Trick ដើម្បីបម្លែង Log-Scores ទៅជា Posterior Probabilities ដោយសុវត្ថិភាព
        max_log = max(log_scores.values())
        exp_scores = {c: float(np.exp(s - max_log)) for c, s in log_scores.items()}
        total = sum(exp_scores.values())
        return {c: val / total for c, val in exp_scores.items()}

    def predict(self, text: str) -> str:
        probs = self.predict_proba(text)
        return max(probs, key=probs.get)

# --- សាកល្បង និងផ្ទៀងផ្ទាត់ជាមួយ Scikit-Learn ---
train_texts = [
    "win free cash prize now",
    "claim your free money offer",
    "urgent free prize winner click",
    "meeting schedule for tomorrow project",
    "please review the python code report",
    "university lecture notes on linear algebra"
]
train_labels = ["spam", "spam", "spam", "ham", "ham", "ham"]

test_messages = [
    "free cash offer for you",
    "python lecture notes for tomorrow meeting",
    "urgent project schedule review"
]

# 1. ម៉ូដែលសរសេរពីសូន្យ
scratch_nb = MultinomialNaiveBayesScratch(alpha=1.0).fit(train_texts, train_labels)

# 2. ម៉ូដែល Scikit-Learn (ស្តង់ដារឧស្សាហកម្ម)
vec = CountVectorizer(token_pattern=r"\S+")
X_train = vec.fit_transform(train_texts)
sk_nb = MultinomialNB(alpha=1.0).fit(X_train, train_labels)

print("=== ផ្ទៀងផ្ទាត់ Naive Bayes ពីសូន្យ ធៀបនឹង Scikit-Learn ===")
for msg in test_messages:
    p_scratch = scratch_nb.predict_proba(msg)
    p_sk_arr = sk_nb.predict_proba(vec.transform([msg]))[0]
    p_sk = {c: float(p) for c, p in zip(sk_nb.classes_, p_sk_arr)}

    match = all(np.isclose(p_scratch[c], p_sk[c]) for c in sk_nb.classes_)
    print(f"Message : '{msg}'")
    print(f"  Scratch -> Pred: {scratch_nb.predict(msg).upper():4} | { {k: round(v, 4) for k, v in p_scratch.items()} }")
    print(f"  Sklearn -> Pred: {sk_nb.predict(vec.transform([msg]))[0].upper():4} | { {k: round(v, 4) for k, v in p_sk.items()} } | Exact Match: {match}\n")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ** $P(A \mid B) = \frac{P(A \cap B)}{P(B)}$ បង្រួមលំហសំណាកមកត្រឹមព័ត៌មានដែលបានដឹងរួច ហើយ **Chain Rule of Probability** ($P(x_1, \dots, x_n) = \prod_t P(x_t \mid x_{<t})$) គឺជាសមីការគ្រឹះនៃម៉ូដែលភាសាធំៗ (LLMs)។
* **ទ្រឹស្ដីបទ Bayes** ($P(H \mid E) = \frac{P(E \mid H)P(H)}{P(E)}$) អនុញ្ញាតឱ្យប្រព័ន្ធ AI ធ្វើបច្ចុប្បន្នភាពជំនឿ (Posterior) ពីជំនឿដើម (Prior) និងភស្តុតាងថ្មី (Likelihood) ព្រមទាំងជួយការពារកំហុសការវិភាគ **Base Rate Fallacy**។
* ក្នុងការអនុវត្ត **Naive Bayes** លើកុំព្យូទ័រ ការប្រើប្រាស់ **Log-Probabilities** ការពារបញ្ហា Floating-Point Underflow, **Laplace Smoothing** ការពារបញ្ហាប្រូបាប៊ីលីតេស្មើសូន្យ និង **Log-Sum-Exp Trick** ធានាស្ថិរភាពតួលេខពេលបម្លែងទៅជាប្រូបាប៊ីលីតេ Posterior។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. តើព្រឹត្តិការណ៍ពីរដែល **មិនអាចកើតឡើងដំណាលគ្នា (Mutually Exclusive, $A \cap B = \emptyset$)** និងមាន $P(A) > 0, P(B) > 0$ អាច **ឯករាជ្យពីគ្នា (Independent)** បានដែរឬទេ? ចូរស្រាយបញ្ជាក់តាមគណិតវិទ្យា។
2. តារាងប្រូបាប៊ីលីតេរួម (Joint Probability Table) ខាងក្រោមបង្ហាញពីទំនាក់ទំនងរវាងអាកាសធាតុ ($W$) និងការមកដល់ទាន់ពេលនៃរថភ្លើង ($T$)៖
   * $P(W=\text{ភ្លៀង}, T=\text{ទាន់}) = 0.15$ | $P(W=\text{ភ្លៀង}, T=\text{យឺត}) = 0.25$
   * $P(W=\text{រាំង}, T=\text{ទាន់}) = 0.50$ | $P(W=\text{រាំង}, T=\text{យឺត}) = 0.10$
   * ចូរគណនាដោយដៃ៖ **(ក)** ប្រូបាប៊ីលីតេគែម $P(W=\text{ភ្លៀង})$ និង $P(T=\text{យឺត})$, **(ខ)** ប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ $P(T=\text{យឺត} \mid W=\text{ភ្លៀង})$ និង **(គ)** ផ្ទៀងផ្ទាត់ថាតើ $W$ និង $T$ ឯករាជ្យពីគ្នាដែរឬទេ?
3. ហេតុអ្វីបានជាក្បួនដោះស្រាយ **Naive Bayes** ត្រូវបានគេដាក់ឈ្មោះថា "Naive" (សាមញ្ញពេក)? ចូរលើកឧទាហរណ៍ពាក្យមួយគូក្នុងអត្ថបទដែលសម្មតិកម្មនោះមិនពិតក្នុងជីវភាពជាក់ស្តែង ប៉ុន្តែពន្យល់ពីមូលហេតុដែលម៉ូដែលនៅតែទស្សន៍ទាយថ្នាក់ (Classification) បានល្អ។
4. ក្នុងរូបមន្ត Laplace Smoothing $P(w_j \mid y) = \frac{\text{count}(w_j, y) + \alpha}{\sum_{k=1}^{|V|} \text{count}(w_k, y) + \alpha |V|}$ ចូរផ្ទៀងផ្ទាត់ដោយដៃថាផលបូកនៃប្រូបាប៊ីលីតេលើគ្រប់ពាក្យទាំងអស់ក្នុងវចនានុក្រម $\sum_{j=1}^{|V|} P(w_j \mid y)$ នៅតែស្មើ $1$ ជានិច្ច។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Floating-Point Underflow)៖** និស្សិតម្នាក់សរសេរអនុគមន៍គណនា Likelihood នៃអត្ថបទវែងមួយដែលមាន $500$ ពាក្យដោយគុណប្រូបាប៊ីលីតេដោយផ្ទាល់ ប៉ុន្តែលទ្ធផលសម្រាប់គ្រប់ថ្នាក់ទាំងអស់ចេញ `0.0` ដូចគ្នា ធ្វើឱ្យម៉ូដែលមិនអាចបែងចែកថ្នាក់បាន៖

```python
import numpy as np

# ឧបមាថាពាក្យនីមួយៗមានប្រូបាប៊ីលីតេ 0.005 ក្នុងអត្ថបទប្រវែង 500 ពាក្យ
word_probs = np.full(500, 0.005, dtype=np.float64)
total_likelihood = np.prod(word_probs)
print(f"Total Likelihood: {total_likelihood}")  # Output: 0.0 !
```

* **សំណួរ៖** ហេតុអ្វីបានជា `np.prod(word_probs)` បង្ហាញ `0.0` ទោះបីគ្រប់ធាតុធំជាងសូន្យក៏ដោយ? ចូរកែសម្រួលកូដនេះដោយប្រើ `np.log` និង `np.sum`។

**ករណីទី ២ (Zero-Frequency Bug ពេលគ្មាន Laplace Smoothing)៖** និស្សិតម្នាក់កំណត់ `alpha = 0.0` ក្នុង `MultinomialNaiveBayesScratch` រួចសាកល្បងទស្សន៍ទាយលើសារ `"free cash notes"` ដែលពាក្យ `"notes"` មានក្នុងវចនានុក្រម ប៉ុន្តែមិនធ្លាប់លេចឡើងក្នុងអ៊ីមែល `spam` សោះ។ កម្មវិធីលោត `RuntimeWarning: divide by zero encountered in log` ហើយពិន្ទុថ្នាក់ `spam` ក្លាយជា `-inf` ទោះបីមានពាក្យ `"free"` និង `"cash"` ក៏ដោយ។
* **សំណួរ៖** ពន្យល់ពីមូលហេតុគណិតវិទ្យាដែលបង្កឱ្យចេញ `-inf` និងរបៀបដែលការកំណត់ `alpha = 1.0` ដោះស្រាយបញ្ហានេះ។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការវិភាគតារាងប្រូបាប៊ីលីតេរួមដោយ NumPy)៖**
   * សរសេរកូដ Python បង្កើតម៉ាទ្រីសប្រូបាប៊ីលីតេរួម `P_joint` ទំហំ `(2, 2)` ពីសំណួរទ្រឹស្តីទី $2$។
   * ប្រើ `np.sum(..., axis=...)` ដើម្បីគណនាវ៉ិចទ័រប្រូបាប៊ីលីតេគែម `P_W` និង `P_T`។
   * គណនាម៉ាទ្រីសប្រូបាប៊ីលីតេមានលក្ខខណ្ឌ $P(T \mid W)$ និង $P(W \mid T)$ ដោយប្រើ Broadcasting រួចផ្ទៀងផ្ទាត់ទ្រឹស្ដីបទ Bayes តាមកូដថា $P(W \mid T) \cdot P(T) = P(T \mid W) \cdot P(W)$។
2. **លំហាត់ទី ២ (ឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រ Smoothing $\alpha$ ក្នុង Naive Bayes)៖**
   * ប្រើប្រាស់ថ្នាក់ `MultinomialNaiveBayesScratch` ពីផ្នែក ៣.៣ លើសំណុំទិន្នន័យ `train_texts` ដដែល រួចសាកល្បងប្តូរតម្លៃប៉ារ៉ាម៉ែត្រ Smoothing $\alpha \in \{0.01, 0.5, 1.0, 10.0, 100.0\}$។
   * បោះពុម្ពប្រូបាប៊ីលីតេ Posterior $P(\text{spam} \mid \text{msg})$ សម្រាប់សារ `"free cash offer for you"` តាមតម្លៃ $\alpha$ នីមួយៗ រួចសរសេរការសង្កេតថាតើនៅពេល $\alpha \to \infty$ ប្រូបាប៊ីលីតេ Posterior ខិតទៅរកតម្លៃណា (Underfitting)?

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **មិនអាចឯករាជ្យពីគ្នាបានទេ។** ការស្រាយបញ្ជាក់៖
   * ដោយសារ $A$ និង $B$ ជា Mutually Exclusive ($A \cap B = \emptyset$) នោះ $P(A \cap B) = 0$។
   * ប៉ុន្តែដោយសារ $P(A) > 0$ និង $P(B) > 0$ នោះ $P(A)P(B) > 0$។
   * ដូច្នេះ $P(A \cap B) = 0 \neq P(A)P(B)$ ដែលបំពានលក្ខខណ្ឌនៃភាពឯករាជ្យ។
2. ការគណនាពីតារាងប្រូបាប៊ីលីតេរួម៖
   * **ក)** $P(W=\text{ភ្លៀង}) = 0.15 + 0.25 = 0.40$ និង $P(T=\text{យឺត}) = 0.25 + 0.10 = 0.35$។
   * **ខ)** $P(T=\text{យឺត} \mid W=\text{ភ្លៀង}) = \frac{0.25}{0.40} = 0.625$ ($62.5\%$)។
   * **គ)** ដោយសារ $P(T=\text{យឺត} \mid W=\text{ភ្លៀង}) = 0.625 \neq P(T=\text{យឺត}) = 0.35$ (ឬ $P(W=\text{ភ្លៀង}, T=\text{យឺត}) = 0.25 \neq 0.40 \times 0.35 = 0.14$) នោះ $W$ និង $T$ **មិនឯករាជ្យពីគ្នាទេ** (ភ្លៀងធ្វើឱ្យរថភ្លើងងាយយឺត)។
3. គេហៅថា "Naive" ព្រោះវាសន្មតថាគ្រប់ពាក្យ (Features) ឯករាជ្យមានលក្ខខណ្ឌនឹងគ្នា។ ក្នុងការពិត ពាក្យ `"San"` និង `"Francisco"` ឬ `"machine"` និង `"learning"` តែងលេចឡើងជាមួយគ្នាខ្លាំង (មិនឯករាជ្យទេ)។ ទោះបីជាសម្មតិកម្មនេះធ្វើឱ្យតម្លៃប្រូបាប៊ីលីតេ Posterior ដែលប៉ាន់ស្មានបានមិនសុក្រឹត $100\%$ (Overconfident ជិត $0$ ឬ $1$) ក៏ដោយ ប៉ុន្តែសម្រាប់ការជ្រើសរើសថ្នាក់ ($\arg\max$) យើងត្រូវការតែឱ្យថ្នាក់ត្រឹមត្រូវមានពិន្ទុ **ធំជាង** ថ្នាក់ខុសប៉ុណ្ណោះ ហេតុនេះ Naive Bayes នៅតែទស្សន៍ទាយបានល្អ និងលឿនបំផុត។
4. ការស្រាយបញ្ជាក់ការធ្វើណម៉ាល់នៃ Laplace Smoothing៖
   $$\sum_{j=1}^{|V|} P(w_j \mid y) = \sum_{j=1}^{|V|} \frac{\text{count}(w_j, y) + \alpha}{\sum_{k=1}^{|V|} \text{count}(w_k, y) + \alpha |V|} = \frac{\left(\sum_{j=1}^{|V|} \text{count}(w_j, y)\right) + \sum_{j=1}^{|V|} \alpha}{\sum_{k=1}^{|V|} \text{count}(w_k, y) + \alpha |V|} = \frac{C_y + \alpha |V|}{C_y + \alpha |V|} = 1$$

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** $(0.005)^{500} = 10^{500 \times \log_{10}(0.005)} \approx 10^{-1150}$ ដែលតូចជាងតម្លៃវិជ្ជមានតូចបំផុតដែល `float64` អាចផ្ទុកបាន ($\approx 5 \times 10^{-324}$) ដូច្នេះកុំព្យូទ័របង្គត់វាទៅ `0.0` (**Underflow**)។
   * កូដកែសម្រួល៖ `total_log_likelihood = np.sum(np.log(word_probs))` (ផ្តល់តម្លៃ `-2649.1587` ដោយគ្មាន Underflow)។
2. **ករណីទី ២៖** នៅពេល `alpha = 0.0` ពាក្យ `"notes"` មាន `count("notes", "spam") = 0` ដូច្នេះ $P(\text{"notes"} \mid \text{spam}) = 0$ ហើយ $\ln(0) = -\infty$ ដែលលុបចោលផលបូក Log-Likelihood នៃពាក្យផ្សេងទៀតទាំងអស់។ ការកំណត់ `alpha = 1.0` ផ្តល់ប្រូបាប៊ីលីតេវិជ្ជមានតូចមួយ ($\frac{1}{C_{\text{spam}} + |V|} > 0$) ដល់គ្រប់ពាក្យទាំងអស់ក្នុងវចនានុក្រម។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ការវិភាគតារាងប្រូបាប៊ីលីតេរួមដោយ NumPy ---
# ជួរដេក (W): 0=ភ្លៀង, 1=រាំង | ជួរឈរ (T): 0=ទាន់, 1=យឺត
P_joint = np.array([
    [0.15, 0.25],
    [0.50, 0.10]
])

P_W = np.sum(P_joint, axis=1)  # Marginal P(W): [0.40, 0.60]
P_T = np.sum(P_joint, axis=0)  # Marginal P(T): [0.65, 0.35]

# Conditional Probabilities ដោយ Broadcasting
P_T_given_W = P_joint / P_W[:, np.newaxis]  # P(T | W) = P(W, T) / P(W)
P_W_given_T = P_joint / P_T[np.newaxis, :]  # P(W | T) = P(W, T) / P(T)

# ផ្ទៀងផ្ទាត់ទ្រឹស្ដីបទ Bayes: P(W | T) * P(T) == P(T | W) * P(W)
lhs = P_W_given_T * P_T[np.newaxis, :]
rhs = P_T_given_W * P_W[:, np.newaxis]

print("=== Lab 1: Joint, Marginal & Conditional Probability Table ===")
print(f"Marginal P(W) [ភ្លៀង, រាំង]: {P_W}")
print(f"Marginal P(T) [ទាន់, យឺត] : {P_T}")
print(f"P(T=យឺត | W=ភ្លៀង)        : {P_T_given_W[0, 1]:.4f}")
print(f"P(W=ភ្លៀង | T=យឺត)        : {P_W_given_T[0, 1]:.4f}")
print(f"Bayes' Theorem Verified   : {np.allclose(lhs, rhs)}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ឥទ្ធិពលនៃ Smoothing alpha ក្នុង Naive Bayes ---
print("=== Lab 2: Effect of Laplace Smoothing Parameter alpha ===")
msg = "free cash offer for you"
for alpha_val in [0.01, 0.5, 1.0, 10.0, 100.0]:
    # ប្រើថ្នាក់ MultinomialNaiveBayesScratch និងទិន្នន័យពីផ្នែក ៣.៣
    clf = MultinomialNaiveBayesScratch(alpha=alpha_val).fit(train_texts, train_labels)
    probs = clf.predict_proba(msg)
    print(f"alpha = {alpha_val:6.2f} -> P(spam | msg) = {probs['spam']:.4f} | P(ham | msg) = {probs['ham']:.4f}")
# ការសង្កេត៖ នៅពេល alpha កើនឡើងធំខ្លាំង (alpha -> inf) ប្រូបាប៊ីលីតេពាក្យទាំងអស់ខិតទៅរក 1/|V| ដូចគ្នា
# ធ្វើឱ្យ Posterior ខិតទៅរក Prior (0.50 / 0.50) ដែលជាបាតុភូត Underfitting។
```