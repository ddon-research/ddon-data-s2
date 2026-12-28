// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpBakeJoint.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cBakeModel.h"
#include "cDDMaterialCtrl.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rBakeJoint.h"
#include "../../XFramework/rModel.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sScene.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModel.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpBakeJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpBakeJoint::MyDTI cpBakeJoint::DTI("cpBakeJoint", &::cpComponent::DTI, 17616ul, 0u, 1u);

MtObject* cpBakeJoint::MyDTI::newInstance() const {
    return nullptr;
}

cpBakeJoint::cpBakeJoint() {
    mpImat = nullptr;
    mSkinJointNum = 0;
    mIsBaked = false;
    mBakeReq = false;
    mBakeReleaseReq = false;
    mpResource = nullptr;
    mpModel = nullptr;
    mSkinToOrg[0] = 0;
    mSkinToOrg[1] = 0;
    mSkinToOrg[2] = 0;
    mSkinToOrg[3] = 0;
    mSkinToOrg[4] = 0;
    mSkinToOrg[5] = 0;
    mSkinToOrg[6] = 0;
    mSkinToOrg[7] = 0;
    mSkinToOrg[8] = 0;
    mSkinToOrg[9] = 0;
    mSkinToOrg[10] = 0;
    mSkinToOrg[11] = 0;
    mSkinToOrg[12] = 0;
    mSkinToOrg[13] = 0;
    mSkinToOrg[14] = 0;
    mSkinToOrg[15] = 0;
    mSkinToOrg[16] = 0;
    mSkinToOrg[17] = 0;
    mSkinToOrg[18] = 0;
    mSkinToOrg[19] = 0;
    mSkinToOrg[20] = 0;
    mSkinToOrg[21] = 0;
    mSkinToOrg[22] = 0;
    mSkinToOrg[23] = 0;
    mSkinToOrg[24] = 0;
    mSkinToOrg[25] = 0;
    mSkinToOrg[26] = 0;
    mSkinToOrg[27] = 0;
    mSkinToOrg[28] = 0;
    mSkinToOrg[29] = 0;
    mSkinToOrg[30] = 0;
    mSkinToOrg[31] = 0;
    mSkinToOrg[32] = 0;
    mSkinToOrg[33] = 0;
    mSkinToOrg[34] = 0;
    mSkinToOrg[35] = 0;
    mSkinToOrg[36] = 0;
    mSkinToOrg[37] = 0;
    mSkinToOrg[38] = 0;
    mSkinToOrg[39] = 0;
    mSkinToOrg[40] = 0;
    mSkinToOrg[41] = 0;
    mSkinToOrg[42] = 0;
    mSkinToOrg[43] = 0;
    mSkinToOrg[44] = 0;
    mSkinToOrg[45] = 0;
    mSkinToOrg[46] = 0;
    mSkinToOrg[47] = 0;
    mSkinToOrg[48] = 0;
    mSkinToOrg[49] = 0;
    mSkinToOrg[50] = 0;
    mSkinToOrg[51] = 0;
    mSkinToOrg[52] = 0;
    mSkinToOrg[53] = 0;
    mSkinToOrg[54] = 0;
    mSkinToOrg[55] = 0;
    mSkinToOrg[56] = 0;
    mSkinToOrg[57] = 0;
    mSkinToOrg[58] = 0;
    mSkinToOrg[59] = 0;
    mSkinToOrg[60] = 0;
    mSkinToOrg[61] = 0;
    mSkinToOrg[62] = 0;
    mSkinToOrg[63] = 0;
    mSkinToOrg[64] = 0;
    mSkinToOrg[65] = 0;
    mSkinToOrg[66] = 0;
    mSkinToOrg[67] = 0;
    mSkinToOrg[68] = 0;
    mSkinToOrg[69] = 0;
    mSkinToOrg[70] = 0;
    mSkinToOrg[71] = 0;
    mSkinToOrg[72] = 0;
    mSkinToOrg[73] = 0;
    mSkinToOrg[74] = 0;
    mSkinToOrg[75] = 0;
    mSkinToOrg[76] = 0;
    mSkinToOrg[77] = 0;
    mSkinToOrg[78] = 0;
    mSkinToOrg[79] = 0;
    mSkinToOrg[80] = 0;
    mSkinToOrg[81] = 0;
    mSkinToOrg[82] = 0;
    mSkinToOrg[83] = 0;
    mSkinToOrg[84] = 0;
    mSkinToOrg[85] = 0;
    mSkinToOrg[86] = 0;
    mSkinToOrg[87] = 0;
    mSkinToOrg[88] = 0;
    mSkinToOrg[89] = 0;
    mSkinToOrg[90] = 0;
    mSkinToOrg[91] = 0;
    mSkinToOrg[92] = 0;
    mSkinToOrg[93] = 0;
    mSkinToOrg[94] = 0;
    mSkinToOrg[95] = 0;
    mSkinToOrg[96] = 0;
    mSkinToOrg[97] = 0;
    mSkinToOrg[98] = 0;
    mSkinToOrg[99] = 0;
    mSkinToOrg[100] = 0;
    mSkinToOrg[101] = 0;
    mSkinToOrg[102] = 0;
    mSkinToOrg[103] = 0;
    mSkinToOrg[104] = 0;
    mSkinToOrg[105] = 0;
    mSkinToOrg[106] = 0;
    mSkinToOrg[107] = 0;
    mSkinToOrg[108] = 0;
    mSkinToOrg[109] = 0;
    mSkinToOrg[110] = 0;
    mSkinToOrg[111] = 0;
    mSkinToOrg[112] = 0;
    mSkinToOrg[113] = 0;
    mSkinToOrg[114] = 0;
    mSkinToOrg[115] = 0;
    mSkinToOrg[116] = 0;
    mSkinToOrg[117] = 0;
    mSkinToOrg[118] = 0;
    mSkinToOrg[119] = 0;
    mSkinToOrg[120] = 0;
    mSkinToOrg[121] = 0;
    mSkinToOrg[122] = 0;
    mSkinToOrg[123] = 0;
    mSkinToOrg[124] = 0;
    mSkinToOrg[125] = 0;
    mSkinToOrg[126] = 0;
    mSkinToOrg[127] = 0;
    mSkinToOrg[128] = 0;
    mSkinToOrg[129] = 0;
    mSkinToOrg[130] = 0;
    mSkinToOrg[131] = 0;
    mSkinToOrg[132] = 0;
    mSkinToOrg[133] = 0;
    mSkinToOrg[134] = 0;
    mSkinToOrg[135] = 0;
    mSkinToOrg[136] = 0;
    mSkinToOrg[137] = 0;
    mSkinToOrg[138] = 0;
    mSkinToOrg[139] = 0;
    mSkinToOrg[140] = 0;
    mSkinToOrg[141] = 0;
    mSkinToOrg[142] = 0;
    mSkinToOrg[143] = 0;
    mSkinToOrg[144] = 0;
    mSkinToOrg[145] = 0;
    mSkinToOrg[146] = 0;
    mSkinToOrg[147] = 0;
    mSkinToOrg[148] = 0;
    mSkinToOrg[149] = 0;
    mSkinToOrg[150] = 0;
    mSkinToOrg[151] = 0;
    mSkinToOrg[152] = 0;
    mSkinToOrg[153] = 0;
    mSkinToOrg[154] = 0;
    mSkinToOrg[155] = 0;
    mSkinToOrg[156] = 0;
    mSkinToOrg[157] = 0;
    mSkinToOrg[158] = 0;
    mSkinToOrg[159] = 0;
    mSkinToOrg[160] = 0;
    mSkinToOrg[161] = 0;
    mSkinToOrg[162] = 0;
    mSkinToOrg[163] = 0;
    mSkinToOrg[164] = 0;
    mSkinToOrg[165] = 0;
    mSkinToOrg[166] = 0;
    mSkinToOrg[167] = 0;
    mSkinToOrg[168] = 0;
    mSkinToOrg[169] = 0;
    mSkinToOrg[170] = 0;
    mSkinToOrg[171] = 0;
    mSkinToOrg[172] = 0;
    mSkinToOrg[173] = 0;
    mSkinToOrg[174] = 0;
    mSkinToOrg[175] = 0;
    mSkinToOrg[176] = 0;
    mSkinToOrg[177] = 0;
    mSkinToOrg[178] = 0;
    mSkinToOrg[179] = 0;
    mSkinToOrg[180] = 0;
    mSkinToOrg[181] = 0;
    mSkinToOrg[182] = 0;
    mSkinToOrg[183] = 0;
    mSkinToOrg[184] = 0;
    mSkinToOrg[185] = 0;
    mSkinToOrg[186] = 0;
    mSkinToOrg[187] = 0;
    mSkinToOrg[188] = 0;
    mSkinToOrg[189] = 0;
    mSkinToOrg[190] = 0;
    mSkinToOrg[191] = 0;
    mSkinToOrg[192] = 0;
    mSkinToOrg[193] = 0;
    mSkinToOrg[194] = 0;
    mSkinToOrg[195] = 0;
    mSkinToOrg[196] = 0;
    mSkinToOrg[197] = 0;
    mSkinToOrg[198] = 0;
    mSkinToOrg[199] = 0;
    mSkinToOrg[200] = 0;
    mSkinToOrg[201] = 0;
    mSkinToOrg[202] = 0;
    mSkinToOrg[203] = 0;
    mSkinToOrg[204] = 0;
    mSkinToOrg[205] = 0;
    mSkinToOrg[206] = 0;
    mSkinToOrg[207] = 0;
    mSkinToOrg[208] = 0;
    mSkinToOrg[209] = 0;
    mSkinToOrg[210] = 0;
    mSkinToOrg[211] = 0;
    mSkinToOrg[212] = 0;
    mSkinToOrg[213] = 0;
    mSkinToOrg[214] = 0;
    mSkinToOrg[215] = 0;
    mSkinToOrg[216] = 0;
    mSkinToOrg[217] = 0;
    mSkinToOrg[218] = 0;
    mSkinToOrg[219] = 0;
    mSkinToOrg[220] = 0;
    mSkinToOrg[221] = 0;
    mSkinToOrg[222] = 0;
    mSkinToOrg[223] = 0;
    mSkinToOrg[224] = 0;
    mSkinToOrg[225] = 0;
    mSkinToOrg[226] = 0;
    mSkinToOrg[227] = 0;
    mSkinToOrg[228] = 0;
    mSkinToOrg[229] = 0;
    mSkinToOrg[230] = 0;
    mSkinToOrg[231] = 0;
    mSkinToOrg[232] = 0;
    mSkinToOrg[233] = 0;
    mSkinToOrg[234] = 0;
    mSkinToOrg[235] = 0;
    mSkinToOrg[236] = 0;
    mSkinToOrg[237] = 0;
    mSkinToOrg[238] = 0;
    mSkinToOrg[239] = 0;
    mSkinToOrg[240] = 0;
    mSkinToOrg[241] = 0;
    mSkinToOrg[242] = 0;
    mSkinToOrg[243] = 0;
    mSkinToOrg[244] = 0;
    mSkinToOrg[245] = 0;
    mSkinToOrg[246] = 0;
    mSkinToOrg[247] = 0;
    mSkinToOrg[248] = 0;
    mSkinToOrg[249] = 0;
    mSkinToOrg[250] = 0;
    mSkinToOrg[251] = 0;
    mSkinToOrg[252] = 0;
    mSkinToOrg[253] = 0;
    mSkinToOrg[254] = 0;
    mSkinToOrg[255] = 0;
    mOrgToSkin[0] = 0;
    mOrgToSkin[1] = 0;
    mOrgToSkin[2] = 0;
    mOrgToSkin[3] = 0;
    mOrgToSkin[4] = 0;
    mOrgToSkin[5] = 0;
    mOrgToSkin[6] = 0;
    mOrgToSkin[7] = 0;
    mOrgToSkin[8] = 0;
    mOrgToSkin[9] = 0;
    mOrgToSkin[10] = 0;
    mOrgToSkin[11] = 0;
    mOrgToSkin[12] = 0;
    mOrgToSkin[13] = 0;
    mOrgToSkin[14] = 0;
    mOrgToSkin[15] = 0;
    mOrgToSkin[16] = 0;
    mOrgToSkin[17] = 0;
    mOrgToSkin[18] = 0;
    mOrgToSkin[19] = 0;
    mOrgToSkin[20] = 0;
    mOrgToSkin[21] = 0;
    mOrgToSkin[22] = 0;
    mOrgToSkin[23] = 0;
    mOrgToSkin[24] = 0;
    mOrgToSkin[25] = 0;
    mOrgToSkin[26] = 0;
    mOrgToSkin[27] = 0;
    mOrgToSkin[28] = 0;
    mOrgToSkin[29] = 0;
    mOrgToSkin[30] = 0;
    mOrgToSkin[31] = 0;
    mOrgToSkin[32] = 0;
    mOrgToSkin[33] = 0;
    mOrgToSkin[34] = 0;
    mOrgToSkin[35] = 0;
    mOrgToSkin[36] = 0;
    mOrgToSkin[37] = 0;
    mOrgToSkin[38] = 0;
    mOrgToSkin[39] = 0;
    mOrgToSkin[40] = 0;
    mOrgToSkin[41] = 0;
    mOrgToSkin[42] = 0;
    mOrgToSkin[43] = 0;
    mOrgToSkin[44] = 0;
    mOrgToSkin[45] = 0;
    mOrgToSkin[46] = 0;
    mOrgToSkin[47] = 0;
    mOrgToSkin[48] = 0;
    mOrgToSkin[49] = 0;
    mOrgToSkin[50] = 0;
    mOrgToSkin[51] = 0;
    mOrgToSkin[52] = 0;
    mOrgToSkin[53] = 0;
    mOrgToSkin[54] = 0;
    mOrgToSkin[55] = 0;
    mOrgToSkin[56] = 0;
    mOrgToSkin[57] = 0;
    mOrgToSkin[58] = 0;
    mOrgToSkin[59] = 0;
    mOrgToSkin[60] = 0;
    mOrgToSkin[61] = 0;
    mOrgToSkin[62] = 0;
    mOrgToSkin[63] = 0;
    mOrgToSkin[64] = 0;
    mOrgToSkin[65] = 0;
    mOrgToSkin[66] = 0;
    mOrgToSkin[67] = 0;
    mOrgToSkin[68] = 0;
    mOrgToSkin[69] = 0;
    mOrgToSkin[70] = 0;
    mOrgToSkin[71] = 0;
    mOrgToSkin[72] = 0;
    mOrgToSkin[73] = 0;
    mOrgToSkin[74] = 0;
    mOrgToSkin[75] = 0;
    mOrgToSkin[76] = 0;
    mOrgToSkin[77] = 0;
    mOrgToSkin[78] = 0;
    mOrgToSkin[79] = 0;
    mOrgToSkin[80] = 0;
    mOrgToSkin[81] = 0;
    mOrgToSkin[82] = 0;
    mOrgToSkin[83] = 0;
    mOrgToSkin[84] = 0;
    mOrgToSkin[85] = 0;
    mOrgToSkin[86] = 0;
    mOrgToSkin[87] = 0;
    mOrgToSkin[88] = 0;
    mOrgToSkin[89] = 0;
    mOrgToSkin[90] = 0;
    mOrgToSkin[91] = 0;
    mOrgToSkin[92] = 0;
    mOrgToSkin[93] = 0;
    mOrgToSkin[94] = 0;
    mOrgToSkin[95] = 0;
    mOrgToSkin[96] = 0;
    mOrgToSkin[97] = 0;
    mOrgToSkin[98] = 0;
    mOrgToSkin[99] = 0;
    mOrgToSkin[100] = 0;
    mOrgToSkin[101] = 0;
    mOrgToSkin[102] = 0;
    mOrgToSkin[103] = 0;
    mOrgToSkin[104] = 0;
    mOrgToSkin[105] = 0;
    mOrgToSkin[106] = 0;
    mOrgToSkin[107] = 0;
    mOrgToSkin[108] = 0;
    mOrgToSkin[109] = 0;
    mOrgToSkin[110] = 0;
    mOrgToSkin[111] = 0;
    mOrgToSkin[112] = 0;
    mOrgToSkin[113] = 0;
    mOrgToSkin[114] = 0;
    mOrgToSkin[115] = 0;
    mOrgToSkin[116] = 0;
    mOrgToSkin[117] = 0;
    mOrgToSkin[118] = 0;
    mOrgToSkin[119] = 0;
    mOrgToSkin[120] = 0;
    mOrgToSkin[121] = 0;
    mOrgToSkin[122] = 0;
    mOrgToSkin[123] = 0;
    mOrgToSkin[124] = 0;
    mOrgToSkin[125] = 0;
    mOrgToSkin[126] = 0;
    mOrgToSkin[127] = 0;
    mOrgToSkin[128] = 0;
    mOrgToSkin[129] = 0;
    mOrgToSkin[130] = 0;
    mOrgToSkin[131] = 0;
    mOrgToSkin[132] = 0;
    mOrgToSkin[133] = 0;
    mOrgToSkin[134] = 0;
    mOrgToSkin[135] = 0;
    mOrgToSkin[136] = 0;
    mOrgToSkin[137] = 0;
    mOrgToSkin[138] = 0;
    mOrgToSkin[139] = 0;
    mOrgToSkin[140] = 0;
    mOrgToSkin[141] = 0;
    mOrgToSkin[142] = 0;
    mOrgToSkin[143] = 0;
    mOrgToSkin[144] = 0;
    mOrgToSkin[145] = 0;
    mOrgToSkin[146] = 0;
    mOrgToSkin[147] = 0;
    mOrgToSkin[148] = 0;
    mOrgToSkin[149] = 0;
    mOrgToSkin[150] = 0;
    mOrgToSkin[151] = 0;
    mOrgToSkin[152] = 0;
    mOrgToSkin[153] = 0;
    mOrgToSkin[154] = 0;
    mOrgToSkin[155] = 0;
    mOrgToSkin[156] = 0;
    mOrgToSkin[157] = 0;
    mOrgToSkin[158] = 0;
    mOrgToSkin[159] = 0;
    mOrgToSkin[160] = 0;
    mOrgToSkin[161] = 0;
    mOrgToSkin[162] = 0;
    mOrgToSkin[163] = 0;
    mOrgToSkin[164] = 0;
    mOrgToSkin[165] = 0;
    mOrgToSkin[166] = 0;
    mOrgToSkin[167] = 0;
    mOrgToSkin[168] = 0;
    mOrgToSkin[169] = 0;
    mOrgToSkin[170] = 0;
    mOrgToSkin[171] = 0;
    mOrgToSkin[172] = 0;
    mOrgToSkin[173] = 0;
    mOrgToSkin[174] = 0;
    mOrgToSkin[175] = 0;
    mOrgToSkin[176] = 0;
    mOrgToSkin[177] = 0;
    mOrgToSkin[178] = 0;
    mOrgToSkin[179] = 0;
    mOrgToSkin[180] = 0;
    mOrgToSkin[181] = 0;
    mOrgToSkin[182] = 0;
    mOrgToSkin[183] = 0;
    mOrgToSkin[184] = 0;
    mOrgToSkin[185] = 0;
    mOrgToSkin[186] = 0;
    mOrgToSkin[187] = 0;
    mOrgToSkin[188] = 0;
    mOrgToSkin[189] = 0;
    mOrgToSkin[190] = 0;
    mOrgToSkin[191] = 0;
    mOrgToSkin[192] = 0;
    mOrgToSkin[193] = 0;
    mOrgToSkin[194] = 0;
    mOrgToSkin[195] = 0;
    mOrgToSkin[196] = 0;
    mOrgToSkin[197] = 0;
    mOrgToSkin[198] = 0;
    mOrgToSkin[199] = 0;
    mOrgToSkin[200] = 0;
    mOrgToSkin[201] = 0;
    mOrgToSkin[202] = 0;
    mOrgToSkin[203] = 0;
    mOrgToSkin[204] = 0;
    mOrgToSkin[205] = 0;
    mOrgToSkin[206] = 0;
    mOrgToSkin[207] = 0;
    mOrgToSkin[208] = 0;
    mOrgToSkin[209] = 0;
    mOrgToSkin[210] = 0;
    mOrgToSkin[211] = 0;
    mOrgToSkin[212] = 0;
    mOrgToSkin[213] = 0;
    mOrgToSkin[214] = 0;
    mOrgToSkin[215] = 0;
    mOrgToSkin[216] = 0;
    mOrgToSkin[217] = 0;
    mOrgToSkin[218] = 0;
    mOrgToSkin[219] = 0;
    mOrgToSkin[220] = 0;
    mOrgToSkin[221] = 0;
    mOrgToSkin[222] = 0;
    mOrgToSkin[223] = 0;
    mOrgToSkin[224] = 0;
    mOrgToSkin[225] = 0;
    mOrgToSkin[226] = 0;
    mOrgToSkin[227] = 0;
    mOrgToSkin[228] = 0;
    mOrgToSkin[229] = 0;
    mOrgToSkin[230] = 0;
    mOrgToSkin[231] = 0;
    mOrgToSkin[232] = 0;
    mOrgToSkin[233] = 0;
    mOrgToSkin[234] = 0;
    mOrgToSkin[235] = 0;
    mOrgToSkin[236] = 0;
    mOrgToSkin[237] = 0;
    mOrgToSkin[238] = 0;
    mOrgToSkin[239] = 0;
    mOrgToSkin[240] = 0;
    mOrgToSkin[241] = 0;
    mOrgToSkin[242] = 0;
    mOrgToSkin[243] = 0;
    mOrgToSkin[244] = 0;
    mOrgToSkin[245] = 0;
    mOrgToSkin[246] = 0;
    mOrgToSkin[247] = 0;
    mOrgToSkin[248] = 0;
    mOrgToSkin[249] = 0;
    mOrgToSkin[250] = 0;
    mOrgToSkin[251] = 0;
    mOrgToSkin[252] = 0;
    mOrgToSkin[253] = 0;
    mOrgToSkin[254] = 0;
    mOrgToSkin[255] = 0;
    mToParent[0] = 0;
    mToParent[1] = 0;
    mToParent[2] = 0;
    mToParent[3] = 0;
    mToParent[4] = 0;
    mToParent[5] = 0;
    mToParent[6] = 0;
    mToParent[7] = 0;
    mToParent[8] = 0;
    mToParent[9] = 0;
    mToParent[10] = 0;
    mToParent[11] = 0;
    mToParent[12] = 0;
    mToParent[13] = 0;
    mToParent[14] = 0;
    mToParent[15] = 0;
    mToParent[16] = 0;
    mToParent[17] = 0;
    mToParent[18] = 0;
    mToParent[19] = 0;
    mToParent[20] = 0;
    mToParent[21] = 0;
    mToParent[22] = 0;
    mToParent[23] = 0;
    mToParent[24] = 0;
    mToParent[25] = 0;
    mToParent[26] = 0;
    mToParent[27] = 0;
    mToParent[28] = 0;
    mToParent[29] = 0;
    mToParent[30] = 0;
    mToParent[31] = 0;
    mToParent[32] = 0;
    mToParent[33] = 0;
    mToParent[34] = 0;
    mToParent[35] = 0;
    mToParent[36] = 0;
    mToParent[37] = 0;
    mToParent[38] = 0;
    mToParent[39] = 0;
    mToParent[40] = 0;
    mToParent[41] = 0;
    mToParent[42] = 0;
    mToParent[43] = 0;
    mToParent[44] = 0;
    mToParent[45] = 0;
    mToParent[46] = 0;
    mToParent[47] = 0;
    mToParent[48] = 0;
    mToParent[49] = 0;
    mToParent[50] = 0;
    mToParent[51] = 0;
    mToParent[52] = 0;
    mToParent[53] = 0;
    mToParent[54] = 0;
    mToParent[55] = 0;
    mToParent[56] = 0;
    mToParent[57] = 0;
    mToParent[58] = 0;
    mToParent[59] = 0;
    mToParent[60] = 0;
    mToParent[61] = 0;
    mToParent[62] = 0;
    mToParent[63] = 0;
    mToParent[64] = 0;
    mToParent[65] = 0;
    mToParent[66] = 0;
    mToParent[67] = 0;
    mToParent[68] = 0;
    mToParent[69] = 0;
    mToParent[70] = 0;
    mToParent[71] = 0;
    mToParent[72] = 0;
    mToParent[73] = 0;
    mToParent[74] = 0;
    mToParent[75] = 0;
    mToParent[76] = 0;
    mToParent[77] = 0;
    mToParent[78] = 0;
    mToParent[79] = 0;
    mToParent[80] = 0;
    mToParent[81] = 0;
    mToParent[82] = 0;
    mToParent[83] = 0;
    mToParent[84] = 0;
    mToParent[85] = 0;
    mToParent[86] = 0;
    mToParent[87] = 0;
    mToParent[88] = 0;
    mToParent[89] = 0;
    mToParent[90] = 0;
    mToParent[91] = 0;
    mToParent[92] = 0;
    mToParent[93] = 0;
    mToParent[94] = 0;
    mToParent[95] = 0;
    mToParent[96] = 0;
    mToParent[97] = 0;
    mToParent[98] = 0;
    mToParent[99] = 0;
    mToParent[100] = 0;
    mToParent[101] = 0;
    mToParent[102] = 0;
    mToParent[103] = 0;
    mToParent[104] = 0;
    mToParent[105] = 0;
    mToParent[106] = 0;
    mToParent[107] = 0;
    mToParent[108] = 0;
    mToParent[109] = 0;
    mToParent[110] = 0;
    mToParent[111] = 0;
    mToParent[112] = 0;
    mToParent[113] = 0;
    mToParent[114] = 0;
    mToParent[115] = 0;
    mToParent[116] = 0;
    mToParent[117] = 0;
    mToParent[118] = 0;
    mToParent[119] = 0;
    mToParent[120] = 0;
    mToParent[121] = 0;
    mToParent[122] = 0;
    mToParent[123] = 0;
    mToParent[124] = 0;
    mToParent[125] = 0;
    mToParent[126] = 0;
    mToParent[127] = 0;
    mToParent[128] = 0;
    mToParent[129] = 0;
    mToParent[130] = 0;
    mToParent[131] = 0;
    mToParent[132] = 0;
    mToParent[133] = 0;
    mToParent[134] = 0;
    mToParent[135] = 0;
    mToParent[136] = 0;
    mToParent[137] = 0;
    mToParent[138] = 0;
    mToParent[139] = 0;
    mToParent[140] = 0;
    mToParent[141] = 0;
    mToParent[142] = 0;
    mToParent[143] = 0;
    mToParent[144] = 0;
    mToParent[145] = 0;
    mToParent[146] = 0;
    mToParent[147] = 0;
    mToParent[148] = 0;
    mToParent[149] = 0;
    mToParent[150] = 0;
    mToParent[151] = 0;
    mToParent[152] = 0;
    mToParent[153] = 0;
    mToParent[154] = 0;
    mToParent[155] = 0;
    mToParent[156] = 0;
    mToParent[157] = 0;
    mToParent[158] = 0;
    mToParent[159] = 0;
    mToParent[160] = 0;
    mToParent[161] = 0;
    mToParent[162] = 0;
    mToParent[163] = 0;
    mToParent[164] = 0;
    mToParent[165] = 0;
    mToParent[166] = 0;
    mToParent[167] = 0;
    mToParent[168] = 0;
    mToParent[169] = 0;
    mToParent[170] = 0;
    mToParent[171] = 0;
    mToParent[172] = 0;
    mToParent[173] = 0;
    mToParent[174] = 0;
    mToParent[175] = 0;
    mToParent[176] = 0;
    mToParent[177] = 0;
    mToParent[178] = 0;
    mToParent[179] = 0;
    mToParent[180] = 0;
    mToParent[181] = 0;
    mToParent[182] = 0;
    mToParent[183] = 0;
    mToParent[184] = 0;
    mToParent[185] = 0;
    mToParent[186] = 0;
    mToParent[187] = 0;
    mToParent[188] = 0;
    mToParent[189] = 0;
    mToParent[190] = 0;
    mToParent[191] = 0;
    mToParent[192] = 0;
    mToParent[193] = 0;
    mToParent[194] = 0;
    mToParent[195] = 0;
    mToParent[196] = 0;
    mToParent[197] = 0;
    mToParent[198] = 0;
    mToParent[199] = 0;
    mToParent[200] = 0;
    mToParent[201] = 0;
    mToParent[202] = 0;
    mToParent[203] = 0;
    mToParent[204] = 0;
    mToParent[205] = 0;
    mToParent[206] = 0;
    mToParent[207] = 0;
    mToParent[208] = 0;
    mToParent[209] = 0;
    mToParent[210] = 0;
    mToParent[211] = 0;
    mToParent[212] = 0;
    mToParent[213] = 0;
    mToParent[214] = 0;
    mToParent[215] = 0;
    mToParent[216] = 0;
    mToParent[217] = 0;
    mToParent[218] = 0;
    mToParent[219] = 0;
    mToParent[220] = 0;
    mToParent[221] = 0;
    mToParent[222] = 0;
    mToParent[223] = 0;
    mToParent[224] = 0;
    mToParent[225] = 0;
    mToParent[226] = 0;
    mToParent[227] = 0;
    mToParent[228] = 0;
    mToParent[229] = 0;
    mToParent[230] = 0;
    mToParent[231] = 0;
    mToParent[232] = 0;
    mToParent[233] = 0;
    mToParent[234] = 0;
    mToParent[235] = 0;
    mToParent[236] = 0;
    mToParent[237] = 0;
    mToParent[238] = 0;
    mToParent[239] = 0;
    mToParent[240] = 0;
    mToParent[241] = 0;
    mToParent[242] = 0;
    mToParent[243] = 0;
    mToParent[244] = 0;
    mToParent[245] = 0;
    mToParent[246] = 0;
    mToParent[247] = 0;
    mToParent[248] = 0;
    mToParent[249] = 0;
    mToParent[250] = 0;
    mToParent[251] = 0;
    mToParent[252] = 0;
    mToParent[253] = 0;
    mToParent[254] = 0;
    mToParent[255] = 0;
    mOldSkinToOrg[0] = 0;
    mOldSkinToOrg[1] = 0;
    mOldSkinToOrg[2] = 0;
    mOldSkinToOrg[3] = 0;
    mOldSkinToOrg[4] = 0;
    mOldSkinToOrg[5] = 0;
    mOldSkinToOrg[6] = 0;
    mOldSkinToOrg[7] = 0;
    mOldSkinToOrg[8] = 0;
    mOldSkinToOrg[9] = 0;
    mOldSkinToOrg[10] = 0;
    mOldSkinToOrg[11] = 0;
    mOldSkinToOrg[12] = 0;
    mOldSkinToOrg[13] = 0;
    mOldSkinToOrg[14] = 0;
    mOldSkinToOrg[15] = 0;
    mOldSkinToOrg[16] = 0;
    mOldSkinToOrg[17] = 0;
    mOldSkinToOrg[18] = 0;
    mOldSkinToOrg[19] = 0;
    mOldSkinToOrg[20] = 0;
    mOldSkinToOrg[21] = 0;
    mOldSkinToOrg[22] = 0;
    mOldSkinToOrg[23] = 0;
    mOldSkinToOrg[24] = 0;
    mOldSkinToOrg[25] = 0;
    mOldSkinToOrg[26] = 0;
    mOldSkinToOrg[27] = 0;
    mOldSkinToOrg[28] = 0;
    mOldSkinToOrg[29] = 0;
    mOldSkinToOrg[30] = 0;
    mOldSkinToOrg[31] = 0;
    mOldSkinToOrg[32] = 0;
    mOldSkinToOrg[33] = 0;
    mOldSkinToOrg[34] = 0;
    mOldSkinToOrg[35] = 0;
    mOldSkinToOrg[36] = 0;
    mOldSkinToOrg[37] = 0;
    mOldSkinToOrg[38] = 0;
    mOldSkinToOrg[39] = 0;
    mOldSkinToOrg[40] = 0;
    mOldSkinToOrg[41] = 0;
    mOldSkinToOrg[42] = 0;
    mOldSkinToOrg[43] = 0;
    mOldSkinToOrg[44] = 0;
    mOldSkinToOrg[45] = 0;
    mOldSkinToOrg[46] = 0;
    mOldSkinToOrg[47] = 0;
    mOldSkinToOrg[48] = 0;
    mOldSkinToOrg[49] = 0;
    mOldSkinToOrg[50] = 0;
    mOldSkinToOrg[51] = 0;
    mOldSkinToOrg[52] = 0;
    mOldSkinToOrg[53] = 0;
    mOldSkinToOrg[54] = 0;
    mOldSkinToOrg[55] = 0;
    mOldSkinToOrg[56] = 0;
    mOldSkinToOrg[57] = 0;
    mOldSkinToOrg[58] = 0;
    mOldSkinToOrg[59] = 0;
    mOldSkinToOrg[60] = 0;
    mOldSkinToOrg[61] = 0;
    mOldSkinToOrg[62] = 0;
    mOldSkinToOrg[63] = 0;
    mOldSkinToOrg[64] = 0;
    mOldSkinToOrg[65] = 0;
    mOldSkinToOrg[66] = 0;
    mOldSkinToOrg[67] = 0;
    mOldSkinToOrg[68] = 0;
    mOldSkinToOrg[69] = 0;
    mOldSkinToOrg[70] = 0;
    mOldSkinToOrg[71] = 0;
    mOldSkinToOrg[72] = 0;
    mOldSkinToOrg[73] = 0;
    mOldSkinToOrg[74] = 0;
    mOldSkinToOrg[75] = 0;
    mOldSkinToOrg[76] = 0;
    mOldSkinToOrg[77] = 0;
    mOldSkinToOrg[78] = 0;
    mOldSkinToOrg[79] = 0;
    mOldSkinToOrg[80] = 0;
    mOldSkinToOrg[81] = 0;
    mOldSkinToOrg[82] = 0;
    mOldSkinToOrg[83] = 0;
    mOldSkinToOrg[84] = 0;
    mOldSkinToOrg[85] = 0;
    mOldSkinToOrg[86] = 0;
    mOldSkinToOrg[87] = 0;
    mOldSkinToOrg[88] = 0;
    mOldSkinToOrg[89] = 0;
    mOldSkinToOrg[90] = 0;
    mOldSkinToOrg[91] = 0;
    mOldSkinToOrg[92] = 0;
    mOldSkinToOrg[93] = 0;
    mOldSkinToOrg[94] = 0;
    mOldSkinToOrg[95] = 0;
    mOldSkinToOrg[96] = 0;
    mOldSkinToOrg[97] = 0;
    mOldSkinToOrg[98] = 0;
    mOldSkinToOrg[99] = 0;
    mOldSkinToOrg[100] = 0;
    mOldSkinToOrg[101] = 0;
    mOldSkinToOrg[102] = 0;
    mOldSkinToOrg[103] = 0;
    mOldSkinToOrg[104] = 0;
    mOldSkinToOrg[105] = 0;
    mOldSkinToOrg[106] = 0;
    mOldSkinToOrg[107] = 0;
    mOldSkinToOrg[108] = 0;
    mOldSkinToOrg[109] = 0;
    mOldSkinToOrg[110] = 0;
    mOldSkinToOrg[111] = 0;
    mOldSkinToOrg[112] = 0;
    mOldSkinToOrg[113] = 0;
    mOldSkinToOrg[114] = 0;
    mOldSkinToOrg[115] = 0;
    mOldSkinToOrg[116] = 0;
    mOldSkinToOrg[117] = 0;
    mOldSkinToOrg[118] = 0;
    mOldSkinToOrg[119] = 0;
    mOldSkinToOrg[120] = 0;
    mOldSkinToOrg[121] = 0;
    mOldSkinToOrg[122] = 0;
    mOldSkinToOrg[123] = 0;
    mOldSkinToOrg[124] = 0;
    mOldSkinToOrg[125] = 0;
    mOldSkinToOrg[126] = 0;
    mOldSkinToOrg[127] = 0;
    mOldSkinToOrg[128] = 0;
    mOldSkinToOrg[129] = 0;
    mOldSkinToOrg[130] = 0;
    mOldSkinToOrg[131] = 0;
    mOldSkinToOrg[132] = 0;
    mOldSkinToOrg[133] = 0;
    mOldSkinToOrg[134] = 0;
    mOldSkinToOrg[135] = 0;
    mOldSkinToOrg[136] = 0;
    mOldSkinToOrg[137] = 0;
    mOldSkinToOrg[138] = 0;
    mOldSkinToOrg[139] = 0;
    mOldSkinToOrg[140] = 0;
    mOldSkinToOrg[141] = 0;
    mOldSkinToOrg[142] = 0;
    mOldSkinToOrg[143] = 0;
    mOldSkinToOrg[144] = 0;
    mOldSkinToOrg[145] = 0;
    mOldSkinToOrg[146] = 0;
    mOldSkinToOrg[147] = 0;
    mOldSkinToOrg[148] = 0;
    mOldSkinToOrg[149] = 0;
    mOldSkinToOrg[150] = 0;
    mOldSkinToOrg[151] = 0;
    mOldSkinToOrg[152] = 0;
    mOldSkinToOrg[153] = 0;
    mOldSkinToOrg[154] = 0;
    mOldSkinToOrg[155] = 0;
    mOldSkinToOrg[156] = 0;
    mOldSkinToOrg[157] = 0;
    mOldSkinToOrg[158] = 0;
    mOldSkinToOrg[159] = 0;
    mOldSkinToOrg[160] = 0;
    mOldSkinToOrg[161] = 0;
    mOldSkinToOrg[162] = 0;
    mOldSkinToOrg[163] = 0;
    mOldSkinToOrg[164] = 0;
    mOldSkinToOrg[165] = 0;
    mOldSkinToOrg[166] = 0;
    mOldSkinToOrg[167] = 0;
    mOldSkinToOrg[168] = 0;
    mOldSkinToOrg[169] = 0;
    mOldSkinToOrg[170] = 0;
    mOldSkinToOrg[171] = 0;
    mOldSkinToOrg[172] = 0;
    mOldSkinToOrg[173] = 0;
    mOldSkinToOrg[174] = 0;
    mOldSkinToOrg[175] = 0;
    mOldSkinToOrg[176] = 0;
    mOldSkinToOrg[177] = 0;
    mOldSkinToOrg[178] = 0;
    mOldSkinToOrg[179] = 0;
    mOldSkinToOrg[180] = 0;
    mOldSkinToOrg[181] = 0;
    mOldSkinToOrg[182] = 0;
    mOldSkinToOrg[183] = 0;
    mOldSkinToOrg[184] = 0;
    mOldSkinToOrg[185] = 0;
    mOldSkinToOrg[186] = 0;
    mOldSkinToOrg[187] = 0;
    mOldSkinToOrg[188] = 0;
    mOldSkinToOrg[189] = 0;
    mOldSkinToOrg[190] = 0;
    mOldSkinToOrg[191] = 0;
    mOldSkinToOrg[192] = 0;
    mOldSkinToOrg[193] = 0;
    mOldSkinToOrg[194] = 0;
    mOldSkinToOrg[195] = 0;
    mOldSkinToOrg[196] = 0;
    mOldSkinToOrg[197] = 0;
    mOldSkinToOrg[198] = 0;
    mOldSkinToOrg[199] = 0;
    mOldSkinToOrg[200] = 0;
    mOldSkinToOrg[201] = 0;
    mOldSkinToOrg[202] = 0;
    mOldSkinToOrg[203] = 0;
    mOldSkinToOrg[204] = 0;
    mOldSkinToOrg[205] = 0;
    mOldSkinToOrg[206] = 0;
    mOldSkinToOrg[207] = 0;
    mOldSkinToOrg[208] = 0;
    mOldSkinToOrg[209] = 0;
    mOldSkinToOrg[210] = 0;
    mOldSkinToOrg[211] = 0;
    mOldSkinToOrg[212] = 0;
    mOldSkinToOrg[213] = 0;
    mOldSkinToOrg[214] = 0;
    mOldSkinToOrg[215] = 0;
    mOldSkinToOrg[216] = 0;
    mOldSkinToOrg[217] = 0;
    mOldSkinToOrg[218] = 0;
    mOldSkinToOrg[219] = 0;
    mOldSkinToOrg[220] = 0;
    mOldSkinToOrg[221] = 0;
    mOldSkinToOrg[222] = 0;
    mOldSkinToOrg[223] = 0;
    mOldSkinToOrg[224] = 0;
    mOldSkinToOrg[225] = 0;
    mOldSkinToOrg[226] = 0;
    mOldSkinToOrg[227] = 0;
    mOldSkinToOrg[228] = 0;
    mOldSkinToOrg[229] = 0;
    mOldSkinToOrg[230] = 0;
    mOldSkinToOrg[231] = 0;
    mOldSkinToOrg[232] = 0;
    mOldSkinToOrg[233] = 0;
    mOldSkinToOrg[234] = 0;
    mOldSkinToOrg[235] = 0;
    mOldSkinToOrg[236] = 0;
    mOldSkinToOrg[237] = 0;
    mOldSkinToOrg[238] = 0;
    mOldSkinToOrg[239] = 0;
    mOldSkinToOrg[240] = 0;
    mOldSkinToOrg[241] = 0;
    mOldSkinToOrg[242] = 0;
    mOldSkinToOrg[243] = 0;
    mOldSkinToOrg[244] = 0;
    mOldSkinToOrg[245] = 0;
    mOldSkinToOrg[246] = 0;
    mOldSkinToOrg[247] = 0;
    mOldSkinToOrg[248] = 0;
    mOldSkinToOrg[249] = 0;
    mOldSkinToOrg[250] = 0;
    mOldSkinToOrg[251] = 0;
    mOldSkinToOrg[252] = 0;
    mOldSkinToOrg[253] = 0;
    mOldSkinToOrg[254] = 0;
    mOldSkinToOrg[255] = 0;
    mQuantPosScale = 1.0f;
    mHandle = 4294967295u;
    mIsDDOModel = false;
}

