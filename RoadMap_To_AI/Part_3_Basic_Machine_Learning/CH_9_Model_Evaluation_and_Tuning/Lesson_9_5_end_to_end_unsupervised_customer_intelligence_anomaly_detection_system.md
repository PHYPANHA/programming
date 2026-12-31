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

# ផ្នែកទី ៣៖ Machine Learning ក្លាស៊ីក (១០០ ម៉ោង)

## ជំពូកទី ៩៖ ការរៀនគ្មានអ្នកណែនាំ៖ Clustering, Dimensionality Reduction និង Anomaly Detection (៣០ ម៉ោង)

### មេរៀនទី ៩.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៩ និងផ្នែកទី ៣៖ ការកសាង End-to-End Unsupervised Customer Intelligence & Anomaly Detection System

*(Chapter 9 & Part 3 Capstone Lab: Building an End-to-End Unsupervised Customer Intelligence & Anomaly Detection System)*

* **បន្ទុកម៉ោងសិក្សា៖** ៦ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៤.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **Scikit-Learn** (`IsolationForest`, `LocalOutlierFactor`, `PCA`, `KMeans`, `GaussianMixture`, `HDBSCAN`, `DecisionTreeClassifier`), **NumPy**, **Pandas**, `joblib`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៩ និងផ្នែកទី ៣ នេះ និស្សិតនឹងមានសមត្ថភាព៖

1. **រចនាស្ថាបត្យកម្ម End-to-End Unsupervised ML Pipeline** ដែលភ្ជាប់ **Anomaly Detection (Stage 1)** $\to$ **Dimensionality Reduction (Stage 2)** $\to$ **Clustering (Stage 3)** $\to$ **Interpretable Profiling (Stage 4)** តាមលំដាប់វិស្វកម្មត្រឹមត្រូវ ដើម្បីការពារ Outliers ពីការបំភ្លៃ PCA Axes និង K-Means Centroids។
2. **អនុវត្ត Ensemble Anomaly Filtering** (ផ្សំ `IsolationForest` + `LocalOutlierFactor` តាម Rank/Score Consensus) ដើម្បីញែកគណនីមិនប្រក្រតី (Fraud/Bots/Data Errors) ចេញមុនពេលបែងចែកក្រុមអតិថិជន។
3. **ប្រៀបធៀប និងជ្រើសរើសម៉ូដែល Clustering** (`K-Means++`, `GMM`, `HDBSCAN`) ដោយប្រើរង្វាស់ផ្ទៃក្នុង (**Silhouette Score**, **Davies-Bouldin Index**, **BIC**) រួចបម្លែងលេខចង្កោម (`0, 1, 2, ...`) ទៅជា **ប្រវត្តិរូបអាជីវកម្មច្បាស់លាស់ (Business Personas)** តាមរយៈ Original-Scale Aggregation និង **Surrogate Decision Tree (`export_text`)**។
4. **វេចខ្ចប់ប្រព័ន្ធ Unsupervised ជា Production Artifact (`joblib`)** ដែលអាចទស្សន៍ទាយលើអតិថិជនថ្មីភ្លាមៗ (**Online Inference**: ពិនិត្យ Anomaly Score $\to$ កំណត់ Segment & Persona) ដោយគ្មាន Training-Serving Skew។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មប្រព័ន្ធ (Unsupervised System Architecture) — ១.៥ ម៉ោង

នៅក្នុងឧស្សាហកម្ម E-Commerce, ធនាគារឌីជីថល និងប្រព័ន្ធ SaaS ទិន្នន័យឥរិយាបថអតិថិជន (RFM, API Usage, Transaction Logs) ភាគច្រើន **គ្មានស្លាកចម្លើយស្រាប់ទេ**។ ក្រុមការងារអាជីវកម្ម និងសុវត្ថិភាពត្រូវការចម្លើយ $2$ ព្រមគ្នា៖
1. **សុវត្ថិភាព (Risk / Fraud Team)៖** *"តើគណនីណាខ្លះមានឥរិយាបថខុសប្រក្រតីខ្លាំង (Bot Scraping, Money Laundering, VIP Outliers) ដែលត្រូវត្រួតពិនិត្យភ្លាមៗ?"*
2. **ទីផ្សារ និងផលិតផល (Growth / Marketing Team)៖** *"តើអតិថិជនធម្មតាទាំងអស់ចែកជាប៉ុន្មានក្រុម (Personas) ហើយក្រុមនីមួយៗមានលក្ខណៈអ្វីខ្លះ ដើម្បីរៀបចំយុទ្ធនាការផ្សព្វផ្សាយឱ្យចំគោលដៅ?"*

### ២.១ ហេតុអ្វីលំដាប់ `Anomaly Detection -> PCA -> Clustering` មានសារៈសំខាន់?

