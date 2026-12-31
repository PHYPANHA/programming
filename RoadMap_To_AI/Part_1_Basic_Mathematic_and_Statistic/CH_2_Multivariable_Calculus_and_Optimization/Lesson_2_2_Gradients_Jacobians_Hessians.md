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

### មេរៀនទី ២.២៖ ក្រាដ្យង់ ម៉ាទ្រីស Jacobian និង Hessian
*(Gradients, Jacobians, and Hessians)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី ៣ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៣ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch (`torch.autograd.functional`, `torch.func`)

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀននេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **កំណត់និយមន័យ គណនា និងបកស្រាយអត្ថន័យធរណីមាត្រ** នៃ **វ៉ិចទ័រក្រាដ្យង់ (Gradient Vector $\nabla f$)** និង **ដេរីវេតាមទិសដៅ (Directional Derivative)** ដើម្បីយល់ពីទិសដៅកើនឡើង និងថយចុះលឿនបំផុតនៃអនុគមន៍កំហុស។
2. **បង្កើត និងគណនាម៉ាទ្រីស Jacobian ($\mathbf{J}$)** សម្រាប់អនុគមន៍ទិន្នផលវ៉ិចទ័រ (Vector-Valued Functions) និងពន្យល់ពីរបៀបដែលបណ្តាញសរសៃប្រសាទសិប្បនិម្មិតប្រើប្រាស់ **Vector-Jacobian Product (VJP)** ក្នុងក្បួន Backpropagation។
3. **គណនាម៉ាទ្រីស Hessian ($\mathbf{H}$)** ដែលផ្ទុកដេរីវេដោយផ្នែកលំដាប់ទី ២ ព្រមទាំងប្រើ **Eigenvalues នៃម៉ាទ្រីស Hessian** ដើម្បីវិភាគភាពកោង (Curvature) និងបែងចែករវាង Local Minimum, Local Maximum និង Saddle Point។
4. **សរសេរកូដ Python ដោយប្រើ PyTorch និង NumPy** ដើម្បីគណនា Gradient, Jacobian, VJP និង Hessian ដោយស្វ័យប្រវត្តិ ព្រមទាំងវិភាគពីដែនកំណត់អង្គចងចាំនៃវិធីសាស្ត្រលំដាប់ទី ២ (Second-Order Methods) ក្នុង Deep Learning។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី (Theoretical Framework) — ៣ ម៉ោង

នៅក្នុងមេរៀនទី ២.១ យើងបានរៀនគណនាដេរីវេដោយផ្នែកនីមួយៗដាច់ដោយឡែកពីគ្នា ($\frac{\partial f}{\partial x_1}, \frac{\partial f}{\partial x_2}, \dots$)។ នៅក្នុងវិស្វកម្ម AI ទំនើប ម៉ូដែលមានប៉ារ៉ាម៉ែត្ររាប់លាន និងមានស្រទាប់ដែលទទួលវ៉ិចទ័រហើយបញ្ចេញវ៉ិចទ័រ។ ដូច្នេះ យើងប្រមូលផ្តុំដេរីវេដោយផ្នែកទាំងនោះទៅជា **វ៉ិចទ័រ (Gradient)** និង **ម៉ាទ្រីស (Jacobian & Hessian)** ដើម្បីអនុវត្តប្រមាណវិធីបែប Vectorized លើ CPU/GPU។

---

### ២.១ វ៉ិចទ័រក្រាដ្យង់ និងដេរីវេតាមទិសដៅ (The Gradient Vector & Directional Derivative)

សម្រាប់អនុគមន៍ដែលទទួលវ៉ិចទ័រ និងបញ្ចេញតម្លៃស្កាលែ $f: \mathbb{R}^n \to \mathbb{R}$ (ឧទាហរណ៍៖ អនុគមន៍កំហុស $L(\mathbf{w})$ ដែលទទួលវ៉ិចទ័រប៉ារ៉ាម៉ែត្រ $\mathbf{w} = [w_1, w_2, \dots, w_n]^T$ ហើយបញ្ចេញតម្លៃកំហុសតែមួយ) **វ៉ិចទ័រក្រាដ្យង់ (Gradient Vector)** តាងដោយ $\nabla f(\mathbf{x})$ គឺជាវ៉ិចទ័រឈរដែលផ្ទុកគ្រប់ដេរីវេដោយផ្នែកលំដាប់ទី ១ ទាំងអស់៖

$$\nabla f(\mathbf{x}) = \begin{bmatrix} \frac{\partial f}{\partial x_1} \\ \frac{\partial f}{\partial x_2} \\ \vdots \\ \frac{\partial f}{\partial x_n} \end{bmatrix} \in \mathbb{R}^n$$

#### ដេរីវេតាមទិសដៅ (Directional Derivative) និងហេតុផលដែល $-\nabla f$ ចុះលឿនបំផុត
អត្រាបម្រែបម្រួលនៃអនុគមន៍ $f$ នៅពេលយើងដើរតាមទិសដៅនៃវ៉ិចទ័រឯកតា $\mathbf{u}$ ($\|\mathbf{u}\|_2 = 1$) កំណត់ដោយផលគុណស្កាលែ៖

$$D_{\mathbf{u}} f(\mathbf{x}) = \nabla f(\mathbf{x})^T \mathbf{u} = \|\nabla f(\mathbf{x})\|_2 \|\mathbf{u}\|_2 \cos\theta = \|\nabla f(\mathbf{x})\|_2 \cos\theta$$

