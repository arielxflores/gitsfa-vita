#!/bin/bash
# Publishes version 1.1 (build 139) of the Vita port of Ghost in the Shell: First Assault on your GitHub account:
#  1. github.com/<you>/gitsfa-vita gets the 1.1 source (gitsfa-vita-source.tar.gz: the source WITHOUT any game data) as one
#     commit "Version 1.1 (build 139)" made as your GitHub login with GitHub's no-reply address; the screenshots stay;
#  2. release v1.1, titled "1.1", with release-notes.md, GITSFA-Vita.vpk and GITSFA-Vita-DataBuilder-win64.zip (the same
#     file names as 1.0, so the README's "latest release" link gets them); v1.0 stays as it is;
#  3. then, after asking again: a comment on each issue (replies/N.md) and closing the fixed ones (replies/plan.txt);
#  4. it prints the Discord post (discord-post.txt with your link) for you to paste into the thread.
# Usage, in WSL (Ubuntu), from this folder:   bash update.sh
# It shows what it will do and asks first. Safe to run again: it skips what is already done.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO=gitsfa-vita; TAG=v1.1; TITLE="1.1"; BUILD=139
DEST="$HOME/$REPO"
VPK="$HERE/../GITSFA-Vita.vpk"
ZIP="$HERE/../GITSFA-Vita-DataBuilder-win64.zip"
SRC="$HERE/gitsfa-vita-source.tar.gz"
NOTES="$HERE/release-notes.md"
PLAN="$HERE/replies/plan.txt"
DISCORD="$HERE/../discord-post.txt"
for f in "$VPK" "$ZIP" "$SRC" "$NOTES" "$PLAN" "$DISCORD"; do [ -f "$f" ] || { echo "can't find $f"; exit 1; }; done

# nothing of the game may go out: the source archive is checked once more here
grep -q 'version \*\*1.1\*\*' <(tar xzOf "$SRC" gitsfa-vita/README.md) || { echo "the source archive is not the 1.1 one (README): stopping"; exit 1; }
bad=$(tar tzf "$SRC" | grep -iE '\.(g[a-z][a-z]|gab|dds|tga|nif|pkl|npy|sdf|ssf|wav|mp4|jpg|fsb|dat|suprx|vpk)$' || true)
[ -z "$bad" ] || { echo "the source archive holds files that must not be published:"; echo "$bad" | head; exit 1; }
[ "$(head -c2 "$VPK")" = PK ] || { echo "$VPK is not a VPK: stopping"; exit 1; }

ver_ok() { local v; v=$(gh --version 2>/dev/null | head -1 | grep -o '[0-9]*\.[0-9]*' | head -1) || return 1
  [ -n "$v" ] && [ "${v%%.*}" -ge 2 ] && { [ "${v%%.*}" -gt 2 ] || [ "${v#*.}" -ge 40 ]; }; }
if ! command -v git >/dev/null; then sudo apt update && sudo apt install -y git; fi
if ! ver_ok; then
  echo "== installing the GitHub CLI (gh) from cli.github.com"
  sudo mkdir -p -m 755 /etc/apt/keyrings
  wget -qO- https://cli.github.com/packages/githubcli-archive-keyring.gpg | sudo tee /etc/apt/keyrings/githubcli-archive-keyring.gpg >/dev/null
  sudo chmod go+r /etc/apt/keyrings/githubcli-archive-keyring.gpg
  echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/githubcli-archive-keyring.gpg] https://cli.github.com/packages stable main" \
    | sudo tee /etc/apt/sources.list.d/github-cli.list >/dev/null
  sudo apt update && sudo apt install -y gh
fi
if ! gh auth status >/dev/null 2>&1; then
  echo "== sign in to GitHub: copy the code it shows, open the link in your browser and paste it there"
  gh auth login --hostname github.com --git-protocol https --web
fi
gh auth setup-git
LOGIN=$(gh api user --jq .login); ID=$(gh api user --jq .id)
echo "== GitHub account: $LOGIN"
gh repo view "$LOGIN/$REPO" >/dev/null 2>&1 || { echo "github.com/$LOGIN/$REPO does not exist (is this the account you published 1.0 with?): stopping"; exit 1; }

HAVE_REL=no; gh release view "$TAG" --repo "$LOGIN/$REPO" >/dev/null 2>&1 && HAVE_REL=yes
if [ -d "$DEST/.git" ]; then
  git -C "$DEST" remote get-url origin | grep -q "github.com/$LOGIN/$REPO" || { echo "$DEST does not push to github.com/$LOGIN/$REPO: stopping"; exit 1; }
  [ -z "$(git -C "$DEST" status --porcelain)" ] || { echo "$DEST has changes of its own: stopping (nothing was changed)"; exit 1; }
  git -C "$DEST" pull -q --ff-only origin main
elif [ -e "$DEST" ]; then echo "$DEST exists but is not a copy of the repository: move it away, then run this again"; exit 1
else echo "== getting a copy of github.com/$LOGIN/$REPO into $DEST"; gh repo clone "$LOGIN/$REPO" "$DEST" -- -q; fi
cd "$DEST"
git config user.name "$LOGIN"; git config user.email "$ID+$LOGIN@users.noreply.github.com"

