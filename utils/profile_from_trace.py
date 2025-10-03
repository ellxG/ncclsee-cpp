import argparse
import json
import os
import pandas as pd

# Traces have format
# {
# "traceEvents": [
#  { "args": { ... }, "cat": "...", "id": ..., "name": "...", "ph": "...", "pid": ..., "tid": ..., "ts": ... },
#  ...
# ]
# }

# Profiles have format
# CommRanks,CommNodes,CommHash,CommName,Operation,Count,Datatype,#Calls,Seconds


TRACE_TO_PROFILE_FIELDS = {
    # In args/
    "nRanks": "CommRanks",
    "nNodes": "CommNodes",
    "commHash": "CommHash",
    "commName": "CommName",
    "count": "Count",
    "datatype": "Datatype",
    "runtime_us": "Seconds",
    # General
    "name": "Operation",
}

RELEVANT_EVENTS = [
    "COLL",
    "P2P"
]


def profile_from_trace(trace_file):
    with open(trace_file, "r") as f:
        trace_data = json.load(f)

    events = trace_data.get("traceEvents", [])
    if not events:
        print(f"No trace events found in {trace_file}")
        return None

    # Extract relevant fields from trace events
    records = [event for event in events if event.get(
        "cat") in RELEVANT_EVENTS]
    # Get the "b" phase
    records = [event for event in records if event.get("ph").upper() == "B"]
    if not records:
        print(f"No relevant trace events found in {trace_file}")
        return None

    keys = ["CommRanks", "CommNodes", "CommHash", "CommName",
            "Operation", "Count", "Datatype"]
    values = ["#Calls", "Seconds"]

    rows = []
    for record in records:
        args = record.get("args", {})
        row = {key: "" for key in keys}
        row["#Calls"] = 0
        row["Seconds"] = 0.0
        # Map trace fields to profile fields
        for trace_key, profile_key in TRACE_TO_PROFILE_FIELDS.items():
            if profile_key in row:
                if trace_key == "name":
                    row[profile_key] = record.get(trace_key, "")
                else:
                    row[profile_key] = args.get(trace_key, "")
        # Convert runtime to seconds
        row["#Calls"] = 1
        row["Seconds"] = args.get("runtime_us", 0) / 1e6  # Convert us to s
        rows.append(row)

    df = pd.DataFrame(rows)

    # Group by all columns except Seconds and #Calls
    groupby_cols = keys
    df = df.groupby(groupby_cols, as_index=False).agg(
        {"#Calls": "sum", "Seconds": "sum"})

    print(f"Generated profile with {len(df)} entries from {len(records)} events from {trace_file}")

    return df


def find_trace_files(input_dir):
    # Explore input_dir recursively (keep full paths)
    files = [os.path.join(root, file) for root, _, files in os.walk(
        input_dir) for file in files if file.endswith(".json")]
    return files


def main():
    parser = argparse.ArgumentParser(
        description="Generate a profile from a NCCLsee trace file."
    )
    parser.add_argument(
        "--input-dir", help="Input trace files to unify", default=".")
    # Output dir is the same as input dir by default
    parser.add_argument(
        "--output-dir", help="Output directory for profiles", default=None)
    args = parser.parse_args()

    # Mimic the folder structure of input_dir in output_dir
    if args.output_dir is None:
        args.output_dir = args.input_dir

    trace_files = find_trace_files(args.input_dir)
    # Profile files are same as trace files but with .csv extension
    profile_files = [str.replace(
        args.input_dir, args.output_dir).replace(".json", ".csv") for str in trace_files]

    print(f"Found {len(trace_files)} trace files in {args.input_dir}")

    for trace_file, profile_file in zip(trace_files, profile_files):
        print(f"Converting {trace_file} -> {profile_file}")
        profile = profile_from_trace(trace_file)
        if profile is not None:
            profile_dir = os.path.dirname(profile_file)
            os.makedirs(profile_dir, exist_ok=True)
            profile.to_csv(profile_file, index=False)
            print(f"Written profile to {profile_file}")
        else:
            print(f"Skipping {trace_file}, no profile generated")
        print()


if __name__ == "__main__":
    main()