ដោយសារ $\cos\theta \in [-1, +1]$ យើងទាញបានលក្ខណៈធរណីមាត្រស្នូលចំនួន ៣៖
1. **ទិសដៅកើនឡើងលឿនបំផុត (Steepest Ascent)៖** កើតមានពេល $\cos\theta = +1$ ($\theta = 0^\circ$) ពោលគឺ $\mathbf{u}$ មានទិសដៅដូច **$\nabla f(\mathbf{x})$**។
2. **ទិសដៅថយចុះលឿនបំផុត (Steepest Descent)៖** កើតមានពេល $\cos\theta = -1$ ($\theta = 180^\circ$) ពោលគឺ $\mathbf{u}$ មានទិសដៅផ្ទុយ **$- \nabla f(\mathbf{x})$** *(នេះជាហេតុផលគណិតវិទ្យាដែលក្បួន Gradient Descent ដកក្រាដ្យង់៖ $\mathbf{w} \leftarrow \mathbf{w} - \eta \nabla L(\mathbf{w})$)*។
3. **លក្ខណៈកែងនឹងខ្សែកោងកម្រិត (Orthogonal to Level Sets)៖** $\nabla f(\mathbf{x})$ តែងតែកែងនឹងខ្សែកោងកម្រិត $f(\mathbf{x}) = c$ (Contour Lines) ត្រង់ចំណុច $\mathbf{x}$។

#### រូបមន្តក្រាដ្យង់ទម្រង់វ៉ិចទ័រ និងម៉ាទ្រីសសំខាន់ៗសម្រាប់ ML
សម្រាប់វ៉ិចទ័រថេរ $\mathbf{a} \in \mathbb{R}^n$ និងម៉ាទ្រីសថេរ $\mathbf{A} \in \mathbb{R}^{n \times n}$៖
* **អនុគមន៍លីនែអ៊ែរ៖** $\nabla_{\mathbf{x}} (\mathbf{a}^T \mathbf{x}) = \mathbf{a}$
* **ទម្រង់ការ៉េ (Quadratic Form)៖** $\nabla_{\mathbf{x}} (\mathbf{x}^T \mathbf{A} \mathbf{x}) = (\mathbf{A} + \mathbf{A}^T)\mathbf{x}$
* **ករណី $\mathbf{A}$ ស៊ីមេទ្រី ($\mathbf{A} = \mathbf{A}^T$)៖** $\nabla_{\mathbf{x}} (\mathbf{x}^T \mathbf{A} \mathbf{x}) = 2\mathbf{A}\mathbf{x}$
* **ណមការ៉េ (Squared $L_2$ Norm)៖** $\nabla_{\mathbf{x}} \|\mathbf{x}\|_2^2 = \nabla_{\mathbf{x}} (\mathbf{x}^T \mathbf{x}) = 2\mathbf{x}$ *(ប្រើផ្ទាល់សម្រាប់ $L_2$ Regularization)*។

---

### ២.២ ម៉ាទ្រីស Jacobian (The Jacobian Matrix)

នៅក្នុងបណ្តាញសរសៃប្រសាទសិប្បនិម្មិត ស្រទាប់នីមួយៗ (ដូចជា Linear Layer, Softmax ឬ BatchNorm) គឺជាអនុគមន៍ដែលទទួលវ៉ិចទ័រ $\mathbf{x} \in \mathbb{R}^n$ ហើយបញ្ចេញវ៉ិចទ័រ $\mathbf{y} = \mathbf{f}(\mathbf{x}) \in \mathbb{R}^m$៖

$$\mathbf{f}(\mathbf{x}) = \begin{bmatrix} f_1(x_1, \dots, x_n) \\ f_2(x_1, \dots, x_n) \\ \vdots \\ f_m(x_1, \dots, x_n) \end{bmatrix}$$

បណ្តុំនៃគ្រប់ដេរីវេដោយផ្នែកលំដាប់ទី ១ នៃទិន្នផលនីមួយៗធៀបនឹងទិន្នន័យបញ្ចូលនីមួយៗ បង្កើតបានជា **ម៉ាទ្រីស Jacobian ($\mathbf{J}_{\mathbf{f}}(\mathbf{x})$)** ទំហំ $m \times n$៖

$$\mathbf{J}_{\mathbf{f}}(\mathbf{x}) = \frac{\partial \mathbf{f}}{\partial \mathbf{x}} = \begin{bmatrix} \frac{\partial f_1}{\partial x_1} & \frac{\partial f_1}{\partial x_2} & \cdots & \frac{\partial f_1}{\partial x_n} \\ \frac{\partial f_2}{\partial x_1} & \frac{\partial f_2}{\partial x_2} & \cdots & \frac{\partial f_2}{\partial x_n} \\ \vdots & \vdots & \ddots & \vdots \\ \frac{\partial f_m}{\partial x_1} & \frac{\partial f_m}{\partial x_2} & \cdots & \frac{\partial f_m}{\partial x_n} \end{bmatrix} = \begin{bmatrix} \nabla f_1(\mathbf{x})^T \\ \nabla f_2(\mathbf{x})^T \\ \vdots \\ \nabla f_m(\mathbf{x})^T \end{bmatrix} \in \mathbb{R}^{m \times n}$$

* **ការសង្កេតរចនាសម្ព័ន្ធ៖** ជួរដេកទី $i$ នៃម៉ាទ្រីស Jacobian គឺជា Transpose នៃក្រាដ្យង់របស់អនុគមន៍ទិន្នផលទី $i$ ($\nabla f_i(\mathbf{x})^T$)។ ចំពោះករណី $m = 1$ (ទិន្នផលស្កាលែ) ម៉ាទ្រីស Jacobian មានទំហំ $1 \times n$ ដែលស្មើនឹង $\nabla f(\mathbf{x})^T$។