```
                     Raw Customer Behavioral Data (X_raw)
                                      │
                                      ▼
  ┌───────────────────────────────────────────────────────────────────────┐
  │ STAGE 1: Preprocessing (log1p on Skewed Cols + RobustScaler)          │
  │          • កាត់បន្ថយ Right-Skewness និងការពារ Scale Dominance        │
  └───────────────────────────────────┬───────────────────────────────────┘
                                      ▼
  ┌───────────────────────────────────────────────────────────────────────┐
  │ STAGE 2: Unsupervised Anomaly Detection (IsolationForest + LOF)       │
  │          • ចម្រាញ់ Outliers (~2-3%) ចេញទៅ Alert Queue ដាច់ដោយឡែក!     │
  └───────────────────┬───────────────────────────────┬───────────────────┘
                      │ (Anomalies -> Risk Alert)     │ (Clean Inliers ~97%)
                      ▼                               ▼
           [Security / Fraud Queue]     ┌─────────────────────────────────┐
                                        │ STAGE 3: PCA Denoising (90% Var)│
                                        │          • លុប Multicollinearity │
                                        └─────────────┬───────────────────┘
                                                      ▼
                                        ┌─────────────────────────────────┐
                                        │ STAGE 4: Clustering Selection   │
                                        │ (K-Means++ vs GMM vs HDBSCAN)   │
                                        │ • Evaluate: Silhouette, DBI, BIC│
                                        └─────────────┬───────────────────┘
                                                      ▼
                                        ┌─────────────────────────────────┐
                                        │ STAGE 5: Business Profiling &   │
                                        │ Surrogate Decision Tree Rules   │
                                        │ • Original-Scale Stats + IF-ELSE│
                                        └─────────────────────────────────┘
```

* **មូលហេតុវិស្វកម្មនៃ Stage 2 មុន Stage 3–4៖** ប្រសិនបើអ្នករត់ **PCA** និង **K-Means** ដោយមិនចម្រាញ់ Extreme Outliers ចេញជាមុន៖
  1. Outliers នឹងបង្កើតវ៉ារ្យង់ដ៏ធំមហាសាលដែលទាញអ័ក្ស `PC1` របស់ **PCA** ឱ្យចង្អុលទៅរក Outliers ជំនួសឱ្យរចនាសម្ព័ន្ធអតិថិជនពិត!
  2. Outliers នឹងទាញចំណុចកណ្តាល **Centroid** របស់ K-Means ឱ្យឃ្លាតឆ្ងាយ ឬដណ្តើមយក $1$ ចង្កោមដាច់ដោយឡែកសម្រាប់តែចំណុច $3$–$4$ ចំណុច!

### ២.២ ការបកស្រាយចង្កោមដោយ Surrogate Decision Tree (Turning Black-Box Clusters into Actionable Rules)

បន្ទាប់ពីទទួលបានស្លាកចង្កោម `cluster_id` ពី K-Means / GMM នៅក្នុងលំហ PCA ក្រុមទីផ្សារមិនអាចយល់បានទេថា *"Cluster 2 មានតម្លៃ `PC1 > 1.4`"* មានន័យយ៉ាងណា។ ដំណោះស្រាយស្តង់ដារឧស្សាហកម្មមាន $2$ ជំហាន៖
1. **Original-Scale Cluster Profiling៖** ភ្ជាប់ `cluster_id` ត្រឡប់ទៅតារាងដើម (`df_raw`) រួចគណនា **Median / Mean** នៃគ្រប់ Features ដើម (ឧ. ប្រាក់ចំណាយជាដុល្លារ, ចំនួនដងទិញ, ថ្ងៃខានទិញ) ដើម្បីដាក់ឈ្មោះ **Persona** (ឧ. `Champions`, `Loyal Regulars`, `At-Risk Churners`)។
2. **Surrogate Decision Tree (`max_depth=3`)៖** ហ្វឹកហាត់ `DecisionTreeClassifier(max_depth=3)` ដោយប្រើ **Features ដើម (មិនទាន់ Scale មិនទាន់ PCA)** ជា $X$ និងប្រើ `cluster_id` ជាគោលដៅ $y$! លទ្ធផល `export_text()` នឹងផ្តល់ច្បាប់ **`IF-ELSE`** ដ៏សាមញ្ញ (ឧ. `IF recency_days <= 25 AND monthly_spend > $800 THEN VIP`) ដែលក្រុមអាជីវកម្មអាចយកទៅប្រើក្នុង SQL/CRM បានភ្លាមៗ!

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣ ម៉ោង

### ៣.១ បង្កើតទិន្នន័យ Customer Intelligence & Stage 1–2 (Preprocessing + Anomaly Filtering)

