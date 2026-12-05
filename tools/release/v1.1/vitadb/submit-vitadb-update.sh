#!/bin/bash
# Asks VitaDB to update its entry for the Vita port of Ghost in the Shell: First Assault to 1.1: an issue on
# github.com/Rinnegatamante/VitaDB-contributions ("[UPDATE] ..."), posted from your GitHub account. Run ../github/update.sh first.
# Usage, in WSL (Ubuntu), from this folder:   bash submit-vitadb-update.sh       (it shows the issue and asks first)
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
TAG=v1.1
gh auth status >/dev/null 2>&1 || { echo "not signed in to GitHub: run ../github/update.sh first"; exit 1; }
LOGIN=$(gh api user --jq .login)
gh release view "$TAG" --repo "$LOGIN/gitsfa-vita" >/dev/null 2>&1 \
  || { echo "github.com/$LOGIN/gitsfa-vita has no $TAG release yet: run ../github/update.sh first"; exit 1; }
TITLE="[UPDATE] Ghost in the Shell: First Assault 1.1"
if gh issue list --repo Rinnegatamante/VitaDB-contributions --author "$LOGIN" --state all --search "$TITLE in:title" --json title --jq '.[].title' 2>/dev/null | grep -qxF "$TITLE"; then
  echo "you already posted \"$TITLE\" on Rinnegatamante/VitaDB-contributions: nothing to do"; exit 0; fi
BODY=$(sed "s#OWNER#$LOGIN#g" "$HERE/issue.md")
printf '%s\n\n%s\n\n' "$TITLE" "$BODY"
read -r -p "Post this as a new issue on Rinnegatamante/VitaDB-contributions as $LOGIN? [y/N] " ok
[[ "$ok" == [yY] ]] || { echo "stopped, nothing was posted"; exit 0; }
gh issue create --repo Rinnegatamante/VitaDB-contributions --title "$TITLE" --body "$BODY"