#### វិធានច្រវាក់ទម្រង់ម៉ាទ្រីស និង Vector-Jacobian Product (VJP)
1. **Vectorized Chain Rule៖** ប្រសិនបើ $\mathbf{z} = \mathbf{g}(\mathbf{y})$ ($\mathbb{R}^m \to \mathbb{R}^k$) និង $\mathbf{y} = \mathbf{f}(\mathbf{x})$ ($\mathbb{R}^n \to \mathbb{R}^m$) នោះម៉ាទ្រីស Jacobian នៃអនុគមន៍បណ្តាក់គឺជាផលគុណម៉ាទ្រីស Jacobian ទាំងពីរ៖
   $$\mathbf{J}_{\mathbf{g} \circ \mathbf{f}}(\mathbf{x}) = \mathbf{J}_{\mathbf{g}}(\mathbf{y}) \cdot \mathbf{J}_{\mathbf{f}}(\mathbf{x}) \in \mathbb{R}^{k \times n}$$
2. **Vector-Jacobian Product (VJP) ក្នុង Backpropagation៖** នៅក្នុង Deep Learning ទិន្នផលចុងក្រោយគឺជា **ស្កាលែ Loss ($L \in \mathbb{R}$)**។ នៅពេលបញ្ជូនក្រាដ្យង់ត្រឡប់ក្រោយឆ្លងកាត់ស្រទាប់ $\mathbf{y} = \mathbf{f}(\mathbf{x})$ ប្រព័ន្ធ Autograd ទទួលបានវ៉ិចទ័រក្រាដ្យង់ពីស្រទាប់ក្រោយ $\mathbf{v} = \frac{\partial L}{\partial \mathbf{y}} \in \mathbb{R}^m$ (Upstream Gradient) ហើយគណនាក្រាដ្យង់ធៀបនឹង $\mathbf{x}$ តាមរយៈ៖
   $$\frac{\partial L}{\partial \mathbf{x}} = \left(\mathbf{J}_{\mathbf{f}}(\mathbf{x})\right)^T \mathbf{v} \in \mathbb{R}^n$$
   *(តាមវិធី VJP នេះ PyTorch មិនចាំបាច់បង្កើត និងផ្ទុកម៉ាទ្រីស Jacobian ទាំងមូលទំហំ $m \times n$ ក្នុង RAM/VRAM ឡើយ ដែលធ្វើឱ្យការហ្វឹកហាត់ម៉ូដែលធំៗអាចដំណើរការបានយ៉ាងលឿន)*។

---

### ២.៣ ម៉ាទ្រីស Hessian និងភាពកោង (The Hessian Matrix & Curvature)

ខណៈដែលក្រាដ្យង់ ($\nabla f$) ប្រាប់តែពី **ចំណោត (Slope / លំដាប់ទី ១)** **ម៉ាទ្រីស Hessian ($\mathbf{H}$)** ប្រាប់ពី **ភាពកោង (Curvature / លំដាប់ទី ២)** ពោលគឺថាតើចំណោតកំពុងប្រែប្រួលលឿនប៉ុណ្ណា។

សម្រាប់អនុគមន៍ស្កាលែ $f: \mathbb{R}^n \to \mathbb{R}$ ដែលមានដេរីវេលំដាប់ទី ២ **ម៉ាទ្រីស Hessian** គឺជាម៉ាទ្រីសការ៉េទំហំ $n \times n$ ដែលជាម៉ាទ្រីស Jacobian នៃវ៉ិចទ័រក្រាដ្យង់ ($\mathbf{H}_f(\mathbf{x}) = \mathbf{J}_{\nabla f}(\mathbf{x})$)៖

$$\mathbf{H}_f(\mathbf{x}) = \nabla^2 f(\mathbf{x}) = \begin{bmatrix} \frac{\partial^2 f}{\partial x_1^2} & \frac{\partial^2 f}{\partial x_1 \partial x_2} & \cdots & \frac{\partial^2 f}{\partial x_1 \partial x_n} \\ \frac{\partial^2 f}{\partial x_2 \partial x_1} & \frac{\partial^2 f}{\partial x_2^2} & \cdots & \frac{\partial^2 f}{\partial x_2 \partial x_n} \\ \vdots & \vdots & \ddots & \vdots \\ \frac{\partial^2 f}{\partial x_n \partial x_1} & \frac{\partial^2 f}{\partial x_n \partial x_2} & \cdots & \frac{\partial^2 f}{\partial x_n^2} \end{bmatrix} \in \mathbb{R}^{n \times n}$$

