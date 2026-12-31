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

# ផ្នែកទី ២៖ ការសរសេរកូដ Python និងវិស្វកម្មទិន្នន័យ (១០០ ម៉ោង)
## ជំពូកទី ៥៖ ការរៀបចំ និងវិស្វកម្មទិន្នន័យជាមួយ NumPy, Pandas និង Polars (៣៥ ម៉ោង)

### មេរៀនទី ៥.៥៖ លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៥៖ ការកសាង End-to-End High-Performance Data Engineering & Feature Pipeline
*(Chapter 5 Capstone Lab: Building an End-to-End High-Performance Data Engineering & ML Feature Pipeline with Polars, DuckDB, and Scikit-Learn)*

* **បន្ទុកម៉ោងសិក្សា៖** ៧ ម៉ោង (ទ្រឹស្តី និងស្ថាបត្យកម្មបំពង់ទិន្នន័យ ១.៥ ម៉ោង | អនុវត្ត និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូក ៥.៥ ម៉ោង)
* **កម្រិតសិក្សា៖** ឧត្តមសិក្សា និងបណ្តុះបណ្តាលវិស្វកម្ម Machine Learning
* **បច្ចេកវិទ្យាប្រើប្រាស់៖** Python 3.10+, **NumPy**, **Polars**, **DuckDB**, **PyArrow**, **Scikit-Learn** (`ColumnTransformer`, `Pipeline`, `TimeSeriesSplit`), `joblib`

---

## ១. គោលបំណងសិក្សា (Learning Objectives)

បន្ទាប់ពីបញ្ចប់មេរៀនប្រតិបត្តិបញ្ចប់ជំពូកទី ៥ នេះ និស្សិតនឹងមានសមត្ថភាព៖
1. **រចនាស្ថាបត្យកម្មបំពង់ទិន្នន័យតាមស្តង់ដារ Medallion Architecture (Bronze $\to$ Silver $\to$ Gold)** ដោយប្រើប្រាស់ឯកសារ **Apache Parquet** ដើម្បីបំបែកទិន្នន័យឆៅ ទិន្នន័យស្អាត និងតារាងលក្ខណៈពិសេស (Feature Table) សម្រាប់ហ្វឹកហាត់ម៉ូដែល AI។
2. **អនុវត្តកិច្ចសន្យាគុណភាពទិន្នន័យ (Data Quality Contracts)** ដោយស្វ័យប្រវត្តិ (ពិនិត្យ Schema, អត្រា Null, ដែនតម្លៃសុវត្ថិភាព និង Key ស្ទួន) មុននឹងអនុញ្ញាតឱ្យទិន្នន័យឆ្លងចូលដំណាក់កាលហ្វឹកហាត់ម៉ូដែល។
3. **សំយោគចំណេះដឹងទាំងអស់នៃជំពូកទី ៥ (មេរៀន ៥.១–៥.៤)** ដើម្បីកសាង **End-to-End Leak-Free ML Feature Pipeline** ដោយប្រើ **Polars (`LazyFrame`, Window Functions `.over()`, Point-in-Time Join)**, **DuckDB (SQL Audit)** និង **Scikit-Learn (`ColumnTransformer` + `Pipeline`)**។
4. **ការពារបញ្ហា Training-Serving Skew និង Time-Series Data Leakage** តាមរយៈការបំបែកទិន្នន័យតាមពេលវេលា (Temporal Split / `TimeSeriesSplit`) និងការរក្សាទុកបំពង់ Preprocessing + ម៉ូដែលជា Artifact តែមួយ (`joblib`) សម្រាប់ដាក់ឱ្យដំណើរការក្នុង Production។

---

## ២. ក្របខ័ណ្ឌទ្រឹស្តី និងស្ថាបត្យកម្មបំពង់ទិន្នន័យ (End-to-End Architecture) — ១.៥ ម៉ោង

នៅក្នុងឧស្សាហកម្ម AI ពិតប្រាកដ ទិន្នន័យមិនដែលមកដល់ក្នុងទម្រង់ស្អាតស្រាប់ជាឯកសារ `train.csv` តែមួយឡើយ។ ទិន្នន័យត្រូវបានហូរចូលជាបន្តបន្ទាប់ពីប្រភពច្រើន (តារាងប្រតិបត្តិការ, ប្រវត្តិអតិថិជន, Logs ពេលវេលា) ដែលមានទាំងទិន្នន័យបាត់បង់ Outliers និងជួរស្ទួន។ ដើម្បីគ្រប់គ្រងលំហូរទិន្នន័យនេះប្រកបដោយល្បឿន សុវត្ថិភាព និងភាពអាចដំណើរការឡើងវិញបាន (**Reproducibility**) វិស្វករទិន្នន័យប្រើប្រាស់ស្ថាបត្យកម្ម **Medallion Lakehouse**។

---

### ២.១ ស្ថាបត្យកម្ម Medallion (Bronze $\to$ Silver $\to$ Gold) សម្រាប់ប្រព័ន្ធ ML

