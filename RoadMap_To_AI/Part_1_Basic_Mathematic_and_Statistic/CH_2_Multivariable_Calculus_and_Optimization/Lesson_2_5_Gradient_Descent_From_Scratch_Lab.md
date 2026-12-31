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

### មេរៀនទី ២.៥៖ លំហាត់ប្រតិបត្តិ៖ ការគណនា Gradient និងការសរសេរក្បួន Gradient Descent ពីសូន្យ
*(Practical Lab: Computing Gradients and Implementing Gradient Descent from Scratch)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី និងការរចនាក្បួនដោះស្រាយ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិ ៤.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, NumPy, PyTorch (`Autograd`), Matplotlib

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិនេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **ទាញរករូបមន្តក្រាដ្យង់វិភាគ (Analytical Gradients)** ក្នុងទម្រង់វ៉ិចទ័រ និងម៉ាទ្រីសសម្រាប់ម៉ូដែល **Multivariate Ridge Regression (MSE + $L_2$)** និង **Binary Logistic Regression (BCE + $L_2$)**។
2. **អនុវត្តបច្ចេកទេស Gradient Checking** (ប្រៀបធៀប Analytical Gradient ជាមួយ Central Difference Numerical Gradient និង PyTorch Autograd) ដើម្បីផ្ទៀងផ្ទាត់ភាពត្រឹមត្រូវនៃកូដក្រាដ្យង់មុនពេលហ្វឹកហាត់ម៉ូដែល។
3. **រចនា និងសរសេរថ្នាក់ Python តាមស្តង់ដារវិស្វកម្ម (OOP Architecture)** ដោយប្រើតែ **NumPy សុទ្ធសាធ** ដែលរួមបញ្ចូល Feature Scaling ប្រកបដោយសុវត្ថិភាព (គ្មាន Data Leakage), Mini-batch Shuffling, Momentum, Learning Rate Decay, Gradient Clipping និង Early Stopping។
4. **ផ្ទៀងផ្ទាត់ប្រសិទ្ធភាពម៉ូដែលដែលសរសេរពីសូន្យ** ធៀបនឹងដំណោះស្រាយគណិតវិទ្យាពិត (Closed-Form Solution) និងដោះស្រាយបញ្ហាអស្ថិរភាពតួលេខ (Numerical Overflow/Underflow) ក្នុងការអនុវត្តជាក់ស្តែង។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងការរចនាក្បួនដោះស្រាយ (Framework & Algorithm Design) — ១.៥ ម៉ោង

ទោះបីជាក្នុងការងារឧស្សាហកម្ម យើងប្រើប្រាស់ Frameworks ដូចជា PyTorch ឬ Scikit-Learn ក៏ដោយ ប៉ុន្តែការសរសេរក្បួនដោះស្រាយ **Gradient Descent ពីសូន្យ** គឺជាជំហានដ៏សំខាន់បំផុតដើម្បីផ្សារភ្ជាប់ពិជគណិតលីនែអ៊ែរ (ជំពូកទី ១) និងកាល់គុលុសពហុអថេរ (ជំពូកទី ២) ឱ្យក្លាយជាកម្មវិធី AI ដែលដំណើរការពិតប្រាកដ។ វិស្វករ AI ត្រូវឆ្លងកាត់ដំណាក់កាលវិស្វកម្មចំនួន $4$ មុននឹងហ្វឹកហាត់ម៉ូដែល។

---

### ២.១ ការទាញរកក្រាដ្យង់ទម្រង់ម៉ាទ្រីស (Vectorized Gradient Derivation)

ឧបមាថាយើងមានម៉ាទ្រីសទិន្នន័យ $\mathbf{X} \in \mathbb{R}^{N \times d}$ ($N$ គំរូ, $d$ លក្ខណៈពិសេស) និងវ៉ិចទ័រគោលដៅ $\mathbf{y} \in \mathbb{R}^N$។

#### ១. ម៉ូដែល Multivariate Linear Regression ជាមួយ $L_2$ Regularization (Ridge)
ម៉ូដែលទស្សន៍ទាយគឺ $\hat{\mathbf{y}} = \mathbf{X}\mathbf{w} + b\mathbf{1}$ ដែល $\mathbf{w} \in \mathbb{R}^d$ ជាវ៉ិចទ័រទម្ងន់ និង $b \in \mathbb{R}$ ជាតម្លៃ Bias។ អនុគមន៍កំហុស MSE + $L_2$ កំណត់ដោយ៖

$$L_{\text{ridge}}(\mathbf{w}, b) = \frac{1}{N} \|\mathbf{X}\mathbf{w} + b\mathbf{1} - \mathbf{y}\|_2^2 + \lambda \|\mathbf{w}\|_2^2$$

*(ស្តង់ដារវិស្វកម្ម ML៖ យើង **មិនដាក់** តួ Regularization $\lambda$ ទៅលើប៉ារ៉ាម៉ែត្រ Bias $b$ ទេ ព្រោះ $b$ គ្រាន់តែកំណត់ទីតាំងរំកិលឡើងចុះនៃម៉ូដែល មិនមែនជាកត្តាបង្កភាពស្មុគស្មាញ ឬ Overfitting ឡើយ)*។

ដោយតាងវ៉ិចទ័រកំហុស $\mathbf{e} = \hat{\mathbf{y}} - \mathbf{y} \in \mathbb{R}^N$ និងអនុវត្តកាល់គុលុសម៉ាទ្រីស យើងទទួលបានរូបមន្តក្រាដ្យង់ទម្រង់ Vectorized៖

$$\nabla_{\mathbf{w}} L_{\text{ridge}} = \frac{2}{N} \mathbf{X}^T (\hat{\mathbf{y}} - \mathbf{y}) + 2\lambda \mathbf{w}$$

$$\frac{\partial L_{\text{ridge}}}{\partial b} = \frac{2}{N} \sum_{i=1}^{N} (\hat{y}_i - y_i)$$

