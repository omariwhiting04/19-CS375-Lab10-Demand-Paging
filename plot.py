import pandas as pd
import matplotlib.pyplot as plt

# Load CSV log
df = pd.read_csv("vm_log.csv")

# Make sure timestamp is numeric
df["timestamp_ms"] = pd.to_numeric(df["timestamp_ms"], errors="coerce")

# Drop any rows with invalid timestamps
df = df.dropna(subset=["timestamp_ms"])

# Convert to relative time (seconds)
t0 = df["timestamp_ms"].min()
df["time_s"] = (df["timestamp_ms"] - t0) / 1000.0

# Split by event type
page_faults = df[df["event"] == "PAGE_FAULT"]
tlb_hits = df[df["event"] == "TLB_HIT"]
tlb_misses = df[df["event"] == "TLB_MISS"]

# Plot
plt.figure(figsize=(10, 6))
plt.scatter(page_faults["time_s"], [1]*len(page_faults), label="Page Faults", marker="x", color="red")
plt.scatter(tlb_hits["time_s"], [2]*len(tlb_hits), label="TLB Hits", marker="o", color="green")
plt.scatter(tlb_misses["time_s"], [3]*len(tlb_misses), label="TLB Misses", marker="s", color="blue")

plt.yticks([1, 2, 3], ["Page Faults", "TLB Hits", "TLB Misses"])
plt.xlabel("Time (s)")
plt.ylabel("Event Type")
plt.title("Virtual Memory Access Timeline")
plt.legend()
plt.tight_layout()
plt.savefig("vm_timeline.png")

print(" Graph saved as vm_timeline.png")