cpBakeJoint::~cpBakeJoint() {
}

void cpBakeJoint::setupComponentPtr() {
}

void cpBakeJoint::setup() {
    this->cpComponent::setup();
}

void cpBakeJoint::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uModel*>(pOwner);
    const MtDTI& t0 = pOwner->getDTI();
    MT_CTSTR v0_1 = uDDOModel::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            mIsDDOModel = true;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    mIsDDOModel = false;
}

void cpBakeJoint::move() {
    if (!mActive) {
        return;
    }
    cpDDMrlMgr* pMrlMgr;
    if (mIsDDOModel) {
        uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
        pMrlMgr = pOwner->mpDDMrlMgr;
    } else {
        uDDOActorModel* pOwner = static_cast<uDDOActorModel*>(getOwner());
        pMrlMgr = pOwner->getMrlMgr();
    }
    if (pMrlMgr != nullptr) {
        if (isBaked()) {
            cBakeModel& BakeModel = sBakingJointOrder::getInstance()->mBakeModelQueue[mHandle].mBakingBaseModel;
            pMrlMgr->mpDDMrlCtrl.setBakeModel(&BakeModel);
        } else {
            pMrlMgr->mpDDMrlCtrl.setBakeModel(nullptr);
        }
    }
    if (mBakeReq) {
        if (!isBaked() && mHandle == sBakingJointOrder::INVALID_BAKE_HANDLE) {
            bool result = initBake();
            if (result) {
                mBakeReq = false;
                bake();
            }
        }
    }
    if (mBakeReleaseReq) {
        if (sBakingJointOrder::getInstance()->releaseBakeQueue(mHandle)) {
            mBakeReleaseReq = false;
        }
    }
}

