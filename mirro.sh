#!/bin/bash
# Usage: ./mirror_to_bonus.sh <commit-hash>
git show "$1" \
  | sed 's|a/src/|a/bonus-src/|g; s|b/src/|b/bonus-src/|g' \
  | git apply