#### ២. ម៉ូដែល Binary Logistic Regression ជាមួយ $L_2$ Regularization
សម្រាប់ភារកិច្ចចំណាត់ថ្នាក់ $2$ ថ្នាក់ ($y_i \in \{0, 1\}$) ម៉ូដែលទស្សន៍ទាយប្រូបាប៊ីលីតេតាមអនុគមន៍ Sigmoid៖ $\mathbf{z} = \mathbf{X}\mathbf{w} + b\mathbf{1}$ និង $\hat{\mathbf{p}} = \sigma(\mathbf{z}) = \frac{1}{1 + e^{-\mathbf{z}}}$។ អនុគមន៍កំហុស Binary Cross-Entropy (BCE) បូក $L_2$ គឺ៖

$$L_{\text{bce}}(\mathbf{w}, b) = -\frac{1}{N} \sum_{i=1}^{N} \left[ y_i \ln(\hat{p}_i) + (1 - y_i)\ln(1 - \hat{p}_i) \right] + \lambda \|\mathbf{w}\|_2^2$$

ដោយអនុវត្តវិធានច្រវាក់ (ដូចបានសិក្សាក្នុងមេរៀនទី ២.១៖ $\frac{\partial L}{\partial z_i} = \frac{1}{N}(\hat{p}_i - y_i)$) យើងទទួលបានក្រាដ្យង់ដ៏ស្រស់ស្អាត៖

$$\nabla_{\mathbf{w}} L_{\text{bce}} = \frac{1}{N} \mathbf{X}^T (\hat{\mathbf{p}} - \mathbf{y}) + 2\lambda \mathbf{w}$$

$$\frac{\partial L_{\text{bce}}}{\partial b} = \frac{1}{N} \sum_{i=1}^{N} (\hat{p}_i - y_i)$$

---

### ២.២ ការផ្ទៀងផ្ទាត់ក្រាដ្យង់ (Gradient Checking)

កំហុសតូចមួយក្នុងការសរសេររូបមន្តក្រាដ្យង់ (ឧ. ភ្លេចមេគុណ $2$ ឬច្រឡំសញ្ញា) អាចធ្វើឱ្យម៉ូដែលហ្វឹកហាត់មិនរួមគ្នា ឬផ្តល់លទ្ធផលទាបដោយ **មិនបង្ហាញ Error** ណាមួយក្នុង Python ឡើយ។ ដូច្នេះ វិស្វករត្រូវអនុវត្ត **Gradient Checking** ដោយប្រៀបធៀបក្រាដ្យង់វិភាគ ($\mathbf{g}_{\text{ana}}$) ជាមួយក្រាដ្យង់តួលេខតាម Central Difference ($\mathbf{g}_{\text{num}}$)៖

$$(\mathbf{g}_{\text{num}})_j = \frac{L(\mathbf{w} + \epsilon \mathbf{e}_j, b) - L(\mathbf{w} - \epsilon \mathbf{e}_j, b)}{2\epsilon}$$

ដែល $\mathbf{e}_j$ ជាវ៉ិចទ័រឯកតាដែលមានតម្លៃ $1$ ត្រង់ទីតាំង $j$ និង $0$ នៅកន្លែងផ្សេងទៀត ហើយ $\epsilon = 10^{-5}$ (ត្រូវប្រើ `float64` ដើម្បីភាពសុក្រឹតខ្ពស់)។ កម្រិតកំហុសធៀបកំណត់ដោយ៖

$$\text{Relative Error} = \frac{\|\mathbf{g}_{\text{ana}} - \mathbf{g}_{\text{num}}\|_2}{\|\mathbf{g}_{\text{ana}}\|_2 + \|\mathbf{g}_{\text{num}}\|_2 + 10^{-12}}$$

| កម្រិត Relative Error (`float64`) | ការវាយតម្លៃភាពត្រឹមត្រូវនៃកូដក្រាដ្យង់ |
| :--- | :--- |
| **$< 10^{-7}$** | **ល្អឥតខ្ចោះ** — រូបមន្ត និងកូដក្រាដ្យង់ត្រឹមត្រូវទាំងស្រុង |
| **$10^{-7}$ ដល់ $10^{-4}$** | **គួរប្រុងប្រយ័ត្ន** — ពិនិត្យតួ Regularization ឬភាពសុក្រឹតតួលេខឡើងវិញ |
| **$> 10^{-4}$** | **មានកំហុស (Bug)** — ត្រូវផ្ទៀងផ្ទាត់រូបមន្តដេរីវេឡើងវិញជាបន្ទាន់ |

---

### ២.៣ ការរៀបចំទិន្នន័យ និងស្ថិរភាពតួលេខ (Scaling, Data Leakage & Numerical Stability)

1. **Feature Scaling (Z-Score Standardization)៖** ប្រសិនបើ Features មានខ្នាតខុសគ្នាឆ្ងាយ (ឧ. អាយុ $[18, 60]$ ធៀបនឹងប្រាក់ចំណូល $[1000, 100000]$) ផ្ទៃកំហុសនឹងរីកទ្រវែងខ្លាំង (Ill-Conditioned) ដែលធ្វើឱ្យ Gradient Descent លោតរេឆ្វេងស្តាំ ឬផ្ទុះ `NaN`។ ការធ្វើ Standardization បំប្លែងគ្រប់ Features ឱ្យមានមធ្យម $0$ និងគម្លាតស្តង់ដារ $1$៖
   $$X_{\text{scaled}} = \frac{X - \mu_{\text{train}}}{\sigma_{\text{train}}}$$
