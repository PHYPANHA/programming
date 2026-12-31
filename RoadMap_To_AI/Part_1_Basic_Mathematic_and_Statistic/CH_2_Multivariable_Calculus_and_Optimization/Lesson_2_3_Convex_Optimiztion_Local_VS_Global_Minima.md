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
## ជំពូកទី ២៖ កាល់គុលុសពហុអថេរ និងការធ្វើឱ្យប្រសើរឡើង (៣០ ម៉ោង)

### មេរៀនទី ២.៣៖ អនុគមន៍ប៉ោង និងបញ្ហាស្វែងរកតម្លៃអប្បបរមា
*(Convex Optimization & Local vs. Global Minima)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, SciPy (`scipy.optimize`), PyTorch, Matplotlib

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **កំណត់និយមន័យ និងផ្ទៀងផ្ទាត់លក្ខណៈ** នៃ **សំណុំប៉ោង (Convex Sets)** និង **អនុគមន៍ប៉ោង (Convex Functions)** តាមរយៈវិសមភាព Jensen លក្ខខណ្ឌដេរីវេលំដាប់ទី ១ និងលក្ខខណ្ឌម៉ាទ្រីស Hessian លំដាប់ទី ២ ($\mathbf{H} \succeq 0$)។
2. **បែងចែកឱ្យដាច់រវាង** **ចំណុចអប្បបរមាក្នុងតំបន់ (Local Minimum)**, **ចំណុចអប្បបរមាសកល (Global Minimum)**, **ចំណុចកែបសេះ (Saddle Point)**, **តំបន់រាបស្មើ (Plateaus)** និង **Sharp vs. Flat Minima** នៅក្នុងផ្ទៃកំហុស (Loss Landscape) នៃម៉ូដែល AI។
3. **ពន្យល់ និងអនុវត្តវិធី Lagrange Multipliers** សម្រាប់ដោះស្រាយបញ្ហា **ការធ្វើឱ្យប្រសើរឡើងមានលក្ខខណ្ឌកំណត់ (Constrained Optimization)** ព្រមទាំងភ្ជាប់វាទៅនឹងបច្ចេកទេស **$L_1 / L_2$ Regularization** ក្នុង Machine Learning។
4. **សរសេរកូដ Python ដោយប្រើ SciPy និង PyTorch** ដើម្បីត្រួតពិនិត្យភាពប៉ោង ពិសោធន៍ពីឥទ្ធិពលនៃចំណុចចាប់ផ្តើម (Initialization) និងដោះស្រាយបញ្ហា Optimization ទាំង Convex និង Non-Convex។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

គ្រប់ភារកិច្ចហ្វឹកហាត់ម៉ូដែល Machine Learning និង Deep Learning ទាំងអស់ សុទ្ធតែអាចសរសេរជាបញ្ហាធ្វើឱ្យប្រសើរឡើងគណិតវិទ្យា (**Mathematical Optimization Problem**) ដើម្បីស្វែងរកវ៉ិចទ័រប៉ារ៉ាម៉ែត្រល្អបំផុត $\mathbf{w}^* \in \mathbb{R}^n$ ដែលធ្វើឱ្យអនុគមន៍កំហុស (Objective / Loss Function) $L(\mathbf{w})$ មានតម្លៃតូចបំផុត៖

$$\mathbf{w}^* = \arg\min_{\mathbf{w} \in \mathbb{R}^n} L(\mathbf{w})$$

ភាពងាយស្រួល ឬភាពស្មុគស្មាញក្នុងការដោះស្រាយសមីការនេះ អាស្រ័យទាំងស្រុងទៅលើរូបរាងធរណីមាត្រនៃអនុគមន៍ $L(\mathbf{w})$ ពោលគឺថាតើវាជា **អនុគមន៍ប៉ោង (Convex)** ឬ **មិនប៉ោង (Non-Convex)**។

---

### ២.១ សំណុំប៉ោង និងអនុគមន៍ប៉ោង (Convex Sets & Convex Functions)

#### ១. សំណុំប៉ោង (Convex Set)
សំណុំ $C \subseteq \mathbb{R}^n$ ហៅថា **សំណុំប៉ោង** ប្រសិនបើអង្កត់ត្រង់ដែលភ្ជាប់ចំណុចពីរណាមួយ $\mathbf{x}, \mathbf{y} \in C$ ស្ថិតនៅក្នុង $C$ ទាំងស្រុង៖

$$\forall \mathbf{x}, \mathbf{y} \in C, \quad \forall \lambda \in [0, 1]: \quad \lambda \mathbf{x} + (1 - \lambda)\mathbf{y} \in C$$

*(ឧទាហរណ៍៖ រង្វង់ពេញ ការ៉េពេញ និងកូនបាល់ $L_1 / L_2$ សុទ្ធជាសំណុំប៉ោង ចំណែករាងអឌ្ឍចន្ទ ឬរាងនំដូណាត់ដែលមានប្រហោងកណ្តាល មិនមែនជាសំណុំប៉ោងទេ)*។

