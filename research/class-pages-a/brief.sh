#!/usr/bin/env bash
# Prints the compact evidence (census fields, samples, edges) and the bodies for the named classes.
set -euo pipefail
dir=D:/ddon-data-s2-wt/classes-a/research/class-pages-a
python -X utf8 -I "$dir/facts.py" full "$@" \
  | rg -v '^   (root|class|in_scope_t649|arc_entries_with_loose_twin|complete_proven|complete_with_promoted|status_from|disk_head|first_walls) :' \
  | rg -v 'FILE IN  rArchive \[archive and container\] contains path 0 dti 0|FILE IN  rLanguageResIDConverter|FILE IN  rArchiveListArray' \
  | cut -c1-260
python -X utf8 -I "$dir/bodies.py" "$@" \
  | rg -v 'MyDTI|newInstance|getDTI\(|~|createProperty|BODY getExt|return "|^    \}$|MtDataReader r\(|MtDataWriter w\(' \
  | cut -c1-170
