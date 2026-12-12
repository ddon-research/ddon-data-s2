---
status: partial
---

# rAcquirement

Not a resource class: in [DWARF](../../glossary.md#dwarf), `rAcquirement` is a namespace that holds the four tables of skills and abilities a character can acquire, which the skill and character menus list. It is one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root) only because the root list names it.

## At a glance

| | |
| --- | --- |
| Extension | none (a namespace has no `getExt`) |
| Version | none; a namespace is not a resource |
| [DTI](../../glossary.md#dti) id | none (no class, so no `MtDTI`) |
| Category | [GUI and text](index.md) (the resource graph files it under game data tables; its four classes are here) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAcquirement.h`](/recompilation/src/DD_ONLINE/prog/rAcquirement.h) |

## Status

!!! warning "Partial"
    Out of scope by rule: a namespace has no class, no DTI and no [extension](../../glossary.md#extension), so there is nothing to load or save. Its four classes are each in scope and whole.

| | |
| --- | --- |
| In scope | no: a namespace in DWARF |
| Files | none of its own |
| [Load and save](../../glossary.md#load-and-save) code | absent |
| Status | out of scope (a namespace in DWARF: no class, so no `MtDTI` and no `getExt`) |

## What it holds

| Class | Extension | Records |
| --- | --- | --- |
| [rAcquirement::rAbilityData](rAcquirement-rAbilityData.md) | `.abd` | `cAbilityData`: the augments (abilities) |
| [rAcquirement::rAbilityAddData](rAcquirement-rAbilityAddData.md) | `.aad` | `cAbilityAddData`: the levels at which an augment is learned |
| [rAcquirement::rCustomSkillData](rAcquirement-rCustomSkillData.md) | `.csd` | `cCustomSkillData`: custom skills and their levels |
| [rAcquirement::rNormalSkillData](rAcquirement-rNormalSkillData.md) | `.nsd` | `cNormalSkillData`: core skills |

The record classes and their level records (`cAbilityLevelData`, `cSkillLevelData`) live in the same namespace and header.

## Data model

`rAcquirement` holds what a character can learn, in four tables that share their ids. [rAbilityData](rAcquirement-rAbilityData.md) lists the augments (abilities), and [rAbilityAddData](rAcquirement-rAbilityAddData.md) lists, for the same ability ids, the level and job points each level of an augment costs: both files start with ability 27. [rNormalSkillData](rAcquirement-rNormalSkillData.md) lists each job's core skills and [rCustomSkillData](rAcquirement-rCustomSkillData.md) its custom skills, one file per job. None of the four records carries its own name: each points into a message package by index, as [rGUIMessage](rGUIMessage.md#data-model) explains. Ability 27's name, message 0 of `ability_name.gmd`, is "Precision" (key `ABILITY_NAME_27`). DWARF holds no layout record of the namespace itself, so the generated part below stays empty; the four tables' fields are on their pages.

<!-- data-model:generated begin -->
The bundle has no DWARF layout record of `rAcquirement`, so no data model is drawn.

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over no file of this class, and ddon-extractor's JSON has none. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