#### ២. អនុគមន៍ប៉ោង (Convex Function)
អនុគមន៍ $f: C \to \mathbb{R}$ (លើសំណុំប៉ោង $C$) ហៅថា **អនុគមន៍ប៉ោង** ប្រសិនបើអង្កត់ត្រង់ដែលភ្ជាប់ចំណុចពីរណាមួយលើក្រាហ្វតែងតែស្ថិតនៅ **ពីលើ ឬត្រួតស៊ីគ្នា** នឹងខ្សែកោងរបស់ $f$ (**វិសមភាព Jensen**)៖

$$\forall \mathbf{x}, \mathbf{y} \in C, \quad \forall \lambda \in [0, 1]: \quad f(\lambda \mathbf{x} + (1 - \lambda)\mathbf{y}) \le \lambda f(\mathbf{x}) + (1 - \lambda) f(\mathbf{y})$$

* **Strictly Convex Function (ប៉ោងដាច់ខាត)៖** បើវិសមភាពខាងលើជាសញ្ញា $<$ ដាច់ខាត (ចំពោះ $\mathbf{x} \neq \mathbf{y}$ និង $\lambda \in (0, 1)$)។ អនុគមន៍ Strictly Convex ធានាថា **មានចំណុចអប្បបរមាសកលតែមួយគត់** (Unique Global Minimum)។
* **Strongly Convex Function (ប៉ោងខ្លាំង)៖** បើមានចំនួនថេរ $m > 0$ ដែល $\mathbf{H}_f(\mathbf{x}) \succeq m \mathbf{I}$ គ្រប់ទីកន្លែង (មានភាពកោងអប្បបរមាជានិច្ច ដែលធានាថាក្បួន Gradient Descent រួមគ្នាបានលឿនតាមអត្រាអិចស្ប៉ូណង់ស្យែល)។
* **Concave Function (ផត)៖** $f$ ជាអនុគមន៍ផត លុះត្រាតែ $-f$ ជាអនុគមន៍ប៉ោង (ឧ. $f(x) = \ln(x)$ ជាអនុគមន៍ផត ដូច្នេះ $-\ln(x)$ ជាអនុគមន៍ប៉ោង)។

#### ៣. វិធីផ្ទៀងផ្ទាត់ភាពប៉ោងដោយប្រើដេរីវេ (Derivative Conditions for Convexity)
1. **លក្ខខណ្ឌលំដាប់ទី ១ (First-Order Condition)៖** ចំពោះអនុគមន៍ដែលមានដេរីវេ បន្ទាត់ប៉ះ (ឬប្លង់ប៉ះ) ត្រង់គ្រប់ចំណុច $\mathbf{x}$ តែងតែស្ថិតនៅ **ពីក្រោម ឬប៉ះ** ក្រាហ្វជានិច្ច៖
   $$f(\mathbf{y}) \ge f(\mathbf{x}) + \nabla f(\mathbf{x})^T (\mathbf{y} - \mathbf{x}), \quad \forall \mathbf{x}, \mathbf{y} \in C$$
2. **លក្ខខណ្ឌលំដាប់ទី ២ (Second-Order Condition — ងាយប្រើបំផុត)៖** ចំពោះអនុគមន៍ដែលមានដេរីវេលំដាប់ទី ២៖
   * ករណីមួយអថេរ៖ $f''(x) \ge 0$ ចំពោះគ្រប់ $x$ (បើ $f''(x) > 0 \implies$ Strictly Convex)។
   * ករណីពហុអថេរ៖ ម៉ាទ្រីស Hessian $\mathbf{H}_f(\mathbf{x})$ ជាម៉ាទ្រីស **Positive Semi-Definite ($\mathbf{H}_f(\mathbf{x}) \succeq 0$)** ពោលគឺ **គ្រប់ Eigenvalues ទាំងអស់នៃ $\mathbf{H}_f(\mathbf{x})$ ត្រូវតែ $\ge 0$** ចំពោះគ្រប់ $\mathbf{x} \in C$។

---

### ២.២ ចំណុចអប្បបរមាក្នុងតំបន់ ធៀបនឹងអប្បបរមាសកល (Local vs. Global Minima)

* **Global Minimum ($\mathbf{x}^*$)៖** $f(\mathbf{x}^*) \le f(\mathbf{x})$ ចំពោះ **គ្រប់** $\mathbf{x} \in C$ ទាំងអស់។
* **Local Minimum ($\mathbf{x}^*$)៖** មានកាំ $\epsilon > 0$ ដែល $f(\mathbf{x}^*) \le f(\mathbf{x})$ ចំពោះតែ $\mathbf{x}$ ដែលស្ថិតនៅជិត $\mathbf{x}^*$ ($\|\mathbf{x} - \mathbf{x}^*\|_2 < \epsilon$)។