2. **ការការពារ Data Leakage៖** តម្លៃ $\mu_{\text{train}}$ និង $\sigma_{\text{train}}$ ត្រូវគណនា **តែលើទិន្នន័យហ្វឹកហាត់ (Training Set)** ប៉ុណ្ណោះ រួចរក្សាទុកយកទៅបំប្លែងទិន្នន័យ Validation/Test។ ហាមដាច់ខាតគណនា Mean/Std លើទិន្នន័យ Test ឬលើទិន្នន័យទាំងមូលមុនពេលបំបែក Train/Test។
3. **Gradient Clipping៖** ដើម្បីការពារបញ្ហា **Exploding Gradients** ក្នុងពេលហ្វឹកហាត់ យើងអាចកំណត់ពិដានអតិបរមាលើប្រវែងក្រាដ្យង់ (`max_norm`)៖ ប្រសិនបើ $\|\mathbf{g}\|_2 > c$ នោះយើងបង្រួមវាដោយរក្សាទិសដៅដដែល៖
   $$\mathbf{g} \leftarrow \mathbf{g} \cdot \frac{c}{\|\mathbf{g}\|_2}$$
4. **Numerical Stability សម្រាប់ Sigmoid និង Log៖** ក្នុង Logistic Regression ការគណនា $e^{-z}$ ពេល $z = -1000$ នឹងបង្ក `OverflowWarning` និង $\ln(0)$ នឹងបង្ក `-inf` / `NaN`។ ត្រូវប្រើ `np.clip` ដើម្បីធានាសុវត្ថិភាពតួលេខជានិច្ច។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូ (Practical Implementation) — ៣ ម៉ោង

### ៣.១ ការអនុវត្ត Gradient Checking និងផ្ទៀងផ្ទាត់ជាមួយ PyTorch Autograd

```python
import numpy as np
import torch

def ridge_loss_and_grads(
    X: np.ndarray,
    y: np.ndarray,
    w: np.ndarray,
    b: float,
    l2_lambda: float = 0.05
) -> tuple[float, np.ndarray, float]:
    """គណនា MSE + L2 Loss និង Analytical Gradients ក្នុងទម្រង់ Vectorized។"""
    N = X.shape[0]
    error = (X @ w + b) - y
    loss = float(np.mean(error ** 2) + l2_lambda * np.sum(w ** 2))
    grad_w = (2.0 / N) * (X.T @ error) + 2.0 * l2_lambda * w
    grad_b = float((2.0 / N) * np.sum(error))
    return loss, grad_w, grad_b

def numerical_gradient_check(
    X: np.ndarray,
    y: np.ndarray,
    w: np.ndarray,
    b: float,
    l2_lambda: float = 0.05,
    eps: float = 1e-5
) -> tuple[np.ndarray, float]:
    """គណនា Central Difference Numerical Gradients ធៀបនឹង w និង b។"""
    num_grad_w = np.zeros_like(w, dtype=np.float64)
    for j in range(len(w)):
        w_plus, w_minus = w.copy(), w.copy()
        w_plus[j] += eps
        w_minus[j] -= eps
        loss_p, _, _ = ridge_loss_and_grads(X, y, w_plus, b, l2_lambda)
        loss_m, _, _ = ridge_loss_and_grads(X, y, w_minus, b, l2_lambda)
        num_grad_w[j] = (loss_p - loss_m) / (2.0 * eps)

    loss_bp, _, _ = ridge_loss_and_grads(X, y, w, b + eps, l2_lambda)
    loss_bm, _, _ = ridge_loss_and_grads(X, y, w, b - eps, l2_lambda)
    num_grad_b = (loss_bp - loss_bm) / (2.0 * eps)
    return num_grad_w, float(num_grad_b)

# បង្កើតទិន្នន័យសាកល្បងជា float64 ដើម្បីភាពសុក្រឹតអតិបរមា
rng = np.random.default_rng(42)
X_chk = rng.standard_normal((25, 5))
y_chk = rng.standard_normal(25)
w_chk = rng.standard_normal(5)
b_chk = 0.75
lam = 0.1

# 1. ប្រៀបធៀប Analytical vs Numerical Gradient
_, g_w_ana, g_b_ana = ridge_loss_and_grads(X_chk, y_chk, w_chk, b_chk, lam)
g_w_num, g_b_num = numerical_gradient_check(X_chk, y_chk, w_chk, b_chk, lam)

rel_err_w = np.linalg.norm(g_w_ana - g_w_num) / (np.linalg.norm(g_w_ana) + np.linalg.norm(g_w_num) + 1e-12)
rel_err_b = abs(g_b_ana - g_b_num) / (abs(g_b_ana) + abs(g_b_num) + 1e-12)

# 2. ផ្ទៀងផ្ទាត់ជាមួយ PyTorch Autograd
X_t = torch.tensor(X_chk, dtype=torch.float64)
y_t = torch.tensor(y_chk, dtype=torch.float64)
w_t = torch.tensor(w_chk, dtype=torch.float64, requires_grad=True)
b_t = torch.tensor(b_chk, dtype=torch.float64, requires_grad=True)
loss_t = torch.mean((X_t @ w_t + b_t - y_t) ** 2) + lam * torch.sum(w_t ** 2)
loss_t.backward()

print("=== Gradient Checking Report (float64) ===")
print(f"Relative Error (w)     : {rel_err_w:.2e} (< 1e-7 => PASSED!)")
print(f"Relative Error (b)     : {rel_err_b:.2e} (< 1e-7 => PASSED!)")
print(f"Matches PyTorch (grad_w): {np.allclose(g_w_ana, w_t.grad.numpy())}")
print(f"Matches PyTorch (grad_b): {np.isclose(g_b_ana, b_t.grad.item())}")
```

---

### ៣.២ ការកសាងថ្នាក់ `GradientDescentRegressor` ពេញលេញពីសូន្យ (OOP Architecture)

ថ្នាក់ខាងក្រោមអនុវត្តតាមស្តង់ដារ Scikit-Learn API (`fit`, `predict`, `score`) ដោយរួមបញ្ចូល Standardization, Mini-batch Shuffling, Momentum, Learning Rate Decay, Gradient Clipping, $L_2$ Regularization និង Early Stopping៖

