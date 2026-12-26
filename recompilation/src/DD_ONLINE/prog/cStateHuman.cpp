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

const MtDTI& cStateActBringOM::getDTI() const {
    return cStateActBringOM::DTI;
}

__attribute__((weak)) void cStateActBringOM::init() {
    DDON_STUB("cStateActBringOM::init")
    /* stub */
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

MtObject* cStateActBringOM::MyDTI::newInstance() const {
    return new (16u) cStateActBringOM;
}

const MtDTI& cStateActCatapult::getDTI() const {
    return cStateActCatapult::DTI;
}

__attribute__((weak)) void cStateActCatapult::init() {
    DDON_STUB("cStateActCatapult::init")
    /* stub */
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

MtObject* cStateActCatapult::MyDTI::newInstance() const {
    return new (16u) cStateActCatapult;
}

const MtDTI& cStateActCliff::getDTI() const {
    return cStateActCliff::DTI;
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

MtObject* cStateActCliff::MyDTI::newInstance() const {
    return new (16u) cStateActCliff;
}

const MtDTI& cStateActClimbLadder::getDTI() const {
    return cStateActClimbLadder::DTI;
}

__attribute__((weak)) void cStateActClimbLadder::init() {
    DDON_STUB("cStateActClimbLadder::init")
    /* stub */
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

MtObject* cStateActClimbLadder::MyDTI::newInstance() const {
    return new (16u) cStateActClimbLadder;
}

const MtDTI& cStateActDead::getDTI() const {
    return cStateActDead::DTI;
}

__attribute__((weak)) void cStateActDead::init() {
    DDON_STUB("cStateActDead::init")
    /* stub */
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

MtObject* cStateActDead::MyDTI::newInstance() const {
    return new (16u) cStateActDead;
}

const MtDTI& cStateActDodgeAction::getDTI() const {
    return cStateActDodgeAction::DTI;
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

void cStateActDodgeAction::move() {
    this->cState::move();
}

void cStateActDodgeAction::final() {
    this->cState::final();
}

void cStateActDodgeAction::resetInfo() {
    mDodgeTargetUID = 0;
    mIsDodgeSuccess = false;
    if (mDodgeLockOnTarget.mRefIdx > -1) {
        mDodgeLockOnTarget.mpPtr = nullptr;
    }
}

MtVector3 cStateActDodgeAction::getDodgeLockOnTargetPos() {
    if (mDodgeLockOnTarget.mpPtr != nullptr) {
        return mDodgeLockOnTarget.mpPtr->mPos;
    } else {
        return MtVector3::Zero;
    }
}

MtObject* cStateActDodgeAction::MyDTI::newInstance() const {
    return new (16u) cStateActDodgeAction;
}

const MtDTI& cStateActEnemyClimb::getDTI() const {
    return cStateActEnemyClimb::DTI;
}

__attribute__((weak)) void cStateActEnemyClimb::init() {
    DDON_STUB("cStateActEnemyClimb::init")
    /* stub */
}

__attribute__((weak)) void cStateActEnemyClimb::move() {
    DDON_STUB("cStateActEnemyClimb::move")
    /* stub */
}

void cStateActEnemyClimb::final() {
    // Approximate from the ELF
    this->cState::final();
    uDDOModel* pMod = mpHuman->getClimbEnemy();
    if (pMod != nullptr) {
        if (pMod->isEnable()) {
            pMod->mGuardComponent.mpObjCollision->mHangedList.remove(static_cast<uDDOModel*>(mpHuman));
        }
    }
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = false;
        MtVector3 frame56(mpHuman->getAngle());
        f32 angleY = frame56.y;
        MtQuaternion frame72(nDDOMath::calcQuaternionFromRotationY(angleY));
        uDDOModel* t4 = mpModel;
        t4->mQuat = frame72;
        t4->setFinalAngleY(angleY, 3.1415927f);
        u32 actNo = mpModel->getActMgrPtr()->getActionNo();
        if ((actNo - 39u) > 2u) {
            mpModel->updateLocalMatrix();
            mpModel->updateWorldMatrix();
        }
    } else {
        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = false;
        MtVector3 frame56(mpHuman->getAngle());
        f32 angleY = frame56.y;
        MtQuaternion frame72(nDDOMath::calcQuaternionFromRotationY(angleY));
        uDDOModel* t4 = mpModel;
        t4->mQuat = frame72;
        t4->setFinalAngleY(angleY, 3.1415927f);
        u32 actNo = mpModel->getActMgrPtr()->getActionNo();
        if ((actNo - 39u) > 2u) {
            mpModel->updateLocalMatrix();
            mpModel->updateWorldMatrix();
        }
    }
}

void cStateActEnemyClimb::updateIK() {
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

MtObject* cStateActEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cStateActEnemyClimb;
}

const MtDTI& cStateActJob01AttackL::getDTI() const {
    return cStateActJob01AttackL::DTI;
}

__attribute__((weak)) void cStateActJob01AttackL::init() {
    DDON_STUB("cStateActJob01AttackL::init")
    /* stub */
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

__attribute__((weak)) void cStateActJob01AttackL::setKeyCommand() {
    DDON_STUB("cStateActJob01AttackL::setKeyCommand")
    /* stub */
}

MtObject* cStateActJob01AttackL::MyDTI::newInstance() const {
    return new (16u) cStateActJob01AttackL;
}

const MtDTI& cStateActJob04CircleShift::getDTI() const {
    return cStateActJob04CircleShift::DTI;
}

void cStateActJob04CircleShift::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    shiftSetup();
}

__attribute__((weak)) void cStateActJob04CircleShift::shiftSetup() {
    DDON_STUB("cStateActJob04CircleShift::shiftSetup")
    /* stub */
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

__attribute__((weak)) void cStateActJob04CircleShift::final() {
    DDON_STUB("cStateActJob04CircleShift::final")
    /* stub */
}

__attribute__((weak)) void cStateActJob04CircleShift::endShift() {
    DDON_STUB("cStateActJob04CircleShift::endShift")
    /* stub */
}

MtObject* cStateActJob04CircleShift::MyDTI::newInstance() const {
    return new (16u) cStateActJob04CircleShift;
}

const MtDTI& cStateActJob05CS08::getDTI() const {
    return cStateActJob05CS08::DTI;
}

__attribute__((weak)) void cStateActJob05CS08::init() {
    DDON_STUB("cStateActJob05CS08::init")
    /* stub */
}

void cStateActJob05CS08::move() {
    this->cStateActCatch::move();
}

void cStateActJob05CS08::final() {
    this->cStateActCatch::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cStateActJob05CS08::MyDTI::newInstance() const {
    return new (16u) cStateActJob05CS08;
}

const MtDTI& cStateActJob05CS12::getDTI() const {
    return cStateActJob05CS12::DTI;
}

__attribute__((weak)) void cStateActJob05CS12::init() {
    DDON_STUB("cStateActJob05CS12::init")
    /* stub */
}

void cStateActJob05CS12::move() {
    this->cState::move();
}

void cStateActJob05CS12::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cStateActJob05CS12::MyDTI::newInstance() const {
    return new (16u) cStateActJob05CS12;
}

const MtDTI& cStateActJob07AttackL::getDTI() const {
    return cStateActJob07AttackL::DTI;
}

__attribute__((weak)) void cStateActJob07AttackL::init() {
    DDON_STUB("cStateActJob07AttackL::init")
    /* stub */
}

__attribute__((weak)) void cStateActJob07AttackL::move() {
    DDON_STUB("cStateActJob07AttackL::move")
    /* stub */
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

__attribute__((weak)) void cStateActJob07AttackL::chargeInit(f32 time, bool flg) {
    DDON_STUB("cStateActJob07AttackL::chargeInit")
    /* stub */
}

__attribute__((weak)) void cStateActJob07AttackL::effectInit(u64 no, u32 index, const MtVector3& pos) {
    DDON_STUB("cStateActJob07AttackL::effectInit")
    /* stub */
}

MtObject* cStateActJob07AttackL::MyDTI::newInstance() const {
    return new (16u) cStateActJob07AttackL;
}

const MtDTI& cStateActJob07Custom11::getDTI() const {
    return cStateActJob07Custom11::DTI;
}

void cStateActJob07Custom11::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    chargeInit();
}

__attribute__((weak)) void cStateActJob07Custom11::move() {
    DDON_STUB("cStateActJob07Custom11::move")
    /* stub */
}

void cStateActJob07Custom11::final() {
    this->cState::final();
    mpCharge->endCharge();
}

__attribute__((weak)) void cStateActJob07Custom11::chargeInit() {
    DDON_STUB("cStateActJob07Custom11::chargeInit")
    /* stub */
}

MtObject* cStateActJob07Custom11::MyDTI::newInstance() const {
    return new (16u) cStateActJob07Custom11;
}

const MtDTI& cStateActJob07Endure::getDTI() const {
    return cStateActJob07Endure::DTI;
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

MtObject* cStateActJob07Endure::MyDTI::newInstance() const {
    return new (16u) cStateActJob07Endure;
}

const MtDTI& cStateActPutLever::getDTI() const {
    return cStateActPutLever::DTI;
}

__attribute__((weak)) void cStateActPutLever::init() {
    DDON_STUB("cStateActPutLever::init")
    /* stub */
}

void cStateActPutLever::move() {
    this->cState::move();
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

MtObject* cStateActPutLever::MyDTI::newInstance() const {
    return new (16u) cStateActPutLever;
}

const MtDTI& cStateActSittingChair::getDTI() const {
    return cStateActSittingChair::DTI;
}

__attribute__((weak)) void cStateActSittingChair::init() {
    DDON_STUB("cStateActSittingChair::init")
    /* stub */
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

__attribute__((weak)) void cStateActSittingChair::setKeyCommad() {
    DDON_STUB("cStateActSittingChair::setKeyCommad")
    /* stub */
}

MtObject* cStateActSittingChair::MyDTI::newInstance() const {
    return new (16u) cStateActSittingChair;
}

const MtDTI& cStateActStaminaOut::getDTI() const {
    return cStateActStaminaOut::DTI;
}

__attribute__((weak)) void cStateActStaminaOut::init() {
    DDON_STUB("cStateActStaminaOut::init")
    /* stub */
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

MtObject* cStateActStaminaOut::MyDTI::newInstance() const {
    return new (16u) cStateActStaminaOut;
}

const MtDTI& cStateBow::getDTI() const {
    return cStateBow::DTI;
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

MtObject* cStateBow::MyDTI::newInstance() const {
    return new (16u) cStateBow;
}

const MtDTI& cStateChantBase::getDTI() const {
    return cStateChantBase::DTI;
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

MtObject* cStateChantBase::MyDTI::newInstance() const {
    return new (16u) cStateChantBase;
}

const MtDTI& cStateHumanBase::getDTI() const {
    return cStateHumanBase::DTI;
}

void cStateHumanBase::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

MtObject* cStateHumanBase::MyDTI::newInstance() const {
    return new (16u) cStateHumanBase;
}

const MtDTI& cStateJob01Guard::getDTI() const {
    return cStateJob01Guard::DTI;
}

__attribute__((weak)) void cStateJob01Guard::init() {
    DDON_STUB("cStateJob01Guard::init")
    /* stub */
}

__attribute__((weak)) void cStateJob01Guard::move() {
    DDON_STUB("cStateJob01Guard::move")
    /* stub */
}

__attribute__((weak)) void cStateJob01Guard::final() {
    DDON_STUB("cStateJob01Guard::final")
    /* stub */
}

void cStateJob01Guard::delegateGuard(uDDOModel* pTarget) {
}

MtObject* cStateJob01Guard::MyDTI::newInstance() const {
    return new (16u) cStateJob01Guard;
}

const MtDTI& cStateJob02Wire::getDTI() const {
    return cStateJob02Wire::DTI;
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

MtObject* cStateJob02Wire::MyDTI::newInstance() const {
    return new (16u) cStateJob02Wire;
}

const MtDTI& cStateJob02_CS01::getDTI() const {
    return cStateJob02_CS01::DTI;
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

MtObject* cStateJob02_CS01::MyDTI::newInstance() const {
    return new (16u) cStateJob02_CS01;
}

const MtDTI& cStateJob04ChantCircle::getDTI() const {
    return cStateJob04ChantCircle::DTI;
}

__attribute__((weak)) void cStateJob04ChantCircle::init() {
    DDON_STUB("cStateJob04ChantCircle::init")
    /* stub */
}

__attribute__((weak)) void cStateJob04ChantCircle::move() {
    DDON_STUB("cStateJob04ChantCircle::move")
    /* stub */
}

void cStateJob04ChantCircle::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFFEFFFFFFFFFFFFul;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 0u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    this->cState::final();
    mpHuman->getChargeCtrlPtr()->endCharge();
    mpHuman->recoverCommandTblList();
}

MtObject* cStateJob04ChantCircle::MyDTI::newInstance() const {
    return new (16u) cStateJob04ChantCircle;
}

const MtDTI& cStateJob05ElementChange::getDTI() const {
    return cStateJob05ElementChange::DTI;
}

__attribute__((weak)) void cStateJob05ElementChange::init() {
    DDON_STUB("cStateJob05ElementChange::init")
    /* stub */
}

__attribute__((weak)) void cStateJob05ElementChange::move() {
    DDON_STUB("cStateJob05ElementChange::move")
    /* stub */
}

void cStateJob05ElementChange::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
    sSound* t0 = sSound::getInstance();
    static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(3u), 150u, static_cast<MtObject*>(mpHuman));
}

MtObject* cStateJob05ElementChange::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChange;
}

const MtDTI& cStateJob05ElementChangeA::getDTI() const {
    return cStateJob05ElementChangeA::DTI;
}

MtObject* cStateJob05ElementChangeA::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChangeA;
}

const MtDTI& cStateJob05ElementChangeB::getDTI() const {
    return cStateJob05ElementChangeB::DTI;
}

MtObject* cStateJob05ElementChangeB::MyDTI::newInstance() const {
    return new (16u) cStateJob05ElementChangeB;
}

const MtDTI& cStateJob05Guard::getDTI() const {
    return cStateJob05Guard::DTI;
}

__attribute__((weak)) void cStateJob05Guard::init() {
    DDON_STUB("cStateJob05Guard::init")
    /* stub */
}

__attribute__((weak)) void cStateJob05Guard::move() {
    DDON_STUB("cStateJob05Guard::move")
    /* stub */
}

__attribute__((weak)) void cStateJob05Guard::final() {
    DDON_STUB("cStateJob05Guard::final")
    /* stub */
}

void cStateJob05Guard::delegateGuard(uDDOModel* pTarget) {
}

MtObject* cStateJob05Guard::MyDTI::newInstance() const {
    return new (16u) cStateJob05Guard;
}

const MtDTI& cStateJob05GuardImpact::getDTI() const {
    return cStateJob05GuardImpact::DTI;
}

__attribute__((weak)) void cStateJob05GuardImpact::init() {
    DDON_STUB("cStateJob05GuardImpact::init")
    /* stub */
}

__attribute__((weak)) void cStateJob05GuardImpact::move() {
    DDON_STUB("cStateJob05GuardImpact::move")
    /* stub */
}

void cStateJob05GuardImpact::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cStateJob05GuardImpact::MyDTI::newInstance() const {
    return new (16u) cStateJob05GuardImpact;
}

const MtDTI& cStateJob05Provoke::getDTI() const {
    return cStateJob05Provoke::DTI;
}

__attribute__((weak)) void cStateJob05Provoke::init() {
    DDON_STUB("cStateJob05Provoke::init")
    /* stub */
}

__attribute__((weak)) void cStateJob05Provoke::move() {
    DDON_STUB("cStateJob05Provoke::move")
    /* stub */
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

MtObject* cStateJob05Provoke::MyDTI::newInstance() const {
    return new (16u) cStateJob05Provoke;
}

const MtDTI& cStateJob09ElementChange::getDTI() const {
    return cStateJob09ElementChange::DTI;
}

__attribute__((weak)) void cStateJob09ElementChange::init() {
    DDON_STUB("cStateJob09ElementChange::init")
    /* stub */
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

MtObject* cStateJob09ElementChange::MyDTI::newInstance() const {
    return new (16u) cStateJob09ElementChange;
}

const MtDTI& cStateJob09GoldBody::getDTI() const {
    return cStateJob09GoldBody::DTI;
}

__attribute__((weak)) void cStateJob09GoldBody::init() {
    DDON_STUB("cStateJob09GoldBody::init")
    /* stub */
}

__attribute__((weak)) void cStateJob09GoldBody::move() {
    DDON_STUB("cStateJob09GoldBody::move")
    /* stub */
}

void cStateJob09GoldBody::final() {
    this->cState::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cStateJob09GoldBody::MyDTI::newInstance() const {
    return new (16u) cStateJob09GoldBody;
}

const MtDTI& cStateJob10LimitBreak::getDTI() const {
    return cStateJob10LimitBreak::DTI;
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

MtObject* cStateJob10LimitBreak::MyDTI::newInstance() const {
    return new (16u) cStateJob10LimitBreak;
}

const MtDTI& cStateMagicChant::getDTI() const {
    return cStateMagicChant::DTI;
}

__attribute__((weak)) void cStateMagicChant::init() {
    DDON_STUB("cStateMagicChant::init")
    /* stub */
}

__attribute__((weak)) void cStateMagicChant::move() {
    DDON_STUB("cStateMagicChant::move")
    /* stub */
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

__attribute__((weak)) void cStateMagicChant::setSynchronizeEffect(u64 syncFlag, sEffectExt::EFC_END_TYPE endType, rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, s32 JointNo, const MtVector3& offset) {
    DDON_STUB("cStateMagicChant::setSynchronizeEffect")
    /* stub */
}

void cStateMagicChant::endChantCommand() {
    if (mIsChantEnd) {
        return;
    }
    mpHuman->mpChantCommand->endCheckCommand();
    mIsChantEnd = true;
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

__attribute__((weak)) void cStateMagicChant::job05Init() {
    DDON_STUB("cStateMagicChant::job05Init")
    /* stub */
}

__attribute__((weak)) void cStateMagicChant::job06Init() {
    DDON_STUB("cStateMagicChant::job06Init")
    /* stub */
}

__attribute__((weak)) void cStateMagicChant::moveSub() {
    DDON_STUB("cStateMagicChant::moveSub")
    /* stub */
}

MtObject* cStateMagicChant::MyDTI::newInstance() const {
    return new (16u) cStateMagicChant;
}

const MtDTI& cStateMagicShot::getDTI() const {
    return cStateMagicShot::DTI;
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

__attribute__((weak)) void cStateMagicShot::move() {
    DDON_STUB("cStateMagicShot::move")
    /* stub */
}

void cStateMagicShot::final() {
    this->cState::final();
    if (mpModel->getShlShotCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getShlShotCtrlPtr()->mTargetUId = 0;
    mpModel->getShlShotCtrlPtr()->mLockOnIndex = -1;
}

MtObject* cStateMagicShot::MyDTI::newInstance() const {
    return new (16u) cStateMagicShot;
}

const MtDTI& cStateSlipSlope::getDTI() const {
    return cStateSlipSlope::DTI;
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

MtObject* cStateSlipSlope::MyDTI::newInstance() const {
    return new (16u) cStateSlipSlope;
}

const MtDTI& cStateWallClimb::getDTI() const {
    return cStateWallClimb::DTI;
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

void cStateWallClimb::updateIK() {
}

MtObject* cStateWallClimb::MyDTI::newInstance() const {
    return new (16u) cStateWallClimb;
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