bool cpBakeJoint::isBaked() {
    return sBakingJointOrder::getInstance()->isBaked(mHandle);
}

void cpBakeJoint::kill() {
    mHandle = 0xFFFFFFFF;
}

void cpBakeJoint::upadatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

bool cpBakeJoint::initBake() {
    mIsBaked = false;
    return true;
}

u32 cpBakeJoint::getSkinJointNum() const {
    u32 Num = mSkinJointNum;
    if (!mIsBaked) {
        if (mpModel != nullptr) {
            Num = mpModel->mJointNum;
        }
    }
    return Num;
}

bool cpBakeJoint::buildJointIndexTable() {
    u32 nJoint = mpModel->getJointNum();
    for (u8 i = 0; i < nJoint; i++) {
        mToParent[i] = i;
    }
    
    for (u32 i = 0; i < nJoint; i++) {
        uModel::Joint* pjnt = mpModel->getJointFromIndex(i);
        if (pjnt != nullptr) {
            if (pjnt->getParentIndex() != 255 && chkJointForEditDelete(pjnt->getNo())) {
                u32 RefJntIndex = mpModel->getJointIndexFromNo(getCERefJntNo(pjnt->getNo()));
                mToParent[i] = RefJntIndex;
            }
        }
    }
    
    u32 notskinjnt_num = 0;
    for (u32 i = 0; i < mpResource->getDataNum(); i++) {
        if (mpResource->getData(i)->mBake) {
            notskinjnt_num++;
        }
    }
    
    mSkinJointNum = mpModel->getJointNum() - notskinjnt_num;
    
    memcpy(mOldSkinToOrg, mSkinToOrg, mSkinJointNum);
    memset(mSkinToOrg, 0, mSkinJointNum);
    memset(mOrgToSkin, 0, mpModel->getJointNum());
    
    u32 iSkin = 0;
    for (u32 i = 0; i < mpModel->getJointNum(); i++) {
        uModel::Joint* pjnt = mpModel->getJointFromIndex(i);
        if (chkJointForEditDelete(pjnt->getNo())) {
            mOrgToSkin[i] = 0;
        } else {
            mSkinToOrg[iSkin] = mToParent[i];
            mOrgToSkin[i] = iSkin;
            iSkin++;
        }
    }
    
    const MtMatrix* pimat = mpModel->getModel()->getJointInverseMatrix();
    memcpy(mImat, pimat, sizeof(MtMatrix) * nJoint);
    return true;
}