```python
import numpy as np

class GradientDescentRegressor:
    """ម៉ូដែល Ridge Linear Regression ហ្វឹកហាត់ដោយ Mini-batch GD + Momentum ពីសូន្យ។"""

    def __init__(
        self,
        lr: float = 0.05,
        lr_decay: float = 0.01,
        epochs: int = 200,
        batch_size: int = 32,
        momentum: float = 0.9,
        l2_lambda: float = 0.0,
        max_grad_norm: float | None = 10.0,
        tol: float = 1e-6,
        patience: int = 10,
        random_state: int = 42
    ) -> None:
        self.lr = lr
        self.lr_decay = lr_decay
        self.epochs = epochs
        self.batch_size = batch_size
        self.momentum = momentum
        self.l2_lambda = l2_lambda
        self.max_grad_norm = max_grad_norm
        self.tol = tol
        self.patience = patience
        self.random_state = random_state

        self.w: np.ndarray | None = None
        self.b: float = 0.0
        self.mean_: np.ndarray | None = None
        self.std_: np.ndarray | None = None
        self.loss_history_: list[float] = []

    def _fit_scaler(self, X: np.ndarray) -> np.ndarray:
        self.mean_ = np.mean(X, axis=0)
        self.std_ = np.std(X, axis=0)
        self.std_[self.std_ == 0.0] = 1.0  # ការពារការចែកនឹងសូន្យសម្រាប់ជួរឈរថេរ
        return (X - self.mean_) / self.std_

    def _transform_scaler(self, X: np.ndarray) -> np.ndarray:
        return (X - self.mean_) / self.std_

    def fit(self, X: np.ndarray, y: np.ndarray) -> "GradientDescentRegressor":
        rng = np.random.default_rng(self.random_state)
        X_scaled = self._fit_scaler(X)
        N, d = X_scaled.shape

        self.w = np.zeros(d, dtype=np.float64)
        self.b = 0.0
        v_w = np.zeros(d, dtype=np.float64)
        v_b = 0.0

        self.loss_history_ = []
        best_loss = float("inf")
        no_improve_count = 0

        for epoch in range(self.epochs):
            # Time-Based Learning Rate Decay
            current_lr = self.lr / (1.0 + self.lr_decay * epoch)

            indices = rng.permutation(N)
            X_shuf, y_shuf = X_scaled[indices], y[indices]

            for start in range(0, N, self.batch_size):
                X_b = X_shuf[start : start + self.batch_size]
                y_b = y_shuf[start : start + self.batch_size]
                m = len(X_b)

                error = (X_b @ self.w + self.b) - y_b
                grad_w = (2.0 / m) * (X_b.T @ error) + 2.0 * self.l2_lambda * self.w
                grad_b = float((2.0 / m) * np.sum(error))

                # Gradient Clipping (ការពារ Exploding Gradient)
                if self.max_grad_norm is not None:
                    grad_norm = float(np.linalg.norm(grad_w))
                    if grad_norm > self.max_grad_norm:
                        grad_w = grad_w * (self.max_grad_norm / grad_norm)

                # Classical Momentum Update
                v_w = self.momentum * v_w + grad_w
                v_b = self.momentum * v_b + grad_b

                self.w -= current_lr * v_w
                self.b -= current_lr * v_b

            # គណនាកំហុសចុងបញ្ចប់នៃ Epoch
            full_err = (X_scaled @ self.w + self.b) - y
            epoch_loss = float(np.mean(full_err ** 2) + self.l2_lambda * np.sum(self.w ** 2))
            self.loss_history_.append(epoch_loss)

            # Early Stopping ដោយប្រើ patience
            if best_loss - epoch_loss > self.tol:
                best_loss = epoch_loss
                no_improve_count = 0
            else:
                no_improve_count += 1
                if no_improve_count >= self.patience:
                    print(f"Early stopping triggered at epoch {epoch + 1} (Best Loss: {best_loss:.4f})")
                    break

        return self

    def predict(self, X: np.ndarray) -> np.ndarray:
        X_scaled = self._transform_scaler(X)
        return X_scaled @ self.w + self.b

    def score_r2(self, X: np.ndarray, y: np.ndarray) -> float:
        """គណនាមេគុណកំណត់ R^2 (Coefficient of Determination)។"""
        y_pred = self.predict(X)
        ss_res = np.sum((y - y_pred) ** 2)
        ss_tot = np.sum((y - np.mean(y)) ** 2)
        return float(1.0 - ss_res / (ss_tot + 1e-12))

# --- ការសាកល្បងលើទិន្នន័យពិតប្រហាក់ប្រហែល (ខ្នាត Features ខុសគ្នាឆ្ងាយ) ---
rng = np.random.default_rng(42)
N_total = 600
# បង្កើត Features 3 ដែលមានខ្នាតខុសគ្នាដល់ 10,000 ដង
f1 = rng.uniform(1, 5, size=(N_total, 1))           # ឧ. ចំនួនបន្ទប់
f2 = rng.uniform(1000, 50000, size=(N_total, 1))    # ឧ. ប្រាក់ចំណូលប្រចាំឆ្នាំ
f3 = rng.normal(0, 10, size=(N_total, 1))           # ឧ. ចម្ងាយ
X_all = np.hstack([f1, f2, f3])
y_all = 50.0 + 12.0 * f1[:, 0] + 0.003 * f2[:, 0] - 4.5 * f3[:, 0] + rng.normal(0, 2.5, size=N_total)

# បំបែក Train (80%) និង Test (20%) ដើម្បីជៀសវាង Data Leakage
split_idx = int(0.8 * N_total)
X_train, X_test = X_all[:split_idx], X_all[split_idx:]
y_train, y_test = y_all[:split_idx], y_all[split_idx:]

# 1. ហ្វឹកហាត់ម៉ូដែល GD ពីសូន្យ
reg = GradientDescentRegressor(lr=0.05, lr_decay=0.02, epochs=200, batch_size=32, momentum=0.9)
reg.fit(X_train, y_train)

mse_train_gd = float(np.mean((reg.predict(X_train) - y_train) ** 2))
mse_test_gd = float(np.mean((reg.predict(X_test) - y_test) ** 2))
r2_test_gd = reg.score_r2(X_test, y_test)

# 2. ផ្ទៀងផ្ទាត់ជាមួយ Closed-Form Least Squares (np.linalg.lstsq)
X_train_aug = np.hstack([np.ones((len(X_train), 1)), X_train])
X_test_aug = np.hstack([np.ones((len(X_test), 1)), X_test])
w_exact, _, _, _ = np.linalg.lstsq(X_train_aug, y_train, rcond=None)
mse_test_exact = float(np.mean((X_test_aug @ w_exact - y_test) ** 2))

print("\n=== Evaluation: GD From Scratch vs Closed-Form Exact Solution ===")
print(f"GD From Scratch -> Train MSE: {mse_train_gd:.4f} | Test MSE: {mse_test_gd:.4f} | Test R^2: {r2_test_gd:.4f}")
print(f"Closed-Form OLS -> Test MSE : {mse_test_exact:.4f}")
```