> **ទ្រឹស្ដីបទគ្រឹះនៃ Convex Optimization៖**
> សម្រាប់អនុគមន៍ប៉ោង (Convex Function) **គ្រប់ចំណុចអប្បបរមាក្នុងតំបន់ទាំងអស់ គឺជាចំណុចអប្បបរមាសកល (Every Local Minimum is a Global Minimum)** ហើយគ្រប់ចំណុចស្ថិរដែល $\nabla f(\mathbf{x}^*) = \mathbf{0}$ តែងតែជា Global Minimum។ នេះមានន័យថា មិនថាយើងចាប់ផ្តើមពីតម្លៃទម្ងន់ដំបូង ($\mathbf{w}_0$) ណាក៏ដោយ ក្បួនដោះស្រាយ Optimization នឹងតែងតែរកឃើញតម្លៃកំហុសទាបបំផុតជានិច្ច។

#### ផ្ទៃកំហុសមិនប៉ោងក្នុង Deep Learning (Non-Convex Loss Landscapes)
ផ្ទុយពី Linear Regression និង Logistic Regression អនុគមន៍កំហុសនៃ **Deep Neural Networks** គឺជាអនុគមន៍ **Non-Convex** ខ្លាំង (ដោយសារសមាសភាពនៃស្រទាប់ច្រើន អនុគមន៍ Non-linear Activations និងភាពស៊ីមេទ្រីនៃណឺរ៉ូន) ដែលបង្កជាបញ្ហាប្រឈមសំខាន់ៗចំនួន ៤៖

1. **Local Minima ច្រើន៖** ផ្ទៃកំហុសមានជ្រលងច្រើន។ ចំណុចចាប់ផ្តើម ($\mathbf{w}_0$) ខុសគ្នាអាចនាំក្បួនដោះស្រាយទៅដល់ជ្រលងខុសៗគ្នា។
2. **Saddle Points (ចំណុចកែបសេះ)៖** នៅក្នុងលំហវិមាត្រខ្ពស់ ($n \gg 10^6$ ប៉ារ៉ាម៉ែត្រ) ចំណុចស្ថិរដែល $\nabla L(\mathbf{w}) = \mathbf{0}$ ស្ទើរតែទាំងអស់គឺជា **Saddle Points** (មិនមែន Local Minimum ទេ) ព្រោះដើម្បីជា Local Minimum គ្រប់ Eigenvalues ទាំង $n$ ត្រូវតែវិជ្ជមានព្រមគ្នា ដែលមានប្រូបាប៊ីលីតេតូចបំផុត ($\approx 2^{-n}$)។ Saddle Points ធ្វើឱ្យការហ្វឹកហាត់ដើរយឺតខ្លាំង ឬជាប់គាំងប្រសិនបើគ្មាន Stochastic Noise ឬ Momentum។
3. **Plateaus (តំបន់រាបស្មើ)៖** តំបន់ដែលចំណោតជិតសូន្យ ($\|\nabla L(\mathbf{w})\|_2 \approx 0$) ធ្វើឱ្យប៉ារ៉ាម៉ែត្រកែសម្រួលយឺតណាស់។
4. **Sharp Minima vs. Flat Minima៖** ក្នុង Deep Learning ជ្រលងដែល **ធំទូលាយ និងរាប (Flat Minimum)** តែងតែផ្តល់សមត្ថភាពទស្សន៍ទាយលើទិន្នន័យថ្មី (**Generalization**) ល្អជាងជ្រលងដែល **ចង្អៀត និងជ្រៅស្រួច (Sharp Minimum)** ព្រោះការផ្លាស់ប្តូរបន្តិចបន្តួចរវាងទិន្នន័យ Train និង Test មិនធ្វើឱ្យកំហុសហក់ឡើងខ្ពស់ឡើយ។

---

### ២.៣ ការធ្វើឱ្យប្រសើរឡើងមានលក្ខខណ្ឌកំណត់ និង Lagrange Multipliers (Constrained Optimization)

ជួនកាលយើងចង់បង្រួមអនុគមន៍ $f(\mathbf{x})$ ឱ្យតូចបំផុត ប៉ុន្តែត្រូវគោរពតាមលក្ខខណ្ឌកំណត់ (**Constraints**)។

#### ១. លក្ខខណ្ឌសមភាព (Equality Constraint) និងវិធី Lagrange Multiplier
ពិនិត្យបញ្ហា៖

$$\min_{\mathbf{x} \in \mathbb{R}^n} f(\mathbf{x}) \quad \text{subject to} \quad g(\mathbf{x}) = 0$$

ត្រង់ចំណុចអប្បបរមា $\mathbf{x}^*$ ក្រាដ្យង់នៃអនុគមន៍គោលដៅ $\nabla f(\mathbf{x}^*)$ ត្រូវតែស្របនឹងក្រាដ្យង់នៃលក្ខខណ្ឌ $\nabla g(\mathbf{x}^*)$ (ពោលគឺ $\nabla f(\mathbf{x}^*) = -\lambda \nabla g(\mathbf{x}^*)$)។ ដូច្នេះ គេបង្កើត **អនុគមន៍ Lagrangian ($\mathcal{L}$)** ដោយបន្ថែមអថេរជំនួយ $\lambda \in \mathbb{R}$ ហៅថា **Lagrange Multiplier**៖

$$\mathcal{L}(\mathbf{x}, \lambda) = f(\mathbf{x}) + \lambda g(\mathbf{x})$$

រួចដោះស្រាយប្រព័ន្ធសមីការ៖

