// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cStateHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpIKCtrl.h"
#include "cpInput.h"
#include "cpJob01.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob07.h"
#include "cpJob09.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "sLockOnManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand BringOMCommand[8] = {
    {93, 4294967295, 10, 1, 3, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {93, 4294967295, 10, 1, 2, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {94, 4294967295, 10, 1, 1, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {90, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 0, 0, 255, true},
    {90, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 0, 0, 255, true},
    {91, 90, 13, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {98, 4294967295, 1, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand BringOMCommandJob[3] = {
    {4294967295, 4294967295, 28, 1, 0, 1, 0, 65535, 65535, 4, 152, 0, 255, false},
    {4294967295, 4294967295, 28, 1, 0, 2, 0, 65535, 65535, 4, 152, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand CatapultActCommand[2] = {
    {0, 4294967295, 25, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand ClimbLadderCommand[10] = {
    {237, 237, 0, 0, 3, 32, 0, 0, 65535, 0, 20, 0, 255, true},
    {236, 236, 0, 0, 3, 32, 0, 0, 65535, 0, 21, 0, 255, true},
    {229, 227, 0, 0, 3, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {229, 228, 0, 0, 3, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {229, 229, 0, 0, 3, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {237, 229, 9, 1, 0, 32, 0, 0, 65535, 1, 20, 0, 255, false},
    {236, 229, 9, 1, 0, 32, 0, 0, 65535, 1, 21, 0, 255, false},
    {232, 229, 13, 1, 0, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {235, 4294967295, 10, 1, 0, 32, 0, 65535, 65535, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand ClimbLadderCommandJob[3] = {
    {4294967295, 4294967295, 27, 2, 0, 32, 0, 65535, 65535, 4, 86, 0, 255, false},
    {4294967295, 4294967295, 28, 2, 0, 32, 0, 65535, 65535, 4, 152, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand EnemyClimbCommand[11] = {
    {46, 4294967295, 17, 2, 0, 32, 0, 7, 65535, 1, 37, 0, 255, false},
    {47, 46, 17, 4, 0, 32, 0, 65535, 65535, 1, 45, 0, 255, true},
    {49, 48, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {48, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 34, 0, 255, false},
    {53, 52, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {52, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 35, 0, 255, false},
    {51, 50, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {50, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 36, 0, 255, false},
    {40, 4294967295, 22, 1, 0, 32, 0, 7, 8, 1, 0, 0, 255, false},
    {38, 4294967295, 0, 0, 4, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job01BaseLCommand[12] = {
    {0, 8197, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {8196, 4294967295, 2, 5, 0, 1, 0, 1, 1, 0, 30, 0, 255, true},
    {8195, 4294967295, 2, 5, 0, 1, 0, 1, 1, 0, 31, 0, 255, true},
    {8198, 8197, 2, 2, 2, 1, 0, 0, 1, 1, 30, 0, 255, true},
    {8198, 8197, 2, 2, 3, 1, 0, 0, 1, 1, 30, 0, 255, true},
    {8198, 8198, 2, 2, 2, 1, 0, 0, 1, 1, 30, 0, 255, true},
    {8198, 8198, 2, 2, 3, 1, 0, 0, 1, 1, 30, 0, 255, true},
    {8202, 8198, 7, 2, 0, 1, 0, 7, 8, 2, 0, 0, 255, false},
    {8202, 8197, 7, 2, 0, 1, 0, 7, 8, 2, 0, 0, 255, false},
    {0, 8198, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {0, 8197, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job04CircleShiftActCommand[3] = {
    {8215, 8214, 28, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {8215, 8214, 10, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05CS08ActCommand[5] = {
    {4125, 4124, 3, 1, 0, 1, 0, 9, 65535, 2, 0, 0, 8, false},
    {4125, 4124, 10, 1, 0, 1, 0, 9, 65535, 2, 0, 0, 8, false},
    {4124, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 5, 0, 8, false},
    {4124, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 5, 0, 8, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05CS12ActCommand[5] = {
    {4147, 4146, 3, 1, 0, 1, 0, 9, 65535, 2, 0, 0, 12, false},
    {4147, 4146, 10, 1, 0, 1, 0, 9, 65535, 2, 0, 0, 12, false},
    {4146, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 5, 0, 12, false},
    {4146, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 5, 0, 12, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job07BaseLCommand[17] = {
    {4114, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 114, 0, 9, false},
    {8213, 8202, 20, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8213, 8203, 20, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8213, 8204, 20, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {0, 8202, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, true},
    {0, 8203, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, true},
    {0, 8204, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, true},
    {8205, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 122, 0, 255, true},
    {8206, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 123, 0, 255, true},
    {8206, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 124, 0, 255, true},
    {8207, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 125, 0, 255, true},
    {8208, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 126, 0, 255, true},
    {8209, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 127, 0, 255, true},
    {8210, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 128, 0, 255, true},
    {8211, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 129, 0, 255, true},
    {8212, 4294967295, 2, 0, 0, 1, 0, 1, 1, 0, 130, 0, 255, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand SitChairActCommand[4] = {
    {221, 220, 10, 1, 0, 0, 0, 3, 4, 0, 0, 0, 255, false},
    {221, 220, 10, 1, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
    {209, 208, 10, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand StaminaOutCommand[2] = {
    {30, 27, 0, 0, 1, 1, 0, 65535, 65535, 1, 0, 0, 255, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job01GuardActCommand[7] = {
    {8205, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {8204, 4294967295, 7, 4, 0, 1, 0, 65535, 65535, 1, 50, 0, 255, true},
    {8209, 4294967295, 7, 4, 0, 2, 0, 1, 2, 1, 50, 0, 255, true},
    {8207, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {8207, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {195, 4294967295, 24, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job04ChantActCommand[7] = {
    {0, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {25, 4294967295, 10, 1, 0, 2, 0, 3, 4, 0, 0, 0, 255, false},
    {8199, 8198, 1, 5, 0, 1, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8199, 8198, 1, 5, 0, 2, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8209, 8208, 13, 5, 0, 1, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8209, 8208, 13, 5, 0, 2, 0, 65535, 65535, 0, 30, 0, 255, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05ElementChangeActCommand[3] = {
    {0, 4294967295, 10, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {25, 4294967295, 10, 1, 0, 2, 0, 7, 8, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05GuardActCommand[14] = {
    {8230, 4294967295, 27, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8233, 4294967295, 27, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8216, 4294967295, 28, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8218, 4294967295, 28, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8203, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {8202, 4294967295, 7, 4, 0, 1, 0, 65535, 65535, 1, 50, 0, 255, true},
    {8207, 4294967295, 7, 4, 0, 2, 0, 1, 2, 1, 50, 0, 255, true},
    {8205, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {8205, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8194, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8220, 4294967295, 2, 1, 0, 1, 0, 1, 2, 1, 91, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05GuardImpactCommand[6] = {
    {4153, 4148, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 13, true},
    {4149, 4148, 0, 0, 0, 1, 0, 65535, 65535, 0, 93, 0, 13, true},
    {4150, 4148, 0, 0, 0, 1, 0, 65535, 65535, 0, 94, 0, 13, true},
    {4151, 4148, 0, 0, 0, 1, 0, 65535, 65535, 0, 95, 0, 13, true},
    {4152, 4148, 0, 0, 0, 1, 0, 65535, 65535, 0, 96, 0, 13, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05ProvokeActCommand[7] = {
    {8230, 4294967295, 27, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {8233, 4294967295, 27, 1, 2, 0, 65535, 65535, 0, 0, 0, 255, 0, false},
    {8197, 4294967295, 8, 4, 0, 1, 0, 0, 65535, 0, 92, 0, 255, true},
    {8199, 4294967295, 8, 4, 0, 2, 0, 0, 65535, 0, 92, 0, 255, true},
    {8196, 4294967295, 0, 0, 2, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {8196, 4294967295, 0, 0, 3, 1, 0, 0, 65535, 1, 5, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job09ElementChangeActCommand[5] = {
    {4110, 4294967295, 0, 0, 0, 1, 0, 5, 6, 0, 147, 0, 5, false},
    {8200, 4294967295, 14, 1, 4, 1, 0, 7, 8, 0, 0, 0, 5, false},
    {8199, 4294967295, 14, 1, 1, 1, 0, 7, 8, 0, 0, 0, 5, false},
    {0, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 5, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job09GoldBodyActCommand[2] = {
    {4120, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 8, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05ChantActCommand[2] = {
    {0, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job06ChantActCommand[14] = {
    {8194, 8192, 1, 5, 0, 1, 0, 65535, 65535, 0, 97, 0, 255, true},
    {8194, 8193, 1, 5, 0, 1, 0, 65535, 65535, 0, 97, 0, 255, true},
    {8194, 8192, 1, 5, 0, 2, 0, 65535, 65535, 0, 97, 0, 255, true},
    {8196, 8192, 1, 5, 0, 1, 0, 65535, 65535, 0, 98, 0, 255, true},
    {8196, 8193, 1, 5, 0, 1, 0, 65535, 65535, 0, 98, 0, 255, true},
    {8196, 8192, 1, 5, 0, 2, 0, 65535, 65535, 0, 98, 0, 255, true},
    {8200, 8198, 2, 5, 0, 1, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8200, 8199, 2, 5, 0, 1, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8200, 8198, 2, 5, 0, 2, 0, 65535, 65535, 0, 30, 0, 255, true},
    {8209, 4294967295, 14, 1, 0, 1, 0, 7, 8, 0, 101, 0, 255, false},
    {0, 4294967295, 10, 1, 0, 1, 0, 3, 4, 0, 99, 0, 255, false},
    {25, 4294967295, 10, 1, 0, 2, 0, 3, 4, 0, 99, 0, 255, false},
    {8208, 4294967295, 14, 1, 0, 1, 0, 7, 8, 0, 48, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand WallClimbCommand[10] = {
    {63, 63, 0, 0, 3, 32768, 0, 0, 65535, 0, 20, 0, 255, true},
    {63, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 20, 0, 255, true},
    {64, 64, 0, 0, 3, 32768, 0, 0, 65535, 0, 21, 0, 255, true},
    {64, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 21, 0, 255, true},
    {66, 66, 0, 0, 3, 32768, 0, 0, 65535, 0, 22, 0, 255, true},
    {66, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 22, 0, 255, true},
    {65, 65, 0, 0, 3, 32768, 0, 0, 65535, 0, 23, 0, 255, true},
    {65, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 23, 0, 255, true},
    {61, 4294967295, 22, 1, 0, 32768, 0, 3, 4, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

MtObject* cStateHumanBase::MyDTI::newInstance() const {
    return new (16u) cStateHumanBase;
}

MtObject* cStateMagicChant::MyDTI::newInstance() const {
    return new (16u) cStateMagicChant;
}

MtObject* cStateMagicShot::MyDTI::newInstance() const {
    return new (16u) cStateMagicShot;
}

MtObject* cStateChantBase::MyDTI::newInstance() const {
    return new (16u) cStateChantBase;
}

MtObject* cStateActCliff::MyDTI::newInstance() const {
    return new (16u) cStateActCliff;
}

MtObject* cStateActEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cStateActEnemyClimb;
}

MtObject* cStateActDead::MyDTI::newInstance() const {
    return new (16u) cStateActDead;
}

MtObject* cStateSlipSlope::MyDTI::newInstance() const {
    return new (16u) cStateSlipSlope;
}

MtObject* cStateJob02Wire::MyDTI::newInstance() const {
    return new (16u) cStateJob02Wire;
}

MtObject* cStateJob02_CS01::MyDTI::newInstance() const {
    return new (16u) cStateJob02_CS01;
}

MtObject* cStateJob04ChantCircle::MyDTI::newInstance() const {
    return new (16u) cStateJob04ChantCircle;
}

MtObject* cStateJob05Guard::MyDTI::newInstance() const {
    return new (16u) cStateJob05Guard;
}

MtObject* cStateJob01Guard::MyDTI::newInstance() const {
    return new (16u) cStateJob01Guard;
}

MtObject* cStateJob05Provoke::MyDTI::newInstance() const {
    return new (16u) cStateJob05Provoke;
}

MtObject* cStateJob05ElementChange::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChange;
}

MtObject* cStateJob05ElementChangeA::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChangeA;
}

MtObject* cStateJob05ElementChangeB::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChangeB;
}

MtObject* cStateActJob05CS08::MyDTI::newInstance() const {
    return new (16u) cStateActJob05CS08;
}

MtObject* cStateActJob05CS12::MyDTI::newInstance() const {
    return new (16u) cStateActJob05CS12;
}

MtObject* cStateActStaminaOut::MyDTI::newInstance() const {
    return new (16u) cStateActStaminaOut;
}

MtObject* cStateWallClimb::MyDTI::newInstance() const {
    return new (16u) cStateWallClimb;
}

MtObject* cStateActJob07AttackL::MyDTI::newInstance() const {
    return new (16u) cStateActJob07AttackL;
}

MtObject* cStateActJob07Endure::MyDTI::newInstance() const {
    return new (16u) cStateActJob07Endure;
}

MtObject* cStateActJob07Custom11::MyDTI::newInstance() const {
    return new (16u) cStateActJob07Custom11;
}

MtObject* cStateActJob01AttackL::MyDTI::newInstance() const {
    return new (16u) cStateActJob01AttackL;
}

MtObject* cStateActCatapult::MyDTI::newInstance() const {
    return new (16u) cStateActCatapult;
}

MtObject* cStateBow::MyDTI::newInstance() const {
    return new (16u) cStateBow;
}

MtObject* cStateActBringOM::MyDTI::newInstance() const {
    return new (16u) cStateActBringOM;
}

MtObject* cStateActSittingChair::MyDTI::newInstance() const {
    return new (16u) cStateActSittingChair;
}

MtObject* cStateActPutLever::MyDTI::newInstance() const {
    return new (16u) cStateActPutLever;
}

MtObject* cStateActClimbLadder::MyDTI::newInstance() const {
    return new (16u) cStateActClimbLadder;
}

MtObject* cStateActDodgeAction::MyDTI::newInstance() const {
    return new (16u) cStateActDodgeAction;
}

MtObject* cStateActJob04CircleShift::MyDTI::newInstance() const {
    return new (16u) cStateActJob04CircleShift;
}

MtObject* cStateJob09ElementChange::MyDTI::newInstance() const {
    return new (16u) cStateJob09ElementChange;
}

MtObject* cStateJob09GoldBody::MyDTI::newInstance() const {
    return new (16u) cStateJob09GoldBody;
}

MtObject* cStateJob05GuardImpact::MyDTI::newInstance() const {
    return new (16u) cStateJob05GuardImpact;
}

MtObject* cStateJob10LimitBreak::MyDTI::newInstance() const {
    return new (16u) cStateJob10LimitBreak;
}

void cStateHumanBase::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

void cStateMagicChant::setSynchronizeEffect(u64 syncFlag, sEffectExt::EFC_END_TYPE endType, rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, s32 JointNo, const MtVector3& offset) {
    if (mpHuman->mpEffectStatusManager == nullptr) {
        return;
    }
    if (mpHuman->mpEffectProvider == nullptr || pEPV == nullptr) {
        return;
    }
    sEffectExt::EfcParam param;
    MtVector3 WorldOffset = offset.transformCoord(mpHuman->getWorldMatrix(JointNo));
    param.setParent(mpHuman, -1);
    param.setLocalPos(mpHuman, JointNo, WorldOffset);
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, endType, pEPV, IndexNo, ElementNo, param, mpHuman);
    mpHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
}

__attribute__((weak)) void cStateMagicChant::init() {
    DDON_STUB("cStateMagicChant::init")
    /* stub */
}

void cStateMagicChant::job04Init() {
    mpHuman->backupCommandTblList();
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job04ChantActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
        mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    mIndexEf = 8;
    if (mpModel->getActMgrPtr() != nullptr) {
        if (mpHuman->getMagicChantParam() == nullptr) {
            return;
        }
        const cActParam* pa = mpHuman->getActMgrPtr()->getActParam();
        if (pa == nullptr) {
            return;
        }
        u32 paramIndex = mpHuman->getActMgrPtr()->getActParam()->getUParam0();
        if (mpHuman->getMagicChantParam()->mDataNum > paramIndex) {
            const cMagicChantParam* MagChanPar = mpHuman->getMagicChantParam()->getData(paramIndex);
            if (MagChanPar != nullptr) {
                switch (MagChanPar->mChantAttribute) {
                    case 6:
                        mIndexEf = 13;
                        break;
                    case 2:
                        mIndexEf = 9;
                        break;
                    case 1:
                    case 5:
                        mIndexEf = 12;
                        break;
                    case 3:
                        mIndexEf = 10;
                        break;
                    case 0:
                        mIndexEf = 8;
                        break;
                    case 4:
                        mIndexEf = 11;
                        break;
                }
            }
        }
    }
    if (pResource != nullptr) {
        setSynchronizeEffect(0x1000000000000, sEffectExt::EFC_END_TYPE_NONE, pResource, mIndexEf, 0, -1, MtVector3(-20.0f, 140.0f, 80.0f));
    }
}

void cStateMagicChant::job05Init() {
    mpHuman->backupCommandTblList();
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job05ChantActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
        mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    }
    mIsChantFinishEff = false;
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    bool chantEff = false;
    if (actNo != nHuman::ACT_JOB05_CUSTOM11) {
        mChantStartNo = 10;
        mChantFinishNo = 11;
        chantEff = true;
    } else {
        mChantStartNo = 6;
        mChantFinishNo = 7;
    }
    if (chantEff) {
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x4000000000000, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 6, mChantStartNo, param, mpHuman);
    }
}

void cStateMagicChant::job06Init() {
    mpHuman->backupCommandTblList();
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job06ChantActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
        mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    }
    if (mpHuman->getMagicChantParam() == nullptr) {
        return;
    }
    const cMagicChantParam* MagChanPar = nullptr;
    u32 paramIndex = mpHuman->getActMgrPtr()->getActParam()->getUParam0();
    if (mpHuman->getMagicChantParam()->mDataNum > paramIndex) {
        MagChanPar = mpHuman->getMagicChantParam()->getData(paramIndex);
    }
    rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    mIndexEf = 6;
    if (MagChanPar != nullptr) {
        if (mpModel->getActMgrPtr() != nullptr) {
            switch (MagChanPar->mChantAttribute) {
            case 6:
                mIndexEf = 11;
                break;
            case 2:
                mIndexEf = 7;
                break;
            case 4:
                mIndexEf = 9;
                break;
            case 1:
            case 5:
                mIndexEf = 10;
                break;
            case 3:
                mIndexEf = 8;
                break;
            case 0: {
                nDDOGame::ELEMENT_TYPE etype = static_cast<nDDOGame::ELEMENT_TYPE>(mpHuman->getMainWepElementType());
                switch (etype) {
                case nDDOGame::ELEMENT_TYPE_NONE:
                    mIndexEf = 6;
                    break;
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    mIndexEf = 7;
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    mIndexEf = 8;
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    mIndexEf = 11;
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    mIndexEf = 10;
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    mIndexEf = 9;
                    break;
                }
                break;
            }
            }
        }
    }
    if (mIsCustomSkill) {
        if (mpModel->getActMgrPtr() != nullptr) {
            u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
            if (actNo == nHuman::ACT_JOB06_CUSTOM12) {
                return;
            }
        }
    }
    if (pResource != nullptr) {
        if (MagChanPar != nullptr && MagChanPar->mIsChant2) {
            setSynchronizeEffect(1ul << 48, sEffectExt::EFC_END_TYPE_NONE, pResource, mIndexEf, 3, -1, MtVector3(0.0f, 140.0f, 80.0f));
        } else {
            MtVector3 offset(-20.0f, 140.0f, 80.0f);
            if (mpHuman->isHumanEnemy()) {
                uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(mpHuman);
                if (pHmEm != nullptr && pHmEm->getEnemyID() == 0x11041 && pHmEm->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB06_CUSTOM04) {
                    offset = MtVector3(-45.0f, 155.0f, 20.0f);
                }
            }
            setSynchronizeEffect(1ul << 48, sEffectExt::EFC_END_TYPE_NONE, pResource, mIndexEf, 0, -1, offset);
        }
    }
}

__attribute__((weak)) void cStateMagicChant::move() {
    DDON_STUB("cStateMagicChant::move")
    /* stub */
}

void cStateMagicChant::moveSub() {
    if (mpHuman->getJob() != nHuman::JOB_ID_05) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (actNo != nHuman::ACT_JOB05_CUSTOM11) {
        return;
    }
    if (mpHuman->getMotionFrame(MOT_BASE) >= 44.0f && mChantStartNo != 0xffff) {
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(
            0x4000000000000ULL,
            sEffectExt::EFC_END_TYPE_FINISH,
            pEpv,
            6,
            static_cast<s32>(mChantStartNo),
            param,
            mpHuman
        );
        MtVector3 offset(0.0f, 0.0f, 0.0f);
        MtVector3 WorldOffset = offset.transformCoord(mpHuman->getWorldMatrix(-1));
        (void)WorldOffset;
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(),
            mStartSeNo,
            mpHuman,
            mpHuman,
            -1
        );
        mChantStartNo = 0xffff;
    }
}

void cStateMagicChant::endChantCommand() {
    if (mIsChantEnd) {
        return;
    }
    mpHuman->mpChantCommand->endCheckCommand();
    mIsChantEnd = true;
}

void cStateMagicChant::final() {
    mpHuman->recoverCommandTblList();
    if (!mIsChantEnd) {
        if (mpHuman->mpChantCommand != nullptr) {
            mpHuman->mpChantCommand->endCheckCommand();
        }
    }
    mpHuman->getChargeCtrlPtr()->mIsCharging = false;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 0u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 9u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    if (mIsIsChant2) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 300u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
    uHuman* v2_0 = mpHuman;
    if (v2_0->mpEffectStatusManager != nullptr) {
        v2_0->mpEffectStatusManager->mSyncFlag = v2_0->mpEffectStatusManager->mSyncFlag & 0xFFF8FFFFFFFFFFFFul;
    }
    uHuman* v3_0;
    if (v2_0->getLockOnTargetMgrPtr() == nullptr) {
        v3_0 = v2_0;
    } else {
        if (!v2_0->getLockOnTargetMgrPtr()->isActive()) {
            v3_0 = v2_0;
        } else {
            v2_0->getLockOnTargetMgrPtr()->endAll();
            v3_0 = mpHuman;
        }
    }
    if (v3_0->mpContextPlayerInfo != nullptr) {
        if (v3_0->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            v3_0->mpJob06->killAimEffect();
            return;
        }
    }
}

void cStateMagicShot::init() {
    this->cState::init();
    uDDOModel* t0 = mpModel;
    mpHuman = static_cast<uHuman*>(t0);
    if (t0->getShlShotCtrlPtr() != nullptr) {
        t0->getShlShotCtrlPtr()->mTargetUId = 0;
        t0->getShlShotCtrlPtr()->mLockOnIndex = -1;
    }
    mIsCanMoveCamera = true;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->mpChantCommand == nullptr) {
        return;
    }
    mIsCanMoveCamera = !mpHuman->mpChantCommand->isChantMode();
}

void cStateMagicShot::move() {
    cState::move();
    if (mpHuman->isMyPlayer()) {
        if (!mIsCanMoveCamera) {
            if (mpHuman->getInputPtr() != nullptr) {
                if (MtMath::absf(mpHuman->getInputPtr()->mMoveInfo.lvRX) <= 0.2f
                    && MtMath::absf(mpHuman->getInputPtr()->mMoveInfo.lvRY) <= 0.2f) {
                    mIsCanMoveCamera = true;
                }
            }
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
            if (pCamera != nullptr) {
                pCamera->setNoCtrl();
            }
        }
    }
}

void cStateMagicShot::final() {
    this->cState::final();
    if (mpModel->getShlShotCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getShlShotCtrlPtr()->mTargetUId = 0;
    mpModel->getShlShotCtrlPtr()->mLockOnIndex = -1;
}

void cStateChantBase::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    mIsOnce = false;
}

void cStateChantBase::move() {
    this->cState::move();
    mIsChantComplete = mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel;
}

void cStateChantBase::final() {
    this->cState::final();
}

void cStateJob05Guard::init() {
    cStateHumanBase::init();
    mDefaultEndAction = nHuman::ACT_JOB_05_GUARD;
    mDefaultLandAction = nHuman::ACT_JOB_05_GUARD_LAND;
    mDefaultFallAction = nHuman::ACT_FALL;
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, Job05GuardActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    f32 dist = mpHuman->getComAdjustParam(4);
    f32 range = mpHuman->getComAdjustParam(3) * 0.0174532942f;
    if (mpHuman->isMaster()) {
        mpLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_DEFAULT, dist, range, 0, 0.0f, nullptr);
        if (mpLock != nullptr) {
            mpTarget = static_cast<uDDOModel*>(mpLock->mpOwner);
        }
    }
    mpHuman->delegateGuard.add(this, &cStateJob05Guard::delegateGuard, "");
    if (mpHuman->mpJob05 != nullptr) {
        mpHuman->mpJob05->setGuardModeNoCancelTimer(mpHuman->getJobAdjustParam(53));
    }
}

void cStateJob05Guard::delegateGuard(uDDOModel* pTarget) {
}

void cStateJob05Guard::move() {
    cState::move();
    nDDOUtility::updateUnitPtr(&mpTarget);
    if (mpHuman->isMaster()) {
        if (mpTarget != nullptr) {
            bool isRot = true;
            if (mpHuman->isHumanEnemy()) {
                f32 angle = nDDOMath::calcAngle(MtVector3(mpHuman->getWorldMatrix(-1).m[2].normalizeFast()), (mpTarget->getWorldPos() - mpHuman->getWorldPos()).normalizeFast());
                if (angle >= 35.0f * 0.0174532942f) {
                    isRot = false;
                }
            }
            if (isRot) {
                f32 rotSpeed;
                if (mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_05_GUARD_START || mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_05_GUARD_AIR_START) {
                    rotSpeed = mpHuman->mpRotateCtrl->getInterSpeed();
                } else {
                    rotSpeed = 5.0f * 0.0174532942f;
                }
                MtVector3 dir = nDDOMath::normalizeOwnerXZ(mpTarget->getPos() - mpHuman->getPos(), *mpModel);
                mpHuman->mpRotateCtrl->setFinalDir(dir, rotSpeed);
            }
        }
    } else {
        if (mpHuman->getSlavePtr() != nullptr) {
            f32 targetAngle = mpHuman->getSlavePtr()->getRotTargetAngle();
            f32 rotSpeed;
            if (mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_05_GUARD_START || mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_05_GUARD_AIR_START) {
                rotSpeed = mpHuman->mpRotateCtrl->getInterSpeed();
            } else {
                rotSpeed = 5.0f * 0.0174532942f;
            }
            mpHuman->mpRotateCtrl->setFinalAngleY(targetAngle, rotSpeed);
        }
    }
}

void cStateJob05Guard::final() {
    cState::final();
    mpHuman->recoverCommandTblList();
    mpHuman->delegateGuard.remove(this, &cStateJob05Guard::delegateGuard);
    mpHuman->cancelBlendMotion();
}

void cStateJob01Guard::init() {
    cStateHumanBase::init();
    mDefaultEndAction = nHuman::ACT_JOB_01_GUARD;
    mDefaultLandAction = nHuman::ACT_JOB_01_GUARD_LAND;
    mDefaultFallAction = nHuman::ACT_FALL;
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, Job01GuardActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    f32 dist = mpHuman->getComAdjustParam(4);
    f32 range = mpHuman->getComAdjustParam(3) * 0.0174532942f;
    if (mpHuman->isMaster()) {
        mpLock = sLockOnManager::getInstance()->searchLockOnTarget(mpModel, cpLockOn::MODE_DEFAULT, dist, range, 0, 0.0f, nullptr);
        if (mpLock != nullptr) {
            mpTarget = static_cast<uDDOModel*>(mpLock->mpOwner);
        }
    }
    mpHuman->delegateGuard.add(this, &cStateJob01Guard::delegateGuard, "");
    mJustTimer = mpHuman->getJobAdjustParam(11);
    if (mpHuman->mpJob01 != nullptr) {
        mpHuman->mpJob01->setGuardModeNoCancelTimer(mpHuman->getJobAdjustParam(26));
    }
}

void cStateJob01Guard::delegateGuard(uDDOModel* pTarget) {
}

void cStateJob01Guard::move() {
    cState::move();
    nDDOUtility::updateUnitPtr(&mpTarget);
    if (mJustTimer > 0.0f) {
        mJustTimer -= mpHuman->getDeltaTime();
    }
    f32 rotSpeed;
    if (mpModel->isHumanEnemy()) {
        rotSpeed = 5.0f * 0.0174532942f;
    } else if (mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_01_GUARD_START || mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_01_GUARD_AIR_START) {
        rotSpeed = mpHuman->mpRotateCtrl->getInterSpeed() * 57.2957764f;
        rotSpeed = rotSpeed * 0.0174532942f;
    } else {
        rotSpeed = 20.0f * 0.0174532942f;
    }
    if (mpHuman->isMaster()) {
        if (mpTarget != nullptr) {
            bool isRot = true;
            if (mpHuman->isHumanEnemy()) {
                f32 angle = nDDOMath::calcAngle(MtVector3(mpHuman->getWorldMatrix(-1).m[2].normalizeFast()), (mpTarget->getWorldPos() - mpHuman->getWorldPos()).normalizeFast());
                if (angle >= 35.0f * 0.0174532942f) {
                    isRot = false;
                }
            }
            if (isRot) {
                MtVector3 dir = nDDOMath::normalizeOwnerXZ(mpTarget->getPos() - mpHuman->getPos(), *mpModel);
                mpHuman->mpRotateCtrl->setFinalDir(dir, rotSpeed);
            }
        }
    } else {
        if (mpHuman->getSlavePtr() != nullptr) {
            f32 targetAngle = mpHuman->getSlavePtr()->getRotTargetAngle();
            mpHuman->mpRotateCtrl->setFinalAngleY(targetAngle, rotSpeed);
        }
    }
}

void cStateJob01Guard::final() {
    cState::final();
    mpHuman->recoverCommandTblList();
    mpHuman->delegateGuard.remove(this, &cStateJob01Guard::delegateGuard);
}

void cStateActCliff::init() {
    cStateHumanBase::init();
    if (mpHuman != nullptr && mpHuman->getScrCollisionPtr() != nullptr) {
        mpHuman->getScrCollisionPtr()->setCapsule(MtCapsule(MtVector3(0.0f, 15.0f, -50.0f), MtVector3(0.0f, 140.0f, -50.0f), 10.0f));
    }
    mIKPos[0] = mIKPos[1] = MtVector3::Zero;
    cIKHandle* pIKHandle = mpHuman->mpIKCtrl->getIKHandle(static_cast<nIKCtrl::IK_TYPE>(0));
    pIKHandle->setIKTarget(nullptr, 255, 9001);
    pIKHandle = mpHuman->mpIKCtrl->getIKHandle(static_cast<nIKCtrl::IK_TYPE>(1));
    pIKHandle->setIKTarget(nullptr, 255, 9001);
    mpHuman->setIsObjPushOff(true);
}

void cStateActCliff::final() {
    this->cState::final();
    mpHuman->mIsObjPushOff = false;
    if (mpModel->getScrCollisionPtr() == nullptr) {
        return;
    }
    const f32 t0 = uHuman::mScrCapsuleRad;
    const f32 t1 = uHuman::mScrCapsuleUnder.y;
    const f32 t2 = uHuman::mScrCapsuleUnder.z;
    const f32 t3 = uHuman::mScrCapsuleTop.x;
    const f32 t4 = uHuman::mScrCapsuleTop.y;
    const f32 t5 = uHuman::mScrCapsuleTop.z;
    mpModel->getScrCollisionPtr()->mCap.p0.x = uHuman::mScrCapsuleUnder.x;
    mpModel->getScrCollisionPtr()->mCap.p0.y = t1;
    mpModel->getScrCollisionPtr()->mCap.p0.z = t2;
    mpModel->getScrCollisionPtr()->mCap.p0.pad_ = 0.0f;
    mpModel->getScrCollisionPtr()->mCap.p1.x = t3;
    mpModel->getScrCollisionPtr()->mCap.p1.y = t4;
    mpModel->getScrCollisionPtr()->mCap.p1.z = t5;
    mpModel->getScrCollisionPtr()->mCap.p1.pad_ = 0.0f;
    mpModel->getScrCollisionPtr()->mCap.r = t0;
}

void cStateActCliff::updateIK() {
    if (mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_CLIFF_CLIMB) {
        return;
    }
    calcIKPos();
    MtVector3 now, old, result;
    now = mpHuman->mPos;
    old = mpHuman->mOldPos;
    result = now - old;
    f32 length = result.length();
    if (length >= 1.0f && fabsf(result.y) > 0.5f) {
        bool up = result.y > 0.0f;
        bool right = false;
        result.y = 0.0f;
        if (result.lengthSq() > 0.001f) {
            MtVector3 vec1 = result.normalizeFast();
            MtVector3 vecX = mpHuman->getWorldMatrix(-1).m[0].normalizeFast();
            f32 naiseki = vec1.innerProduct(vecX);
            if (naiseki < 0.0f) {
                right = true;
            }
        }
        if (up) {
            if (right) {
                mpHuman->requestIK(nIKCtrl::L_ARM, mIKPos[1], 0.0f);
            } else {
                mpHuman->requestIK(nIKCtrl::R_ARM, mIKPos[0], 0.0f);
            }
        } else {
            if (right) {
                mpHuman->requestIK(nIKCtrl::R_ARM, mIKPos[0], 0.0f);
            } else {
                mpHuman->requestIK(nIKCtrl::L_ARM, mIKPos[1], 0.0f);
            }
        }
    } else {
        if (checkIkEnable(true)) {
            mpHuman->requestIK(nIKCtrl::R_ARM, mIKPos[0], 0.0f);
        }
        if (checkIkEnable(false)) {
            mpHuman->requestIK(nIKCtrl::L_ARM, mIKPos[1], 0.0f);
        }
    }
}

__attribute__((weak)) void cStateActCliff::calcIKPos() {
    DDON_STUB("cStateActCliff::calcIKPos")
    /* stub */
}

void cStateActEnemyClimb::init() {
    cStateHumanBase::init();
    uDDOModel* pMod = mpHuman->getClimbEnemy();
    if (pMod != nullptr && pMod->isEnable()) {
        pMod->getObjCollisionPtr()->mHangedList.add(mpHuman);
    }
    mpKeyCommand = static_cast<cpKeyCommand*>(mpModel->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, EnemyClimbCommand);
    }
    mJoltTimer = mpHuman->getComAdjustParam(57);
    mAttackTimer = mpHuman->getComAdjustParam(57);
    mOldPos = mpHuman->mPos;
    mpModel->getScrCollisionPtr()->onNoAngleCapsule();
}

void cStateActEnemyClimb::move() {
    cState::move();
    if (mpHuman->isObjStatusOld(8192)) {
        if (mpHuman->mClimbJoltType != uHuman::CLIMB_JOLT_NONE) {
            mJoltTimer -= mpHuman->getDeltaTime();
            if (mJoltTimer <= 0.0f) {
                mJoltTimer = mpHuman->getComAdjustParam(60);
                uDDOModel* pMod = mpHuman->getClimbEnemy();
                if (pMod && pMod->isEnemy()) {
                    uEnemy* pEm = static_cast<uEnemy*>(pMod);
                    f32 add = mpHuman->getComAdjustParam(58);
                    f32 sub = mpHuman->getComAdjustParam(59);
                    s32 level;
                    s32 param;
                    if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0210, level, param, 0)) {
                        f32 dis = add - sub;
                        add = add - dis + dis * (static_cast<f32>(param) / 100.0f);
                    }
                    if (pEm->isErosionBigEnemy()) {
                        add *= sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_YOJI_ADD_EVA);
                        sub *= sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_YOJI_SUB_EVA);
                        pEm->mcEvaluation.addEvaluation(mpModel, cEvaluationName::cEvaluationPoint::CAT_YOJINOBORI_DMG, add, sub, false, true, 0.0f, false);
                    } else {
                        pEm->mcEvaluation.addEvaluation(mpModel, cEvaluationName::cEvaluationPoint::CAT_YOJINOBORI_DMG, add, sub, false, true, 0.0f, false);
                    }
                }
            }
        } else {
            mAttackTimer -= mpHuman->getDeltaTime();
            if (mAttackTimer <= 0.0f) {
                mAttackTimer = mpHuman->getComAdjustParam(57);
                uDDOModel* pMod = mpHuman->getClimbEnemy();
                if (pMod && pMod->isEnemy()) {
                    uEnemy* pEm = static_cast<uEnemy*>(pMod);
                    f32 add = mpHuman->getComAdjustParam(55);
                    f32 sub = mpHuman->getComAdjustParam(56);
                    s32 level;
                    s32 param;
                    if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0210, level, param, 0)) {
                        f32 dis = add - sub;
                        add = add - dis + dis * (static_cast<f32>(param) / 100.0f);
                    }
                    if (pEm->isErosionBigEnemy()) {
                        add *= sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_YOJI_ADD_EVA);
                        sub *= sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_YOJI_SUB_EVA);
                        pEm->mcEvaluation.addEvaluation(mpModel, cEvaluationName::cEvaluationPoint::CAT_YOJINOBORI_DMG, add, sub, false, true, 0.0f, false);
                    } else {
                        pEm->mcEvaluation.addEvaluation(mpModel, cEvaluationName::cEvaluationPoint::CAT_YOJINOBORI_DMG, add, sub, false, true, 0.0f, false);
                    }
                }
            }
        }
    }
    if (mpHuman->isMaster()) {
        checkShakeDamage();
        uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
        MtVector3 worldPos = mpHuman->getPivotPos();
        if (climbInfo->mpModel && climbInfo->mpModel->isEnable()) {
            MtMatrix mat = climbInfo->mpModel->getWorldMatrix(climbInfo->mJoint0);
            mat = mat.inverse();
            MtVector3 offset = worldPos.transformCoord(mat);
            mpHuman->setClimbEnemyUId(climbInfo->mpModel->getUnitParam());
            mpHuman->setClimbJointNo(climbInfo->mJoint0);
            mpHuman->setClimbJointOffset(offset);
            mpHuman->setClimbNodeIndex(climbInfo->mGroupNo);
            mpHuman->setClimbGeomIndex(climbInfo->mNodeNo);
        }
        cContextInterface& pInterface = mpHuman->getContextInterface();
        uDDOModel* pEm = mpHuman->getClimbEnemy();
        if (pEm && pEm->isEnable()) {
            pInterface.setClimbEnemyUId(mpHuman->getClimbEnemyUId());
            pInterface.setClimbEnemyJointNo(mpHuman->getClimbJointNo());
            pInterface.setClimbEnemyJointOffset(mpHuman->getClimbJointOffset());
            pInterface.setClimbNodeIndex(mpHuman->getClimbNodeIndex());
            pInterface.setClimbGeomIndex(mpHuman->getClimbGeomIndex());
        }
    }
}

void cStateActEnemyClimb::checkShakeDamage() {
    f32 t0 = mpHuman->mPos.x;
    f32 t1 = mpHuman->mPos.y;
    f32 t2 = mpHuman->mOldPos.x;
    f32 t3 = mpHuman->mOldPos.y;
    f32 t4 = mpHuman->mPos.z;
    f32 t5 = mpHuman->mOldPos.z;
    f32 length = mpHuman->getComAdjustParam(66u);
    if (((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))) >= (length * length)) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->mGuardComponent.mpActionRequest != nullptr) {
                u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                if ((actNo - 36u) <= 30u) {
                    if (((0x78000003u >> ((actNo - 36u) & 31u)) & 1u) == 0) {
                        if (mpHuman->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, static_cast<cHitInfoAfter*>(nullptr), false)) {
                            if (mpHuman->getActMgrPtr()->getActionNo() != 151) {
                                mpHuman->getActionRequestPtr()->mDamageAction = 151;
                                mpHuman->getActionRequestPtr()->mDamageActionReq = 151;
                            }
                        }
                    }
                } else {
                    if (mpHuman->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, static_cast<cHitInfoAfter*>(nullptr), false)) {
                        if (mpHuman->getActMgrPtr()->getActionNo() != 151) {
                            mpHuman->getActionRequestPtr()->mDamageAction = 151;
                            mpHuman->getActionRequestPtr()->mDamageActionReq = 151;
                        }
                    }
                }
            }
        }
    }
}

void cStateActEnemyClimb::final() {
    cState::final();
    uDDOModel* pMod = mpHuman->getClimbEnemy();
    if (pMod != nullptr && pMod->isEnable()) {
        pMod->getObjCollisionPtr()->mHangedList.remove(mpHuman);
    }
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mpKeyCommand->setCommandTbl(i, mCommandTblList[i]);
        }
    }
    mpModel->getScrCollisionPtr()->offNoAngleCapsule();
    f32 angleY = mpHuman->getAngle().y;
    MtQuaternion q = nDDOMath::getQuatAngleY(angleY);
    mpModel->setQuat(q);
    mpModel->setFinalAngleY(angleY, 3.14159274f);
    u32 actNo = mpModel->getActMgrPtr()->getActionNo();
    if (actNo != nHuman::ACT_ENEMY_CLIMB_JUMP && actNo != nHuman::ACT_ENEMY_CLIMB_END && actNo != nHuman::ACT_ENEMY_CLIMB_STAMINA_END) {
        mpModel->updateLocalMatrix();
        mpModel->updateWorldMatrix();
    }
}

void cStateActEnemyClimb::updateIK() {
}

void cStateActDead::init() {
    cStateHumanBase::init();
    mActDeadRno = 0;
    if (mpHuman->isHumanEnemy()) {
        if (mpHuman->getLockOnPtr() != nullptr) {
            mpHuman->getLockOnPtr()->setActive(false);
        }
    }
    if (mpHuman->mpKeyCommand != nullptr && mpHuman->mpKeyCommand->isActive()) {
        mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
    }
}

void cStateActDead::move() {
    this->cState::move();
    if (mActDeadRno == 1) {
        if (sGame::getInstance()->isFadeEnd()) {
            mActDeadRno = mActDeadRno + 1u;
            mpModel->resetPos(mpModel->getSafePos());
            mpModel->callbackInjured(false);
            if (mpModel->isCtrlPlayer()) {
                static_cast<uHuman*>(mpModel)->startChangeTrp(0.0f, 1.0f, 15.0f);
                sGame::getInstance()->fadeIn(15.0f, 0u);
            }
        }
    } else {
        if (mActDeadRno == 0) {
            if (mpModel->isMaster()) {
                if (mpModel->getStateLivePtr()->getStateNo() != 513) {
                    if (mpModel->getStateLivePtr()->getStateNo() != 514) {
                        if (mpModel->getStateLivePtr()->getStateNo() != 515) {
                            if (mStateNo == 261) {
                                if (!mpModel->isNowSafePos()) {
                                    if (mpModel->mIsHumanEnemy) {
                                        mActDeadRno = 2;
                                        mpModel->callbackInjured(false);
                                    } else {
                                        mActDeadRno = 1;
                                        if (mpModel->isCtrlPlayer()) {
                                            sGame::getInstance()->fadeOut(15.0f, 0u);
                                        }
                                    }
                                } else {
                                    mActDeadRno = 2;
                                    mpModel->callbackInjured(false);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cStateActDead::final() {
    if (mpModel->isMaster()) {
        if (mpModel->isCtrlPlayer()) {
            if (!sGame::getInstance()->isFadeEnd()) {
                if (sGame::getInstance()->isFadeIn()) {
                    if (sGame::getInstance()->isFadeOut()) {
                        sGame::getInstance()->fadeIn(15.0f, 0u);
                    }
                } else {
                    sGame::getInstance()->fadeIn(15.0f, 0u);
                }
            } else {
                if (sGame::getInstance()->isFadeOut()) {
                    sGame::getInstance()->fadeIn(15.0f, 0u);
                }
            }
        }
    }
    if (mpHuman->mpKeyCommand != nullptr) {
        if (mpHuman->mpKeyCommand->isActive()) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_OCD);
        }
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 602u, static_cast<MtObject*>(mpModel));
    this->cState::final();
}

void cStateSlipSlope::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    static_cast<uHuman*>(mpModel)->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(0, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() == 191) {
        mDefaultEndAction = 192;
    } else {
        mDefaultEndAction = 194;
    }
}

void cStateSlipSlope::move() {
    this->cState::move();
}

void cStateSlipSlope::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

void cStateJob05ElementChange::init() {
    cStateHumanBase::init();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, Job05ElementChangeActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    mStep = 0;
    mStep2 = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mTime = 0.0f;
    mIsCancel = false;
}

void cStateJob05ElementChange::move() {
    cState::move();
    mTime += mpHuman->getDeltaTime();
    switch (mStep) {
    case 0:
        mpHuman->mpJob05->resetTmpElementType();
        if (mpHuman->isMyPlayer()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 211, mpHuman);
        }
        mStep++;
        break;
    case 1:
        if (mpHuman->isMaster()) {
            if (mpHuman->mpJob05->changeElement(static_cast<cpJob05::CHANGE_ELEMENT_MODE>(mElementChangeMode))) {
                if (mpHuman->isMyPlayer()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 212, mpHuman);
                }
                if (mpHuman->isObjStatus(1)) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB_05_ELEMENT_CHANGE_END);
                    mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_JOB_05_ELEMENT_CHANGE_END);
                } else {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB_05_ELEMENT_CHANGE_AIR_END);
                    mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_JOB_05_ELEMENT_CHANGE_END);
                }
            } else {
                if (mpHuman->getInputPtr()->mBtnInfo.trg.jump) {
                    mIsCancel = true;
                }
                if (mIsCancel && mTime >= 30.0f) {
                    mpHuman->getActionRequestPtr()->requestAction(0);
                }
            }
        }
        break;
    }
    switch (mStep2) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(MOT_BASE) > 0) {
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(mpHuman, -1);
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(1ul << 56, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 5, 26, param, mpHuman);
            mpHuman->mpEffectStatusManager->onSyncFlag(1ul << 56);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 170, mpHuman, mpHuman, 150);
            mStep2++;
        }
        break;
    case 1:
        mpHuman->mpEffectStatusManager->onSyncFlag(1ul << 56);
        break;
    }
}

void cStateJob05ElementChange::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
    sSound* t0 = sSound::getInstance();
    static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 150u, static_cast<MtObject*>(mpHuman));
}

void cStateJob05Provoke::init() {
    cStateHumanBase::init();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job05ProvokeActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    u32 SERequestNo;
    u32 EFFRequestNo;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(nHuman::ACT_JOB_05_PROVOKE_LOOP_00, nHuman::JOB_ID_05);
    mSkillLv = mpHuman->getNormalSkillLv(skillID);
    if (mSkillLv > 0) {
        mAddHate = mpHuman->getJobAdjustParam(5);
        mSubHate = mpHuman->getJobAdjustParam(7);
        SERequestNo = 161;
        EFFRequestNo = 13;
    } else {
        mAddHate = mpHuman->getJobAdjustParam(4);
        mSubHate = mpHuman->getJobAdjustParam(6);
        SERequestNo = 151;
        EFFRequestNo = 1;
    }
    s32 level;
    s32 value;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0079, level, value, 0)) {
        f32 rate = value / 100.0f;
        mAddHate *= rate;
    }
    mTimer = 0.0f;
    mIsHateUpEnable = false;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, -1);
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(1ul << 48, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 5, EFFRequestNo, param, mpHuman);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), SERequestNo, mpHuman, mpHuman, 150);
    mTimer = mpHuman->getJobAdjustParam(3);
    if (mpHuman->mpJob05 != nullptr && mpHuman->mpJob05->isActive()) {
        f32 time = mpHuman->getJobAdjustParam(50);
        mpHuman->mpJob05->setHateAttackMinimumMoveTime(time);
    }
}

void cStateJob05Provoke::move() {
    cState::move();
    mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ULL);
    cHumanActBase* pAct = static_cast<cHumanActBase*>(mpHuman->getActMgrPtr()->getAction());
    if (pAct != nullptr) {
        pAct->setSkillLevel(nHuman::HM_SKILL_LV_NONE);
    }
    bool isStaminaDecrease = nHumanActUtility::cheakSequence(*mpHuman, 15, 1, MOT_BASE);
    bool isStaminaRecover = nHumanActUtility::cheakSequence(*mpHuman, 14, 1, MOT_BASE);
    if (isStaminaDecrease) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 1, mSkillLv + 1, true);
        s32 ab_lv;
        s32 ab_param;
        if (mpHuman->getContextPlayerInfo() && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0343, ab_lv, ab_param, 0)) {
            f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
            mpHuman->getStaminaCtrl().setExtDecreaseRate(ab_value * mpHuman->getStaminaCtrl().getExtDecreaseRate());
        }
    }
    if (isStaminaRecover) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 3, 1, true);
    }
    if (isHateUpEnable()) {
        if (mTimer <= 0.0f && sEnemyManager::getInstance()->getUnitNum() != 0) {
            MtTypedArray<uCharacter> ar;
            for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
                uCharacter* pEm = sEnemyManager::getInstance()->getUnit<uCharacter>(i);
                if (pEm != nullptr && pEm->isCharacter()) {
                    if (mpHuman->isMyPlayer()) {
                        nDDOUtility::requestOnTutorialFlg(20);
                    }
                    f32 lengthSq = (pEm->getPos() - mpModel->getPos()).lengthSq();
                    f32 range = mpHuman->getJobAdjustParam(2);
                    if (pEm->isEnemy()) {
                        uEnemy* pEnemy = static_cast<uEnemy*>(pEm);
                        f32 extend_dist = pEnemy->getJob05ProvokeExtendDist();
                        if (extend_dist > 0.0f) {
                            range += extend_dist;
                        }
                    }
                    if (lengthSq < nDDOMath::Sq(range)) {
                        ar.add(pEm);
                    }
                }
            }
            f32 hateHeightRange = mpHuman->getJobAdjustParam(74);
            if (ar.length() > 0) {
                for (u32 i = 0; i < ar.length(); i++) {
                    uCharacter* pEm = ar.at(i);
                    if (pEm != nullptr) {
                        cEvaluationName::cEvaluation* pEva = pEm->getEvaluation();
                        if (pEva != nullptr) {
                            pEva->addEvaluationLimitHeight(mpHuman, 5, mAddHate, mSubHate, false, true, 0.0f, false, hateHeightRange);
                        }
                    }
                }
                f32 interval = mpHuman->getJobAdjustParam(3);
                mTimer += interval;
                if (mpHuman->getJob() == nHuman::JOB_ID_05) {
                    f32 addGage = mpHuman->getJobAdjustParam(99) / (30.0f / interval);
                    mpHuman->mpJob05->addGuardCharge(addGage, false);
                }
            }
        }
        mTimer -= mpModel->getDeltaTime();
    }
}

void cStateJob05Provoke::final() {
    this->cState::final();
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 150u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 150);
    mpHuman->recoverCommandTblList();
    mIsHateUpEnable = false;
    if (mpHuman->mpJob05 == nullptr) {
        return;
    }
    if (!mpHuman->mpJob05->isActive()) {
        return;
    }
    mpHuman->mpJob05->mHateAttackMinimumMoveTimer = 0.0f;
}

void cStateJob02Wire::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

void cStateJob02Wire::move() {
    this->cState::move();
    uJobEquip* pWire = mpHuman->getWireModel();
    if (pWire == nullptr) {
        return;
    }
    pWire->mPartsDisp[0] = (pWire->mPartsDisp[0] & 0xFFFFFFF9u) | 4u;
}

void cStateJob02Wire::final() {
    this->cState::final();
    uJobEquip* pWire = mpHuman->getWireModel();
    if (pWire == nullptr) {
        return;
    }
    pWire->mPartsDisp[0] = (pWire->mPartsDisp[0] & 0xFFFFFFF9u) | 2u;
}

void cStateJob02_CS01::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

void cStateJob02_CS01::move() {
    this->cState::move();
}

void cStateJob02_CS01::final() {
    this->cState::final();
    mAttackTargetUID_CS01 = 0;
}

void cStateJob04ChantCircle::init() {
    this->cStateChantBase::init();
    mpHuman->backupCommandTblList();
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job04ChantActCommand);
    }
    rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    u32 indexSe = 0;
    f32 chantTime = 3000.0f;
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    switch (actNo) {
    case nHuman::ACT_JOB04_CUSTOM03:
    case nHuman::ACT_JOB04_CUSTOM04:
        mIndexEf = 12;
        chantTime = mpHuman->getJobAdjustParam(2);
        indexSe = 1;
        break;
    case nHuman::ACT_JOB04_CUSTOM01:
    case nHuman::ACT_JOB04_CUSTOM02:
        mIndexEf = 8;
        chantTime = mpHuman->getJobAdjustParam(2);
        indexSe = 1;
        break;
    }
    if (pResource != nullptr) {
        sEffectExt::EfcParam param;
        MtVector3 WorldOffset = MtVector3(-20.0f, 140.0f, 80.0f).transformCoord(mpHuman->getWorldMatrix(-1));
        param.setParent(mpHuman, -1);
        param.setLocalPos(mpHuman, -1, WorldOffset);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000ul, sEffectExt::EFC_END_TYPE_NONE, pResource, mIndexEf, 0, param, mpHuman);
        mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ul);
    }
    mpHuman->getWorldMatrix(-1);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), indexSe, mpHuman, mpHuman, -1);
    mpHuman->getChargeCtrlPtr()->setupChargeStart(1, true, 1);
    mpModel->getChargeCtrlPtr()->setChargeParm(0, chantTime, 1.0f, 7.0f);
    mpHuman->getChargeCtrlPtr()->requestChargeStart();
}

void cStateJob04ChantCircle::move() {
    cState::move();
    cStateChantBase::mIsChantComplete = mpHuman->getChargeCtrlPtr()->isChargeComplete();
    if (mpHuman->isMaster()) {
        mIsChantComplete = mpHuman->getChargeCtrlPtr()->isChargeComplete();
    } else {
        cContextInterface& pCon = mpHuman->getContextInterface();
        u16 work = pCon.getCustomWork();
        if (work & 4) {
            mIsChantComplete = true;
        }
    }
    if (!mIsOnce && mIsChantComplete) {
        mpHuman->getWorldMatrix(-1);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 2, mpHuman, mpHuman, -1);
    }
    mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ULL);
    if (!mIsOnce && mIsChantComplete) {
        mpHuman->mpEffectStatusManager->offSyncFlag(0x5000000000000ULL);
        rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        if (pResource != nullptr) {
            if (mpHuman->mpEffectStatusManager != nullptr && mpHuman->mpEffectProvider != nullptr) {
                sEffectExt::EfcParam param;
                MtVector3 WorldOffset = MtVector3(-20.0f, 140.0f, 80.0f).transformCoord(mpHuman->getWorldMatrix(-1));
                param.setParent(mpHuman, -1);
                param.setLocalPos(mpHuman, -1, WorldOffset);
                mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x2000000000000ULL, sEffectExt::EFC_END_TYPE_NONE, pResource, 2, mIndexEf, param, mpHuman);
                mpHuman->mpEffectStatusManager->onSyncFlag(0x2000000000000ULL);
            }
            sEffectExt::EfcParam param;
            MtVector3 offset(-20.0f, 140.0f, 80.0f);
            MtVector3 WorldOffset = offset.transformCoord(mpHuman->getWorldMatrix(-1));
            param.setParent(mpHuman, -1);
            param.setLocalPos(mpHuman, -1, WorldOffset);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pResource, mIndexEf, 1, param, mpHuman);
        }
        mIsOnce = true;
    }
    if (mIsChantComplete) {
        mpHuman->mpEffectStatusManager->onSyncFlag(0x2000000000000ULL);
    }
}

void cStateJob04ChantCircle::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFFEFFFFFFFFFFFFul;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 0u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    this->cState::final();
    mpHuman->getChargeCtrlPtr()->endCharge();
    mpHuman->recoverCommandTblList();
}

void cStateActStaminaOut::init() {
    cStateHumanBase::init();
    if (!mpHuman->mIsHumanEnemy) {
        mpHuman->setTouchType(nDDOModel::TOUCH_STAMINA_RESCUE);
    }
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, StaminaOutCommand);
        mpKeyCommand->setCommandTbl(0, nullptr);
        mpKeyCommand->setCommandTbl(1, nullptr);
    }
}

void cStateActStaminaOut::move() {
    this->cState::move();
}

void cStateActStaminaOut::final() {
    this->cState::final();
    mpModel->clearTouchType(nDDOModel::TOUCH_STAMINA_RESCUE);
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void cStateActJob07AttackL::init() {
    cStateHumanBase::init();
    mpHuman->mpJob07->setCanAttackL(false);
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(1, Job07BaseLCommand);
        mpKeyCommand->setCommandTbl(0, nullptr);
        mpKeyCommand->setCommandTbl(2, nullptr);
        mIsChangeCommand = true;
    }
    mIsLv2 = false;
}

void cStateActJob07AttackL::chargeInit(f32 time, bool flg) {
    mIsEffectActive = false;
    cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
    pCharge->setupChargeStart(1, true, 0);
    f32 justframe = 7.0f;
    s32 level, param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0180, level, param, 0)) {
        justframe *= (static_cast<f32>(param) / 100.0f);
    }
    pCharge->setChargeParm(0, time, 1.0f, justframe);
    mIsLv2 = flg;
    pCharge->requestChargeStart();
    mIsChargeActive = true;
    mTimer = 0.0f;
    if (mpHuman->mpJob07->getFuryLevel() == 0) {
        mIsEffectActive = true;
        effectInit(0x1000000000000, 1, MtVector3::Zero);
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_07) {
        mpHuman->mpJob07->setIsChargeJust(false);
        mpHuman->mpJob07->setCanAttackL(false);
        mpHuman->mpJob07->setMemoryChargeLv(0);
    }
}

void cStateActJob07AttackL::effectInit(u64 no, u32 index, const MtVector3& pos) {
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    u32 jointno = -1;
    rEffectProvider::EffectParam* pPara = pEpv->getEffectInfo()->getEffectParam(4, index);
    if (pPara != nullptr) {
        jointno = pPara->getJointNo();
        param.setParent(mpHuman, jointno);
        mpHuman->mpEffectStatusManager->setSynchronizeEffect(no, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, index, param, mpHuman);
    }
}

void cStateActJob07AttackL::move() {
    cState::move();
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mTimer += mpHuman->getDeltaTime();
    if (mpHuman->mpJob07->getFuryLevel() != 0 && !mIsEffectActive && mTimer > 30.0f) {
        mIsEffectActive = true;
        effectInit(0x1000000000000, 1, MtVector3::Zero);
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (mpModel->getChargeCtrlPtr()->getIsGoingNextLevel() && actNo != nHuman::ACT_JOB_07_BASE_L_RELEASE_C00_F00
        && actNo != nHuman::ACT_JOB_07_BASE_L_RELEASE_C00_F01) {
        if (mpModel->getChargeCtrlPtr()->mNowChargeLevel == 1) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 121, mpHuman, mpHuman, -1);
        } else {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 122, mpHuman, mpHuman, -1);
        }
    }
    if (mIsEffectActive && !mpModel->getChargeCtrlPtr()->isChargeComplete()) {
        mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000);
    }
    if (mpHuman->isMaster() && mpHuman->getInputPtr() != nullptr) {
        if (!(mpHuman->getInputPtr()->mBtnInfo.on.attack2 || mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon || mpHuman->getInputPtr()->mBtnInfo.on.subWeapon)
            || !mpHuman->checkEnableMenuUIAct()) {
            if (mIsChargeActive) {
                mIsChargeActive = false;
                mpHuman->mpJob07->setCanAttackL(true);
                mpHuman->mpJob07->setIsChargeJust(mpModel->getChargeCtrlPtr()->cheackJust());
                mpHuman->mpJob07->setMemoryChargeLv(mpModel->getChargeCtrlPtr()->mNowChargeLevel);
            }
        } else {
            if (!mIsChargeActive) {
                mIsChargeActive = true;
                mpHuman->mpJob07->setCanAttackL(false);
            }
        }
    }
}

void cStateActJob07AttackL::final() {
    this->cState::final();
    if (mpModel->getChargeCtrlPtr() != nullptr) {
        mpModel->getChargeCtrlPtr()->endCharge();
    }
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void cStateActJob07Endure::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

void cStateActJob07Endure::move() {
    this->cState::move();
}

void cStateActJob07Endure::final() {
    this->cState::final();
}

void cStateActJob07Custom11::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    chargeInit();
}

void cStateActJob07Custom11::chargeInit() {
    f32 chargeTime = mpHuman->getJobAdjustParam(0x3f);
    
    mpCharge = mpModel->getChargeCtrlPtr();
    mpCharge->setupChargeStart(1, true, 0);
    mpCharge->setChargeParm(0, chargeTime, 1.0f, 7.0f);
    mpCharge->requestChargeStart();
    mIsCharged = false;
    
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(4, 1);
    sEffectExt::EfcParam param;
    s32 tjoint = -1;
    if (pProParam != nullptr) {
        tjoint = pProParam->getJointNo();
        param.setParent(mpHuman, tjoint);
    }
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 1, param, mpHuman);
}

void cStateActJob07Custom11::move() {
    cState::move();
    if (!mIsCharged) {
        mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000);
        if (mpCharge->mNowChargeLevel == mpCharge->mMaxChargeLevel) {
            mIsCharged = true;
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(4, 0);
            sEffectExt::EfcParam param;
            s32 tjoint = -1;
            if (pProParam != nullptr) {
                tjoint = pProParam->getJointNo();
                param.setParent(mpHuman, tjoint);
            }
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 0, param, mpHuman);
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB07_CUSTOM11_CHARGE_COMPLETE);
        }
    }
}

void cStateActJob07Custom11::final() {
    this->cState::final();
    mpCharge->endCharge();
}

void cStateWallClimb::init() {
    cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(::cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList.elems[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, ::WallClimbCommand);
        mpKeyCommand->setCommandTbl(0, nullptr);
        mpKeyCommand->setCommandTbl(1, nullptr);
    }
}

void cStateWallClimb::updateIK() {
}

void cStateWallClimb::final() {
    this->cState::final();
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    }
    mpHuman->setPivotActive(false);
    mpHuman->setPivotOffset(MtVector3::Zero);
}

void cStateActJob01AttackL::init() {
    cStateHumanBase::init();
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(1, Job01BaseLCommand);
        mpKeyCommand->setCommandTbl(2, nullptr);
        mpKeyCommand->setCommandTbl(0, nullptr);
        mIsChangeCommand = true;
    }
    mIsLv2 = false;
    f32 chrgeTimeLevel01;
    u32 ActNo = nHuman::ACT_JOB_01_BASE_L_CHARGE_01;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ActNo, mpHuman->getJob());
    nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(skillID);
    if (SkillLv != nHuman::HM_SKILL_LV_NONE) {
        chrgeTimeLevel01 = mpHuman->getJobAdjustParam(7);
        mIsLv2 = true;
    } else {
        chrgeTimeLevel01 = mpHuman->getJobAdjustParam(6);
    }
    f32 chargeRate = 1.0f;
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0001, level, abiparam, 1)) {
        chargeRate = abiparam / 100.0f;
    }
    cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
    pCharge->setupChargeStart(1, false, 0);
    pCharge->setChargeParm(0, chrgeTimeLevel01 * chargeRate, 1.0f, 7.0f);
    pCharge->requestChargeStart();
    mIsEffectActive = false;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, 0);
    param.setPos(MtVector3(0.0f, 0.0f, 0.0f));
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(1ul << 48, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 1, param, mpHuman);
}