```
  [Raw Sources: CSV / JSON / APIs]
                │
                ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ 1. BRONZE LAYER (Raw Immutable Parquet)                             │
  │    • រក្សាទុកទិន្នន័យដើមទាំងស្រុងគ្មានការកែប្រែ (Audit & Replay)      │
  └─────────────────────────────────────────────────────────────────────┘
                │  ◄── Polars LazyFrame + Data Quality Contracts
                ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ 2. SILVER LAYER (Cleaned, Typed & Deduplicated Parquet)             │
  │    • លុបជួរស្ទួន, កែប្រភេទទិន្នន័យ, កាត់តម្រឹម Outliers ខុសប្រក្រតី   │
  └─────────────────────────────────────────────────────────────────────┘
                │  ◄── Polars Window (.over) + Shift/Rolling + DuckDB Audit
                ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ 3. GOLD LAYER (ML-Ready Feature Table — Zero Look-Ahead Leakage)    │
  │    • Lag Features, Cyclical Time, Safe Point-in-Time Joins          │
  └─────────────────────────────────────────────────────────────────────┘
                │  ◄── Temporal Split (Train < Cutoff <= Test)
                ▼
  ┌─────────────────────────────────────────────────────────────────────┐
  │ 4. ML PIPELINE & SERVING ARTIFACT (Scikit-Learn + joblib)           │
  │    • ColumnTransformer + Estimator -> រក្សាទុកជា model_pipeline.joblib │
  └─────────────────────────────────────────────────────────────────────┘
```

### ២.២ កិច្ចសន្យាគុណភាពទិន្នន័យ (Data Quality Contracts — Fail-Fast Principle)

មុនពេលទិន្នន័យឆ្លងពី **Bronze $\to$ Silver** ឬ **Silver $\to$ Gold** ប្រព័ន្ធត្រូវដំណើរការ **Automated Quality Gate** ដើម្បីចាប់កំហុសទិន្នន័យឱ្យបានមុនគេ (Fail-Fast)៖
1. **Schema & Type Check៖** ផ្ទៀងផ្ទាត់ថាគ្រប់ជួរឈរចាំបាច់ទាំងអស់មានវត្តមាន និងមាន `dtype` ត្រឹមត្រូវ។
2. **Completeness (Null Rate Threshold)៖** ឧទាហរណ៍ ជួរឈរ `tx_id` និង `timestamp` ត្រូវតែមាន Null $= 0\%$ ចំណែកជួរឈរ `amount` មិនត្រូវលើស $20\%$ Null ឡើយ។
3. **Domain & Range Validity៖** តម្លៃលេខត្រូវស្ថិតក្នុងដែនសមហេតុផល (ឧ. `amount >= 0`, មិនមានអាយុអវិជ្ជមាន)។
4. **Uniqueness Check៖** គ្មាន Primary Key ស្ទួនគ្នាក្នុងតារាង `customers` (ដើម្បីការពារ Many-to-Many Join Explosion)។

---

### ២.៣ ការការពារ Temporal Data Leakage និង Training-Serving Skew

1. **Temporal Split ជំនួស Random Split សម្រាប់ទិន្នន័យមានពេលវេលា៖**
   * ប្រសិនបើទិន្នន័យប្រតិបត្តិការមានជួរឈរ `timestamp` ការប្រើ `train_test_split(..., shuffle=True)` នឹងយកទិន្នន័យ **អនាគត** មកហ្វឹកហាត់ដើម្បីទស្សន៍ទាយ **អតីតកាល** (Temporal Leakage)។
   * **ស្តង់ដារត្រឹមត្រូវ៖** ត្រូវតម្រៀបតាម `timestamp` រួចបំបែកតាមកាលបរិច្ឆេទកាត់ផ្តាច់ ($t < T_{\text{cutoff}}$ ជា **Train** និង $t \ge T_{\text{cutoff}}$ ជា **Test**) ឬប្រើ **`sklearn.model_selection.TimeSeriesSplit`** សម្រាប់ Cross-Validation។
2. **ការការពារ Training-Serving Skew៖**
   * **Training-Serving Skew** កើតឡើងនៅពេលវិធី Preprocessing ក្នុងដំណាក់កាលហ្វឹកហាត់ (Training) ខុសពីដំណាក់កាលទស្សន៍ទាយពិតប្រាកដ (Serving/Production) — ឧទាហរណ៍ ភ្លេចធ្វើ `log1p` ឬប្រើ Mean/Std ខុសគ្នា។
   * **ដំណោះស្រាយ៖** វេចខ្ចប់គ្រប់ Stateful Transformers (Imputers, Scalers, Encoders) និងម៉ូដែល ML ចូលក្នុង **`Pipeline` តែមួយ** ហើយរក្សាទុកជា Artifact តែមួយដោយ `joblib.dump()`។

---

## ៣. ការអនុវត្តជាក់ស្តែង និងកូដគំរូពេញលេញ (Practical Implementation) — ៣.៥ ម៉ោង

*(តំឡើងបណ្ណាល័យចាំបាច់៖ `pip install polars duckdb pyarrow scikit-learn joblib numpy`)*

**សេណារីយ៉ូគម្រោងបញ្ចប់ជំពូក៖** យើងកសាងបំពង់ទិន្នន័យពេញលេញសម្រាប់ **ប្រព័ន្ធរកឃើញប្រតិបត្តិការក្លែងបន្លំ (Real-Time Fraud Detection Pipeline)** លើទិន្នន័យប្រតិបត្តិការចំនួន $50,000$ ជួរដេក។

### ៣.១ Bronze $\to$ Silver Layer៖ បង្កើតទិន្នន័យឆៅ Parquet និងអនុវត្ត Data Quality Contract

