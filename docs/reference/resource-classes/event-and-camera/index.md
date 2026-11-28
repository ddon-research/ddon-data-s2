---
icon: lucide/camera
---

# Event and camera

Cut scenes and their timing ([rScenario](../event-and-camera/rScenario.md), [rScheduler](../event-and-camera/rScheduler.md), [rEventParam](../event-and-camera/rEventParam.md)), and the camera data: camera lists, parameters and shakes. 7 classes ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rCameraList](rCameraList.md) | `.lcm` | reconstructed | A cut scene's camera cuts: position, target, rotation and field-of-view curves |
| [rCameraParamList](rCameraParamList.md) | `.cpl` | reconstructed | Camera parameter sets of an enemy, event or [stage](../../glossary.md#stage), with their camera list |
| [rCameraQuakeList](rCameraQuakeList.md) | `.cql` | reconstructed | The table of camera shakes |
| [rEventParam](rEventParam.md) | `.evp` | reconstructed | The list of cut-scene events, their scripts, fades and objects |
| [rLargeCameraParam](rLargeCameraParam.md) | `.lcp` | reconstructed | Camera ranges and groups for large enemies |
| [rScenario](rScenario.md) | `.sce` | reconstructed | A stage's scripted objects (doors, state machines) as [XFS](../../glossary.md#xfs) |
| [rScheduler](rScheduler.md) | `.sdl` | reconstructed | Key-frame timelines for cut scenes, stages, skies and fades |
