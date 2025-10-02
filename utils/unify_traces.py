import argparse
import json
import os

# Traces have format
# {
# "traceEvents": [
#  { "args": { ... }, "cat": "...", "id": ..., "name": "...", "ph": "...", "pid": ..., "tid": ..., "ts": ... },
#  ...
# ]
# }


def unify_traces(input_dir):
    unified_trace = {"traceEvents": []}

    input_files = []
    for root, _, files in os.walk(input_dir):
        for file in files:
            if file.endswith(".json"):
                input_files.append(os.path.join(root, file))

    for input_file in input_files:
        basename = os.path.basename(input_file)
        with open(input_file, "r") as f:
            trace_data = json.load(f)
            # Add a "source_file" argument to each event for traceability
            for event in trace_data.get("traceEvents", []):
                if "args" not in event:
                    event["args"] = {}
                event["args"]["source_file"] = basename
            # Extend the unified trace events
            unified_trace["traceEvents"].extend(
                trace_data.get("traceEvents", []))

    print(f"Unified {len(input_files)} traces in {input_dir}")

    return unified_trace


def main():
    parser = argparse.ArgumentParser(
        description="Unify multiple NCCLsee trace files into a single trace file."
    )
    parser.add_argument("--input-dir", help="Input trace files to unify", default=".")
    parser.add_argument("--output", help="Output unified trace file", default="unified_trace.json")
    args = parser.parse_args()

    trace = unify_traces(args.input_dir)

    print(f"Writing unified trace to {args.output}")

    with open(args.output, "w") as f:
        json.dump(trace, f, indent=2)

    print(f"Written unified trace to {args.output}")


if __name__ == "__main__":
    main()