```python
import tempfile
from datetime import datetime, timedelta
from pathlib import Path
import numpy as np
import polars as pl

def generate_bronze_data(bronze_dir: Path, n_rows: int = 50_000) -> tuple[Path, Path]:
    """បង្កើតទិន្នន័យឆៅ (Bronze Layer) ដែលមានជួរស្ទួន Missing Values (MNAR) និង Outliers។"""
    rng = np.random.default_rng(42)
    start_dt = datetime(2026, 1, 1, 0, 0, 0)
    # បង្កើត Timestamps រៀងតាមលំដាប់ពេលវេលា (ប្រហែល 35 ថ្ងៃ)
    offsets_sec = np.cumsum(rng.integers(10, 120, size=n_rows))
    timestamps = [start_dt + timedelta(seconds=int(s)) for s in offsets_sec]

    user_ids = rng.integers(1, 501, size=n_rows, dtype=np.int32)
    categories = rng.choice(["Grocery", "Electronics", "Travel", "Transfer", "Dining"], size=n_rows)
    amounts = rng.lognormal(mean=4.0, sigma=0.9, size=n_rows).astype(np.float64)

    # បញ្ចូល Outliers ពិតប្រាកដ និងកំហុសតម្លៃអវិជ្ជមាន (-50.0)
    amounts[rng.random(n_rows) < 0.005] *= 15.0
    bad_neg_idx = rng.choice(n_rows, size=25, replace=False)
    amounts[bad_neg_idx] = -50.0

    # បញ្ចូល Missing Values (MNAR: ប្រតិបត្តិការធំងាយបាត់តម្លៃ device_score)
    device_score = rng.uniform(0.1, 1.0, size=n_rows)
    device_score[(amounts > 400.0) & (rng.random(n_rows) < 0.35)] = np.nan

    # បង្កើតស្លាក Fraud (អាស្រ័យលើទំហំប្រាក់, ប្រភេទ Transfer/Travel, ម៉ោងយប់ និង device_score)
    hours = np.array([dt.hour for dt in timestamps])
    is_night = ((hours >= 23) | (hours <= 4)).astype(float)
    logits = (
        0.003 * np.clip(amounts, 0, 2000)
        + 1.1 * np.isin(categories, ["Transfer", "Travel"]).astype(float)
        + 0.9 * is_night
        + 1.3 * np.isnan(device_score).astype(float)
        - 2.2 * np.nan_to_num(device_score, nan=0.5)
        - 2.8
    )
    probs = 1.0 / (1.0 + np.exp(-logits))
    is_fraud = (rng.random(n_rows) < probs).astype(np.int8)

    tx_df = pl.DataFrame({
        "tx_id": np.arange(n_rows, dtype=np.int32),
        "timestamp": timestamps,
        "user_id": user_ids,
        "category": categories,
        "amount": amounts,
        "device_score": device_score,
        "is_fraud": is_fraud,
    })
    # បញ្ចូលជួរដេកស្ទួន 100 ជួរដោយចេតនា (កំហុសទូទៅនៃប្រព័ន្ធ Event Streaming)
    tx_df = pl.concat([tx_df, tx_df.head(100)])

    users_df = pl.DataFrame({
        "user_id": np.arange(1, 501, dtype=np.int32),
        "account_age_days": rng.integers(5, 1500, size=500, dtype=np.int32),
        "region": rng.choice(["Phnom Penh", "Siem Reap", "Battambang", "Kampong Chhnang"], size=500),
    })

    tx_path = bronze_dir / "bronze_transactions.parquet"
    users_path = bronze_dir / "bronze_users.parquet"
    tx_df.write_parquet(tx_path, compression="zstd")
    users_df.write_parquet(users_path, compression="zstd")
    return tx_path, users_path

def validate_silver_contract(df: pl.DataFrame) -> None:
    """Data Quality Contract: ផ្ទៀងផ្ទាត់លក្ខខណ្ឌសុវត្ថិភាពមុនអនុញ្ញាតឱ្យបន្តទៅ Gold Layer។"""
    required_cols = {"tx_id", "timestamp", "user_id", "category", "amount", "device_score", "is_fraud"}
    missing_cols = required_cols - set(df.columns)
    assert not missing_cols, f"ខ្វះជួរឈរចាំបាច់៖ {missing_cols}"
    assert df["tx_id"].n_unique() == df.height, "រកឃើញ tx_id ស្ទួនគ្នាក្នុង Silver Layer!"
    assert df["timestamp"].null_count() == 0, "timestamp មិនអាចមាន Null បានទេ!"
    assert (df["amount"] >= 0).all(), "រកឃើញតម្លៃ amount អវិជ្ជមានក្នុង Silver Layer!"
    null_rate_dev = df["device_score"].null_count() / df.height
    assert null_rate_dev < 0.25, f"អត្រា Null នៃ device_score ខ្ពស់ពេក៖ {null_rate_dev:.2%}"

def build_silver_layer(bronze_tx_path: Path, silver_tx_path: Path) -> pl.DataFrame:
    """Bronze -> Silver: លុបជួរស្ទួន, ដកតម្លៃអវិជ្ជមានខុសប្រក្រតី និងតម្រៀបតាមពេលវេលា (Lazy)។"""
    silver_df = (
        pl.scan_parquet(bronze_tx_path)
        .unique(subset=["tx_id"], keep="first")
        .filter(pl.col("amount") >= 0.0)
        .with_columns([
            pl.col("amount").cast(pl.Float32),
            pl.col("device_score").cast(pl.Float32),
        ])
        .sort("timestamp")
        .collect()
    )
    validate_silver_contract(silver_df)
    silver_df.write_parquet(silver_tx_path, compression="zstd")
    return silver_df
```