void cStateActJob01AttackL::setKeyCommand() {
    if (mIsChangeCommand) {
        return;
    }
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
    pCharge->endCharge();
    mpKeyCommand->setCommandTbl(1, Job01BaseLCommand);
    mpKeyCommand->setCommandTbl(0, nullptr);
    mpKeyCommand->setCommandTbl(2, nullptr);
    pCharge->setupChargeStart(1, false, 0);
    mIsLv2 = false;
    f32 chrgeTimeLevel01;
    u32 ActNo = nHuman::ACT_JOB_01_BASE_L_CHARGE_01;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ActNo, mpHuman->getJob());
    nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(skillID);
    if (SkillLv != nHuman::HM_SKILL_LV_NONE) {
        chrgeTimeLevel01 = mpHuman->getJobAdjustParam(7);
        mIsLv2 = true;
    } else {
        chrgeTimeLevel01 = mpHuman->getJobAdjustParam(6);
    }
    f32 chargeRate = 1.0f;
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0001, level, abiparam, 1)) {
        chargeRate = abiparam / 100.0f;
    }
    pCharge->setChargeParm(0, chrgeTimeLevel01 * chargeRate, 1.0f, 7.0f);
    pCharge->requestChargeStart();
    mIsChangeCommand = true;
    mIsEffectActive = false;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, 0);
    param.setPos(MtVector3(0.0f, 0.0f, 0.0f));
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(1ul << 48, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 1, param, mpHuman);
}