* **លក្ខណៈស៊ីមេទ្រី (Schwarz's Theorem)៖** ប្រសិនបើដេរីវេដោយផ្នែកលំដាប់ទី ២ ជាប់ (Continuous) នោះ $\frac{\partial^2 f}{\partial x_i \partial x_j} = \frac{\partial^2 f}{\partial x_j \partial x_i}$ ដែលធ្វើឱ្យ $\mathbf{H}_f(\mathbf{x})$ តែងតែជា **ម៉ាទ្រីសស៊ីមេទ្រី ($\mathbf{H} = \mathbf{H}^T$)** ហើយតាមទ្រឹស្ដីបទស្ប៉ិចត្រាល់ (មេរៀន ១.៤) គ្រប់ Eigenvalues របស់វាសុទ្ធតែជាចំនួនពិត។

#### ការពន្លាត Taylor លំដាប់ទី ២ និងការវិភាគចំណុចស្ថិរ (Second-Order Taylor Expansion)
នៅក្បែរចំណុច $\mathbf{x}_0$ អនុគមន៍ $f$ អាចប៉ាន់ស្មានបានដោយប៉ារ៉ាបូលពហុវិមាត្រ៖

$$f(\mathbf{x}_0 + \Delta\mathbf{x}) \approx f(\mathbf{x}_0) + \nabla f(\mathbf{x}_0)^T \Delta\mathbf{x} + \frac{1}{2} \Delta\mathbf{x}^T \mathbf{H}_f(\mathbf{x}_0) \Delta\mathbf{x}$$

ត្រង់ **ចំណុចស្ថិរ (Stationary Point $\mathbf{x}^*$)** ដែល $\nabla f(\mathbf{x}^*) = \mathbf{0}$ តួលំដាប់ទី ១ បាត់ទៅ ដូច្នេះឥរិយាបថនៃ $f$ នៅជុំវិញ $\mathbf{x}^*$ ត្រូវបានកំណត់ទាំងស្រុងដោយ **Eigenvalues ($\lambda_1, \dots, \lambda_n$) នៃម៉ាទ្រីស Hessian $\mathbf{H}(\mathbf{x}^*)$**៖

| លក្ខខណ្ឌលើ Eigenvalues នៃ $\mathbf{H}(\mathbf{x}^*)$ | ប្រភេទម៉ាទ្រីស Hessian | ប្រភេទចំណុចស្ថិរ $\mathbf{x}^*$ | រូបភាពធរណីមាត្រ |
| :--- | :--- | :--- | :--- |
| គ្រប់ $\lambda_i > 0$ | **Positive Definite ($\mathbf{H} \succ 0$)** | **Local Minimum** | បាតចាន (កោងឡើងគ្រប់ទិស) |
| គ្រប់ $\lambda_i < 0$ | **Negative Definite ($\mathbf{H} \prec 0$)** | **Local Maximum** | កំពូលភ្នំ (កោងចុះគ្រប់ទិស) |
| មានទាំង $\lambda_i > 0$ និង $\lambda_j < 0$ | **Indefinite** | **Saddle Point** | កែបសេះ (កោងឡើងតាមអ័ក្សខ្លះ និងចុះតាមអ័ក្សខ្លះ) |
| មាន $\lambda_i = 0$ (និងសញ្ញាដូចគ្នា) | Semi-Definite | មិនទាន់អាចសន្និដ្ឋានបាន (Inconclusive) | ផ្ទៃរាប ឬត្រូវពិនិត្យដេរីវេលំដាប់ខ្ពស់ជាង |

#### វិធីសាស្ត្រលំដាប់ទី ២ (Newton's Method) និងដែនកំណត់ក្នុង Deep Learning
ដោយរកចំណុចអប្បបរមានៃការពន្លាត Taylor លំដាប់ទី ២ យើងទទួលបានក្បួនដោះស្រាយ **Newton's Method**៖

$$\mathbf{x}_{t+1} = \mathbf{x}_t - \left[\mathbf{H}_f(\mathbf{x}_t)\right]^{-1} \nabla f(\mathbf{x}_t)$$

* **គុណសម្បត្តិ៖** រួមគ្នាទៅរកចំណុចអប្បបរមាលឿនខ្លាំង (Quadratic Convergence) ព្រោះវាប្រើព័ត៌មានភាពកោងដើម្បីកំណត់ទំហំជំហានសមស្របតាមអ័ក្សនីមួយៗ។
* **ហេតុអ្វីមិនប្រើ Newton's Method ដោយផ្ទាល់លើ Deep Neural Networks / LLMs?**
  ប្រសិនបើម៉ូដែលមានប៉ារ៉ាម៉ែត្រ $n$ នោះការផ្ទុកម៉ាទ្រីស Hessian ត្រូវការអង្គចងចាំ $O(n^2)$ និងការរកម៉ាទ្រីសច្រាស $\mathbf{H}^{-1}$ ត្រូវការពេលវេលាគណនា $O(n^3)$។ សម្រាប់ម៉ូដែលដែលមានប៉ារ៉ាម៉ែត្រ $n = 10^7$ (ម៉ូដែលតូចមួយ) ម៉ាទ្រីស Hessian មាន $10^{14}$ ធាតុ ($\approx 400\text{ TB}$ នៃ RAM) ដែលមិនអាចផ្ទុកបានឡើយ។ ហេតុនេះ Deep Learning ប្រើវិធីលំដាប់ទី ១ (SGD, Adam) ឬវិធីប្រហាក់ប្រហែល (L-BFGS, K-FAC, Hessian-Vector Products) ជំនួសវិញ។

---

### ២.៤ តារាងប្រៀបធៀបសង្ខេប

| ឧបករណ៍គណិតវិទ្យា | ប្រភេទអនុគមន៍ | លំដាប់ដេរីវេ | ទ្រង់ទ្រាយ (Shape) | តួនាទីស្នូលក្នុង Machine Learning / AI |
| :--- | :---: | :---: | :---: | :--- |
| **Gradient ($\nabla f$)** | $\mathbb{R}^n \to \mathbb{R}$ | ទី ១ | $(n,)$ (Vector) | កំណត់ទិសដៅចុះចំណោតលឿនបំផុតក្នុង Gradient Descent |
| **Jacobian ($\mathbf{J}$)** | $\mathbb{R}^n \to \mathbb{R}^m$ | ទី ១ | $(m, n)$ (Matrix) | អនុវត្ត Vectorized Chain Rule និង VJP ក្នុង Backpropagation |
| **Hessian ($\mathbf{H}$)** | $\mathbb{R}^n \to \mathbb{R}$ | ទី ២ | $(n, n)$ (Matrix) | វាស់ភាពកោង, វិភាគ Saddle Points / Convexity, Newton's Method |

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ២ ម៉ោង

### ៣.១ ការគណនា Gradient និង Directional Derivative ក្នុង PyTorch

```python
import torch

# អនុគមន៍ f(x, y) = 2x^2 + 3xy + y^2
def f(coords: torch.Tensor) -> torch.Tensor:
    x, y = coords[0], coords[1]
    return 2.0 * x**2 + 3.0 * x * y + y**2

point = torch.tensor([1.0, 2.0], dtype=torch.float64, requires_grad=True)
val = f(point)
val.backward()

grad = point.grad
# ផ្ទៀងផ្ទាត់ដោយដៃ៖ df/dx = 4x + 3y = 10.0 | df/dy = 3x + 2y = 7.0
print(f"Function value f(1, 2)   : {val.item():.2f}")
print(f"Gradient Vector          : {grad.tolist()} (Expected: [10.0, 7.0])")
print(f"Steepest Descent Dir (-g): {(-grad).tolist()}")

# គណនា Directional Derivative តាមទិសដៅឯកតា u = [1/sqrt(2), 1/sqrt(2)]
u = torch.tensor([1.0, 1.0], dtype=torch.float64)
u = u / torch.norm(u)
dir_deriv = torch.dot(grad, u)
print(f"Directional Derivative along u: {dir_deriv.item():.4f}")
```

### ៣.២ ការគណនាម៉ាទ្រីស Jacobian, Vectorized Chain Rule និង VJP ក្នុង PyTorch

បណ្ណាល័យ `torch.autograd.functional` ផ្តល់នូវអនុគមន៍ `jacobian`, `vjp` និង `hessian` ដែលអាចគណនាបានយ៉ាងសុក្រឹត៖

```python
import torch
from torch.autograd.functional import jacobian, vjp

# 1. អនុគមន៍ទិន្នផលវ៉ិចទ័រ f: R^2 -> R^3
def vec_func(x: torch.Tensor) -> torch.Tensor:
    y0 = x[0]**2 + 2.0 * x[1]
    y1 = torch.sin(x[0]) * x[1]
    y2 = x[0] * torch.exp(x[1])
    return torch.stack([y0, y1, y2])

x_in = torch.tensor([1.0, 0.0], dtype=torch.float64)
J = jacobian(vec_func, x_in)
print(f"Jacobian Shape: {J.shape} (Expected: (3, 2))")
print("Jacobian Matrix:\n", J.round(decimals=4))

# 2. ការផ្ទៀងផ្ទាត់ Vector-Jacobian Product (VJP): v^T @ J == J^T @ v
v_upstream = torch.tensor([0.5, -1.0, 2.0], dtype=torch.float64)  # ក្រាដ្យង់ពីស្រទាប់ក្រោយ (m=3)
out_val, vjp_result = vjp(vec_func, x_in, v=v_upstream)
manual_vjp = J.T @ v_upstream

print("\nVJP via PyTorch autograd :", vjp_result.tolist())
print("VJP via J.T @ v_upstream :", manual_vjp.tolist())
print("Exact Match              :", torch.allclose(vjp_result, manual_vjp))
```

### ៣.៣ ការគណនាម៉ាទ្រីស Hessian ការចាត់ថ្នាក់ចំណុចស្ថិរ និង Newton's Method

```python
import torch
from torch.autograd.functional import hessian

def classify_stationary_point(func, point: torch.Tensor, name: str) -> None:
    """គណនា Gradient, Hessian និង Eigenvalues ដើម្បីចាត់ថ្នាក់ចំណុចស្ថិរ។"""
    pt = point.clone().detach().requires_grad_(True)
    val = func(pt)
    val.backward()
    grad_norm = torch.norm(pt.grad).item()

    H = hessian(func, point)
    eigs = torch.linalg.eigvalsh(H)

    if grad_norm > 1e-6:
        status = "មិនមែនជាចំណុចស្ថិរ (Non-stationary)"
    elif torch.all(eigs > 1e-7):
        status = "Local Minimum (Positive Definite)"
    elif torch.all(eigs < -1e-7):
        status = "Local Maximum (Negative Definite)"
    elif torch.any(eigs > 1e-7) and torch.any(eigs < -1e-7):
        status = "Saddle Point (Indefinite)"
    else:
        status = "Inconclusive (Semi-Definite)"

    print(f"=== {name} at {point.tolist()} ===")
    print(f"  ||grad||_2  : {grad_norm:.4f}")
    print(f"  Eigenvalues : {[round(e, 3) for e in eigs.tolist()]}")
    print(f"  Classification: {status}\n")

# ពិនិត្យអនុគមន៍ ៣ ប្រភេទត្រង់ចំណុច (0, 0)
origin = torch.tensor([0.0, 0.0], dtype=torch.float64)
classify_stationary_point(lambda w: 2*w[0]**2 + 2*w[0]*w[1] + 3*w[1]**2, origin, "Bowl (Min)")
classify_stationary_point(lambda w: -w[0]**2 - 4*w[1]**2,                origin, "Hill (Max)")
classify_stationary_point(lambda w: w[0]**2 - w[1]**2,                   origin, "Saddle")

# --- ឧទាហរណ៍ Newton's Method ១ ជំហានលើអនុគមន៍ការ៉េ ---
# សម្រាប់អនុគមន៍ការ៉េ f(w) = 2(w0 - 3)^2 + 2(w0 - 3)(w1 + 1) + 3(w1 + 1)^2
# ចំណុចអប្បបរមាពិតគឺ w* = [3.0, -1.0]
def quad_loss(w: torch.Tensor) -> torch.Tensor:
    u, v = w[0] - 3.0, w[1] + 1.0
    return 2.0 * u**2 + 2.0 * u * v + 3.0 * v**2

w_curr = torch.tensor([-5.0, 8.0], dtype=torch.float64, requires_grad=True)
loss = quad_loss(w_curr)
loss.backward()
H_curr = hessian(quad_loss, w_curr.detach())

# ជំហាន Newton: w_new = w - H^{-1} @ grad (ប្រើ solve ជំនួស inv)
step = torch.linalg.solve(H_curr, w_curr.grad)
w_next = w_curr.detach() - step
print(f"Newton's Method (1 Step) from [-5.0, 8.0] -> {w_next.tolist()} (Exact Min: [3.0, -1.0])")
```

* **ការសង្កេតដ៏អស្ចារ្យ៖** ចំពោះអនុគមន៍ការ៉េ (Quadratic Function) ក្បួន **Newton's Method** លោតទៅដល់ចំណុចអប្បបរមាពិត `[3.0, -1.0]` ដោយប្រើតែ **១ ជំហានគត់** ខណៈ Gradient Descent ធម្មតាត្រូវការរាប់សិបជំហាន។

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន (Lesson Summary)

* **វ៉ិចទ័រក្រាដ្យង់ ($\nabla f$)** ផ្ទុកដេរីវេដោយផ្នែកលំដាប់ទី ១ នៃអនុគមន៍ទិន្នផលស្កាលែ ហើយ $-\nabla f(\mathbf{x})$ តែងតែចង្អុលទៅរកទិសដៅដែលកំហុសថយចុះលឿនបំផុត។
* **ម៉ាទ្រីស Jacobian ($\mathbf{J}$)** ពង្រីកគំនិតនៃដេរីវេទៅលើអនុគមន៍ទិន្នផលវ៉ិចទ័រ ($\mathbb{R}^n \to \mathbb{R}^m$)។ ក្នុង Deep Learning ប្រព័ន្ធ Autograd គណនា **Vector-Jacobian Product ($\mathbf{J}^T \mathbf{v}$)** ដើម្បីអនុវត្ត Backpropagation ដោយមិនបាច់បង្កើតម៉ាទ្រីស Jacobian ពេញលេញ។
* **ម៉ាទ្រីស Hessian ($\mathbf{H}$)** ជាម៉ាទ្រីសស៊ីមេទ្រីផ្ទុកដេរីវេលំដាប់ទី ២ ដែលវាស់ភាពកោងនៃផ្ទៃកំហុស។ សញ្ញានៃ Eigenvalues របស់ $\mathbf{H}$ ត្រង់ចំណុចស្ថិរកំណត់ថាតើចំណុចនោះជា **Local Minimum**, **Local Maximum** ឬ **Saddle Point**។
* ដោយសារតម្រូវការអង្គចងចាំ $O(n^2)$ និងពេលវេលាគណនា $O(n^3)$ នៃម៉ាទ្រីស Hessian ការហ្វឹកហាត់ម៉ូដែល Deep Learning ទំនើបនិយមប្រើក្បួនដោះស្រាយលំដាប់ទី ១ (Gradient-based) ជំនួសឱ្យ Newton's Method ដោយផ្ទាល់។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិ (Assessment & Lab Exercises) — ១ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. គណនាដោយដៃនូវវ៉ិចទ័រក្រាដ្យង់ $\nabla f(x, y, z)$ នៃអនុគមន៍ $f(x, y, z) = x^2 y + y^2 z + z^2 x$ ត្រង់ចំណុច $(1, 2, -1)$ និងរកតម្លៃដេរីវេតាមទិសដៅអតិបរមា ($\|\nabla f\|_2$) ត្រង់ចំណុចនោះ។
2. គណនាដោយដៃនូវវ៉ិចទ័រក្រាដ្យង់ និងម៉ាទ្រីស Hessian នៃអនុគមន៍ $g(x_1, x_2) = x_1^3 - 3x_1 x_2^2$។ តើចំណុច $(0, 0)$ ជាចំណុចស្ថិរដែរឬទេ? តើតេស្ត Hessian ត្រង់ $(0, 0)$ អាចសន្និដ្ឋានបានដែរឬទេ?
3. ឱ្យអនុគមន៍ $\mathbf{h}: \mathbb{R}^2 \to \mathbb{R}^2$ ដែល $\mathbf{h}(x, y) = \begin{bmatrix} x^2 y \\ 5x + \sin(y) \end{bmatrix}$។ ចូរគណនាដោយដៃនូវម៉ាទ្រីស Jacobian $\mathbf{J}_{\mathbf{h}}(x, y)$ ត្រង់ចំណុច $(2, 0)$។
4. ឧបមាថាម៉ូដែល Neural Network មួយមានប៉ារ៉ាម៉ែត្រ $n = 1,000,000$ ($10^6$) ហើយផ្ទុកជាប្រភេទ `float32` ($4\text{ bytes}$ ក្នុងមួយធាតុ)។ ចូរគណនាទំហំអង្គចងចាំ (RAM) ដែលត្រូវការសម្រាប់ផ្ទុក **(ក) វ៉ិចទ័រក្រាដ្យង់ $\nabla L$** និង **(ខ) ម៉ាទ្រីស Hessian ពេញលេញ $\mathbf{H}$** គិតជា Megabytes (MB) ឬ Terabytes (TB)។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (`hessian` លើ Vector Output)៖** និស្សិតម្នាក់ចង់ប្រើ `torch.autograd.functional.hessian` ដើម្បីគណនាម៉ាទ្រីស Hessian នៃអនុគមន៍មួយ ប៉ុន្តែកម្មវិធីលោត Error៖

```python
import torch
from torch.autograd.functional import hessian

def my_func(x):
    return torch.stack([x[0]**2 + x[1], x[0] * x[1]])

x = torch.tensor([2.0, 3.0])
H = hessian(my_func, x)
# RuntimeError: The function given to hessian should return a single scalar tensor.
```

* **សំណួរ៖** ហេតុអ្វីបានជា `hessian(my_func, x)` លោត `RuntimeError`? តើអនុគមន៍ `my_func` ដែលមានទិន្នផលជាវ៉ិចទ័រ $\mathbb{R}^2 \to \mathbb{R}^2$ គួរប្រើអនុគមន៍អ្វីដើម្បីរកដេរីវេលំដាប់ទី ១ របស់វា?

**ករណីទី ២ (កំហុសលំដាប់វិមាត្រក្នុង Vectorized Chain Rule)៖** និស្សិតម្នាក់គណនា Jacobian នៃអនុគមន៍បណ្តាក់ $\mathbf{g}(\mathbf{f}(\mathbf{x}))$ ដែល $\mathbf{f}: \mathbb{R}^3 \to \mathbb{R}^4$ និង $\mathbf{g}: \mathbb{R}^4 \to \mathbb{R}^2$ ប៉ុន្តែពេលគុណម៉ាទ្រីស Jacobian ទាំងពីរ កម្មវិធីលោត `RuntimeError: mat1 and mat2 shapes cannot be multiplied`៖

```python
# J_f មាន shape (4, 3) និង J_g មាន shape (2, 4)
J_comp = J_f @ J_g  # កំហុសនៅត្រង់នេះ!
```

* **សំណួរ៖** ហេតុអ្វីបានជា `J_f @ J_g` លោត Error? ចូរសរសេរលំដាប់ផលគុណម៉ាទ្រីសឱ្យត្រឹមត្រូវតាមវិធានច្រវាក់ និងប្រាប់ពីទ្រង់ទ្រាយ (Shape) នៃ `J_comp`។

### គ. លំហាត់ប្រតិបត្តិក្នុងមន្ទីរពិសោធន៍ (Hands-on Lab Exercises)

1. **លំហាត់ទី ១ (ការផ្ទៀងផ្ទាត់វិធានច្រវាក់តាមម៉ាទ្រីស Jacobian)៖**
   * កំណត់អនុគមន៍ពីរ $\mathbf{f}: \mathbb{R}^2 \to \mathbb{R}^3$ និង $\mathbf{g}: \mathbb{R}^3 \to \mathbb{R}^2$ ដូចខាងក្រោម៖
     $$\mathbf{f}(x_1, x_2) = \begin{bmatrix} x_1 + 2x_2 \\ x_1 x_2 \\ e^{x_1} \end{bmatrix}, \qquad \mathbf{g}(y_1, y_2, y_3) = \begin{bmatrix} y_1^2 + y_3 \\ y_1 y_2 - 2y_3 \end{bmatrix}$$
   * ប្រើ `torch.autograd.functional.jacobian` ដើម្បីគណនា $\mathbf{J}_{\mathbf{g} \circ \mathbf{f}}(\mathbf{x})$ ដោយផ្ទាល់ត្រង់ $\mathbf{x} = [1.0, 2.0]^T$ ហើយផ្ទៀងផ្ទាត់ដោយ `torch.allclose` ថាវាស្មើនឹងផលគុណម៉ាទ្រីស $\mathbf{J}_{\mathbf{g}}(\mathbf{f}(\mathbf{x})) \cdot \mathbf{J}_{\mathbf{f}}(\mathbf{x})$។
2. **លំហាត់ទី ២ (ការវិភាគចំណុចស្ថិរទាំងអស់នៃអនុគមន៍ Non-Convex ដោយប្រើ Hessian)៖**
   * ឱ្យអនុគមន៍ $f(x, y) = x^3 - 3x + y^2 - 4y$។
   * **ភារកិច្ចទី ១៖** ដោះស្រាយដោយដៃនូវប្រព័ន្ធ $\nabla f(x, y) = \mathbf{0}$ ដើម្បីរកគ្រប់ចំណុចស្ថិរទាំងអស់។
   * **ភារកិច្ចទី ២៖** សរសេរកូដ PyTorch គណនាម៉ាទ្រីស Hessian និង Eigenvalues ត្រង់ចំណុចស្ថិរនីមួយៗ រួចបង្ហាញថាតើចំណុចណាជា Local Minimum និងចំណុចណាជា Saddle Point។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. ក្រាដ្យង់នៃ $f(x, y, z) = x^2 y + y^2 z + z^2 x$៖
   $$\nabla f(x, y, z) = \begin{bmatrix} 2xy + z^2 \\ x^2 + 2yz \\ y^2 + 2zx \end{bmatrix}$$
   ត្រង់ចំណុច $(1, 2, -1)$៖
   $$\nabla f(1, 2, -1) = \begin{bmatrix} 2(1)(2) + (-1)^2 \\ 1^2 + 2(2)(-1) \\ 2^2 + 2(-1)(1) \end{bmatrix} = \begin{bmatrix} 5 \\ -3 \\ 2 \end{bmatrix}$$
   អត្រាកើនឡើងអតិបរមាគឺ $\|\nabla f\|_2 = \sqrt{5^2 + (-3)^2 + 2^2} = \sqrt{38} \approx 6.1644$។
2. សម្រាប់ $g(x_1, x_2) = x_1^3 - 3x_1 x_2^2$៖
   $$\nabla g(x_1, x_2) = \begin{bmatrix} 3x_1^2 - 3x_2^2 \\ -6x_1 x_2 \end{bmatrix}, \qquad \mathbf{H}_g(x_1, x_2) = \begin{bmatrix} 6x_1 & -6x_2 \\ -6x_2 & -6x_1 \end{bmatrix}$$
   ត្រង់ $(0, 0)$ យើងបាន $\nabla g(0, 0) = \mathbf{0}$ (ជាចំណុចស្ថិរ) និង $\mathbf{H}_g(0, 0) = \begin{bmatrix} 0 & 0 \\ 0 & 0 \end{bmatrix}$ ដែលមាន Eigenvalues ស្មើ $0$ ទាំងអស់ ដូច្នេះតេស្ត Hessian លំដាប់ទី ២ **មិនអាចសន្និដ្ឋានបានទេ (Inconclusive)** *(ជាក់ស្តែងវាជា Monkey Saddle)*។
3. ម៉ាទ្រីស Jacobian នៃ $\mathbf{h}(x, y)$៖
   $$\mathbf{J}_{\mathbf{h}}(x, y) = \begin{bmatrix} 2xy & x^2 \\ 5 & \cos(y) \end{bmatrix} \implies \mathbf{J}_{\mathbf{h}}(2, 0) = \begin{bmatrix} 0 & 4 \\ 5 & 1 \end{bmatrix}$$
4. ការគណនាទំហំអង្គចងចាំ (`float32` = $4\text{ bytes}$, $n = 10^6$)៖
   * **ក) វ៉ិចទ័រក្រាដ្យង់ ($n$ ធាតុ)៖** $10^6 \times 4\text{ bytes} = 4,000,000\text{ bytes} \approx 3.81\text{ MB}$ (តូចណាស់)។
   * **ខ) ម៉ាទ្រីស Hessian ($n^2 = 10^{12}$ ធាតុ)៖** $10^{12} \times 4\text{ bytes} = 4 \times 10^{12}\text{ bytes} \approx 3.64\text{ TB}$ (ធំហួសសមត្ថភាព GPU/Server ទូទៅ)។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖** ម៉ាទ្រីស Hessian ត្រូវបានកំណត់សម្រាប់តែ **អនុគមន៍ទិន្នផលស្កាលែ ($f: \mathbb{R}^n \to \mathbb{R}$)** ប៉ុណ្ណោះ ព្រោះបើទិន្នផលជាវ៉ិចទ័រ ដេរីវេលំដាប់ទី ២ នឹងក្លាយជាតង់ស័រ $3\text{D}$។ សម្រាប់ដេរីវេលំដាប់ទី ១ នៃ `my_func` ត្រូវប្រើ `torch.autograd.functional.jacobian(my_func, x)`។