```python
import tempfile
from pathlib import Path
import joblib
import numpy as np
import pandas as pd
from sklearn.cluster import HDBSCAN, KMeans
from sklearn.decomposition import PCA
from sklearn.ensemble import IsolationForest
from sklearn.metrics import (
    average_precision_score,
    davies_bouldin_score,
    roc_auc_score,
    silhouette_score,
)
from sklearn.mixture import GaussianMixture
from sklearn.neighbors import LocalOutlierFactor
from sklearn.preprocessing import FunctionTransformer, RobustScaler
from sklearn.pipeline import Pipeline
from sklearn.tree import DecisionTreeClassifier, export_text

# ==============================================================================
# ១. បង្កើតទិន្នន័យអតិថិជន E-Commerce (N = 1,500 ធម្មតា 3 ក្រុម + 35 Anomalies/Bots)
# ==============================================================================
def generate_customer_intelligence_data(seed: int = 42) -> tuple[pd.DataFrame, np.ndarray]:
    rng = np.random.default_rng(seed)

    # ក្រុម ១ (VIP Champions: n=350): ទិញញឹក, ចំណាយខ្ពស់, ទើបទិញថ្មីៗ, ប្រើ App ច្រើន
    vip = np.column_stack([
        rng.normal(7.0, 3.0, 350),       # recency_days
        rng.normal(24.0, 4.5, 350),      # orders_per_quarter
        rng.normal(2200.0, 420.0, 350),  # total_spend_usd
        rng.normal(45.0, 9.0, 350),      # app_sessions_per_mo
        rng.normal(1.2, 0.5, 350),       # support_tickets
        rng.normal(0.08, 0.03, 350),     # return_rate
    ])

    # ក្រុម ២ (Loyal Regulars: n=650): កម្រិតមធ្យមលើគ្រប់រង្វាស់
    regular = np.column_stack([
        rng.normal(28.0, 9.0, 650),
        rng.normal(9.0, 2.5, 650),
        rng.normal(620.0, 150.0, 650),
        rng.normal(18.0, 5.0, 650),
        rng.normal(2.5, 1.0, 650),
        rng.normal(0.15, 0.05, 650),
    ])

    # ក្រុម ៣ (At-Risk / Dormant: n=500): ខានទិញយូរ, ចំណាយតិច, អាចមាន Return/Tickets ខ្ពស់
    dormant = np.column_stack([
        rng.normal(125.0, 24.0, 500),
        rng.normal(2.0, 0.9, 500),
        rng.normal(110.0, 40.0, 500),
        rng.normal(3.5, 1.5, 500),
        rng.normal(4.5, 1.5, 500),
        rng.normal(0.32, 0.08, 500),
    ])

    # ក្រុមមិនប្រក្រតី (Anomalies: n=35 — Bot Scraping / Fraud / Extreme Return Abuse)
    anoms = np.column_stack([
        rng.uniform(1.0, 10.0, 35),
        rng.uniform(60.0, 140.0, 35),    # ការបញ្ជាទិញច្រើនខុសធម្មតា (Bot/Reseller)
        rng.uniform(6000.0, 18000.0, 35),
        rng.uniform(180.0, 450.0, 35),   # Sessions ខ្ពស់ខ្លាំង (Scraping Bot)
        rng.uniform(10.0, 25.0, 35),
        rng.uniform(0.65, 0.98, 35),     # អត្រាប្តូរទំនិញខ្ពស់ខ្លាំង (Return Abuse)
    ])

    X_raw = np.vstack([vip, regular, dormant, anoms])
    X_raw = np.clip(X_raw, a_min=0.01, a_max=None)
    X_raw[:, 5] = np.clip(X_raw[:, 5], 0.0, 1.0)  # return_rate in [0, 1]

    cols = [
        "recency_days", "orders_per_quarter", "total_spend_usd",
        "app_sessions_per_mo", "support_tickets", "return_rate",
    ]
    df = pd.DataFrame(X_raw, columns=cols)
    # Ground-truth anomaly flag ប្រើសម្រាប់តែផ្ទៀងផ្ទាត់ប៉ុណ្ណោះ (ប្រព័ន្ធមិនឃើញ y ទេ!)
    y_true_anom = np.array([0] * 1500 + [1] * 35)
    return df, y_true_anom

df_raw, y_true_anom = generate_customer_intelligence_data(seed=42)

# ==============================================================================
# ២. STAGE 1 & 2: Preprocessing (log1p + RobustScaler) & Anomaly Filtering
# ==============================================================================
prep_pipe = Pipeline([
    ("log1p", FunctionTransformer(np.log1p, validate=False)),
    ("scaler", RobustScaler()),
])
X_scaled = prep_pipe.fit_transform(df_raw.to_numpy())

# ហ្វឹកហាត់ Anomaly Detectors 2 គ្រួសារ (Global IsolationForest + Local LOF)
est_contamination = 0.025
iso_det = IsolationForest(n_estimators=200, max_samples=256, contamination=est_contamination, random_state=42)
iso_det.fit(X_scaled)
iso_scores = -iso_det.decision_function(X_scaled)  # ដាក់សញ្ញាដក: កាន់តែខ្ពស់ = កាន់តែ Anomaly!
iso_flags = (iso_det.predict(X_scaled) == -1)

lof_det = LocalOutlierFactor(n_neighbors=25, contamination=est_contamination, novelty=False)
lof_flags = (lof_det.fit_predict(X_scaled) == -1)
lof_scores = -lof_det.negative_outlier_factor_

# Consensus Flag: ចាត់ទុកជា Anomaly ប្រសិនបើ IsolationForest ចាប់បាន (ឬទាំងពីរយល់ស្រប)
is_anomaly_flag = iso_flags

print("=== STAGE 1–2: Unsupervised Anomaly Detection Audit ===")
print(f"Total Customers : {len(df_raw):,} | Flagged Anomalies: {int(is_anomaly_flag.sum())} ({is_anomaly_flag.mean()*100:.2f}%)")
print(f"IsolationForest -> ROC-AUC: {roc_auc_score(y_true_anom, iso_scores):.4f} | PR-AUC: {average_precision_score(y_true_anom, iso_scores):.4f}")
print(f"LOF (k=25)      -> ROC-AUC: {roc_auc_score(y_true_anom, lof_scores):.4f} | PR-AUC: {average_precision_score(y_true_anom, lof_scores):.4f}")
print(f"Agreement Count (Both IsoForest & LOF flagged): {int(np.sum(iso_flags & lof_flags))}")
```