void cStateActJob01AttackL::move() {
    this->cState::move();
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if ((actNo - 8195u) <= 1u) {
        mpHuman->getChargeCtrlPtr()->mIsCharging = false;
        if (mIsChangeCommand) {
            if (mpKeyCommand != nullptr) {
                mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
                mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
                mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
                mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
                mIsChangeCommand = false;
            }
        }
    }
    if (!mIsEffectActive) {
        if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
            sSound* t0 = sSound::getInstance();
            rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
            static_cast<sSoundExt*>(t0)->requestSeEx(t1, 110u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
            mIsEffectActive = true;
        } else {
            mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag | 0x1000000000000ul;
        }
    } else {
        mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag | 0x1000000000000ul;
    }
}

void cStateActJob01AttackL::final() {
    this->cState::final();
    if (mpModel->getChargeCtrlPtr() != nullptr) {
        mpModel->getChargeCtrlPtr()->endCharge();
    }
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    mIsChangeCommand = false;
}

void cStateActCatapult::init() {
    cStateHumanBase::init();
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, CatapultActCommand);
        mpKeyCommand->setCommandTbl(1, nullptr);
        mpKeyCommand->setCommandTbl(0, nullptr);
    }
}

void cStateActCatapult::move() {
    this->cState::move();
}