$$\nabla_{\mathbf{x}} \mathcal{L}(\mathbf{x}, \lambda) = \nabla f(\mathbf{x}) + \lambda \nabla g(\mathbf{x}) = \mathbf{0} \quad \text{និង} \quad \frac{\partial \mathcal{L}}{\partial \lambda} = g(\mathbf{x}) = 0$$

#### ២. លក្ខខណ្ឌវិសមភាព (Inequality Constraints — KKT Conditions) និង Regularization ក្នុង ML
សម្រាប់លក្ខខណ្ឌវិសមភាព $g(\mathbf{x}) \le 0$ វិធី Lagrange ត្រូវបានពង្រីកទៅជា **លក្ខខណ្ឌ Karush-Kuhn-Tucker (KKT)** ដែលតម្រូវឱ្យ $\lambda \ge 0$ និង $\lambda g(\mathbf{x}) = 0$ (Complementary Slackness)។

**ការភ្ជាប់ផ្ទាល់ទៅនឹង Machine Learning ($L_1 / L_2$ Regularization)៖**
ការហ្វឹកហាត់ម៉ូដែល Linear Regression ដោយដាក់ព្រំដែនលើទំហំទម្ងន់ដើម្បីការពារ Overfitting៖

$$\min_{\mathbf{w}} L_{\text{MSE}}(\mathbf{w}) \quad \text{subject to} \quad \|\mathbf{w}\|_2^2 \le C$$

តាមរយៈអនុគមន៍ Lagrangian គឺសមមូលគណិតវិទ្យាទាំងស្រុងទៅនឹងបញ្ហាគ្មានលក្ខខណ្ឌកំណត់ (**Ridge / $L_2$ Regularization**)៖

$$\min_{\mathbf{w}} \left( L_{\text{MSE}}(\mathbf{w}) + \lambda \|\mathbf{w}\|_2^2 \right)$$

ដូចគ្នាដែរ លក្ខខណ្ឌ $\|\mathbf{w}\|_1 \le C$ នាំទៅរក **Lasso / $L_1$ Regularization** ($L_{\text{MSE}}(\mathbf{w}) + \lambda \|\mathbf{w}\|_1$) ហើយលក្ខខណ្ឌ KKT ក៏ជាគ្រឹះនៃក្បួនដោះស្រាយ **Support Vector Machines (SVM)** ផងដែរ។

---

### ២.៤ តារាងប្រៀបធៀប Convex និង Non-Convex Optimization ក្នុងប្រព័ន្ធ AI

| លក្ខណៈវិនិច្ឆ័យ | Convex Optimization | Non-Convex Optimization |
| :--- | :--- | :--- |
| **ឧទាហរណ៍ម៉ូដែល AI** | Linear Regression (MSE), Logistic Regression, Ridge/Lasso, Soft-Margin SVM | Deep Neural Networks (MLP, CNN, RNN), Transformers, LLMs |
| **ចំណុចអប្បបរមា** | ធានាថា Local Min = Global Min | មាន Local Minima ច្រើន, Saddle Points និង Plateaus |
| **ឥទ្ធិពលនៃចំណុចចាប់ផ្តើម** | មិនសំខាន់ (តែងតែរួមគ្នាទៅដល់តម្លៃកំហុសដូចគ្នា) | សំខាន់ខ្លាំង (ត្រូវការ Xavier/He Initialization) |
| **ការផ្ទៀងផ្ទាត់ភាពប៉ោង** | $\mathbf{H}_f(\mathbf{x}) \succeq 0$ គ្រប់ទីកន្លែង | $\mathbf{H}_f(\mathbf{x})$ មាន Eigenvalues អវិជ្ជមាននៅតំបន់ខ្លះ |
| **Optimizers សមស្រប** | Closed-form, GD, L-BFGS, Newton's Method | Mini-batch SGD + Momentum, Adam, AdamW |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការផ្ទៀងផ្ទាត់ភាពប៉ោងតាមរយៈ Eigenvalues នៃម៉ាទ្រីស Hessian ក្នុង PyTorch

```python
import torch
from torch.autograd.functional import hessian

# អនុគមន៍ទី ១ (Strictly Convex): f1(x, y) = 3x^2 + 2xy + 2y^2
def f_convex(v: torch.Tensor) -> torch.Tensor:
    return 3.0 * v[0]**2 + 2.0 * v[0] * v[1] + 2.0 * v[1]**2

# អនុគមន៍ទី ២ (Non-Convex): f2(x, y) = x^4 - 4x^2 + y^2
def f_nonconvex(v: torch.Tensor) -> torch.Tensor:
    return v[0]**4 - 4.0 * v[0]**2 + v[1]**2

test_points = [
    torch.tensor([0.0, 0.0], dtype=torch.float64),
    torch.tensor([1.5, -1.0], dtype=torch.float64),
    torch.tensor([-0.5, 2.0], dtype=torch.float64),
]

for name, func in [("f_convex", f_convex), ("f_nonconvex", f_nonconvex)]:
    print(f"=== ពិនិត្យភាពប៉ោងនៃ {name} ===")
    for pt in test_points:
        H = hessian(func, pt)
        eigs = torch.linalg.eigvalsh(H)
        is_psd = bool(torch.all(eigs >= -1e-7))
        print(f"  Point {str(pt.tolist()):12} | Eigenvalues: {[round(e, 2) for e in eigs.tolist()]} | H >= 0 (PSD): {is_psd}")
    print()
```