echo
echo "This will:"
echo "  - put the 1.1 source ($(tar tzf "$SRC" | grep -vc '/$') files, no game data) into github.com/$LOGIN/$REPO as one commit by $LOGIN"
echo "    (GitHub's no-reply address: your e-mail address is not put into it), only if something changed"
if [ "$HAVE_REL" = yes ]; then echo "  - (release $TAG is there already: left as it is)"
else
echo "  - publish release $TAG (\"$TITLE\", marked as the latest) with:"
echo "      GITSFA-Vita.vpk                      $(du -h "$VPK" | cut -f1)"
echo "      GITSFA-Vita-DataBuilder-win64.zip    $(du -h "$ZIP" | cut -f1)"
fi
echo "  (the issue comments come after this, with their own question)"
read -r -p "Go ahead? [y/N] " ok
[[ "$ok" == [yY] ]] || { echo "stopped, nothing was published"; exit 0; }

STAGE=$(mktemp -d)   # (the unpacked copy stays in /tmp, which WSL clears)
tar xzf "$SRC" -C "$STAGE" --strip-components=1
# files of the repository that the 1.1 source no longer has (none expected; the screenshots stay): removed in the commit
gone=$(git ls-files | grep -v '^docs/screenshots/' | while read -r f; do [ -e "$STAGE/$f" ] || echo "$f"; done)
[ -z "$gone" ] || { echo "== no longer in the source (removed in the commit; they stay in the history):"; echo "$gone" | sed 's/^/   /'
  echo "$gone" | while read -r f; do git rm -q -- "$f"; done; }
cp -a "$STAGE/." "$DEST/"
git add -A
if [ -n "$(git status --porcelain)" ]; then
  echo "== $(git status --porcelain | wc -l) files changed"
  git commit -q -m "Version 1.1 (build 139)

Fixes for the players' reports after 1.0 (GitHub issues and the Discord thread) and new options: picking up any gun,
gyro aim and flick stick, button mapping, the player's name, driving your own Tachikoma, anti-aliasing off. The data
builder also takes the August 2017 build of the game. docs/WIKI_NOTES.md has the details, build by build (b124-b139).

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_016bkSsSuU3stc4E7jeciNFC"
  git push -q origin main
  echo "== pushed"
else echo "== the repository already holds the 1.1 source"; fi

if [ "$HAVE_REL" = no ]; then
  echo "== publishing release $TAG"
  gh release create "$TAG" "$VPK" "$ZIP" --repo "$LOGIN/$REPO" --target main --title "$TITLE" --notes-file "$NOTES" --latest
fi
gh release view "$TAG" --repo "$LOGIN/$REPO" --json tagName,name,assets --jq '"release " + .tagName + " (\"" + .name + "\"): " + ([.assets[].name] | join(", "))'

# ---- the issues: a comment on each (replies/N.md), then the fixed ones closed (replies/plan.txt)
echo
todo=()
while read -r n what; do
  [[ "$n" =~ ^[0-9]+$ ]] || continue
  f="$HERE/replies/$n.md"; [ -f "$f" ] || { echo "can't find $f: stopping"; exit 1; }
  state=$(gh issue view "$n" --repo "$LOGIN/$REPO" --json state --jq .state 2>/dev/null </dev/null || echo MISSING)
  [ "$state" = MISSING ] && { echo "   #$n: not found, skipped"; continue; }
  first=$(head -1 "$f" | cut -c1-60)
  posted=no; gh issue view "$n" --repo "$LOGIN/$REPO" --json comments --jq '.comments[].body' 2>/dev/null </dev/null | grep -qF "$first" && posted=yes
  close=no; [ "$what" = close ] && [ "$state" = OPEN ] && close=yes
  [ "$posted" = yes ] && [ "$close" = no ] && continue
  todo+=("$n $posted $close")
  echo "---- #$n ($(gh issue view "$n" --repo "$LOGIN/$REPO" --json title --jq .title </dev/null)), $([ "$posted" = yes ] && echo "comment already posted" || echo "comment:")$([ "$close" = yes ] && echo " + close it")"
  [ "$posted" = yes ] || sed 's/^/   /' "$f"
done < "$PLAN"
if [ ${#todo[@]} -eq 0 ]; then echo "== the issue comments are all posted"
else
  echo
  read -r -p "Post these comments as $LOGIN and close the issues marked \"close it\"? [y/N] " ok
  if [[ "$ok" == [yY] ]]; then
    for t in "${todo[@]}"; do read -r n posted close <<<"$t"
      [ "$posted" = yes ] || gh issue comment "$n" --repo "$LOGIN/$REPO" --body-file "$HERE/replies/$n.md" >/dev/null
      [ "$close" = yes ] && gh issue close "$n" --repo "$LOGIN/$REPO" --reason completed >/dev/null
      echo "   #$n done"
    done
  else echo "== no comments posted (run this again to post them)"; fi
fi

echo
echo "== the Discord post (copy it into the thread yourself):"
echo "------------------------------------------------------------"
sed "s#OWNER#$LOGIN#g" "$DISCORD"
echo "------------------------------------------------------------"
echo "== done: https://github.com/$LOGIN/$REPO/releases/tag/$TAG"
echo "Next, for VitaDB:  cd ../vitadb && bash submit-vitadb-update.sh"