void cStateActCatapult::final() {
    this->cState::final();
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void cStateBow::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    static_cast<uHuman*>(mpModel)->backupCommandTblList();
    if (mpHuman->mpKeyCommand == nullptr) {
        return;
    }
    mpHuman->mpKeyCommand->setCommandTbl(0, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
}

void cStateBow::move() {
    this->cState::move();
}

void cStateBow::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

void cStateActBringOM::init() {
    cStateHumanBase::init();
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, BringOMCommand);
        mpKeyCommand->setCommandTbl(1, BringOMCommandJob);
        mpKeyCommand->setCommandTbl(0, nullptr);
    }
}

void cStateActBringOM::move() {
    this->cState::move();
}

void cStateActBringOM::final() {
    this->cState::final();
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    }
    checkNeedReleseOm();
}

void cStateActBringOM::checkNeedReleseOm() {
    if (!mpHuman->isMaster()) {
        return;
    }
    u32 myActNo = mpHuman->getActMgrPtr()->getActionNo();
    if ((myActNo - 91u) <= 9u) {
        if (((899u >> ((myActNo - 91u) & 31u)) & 1u) == 0) {
            if (mpHuman->getTarget() != nullptr) {
                if (mpHuman->getTarget()->mIsOmModel) {
                    uDDOModel* t0 = mpHuman->getTarget();
                    if (t0->getCatchCtrlPtr() != nullptr) {
                        t0->getCatchCtrlPtr()->throwOm();
                        mpHuman->getCatchCtrlPtr()->forceCancel();
                        t0->getActMgrPtr()->setAction(5u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
    } else {
        if (mpHuman->getTarget() != nullptr) {
            if (mpHuman->getTarget()->mIsOmModel) {
                uDDOModel* t0 = mpHuman->getTarget();
                if (t0->getCatchCtrlPtr() != nullptr) {
                    t0->getCatchCtrlPtr()->throwOm();
                    mpHuman->getCatchCtrlPtr()->forceCancel();
                    t0->getActMgrPtr()->setAction(5u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            }
        }
    }
}

void cStateActSittingChair::init() {
    cStateHumanBase::init();
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, nullptr);
        mpKeyCommand->setCommandTbl(0, nullptr);
        mpKeyCommand->setCommandTbl(1, nullptr);
    }
    invEtherHuman();
    setKeyCommad();
}

void cStateActSittingChair::setKeyCommad() {
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(2, SitChairActCommand);
    }
}

void cStateActSittingChair::move() {
    this->cState::move();
    if (mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 220) {
        return;
    }
    if (mpHuman != nullptr) {
        if (mpHuman->getCtrl() != nullptr) {
            if (mpHuman->getCtrl()->isDispEnable()) {
                if (!mpHuman->getCtrl()->mIsFadeOut) {
                    if (!mpHuman->isMaster()) {
                        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                            if (50.0f > __builtin_sqrtf((((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x)) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y))) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z)))) {
                                mpHuman->startChangeTrp(0.0f, 15.0f);
                            } else {
                                mpHuman->startChangeTrp(1.0f, 15.0f);
                            }
                        }
                    }
                }
            }
        } else {
            if (!mpHuman->isMaster()) {
                if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                    if (50.0f > __builtin_sqrtf((((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x)) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y))) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z)))) {
                        mpHuman->startChangeTrp(0.0f, 15.0f);
                    } else {
                        mpHuman->startChangeTrp(1.0f, 15.0f);
                    }
                }
            }
        }
    } else {
        if (!mpHuman->isMaster()) {
            if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                if (50.0f > __builtin_sqrtf((((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().x - mpHuman->getWorldPos().x)) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().y - mpHuman->getWorldPos().y))) + ((sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z) * (sPlayerManager::getInstance()->getMyPlayer()->getWorldPos().z - mpHuman->getWorldPos().z)))) {
                    mpHuman->startChangeTrp(0.0f, 15.0f);
                } else {
                    mpHuman->startChangeTrp(1.0f, 15.0f);
                }
            }
        }
    }
}