2. **ករណីទី ២៖** តាមវិធានច្រវាក់ $\mathbf{J}_{\mathbf{g} \circ \mathbf{f}} = \mathbf{J}_{\mathbf{g}} \cdot \mathbf{J}_{\mathbf{f}}$ ត្រូវដាក់ម៉ាទ្រីសនៃអនុគមន៍ខាងក្រៅ (`J_g`) នៅខាងឆ្វេង។ កូដកែសម្រួល៖ `J_comp = J_g @ J_f` ដែលមានទ្រង់ទ្រាយ `(2, 4) @ (4, 3)` $\to$ `(2, 3)`។

### កូដដំណោះស្រាយផ្នែក គ (Hands-on Lab Solutions)

```python
import torch
from torch.autograd.functional import jacobian, hessian

# --- ដំណោះស្រាយលំហាត់ទី ១៖ ផ្ទៀងផ្ទាត់វិធានច្រវាក់តាមម៉ាទ្រីស Jacobian ---
def f(x: torch.Tensor) -> torch.Tensor:
    return torch.stack([x[0] + 2.0 * x[1], x[0] * x[1], torch.exp(x[0])])

def g(y: torch.Tensor) -> torch.Tensor:
    return torch.stack([y[0]**2 + y[2], y[0] * y[1] - 2.0 * y[2]])

def g_of_f(x: torch.Tensor) -> torch.Tensor:
    return g(f(x))

x0 = torch.tensor([1.0, 2.0], dtype=torch.float64)
J_direct = jacobian(g_of_f, x0)
J_f = jacobian(f, x0)
J_g = jacobian(g, f(x0))
J_chain = J_g @ J_f

print("=== Lab 1: Vectorized Chain Rule (Jacobian) ===")
print(f"Shapes -> J_g: {J_g.shape}, J_f: {J_f.shape}, J_direct: {J_direct.shape}")
print("Direct Jacobian:\n", J_direct.round(decimals=4))
print("Matches J_g @ J_f:", torch.allclose(J_direct, J_chain))

# --- ដំណោះស្រាយលំហាត់ទី ២៖ វិភាគចំណុចស្ថិរនៃ f(x, y) = x^3 - 3x + y^2 - 4y ---
# ដោះស្រាយដោយដៃ៖
# df/dx = 3x^2 - 3 = 0 => x = +1 ឬ x = -1
# df/dy = 2y - 4 = 0   => y = 2
# ដូច្នេះមានចំណុចស្ថិរ ២ គឺ (1, 2) និង (-1, 2)
def f_nonconvex(p: torch.Tensor) -> torch.Tensor:
    x, y = p[0], p[1]
    return x**3 - 3.0 * x + y**2 - 4.0 * y

print("\n=== Lab 2: Stationary Point Analysis with Hessian ===")
stationary_points = [
    torch.tensor([1.0, 2.0], dtype=torch.float64),
    torch.tensor([-1.0, 2.0], dtype=torch.float64),
]
for pt in stationary_points:
    H = hessian(f_nonconvex, pt)
    eigs = torch.linalg.eigvalsh(H)
    if torch.all(eigs > 0):
        kind = "Local Minimum (Positive Definite)"
    elif torch.any(eigs > 0) and torch.any(eigs < 0):
        kind = "Saddle Point (Indefinite)"
    else:
        kind = "Other"
    print(f"Point {pt.tolist()} -> Hessian Eigenvalues: {[round(e, 2) for e in eigs.tolist()]} => {kind}")
```