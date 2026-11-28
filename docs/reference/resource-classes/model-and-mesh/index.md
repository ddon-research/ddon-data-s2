---
icon: lucide/shapes
---

# Model and mesh

The models the renderer draws (`rModel`), the game's assembly of a character or enemy from parts (`rDDOModelMontage`, `rDDOModelMontageEm`), the soft-body simulation of cloth and hair (`rDeformWeightMap`) and the wind sway of objects (`rSwingModel`). 5 classes (resource graph, 2026-11-28).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rDDOModelMontage](rDDOModelMontage.md) | `.dmt` | Partial: out of scope (32-bit montage offsets), would be whole | How equipment is assembled on a character model |
| [rDDOModelMontageEm](rDDOModelMontageEm.md) | `.dme` | Partial: out of scope (32-bit montage offsets), would be whole | Which parts and colours of an enemy model a montage shows |
| [rDeformWeightMap](rDeformWeightMap.md) | `.dwm` | Reconstructed | The soft-body simulation of a model's cloth or hair |
| [rModel](rModel.md) | `.mod` | Partial: out of scope (32-bit model offsets), would be whole | A 3D model: joints, parts, primitives, vertex and index buffers |
| [rSwingModel](rSwingModel.md) | `.swm` | Reconstructed | The wind sway of an object's model |

Purposes rest on member names unless the page says otherwise.