* **ការសង្កេត៖** `f_convex` មាន Eigenvalues វិជ្ជមានគ្រប់ចំណុចទាំងអស់ (`[2.76, 7.24]`) ព្រោះ Hessian របស់វាថេរ និង Positive Definite។ ចំណែក `f_nonconvex` មាន Eigenvalue អវិជ្ជមានត្រង់ `[0.0, 0.0]` (`-8.0`) និង `[-0.5, 2.0]` (`-5.0`) ដែលបញ្ជាក់ថាវាជា **Non-Convex**។

### ៣.២ ការពិសោធន៍ឥទ្ធិពលនៃចំណុចចាប់ផ្តើមលើ Convex ធៀបនឹង Non-Convex (`scipy.optimize`)

```python
import numpy as np
from scipy.optimize import minimize

# 1. អនុគមន៍ Convex: f(x) = (x - 3)^2 + 5 -> Global Min តែមួយគត់ត្រង់ x* = 3.0, f(3) = 5.0
def convex_fn(x: np.ndarray) -> float:
    return float((x[0] - 3.0)**2 + 5.0)

# 2. អនុគមន៍ Non-Convex: g(x) = x^4 - 3x^3 + 2 + 1.5*sin(3x)
def nonconvex_fn(x: np.ndarray) -> float:
    return float(x[0]**4 - 3.0 * x[0]**3 + 2.0 + 1.5 * np.sin(3.0 * x[0]))

starting_points = [-2.0, 0.5, 4.0]

print("=== ១. លទ្ធផលលើ Convex Function (BFGS) ===")
for x0 in starting_points:
    res = minimize(convex_fn, x0=np.array([x0]), method="BFGS")
    print(f"  Start x0 = {x0:4.1f} -> Converged x* = {res.x[0]:7.4f} | Min Value = {res.fun:7.4f}")

print("\n=== ២. លទ្ធផលលើ Non-Convex Function (BFGS) ===")
for x0 in starting_points:
    res = minimize(nonconvex_fn, x0=np.array([x0]), method="BFGS")
    print(f"  Start x0 = {x0:4.1f} -> Converged x* = {res.x[0]:7.4f} | Min Value = {res.fun:7.4f}")
```

* **ការសង្កេត៖** ចំពោះ `convex_fn` មិនថាចាប់ផ្តើមពី `-2.0`, `0.5` ឬ `4.0` ទេ វាតែងតែរួមគ្នាទៅរក Global Minimum ដូចគ្នាបេះបិទ ($x^* = 3.0000$)។ ប៉ុន្តែចំពោះ `nonconvex_fn` ការចាប់ផ្តើមពី `-2.0` ជាប់គាំងក្នុង Local Minimum ផ្សេងពីការចាប់ផ្តើមពី `0.5` ឬ `4.0`។

### ៣.៣ ការដោះស្រាយ Constrained Optimization (SLSQP) និងទំនាក់ទំនងជាមួយ $L_2$ Regularization

ឧទាហរណ៍នេះបង្ហាញពីការបង្រួមអនុគមន៍កំហុស MSE នៃ Linear Regression ក្រោមលក្ខខណ្ឌកំណត់ $\|\mathbf{w}\|_2^2 \le C$ ធៀបនឹងការបូកតួ Ridge Penalty $\lambda \|\mathbf{w}\|_2^2$៖