---

### ៣.២ Stage 3–5៖ PCA Denoising, Clustering Comparison (K-Means vs. GMM vs. HDBSCAN), Surrogate Profiling & `joblib` Production Pipeline

```python
# ==============================================================================
# ៣. STAGE 3: PCA Denoising តែលើ Clean Inliers (ការពារ Outliers បំភ្លៃ Principal Axes!)
# ==============================================================================
clean_mask = ~is_anomaly_flag
df_clean = df_raw.loc[clean_mask].copy().reset_index(drop=True)
X_clean_scaled = X_scaled[clean_mask]

pca_model = PCA(n_components=0.90, random_state=42)
X_clean_pca = pca_model.fit_transform(X_clean_scaled)
evr_total = float(np.sum(pca_model.explained_variance_ratio_) * 100)

print(f"\n=== STAGE 3: PCA Denoising on {len(df_clean):,} Clean Customers ===")
print(f"Original Dims: {X_clean_scaled.shape[1]} -> PCA Dims (>=90% Var): {X_clean_pca.shape[1]} ({evr_total:.2f}% Variance Retained)")

# ==============================================================================
# ៤. STAGE 4: Clustering Model Selection (K-Means++ vs GMM vs HDBSCAN)
# ==============================================================================
print("\n=== STAGE 4: Clustering Benchmark (Silhouette ↑ | Davies-Bouldin ↓ | GMM BIC ↓) ===")
print(f"{'Method':22} | {'Clusters':>8} | {'Silhouette (↑)':>14} | {'DBI (↓)':>8} | {'BIC (↓)':>10}")
print("-" * 74)

best_km, best_k, best_sil = None, 2, -1.0
for k in [2, 3, 4, 5]:
    km = KMeans(n_clusters=k, init="k-means++", n_init=10, random_state=42).fit(X_clean_pca)
    sil = float(silhouette_score(X_clean_pca, km.labels_))
    dbi = float(davies_bouldin_score(X_clean_pca, km.labels_))
    print(f"{f'K-Means++ (K={k})':22} | {k:8d} | {sil:14.4f} | {dbi:8.4f} | {'N/A':>10}")
    if sil > best_sil:
        best_sil, best_k, best_km = sil, k, km

for k in [2, 3, 4]:
    gm = GaussianMixture(n_components=k, covariance_type="full", n_init=5, random_state=42).fit(X_clean_pca)
    g_lab = gm.predict(X_clean_pca)
    sil = float(silhouette_score(X_clean_pca, g_lab))
    dbi = float(davies_bouldin_score(X_clean_pca, g_lab))
    print(f"{f'GMM Full (K={k})':22} | {k:8d} | {sil:14.4f} | {dbi:8.4f} | {gm.bic(X_clean_pca):10.1f}")

hdb = HDBSCAN(min_cluster_size=40).fit(X_clean_pca)
hdb_valid = hdb.labels_ != -1
n_hdb_c = len(set(hdb.labels_) - {-1})
if n_hdb_c >= 2:
    h_sil = float(silhouette_score(X_clean_pca[hdb_valid], hdb.labels_[hdb_valid]))
    h_dbi = float(davies_bouldin_score(X_clean_pca[hdb_valid], hdb.labels_[hdb_valid]))
    print(f"{'HDBSCAN (min_size=40)':22} | {n_hdb_c:8d} | {h_sil:14.4f} | {h_dbi:8.4f} | {'N/A':>10}")

# ==============================================================================
# ៥. STAGE 5: Business Persona Profiling & Surrogate Decision Tree Rules
# ==============================================================================
df_clean["cluster_id"] = best_km.labels_

# ដាក់ឈ្មោះ Business Personas ដោយស្វ័យប្រវត្តិតាមចំណូលមធ្យម (total_spend_usd) ពីខ្ពស់ទៅទាប!
cluster_spend_order = (
    df_clean.groupby("cluster_id")["total_spend_usd"]
    .median()
    .sort_values(ascending=False)
    .index.tolist()
)
persona_names = ["VIP Champions", "Loyal Regulars", "At-Risk Dormant", "Segment_4", "Segment_5"]
cluster_to_persona = {cid: persona_names[rank] for rank, cid in enumerate(cluster_spend_order)}
df_clean["persona"] = df_clean["cluster_id"].map(cluster_to_persona)

print(f"\n=== STAGE 5A: Customer Persona Profiles at K*={best_k} (Original Scale Medians) ===")
profile_table = df_clean.groupby("persona").agg(
    customers=("total_spend_usd", "count"),
    med_recency=("recency_days", "median"),
    med_orders=("orders_per_quarter", "median"),
    med_spend=("total_spend_usd", "median"),
    med_sessions=("app_sessions_per_mo", "median"),
    med_return=("return_rate", "median"),
).round(2)
print(profile_table.to_string())

# Surrogate Decision Tree (max_depth=3) លើ Original-Scale Features ដើម្បីបង្កើតច្បាប់ IF-ELSE ងាយយល់!
feature_cols = list(df_raw.columns)
surrogate_tree = DecisionTreeClassifier(max_depth=3, min_samples_leaf=20, random_state=42)
surrogate_tree.fit(df_clean[feature_cols], df_clean["persona"])
surrogate_fidelity = float(surrogate_tree.score(df_clean[feature_cols], df_clean["persona"]))

print(f"\n=== STAGE 5B: Surrogate Decision Tree Explanation (Fidelity = {surrogate_fidelity*100:.2f}%) ===")
print(export_text(surrogate_tree, feature_names=feature_cols))

# ==============================================================================
# ៦. STAGE 6: Production Online Inference Pipeline Bundle (joblib)
# ==============================================================================
class CustomerIntelligenceSystem:
    """End-to-End Unsupervised Inference Wrapper: Preprocessing -> Anomaly Gate -> PCA -> Segment Persona។"""

    def __init__(self, preprocessor, anomaly_detector, pca, clusterer, persona_map: dict[int, str]) -> None:
        self.preprocessor = preprocessor
        self.anomaly_detector = anomaly_detector
        self.pca = pca
        self.clusterer = clusterer
        self.persona_map = persona_map

    def score_customers(self, df_new: pd.DataFrame) -> pd.DataFrame:
        X_s = self.preprocessor.transform(df_new.to_numpy())
        anom_scores = -self.anomaly_detector.decision_function(X_s)
        is_anom = self.anomaly_detector.predict(X_s) == -1

        X_p = self.pca.transform(X_s)
        c_ids = self.clusterer.predict(X_p)
        personas = [
            "ANOMALY / RISK ALERT" if flag else self.persona_map[int(cid)]
            for flag, cid in zip(is_anom, c_ids)
        ]
        return pd.DataFrame({
            "anomaly_score": np.round(anom_scores, 4),
            "is_anomaly": is_anom,
            "assigned_persona": personas,
        })

prod_system = CustomerIntelligenceSystem(
    preprocessor=prep_pipe,
    anomaly_detector=iso_det,
    pca=pca_model,
    clusterer=best_km,
    persona_map=cluster_to_persona,
)

with tempfile.TemporaryDirectory() as tmpdir:
    bundle_file = Path(tmpdir) / "customer_intelligence_v1.joblib"
    joblib.dump(prod_system, bundle_file, compress=3)
    loaded_sys: CustomerIntelligenceSystem = joblib.load(bundle_file)

    # សាកល្បង Online Inference លើអតិថិជនថ្មី ៣ នាក់ (VIP, Dormant, និង Scraping Bot!)
    new_customers = pd.DataFrame([
        [5.0,  26.0, 2500.0, 50.0, 1.0, 0.06],     # VIP ថ្មី
        [140.0, 1.0,   90.0,  2.0, 5.0, 0.35],     # At-Risk Dormant ថ្មី
        [2.0, 110.0, 14000.0, 380.0, 20.0, 0.90],  # Bot / Fraud Anomaly!
    ], columns=feature_cols)

    print(f"=== STAGE 6: Production Reload Inference ({bundle_file.stat().st_size / 1024:.1f} KB) ===")
    print(loaded_sys.score_customers(new_customers).to_string(index=False))
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន ជំពូកទី ៩ និងផ្នែកទី ៣ (Chapter 9 & Part 3 Summary)

* **ស្ថាបត្យកម្ម End-to-End Unsupervised System** ត្រូវអនុវត្តតាមលំដាប់៖ `log1p + RobustScaler` $\to$ **Anomaly Filtering (`IsolationForest` / `LOF`)** $\to$ **PCA Denoising** $\to$ **Clustering (`K-Means++` / `GMM` / `HDBSCAN`)** $\to$ **Original-Scale Persona Profiling & Surrogate Decision Tree** $\to$ **`joblib` Production Inference Bundle**។

### សង្ខេបរួមនៃជំពូកទី ៩៖ ការរៀនគ្មានអ្នកណែនាំ (៣០ ម៉ោង)
1. **មេរៀន ៩.១៖** K-Means / K-Means++, MiniBatchKMeans, Hierarchical Agglomerative Clustering (Ward/Single/Complete/Average) និង Elbow/Silhouette/DBI/ARI។
2. **មេរៀន ៩.២៖** Density & Probabilistic Clustering៖ **DBSCAN**, **HDBSCAN** (Varying Densities) និង **Gaussian Mixture Models (EM Algorithm, BIC/AIC, Generative Sampling)**។
3. **មេរៀន ៩.៣៖** Dimensionality Reduction៖ **PCA (SVD)**, **Kernel PCA**, **t-SNE** (Visualization Only) និង **UMAP** (Inductive Manifold Learning សម្រាប់ Vector Embeddings)។
4. **មេរៀន ៩.៤៖** Anomaly Detection៖ **Isolation Forest** ($s(\mathbf{x}, \psi)$), **Local Outlier Factor (LOF)** និង **One-Class SVM**។
5. **មេរៀន ៩.៥៖** End-to-End Customer Intelligence & Anomaly Detection System + Surrogate Tree Profiling។

### សង្ខេបរួមនៃផ្នែកទី ៣៖ Machine Learning ក្លាស៊ីក (១០០ ម៉ោង — ជំពូកទី ៧, ៨ និង ៩)
ការបញ្ចប់មេរៀនទី ៩.៥ នេះ គឺជាការបិទបញ្ចប់ **ផ្នែកទី ៣ ទាំងមូល ($100$ ម៉ោង)** ដែលបំពាក់សមត្ថភាពពេញលេញផ្នែក Classical Machine Learning៖
* **ជំពូកទី ៧ (៣៥ ម៉ោង)៖** Supervised Learning (Linear/Ridge/Lasso/ElasticNet, Logistic/Softmax, SVM/Kernel Trick, kNN, Decision Trees, Nested CV & Calibration)។
* **ជំពូកទី ៨ (៣៥ ម៉ោង)៖** Ensemble Learning (Bagging, Random Forest, Extra Trees, AdaBoost, GBM, **XGBoost, LightGBM, CatBoost**, Voting/Stacking, Optuna & **SHAP**)។
* **ជំពូកទី ៩ (៣០ ម៉ោង)៖** Unsupervised Learning (K-Means, HAC, DBSCAN, HDBSCAN, GMM/EM, PCA/KPCA/t-SNE/UMAP, Isolation Forest/LOF/One-Class SVM)។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៩ (Chapter 9 Capstone Assessment) — ១.៥ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ហេតុអ្វីបានជានៅក្នុង `CustomerIntelligenceSystem` (ផ្នែក ៣.១–៣.២) យើងត្រូវអនុវត្ត **Anomaly Filtering (`IsolationForest`) មុនពេល `fit` PCA និង K-Means**? តើនឹងមានអ្វីកើតឡើងប្រសិនបើយើងរត់ PCA និង K-Means ផ្ទាល់លើទិន្នន័យដែលមាន Bot Accounts ($35$ គណនីចំណាយ $\$15,000$)?
2. ពន្យល់ពីគោលការណ៍ និងអត្ថប្រយោជន៍នៃ **Surrogate Decision Tree (`max_depth=3`)** ក្នុង Stage 5B។ ហេតុអ្វីបានជាយើងហ្វឹកហាត់ Surrogate Tree លើ **Original-Scale Features** ជំនួសឱ្យ PCA Components (`PC1`, `PC2`)?
3. ក្នុង Stage 6 (`CustomerIntelligenceSystem.score_customers`), ប្រសិនបើយើងជ្រើសរើសប្រើ **`HDBSCAN`** ឬ **`DBSCAN`** ជំនួស `KMeans` ក្នុង Stage 4 តើនឹងជួបបញ្ហាបច្ចេកទេសអ្វីពេលហៅ `.predict(X_new)` លើអតិថិជនថ្មី ហើយត្រូវដោះស្រាយយ៉ាងដូចម្តេច?
4. ហេតុអ្វីបានជាយើងដាក់ឈ្មោះ Business Personas ដោយតម្រៀប `cluster_id` តាម `median(total_spend_usd)` ជំនួសឱ្យការសរសេរ Hardcode ថា `{0: "VIP", 1: "Regular", 2: "Dormant"}`?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Hardcoded Cluster ID Label Switching Bug ពេល Retrain ប្រចាំខែ!)៖** វិស្វករម្នាក់ដាក់ប្រព័ន្ធ K-Means Customer Segmentation ក្នុង Production ហើយសរសេរ Hardcode ថា `if cluster == 0: send_vip_coupon()`។ នៅខែបន្ទាប់ ក្រោយ Retrain ម៉ូដែលលើទិន្នន័យថ្មី ស្រាប់តែប្រព័ន្ធផ្ញើគូប៉ុង VIP ទៅឱ្យក្រុម Dormant Churners ទាំងអស់ ហើយផ្ញើសារ Win-Back ទៅឱ្យ VIP វិញ!

* **សំណួរ៖** ហេតុអ្វីបានជាលេខសម្គាល់ `cluster_id` (`0, 1, 2`) នៃ K-Means/GMM អាចឆ្លាស់គ្នា (Label Switching) រាល់ពេល Retrain? តើត្រូវការពារបញ្ហានេះដោយរបៀបណាក្នុង Production?

**ករណីទី ២ (`AttributeError` ពេលប្រើ `t-SNE` ក្នុង Online Production Inference Pipeline)៖** និស្សិតម្នាក់ចង់ប្តូរ `PCA` ក្នុង `CustomerIntelligenceSystem` ទៅជា `TSNE(n_components=2)` ដើម្បីឱ្យចង្កោមស្អាតជាងមុន ប៉ុន្តែពេលអតិថិជនថ្មីចូលមក កម្មវិធីលោត `AttributeError: 'TSNE' object has no attribute 'transform'`!

* **សំណួរ៖** ហេតុអ្វីបានជា `TSNE` គ្មាន `.transform()` ហើយតើត្រូវប្រើក្បួនដោះស្រាយ Non-Linear ណាជំនួសវិញបើចង់បាន Inductive `.transform(X_new)`?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៩ (Chapter 9 Capstone Labs)

1. **លំហាត់ទី ១ (បន្ថែម Soft-Clustering Uncertainty Audit ដោយប្រើ GMM ក្នុង `CustomerIntelligenceSystem`)៖**
   * ប្តូរ Clusterer ក្នុង `CustomerIntelligenceSystem` ពី `KMeans` ទៅជា **`GaussianMixture(n_components=3, covariance_type="full", n_init=5, random_state=42)`**។
   * បន្ថែមជួរឈរ `assignment_confidence = np.max(gmm.predict_proba(X_p), axis=1)` ក្នុង `score_customers()` ដើម្បីសម្គាល់អតិថិជនព្រំដែន (**Borderline Customers** ដែលមាន `confidence < 0.70` — ឧ. អតិថិជន Regular ដែលកំពុងវិវត្តទៅជា VIP ឬជិតក្លាយជា Churner!)។
2. **លំហាត់ទី ២ (Unsupervised-to-Supervised Feature Engineering — ប្រើ Cluster Distances & Anomaly Score ជា Features ថ្មី!)៖**
   * ក្នុងការប្រកួត Kaggle, Unsupervised Models ជារឿយៗត្រូវបានប្រើដើម្បីបង្កើត Features បន្ថែមដល់ Supervised Model (ឧ. ចម្ងាយទៅកាន់ K-Means Centroids ទាំង $K$ តាម `km.transform(X)` និង `IsolationForest` Anomaly Score)។
   * សរសេរកូដផ្ទៀងផ្ទាត់ការប្រើ `km.transform(X_clean_pca)` ដើម្បីបង្កើតម៉ាទ្រីសចម្ងាយ `(N_clean, 3)` និងផ្ទៀងផ្ទាត់ថា `np.argmin(km.transform(X_clean_pca), axis=1)` ស្មើនឹង `km.labels_` បេះបិទ!

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **ហេតុផលនៃ Anomaly Filtering មុន PCA & K-Means៖** ទាំង PCA (បង្កើន Variance) និង K-Means (បង្រួម Squared Euclidean Distance) **រសើបខ្លាំងចំពោះ Outliers**។ បើមិនចម្រាញ់ Bot Accounts ($35$ គណនីចំណាយ $\$15,000$) ចេញជាមុន នោះ `PC1` នឹងត្រូវទាញទៅរក Bots ហើយ K-Means នឹងខ្ជះខ្ជាយចង្កោម $1$ សម្រាប់តែ Bots ធ្វើឱ្យអតិថិជនធម្មតាត្រូវច្របាច់ចូលគ្នាខុសប្រក្រតី។
2. **Surrogate Decision Tree លើ Original-Scale Features៖** វាបកប្រែលទ្ធផលចង្កោមពីលំហ PCA/K-Means (Black-Box) ទៅជាច្បាប់ `IF-ELSE` លើអថេរពិត (`total_spend_usd > $1,200`, `recency_days <= 18`) ដែលក្រុមទីផ្សារ និង SQL Analysts អាចអាន យល់ និងផ្ទៀងផ្ទាត់សមហេតុផលអាជីវកម្មបានភ្លាមៗ (ដោយរក្សា Fidelity ខ្ពស់ $> 95\%$)។
3. **`DBSCAN` / `HDBSCAN` គ្មាន `.predict(X_new)`** (Transductive)។ ដើម្បីគាំទ្រ Online Inference ក្នុង Production យើងត្រូវ៖ (១) ហ្វឹកហាត់ Supervised Classifier ស្រាលមួយ (ឧ. `KNeighborsClassifier` ឬ `DecisionTreeClassifier` / `LogisticRegression`) លើ `(X_clean, hdb_labels)` ដើម្បីទស្សន៍ទាយលើអតិថិជនថ្មី ឬ (២) ប្រើ `approximate_predict` (ក្នុងបណ្ណាល័យ `hdbscan` standalone) ឬប្តូរទៅ `KMeans` / `GMM`។
4. លេខ `cluster_id` (`0, 1, 2`) ក្នុង K-Means/GMM ត្រូវបានដាក់ដោយចៃដន្យតាមលំដាប់ Initialization ដូច្នេះការដាក់ឈ្មោះ Personas ដោយតម្រៀបតាមរង្វាស់អាជីវកម្ម (`median(total_spend_usd)` ពីខ្ពស់ទៅទាប) ធានាថាក្រុមចំណាយខ្ពស់បំផុត **តែងតែទទួលឈ្មោះ `"VIP Champions"` ជានិច្ច** ទោះ `cluster_id` ផ្លាស់ប្តូរពេល Retrain ក៏ដោយ!

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Cluster Label Switching)៖** K-Means មានភាពស៊ីមេទ្រីលើការដាក់លេខសម្គាល់ចង្កោម (Permutation Invariance) ដូច្នេះពេលទិន្នន័យ ឬ `random_state` ផ្លាស់ប្តូរ Cluster `0` អាចក្លាយជា Cluster `2`។ **ដំណោះស្រាយ៖** ហាម Hardcode `cluster == 0`! ត្រូវបង្កើត Deterministic Mapping (`cluster_to_persona`) ដោយផ្អែកលើលក្ខណៈអាជីវកម្ម (ឧ. តម្រៀបតាម `median(total_spend_usd)` ឬ `median(recency_days)`) ហើយរក្សាទុក `persona_map` នោះក្នុង Production Bundle!
2. **ករណីទី ២ (`TSNE` No `.transform()`)៖** t-SNE រៀបចំទីតាំងចំណុចផ្ទាល់ដោយគ្មានអនុគមន៍បម្លែង Parametric។ បើត្រូវការ Non-Linear Inductive `.transform(X_new)` សម្រាប់ Production ត្រូវប្រើ **`UMAP`** (`umap-learn`), **`KernelPCA`** (សម្រាប់ $N$ តូច–មធ្យម) ឬ **Autoencoder (Deep Learning)**។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 9 Capstone Lab Solutions)

```python
import numpy as np
import pandas as pd
from sklearn.mixture import GaussianMixture