void cStateActSittingChair::final() {
    this->cState::final();
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    }
    mpHuman->startChangeTrp(1.0f, 15.0f);
}

void cStateActPutLever::init() {
    cStateHumanBase::init();
    mIsItemMode = false;
    if (mpModel->getContextInterface().isCustomWork(2)) {
        mIsItemMode = true;
    }
    mpKeyCommand = static_cast<cpKeyCommand*>(mpModel->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand == nullptr || mIsItemMode) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
    }
    mpKeyCommand->setCommandTbl(2, nullptr);
    mpKeyCommand->setCommandTbl(0, nullptr);
    mpKeyCommand->setCommandTbl(1, nullptr);
}

void cStateActPutLever::move() {
    this->cState::move();
}

void cStateActPutLever::setKeyCommad() {
    if (mIsItemMode) {
        return;
    }
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void cStateActPutLever::final() {
    this->cState::final();
    if (mpKeyCommand == nullptr) {
        return;
    }
    if (!mIsItemMode) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    }
}

void cStateActClimbLadder::init() {
    cStateHumanBase::init();
    mpKeyCommand = static_cast<cpKeyCommand*>(mpHuman->getRootComponent()->find(cpKeyCommand::DTI, true, true));
    if (mpKeyCommand != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            mCommandTblList[i] = mpKeyCommand->getCommandTbl(i);
        }
        mpKeyCommand->setCommandTbl(2, ClimbLadderCommand);
        mpKeyCommand->setCommandTbl(1, ClimbLadderCommandJob);
        mpKeyCommand->setCommandTbl(0, nullptr);
    }
    mDefaultEndAction = nHuman::ACT_CLIMB_LADDER_LOOP;
}