---

### ៣.៣ ការកសាងថ្នាក់ `GradientDescentLogisticClassifier` ពីសូន្យ (Binary Classification)

```python
import numpy as np

class GradientDescentLogisticClassifier:
    """ម៉ូដែល Binary Logistic Regression ហ្វឹកហាត់ដោយ Mini-batch GD ពីសូន្យ។"""

    def __init__(
        self,
        lr: float = 0.1,
        epochs: int = 150,
        batch_size: int = 32,
        l2_lambda: float = 1e-3,
        random_state: int = 42
    ) -> None:
        self.lr = lr
        self.epochs = epochs
        self.batch_size = batch_size
        self.l2_lambda = l2_lambda
        self.random_state = random_state
        self.w: np.ndarray | None = None
        self.b: float = 0.0
        self.mean_: np.ndarray | None = None
        self.std_: np.ndarray | None = None

    @staticmethod
    def _sigmoid(z: np.ndarray) -> np.ndarray:
        # ការពារ Overflow នៃ exp(-z) ដោយកំណត់ព្រំដែន z ក្នុង [-500, 500]
        z_safe = np.clip(z, -500.0, 500.0)
        return 1.0 / (1.0 + np.exp(-z_safe))

    def fit(self, X: np.ndarray, y: np.ndarray) -> "GradientDescentLogisticClassifier":
        rng = np.random.default_rng(self.random_state)
        self.mean_ = np.mean(X, axis=0)
        self.std_ = np.std(X, axis=0)
        self.std_[self.std_ == 0.0] = 1.0
        X_s = (X - self.mean_) / self.std_

        N, d = X_s.shape
        self.w = np.zeros(d, dtype=np.float64)
        self.b = 0.0

        for _ in range(self.epochs):
            idx = rng.permutation(N)
            X_shuf, y_shuf = X_s[idx], y[idx]
            for start in range(0, N, self.batch_size):
                Xb, yb = X_shuf[start : start + self.batch_size], y_shuf[start : start + self.batch_size]
                m = len(Xb)
                p_hat = self._sigmoid(Xb @ self.w + self.b)
                diff = p_hat - yb

                grad_w = (1.0 / m) * (Xb.T @ diff) + 2.0 * self.l2_lambda * self.w
                grad_b = float((1.0 / m) * np.sum(diff))

                self.w -= self.lr * grad_w
                self.b -= self.lr * grad_b
        return self

    def predict_proba(self, X: np.ndarray) -> np.ndarray:
        X_s = (X - self.mean_) / self.std_
        return self._sigmoid(X_s @ self.w + self.b)

    def predict(self, X: np.ndarray, threshold: float = 0.5) -> np.ndarray:
        return (self.predict_proba(X) >= threshold).astype(int)

# --- សាកល្បងបែងចែកក្រុម 2 ថ្នាក់ ---
rng = np.random.default_rng(42)
X_c0 = rng.normal(loc=[-2.0, -1.5], scale=1.2, size=(150, 2))
X_c1 = rng.normal(loc=[2.0, 1.5], scale=1.2, size=(150, 2))
X_cls = np.vstack([X_c0, X_c1])
y_cls = np.array([0] * 150 + [1] * 150)

clf = GradientDescentLogisticClassifier(lr=0.1, epochs=100, batch_size=32).fit(X_cls, y_cls)
acc = float(np.mean(clf.predict(X_cls) == y_cls))
print(f"Logistic Regression From Scratch Accuracy: {acc * 100:.2f}%")
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ២ (Lesson 2.5 & Chapter 2 Summary)

* ការសរសេរក្បួន **Gradient Descent ពីសូន្យ** បង្ហាញពីការរួមបញ្ចូលគ្នាជាធ្លុងមួយរវាង **ពិជគណិតលីនែអ៊ែរ** (Vectorized Matrix Operations) និង **កាល់គុលុសពហុអថេរ** (Partial Derivatives, Gradients, Chain Rule)។
* **Gradient Checking** តាមរយៈ Central Difference (`Relative Error < 1e-7`) គឺជាការអនុវត្តវិស្វកម្មចាំបាច់ដើម្បីធានាថាកូដគណនាដេរីវេគ្មានកំហុសលាក់កំបាំង។
* លម្អិតវិស្វកម្មទាំង $5$ ដែលធ្វើឱ្យក្បួនដោះស្រាយ Optimization ដំណើរការល្អលើទិន្នន័យពិភពពិតគឺ៖ **(១) Feature Scaling គ្មាន Data Leakage**, **(២) Mini-batch Shuffling**, **(៣) Momentum & LR Decay**, **(៤) Numerical Stability (Clipping)** និង **(៥) Early Stopping**។
* **ការតភ្ជាប់ជំពូកទី ២ ទាំងមូល (៣០ ម៉ោង)៖**
  * *មេរៀន ២.១ (Derivatives & Chain Rule)* $\to$ គ្រឹះនៃ Backpropagation។
  * *មេរៀន ២.២ (Gradients, Jacobians, Hessians)* $\to$ ទិសដៅចុះចំណោត និងការវិភាគភាពកោង។
  * *មេរៀន ២.៣ (Convex vs. Non-Convex & Lagrange)* $\to$ ស្វែងយល់ពី Local/Global Minima និង Regularization។
  * *មេរៀន ២.៤ & ២.៥ (Gradient Descent & From-Scratch Implementation)* $\to$ អនុវត្តជាក់ស្តែងក្នុងការហ្វឹកហាត់ម៉ូដែល AI។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ២ (Chapter 2 Capstone Assessment) — ១.៥ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជានៅពេលអនុវត្ត $L_2$ Regularization ក្នុង `GradientDescentRegressor` យើងបូកតួ $2\lambda\mathbf{w}$ ទៅលើតែ `grad_w` ហើយ **មិនបូក** ទៅលើ `grad_b`?
2. ពន្យល់ពីបញ្ហា **Data Leakage**៖ ហេតុអ្វីបានជាយើងត្រូវប្រើ `self.mean_` និង `self.std_` ដែលគណនាចេញពី **Training Set** (`fit`) យកទៅធ្វើ Standardization លើ **Test Set** (`predict`) ជំនួសឱ្យការគណនា Mean និង Std ថ្មីផ្ទាល់លើ Test Set?
3. ហេតុអ្វីបានជាការធ្វើ Gradient Checking ត្រូវប្រើប្រភេទទិន្នន័យ `float64` ហើយហេតុអ្វីយើងមិនគួរប្រើតម្លៃ $\epsilon$ តូចជ្រុល (ឧទាហរណ៍ $\epsilon = 10^{-15}$) ក្នុងរូបមន្ត Central Difference?
4. ស្រាយបញ្ជាក់ដោយដៃថា ដេរីវេនៃ Binary Cross-Entropy Loss $L(\mathbf{w}, b) = -\frac{1}{N}\sum_{i=1}^{N}[y_i \ln(\hat{p}_i) + (1 - y_i)\ln(1 - \hat{p}_i)]$ ដែល $\hat{p}_i = \sigma(\mathbf{w}^T\mathbf{x}_i + b)$ ផ្តល់ក្រាដ្យង់ $\nabla_{\mathbf{w}} L = \frac{1}{N}\mathbf{X}^T(\hat{\mathbf{p}} - \mathbf{y})$។

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Exploding Gradient ដោយសារខ្វះ Feature Scaling)៖** និស្សិតម្នាក់ដកផ្នែក Standardization ចេញពី `GradientDescentRegressor` រួចហ្វឹកហាត់លើទិន្នន័យ `X_train` (ដែល Feature ទី $2$ មានតម្លៃដល់ $50,000$) ដោយប្រើ `lr = 0.01` និងបិទ Gradient Clipping។ លទ្ធផលលោត `RuntimeWarning: overflow` និង `nan` តាំងពី Epoch ទី $1$៖

```python
# ទិន្នន័យមិនបានធ្វើ Feature Scaling: x2 មានតម្លៃ ~ 50,000
error = (X_b @ self.w + self.b) - y_b
grad_w = (2.0 / m) * (X_b.T @ error)
self.w -= 0.01 * grad_w  # ផ្ទុះទៅជា inf / nan ភ្លាមៗ!
```

* **សំណួរ៖**
  1. ពន្យល់តាមគណិតវិទ្យាពីមូលហេតុដែលតម្លៃ `x2` ធំ ($\sim 5 \times 10^4$) ធ្វើឱ្យ `grad_w` ផ្ទុះធំមហាសាល (កើនឡើងសមាមាត្រនឹង $x_2^2 \sim 10^9$ ក្នុងជំហានបន្ទាប់)។
  2. ក្រៅពីការធ្វើ Feature Scaling តើវិធីការពារណាខ្លះដែលអាចជួយទប់ស្កាត់បញ្ហា Overflow នេះ?

**ករណីទី ២ (`NaN` Loss ក្នុង Binary Cross-Entropy)៖** និស្សិតម្នាក់សរសេរអនុគមន៍គណនា Binary Cross-Entropy Loss ប៉ុន្តែនៅពេលម៉ូដែលមានទំនុកចិត្តខ្ពស់ (`z = 50.0` ធ្វើឱ្យ `p_hat` បង្គត់ទៅ `1.0` ក្នុង `float64`) កម្មវិធីលោត `nan` ទោះបីម៉ូដែលទស្សន៍ទាយ **ត្រូវ $100\%$** (`y = 1`) ក៏ដោយ៖

```python
import numpy as np

