---
icon: lucide/shapes
---

# Model and mesh

The models the renderer draws ([rModel](../model-and-mesh/rModel.md)), the game's assembly of a character or enemy from parts ([rDDOModelMontage](../model-and-mesh/rDDOModelMontage.md), [rDDOModelMontageEm](../model-and-mesh/rDDOModelMontageEm.md)), the soft-body simulation of cloth and hair ([rDeformWeightMap](../model-and-mesh/rDeformWeightMap.md)) and the wind sway of objects ([rSwingModel](../model-and-mesh/rSwingModel.md)). 5 classes ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rDDOModelMontage](rDDOModelMontage.md) | `.dmt` | Reconstructed | How equipment is assembled on a character model |
| [rDDOModelMontageEm](rDDOModelMontageEm.md) | `.dme` | Reconstructed | Which parts and colours of an enemy model a montage shows |
| [rDeformWeightMap](rDeformWeightMap.md) | `.dwm` | Reconstructed | The soft-body simulation of a model's cloth or hair |
| [rModel](rModel.md) | `.mod` | Reconstructed | A 3D model: joints, parts, primitives, vertex and index buffers |
| [rSwingModel](rSwingModel.md) | `.swm` | Reconstructed | The wind sway of an object's model |

Purposes rest on member names unless the page says otherwise.