```python
import numpy as np
from scipy.optimize import minimize

# បង្កើតទិន្នន័យ Linear Regression តូចមួយ
rng = np.random.default_rng(42)
X = rng.standard_normal((50, 2))
w_true = np.array([3.0, -2.0])
y = X @ w_true + rng.normal(0, 0.5, size=50)

def mse_loss(w: np.ndarray) -> float:
    return float(np.mean((X @ w - y) ** 2))

# 1. ដំណោះស្រាយគ្មានលក្ខខណ្ឌកំណត់ (Unconstrained OLS)
res_ols = minimize(mse_loss, x0=np.zeros(2), method="BFGS")
w_ols = res_ols.x

# 2. ដំណោះស្រាយមានលក្ខខណ្ឌវិសមភាព ||w||_2^2 <= C (C = 4.0 < ||w_ols||_2^2)
C = 4.0
# ក្នុង SciPy SLSQP លក្ខខណ្ឌវិសមភាព 'ineq' ត្រូវសរសេរជា fun(w) >= 0 => C - ||w||_2^2 >= 0
constraint = {"type": "ineq", "fun": lambda w: C - np.sum(w ** 2)}
res_constrained = minimize(mse_loss, x0=np.zeros(2), method="SLSQP", constraints=constraint)
w_con = res_constrained.x

print(f"Unconstrained OLS -> w = {np.round(w_ols, 4)} | ||w||_2^2 = {np.sum(w_ols**2):.4f}")
print(f"Constrained (C=4) -> w = {np.round(w_con, 4)} | ||w||_2^2 = {np.sum(w_con**2):.4f}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **អនុគមន៍ប៉ោង (Convex Function)** ផ្ទៀងផ្ទាត់វិសមភាព Jensen និងមានម៉ាទ្រីស Hessian ជា Positive Semi-Definite ($\mathbf{H}_f(\mathbf{x}) \succeq 0$) គ្រប់ទីកន្លែង។ លក្ខណៈដ៏អស្ចារ្យរបស់វាគឺ **គ្រប់ Local Minimum ទាំងអស់គឺជា Global Minimum**។
* ម៉ូដែល Machine Learning ក្លាស៊ីក (Linear/Logistic Regression, Ridge/Lasso, SVM) ភាគច្រើនជាបញ្ហា **Convex** ចំណែក **Deep Neural Networks** ជាបញ្ហា **Non-Convex** ដែលសម្បូរទៅដោយ **Saddle Points**, Local Minima និង Plateaus។
* វិធី **Lagrange Multipliers** និងលក្ខខណ្ឌ **KKT** បម្លែងបញ្ហា Constrained Optimization ទៅជាការបូកតួពិន័យ (Penalty Term) ដែលជាមូលដ្ឋានគណិតវិទ្យាផ្ទាល់នៃបច្ចេកទេស **$L_1 / L_2$ Regularization** ក្នុង AI។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ផ្ទៀងផ្ទាត់ដោយដៃ (តាមរយៈដេរីវេលំដាប់ទី ២) ថាតើអនុគមន៍ខាងក្រោមណាខ្លះជាអនុគមន៍ប៉ោង (Convex) លើដែនកំណត់របស់វា៖
   * ក) $f(x) = e^{2x} + x^2$ លើ $\mathbb{R}$
   * ខ) $g(x) = x^3 - 3x$ លើ $\mathbb{R}$
   * គ) $h(x) = -\ln(x)$ លើ $(0, +\infty)$
2. ហេតុអ្វីបានជាការបន្ថែមតួ $L_2$ Regularization ($\lambda \|\mathbf{w}\|_2^2$ ដែល $\lambda > 0$) ទៅក្នុងអនុគមន៍កំហុស MSE នៃ Linear Regression ($L(\mathbf{w}) = \frac{1}{N}\|\mathbf{X}\mathbf{w} - \mathbf{y}\|_2^2 + \lambda\|\mathbf{w}\|_2^2$) ធានាថាអនុគមន៍កំហុសថ្មីក្លាយជា **Strictly Convex** (មានចំណុចអប្បបរមាសកលតែមួយគត់) ទោះបីជាម៉ាទ្រីសទិន្នន័យ $\mathbf{X}$ មាន Multicollinearity ក៏ដោយ? *(ជំនួយ៖ គណនាម៉ាទ្រីស Hessian នៃ $L(\mathbf{w})$)*។
3. ពន្យល់ពីមូលហេតុដែល **Saddle Points** កើតមានញឹកញាប់ជាង **Local Minima** ខ្លាំងណាស់នៅក្នុងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិតដែលមានវិមាត្រខ្ពស់ ($n \gg 1000$)។
4. ពន្យល់ពីភាពខុសគ្នារវាង **Sharp Minimum** និង **Flat Minimum** ក្នុងផ្ទៃកំហុស Deep Learning។ តើមួយណាផ្តល់លទ្ធផលល្អជាងលើទិន្នន័យ Test? ហេតុអ្វី?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (ជាប់គាំងត្រង់ចំណុចស្ថិរដែលមិនមែនជា Minimum)៖** និស្សិតម្នាក់ប្រើ PyTorch Gradient Descent ដើម្បីរកចំណុចអប្បបរមានៃអនុគមន៍ Non-Convex $f(x) = x^4 - 4x^2 + 5$ ដោយចាប់ផ្តើមពី $x_0 = 0.0$ ប៉ុន្តែក្រោយរត់ ១,០០០ ជុំ តម្លៃ $x$ នៅតែជាប់គាំងត្រង់ `0.0` ហើយកំហុសនៅដដែលគឺ `5.0` (ខណៈ Global Minimum ពិតគឺ `1.0` ត្រង់ $x = \pm\sqrt{2}$)៖

```python
import torch

x = torch.tensor(0.0, requires_grad=True)
lr = 0.01
for _ in range(1000):
    loss = x**4 - 4*x**2 + 5
    loss.backward()
    with torch.no_grad():
        x -= lr * x.grad
        x.grad.zero_()