---

### ៣.២ Silver $\to$ Gold Layer៖ Polars Leak-Free Feature Engineering & DuckDB SQL Audit

```python
import duckdb

def build_gold_feature_table(silver_tx_path: Path, bronze_users_path: Path, gold_path: Path) -> pl.DataFrame:
    """Silver -> Gold: បង្កើត Temporal Lag/Rolling Features គ្មាន Look-ahead Leakage + Join Users។"""
    users_lf = pl.scan_parquet(bronze_users_path)

    gold_df = (
        pl.scan_parquet(silver_tx_path)
        .join(users_lf, on="user_id", how="left", validate="m:1")  # ការពារ Many-to-Many Explosion!
        .sort(["user_id", "timestamp"])
        .with_columns([
            # ១. ប្រើ .shift(1) មុន .rolling_mean() តាមក្រុម user_id ដើម្បីការពារ Look-ahead Leakage!
            pl.col("amount")
            .shift(1)
            .rolling_mean(window_size=5, min_samples=1)
            .over("user_id")
            .alias("user_prev5_avg_amt"),

            # ២. គម្លាតពេលវេលា (វិនាទី) ធៀបនឹងប្រតិបត្តិការមុនរបស់អតិថិជនដដែល
            (pl.col("timestamp") - pl.col("timestamp").shift(1).over("user_id"))
            .dt.total_seconds()
            .fill_null(86400.0)
            .cast(pl.Float32)
            .alias("secs_since_last_tx"),

            # ៣. Cyclical Time Encoding (sin/cos) សម្រាប់ម៉ោងក្នុងថ្ងៃ (T = 24)
            (2.0 * np.pi * pl.col("timestamp").dt.hour() / 24.0).sin().cast(pl.Float32).alias("hour_sin"),
            (2.0 * np.pi * pl.col("timestamp").dt.hour() / 24.0).cos().cast(pl.Float32).alias("hour_cos"),
        ])
        .with_columns([
            # ៤. សមាមាត្រតម្លៃប្រតិបត្តិការបច្ចុប្បន្នធៀបនឹងប្រវត្តិមធ្យមរបស់អតិថិជននោះ
            (pl.col("amount") / (pl.col("user_prev5_avg_amt").fill_null(pl.col("amount")) + 1.0))
            .cast(pl.Float32)
            .alias("amt_to_user_hist_ratio"),
        ])
        .sort("timestamp")  # តម្រៀបតាមពេលវេលាសកលឡើងវិញសម្រាប់ Temporal Train/Test Split
        .collect()
    )

    gold_df.write_parquet(gold_path, compression="zstd")
    return gold_df

def audit_gold_with_duckdb(gold_path: Path) -> None:
    """ប្រើ DuckDB OLAP SQL ដើម្បីត្រួតពិនិត្យស្ថិតិ Gold Feature Table ដោយ Zero-Copy ផ្ទាល់លើ Parquet។"""
    audit_report = duckdb.sql(f"""
        SELECT
            category,
            COUNT(*) AS tx_count,
            ROUND(AVG(amount), 2) AS avg_amount,
            ROUND(AVG(is_fraud) * 100, 2) AS fraud_rate_pct
        FROM '{gold_path.as_posix()}'
        GROUP BY category
        ORDER BY fraud_rate_pct DESC
    """).pl()
    print("=== DuckDB SQL Audit Report (Gold Layer) ===")
    print(audit_report)
```

---

### ៣.៣ Gold $\to$ Production ML Pipeline៖ Temporal Split, Scikit-Learn `Pipeline` & `joblib` Persistence