y = np.array([1.0])
p_hat = np.array([1.0])  # sigmoid(50.0) បង្គត់ទៅ 1.0
loss = -np.mean(y * np.log(p_hat) + (1.0 - y) * np.log(1.0 - p_hat))
print(f"BCE Loss: {loss}")  # Output: nan! (ព្រោះ 0.0 * (-inf) = nan)
```

* **សំណួរ៖** ហេតុអ្វីបានជាកូដនេះចេញ `nan` នៅពេល `y = 1.0` និង `p_hat = 1.0`? ចូរកែសម្រួលកូដនេះដោយប្រើ `np.clip` ឱ្យមានស្ថិរភាពតួលេខ។

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ២ (Chapter 2 Capstone Labs)

1. **លំហាត់ទី ១ (Gradient Checking សម្រាប់ Binary Cross-Entropy + $L_2$)៖**
   * សរសេរអនុគមន៍ `bce_loss_and_grads(X, y, w, b, l2_lambda)` ដោយប្រើ `np.clip` ដើម្បីស្ថិរភាពតួលេខ។
   * សរសេរកូដ Gradient Checking (Central Difference ជាមួយ `float64` និង $\epsilon = 10^{-5}$) ដើម្បីផ្ទៀងផ្ទាត់រូបមន្តក្រាដ្យង់ `grad_w` និង `grad_b` នៃ Binary Cross-Entropy + $L_2$ រួចបង្ហាញថា `Relative Error < 1e-7` និងផ្ទៀងផ្ទាត់ជាមួយ `torch.nn.functional.binary_cross_entropy_with_logits`។
2. **លំហាត់ទី ២ (ការប្រៀបធៀបឥទ្ធិពលនៃ $L_2$ Regularization និង Validation Early Stopping)៖**
   * បង្កើតទិន្នន័យសប្បនិម្មិតដែលងាយ Overfit (ឧទាហរណ៍៖ $N_{\text{train}} = 40$ គំរូ ប៉ុន្តែមាន $d = 25$ Features និង $N_{\text{test}} = 100$ គំរូ)។
   * ហ្វឹកហាត់ `GradientDescentRegressor` ជាមួយតម្លៃ `l2_lambda` ចំនួន $4$ ផ្សេងគ្នា៖ `0.0`, `0.01`, `0.1` និង `1.0`។
   * ប្រៀបធៀប **Train MSE**, **Test MSE** និងទំហំណមទម្ងន់ $\|\mathbf{w}\|_2$ សម្រាប់តម្លៃ $\lambda$ នីមួយៗ រួចសន្និដ្ឋានពីឥទ្ធិពលនៃ $L_2$ Regularization ក្នុងការកាត់បន្ថយ Overfitting។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. តួ Bias $b$ គ្រាន់តែកំណត់ចំណុចកាត់អ័ក្ស $y$ (រំកិលប្លង់ទស្សន៍ទាយឡើងចុះឱ្យត្រូវនឹងមធ្យមភាគនៃ $\mathbf{y}$) មិនបានកំណត់ភាពកោង ឬចំណោតតាម Features នីមួយៗឡើយ។ ការបង្ខំឱ្យ $b \to 0$ ដោយ Regularization អាចបង្កឱ្យមាន **Underfitting** ធ្ងន់ធ្ងរ ប្រសិនបើតម្លៃគោលដៅ $\mathbf{y}$ មានមធ្យមភាគឆ្ងាយពីសូន្យ (ឧ. តម្លៃផ្ទះ $\$200,000$)។
2. ក្នុងការដាក់ឱ្យដំណើរការពិត (Production) ម៉ូដែលត្រូវទស្សន៍ទាយលើទិន្នន័យថ្មីម្តង $1$ គំរូ ដែលយើងមិនដឹង Mean ឬ Std នៃអនាគតទេ។ ម្យ៉ាងទៀត ការគណនា Mean/Std លើ Test Set បណ្តាលឱ្យព័ត៌មានពី Test Set លេចធ្លាយចូលដំណើរការវាយតម្លៃ (**Data Leakage**) និងផ្លាស់ប្តូរប្រព័ន្ធខ្នាតរង្វាស់ខុសពីអ្វីដែលម៉ូដែលបានរៀនពេលហ្វឹកហាត់។
3. ក្នុង `float32` កំហុសបង្គត់ (Machine Epsilon $\approx 1.2 \times 10^{-7}$) ធំពេកដែលធ្វើឱ្យការដក $L(\mathbf{w} + \epsilon) - L(\mathbf{w} - \epsilon)$ បាត់បង់ខ្ទង់សំខាន់។ ទោះបីប្រើ `float64` (Machine Epsilon $\approx 2.2 \times 10^{-16}$) ក៏ដោយ ប្រសិនបើជ្រើសរើស $\epsilon = 10^{-15}$ តម្លៃ $L(\mathbf{w} + \epsilon)$ និង $L(\mathbf{w} - \epsilon)$ នឹងស្ទើរស្មើគ្នាបេះបិទ បង្កជាបញ្ហា **Catastrophic Cancellation** (កំហុសបង្គត់ត្រួតលើកំហុសកាត់ខ្លី)។ តម្លៃល្អបំផុតសម្រាប់ Central Difference លើ `float64` គឺ $\epsilon \approx 10^{-5}$ ដល់ $10^{-6}$។
4. ការស្រាយបញ្ជាក់សម្រាប់គំរូទី $i$៖
   $$\frac{\partial \ell_i}{\partial z_i} = \frac{\partial \ell_i}{\partial \hat{p}_i} \cdot \frac{\partial \hat{p}_i}{\partial z_i} = \left( -\frac{y_i}{\hat{p}_i} + \frac{1 - y_i}{1 - \hat{p}_i} \right) \cdot \hat{p}_i (1 - \hat{p}_i) = -y_i(1 - \hat{p}_i) + (1 - y_i)\hat{p}_i = \hat{p}_i - y_i$$
   ដោយ $z_i = \mathbf{w}^T\mathbf{x}_i + b$ នោះ $\nabla_{\mathbf{w}} \ell_i = (\hat{p}_i - y_i)\mathbf{x}_i$។ យកមធ្យមភាគលើ $N$ គំរូ យើងបាន៖
   $$\nabla_{\mathbf{w}} L = \frac{1}{N} \sum_{i=1}^{N} (\hat{p}_i - y_i)\mathbf{x}_i = \frac{1}{N} \mathbf{X}^T (\hat{\mathbf{p}} - \mathbf{y})$$

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១៖**
   * តម្លៃក្រាដ្យង់ $\frac{\partial L}{\partial w_2} = \frac{2}{m} \sum x_{i,2}(w_2 x_{i,2} - y_i)$ មានតួ $x_{i,2}^2 \sim (5 \times 10^4)^2 = 2.5 \times 10^9$។ ដូច្នេះលក្ខខណ្ឌរួមគ្នាទាមទារឱ្យ $\eta < \frac{1}{\lambda_{\max}(\mathbf{H})} \sim 10^{-9}$។ ការប្រើ $\eta = 0.01$ ធំជាងព្រំដែនស្ថិរភាពរាប់លានដង ធ្វើឱ្យទម្ងន់លោតផ្ទុះទៅអនន្តក្នុងតែប៉ុន្មានជំហាន។
   * វិធីការពារបន្ថែម៖ **(១) Feature Scaling (ល្អបំផុត)**, **(២) Gradient Clipping**, **(៣) បន្ថយ `lr` ឱ្យតូចខ្លាំង** ឬ **(៤) ប្រើ Adaptive Optimizers ដូចជា Adam**។
2. **ករណីទី ២៖**
   * នៅពេល `p_hat = 1.0` តួទីពីរ `(1.0 - y) * np.log(1.0 - p_hat)` ក្លាយជា `0.0 * np.log(0.0)` = `0.0 * (-inf)` ដែលតាមស្តង់ដារ IEEE 754 Floating-Point ផ្តល់លទ្ធផល **`nan`**។
   * កូដកែសម្រួល៖
     ```python
     eps = 1e-12
     p_safe = np.clip(p_hat, eps, 1.0 - eps)
     loss = -np.mean(y * np.log(p_safe) + (1.0 - y) * np.log(1.0 - p_safe))
     ```

### កូដដំណោះស្រាយផ្នែក គ (Chapter 2 Capstone Lab Solutions)

```python
import numpy as np
import torch
import torch.nn.functional as F