void cStateActClimbLadder::move() {
    this->cState::move();
}

void cStateActClimbLadder::final() {
    this->cState::final();
    if (mpKeyCommand == nullptr) {
        return;
    }
    mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
    mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
    mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
    mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
}

void cStateActDodgeAction::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    mDodgeTargetUID = 0;
    mIsDodgeSuccess = false;
    if (mDodgeLockOnTarget.mRefIdx > -1) {
        mDodgeLockOnTarget.mpPtr = nullptr;
    }
}

void cStateActDodgeAction::resetInfo() {
    mDodgeTargetUID = 0;
    mIsDodgeSuccess = false;
    if (mDodgeLockOnTarget.mRefIdx > -1) {
        mDodgeLockOnTarget.mpPtr = nullptr;
    }
}

void cStateActDodgeAction::move() {
    this->cState::move();
}

void cStateActDodgeAction::final() {
    this->cState::final();
}

MtVector3 cStateActDodgeAction::getDodgeLockOnTargetPos() {
    if (mDodgeLockOnTarget.mpPtr != nullptr) {
        return mDodgeLockOnTarget.mpPtr->mPos;
    } else {
        return MtVector3::Zero;
    }
}

void cStateActJob05CS08::init() {
    cStateActCatch::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job05CS08ActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
}