```python
import joblib
from sklearn.compose import ColumnTransformer
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import roc_auc_score
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import FunctionTransformer, OneHotEncoder, RobustScaler

def train_and_persist_pipeline(gold_df: pl.DataFrame, artifact_path: Path) -> None:
    """បំបែកទិន្នន័យតាមពេលវេលា (80/20 Temporal Split), ហ្វឹកហាត់ Leak-Free Pipeline និងរក្សាទុក។"""
    # បម្លែង Gold DataFrame ទៅ Pandas (Zero-Copy Arrow ឬលឿនបំផុត) សម្រាប់ Scikit-Learn
    pdf = gold_df.to_pandas()

    # ១. Temporal Train/Test Split (80% អតីតកាល = Train, 20% អនាគត = Test — គ្មាន Temporal Leakage!)
    split_idx = int(len(pdf) * 0.80)
    train_df = pdf.iloc[:split_idx]
    test_df = pdf.iloc[split_idx:]

    feature_cols = [
        "amount", "secs_since_last_tx", "amt_to_user_hist_ratio",
        "device_score", "account_age_days", "hour_sin", "hour_cos",
        "category", "region",
    ]
    X_train, y_train = train_df[feature_cols], train_df["is_fraud"].to_numpy()
    X_test, y_test = test_df[feature_cols], test_df["is_fraud"].to_numpy()

    # ២. រចនា Leak-Free ColumnTransformer (សំយោគមេរៀន ៥.៤)
    skewed_cols = ["amount", "secs_since_last_tx", "amt_to_user_hist_ratio"]
    regular_num_cols = ["device_score", "account_age_days"]
    passthrough_cols = ["hour_sin", "hour_cos"]
    cat_cols = ["category", "region"]

    skewed_pipe = Pipeline([
        ("imputer", SimpleImputer(strategy="median")),
        ("log1p", FunctionTransformer(np.log1p, validate=False)),
        ("scaler", RobustScaler()),
    ])
    regular_num_pipe = Pipeline([
        # add_indicator=True ដើម្បីចាប់សញ្ញា MNAR នៃ device_score!
        ("imputer", SimpleImputer(strategy="median", add_indicator=True)),
        ("scaler", RobustScaler()),
    ])
    cat_pipe = Pipeline([
        ("imputer", SimpleImputer(strategy="constant", fill_value="Unknown")),
        ("ohe", OneHotEncoder(handle_unknown="ignore", sparse_output=False)),
    ])

    preprocessor = ColumnTransformer(
        transformers=[
            ("skewed", skewed_pipe, skewed_cols),
            ("num", regular_num_pipe, regular_num_cols),
            ("cyc", "passthrough", passthrough_cols),
            ("cat", cat_pipe, cat_cols),
        ],
        remainder="drop",
    )

    ml_pipeline = Pipeline([
        ("preprocess", preprocessor),
        ("model", LogisticRegression(max_iter=500, class_weight="balanced", random_state=42)),
    ])

    # ៣. ហ្វឹកហាត់ និងវាយតម្លៃលើ Hold-out Future Test Set
    ml_pipeline.fit(X_train, y_train)
    train_auc = roc_auc_score(y_train, ml_pipeline.predict_proba(X_train)[:, 1])
    test_auc = roc_auc_score(y_test, ml_pipeline.predict_proba(X_test)[:, 1])

    # ៤. រក្សាទុក Artifact តែមួយ (ការពារ Training-Serving Skew) និងផ្ទៀងផ្ទាត់ការ Reload Inference
    joblib.dump(ml_pipeline, artifact_path)
    loaded_pipe = joblib.load(artifact_path)

    sample_prod_tx = X_test.iloc[[0]].copy()
    sample_prod_tx.loc[sample_prod_tx.index[0], "region"] = "Takeo"  # ខេត្តថ្មីមិនធ្លាប់មាន -> មិនគាំង!
    prod_fraud_prob = float(loaded_pipe.predict_proba(sample_prod_tx)[0, 1])

    print("\n=== End-to-End ML Pipeline Evaluation (Temporal Split) ===")
    print(f"Train Rows : {len(X_train):,} | Future Test Rows: {len(X_test):,}")
    print(f"Train ROC-AUC       : {train_auc:.4f}")
    print(f"Future Test ROC-AUC : {test_auc:.4f}")
    print(f"Saved Artifact Size : {artifact_path.stat().st_size / 1024:.1f} KB")
    print(f"Production Reload Inference (Unseen region='Takeo') -> P(Fraud) = {prod_fraud_prob:.4f}")

# --- ដំណើរការ End-to-End Medallion + ML Pipeline ទាំងមូល ---
if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        b_tx, b_users = generate_bronze_data(base, n_rows=50_000)
        s_tx = base / "silver_transactions.parquet"
        g_tx = base / "gold_features.parquet"
        model_file = base / "fraud_pipeline.joblib"

        build_silver_layer(b_tx, s_tx)
        gold_table = build_gold_feature_table(s_tx, b_users, g_tx)
        audit_gold_with_duckdb(g_tx)
        train_and_persist_pipeline(gold_table, model_file)
```

---

## ៤. សង្ខេបខ្លឹមសារមេរៀន និងជំពូកទី ៥ (Lesson 5.5 & Chapter 5 Summary)

* **ស្ថាបត្យកម្ម Medallion (Bronze $\to$ Silver $\to$ Gold)** ដោយប្រើ **Parquet** និង **Data Quality Contracts** ធានាថាទិន្នន័យឆៅត្រូវបានរក្សាសុវត្ថិភាព ទិន្នន័យខូចត្រូវបានចាប់ភ្លាមៗ និងតារាង Features អាចបង្កើតឡើងវិញបានជានិច្ច។
* **ការសំយោគជំពូកទី ៥ ទាំងមូល (៣៥ ម៉ោង)៖**
  * *មេរៀន ៥.១ (Advanced NumPy)* $\to$ Contiguous Memory, Zero-Copy Views, Broadcasting, `einsum` និង `argpartition`។
  * *មេរៀន ៥.២ (Advanced Pandas)* $\to$ RAM Optimization (`category`), Method Chaining, `groupby().transform()`, Safe Merging (`validate`) និង Time-Series Leak-Free Shift/Rolling។
  * *មេរៀន ៥.៣ (Polars, Arrow, Parquet & DuckDB)* $\to$ Multi-Threaded Rust Lazy Execution (`scan_parquet`), `.over()` Window Functions និង Zero-Copy OLAP SQL។
  * *មេរៀន ៥.៤ & ៥.៥ (Data Cleaning, Feature Engineering & End-to-End Pipeline)* $\to$ MCAR/MAR/MNAR, Outliers, Cyclical Encoding, Leak-Free `ColumnTransformer` + `Pipeline`, Temporal Split និង `joblib` Artifact Persistence។