# --- ដំណោះស្រាយលំហាត់ទី ១៖ Gradient Checking សម្រាប់ Binary Cross-Entropy + L2 ---
def bce_loss_and_grads(
    X: np.ndarray,
    y: np.ndarray,
    w: np.ndarray,
    b: float,
    l2_lambda: float = 0.05
) -> tuple[float, np.ndarray, float]:
    N = X.shape[0]
    z = np.clip(X @ w + b, -500.0, 500.0)
    p = 1.0 / (1.0 + np.exp(-z))
    p_safe = np.clip(p, 1e-12, 1.0 - 1e-12)

    loss = float(-np.mean(y * np.log(p_safe) + (1.0 - y) * np.log(1.0 - p_safe)) + l2_lambda * np.sum(w ** 2))
    diff = p - y
    grad_w = (1.0 / N) * (X.T @ diff) + 2.0 * l2_lambda * w
    grad_b = float((1.0 / N) * np.sum(diff))
    return loss, grad_w, grad_b

rng = np.random.default_rng(42)
X_b = rng.standard_normal((30, 4))
y_b = rng.integers(0, 2, size=30).astype(np.float64)
w_b = rng.standard_normal(4)
b_b = -0.3
lam = 0.05

loss_ana, gw_ana, gb_ana = bce_loss_and_grads(X_b, y_b, w_b, b_b, lam)