void cStateActJob05CS08::move() {
    this->cStateActCatch::move();
}

void cStateActJob05CS08::final() {
    this->cStateActCatch::final();
    mpHuman->recoverCommandTblList();
}

void cStateActJob05CS12::init() {
    cStateHumanBase::init();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job05CS12ActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
}

void cStateActJob05CS12::move() {
    this->cState::move();
}

void cStateActJob05CS12::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

void cStateActJob04CircleShift::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    shiftSetup();
}

void cStateActJob04CircleShift::shiftSetup() {
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job04CircleShiftActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    mIsChangedKey = true;
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->getJob() == nHuman::JOB_ID_04) {
            pHm->mpJob04->BeginCircleShift();
            mIsRecoverCircle = false;
        }
    }
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, 0);
    param.setPos(MtVector3(0.0f, 0.0f, 0.0f));
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x4000000000000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 7, 0, param, mpHuman);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 0x6fu, mpHuman, mpHuman, -1);
    mIsCalledSe = false;
}

void cStateActJob04CircleShift::move() {
    this->cState::move();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct == 8215) {
        if (!mIsCalledSe) {
            mIsCalledSe = true;
            sSound* t0 = sSound::getInstance();
            rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
            static_cast<sSoundExt*>(t0)->requestSeEx(t1, 110u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    } else {
        mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag | 0x4000000000000ul;
    }
}

void cStateActJob04CircleShift::endShift() {
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->getJob() == nHuman::JOB_ID_04) {
            if (!mIsRecoverCircle) {
                pHm->mpJob04->FinishCircleShift();
                mIsRecoverCircle = true;
            }
        }
    }
    if (mIsChangedKey) {
        mpHuman->recoverCommandTblList();
        mIsChangedKey = false;
    }
}

void cStateActJob04CircleShift::final() {
    cState::final();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->getJob() == nHuman::JOB_ID_04) {
            if (!mIsRecoverCircle) {
                pHm->mpJob04->FinishCircleShift();
                mIsRecoverCircle = true;
            }
        }
        if (!mIsCalledSe) {
            mIsCalledSe = true;
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pHm->mpMotionSe->getRequest(3), 110, pHm, pHm, -1);
        }
    }
    if (mIsChangedKey) {
        mpHuman->recoverCommandTblList();
        mIsChangedKey = false;
    }
}

void cStateJob09ElementChange::init() {
    cStateHumanBase::init();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job09ElementChangeActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    mStep = 0;
    mStep2 = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
}

void cStateJob09ElementChange::move() {
    this->cState::move();
    if (mStep == 1) {
        if (mpHuman->isMaster()) {
            if (mpHuman->mpJob09->changeElement()) {
                uHuman* t0 = mpHuman;
                if (t0->isMaster()) {
                    if (t0->uDDOModel::mIsPlayer) {
                        sSound* t1 = sSound::getInstance();
                        static_cast<sSoundExt*>(t1)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 227u, static_cast<MtObject*>(mpHuman));
                        if (mpHuman->mpJob09->mGUIDispState == cpJob09::GS_ELEMENT_CHANGE) {
                            mpHuman->mpJob09->mGUIDispState = cpJob09::GS_NONE;
                        }
                        mpHuman->mpJob09->mElemDecide = true;
                        mStep = mStep + 1u;
                    } else {
                        if (mpHuman->mpJob09->mGUIDispState == cpJob09::GS_ELEMENT_CHANGE) {
                            mpHuman->mpJob09->mGUIDispState = cpJob09::GS_NONE;
                        }
                        mpHuman->mpJob09->mElemDecide = true;
                        mStep = mStep + 1u;
                    }
                } else {
                    if (mpHuman->mpJob09->mGUIDispState == cpJob09::GS_ELEMENT_CHANGE) {
                        mpHuman->mpJob09->mGUIDispState = cpJob09::GS_NONE;
                    }
                    mpHuman->mpJob09->mElemDecide = true;
                    mStep = mStep + 1u;
                }
            }
        }
    } else {
        if (mStep == 0) {
            mpHuman->mpJob09->initElementChange();
            uHuman* t2 = mpHuman;
            if (t2->isMaster()) {
                if (t2->uDDOModel::mIsPlayer) {
                    sSound* t3 = sSound::getInstance();
                    static_cast<sSoundExt*>(t3)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 221u, static_cast<MtObject*>(mpHuman));
                    mStep = mStep + 1u;
                } else {
                    mStep = mStep + 1u;
                }
            } else {
                mStep = mStep + 1u;
            }
        }
    }
}

void cStateJob09ElementChange::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
    if (mpHuman->mpJob09->mGUIDispState != cpJob09::GS_ELEMENT_CHANGE) {
        return;
    }
    mpHuman->mpJob09->mGUIDispState = cpJob09::GS_NONE;
}

void cStateJob09GoldBody::init() {
    cStateHumanBase::init();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job09GoldBodyActCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
}

void cStateJob09GoldBody::move() {
    cState::move();
    switch (mStep) {
    case 0:
        mpHuman->mpJob09->startGoldBody();
        mStep++;
        break;
    case 1:
        if (mpHuman->isMaster()) {
            if (mpHuman->isObjStatus(2)) {
                if (mpHuman->mpJob09->checkIsEndGoldBody(true)) {
                    mCancleReservationAir = true;
                }
            }
            if (mpHuman->isObjStatus(1)) {
                if (mCancleReservationAir || mpHuman->mpJob09->checkIsEndGoldBody(false)) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB09_CUSTOM08_END);
                }
            }
        }
        break;
    }
}

void cStateJob09GoldBody::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

