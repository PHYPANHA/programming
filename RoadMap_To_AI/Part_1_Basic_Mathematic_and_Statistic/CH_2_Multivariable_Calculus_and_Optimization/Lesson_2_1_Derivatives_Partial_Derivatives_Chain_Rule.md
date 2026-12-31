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

### មេរៀនទី ២.១៖ ដេរីវេ ដេរីវេដោយផ្នែក និងវិធានច្រវាក់
*(Derivatives, Partial Derivatives, and Chain Rule)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch (`Autograd`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ពន្យល់ពីនិយមន័យ និងអត្ថន័យធរណីមាត្រ** នៃ **ដេរីវេ (Derivative)** និងគណនាដេរីវេនៃអនុគមន៍ស្នូលដែលប្រើក្នុង Machine Learning និង Deep Learning (អនុគមន៍ស្វ័យគុណ អិចស្ប៉ូណង់ស្យែល លោការីត Sigmoid, Tanh និង ReLU)។
2. **គណនាដេរីវេដោយផ្នែក (Partial Derivatives)** នៃអនុគមន៍ពហុអថេរ ដើម្បីវាស់វែងឥទ្ធិពលនៃប៉ារ៉ាម៉ែត្រនីមួយៗ (Weights & Biases) ទៅលើអនុគមន៍កំហុស (Loss Function)។
3. **អនុវត្តវិធានច្រវាក់ (The Chain Rule)** លើអនុគមន៍បណ្តាក់ (Composite Functions) និងពន្យល់ពីតួនាទីស្នូលរបស់វាក្នុង **Computational Graphs** និងក្បួនដោះស្រាយ **Backpropagation**។
4. **ប្រើប្រាស់យន្តការ Automatic Differentiation (`Autograd`) ក្នុង PyTorch** និងវិធី **Numerical Differentiation ក្នុង NumPy** ដើម្បីគណនាដេរីវេដោយស្វ័យប្រវត្តិ ផ្ទៀងផ្ទាត់ភាពត្រឹមត្រូវ និងដោះស្រាយកំហុសបច្ចេកទេសញឹកញាប់ក្នុងការហ្វឹកហាត់ម៉ូដែល AI។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងជំពូកទី ១ យើងបានសិក្សាពីរបៀបតំណាងទិន្នន័យ និងប៉ារ៉ាម៉ែត្រជាវ៉ិចទ័រ ម៉ាទ្រីស និងតង់ស័រ។ នៅក្នុងជំពូកទី ២ នេះ យើងនឹងសិក្សាពីរបៀបដែលម៉ូដែល AI **"រៀន"** ពីទិន្នន័យ។ តាមន័យគណិតវិទ្យា ការរៀនគឺជាការកែសម្រួលប៉ារ៉ាម៉ែត្រ (Weights និង Biases) ជាបន្តបន្ទាប់ ដើម្បីបង្រួម **អនុគមន៍កំហុស (Loss Function)** ឱ្យតូចបំផុត។ **កាល់គុលុសដេរីវេ (Differential Calculus)** គឺជាឧបករណ៍ដែលប្រាប់យើងយ៉ាងច្បាស់ថា តើការផ្លាស់ប្តូរប៉ារ៉ាម៉ែត្រនីមួយៗបន្តិចបន្តួច ធ្វើឱ្យកំហុសកើនឡើង ឬថយចុះក្នុងកម្រិតណា។

---

### ២.១ ដេរីវេនៃអនុគមន៍មួយអថេរ (Derivatives of Single-Variable Functions)

**ដេរីវេ** នៃអនុគមន៍ $f: \mathbb{R} \to \mathbb{R}$ ធៀបនឹងអថេរ $x$ គឺជាអត្រាបម្រែបម្រួលភ្លាមៗនៃ $f(x)$ នៅពេល $x$ ប្រែប្រួលបន្តិចបន្តួចបំផុត ($h \to 0$)៖

$$f'(x) = \frac{df}{dx} = \lim_{h \to 0} \frac{f(x + h) - f(x)}{h}$$

#### អត្ថន័យធរណីមាត្រ និងការសម្រេចចិត្តក្នុង Optimization
$f'(x)$ គឺជា **មេគុណប្រាប់ទិស (Slope)** នៃបន្ទាត់ប៉ះខ្សែកោង $y = f(x)$ ត្រង់ចំណុច $x$៖
* បើ $f'(x) > 0$៖ អនុគមន៍កំពុង **កើនឡើង** (ដូច្នេះដើម្បីបន្ថយកំហុស យើងត្រូវ **បន្ថយ** តម្លៃ $x$)។
* បើ $f'(x) < 0$៖ អនុគមន៍កំពុង **ចុះ** (ដូច្នេះដើម្បីបន្ថយកំហុស យើងត្រូវ **បង្កើន** តម្លៃ $x$)។
* បើ $f'(x) = 0$៖ ចំណុចស្ថិរ (**Stationary Point**) ដែលអាចជាចំណុចអប្បបរមា អតិបរមា ឬចំណុចរបត់ (Inflection Point)។

#### វិធានដេរីវេគ្រឹះ (Core Differentiation Rules)
សម្រាប់អនុគមន៍ $u(x), v(x)$ ដែលមានដេរីវេ និងចំនួនថេរ $c \in \mathbb{R}$៖
* **លក្ខណៈលីនែអ៊ែរ (Linearity)៖** $\frac{d}{dx}[a u(x) + b v(x)] = a u'(x) + b v'(x)$
* **វិធានផលគុណ (Product Rule)៖** $\frac{d}{dx}[u(x) v(x)] = u'(x) v(x) + u(x) v'(x)$
* **វិធានផលចែក (Quotient Rule)៖** $\frac{d}{dx}\left[\frac{u(x)}{v(x)}\right] = \frac{u'(x) v(x) - u(x) v'(x)}{[v(x)]^2}$ (ចំពោះ $v(x) \neq 0$)

#### តារាងរូបមន្តដេរីវេសំខាន់ៗសម្រាប់ Machine Learning និង Deep Learning

| អនុគមន៍ $f(x)$ | ដេរីវេ $f'(x)$ | ការប្រើប្រាស់ស្នូលក្នុង ML / DL |
| :--- | :--- | :--- |
| $c$ (ចំនួនថេរ) | $0$ | តួថេរក្នុងអនុគមន៍កំហុស |
| $x^n$ | $n x^{n-1}$ | Mean Squared Error (MSE), $L_2$ Regularization |
| $e^x$ | $e^x$ | Softmax, Exponential Distributions |
| $\ln(x)$ (ចំពោះ $x > 0$) | $\frac{1}{x}$ | Cross-Entropy Loss, Log-Likelihood |
| $\sigma(x) = \frac{1}{1 + e^{-x}}$ | $\sigma(x)(1 - \sigma(x))$ | Sigmoid Activation (Binary Classification) |
| $\tanh(x) = \frac{e^x - e^{-x}}{e^x + e^{-x}}$ | $1 - \tanh^2(x)$ | Tanh Activation (RNNs, LSTM, GRU) |
| $\text{ReLU}(x) = \max(0, x)$ | $\begin{cases} 1 & \text{បើ } x > 0 \\ 0 & \text{បើ } x < 0 \end{cases}$ | Activation ស្តង់ដារក្នុង Deep Neural Networks (CNN/MLP) |

*(ចំណាំបច្ចេកទេស៖ ត្រង់ $x = 0$ អនុគមន៍ $\text{ReLU}(x)$ មានជ្រុងស្រួចដែលមិនអាចរកដេរីវេតាមនិយមន័យក្លាស៊ីកបានទេ ប៉ុន្តែក្នុងវិស្វកម្ម Deep Learning គេប្រើ **Subgradient** ដោយកំណត់តម្លៃដេរីវេត្រង់ $x = 0$ ស្មើ $0$)*។

---

### ២.២ ដេរីវេដោយផ្នែក (Partial Derivatives)

ម៉ូដែល AI ពិតប្រាកដមានប៉ារ៉ាម៉ែត្រច្រើន (រាប់ពាន់ រហូតដល់រាប់ពាន់លានក្នុង LLMs) ដូច្នេះអនុគមន៍កំហុសគឺជាអនុគមន៍ពហុអថេរ $f(x_1, x_2, \dots, x_n)$។ **ដេរីវេដោយផ្នែក** នៃ $f$ ធៀបនឹងអថេរ $x_i$ តាងដោយ $\frac{\partial f}{\partial x_i}$ (សញ្ញា $\partial$ ហៅថា *del* ឬ *partial*) ត្រូវបានគណនាដោយ **រក្សាទុកអថេរផ្សេងទៀតទាំងអស់ជាចំនួនថេរ (Constants)**៖

$$\frac{\partial f}{\partial x_i} = \lim_{h \to 0} \frac{f(x_1, \dots, x_i + h, \dots, x_n) - f(x_1, \dots, x_i, \dots, x_n)}{h}$$

* **អត្ថន័យធរណីមាត្រ៖** ប្រសិនបើ $z = f(x, y)$ ជាផ្ទៃភ្នំ $3\text{D}$ នោះ $\frac{\partial f}{\partial x}$ ជាចំណោតនៃផ្ទៃភ្នំនៅពេលយើងដើរតាមទិសដៅអ័ក្ស $x$ (រក្សា $y$ ឱ្យថេរ) ហើយ $\frac{\partial f}{\partial y}$ ជាចំណោតនៅពេលដើរតាមទិសដៅអ័ក្ស $y$ (រក្សា $x$ ឱ្យថេរ)។

#### ឧទាហរណ៍គណនាជាក់ស្តែងក្នុង Linear Regression
ឧបមាថាសម្រាប់ទិន្នន័យមួយគំរូ $(x, y)$ ម៉ូដែលទស្សន៍ទាយគឺ $\hat{y} = wx + b$ និងអនុគមន៍កំហុសការ៉េគឺ៖

$$L(w, b) = (wx + b - y)^2$$

យើងរកដេរីវេដោយផ្នែកធៀបនឹងប៉ារ៉ាម៉ែត្រ $w$ និង $b$ (ដោយទុកទិន្នន័យ $x, y$ ជាចំនួនថេរ)៖
* **ធៀបនឹង $w$ (ទុក $b$ ជាចំនួនថេរ)៖**
  $$\frac{\partial L}{\partial w} = 2(wx + b - y) \cdot \frac{\partial}{\partial w}(wx + b - y) = 2(\hat{y} - y) \cdot x$$
* **ធៀបនឹង $b$ (ទុក $w$ ជាចំនួនថេរ)៖**
  $$\frac{\partial L}{\partial b} = 2(wx + b - y) \cdot \frac{\partial}{\partial b}(wx + b - y) = 2(\hat{y} - y) \cdot 1 = 2(\hat{y} - y)$$

---

### ២.៣ វិធានច្រវាក់ (The Chain Rule) និង Computational Graphs

នៅក្នុង Deep Learning ទិន្នន័យបញ្ចូលត្រូវឆ្លងកាត់ស្រទាប់ (Layers) និងអនុគមន៍សកម្ម (Activations) ជាច្រើនបន្តបន្ទាប់គ្នា ដែលបង្កើតជា **អនុគមន៍បណ្តាក់ (Composite Function)** ដូចជា $L = f(g(h(x)))$។ **វិធានច្រវាក់** គឺជាច្បាប់គណិតវិទ្យាដែលអនុញ្ញាតឱ្យយើងគណនាដេរីវេនៃអនុគមន៍បណ្តាក់ដោយគុណដេរីវេតាមដំណាក់កាលនីមួយៗ។

#### ១. វិធានច្រវាក់មួយអថេរ (Single-Variable Chain Rule)
ប្រសិនបើ $y = f(u)$ និង $u = g(x)$ នោះ៖

$$\frac{dy}{dx} = \frac{dy}{du} \cdot \frac{du}{dx}$$

#### ២. វិធានច្រវាក់ពហុអថេរ (Multivariable Chain Rule)
ប្រសិនបើ $z = f(u, v)$ ដែលទាំង $u = g(t)$ និង $v = h(t)$ សុទ្ធតែអាស្រ័យលើអថេរ $t$ (ពោលគឺ $t$ ជះឥទ្ធិពលលើ $z$ តាម **ផ្លូវច្រើនជាងមួយ**) នោះដេរីវេសរុបគឺជា **ផលបូកនៃផ្លូវទាំងអស់**៖

$$\frac{dz}{dt} = \frac{\partial z}{\partial u}\frac{du}{dt} + \frac{\partial z}{\partial v}\frac{dv}{dt}$$

*(គោលការណ៍នេះសំខាន់ខ្លាំងក្នុងស្ថាបត្យកម្ម ResNet ឬ Transformers ដែលមាន Skip Connections ព្រោះក្រាដ្យង់ត្រូវបូកបញ្ចូលគ្នាត្រង់ចំណុចប្រសព្វ)*។

#### ៣. ដ្យាក្រាមគណនា (Computational Graph) និងក្បួន Backpropagation
ដើម្បីគណនាដេរីវេលើបណ្តាញសរសៃប្រសាទដ៏ស្មុគស្មាញ Frameworks ទំនើប (ដូចជា PyTorch) បម្លែងសមីការទៅជា **Computational Graph**៖

```
  Forward Pass (គណនាពីឆ្វេងទៅស្តាំ):
  [w, x] ---> ( * ) ---> p = w*x ---> ( + b ) ---> z = p + b ---> ( - y ) ---> e ---> ( ^2 ) ---> L

  Backward Pass (អនុវត្ត Chain Rule ពីស្តាំមកឆ្វេង):
  dL/dw <--- [x] <--- dL/dp <--- [1] <--- dL/dz <--- [1] <--- dL/de <--- [2e] <--- dL/dL = 1
```

នៅគ្រប់ប្រមាណវិធី (Node) នីមួយៗក្នុងជំហាន **Backward Pass** យើងប្រើរូបមន្តស្នូលនៃ Backpropagation៖

$$\text{Downstream Gradient} = \text{Upstream Gradient} \times \text{Local Gradient}$$

ឧទាហរណ៍៖ ដើម្បីរក $\frac{\partial L}{\partial w}$ ពីដ្យាក្រាមខាងលើ យើងគុណដេរីវេតាមច្រវាក់៖

$$\frac{\partial L}{\partial w} = \underbrace{\frac{\partial L}{\partial e}}_{2e} \cdot \underbrace{\frac{\partial e}{\partial z}}_{1} \cdot \underbrace{\frac{\partial z}{\partial p}}_{1} \cdot \underbrace{\frac{\partial p}{\partial w}}_{x} = 2e \cdot x = 2(wx + b - y)x$$

---

### ២.៤ វិធីសាស្ត្រគណនាដេរីវេទាំង ៣ ក្នុងវិទ្យាសាស្ត្រកុំព្យូទ័រ

| វិធីសាស្ត្រ | គោលការណ៍ដំណើរការ | គុណសម្បត្តិ | គុណវិបត្តិ | ការប្រើប្រាស់ក្នុង AI |
| :--- | :--- | :--- | :--- | :--- |
| **Symbolic Diff.** (SymPy) | បំប្លែងរូបមន្តពិជគណិតដោយស្វ័យប្រវត្តិ | ផ្តល់រូបមន្តពិត $100\%$ | រូបមន្តរីកធំមហាសាល (Expression Swell) លើបណ្តាញជ្រៅ | ការស្រាវជ្រាវគណិតវិទ្យា |
| **Numerical Diff.** (Finite Diff.) | ប៉ាន់ស្មានតាម $\frac{f(x+h) - f(x-h)}{2h}$ | សរសេរងាយបំផុត (១ បន្ទាត់) | យឺតខ្លាំង ($O(n)$ ដងនៃ Forward Pass) និងមានកំហុសបង្គត់ | **Gradient Checking** ដើម្បីផ្ទៀងផ្ទាត់កូដ |
| **Automatic Diff.** (PyTorch Autograd) | អនុវត្ត Chain Rule លើ Computational Graph (Reverse Mode) | **លឿនបំផុត ($O(1)$ Backward Pass)** និងសុក្រឹតដល់កម្រិត Machine Precision | ត្រូវការ RAM/VRAM ដើម្បីផ្ទុកតម្លៃកណ្តាលពី Forward Pass | **ស្តង់ដារឧស្សាហកម្ម Deep Learning** |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនាដេរីវេបែបតួលេខ (Forward ធៀបនឹង Central Difference) ក្នុង NumPy

ការប្រើ **Central Difference** $\frac{f(x+h) - f(x-h)}{2h}$ មានភាពសុក្រឹតខ្ពស់ជាង **Forward Difference** $\frac{f(x+h) - f(x)}{h}$ ខ្លាំង (កំហុស $O(h^2)$ ធៀបនឹង $O(h)$)។

```python
import numpy as np

def f(x: float) -> float:
    return x**3 + 2.0 * x**2 - 5.0 * x + 1.0

def f_prime_exact(x: float) -> float:
    return 3.0 * x**2 + 4.0 * x - 5.0

def forward_diff(func, x: float, h: float = 1e-5) -> float:
    return (func(x + h) - func(x)) / h

def central_diff(func, x: float, h: float = 1e-5) -> float:
    return (func(x + h) - func(x - h)) / (2.0 * h)

x_val = 2.0
exact = f_prime_exact(x_val)
fwd = forward_diff(f, x_val)
cen = central_diff(f, x_val)

print(f"Exact Derivative   at x={x_val}: {exact:.10f}")
print(f"Forward Difference at x={x_val}: {fwd:.10f} | Error: {abs(exact - fwd):.2e}")
print(f"Central Difference at x={x_val}: {cen:.10f} | Error: {abs(exact - cen):.2e}")
```

### ៣.២ ការប្រើប្រាស់ PyTorch Autograd លើអនុគមន៍ពហុអថេរ និង Activation Functions

នៅពេលយើងកំណត់ `requires_grad=True` លើតង់ស័រ PyTorch នឹងកត់ត្រាគ្រប់ប្រមាណវិធីទាំងអស់ទៅក្នុង Computational Graph ហើយគណនាដេរីវេដោយផ្នែកដោយស្វ័យប្រវត្តិនៅពេលហៅ `.backward()`។

```python
import torch

# ឧទាហរណ៍ទី ១៖ Linear Model y_pred = w * x + b និង Loss = (y_pred - y_true)^2
x = torch.tensor(3.0)
y_true = torch.tensor(10.0)

w = torch.tensor(2.0, requires_grad=True)
b = torch.tensor(1.0, requires_grad=True)

# 1. Forward Pass
y_pred = w * x + b               # 2*3 + 1 = 7.0
loss = (y_pred - y_true) ** 2    # (7 - 10)^2 = 9.0

# 2. Backward Pass (Automatic Chain Rule)
loss.backward()

# ផ្ទៀងផ្ទាត់ដោយដៃ៖ dL/dw = 2*(7 - 10)*3 = -18.0 | dL/db = 2*(7 - 10)*1 = -6.0
print("=== ឧទាហរណ៍ទី ១៖ Linear Regression Loss ===")
print(f"Loss   : {loss.item():.2f}")
print(f"dL/dw  : {w.grad.item():.2f} (Expected: -18.00)")
print(f"dL/db  : {b.grad.item():.2f} (Expected:  -6.00)\n")

# ឧទាហរណ៍ទី ២៖ ផ្ទៀងផ្ទាត់ដេរីវេនៃ Sigmoid និងការសម្អាត Gradient (zero_)
z = torch.tensor(0.5, requires_grad=True)
s = torch.sigmoid(z)
s.backward()

expected_sigmoid_grad = s.item() * (1.0 - s.item())
print("=== ឧទាហរណ៍ទី ២៖ Sigmoid Derivative ===")
print(f"PyTorch d(sigmoid)/dz : {z.grad.item():.6f}")
print(f"Formula s*(1 - s)     : {expected_sigmoid_grad:.6f}")

# ឧទាហរណ៍ទី ៣៖ ការបិទការតាមដាន Gradient ពេលធ្វើ Inference ដើម្បីសន្សំ RAM និងបង្កើនល្បឿន
with torch.no_grad():
    y_eval = w * x + b
print(f"\nEvaluation tensor requires_grad: {y_eval.requires_grad}")
```

### ៣.៣ ការសរសេរ Manual Backpropagation តាម Computational Graph ពីសូន្យ និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch

ឧទាហរណ៍នេះបង្ហាញពីណឺរ៉ូនមួយគ្រាប់ $a = \sigma(w x + b)$ និងកំហុស $L = \frac{1}{2}(a - y)^2$ ដោយគណនាទាំង Forward Pass និង Backward Pass តាមជំហានច្រវាក់នីមួយៗ៖

```python
import numpy as np
import torch

# តម្លៃបញ្ចូល និងប៉ារ៉ាម៉ែត្រដំបូង
x_val, y_val = 1.5, 1.0
w_val, b_val = -0.8, 0.5

# --- ផ្នែកទី ១៖ ការសរសេរ Forward & Manual Backward Pass ដោយដៃ (NumPy) ---
# Forward Pass (រក្សាទុកតម្លៃកណ្តាល p, z, a សម្រាប់ប្រើពេល Backward)
p = w_val * x_val
z = p + b_val
a = 1.0 / (1.0 + np.exp(-z))
loss_np = 0.5 * (a - y_val) ** 2

# Backward Pass (Upstream Gradient * Local Gradient ពីស្តាំមកឆ្វេង)
dL_da = (a - y_val)                # d(0.5*(a - y)^2)/da = (a - y)
da_dz = a * (1.0 - a)              # d(sigmoid(z))/dz = a*(1 - a)
dL_dz = dL_da * da_dz              # Chain Rule

dL_dp = dL_dz * 1.0                # dz/dp = 1
dL_db_manual = dL_dz * 1.0         # dz/db = 1
dL_dw_manual = dL_dp * x_val       # dp/dw = x

# --- ផ្នែកទី ២៖ ផ្ទៀងផ្ទាត់ជាមួយ PyTorch Autograd ---
w_t = torch.tensor(w_val, dtype=torch.float64, requires_grad=True)
b_t = torch.tensor(b_val, dtype=torch.float64, requires_grad=True)
a_t = torch.sigmoid(w_t * x_val + b_t)
loss_t = 0.5 * (a_t - y_val) ** 2
loss_t.backward()

print(f"Loss    -> Manual: {loss_np:.6f} | PyTorch: {loss_t.item():.6f}")
print(f"dL/dw   -> Manual: {dL_dw_manual:.6f} | PyTorch: {w_t.grad.item():.6f}")
print(f"dL/db   -> Manual: {dL_db_manual:.6f} | PyTorch: {b_t.grad.item():.6f}")
print(f"Exact Match: {np.isclose(dL_dw_manual, w_t.grad.item()) and np.isclose(dL_db_manual, b_t.grad.item())}")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **ដេរីវេ** $f'(x)$ វាស់អត្រាបម្រែបម្រួល និងចំណោតនៃអនុគមន៍មួយអថេរ ចំណែក **ដេរីវេដោយផ្នែក** $\frac{\partial f}{\partial x_i}$ វាស់អត្រាបម្រែបម្រួលនៃអនុគមន៍ពហុអថេរធៀបនឹងប៉ារ៉ាម៉ែត្រមួយ ដោយចាត់ទុកអថេរផ្សេងទៀតជាចំនួនថេរ។
* **វិធានច្រវាក់ (Chain Rule)** គឺជាគ្រឹះគណិតវិទ្យាដ៏សំខាន់បំផុតដែលធ្វើឱ្យក្បួនដោះស្រាយ **Backpropagation** អាចបញ្ជូនក្រាដ្យង់កំហុសពីស្រទាប់ចុងក្រោយត្រឡប់មកស្រទាប់ដំបូងនៃ Deep Neural Networks បាន។
* Frameworks ទំនើបដូចជា **PyTorch (`Autograd`)** ប្រើប្រាស់ **Reverse-Mode Automatic Differentiation** លើ Computational Graph ដើម្បីគណនាដេរីវេបានយ៉ាងលឿន និងសុក្រឹត ចំណែក **Numerical Differentiation (Central Difference)** ត្រូវបានប្រើជាឧបករណ៍ផ្ទៀងផ្ទាត់ (**Gradient Checking**)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវដេរីវេដោយផ្នែក $\frac{\partial f}{\partial x}$ និង $\frac{\partial f}{\partial y}$ នៃអនុគមន៍៖
   $$f(x, y) = 3x^2 y + e^{2y} - \ln(x) \quad (x > 0)$$
2. ចូរស្រាយបញ្ជាក់ដោយដៃ (ប្រើវិធានច្រវាក់) ថាដេរីវេនៃអនុគមន៍ Sigmoid $\sigma(x) = (1 + e^{-x})^{-1}$ គឺស្មើនឹង $\sigma'(x) = \sigma(x)(1 - \sigma(x))$។ រកតម្លៃអតិបរមានៃ $\sigma'(x)$ ហើយពន្យល់ដោយសង្ខេបថាតើវាទាក់ទងយ៉ាងណាទៅនឹងបញ្ហា **Vanishing Gradient** ក្នុង Deep Neural Networks?
3. ឱ្យអនុគមន៍ $z = u^2 + 3uv$ ដែល $u(t) = 2t$ និង $v(t) = t^2 - 1$។ ប្រើ **វិធានច្រវាក់ពហុអថេរ** ដើម្បីគណនា $\frac{dz}{dt}$ ត្រង់ $t = 2$។
4. ហេតុអ្វីបានជាវិធី **Numerical Differentiation** (Central Difference) មិនត្រូវបានប្រើដើម្បីហ្វឹកហាត់ Deep Neural Networks ដែលមានប៉ារ៉ាម៉ែត្រ $10^7$ ប៉ុន្តែគេប្រើ **Reverse-Mode Automatic Differentiation (Backpropagation)** ជំនួសវិញ?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Gradient Accumulation Bug)៖** និស្សិតម្នាក់សរសេររង្វិលជុំ (Loop) ដើម្បីគណនាដេរីវេនៃ `y = w ** 2` ត្រង់ `w = 3.0` ចំនួន $3$ ដងក្នុង PyTorch ប៉ុន្តែលទ្ធផល `w.grad` បែរជាកើនឡើងជារៀងរាល់ជុំ (`6.0`, `12.0`, `18.0`) ជំនួសឱ្យការរក្សាតម្លៃ `6.0`៖

```python
import torch

w = torch.tensor(3.0, requires_grad=True)
for step in range(3):
    y = w ** 2
    y.backward()
    print(f"Step {step + 1} -> w.grad = {w.grad.item()}")
```

* **សំណួរ៖** ហេតុអ្វីបានជា PyTorch បង្ហាញ `6.0, 12.0, 18.0`? តើត្រូវបន្ថែមបន្ទាត់កូដណាមួយក្នុង Loop ដើម្បីសម្អាតតម្លៃ Gradient មុននឹងគណនាជុំថ្មី?

**ករណីទី ២ (Non-Scalar `.backward()` Error)៖** និស្សិតម្នាក់ចង់គណនាដេរីវេនៃវ៉ិចទ័រ `y = x ** 2` ធៀបនឹង `x` ក្នុង PyTorch ប៉ុន្តែកម្មវិធីលោត `RuntimeError`៖

```python
import torch

x = torch.tensor([1.0, 2.0, 3.0], requires_grad=True)
y = x ** 2
y.backward()
# RuntimeError: grad can be implicitly created only for scalar outputs
```

* **សំណួរ៖** ហេតុអ្វីបានជា `y.backward()` លោត `RuntimeError` នៅពេល `y` ជាវ៉ិចទ័រ? តើត្រូវកែសម្រួលកូដនេះយ៉ាងដូចម្តេចដើម្បីគណនា $\frac{\partial (\sum y_i)}{\partial x_i}$?

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការគណនាដេរីវេនៃអនុគមន៍ពហុអថេរ និងវិធានច្រវាក់ពហុផ្លូវ)៖**
   * ឱ្យអនុគមន៍ $f(x, y, z) = x^2 y + \sin(z) \cdot y + e^{xz}$។
   * គណនាដោយដៃនូវ $\frac{\partial f}{\partial x}, \frac{\partial f}{\partial y}, \frac{\partial f}{\partial z}$ ត្រង់ចំណុច $(x=2.0, y=3.0, z=0.0)$។
   * សរសេរកូដ PyTorch ដើម្បីគណនាដេរីវេទាំង $3$ ដោយស្វ័យប្រវត្តិ ហើយផ្ទៀងផ្ទាត់ជាមួយតម្លៃគណនាដោយដៃ និង Central Difference ក្នុង NumPy។
2. **លំហាត់ទី ២ (Manual Backpropagation លើ Binary Cross-Entropy Loss)៖**
   * ឱ្យគំរូមួយដែលមាន $x = 2.0, y = 1.0$ និងប៉ារ៉ាម៉ែត្រ $w = 0.5, b = -0.2$។
   * គំរូទស្សន៍ទាយប្រូបាប៊ីលីតេ $\hat{p} = \sigma(wx + b)$ និងកំហុស Binary Cross-Entropy៖
     $$L = -\left[ y \ln(\hat{p}) + (1 - y)\ln(1 - \hat{p}) \right]$$
   * សរសេរកូដ NumPy គណនា $\frac{\partial L}{\partial w}$ និង $\frac{\partial L}{\partial b}$ ដោយអនុវត្តវិធានច្រវាក់តាមលំដាប់ (`dL/dp_hat` $\to$ `dL/dz` $\to$ `dL/dw`, `dL/db`) ហើយផ្ទៀងផ្ទាត់ថាវាស្មើនឹងរូបមន្តសង្ខេបដ៏ស្រស់ស្អាត $\frac{\partial L}{\partial z} = \hat{p} - y$ និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch Autograd។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ដេរីវេដោយផ្នែកនៃ $f(x, y) = 3x^2 y + e^{2y} - \ln(x)$៖
   * ធៀបនឹង $x$ (ទុក $y$ ថេរ)៖ $\frac{\partial f}{\partial x} = 6xy - \frac{1}{x}$
   * ធៀបនឹង $y$ (ទុក $x$ ថេរ)៖ $\frac{\partial f}{\partial y} = 3x^2 + 2e^{2y}$
2. ការស្រាយបញ្ជាក់ដេរីវេនៃ Sigmoid៖
   $$\sigma'(x) = \frac{d}{dx}(1 + e^{-x})^{-1} = -(1 + e^{-x})^{-2} \cdot (-e^{-x}) = \frac{1}{1 + e^{-x}} \cdot \frac{e^{-x}}{1 + e^{-x}} = \sigma(x)(1 - \sigma(x))$$
   តម្លៃអតិបរមានៃ $\sigma'(x)$ កើតមានត្រង់ $x = 0$ ($\sigma(0) = 0.5$) ដែលផ្តល់ $\sigma'(0) = 0.5 \times 0.5 = 0.25$។ ដោយសារតម្លៃដេរីវេតែងតែ $\le 0.25$ នៅពេលគុណតគ្នាតាមវិធានច្រវាក់ឆ្លងកាត់ស្រទាប់ជ្រៅៗ ($0.25^{10} \approx 9.5 \times 10^{-7}$) ក្រាដ្យង់នឹងរួមតូចជិតសូន្យ បង្កជាបញ្ហា **Vanishing Gradient**។
3. ត្រង់ $t = 2$៖ $u = 4, \; v = 3, \; \frac{du}{dt} = 2, \; \frac{dv}{dt} = 2t = 4$។
   * $\frac{\partial z}{\partial u} = 2u + 3v = 2(4) + 3(3) = 17$
   * $\frac{\partial z}{\partial v} = 3u = 3(4) = 12$
   * $\frac{dz}{dt} = (17)(2) + (12)(4) = 34 + 48 = 82$។
4. ដើម្បីគណនាក្រាដ្យង់នៃប៉ារ៉ាម៉ែត្រ $n = 10^7$ តាម Central Difference យើងត្រូវរត់ Forward Pass ចំនួន $2n = 2 \times 10^7$ ដងសម្រាប់ជំហានហ្វឹកហាត់តែ **១ ជំហាន** (យឺតមិនអាចទទួលយកបាន)។ ផ្ទុយទៅវិញ **Reverse-Mode Automatic Differentiation** ត្រូវការតែ **១ Forward Pass និង ១ Backward Pass** ប៉ុណ្ណោះ ដើម្បីរកដេរីវេធៀបនឹងប៉ារ៉ាម៉ែត្រទាំង $10^7$ ក្នុងពេលតែមួយ។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** តាមលំនាំដើម PyTorch **បូកបន្ថែម (Accumulate)** តម្លៃ Gradient ថ្មីទៅលើ `w.grad` ចាស់ជានិច្ច (ដើម្បីគាំទ្របច្ចេកទេស Gradient Accumulation ពេលហ្វឹកហាត់ម៉ូដែលធំៗ)។ ដូច្នេះត្រូវសម្អាត Gradient នៅចុងជុំ ឬដើមជុំនីមួយៗដោយបន្ថែម៖ `w.grad.zero_()` (ឬ `optimizer.zero_grad()`)។
2. **ករណីទី ២៖** `.backward()` ដោយគ្មានប៉ារ៉ាម៉ែត្រ អាចហៅបានតែលើ **Scalar (0D Tensor)** ប៉ុណ្ណោះ (ដូចជាតម្លៃ Loss សរុប)។ កូដកែសម្រួល៖ `y.sum().backward()` (ឬ `y.backward(torch.ones_like(y))`) ដែលនឹងផ្តល់ `x.grad = tensor([2., 4., 6.])`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import numpy as np
import torch

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ដេរីវេពហុអថេរ (Hand vs PyTorch vs Numerical) ---
def f_np(x: float, y: float, z: float) -> float:
    return x**2 * y + np.sin(z) * y + np.exp(x * z)

x0, y0, z0 = 2.0, 3.0, 0.0
# គណនាដោយដៃ៖
# df/dx = 2xy + z*e^(xz) = 2(2)(3) + 0 = 12.0
# df/dy = x^2 + sin(z)   = 4 + 0       = 4.0
# df/dz = y*cos(z) + x*e^(xz) = 3(1) + 2(1) = 5.0
hand_grads = np.array([12.0, 4.0, 5.0])

# គណនាដោយ PyTorch Autograd
x_t = torch.tensor(x0, dtype=torch.float64, requires_grad=True)
y_t = torch.tensor(y0, dtype=torch.float64, requires_grad=True)
z_t = torch.tensor(z0, dtype=torch.float64, requires_grad=True)
f_t = x_t**2 * y_t + torch.sin(z_t) * y_t + torch.exp(x_t * z_t)
f_t.backward()
torch_grads = np.array([x_t.grad.item(), y_t.grad.item(), z_t.grad.item()])

# គណនាដោយ Central Difference (NumPy)
h = 1e-6
num_grads = np.array([
    (f_np(x0 + h, y0, z0) - f_np(x0 - h, y0, z0)) / (2 * h),
    (f_np(x0, y0 + h, z0) - f_np(x0, y0 - h, z0)) / (2 * h),
    (f_np(x0, y0, z0 + h) - f_np(x0, y0, z0 - h)) / (2 * h),
])

print("=== Lab 1: Multivariable Partial Derivatives ===")
print("Hand Grads     :", hand_grads)
print("PyTorch Grads  :", np.round(torch_grads, 6))
print("Numerical Grads:", np.round(num_grads, 6))
print("All Match      :", np.allclose(hand_grads, torch_grads) and np.allclose(hand_grads, num_grads))

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Manual Backprop លើ Binary Cross-Entropy ---
x_v, y_v = 2.0, 1.0
w_v, b_v = 0.5, -0.2

# Forward
z_v = w_v * x_v + b_v
p_hat = 1.0 / (1.0 + np.exp(-z_v))
bce_np = -(y_v * np.log(p_hat) + (1.0 - y_v) * np.log(1.0 - p_hat))

# Manual Chain Rule Backward
dL_dp = -(y_v / p_hat) + ((1.0 - y_v) / (1.0 - p_hat))
dp_dz = p_hat * (1.0 - p_hat)
dL_dz_chain = dL_dp * dp_dz         # តាមរូបមន្តសង្ខេបត្រូវស្មើ p_hat - y_v
dL_dw_man = dL_dz_chain * x_v
dL_db_man = dL_dz_chain * 1.0

# ផ្ទៀងផ្ទាត់ជាមួយ PyTorch
w_p = torch.tensor(w_v, dtype=torch.float64, requires_grad=True)
b_p = torch.tensor(b_v, dtype=torch.float64, requires_grad=True)
p_t = torch.sigmoid(w_p * x_v + b_p)
bce_t = -(y_v * torch.log(p_t) + (1.0 - y_v) * torch.log(1.0 - p_t))
bce_t.backward()

print("\n=== Lab 2: Binary Cross-Entropy Backpropagation ===")
print(f"dL/dz (Chain Rule): {dL_dz_chain:.6f} == (p_hat - y): {p_hat - y_v:.6f}")
print(f"dL/dw -> Manual: {dL_dw_man:.6f} | PyTorch: {w_p.grad.item():.6f}")
print(f"dL/db -> Manual: {dL_db_man:.6f} | PyTorch: {b_p.grad.item():.6f}")
```