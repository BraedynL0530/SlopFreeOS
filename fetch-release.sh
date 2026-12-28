#/usr/bin/env bash
# use chmod to make it executable
set -euo pipefail

OWNER="BraedynL0530"
REPO="SlopFreeOS"
ASSET="update.tar.gz"
URL="https://github.com/${OWNER}/${REPO}/releases/latest/download/${ASSET}"

while IFS= read -r line; do
  if [[ "$line" == *"FETCH_RELEASE"* ]]; then
    curl -fsSL "$URL" -o "/tmp/${ASSET}"
    echo "Downloaded ${ASSET} to /tmp/${ASSET}"
  fi
done