void cStateJob05GuardImpact::init() {
    cStateHumanBase::init();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(2, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(0, nullptr);
    mpHuman->mpKeyCommand->setCommandTbl(1, Job05GuardImpactCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, nullptr);
    if (mpHuman->mpJob05 != nullptr) {
        mpHuman->mpJob05->setCanAttackCS13(false);
        mpHuman->mpJob05->setCS13AdjAttack(false);
        mpHuman->mpJob05->setCS13UseSpCamera(false);
    }
    mRno = 0;
    mRnoSe = 0;
}

void cStateJob05GuardImpact::move() {
    cState::move();
    if (mpHuman->isMaster() && mpHuman->mpJob05 != nullptr) {
        if (!mBtnReleased) {
            bool check_trg = nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)
                || nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_1, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE);
            mBtnReleased = mpHuman->mpJob05->isCS13BtnReleased(check_trg);
        }
        switch (mRno) {
        case 0: {
            bool can_cancle = false;
            if (mpHuman->isMotionEnd(MOT_BASE)) {
                can_cancle = true;
            }
            if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
                can_cancle = true;
            }
            if (!can_cancle) {
                break;
            }
            mRno++;
        }
        case 1:
            if (mBtnReleased) {
                mpHuman->mpJob05->setCanAttackCS13(true);
            }
            break;
        }
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_JOB_GENERAL, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            mpHuman->mpJob05->setCS13UseSpCamera(true);
        }
    }
    switch (mRnoSe) {
    case 0:
        if (mpHuman->mpJob05->isCS13AdvAttack()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 102, mpHuman, mpHuman->getWorldPos());
            mRnoSe++;
        }
        break;
    case 1:
        mpHuman->requestOutline(29);
        break;
    }
}

void cStateJob05GuardImpact::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

void cStateJob10LimitBreak::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

void cStateJob10LimitBreak::move() {
    this->cState::move();
}

void cStateJob10LimitBreak::final() {
    this->cState::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->reqBoostMode(cpJob10::BOOST_MODE_BREAK);
}

const MtDTI& cStateHumanBase::getDTI() const {
    return cStateHumanBase::DTI;
}

const MtDTI& cStateActCliff::getDTI() const {
    return cStateActCliff::DTI;
}

const MtDTI& cStateActDead::getDTI() const {
    return cStateActDead::DTI;
}

const MtDTI& cStateJob05ElementChange::getDTI() const {
    return cStateJob05ElementChange::DTI;
}

const MtDTI& cStateChantBase::getDTI() const {
    return cStateChantBase::DTI;
}

const MtDTI& cStateMagicChant::getDTI() const {
    return cStateMagicChant::DTI;
}

const MtDTI& cStateMagicShot::getDTI() const {
    return cStateMagicShot::DTI;
}

const MtDTI& cStateJob04ChantCircle::getDTI() const {
    return cStateJob04ChantCircle::DTI;
}

const MtDTI& cStateBow::getDTI() const {
    return cStateBow::DTI;
}

const MtDTI& cStateJob05Guard::getDTI() const {
    return cStateJob05Guard::DTI;
}

const MtDTI& cStateJob01Guard::getDTI() const {
    return cStateJob01Guard::DTI;
}

const MtDTI& cStateActEnemyClimb::getDTI() const {
    return cStateActEnemyClimb::DTI;
}

const MtDTI& cStateSlipSlope::getDTI() const {
    return cStateSlipSlope::DTI;
}

const MtDTI& cStateJob05Provoke::getDTI() const {
    return cStateJob05Provoke::DTI;
}

const MtDTI& cStateJob02Wire::getDTI() const {
    return cStateJob02Wire::DTI;
}

const MtDTI& cStateJob02_CS01::getDTI() const {
    return cStateJob02_CS01::DTI;
}

const MtDTI& cStateActStaminaOut::getDTI() const {
    return cStateActStaminaOut::DTI;
}

const MtDTI& cStateActJob07AttackL::getDTI() const {
    return cStateActJob07AttackL::DTI;
}

const MtDTI& cStateActJob07Endure::getDTI() const {
    return cStateActJob07Endure::DTI;
}

const MtDTI& cStateActJob07Custom11::getDTI() const {
    return cStateActJob07Custom11::DTI;
}

const MtDTI& cStateWallClimb::getDTI() const {
    return cStateWallClimb::DTI;
}

const MtDTI& cStateActJob01AttackL::getDTI() const {
    return cStateActJob01AttackL::DTI;
}

const MtDTI& cStateActCatapult::getDTI() const {
    return cStateActCatapult::DTI;
}

const MtDTI& cStateActBringOM::getDTI() const {
    return cStateActBringOM::DTI;
}

const MtDTI& cStateActSittingChair::getDTI() const {
    return cStateActSittingChair::DTI;
}

const MtDTI& cStateActPutLever::getDTI() const {
    return cStateActPutLever::DTI;
}

const MtDTI& cStateActClimbLadder::getDTI() const {
    return cStateActClimbLadder::DTI;
}

const MtDTI& cStateActDodgeAction::getDTI() const {
    return cStateActDodgeAction::DTI;
}

const MtDTI& cStateActJob05CS08::getDTI() const {
    return cStateActJob05CS08::DTI;
}

const MtDTI& cStateActJob05CS12::getDTI() const {
    return cStateActJob05CS12::DTI;
}

const MtDTI& cStateActJob04CircleShift::getDTI() const {
    return cStateActJob04CircleShift::DTI;
}

const MtDTI& cStateJob09ElementChange::getDTI() const {
    return cStateJob09ElementChange::DTI;
}

const MtDTI& cStateJob09GoldBody::getDTI() const {
    return cStateJob09GoldBody::DTI;
}

const MtDTI& cStateJob05GuardImpact::getDTI() const {
    return cStateJob05GuardImpact::DTI;
}

const MtDTI& cStateJob10LimitBreak::getDTI() const {
    return cStateJob10LimitBreak::DTI;
}

const MtDTI& cStateJob05ElementChangeA::getDTI() const {
    return cStateJob05ElementChangeA::DTI;
}

const MtDTI& cStateJob05ElementChangeB::getDTI() const {
    return cStateJob05ElementChangeB::DTI;
}

inline cStateHumanBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateHumanBase::MyDTI cStateHumanBase::DTI("cStateHumanBase", &::cStateAction::DTI, 56ul, 0u, 0u);

inline cStateMagicChant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateMagicChant::MyDTI cStateMagicChant::DTI("cStateMagicChant", &::cStateHumanBase::DTI, 152ul, 0u, 0u);

inline cStateMagicShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateMagicShot::MyDTI cStateMagicShot::DTI("cStateMagicShot", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateChantBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateChantBase::MyDTI cStateChantBase::DTI("cStateChantBase", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateActCliff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActCliff::MyDTI cStateActCliff::DTI("cStateActCliff", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateActEnemyClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActEnemyClimb::MyDTI cStateActEnemyClimb::DTI("cStateActEnemyClimb", &::cStateHumanBase::DTI, 128ul, 0u, 0u);

inline cStateActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActDead::MyDTI cStateActDead::DTI("cStateActDead", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateSlipSlope::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateSlipSlope::MyDTI cStateSlipSlope::DTI("cStateSlipSlope", &::cStateHumanBase::DTI, 56ul, 0u, 0u);

inline cStateJob02Wire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob02Wire::MyDTI cStateJob02Wire::DTI("cStateJob02Wire", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateJob02_CS01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob02_CS01::MyDTI cStateJob02_CS01::DTI("cStateJob02_CS01", &::cStateHumanBase::DTI, 72ul, 0u, 0u);

inline cStateJob04ChantCircle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob04ChantCircle::MyDTI cStateJob04ChantCircle::DTI("cStateJob04ChantCircle", &::cStateChantBase::DTI, 64ul, 0u, 0u);

inline cStateJob05Guard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05Guard::MyDTI cStateJob05Guard::DTI("cStateJob05Guard", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateJob01Guard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob01Guard::MyDTI cStateJob01Guard::DTI("cStateJob01Guard", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateJob05Provoke::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05Provoke::MyDTI cStateJob05Provoke::DTI("cStateJob05Provoke", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateJob05ElementChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05ElementChange::MyDTI cStateJob05ElementChange::DTI("cStateJob05ElementChange", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateJob05ElementChangeA::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05ElementChangeA::MyDTI cStateJob05ElementChangeA::DTI("cStateJob05ElementChangeA", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateJob05ElementChangeB::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05ElementChangeB::MyDTI cStateJob05ElementChangeB::DTI("cStateJob05ElementChangeB", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateActJob05CS08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob05CS08::MyDTI cStateActJob05CS08::DTI("cStateActJob05CS08", &::cStateActCatch::DTI, 56ul, 0u, 0u);

inline cStateActJob05CS12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob05CS12::MyDTI cStateActJob05CS12::DTI("cStateActJob05CS12", &::cStateHumanBase::DTI, 56ul, 0u, 0u);

inline cStateActStaminaOut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActStaminaOut::MyDTI cStateActStaminaOut::DTI("cStateActStaminaOut", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateWallClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateWallClimb::MyDTI cStateWallClimb::DTI("cStateWallClimb", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateActJob07AttackL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob07AttackL::MyDTI cStateActJob07AttackL::DTI("cStateActJob07AttackL", &::cStateHumanBase::DTI, 104ul, 0u, 0u);

inline cStateActJob07Endure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob07Endure::MyDTI cStateActJob07Endure::DTI("cStateActJob07Endure", &::cStateHumanBase::DTI, 56ul, 0u, 0u);

inline cStateActJob07Custom11::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob07Custom11::MyDTI cStateActJob07Custom11::DTI("cStateActJob07Custom11", &::cStateHumanBase::DTI, 112ul, 0u, 0u);

inline cStateActJob01AttackL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob01AttackL::MyDTI cStateActJob01AttackL::DTI("cStateActJob01AttackL", &::cStateHumanBase::DTI, 112ul, 0u, 0u);

inline cStateActCatapult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActCatapult::MyDTI cStateActCatapult::DTI("cStateActCatapult", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateBow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateBow::MyDTI cStateBow::DTI("cStateBow", &::cStateHumanBase::DTI, 56ul, 0u, 0u);

inline cStateActBringOM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActBringOM::MyDTI cStateActBringOM::DTI("cStateActBringOM", &::cStateHumanBase::DTI, 104ul, 0u, 0u);

inline cStateActSittingChair::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActSittingChair::MyDTI cStateActSittingChair::DTI("cStateActSittingChair", &::cStateHumanBase::DTI, 104ul, 0u, 0u);

inline cStateActPutLever::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActPutLever::MyDTI cStateActPutLever::DTI("cStateActPutLever", &::cStateHumanBase::DTI, 112ul, 0u, 0u);

inline cStateActClimbLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActClimbLadder::MyDTI cStateActClimbLadder::DTI("cStateActClimbLadder", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

inline cStateActDodgeAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActDodgeAction::MyDTI cStateActDodgeAction::DTI("cStateActDodgeAction", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

inline cStateActJob04CircleShift::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActJob04CircleShift::MyDTI cStateActJob04CircleShift::DTI("cStateActJob04CircleShift", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateJob09ElementChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob09ElementChange::MyDTI cStateJob09ElementChange::DTI("cStateJob09ElementChange", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateJob09GoldBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob09GoldBody::MyDTI cStateJob09GoldBody::DTI("cStateJob09GoldBody", &::cStateHumanBase::DTI, 64ul, 0u, 0u);

inline cStateJob05GuardImpact::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob05GuardImpact::MyDTI cStateJob05GuardImpact::DTI("cStateJob05GuardImpact", &::cStateHumanBase::DTI, 72ul, 0u, 0u);

inline cStateJob10LimitBreak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateJob10LimitBreak::MyDTI cStateJob10LimitBreak::DTI("cStateJob10LimitBreak", &::cStateHumanBase::DTI, 56ul, 0u, 0u);