# --- ដំណោះស្រាយលំហាត់ទី ១៖ GMM Soft-Clustering Confidence Audit (Borderline Customers) ---
# (ប្រើ prep_pipe, iso_det, pca_model, X_clean_pca, df_clean, feature_cols ពីផ្នែក ៣.១-៣.២)
gmm_prod = GaussianMixture(n_components=3, covariance_type="full", n_init=5, random_state=42).fit(X_clean_pca)

# បង្កើត Deterministic Persona Map សម្រាប់ GMM តាម median(total_spend_usd)
df_clean["gmm_cid"] = gmm_prod.predict(X_clean_pca)
gmm_order = df_clean.groupby("gmm_cid")["total_spend_usd"].median().sort_values(ascending=False).index.tolist()
gmm_persona_map = {cid: name for cid, name in zip(gmm_order, ["VIP Champions", "Loyal Regulars", "At-Risk Dormant"])}

# សាកល្បងលើអតិថិជន ៣ នាក់ (រួមទាំងអតិថិជនព្រំដែនរវាង VIP និង Regular!)
test_custs = pd.DataFrame([
    [6.0,   25.0, 2300.0, 48.0, 1.0, 0.07],   # ច្បាស់ជា VIP
    [16.0,  15.0, 1250.0, 30.0, 2.0, 0.11],   # អតិថិជនព្រំដែន (Borderline VIP / Regular!)
    [130.0,  2.0,  100.0,  3.0, 5.0, 0.33],   # ច្បាស់ជា Dormant
], columns=feature_cols)

