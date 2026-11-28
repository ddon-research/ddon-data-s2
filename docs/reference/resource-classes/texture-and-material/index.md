---
icon: lucide/image
---

# Texture and material

Textures (`rTexture`, the largest class on disk), render targets (`rRenderTargetTexture`), the materials that bind textures and shaders to a model (`rMaterial`), and per-texture detail settings (`rTexDetailEdit`). 4 classes (resource graph, 2026-11-28); many other categories point to these.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rMaterial](rMaterial.md) | `.mrl` | Partial: out of scope (32-bit material records), would be whole | A model's materials, their states and textures |
| [rRenderTargetTexture](rRenderTargetTexture.md) | `.rtex` | Reconstructed | A texture the game renders into, sized from the screen |
| [rTexDetailEdit](rTexDetailEdit.md) | `.tde` | Partial: out of scope (32-bit XFS), would be whole | Detail settings per texture path |
| [rTexture](rTexture.md) | `.tex` | Partial: out of scope (32-bit texture offsets), would be whole | A texture in MT's own container, block-compressed pixels |

Purposes rest on member names unless the page says otherwise.