---

## ៥. កម្រងសំណួរវាយតម្លៃ និងលំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៥ (Chapter 5 Capstone Assessment) — ២ ម៉ោង

### ក. សំណួរទ្រឹស្តី (Theoretical Questions)

1. ពន្យល់ពីតួនាទីខុសគ្នានៃស្រទាប់ទាំង $3$ ក្នុង **Medallion Architecture (Bronze, Silver, Gold)**។ ហេតុអ្វីបានជាវិស្វករទិន្នន័យ **មិនគួរ** កែប្រែ ឬលុបជួរដេកដោយផ្ទាល់លើឯកសារក្នុង **Bronze Layer**?
2. តើ **Training-Serving Skew** គឺជាអ្វី? ហេតុអ្វីបានជាការរក្សាទុក `ColumnTransformer` និង `Estimator` ជា Object `Pipeline` តែមួយដោយ `joblib.dump()` ជួយដោះស្រាយបញ្ហានេះបានយ៉ាងមានប្រសិទ្ធភាព?
3. ក្នុងកូដ `build_gold_feature_table` (ផ្នែក ៣.២) យើងបានប្រើ `.join(users_lf, on="user_id", how="left", validate="m:1")` និង `pl.col("amount").shift(1).rolling_mean(...).over("user_id")`។ ចូរពន្យល់ពីហានិភ័យទាំង $2$ ដែលបន្ទាត់កូដទាំងពីរនេះការពារ។
4. ក្នុងបញ្ហា Fraud Detection ដែលមានអត្រា Fraud តិចតួច (Imbalanced Dataset ឧ. $3\%$ Fraud ធៀបនឹង $97\%$ Normal) ហេតុអ្វីបានជាយើងប្រើ **`ROC-AUC`** (ឬ PR-AUC) និង `class_weight="balanced"` ជំនួសឱ្យការប្រើ Accuracy ធម្មតា?

### ខ. ការវិភាគ និងដោះស្រាយកំហុស (Troubleshooting Scenarios)

**ករណីទី ១ (Temporal Data Leakage ដោយសារ Random Split លើទិន្នន័យពេលវេលា)៖** និស្សិតម្នាក់យក `gold_df` ពីផ្នែក ៣.២ មកបំបែកដោយ `train_test_split(X, y, test_size=0.2, shuffle=True, random_state=42)` រួចរាយការណ៍ថា Test ROC-AUC ឡើងដល់ `0.94` ប៉ុន្តែពេលដាក់ឱ្យដំណើរការលើប្រតិបត្តិការពិតប្រចាំសប្តាហ៍ថ្មី ROC-AUC ធ្លាក់ចុះមកត្រឹម `0.78`។
* **សំណួរ៖** ពន្យល់ពីមូលហេតុដែល `shuffle=True` លើទិន្នន័យមាន `user_prev5_avg_amt` និង `timestamp` បង្កឱ្យមាន **Temporal Data Leakage** និងបង្ហាញវិធីបំបែកត្រឹមត្រូវ (ទាំង Hold-out និង Cross-Validation)។

**ករណីទី ២ (Training-Serving Skew ពេលធ្វើ Inference ក្នុង Production API)៖** វិស្វករម្នាក់ហ្វឹកហាត់ម៉ូដែលដោយធ្វើ `StandardScaler().fit_transform(X_train)` ដាច់ដោយឡែកពី `model.fit(...)` ហើយរក្សាទុកតែ `joblib.dump(model, "model.joblib")`។ ពេលដាក់ក្នុង API គាត់បញ្ជូនទិន្នន័យឆៅ `raw_amount = 500.0` ចូល `model.predict()` ផ្ទាល់ ធ្វើឱ្យម៉ូដែលទស្សន៍ទាយថាគ្រប់ប្រតិបត្តិការទាំងអស់សុទ្ធតែជា Fraud ($100\%$)!
* **សំណួរ៖** ហេតុអ្វីបានជាម៉ូដែលទស្សន៍ទាយខុសទាំងស្រុង? តើត្រូវកែស្ថាបត្យកម្មកូដយ៉ាងដូចម្តេចដើម្បីកុំឱ្យកើតមានបញ្ហានេះទៀត?

### គ. លំហាត់ប្រតិបត្តិបញ្ចប់ជំពូកទី ៥ (Chapter 5 Capstone Labs)

1. **លំហាត់ទី ១ (ពង្រីកបំពង់ Gold Layer + `TimeSeriesSplit` Cross-Validation)៖**
   * បន្ថែម Feature ថ្មី $1$ ចូលក្នុង `build_gold_feature_table` (ផ្នែក ៣.២)៖ `user_tx_count_so_far` ដែលរាប់ចំនួនប្រតិបត្តិការសរុបកន្លងមករបស់អតិថិជននោះ **មុនប្រតិបត្តិការបច្ចុប្បន្ន** (ប្រើ `pl.int_range(pl.len()).over("user_id")` ដោយធានាគ្មាន Look-ahead Leakage)។
   * ប្រើ **`sklearn.model_selection.TimeSeriesSplit(n_splits=4)`** ដើម្បីវាយតម្លៃ `ml_pipeline` លើ 4 Expanding Time Windows រួចបោះពុម្ព ROC-AUC នៃ Fold នីមួយៗ និងមធ្យមភាគសរុប។
