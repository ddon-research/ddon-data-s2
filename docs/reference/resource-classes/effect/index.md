---
icon: lucide/sparkles
---

# Effect

Visual effects and what triggers them: effect lists and their providers, 2D effects, strips and animations, the enemies' effect tables, light influence, weather effects, grass wind, and pad vibration ([rVibration](../effect/rVibration.md)). 11 classes ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rEffect2D](rEffect2D.md) | `.e2d` | reconstructed | A screen-space effect drawn to render targets, with its resources |
| [rEffectAnim](rEffectAnim.md) | `.ean` | reconstructed | A texture animation that effects play on their particles |
| [rEffectList](rEffectList.md) | `.efl` | reconstructed | One visual effect: units, generators and the resources they need |
| [rEffectProvider](rEffectProvider.md) | `.epv` | reconstructed | The effects a model can show, and the motions and events that trigger them |
| [rEffectStrip](rEffectStrip.md) | `.efs` | reconstructed | A strip (ribbon) effect's geometry |
| [rEmEffectTable](rEmEffectTable.md) | `.eef` | reconstructed | The effects attached to an enemy's bones |
| [rGrassWind](rGrassWind.md) | `.grw` | reconstructed | A wind effect on grass |
| [rVfxLightInfluence](rVfxLightInfluence.md) | `.eli` | reconstructed | How much the scene's light influences effects |
| [rVibration](rVibration.md) | `.vib` | reconstructed | Controller vibration patterns |
| [rWeatherEffectParam](rWeatherEffectParam.md) | `.wep` | reconstructed | Effect corrections for one weather state |
| [rWeatherParamEfcInfo](rWeatherParamEfcInfo.md) | `.wte` | reconstructed | A [stage](../../glossary.md#stage)'s weather effects per weather id |