# Central Difference Numerical Gradient
eps = 1e-5
gw_num = np.zeros_like(w_b)
for j in range(len(w_b)):
    wp, wm = w_b.copy(), w_b.copy()
    wp[j] += eps
    wm[j] -= eps
    gw_num[j] = (bce_loss_and_grads(X_b, y_b, wp, b_b, lam)[0] - bce_loss_and_grads(X_b, y_b, wm, b_b, lam)[0]) / (2 * eps)

gb_num = (bce_loss_and_grads(X_b, y_b, w_b, b_b + eps, lam)[0] - bce_loss_and_grads(X_b, y_b, w_b, b_b - eps, lam)[0]) / (2 * eps)

rel_w = np.linalg.norm(gw_ana - gw_num) / (np.linalg.norm(gw_ana) + np.linalg.norm(gw_num) + 1e-12)
rel_b = abs(gb_ana - gb_num) / (abs(gb_ana) + abs(gb_num) + 1e-12)

# ផ្ទៀងផ្ទាត់ជាមួយ PyTorch
Xt = torch.tensor(X_b, dtype=torch.float64)
yt = torch.tensor(y_b, dtype=torch.float64)
wt = torch.tensor(w_b, dtype=torch.float64, requires_grad=True)
bt = torch.tensor(b_b, dtype=torch.float64, requires_grad=True)
lt = F.binary_cross_entropy_with_logits(Xt @ wt + bt, yt) + lam * torch.sum(wt ** 2)
lt.backward()

print("=== Lab 1: BCE + L2 Gradient Check ===")
print(f"Relative Error (w): {rel_w:.2e} | (b): {rel_b:.2e}")
print(f"Matches PyTorch   : {np.allclose(gw_ana, wt.grad.numpy()) and np.isclose(gb_ana, bt.grad.item())}\n")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ ឥទ្ធិពលនៃ L2 Regularization លើបញ្ហា Overfitting ---
N_tr, N_te, d = 40, 100, 25
X_tr = rng.standard_normal((N_tr, d))
X_te = rng.standard_normal((N_te, d))
w_true = np.zeros(d)
w_true[:5] = [3.0, -2.5, 4.0, -1.5, 2.0]  # មានតែ 5 Features ដំបូងប៉ុណ្ណោះដែលពិតជាមានឥទ្ធិពល
y_tr = X_tr @ w_true + rng.normal(0, 2.0, size=N_tr)
y_te = X_te @ w_true + rng.normal(0, 2.0, size=N_te)

print("=== Lab 2: L2 Regularization Effect on Overfitting (N_train=40, d=25) ===")
for l2_val in [0.0, 0.01, 0.1, 1.0]:
    # ប្រើថ្នាក់ GradientDescentRegressor ពីផ្នែក ៣.២
    m = GradientDescentRegressor(lr=0.05, lr_decay=0.01, epochs=300, batch_size=16, momentum=0.8, l2_lambda=l2_val, patience=30)
    m.fit(X_tr, y_tr)
    tr_mse = float(np.mean((m.predict(X_tr) - y_tr) ** 2))
    te_mse = float(np.mean((m.predict(X_te) - y_te) ** 2))
    w_norm = float(np.linalg.norm(m.w))
    print(f"lambda={l2_val:4.2f} | Train MSE: {tr_mse:6.3f} | Test MSE: {te_mse:6.3f} | ||w||_2: {w_norm:6.3f}")
```