2. **លំហាត់ទី ២ (ប្រៀបធៀបម៉ូដែល Linear ធៀបនឹង Tree-Based Model លើ Pipeline ដូចគ្នា)៖**
   * ប្រៀបធៀបប្រសិទ្ធភាព (**Future Test ROC-AUC** និង **Training Time**) រវាង `LogisticRegression(class_weight="balanced")` និង `HistGradientBoostingClassifier(max_depth=5, random_state=42)` លើតារាង `gold_table` និង Temporal Split ដូចគ្នា។
   * បន្ទាប់មកប្រើ **DuckDB SQL** ដើម្បីរកមើលថាតើក្រុម `region` ណាដែលមានចំនួនប្រតិបត្តិការ Fraud ច្រើនជាងគេក្នុង Future Test Set។

---

## ៦. ចម្លើយ និងការណែនាំដំណោះស្រាយ (Solutions Guide)

### ចម្លើយផ្នែក ក (Theoretical Questions)
1. **Bronze** ផ្ទុកទិន្នន័យឆៅដើមមិនកែប្រែ (Immutable Raw Archive); **Silver** ផ្ទុកទិន្នន័យស្អាត គ្មានជួរស្ទួន និងត្រឹមត្រូវតាម Schema/Contract; **Gold** ផ្ទុកតារាង Features រួចរាល់សម្រាប់ ML/BI។ ហាមកែប្រែ ឬលុបទិន្នន័យក្នុង Bronze ព្រោះប្រសិនបើមានកំហុស Bug ក្នុងកូដសម្អាត ឬត្រូវការបង្កើត Features ថ្មីនាពេលអនាគត យើងត្រូវការទិន្នន័យដើមក្នុង Bronze ដើម្បីដំណើរការឡើងវិញ (**Replayability & Auditability**)។
2. **Training-Serving Skew** គឺជាភាពខុសគ្នារវាងលក្ខណៈ/ការបំប្លែងទិន្នន័យពេលហ្វឹកហាត់ និងពេលដាក់ប្រើក្នុង Production។ ការវេចខ្ចប់ `ColumnTransformer` + `Estimator` ចូលក្នុង `Pipeline` តែមួយហើយ Save ដោយ `joblib.dump()` ធានាថាគ្រប់ជំហាន Imputation, Log Transform, Scaling និង One-Hot Encoding នឹងត្រូវបានអនុវត្តដោយកូដ និងស្ថិតិ (`median`, `IQR`, `categories`) ដូចគ្នាបេះបិទ $100\%$ ពេល Inference។
3. `validate="m:1"` ការពារ **Many-to-Many Join Row Explosion** (ករណីតារាង `users` មាន `user_id` ស្ទួន)។ ចំណែក `.shift(1).rolling_mean(...).over("user_id")` ការពារ **Look-ahead Data Leakage** ដោយធានាថាមធ្យមភាគប្រវត្តិ $5$ ដងចុងក្រោយមិនរាប់បញ្ចូលតម្លៃ `amount` នៃប្រតិបត្តិការបច្ចុប្បន្នឡើយ។
4. ក្នុង Imbalanced Dataset ($97\%$ Normal), ម៉ូដែលល្ងង់ដែលទស្សន៍ទាយថា `Normal` គ្រប់ករណីទាំងអស់ក៏ទទួលបាន Accuracy $97\%$ ដែរ ប៉ុន្តែចាប់ Fraud មិនបានសូម្បី $1$ ករណី! ដូច្នេះត្រូវប្រើ **`ROC-AUC` / `PR-AUC`** ដើម្បីវាស់សមត្ថភាពបែងចែកថ្នាក់ និង `class_weight="balanced"` ដើម្បីដាក់ទម្ងន់ពិន័យខ្ពស់ពេលម៉ូដែលខកខានចាប់ Fraud។

### ចម្លើយផ្នែក ខ (Troubleshooting Solutions)
1. **ករណីទី ១ (Temporal Leakage)៖** `shuffle=True` លាយប្រតិបត្តិការថ្ងៃអនាគតចូល Training Set និងថ្ងៃអតីតកាលចូល Test Set។ ដូច្នេះលំនាំ/ប្រវត្តិ Rolling របស់អតិថិជននៅថ្ងៃទី $t+1$ លេចធ្លាយចូលការហ្វឹកហាត់ ធ្វើឱ្យពិន្ទុ Test ខ្ពស់ក្លែងក្លាយ។ ត្រូវបំបែកតាមលំដាប់ពេលវេលា (**Temporal Hold-out Split** ឬ **`TimeSeriesSplit`**) ជានិច្ច។
2. **ករណីទី ២ (Training-Serving Skew)៖** ម៉ូដែលត្រូវបានហ្វឹកហាត់លើទិន្នន័យ Standardized (ចន្លោះប្រហែល $[-3, +3]$) ដូច្នេះនៅពេលបញ្ជូនតម្លៃឆៅ `500.0` ចូលផ្ទាល់ ផលគុណ $w \cdot 500$ ធំហួសហេតុធ្វើឱ្យ Sigmoid ចេញ $1.0$ គ្រប់ករណី។ ត្រូវដាក់ `StandardScaler()` និង `model` ចូលក្នុង `Pipeline` តែមួយ រួច `joblib.dump(pipeline, ...)`។

### កូដដំណោះស្រាយផ្នែក គ (Chapter 5 Capstone Lab Solutions)

