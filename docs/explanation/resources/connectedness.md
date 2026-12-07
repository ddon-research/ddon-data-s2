# About how the resources connect

Which kinds of resource load which others, and what a map is drawn from. This page groups the 291 resource classes into 13 categories and shows the links between the categories, then follows one [stage](../../reference/glossary.md#stage) file down to its textures. For readers who know the [resource lifecycle](lifecycle.md); the categories are the ones the [resource classes](../../reference/resource-classes/index.md) are filed under.

!!! warning "Partial"
    A link is counted only where something shows it: a [DWARF](../../reference/glossary.md#dwarf) member whose type names a resource class, a `create` call in a reconstructed body, a load the reconstruction's [harness](../../reference/glossary.md#harness) ran over the PC files, or a path or type id found in the files' bytes. A class whose load is a [stub](../../reference/glossary.md#stub) (its body not recovered) contributes only through its members, its files and the harness, so a link that runs through unreconstructed code can be missing. The counts are the reconstruction's graph of the resource classes: its links from DWARF and its links found in the files.

## What a link is

A link goes from one class to another when the first holds or loads the second. The evidence comes in three strengths, and the diagram draws each in its own line style:

- **Code:** a DWARF data member of the class or one of its nested classes, typed as a resource (`rStageInfo::mprModel : rScheduler*`), or a `create(rX::DTI, …)` call in a reconstructed body (`rModel::initMaterial` creates `rMaterial::DTI`).
- **Harness:** a load the reconstruction's harness saw a class request while it ran the PS4 load over the PC files. It shows that the reconstructed code reaches the class, transitively (a stage's own loads count for the stage), and is never evidence about the PS4 code by itself.
- **Files:** a game path or a 32-bit type id inside a file's bytes that names only one class. A type id alone counts from 3 hits, since chance matches are expected about twice over the whole sample.

Two classes that link count once per pair, however many members or calls join them; a category's weight toward another is the number of such class pairs.

## The categories and their links

The diagram shows which categories of resource load which others, and how strongly. Each box is a category with its class count and the links inside it; an arrow points from the category that holds or loads to the one it loads, and its number and width are the class links between them. Only pairs with 3 or more links are drawn; the line style is the strongest evidence among them, as the legend says.

![The 13 resource categories as boxes: stage and map in the centre with arrows to sound (20 links), effect (10), texture and material (8), event and camera (7), collision and physics (4) and model and mesh (3); effect to texture and material (9) and to model and mesh (3); event and camera to effect, model and texture by harness loads only; GUI and text to sound and to texture; game data tables to model, sound, animation and collision by file bytes only; AI and FSM and game data (other) with no link of 3 or more; archive and container as a box of its own; a legend for the box and the three line styles.](../../diagrams/resources-category-graph.svg)

What the graph shows:

- **Stage and map is the hub.** A stage's files reach six other categories, and 26 of its own classes link to each other (`rWeatherStageInfo` → `rStarCatalog`, `rStageInfo` → `rZone`). Its link to sound is the heaviest (20), mostly through loads the harness ran: `rWeatherParamInfoTbl::loadData` and `rStageInfo`'s sound members request `rSoundRequest` and its banks.
- **Media sits below.** Effect, texture and material, model and mesh, and sound are reached from above and reach little themselves, except within: sound links 19 of its classes to each other (requests, banks, sources, streams), effect 12.
- **Tables point at media by file bytes alone.** None of the 110 roots of the game data tables category shows a code or harness link to another category (the category is not the `rTbl2` family, whose 160 classes cross categories: [Game data tables](../../reference/resource-classes/game-data-tables/index.md) says what each count covers), but some of their files name model, sound, motion and collision classes by type id (`rCharacterEditModelPalette` files carry `rModel`'s id). The tables are data for game code that loads those resources itself *([inferred](../../reference/glossary.md#inferred): that code is outside the resource classes)*.
- **Archive and container is drawn apart.** `rArchive` holds entries of 292 type ids, every category included, and the two index classes `rArchiveListArray` (`.ala`) and `rLanguageResIDConverter` (`.lrc`) list the type ids of classes in the other 12 categories, 201 class links in all. Drawn as arrows, those lists would hide every other link.
- **No category is about the network.** None of the resource classes is a network or [packet](../../reference/glossary.md#packet) class. The packet classes are [roots](../../reference/glossary.md#root) of the reconstruction too, but no resource class loads one, so they are outside this graph ([Network](../architecture/network/index.md)).

The links under 3 are in `out-category-graph.tsv`. Among them: stage and map → AI and FSM (2, `rLayout`'s `cSetInfoOmLever::mFSMCamEv : cResPath<rAIFSM>`), model and mesh → texture and material (1, `rModel::initMaterial`, the map chain below), and AI and FSM within itself (1, `rAIFSM::mpConditionTree : rAIConditionTree*`).

## What a map is drawn from

A map is not a model with its textures. Its file, `rStageInfo` (`.sti`, 293 files such as `stage/st0100/st0100/scr/st0100/etc/st0100.sti`), holds pointers to the stage's parts, and the geometry comes through a scheduler and a material list. The diagram shows which resources a stage file leads to, down to its textures. An arrow points from a class to one it holds or loads, labelled with the member or call; a solid arrow is code (a DWARF member or a reconstructed `create`), the dotted one a load only the harness ran.

```mermaid
--8<-- "diagrams/resources-stage-chain.mmd"
```

- **The geometry:** `rStageInfo::mprModel` is an `rScheduler`, the stage's model timeline, which loads the `rModel`s. `rModel::initMaterial` creates the `rMaterial` of its own path (one `.mrl` beside each `.mod`: the stage archives hold 3,179 of each), and `rMaterial::load` creates each texture by the type id and path the `.mrl` names (170 path and 170 type-id references in each of 24 sampled files). In the harness run, the loads under stage files loaded 1,604 models and 1,345 textures.
- **The scene beside it:** collision (`mprScrSbc[3]`), the navigation mesh (`mprNaviMesh`), occluders (`mprOCC : rOccluderEx*`), effects (`mprEpv` → `rEffectProvider::load` → `rEffectList`, whose `createTexture` and `createParticleResources` load textures and models), the weather (`mpWeatherStageInfo` → `rSky`, `rStarCatalog`, a star model and texture) and sound (`mprSoundInfo` → `rSoundAreaInfo` → `rSoundRequest`, and the zones `mprSoundZone[3]`).
- **Grass** (`rGrass`) is reached from the stage and the scheduler by harness loads, and loads its albedo, mask and normal maps through `rGrass::cSetting::load` ([rGrass](../../reference/resource-classes/stage-and-map/rGrass.md)).
- **Custom and joined stages** (`rStageCustomPartsEx`, `.scpx`; `rStageJoint`, `.sja`) name the same parts by path: schedulers, collision, navigation meshes and effect providers.

`rLayout` (object placement, 13,648 archive entries) loads no model itself. Its load, which the reconstruction renders, only fills the placement records: an object names its model by number (`om` and six digits, the same number as its unit id), and the model is the object unit's to load when it is placed ([Stage layouts](stage-layouts.md)). Its one link to another resource is the AI link above.

## Where this connects

- [Resource lifecycle](lifecycle.md): how each `create` in these chains becomes a loaded resource.
- [Wrapper formats](wrappers.md): the families the classes are built on, and the algorithms of each.
- [Archive](../../reference/formats/archive.md): how the entries of every category are packed.