bool cpBakeJoint::setRenewalEnvelope() {
    if (mpModel != nullptr) {
        sScene::getInstance()->releaseEnvelope(mpModel->getEnvelopeHandle());
        uModel* t0 = mpModel;
        t0->mEnvelopeHandle = 0xFFFFFFFF;
        t0->mEnvelopeHandle = sScene::getInstance()->createEnvelope(mSkinJointNum);
        if (mpModel->mEnvelopeHandle != 0xFFFFFFFFu) {
            mIsBaked = true;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cpBakeJoint::setOriginalEnvelope() {
    sScene::getInstance()->releaseEnvelope(mpModel->getEnvelopeHandle());
    uModel* t0 = mpModel;
    t0->mEnvelopeHandle = 0xFFFFFFFF;
    t0->mEnvelopeHandle = sScene::getInstance()->createEnvelope(t0->mpModel->getJointNum());
    sBakingJointOrder::getInstance()->returnBakeQueue(mHandle);
    mHandle = 0xFFFFFFFF;
    sBakingJointOrder::getInstance()->removeProtectUnits(static_cast<cUnit*>(mpModel));
    return mpModel->mEnvelopeHandle != 0xFFFFFFFFu;
}

cUnit* cpBakeJoint::getOwnerUnit() {
    return mpModel;
}

void cpBakeJoint::setResource(rBakeJoint* pRes) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
    mpResource = pRes;
}

rBakeJoint* cpBakeJoint::getResource() {
    return mpResource;
}

void cpBakeJoint::drawBake(cDraw* pdraw) {
    pdraw->pushContext(false);
    sBakingJointOrder::getInstance()->drawBakingModelOrder(pdraw, mpModel, mHandle);
    pdraw->popContext(false);
}

void cpBakeJoint::requestBake() {
    mBakeReq = true;
    if (mHandle == 0xFFFFFFFFu) {
        return;
    }
    mBakeReleaseReq = true;
}

void cpBakeJoint::releaseBake() {
    if (mHandle == 0xFFFFFFFFu) {
        return;
    }
    mBakeReleaseReq = true;
}

const MtDTI& cpBakeJoint::getDTI() const {
    return cpBakeJoint::DTI;
}