print(f"Final x = {x.item():.4f}, Loss = {(x**4 - 4*x**2 + 5).item():.4f}")
```

* **សំណួរ៖**
  1. ហេតុអ្វីបានជា `x` មិនព្រមផ្លាស់ទីចេញពី `0.0` ទាល់តែសោះ? តើ $x = 0$ ជាចំណុចប្រភេទណាសម្រាប់អនុគមន៍នេះ?
  2. តើត្រូវកែសម្រួលអ្វីខ្លះដើម្បីឱ្យកូដនេះរកឃើញ Global Minimum?

**ករណីទី ២ (`scipy.optimize.minimize` មិនគោរពលក្ខខណ្ឌកំណត់)៖** និស្សិតម្នាក់ចង់បង្រួម $f(x_1, x_2) = x_1^2 + x_2^2$ ក្រោមលក្ខខណ្ឌ $x_1 + 2x_2 = 5$ ប៉ុន្តែកម្មវិធីបែរជាត្រឡប់ចម្លើយ `[0.0, 0.0]` ដែលបំពានលក្ខខណ្ឌ ($0 + 0 \neq 5$)៖

```python
import numpy as np
from scipy.optimize import minimize

res = minimize(
    lambda x: x[0]**2 + x[1]**2,
    x0=np.array([1.0, 1.0]),
    method="BFGS",
    constraints={"type": "eq", "fun": lambda x: x[0] + 2*x[1] - 5}
)
print("Result x:", res.x)  # Output: [0., 0.] + RuntimeWarning!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `method="BFGS"` មិនអើពើនឹងប៉ារ៉ាម៉ែត្រ `constraints`? តើត្រូវប្តូរ `method` ទៅជាអ្វីដើម្បីដោះស្រាយបញ្ហា Constrained Optimization ក្នុង SciPy?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការវិភាគ និងស្វែងរក Global Minimum លើអនុគមន៍ Non-Convex ដោយ Multi-Start Optimization)៖**
   * ឱ្យអនុគមន៍ $f_2(x) = x^4 - 4x^2 + x + 5$ លើចន្លោះ $x \in [-2.5, 2.5]$។
   * សរសេរកូដ Python ប្រើ `scipy.optimize.minimize` ដោយដំណើរការពីចំណុចចាប់ផ្តើម $5$ ផ្សេងគ្នា (`[-2.5, -1.0, 0.0, 1.0, 2.5]`) រួចកត់ត្រាចំណុចរួមគ្នាទាំងអស់ ហើយជ្រើសរើសយក **Global Minimum** ដោយស្វ័យប្រវត្តិ។
   * *(ស្រេចចិត្ត)* ប្រើ `matplotlib` គូសក្រាហ្វ $f_2(x)$ និងគូសចំណុចបង្ហាញ Local Minimum និង Global Minimum។
2. **លំហាត់ទី ២ (ការដោះស្រាយ Constrained Optimization ដោយដៃ និង SciPy)៖**
   * រកតម្លៃអប្បបរមានៃអនុគមន៍ $f(x_1, x_2) = x_1^2 + x_2^2$ ក្រោមលក្ខខណ្ឌសមភាព $x_1 + 2x_2 = 5$៖
     * **ភារកិច្ចទី ១៖** ដោះស្រាយដោយដៃដោយប្រើវិធី **Lagrange Multiplier** ដើម្បីរក $x_1^*, x_2^*, \lambda^*$ និងតម្លៃអប្បបរមា $f(x_1^*, x_2^*)$។
     * **ភារកិច្ចទី ២៖** សរសេរកូដ Python ប្រើ `scipy.optimize.minimize` ជាមួយ `method="SLSQP"` ដើម្បីផ្ទៀងផ្ទាត់ចម្លើយ។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ផ្ទៀងផ្ទាត់ដោយដេរីវេលំដាប់ទី ២៖
   * **ក)** $f'(x) = 2e^{2x} + 2x \implies f''(x) = 4e^{2x} + 2 > 0$ ចំពោះគ្រប់ $x \in \mathbb{R}$ $\implies$ **Strictly Convex**។
   * **ខ)** $g'(x) = 3x^2 - 3 \implies g''(x) = 6x$។ ដោយសារ $g''(x) < 0$ ចំពោះ $x < 0$ $\implies$ **Non-Convex** លើ $\mathbb{R}$។
   * **គ)** $h'(x) = -\frac{1}{x} \implies h''(x) = \frac{1}{x^2} > 0$ ចំពោះគ្រប់ $x > 0$ $\implies$ **Strictly Convex**។
2. ម៉ាទ្រីស Hessian នៃ $L(\mathbf{w}) = \frac{1}{N}\|\mathbf{X}\mathbf{w} - \mathbf{y}\|_2^2 + \lambda\|\mathbf{w}\|_2^2$ គឺ៖
   $$\mathbf{H}_L(\mathbf{w}) = \frac{2}{N}\mathbf{X}^T\mathbf{X} + 2\lambda\mathbf{I}$$
   ដោយសារ $\frac{2}{N}\mathbf{X}^T\mathbf{X}$ ជាម៉ាទ្រីស Positive Semi-Definite (គ្រប់ Eigenvalues $\ge 0$) នៅពេលបូក $2\lambda\mathbf{I}$ ($\lambda > 0$) គ្រប់ Eigenvalues ទាំងអស់នឹងកើនឡើងយ៉ាងតិច $2\lambda > 0$។ ដូច្នេះ $\mathbf{H}_L(\mathbf{w}) \succ 0$ (Positive Definite) គ្រប់ទីកន្លែង ដែលធានាថាអនុគមន៍ជា **Strongly / Strictly Convex** ទោះ $\mathbf{X}$ មាន Multicollinearity ក៏ដោយ។
