---
icon: lucide/person-standing
---

# Animation and motion

Motion lists and their parameters and filters, joints ([rJointInfo](../animation-and-motion/rJointInfo.md), [rJointOrder](../animation-and-motion/rJointOrder.md), [rJointEx2](../animation-and-motion/rJointEx2.md), [rBakeJoint](../animation-and-motion/rBakeJoint.md)), constraints and inverse kinematics ([rCnsIK](../animation-and-motion/rCnsIK.md), [rFullbodyIKHuman2](../animation-and-motion/rFullbodyIKHuman2.md), [rIKCtrl](../animation-and-motion/rIKCtrl.md), [rLegCtrl](../animation-and-motion/rLegCtrl.md), [rHeadCtrl](../animation-and-motion/rHeadCtrl.md)), facial presets, emotes and the NPCs' motion sets. 20 classes ([resource graph](../../glossary.md#resource-graph)).

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rBakeJoint](rBakeJoint.md) | `.bjt` | reconstructed | The player model's joint baking sets for cut scenes and in-game |
| [rCnsIK](rCnsIK.md) | `.ik` | reconstructed | An IK constraint for one arm or leg ([XFS](../../glossary.md#xfs)) |
| [rCnsTinyChain](rCnsTinyChain.md) | `.ctc` | reconstructed | A model's chain constraint: groups of chained nodes |
| [rEmoteGroup](rEmoteGroup.md) | `.peg` | reconstructed | Groups of emotes for the player's-room NPCs |
| [rFacialEditJointPreset](rFacialEditJointPreset.md) | `.fedt_jntpreset` | reconstructed | A character-editor face preset: per joint a translation, rotation and scale |
| [rFullbodyIKHuman2](rFullbodyIKHuman2.md) | `.fbik_human2` | reconstructed | A full-body IK setup for a humanoid skeleton (XFS) |
| [rHeadCtrl](rHeadCtrl.md) | `.head_ctrl` | reconstructed | How a character or enemy turns its head: speeds and limits per joint |
| [rIKCtrl](rIKCtrl.md) | `.ikctrl` | reconstructed | Which IK constraints drive the limbs, and the full-body IK |
| [rJointEx2](rJointEx2.md) | `.jex2` | reconstructed | Joints that follow a reference joint at a rate, with limits |
| [rJointInfo](rJointInfo.md) | `.jnt_info` | reconstructed | Per-joint radius, offset and id |
| [rJointOrder](rJointOrder.md) | `.jnt_order` | reconstructed | Orders of joint numbers |
| [rLegCtrl](rLegCtrl.md) | `.leg_ctrl` | reconstructed | Foot and hand placement on uneven ground |
| [rMotionFilter](rMotionFilter.md) | `.mot_filter` | reconstructed | The player's motion filter: minimum, middle and maximum per entry |
| [rMotionList](rMotionList.md) | `.lmt` | reconstructed | A set of animations: curves, sequences and key frames |
| [rMotionParam](rMotionParam.md) | `.motparam` | reconstructed | Per-motion blend frames and IK flags |
| [rNPCEmoMyRoom](rNPCEmoMyRoom.md) | `.nem` | reconstructed | The emotes NPCs perform in the player's room |
| [rNPCMotMyRoom](rNPCMotMyRoom.md) | `.nmm` | reconstructed | The idle motion routines of NPCs in the player's room |
| [rNPCMotionSet](rNPCMotionSet.md) | `.nms` | reconstructed | The world NPCs' motion sets, in 8 groups |
| [rPartsCtrlTable](rPartsCtrlTable.md) | `.ptc` | reconstructed | Which model parts an enemy shows per state |
| [rShakeCtrl](rShakeCtrl.md) | `.shake_ctrl` | reconstructed | How joints shake when a character or enemy takes damage |