X_t_pca = pca_model.transform(prep_pipe.transform(test_custs.to_numpy()))
gmm_probs = gmm_prod.predict_proba(X_t_pca)
gmm_cids = np.argmax(gmm_probs, axis=1)
gmm_conf = np.max(gmm_probs, axis=1)

print("=== Lab 1: GMM Soft-Clustering Confidence & Borderline Detection ===")
for i, (cid, conf) in enumerate(zip(gmm_cids, gmm_conf)):
    status = "BORDERLINE (Transitioning!)" if conf < 0.70 else "High Confidence"
    print(f"  Customer #{i} -> Persona: {gmm_persona_map[int(cid)]:16} | Confidence: {conf*100:5.1f}% | {status}")

# --- ដំណោះស្រាយលំហាត់ទី ២៖ Unsupervised Cluster Distances (km.transform) ជា ML Features ---
dist_features = best_km.transform(X_clean_pca)  # Shape: (N_clean, K*)
closest_centroid = np.argmin(dist_features, axis=1)

print("\n=== Lab 2: K-Means Centroid Distance Features (km.transform) ===")
print(f"Distance Features Matrix Shape : {dist_features.shape}")
print(f"First 3 Rows (Dist to K*=3)    :\n{np.round(dist_features[:3], 3)}")
print(f"argmin(dist) == km.labels_     : {np.array_equal(closest_centroid, best_km.labels_)}")
```