3. ត្រង់ចំណុចស្ថិរក្នុងលំហ $n$ វិមាត្រ បើសន្មតថាសញ្ញានៃ Eigenvalue នីមួយៗនៃ Hessian មានឱកាសវិជ្ជមាន ឬអវិជ្ជមានស្មើគ្នា ($1/2$) នោះប្រូបាប៊ីលីតេដែលគ្រប់ Eigenvalues ទាំង $n$ វិជ្ជមានព្រមគ្នា (Local Minimum) គឺត្រឹម $(1/2)^n$ ដែលតូចជិតសូន្យពេល $n$ ធំ។ ផ្ទុយទៅវិញ ឱកាសដែលមានទាំង Eigenvalues វិជ្ជមាន និងអវិជ្ជមានលាយគ្នា (Saddle Point) គឺ $1 - 2/2^n \approx 100\%$។
4. **Flat Minimum** មានភាពកោងទាប (Eigenvalues នៃ Hessian តូច) ដូច្នេះនៅពេលផ្ទៃកំហុសនៃទិន្នន័យ Test រំកិលបន្តិចពីទិន្នន័យ Train តម្លៃកំហុសនៅតែទាប (Generalization ល្អ)។ ផ្ទុយទៅវិញ **Sharp Minimum** មានជញ្ជាំងចោតខ្លាំង ដូច្នេះការរំកិលបន្តិចធ្វើឱ្យ Test Loss កើនឡើងភ្លាមៗ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖**
   * ត្រង់ $x = 0.0$ យើងមាន $f'(0) = 4(0)^3 - 8(0) = 0$ (ជា **Local Maximum** ព្រោះ $f''(0) = -8 < 0$)។ ដោយសារក្រាដ្យង់ស្មើ $0$ រូបមន្ត $x \leftarrow x - \eta \cdot 0$ មិនធ្វើឱ្យ `x` ផ្លាស់ទីឡើយ។
   * ដំណោះស្រាយ៖ កំណត់ចំណុចចាប់ផ្តើមចៃដន្យមិនសូន្យ (ឧ. `x = torch.tensor(0.1, requires_grad=True)` ឬប្រើ Random Initialization)។
2. **ករណីទី ២៖** ក្បួនដោះស្រាយ `BFGS` ត្រូវបានរចនាឡើងសម្រាប់តែ **Unconstrained Optimization** ប៉ុណ្ណោះ ដូច្នេះវាព្រងើយកន្តើយនឹង `constraints`។ កូដកែសម្រួល៖ ប្តូរ `method="SLSQP"` (ឬ `method="trust-constr"`)។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
from scipy.optimize import minimize

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Multi-Start Optimization លើ Non-Convex Function ---
def f2(x: np.ndarray) -> float:
    return float(x[0]**4 - 4.0 * x[0]**2 + x[0] + 5.0)

starts = [-2.5, -1.0, 0.0, 1.0, 2.5]
results = []
print("=== Lab 1: Multi-Start Optimization on f2(x) = x^4 - 4x^2 + x + 5 ===")
for x0 in starts:
    res = minimize(f2, x0=np.array([x0]), method="BFGS")
    results.append((res.x[0], res.fun))
    print(f"  Start x0 = {x0:5.1f} -> Converged x* = {res.x[0]:7.4f} | f2(x*) = {res.fun:7.4f}")

best_x, best_val = min(results, key=lambda pair: pair[1])
print(f"--> Best (Global) Minimum Found: x* = {best_x:.4f}, f2(x*) = {best_val:.4f}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Lagrange Multiplier vs SciPy SLSQP ---
# ដំណោះស្រាយដោយដៃ៖
# L(x1, x2, lam) = x1^2 + x2^2 + lam*(x1 + 2*x2 - 5)
# dL/dx1 = 2*x1 + lam = 0    => x1 = -lam / 2
# dL/dx2 = 2*x2 + 2*lam = 0  => x2 = -lam
# ជំនួសចូលលក្ខខណ្ឌ x1 + 2*x2 = 5 => -lam/2 - 2*lam = 5 => lam = -2
# ដូច្នេះ x1* = 1.0, x2* = 2.0, និង f(1, 2) = 1^2 + 2^2 = 5.0
res_lagrange = minimize(
    lambda x: x[0]**2 + x[1]**2,
    x0=np.array([0.0, 0.0]),
    method="SLSQP",
    constraints={"type": "eq", "fun": lambda x: x[0] + 2.0 * x[1] - 5.0}
)

print("=== Lab 2: Constrained Optimization (SLSQP) ===")
print(f"Analytical Solution: x* = [1.0000, 2.0000] | f(x*) = 5.0000")
print(f"SciPy SLSQP Result : x* = {np.round(res_lagrange.x, 4).tolist()} | f(x*) = {res_lagrange.fun:.4f}")
print(f"Constraint Check (x1 + 2*x2 == 5): {np.isclose(res_lagrange.x[0] + 2*res_lagrange.x[1], 5.0)}")
```