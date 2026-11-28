---
icon: lucide/camera
---

# Event and camera

Cut scenes and their timing (`rScenario`, `rScheduler`, `rEventParam`), and the camera data: camera lists, parameters and shakes. 7 classes (resource graph, 2026-11-28).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rCameraList](rCameraList.md) | `.lcm` | partial | A cut scene's camera cuts: position, target, rotation and field-of-view curves |
| [rCameraParamList](rCameraParamList.md) | `.cpl` | partial | Camera parameter sets of an enemy, event or stage, with their camera list |
| [rCameraQuakeList](rCameraQuakeList.md) | `.cql` | partial | The table of camera shakes |
| [rEventParam](rEventParam.md) | `.evp` | reconstructed | The list of cut-scene events, their scripts, fades and objects |
| [rLargeCameraParam](rLargeCameraParam.md) | `.lcp` | reconstructed | Camera ranges and groups for large enemies |
| [rScenario](rScenario.md) | `.sce` | partial | A stage's scripted objects (doors, state machines) as XFS |
| [rScheduler](rScheduler.md) | `.sdl` | partial | Key-frame timelines for cut scenes, stages, skies and fades |