```python
import tempfile
import time
from pathlib import Path
import duckdb
import numpy as np
import polars as pl
from sklearn.compose import ColumnTransformer
from sklearn.ensemble import HistGradientBoostingClassifier
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import roc_auc_score
from sklearn.model_selection import TimeSeriesSplit, cross_val_score
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import FunctionTransformer, OneHotEncoder, RobustScaler

# ប្រើអនុគមន៍ generate_bronze_data & build_silver_layer ពីផ្នែក ៣.១
with tempfile.TemporaryDirectory() as tmp:
    base = Path(tmp)
    b_tx, b_users = generate_bronze_data(base, n_rows=30_000)
    s_tx = base / "silver.parquet"
    g_tx = base / "gold_v2.parquet"
    build_silver_layer(b_tx, s_tx)

    # --- ដំណោះស្រាយលំហាត់ទី ១៖ បន្ថែម user_tx_count_so_far + TimeSeriesSplit CV ---
    gold_v2 = (
        pl.scan_parquet(s_tx)
        .join(pl.scan_parquet(b_users), on="user_id", how="left", validate="m:1")
        .sort(["user_id", "timestamp"])
        .with_columns([
            pl.int_range(pl.len()).over("user_id").cast(pl.Int32).alias("user_tx_count_so_far"),
            pl.col("amount").shift(1).rolling_mean(window_size=5, min_samples=1).over("user_id").alias("user_prev5_avg_amt"),
            (2.0 * np.pi * pl.col("timestamp").dt.hour() / 24.0).sin().cast(pl.Float32).alias("hour_sin"),
            (2.0 * np.pi * pl.col("timestamp").dt.hour() / 24.0).cos().cast(pl.Float32).alias("hour_cos"),
        ])
        .with_columns([
            (pl.col("amount") / (pl.col("user_prev5_avg_amt").fill_null(pl.col("amount")) + 1.0))
            .cast(pl.Float32)
            .alias("amt_to_user_hist_ratio"),
        ])
        .sort("timestamp")
        .collect()
    )
    gold_v2.write_parquet(g_tx)

    pdf = gold_v2.to_pandas()
    feat_cols = [
        "amount", "amt_to_user_hist_ratio", "user_tx_count_so_far",
        "device_score", "account_age_days", "hour_sin", "hour_cos", "category", "region",
    ]
    X_all, y_all = pdf[feat_cols], pdf["is_fraud"].to_numpy()

    preprocessor = ColumnTransformer([
        ("skew", Pipeline([("imp", SimpleImputer(strategy="median")), ("log", FunctionTransformer(np.log1p)), ("sc", RobustScaler())]), ["amount", "amt_to_user_hist_ratio"]),
        ("num", Pipeline([("imp", SimpleImputer(strategy="median", add_indicator=True)), ("sc", RobustScaler())]), ["device_score", "account_age_days", "user_tx_count_so_far"]),
        ("cyc", "passthrough", ["hour_sin", "hour_cos"]),
        ("cat", OneHotEncoder(handle_unknown="ignore", sparse_output=False), ["category", "region"]),
    ])

    lr_pipe = Pipeline([("prep", preprocessor), ("clf", LogisticRegression(max_iter=500, class_weight="balanced", random_state=42))])
    tscv = TimeSeriesSplit(n_splits=4)
    ts_scores = cross_val_score(lr_pipe, X_all, y_all, cv=tscv, scoring="roc_auc")

    print("=== Lab 1: 4-Fold TimeSeriesSplit CV (LogisticRegression) ===")
    print(f"Fold ROC-AUCs : {[round(s, 4) for s in ts_scores]} | Mean: {ts_scores.mean():.4f}\n")

    # --- ដំណោះស្រាយលំហាត់ទី ២៖ ប្រៀបធៀប LogisticRegression vs HistGradientBoosting ---
    split_i = int(len(pdf) * 0.80)
    X_tr, y_tr = X_all.iloc[:split_i], y_all[:split_i]
    X_te, y_te = X_all.iloc[split_i:], y_all[split_i:]

    hgb_pipe = Pipeline([
        ("prep", preprocessor),
        ("clf", HistGradientBoostingClassifier(max_depth=5, random_state=42)),
    ])

    print("=== Lab 2: Model Comparison on Future Test Set (20%) ===")
    for name, pipe in [("LogisticRegression", lr_pipe), ("HistGradientBoosting", hgb_pipe)]:
        t0 = time.perf_counter()
        pipe.fit(X_tr, y_tr)
        fit_ms = (time.perf_counter() - t0) * 1000
        auc = roc_auc_score(y_te, pipe.predict_proba(X_te)[:, 1])
        print(f"  {name:22} | Future Test ROC-AUC: {auc:.4f} | Fit Time: {fit_ms:6.1f} ms")

    # ប្រើ DuckDB វិភាគចំនួន Fraud តាម region ក្នុង Future Test Set
    future_test_pl = gold_v2.slice(split_i)
    region_fraud = duckdb.sql("""
        SELECT region, COUNT(*) AS total_tx, SUM(is_fraud) AS fraud_cases
        FROM future_test_pl
        GROUP BY region
        ORDER BY fraud_cases DESC
    """).pl()
    print("\n=== DuckDB Fraud Breakdown by Region (Future Test Set) ===")
    print(region_fraud)
```