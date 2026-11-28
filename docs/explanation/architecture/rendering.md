# About rendering and 3D graphics

How the client turns its units into a frame: units record draw commands into `cDraw`, the render system sorts and submits them on its own thread through the `nDraw` layer, and models, materials, shaders, textures and effects supply what is drawn. For readers who know [units](game-logic.md#units-and-move-lines) and the [frame order](main-loop.md#the-order-of-a-frame).

!!! warning "Partial"
    The classes, the draw command records and the render thread's members are DWARF declarations. Of the rendering code's methods with code in the reconstruction bundle of 2026-11-28 (the render, draw, shader, scene, model, texture, material, light, shadow, sky, grass, effect and particle files), 2,010 of 3,447 have bodies. The submission path is described from structure; the sequence below is *inferred* from the declarations and the frame's phase names.

## The layers

| Layer | Classes | Where |
| --- | --- | --- |
| Render system | `sRender : cSystem`, `sRenderExt : sRender` | `XFramework/sRender.h` |
| Draw commands | `cDraw : MtObject` with `TAG`, `CMD` and state records | `XFramework/cDraw.h` |
| Device layer | the `nDraw` namespace: `Buffer`, `VertexBuffer`, `IndexBuffer`, `Texture`, `Shader`, `InputLayout`, `BlendState`, `RasterizerState`, `DepthStencilState`, `SamplerState`, `CommandCache`, `Query`, `Scene`, and the materials `MaterialStd`, `MaterialStdEst`, `MaterialStdDM`, `MaterialStdPN`, `MaterialSSS`, `MaterialNull` | 23 `nDraw*` compile units in `XFramework/` |
| Shaders | `sShader2`, `rShader2`, `rShaderPackage`, `rShaderCache` | `XFramework/` |
| Scene | `sScene`, `sSceneExt`, `sShadow`, `sOccluder`, `sOccluderEx`, `sEnvMapManager`, `sLightExt` | `XFramework/`, `DD_ONLINE/prog/` |
| Drawn units | `uModel`, `uBaseModel`, `uLight`, `uShadow`, `uFilter`, `uFog`, `uSky`, `uCloud`, `uWater`, `uGrass`, `uEnvMap`, `uMirror`, `uScreenSpace` | `XFramework/` |
| Resources | `rModel`, `rTexture`, `rMaterial`, `rRenderTargetTexture`, `rSceneTexture`, `rSky`, `rGrass`, `rOccluder`, `rVertices` | `XFramework/` |
| Effects | `sEffect`, `uEffect`, `uBaseEffect`, `cEffect`, `cParticleManager`, 19 `cParticleGenerator*` units (billboard, trail, polyline, lens flare, light shaft, model and others), `rEffectList`, `rEffectAnim`, `rEffectStrip`, `rEffect2D`, `sGpuParticle` | `XFramework/` |
| Primitives | `sPrimitive`, `cPrim`, `cPrimBuffer`, `nPrim` | `XFramework/` |

The question the picture answers: how do the layers reach each other? An arrow is a member or a declared parameter, named on it; the dashed one is *inferred*. Below the layers, a `cDraw::TAG` as bits and fields.

![The layers as boxes: drawn units, effects and primitives at the top; drawn units record into the draw commands (cDraw) through cUnit::draw(cDraw*) and reach the resources through uModel::setModel(rModel*); the render system holds the draw commands (mDraw, mpDrawTags[2]) and, dashed, submits to the device layer, the nDraw namespace; the resources reach the device layer through rTexture::mpTexture, an nDraw::Texture pointer; scene and shaders beside. Below, cDraw::TAG: cmdpri at 0x0 with pri in bits 0 to 26 and pass in 27 to 31, padding at 0x4, and pcmd at 0x8 pointing to a cDraw::CMD.](../../diagrams/architecture-render-layers.svg)

## Draw commands

A unit draws by recording, not by calling the device: `cUnit::draw(cDraw*)` is its draw step ([Game logic](game-logic.md#units-and-move-lines)). A `cDraw::TAG` is a sort key, a 27-bit priority and a 5-bit pass packed into `cmdpri`, with a pointer to its command (`pcmd`). The state records beside it carry up to four vertex buffers with their strides and offsets and an index buffer, up to four scissor rectangles, and a blend factor with the stencil reference. `cUnit` exposes how many command-cache slots it uses (`getUseCommandCacheNum`, `getUseMaxCommandCacheNum`) and whether it can draw from a cached buffer (`isPossibleDrawFromDrawBuffer`).

## The render thread

`sRender` has its own thread (`mThreadHandle`, `mThreadID`) and two semaphores (`mRenderEvent`, `mSyncEvent`), flags for parallel transfer and parallel rendering (`mParallelTrans`, `mParallelRendering`), the device, device context and core from `nDraw` (`mpDevice`, `mpDeviceContext`, `mpCore`), the screen and display sizes, the gamma, and per-frame switches for 20 filters and 2 fogs (`mIsDrawFilterArray[20]`, `mIsDrawFogArray[2]`). `sRender::ParallelExecuteContext` pairs a thread with a `RenderContext` (an `nDraw::DeviceContext` with its command and resource buffers) and a slice of the tag array (`mpTag`, `mTagNum`): the tags are split across threads, each recording its own command buffer *(inferred from the members; the bodies are not examined here)*.

The question the diagram answers: how does a frame's drawing cross from the main thread to the render thread? Arrows are calls or signals, in the frame's order.

```mermaid
--8<-- "diagrams/architecture-render-thread.mmd"
```

Legend: each named box is a thread, and the participants in it run on that thread.

## What is drawn

- **Models.** A `uModel` draws an `rModel` with its `rMaterial`s; materials pick an `nDraw` material kind and shaders from `rShader2` packages. Textures are `rTexture`; render targets `rRenderTargetTexture`.
- **The world.** Sky, clouds, fog, water, grass and weather are units of their own (`uSky`, `uCloud`, `uFog`, `uWater`, `uGrass`, `uWeather`), each with its resource (`rSky`, `rGrass`, `rGrassWind`, `rCloud`).
- **Lighting and shadow.** `uLight`, `uShadow`, `uProjectionShadow`, `uReflectiveShadowMap`, `cLightVolume`, `sShadow`.
- **Post effects.** `uFilter` and the filter flags of `sRender`.
- **Effects.** Particle generators spawn from `rEffectList` data; GPU particles have their own system (`sGpuParticle`), begun at 360 and ended at 560.

The PC client's `rTexture`, `rModel` and `rMaterial` files hold 32-bit offsets and are translated for the PS4 code ([PS4 and PC layouts](../resources/ps4-and-pc.md)).
