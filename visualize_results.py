# visualize_results.py
import os
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

inpath = os.path.join("output", "analysis_results.csv")
if not os.path.exists(inpath):
    raise FileNotFoundError(f"{inpath} not found. Run the C++ analyzer first.")

df = pd.read_csv(inpath)

# Basic cleaning
df = df.dropna(subset=["State", "TotalVotes"])
df["TotalVotes"] = pd.to_numeric(df["TotalVotes"], errors="coerce").fillna(0).astype(int)
df["MarginPercent"] = pd.to_numeric(df["MarginPercent"], errors="coerce").fillna(100.0)

# Mark swing states (margin < 5%)
df["IsSwing"] = df["MarginPercent"] < 5.0

# Sort by total votes for plotting
df_sorted = df.sort_values("TotalVotes", ascending=False).reset_index(drop=True)

# Plot: Total votes by state, swing states highlighted in orange
plt.figure(figsize=(14, 7))
colors = ["orange" if is_swing else "skyblue" for is_swing in df_sorted["IsSwing"]]
plt.bar(df_sorted["State"], df_sorted["TotalVotes"], color=colors, edgecolor="black")
plt.xticks(rotation=90, fontsize=9)
plt.ylabel("Total Votes")
plt.title("Total Votes by State — Swing States Highlighted (margin < 5%)")
plt.tight_layout()

# Legend
legend_elems = [Patch(facecolor="orange", edgecolor="black", label="Swing State (< 5% margin)"),
                Patch(facecolor="skyblue", edgecolor="black", label="Non-swing State")]
plt.legend(handles=legend_elems, loc="upper right")

out_img = os.path.join("output", "election_results_by_state.png")
plt.savefig(out_img, dpi=300)
print("Saved", out_img)
plt.show()

# Optional: Print list of swing states with margins
swing_df = df[df["IsSwing"]].sort_values("MarginPercent")
if not swing_df.empty:
    print("\nDetected swing states (margin < 5%):")
    for _, r in swing_df.iterrows():
        print(f"{r['State']}: top={r['TopParty']} ({int(r['TopPartyVotes'])}), "
              f"runner={r['RunnerUpParty']} ({int(r['RunnerUpVotes'])}), margin={r['MarginPercent']:.2f}%")
else:
    print("\nNo swing states found with margin < 5%.")