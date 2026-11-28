---
icon: lucide/image
---

# Texture and material

Textures ([rTexture](../texture-and-material/rTexture.md), the largest class on disk), render targets ([rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md)), the materials that bind textures and shaders to a model ([rMaterial](../texture-and-material/rMaterial.md)), and per-texture detail settings ([rTexDetailEdit](../texture-and-material/rTexDetailEdit.md)). 4 classes ([resource graph](../../glossary.md#resource-graph)); many other categories point to these.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rMaterial](rMaterial.md) | `.mrl` | Reconstructed | A model's materials, their states and textures |
| [rRenderTargetTexture](rRenderTargetTexture.md) | `.rtex` | Reconstructed | A texture the game renders into, sized from the screen |
| [rTexDetailEdit](rTexDetailEdit.md) | `.tde` | Reconstructed | Detail settings per texture path |
| [rTexture](rTexture.md) | `.tex` | Reconstructed | A texture in [MT](../../glossary.md#mt)'s own container, block-compressed pixels |

Purposes rest on member names unless the page says otherwise.
