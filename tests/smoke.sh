#!/usr/bin/env bash
# Tests de fumée du mini-shell : ce script s'exécute après "make".
set -euo pipefail
cd "$(dirname "$0")/.."
test -x ./fsh || { echo "Exécutable ./fsh absent : lancer make" >&2; exit 1; }

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

run_case() {
  local label="$1"
  local commands="$2"
  local expected="$3"

  printf '%s\nexit\n' "$commands" | ./fsh >"$tmp/out" 2>"$tmp/err" || {
    echo "ECHEC [$label] : retour non nul" >&2
    cat "$tmp/err" >&2
    return 1
  }
  if [[ -n "$expected" ]] && ! grep -Fq -- "$expected" "$tmp/out"; then
    echo "ECHEC [$label] : sortie attendue introuvable : $expected" >&2
    echo "--- stdout ---" >&2; cat "$tmp/out" >&2
    echo "--- stderr ---" >&2; cat "$tmp/err" >&2
    return 1
  fi
  echo "OK: $label"
}

run_case "commande externe" "echo fsh-ok" "fsh-ok"
run_case "pipeline" "echo test | wc -c" "5"
run_case "ligne vide / espaces" $'   \necho still-running' "still-running"
run_case "redirection sortie accolée" "echo fsh-file >|$tmp/result.txt" ""
test "$(cat "$tmp/result.txt")" = "fsh-file" || {
  echo "ECHEC [redirection sortie accolée] : contenu du fichier" >&2; exit 1;
}
run_case "redirection entree accolée" "cat <$tmp/result.txt" "fsh-file"
run_case "redirection sortie séparée" "echo another >| $tmp/separate.txt" ""
test "$(cat "$tmp/separate.txt")" = "another" || {
  echo "ECHEC [redirection sortie séparée] : contenu du fichier" >&2; exit 1;
}

echo "Tests de fumée terminés."
