import pandas as pd
import os

# Paths
DATA_DIR = os.path.join(os.path.dirname(__file__), "..", "data")
INPUT_FILE = os.path.join(DATA_DIR, "voters.csv")
OUTPUT_FILE = os.path.join(DATA_DIR, "voters_clean.csv")

# 1. Load CSV
df = pd.read_csv(INPUT_FILE)

# 2. Standardize column names
df.columns = df.columns.str.strip().str.replace(" ", "_").str.lower()

# 3. Remove completely empty rows
df.dropna(how="all", inplace=True)

# 4. Fill missing numeric values with 0
numeric_cols = df.select_dtypes(include=['number']).columns
df[numeric_cols] = df[numeric_cols].fillna(0)

# 5. Strip spaces from string columns
str_cols = df.select_dtypes(include=['object']).columns
df[str_cols] = df[str_cols].apply(lambda x: x.str.strip())

# 6. Save cleaned CSV
df.to_csv(OUTPUT_FILE, index=False)

print(f"✅ Cleaned CSV saved to {OUTPUT_FILE}")
