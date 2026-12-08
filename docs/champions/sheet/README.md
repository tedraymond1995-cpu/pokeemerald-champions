# Tracker sheet data

The "Emerald Champions Tracker" Google Sheet (a copy of the Run & Bun master sheet's layout) imports
these files with `IMPORTDATA`, so the Trainer Lookup, Items and Dex tabs follow the game's data.

Regenerate them after changing trainers, items or encounters:

```
python3 tools/champions/live_trainers.py   # which trainers can be battled
python3 tools/champions/sheet_data.py      # encounter areas and dupe families
python3 tools/champions/trainer_data.py    # one row per trainer (natures worked out like the game does)
python3 tools/champions/item_data.py && python3 tools/champions/items_rows.py
```

The scripts write their intermediate JSON to `/home/claude/work/docs2/`; the TSV files here
are written by the step in `docs/design/decisions.md` (7 Dec 2026, tracker sheet).
The Encounters tab is written directly (it holds checkboxes and dupe formulas).
