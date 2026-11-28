---
icon: lucide/map
---

# Stage and map

The files that describe the world's places: stages and areas, how they connect (`rStageAdjoinList`, `rStageConnect`, `rStageJoint`), what each holds (`rStageInfo`, `rLayout`, `rZone`), the field and map screens' data (`rFieldMapData`, `rMapSpotData`), navigation (`rNavigationMesh`), start and warp points, occluders, and the sky, grass and weather of a stage. 42 classes (resource graph, 2026-11-28); stage classes reference each other more than any other category does, and reach sound, effects, textures and collision.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
