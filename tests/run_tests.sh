#!/bin/sh
set -e
make clean >/dev/null 2>&1 || true
make >/dev/null

OUTDIR=tests/outputs
mkdir -p "$OUTDIR"

for f in tests/inputs/*.in; do
  base=$(basename "$f" .in)
  echo "Running $base..."
  ./graph_analyzer < "$f" > "$OUTDIR/$base.out"
  echo "  -> wrote $OUTDIR/$base.out"
done

echo "All tests completed."

