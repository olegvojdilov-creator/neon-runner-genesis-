# Game resources

This is the source-asset area for SGDK ResComp. Keep indexed-color PNG sprite sheets, tiles, backgrounds, map sources and Mega Drive audio here, grouped by type.

A `resources.res` manifest will be added together with the first real asset set. Do not add a manifest that references files that do not exist. SGDK compiles declared resources and generates C headers/object data as part of the build; generated output is not edited by hand.

Asset rules:
- PNGs must use indexed colors and respect Mega Drive tile/palette constraints.
- Sprite sheets must use fixed-size, tile-aligned frames with documented animation rows.
- Keep original editable artwork/source files; do not treat generated C arrays as the master artwork.
- Audio must be prepared for Mega Drive playback (for example XGM/VGM formats supported by the toolchain), not arbitrary desktop audio files.
