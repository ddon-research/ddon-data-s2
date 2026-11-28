# Enemy enums

The named enums of the enemy classes and namespaces (`nEnemy`, `nErosionEnemy`, `nErosionEnemyBase`, `nErosionEnemySmall`, `nStatusEnemy` and the enemy resources and components), with their enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value. `nEnemy::ENEMY_ID` is the [ids reference](ids.md). The meanings are in the names; where a page draws more from them it says so ([Enemies](../../explanation/features/enemies.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator after `::`. A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor of the code that branches on the value. Two enumerators share a value where DWARF says so.
### `cEmDamageDirInfo::ResStatus`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 2 | 8 | `ddon_derived::put`, `rActorLight::loadData`, `rEmEffectTable::loadData` |

### `cEmLvUpParam::RES_STATUS`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 7 | 8 | `ddon_derived::put`, `rActorLight::loadData`, `rEmEffectTable::loadData` |

### `cGroupParam::DROP_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SET_TYPE_DROP` | 0 | 0 |  |
| `SET_TYPE_AREA` | 1 | 0 |  |

### `cGroupParam::KILL_AREA_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `KILL_AREA_ALL` | 0 | 2 | `cLayoutSetOm::moveSetUnit`, `cLayoutSetOm::setLayoutUnit` |
| `KILL_AREA_SHAPE` | 1 | 2 | `cLayoutSetEnemy::moveSetUnit`, `cLayoutSetEnemy::setLayoutUnit` |

### `cpEmParamCtrl::ENDURANCE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_SHRINK` | 0 | 0 |  |
| `TYPE_BLOW` | 1 | 0 |  |
| `TYPE_RAGE_SHRINK` | 2 | 0 |  |

### `cpEmParamCtrl::PARAM_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INVALID_TYPE` | 0 | 0 |  |
| `PARAM_TYPE_INIT` | 1 | 0 |  |
| `PHYS_ATK_BASE` | 1 | 0 |  |
| `MAG_ATK_BASE` | 2 | 0 |  |
| `PHYS_ATK_WEP` | 3 | 0 |  |
| `MAG_ATK_WEP` | 4 | 0 |  |
| `PHYS_DEF_BASE` | 5 | 0 |  |
| `MAG_DEF_BASE` | 6 | 0 |  |
| `PHYS_DEF_WEP` | 7 | 0 |  |
| `MAG_DEF_WEP` | 8 | 0 |  |
| `POWER` | 9 | 1 | `nPhysics::System::removeStepEndCallback` |
| `GUARD_DEF_BASE` | 10 | 0 |  |
| `GUARD_DEF_WEP` | 11 | 0 |  |
| `HP_MAX` | 12 | 0 |  |
| `SHP_MAX` | 13 | 0 |  |
| `BLP_MAX` | 14 | 0 |  |
| `DOWN_MAX` | 15 | 0 |  |
| `SHAKE_MAX` | 16 | 0 |  |
| `OCD_ALL_ENDURANCE_MAX` | 17 | 0 |  |
| `RAGE_SHRINK_MAX` | 18 | 0 |  |
| `PARAM_TYPE_NUM` | 19 | 0 |  |
| `TYPE_ALL` | 20 | 0 |  |

### `nEnemy::ACT_BANK_NO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_BANK_NORMAL` | 0 | 0 |  |
| `ACT_BANK_ATTACK` | 1 | 0 |  |
| `ACT_BANK_DAMAGE` | 2 | 0 |  |
| `ACT_BANK_CAUGHT` | 3 | 0 |  |
| `ACT_BANK_PERSONAL` | 4 | 0 |  |
| `ACT_BANK_NUM` | 5 | 0 |  |

### `nEnemy::ACT_NO_ATTACK`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_ATK_NEAR_00` | 4096 | 0 |  |
| `ACT_ATK_NEAR_01` | 4097 | 0 |  |
| `ACT_ATK_NEAR_02` | 4098 | 0 |  |
| `ACT_ATK_NEAR_03` | 4099 | 0 |  |
| `ACT_ATK_NEAR_04` | 4100 | 0 |  |
| `ACT_ATK_NEAR_05` | 4101 | 0 |  |
| `ACT_ATK_NEAR_06` | 4102 | 0 |  |
| `ACT_ATK_NEAR_07` | 4103 | 0 |  |
| `ACT_ATK_TURN_90R` | 4104 | 0 |  |
| `ACT_ATK_TURN_90L` | 4105 | 0 |  |
| `ACT_ATK_TURN_180R` | 4106 | 0 |  |
| `ACT_ATK_TURN_180L` | 4107 | 0 |  |
| `ACT_ATK_BEHIND` | 4108 | 0 |  |
| `ACT_ATK_MIDDLE_00` | 4109 | 0 |  |
| `ACT_ATK_MIDDLE_01` | 4110 | 0 |  |
| `ACT_ATK_JUMP_START` | 4111 | 0 |  |
| `ACT_ATK_JUMP_LANDING` | 4112 | 0 |  |
| `ACT_ATK_JUMP2_START` | 4113 | 0 |  |
| `ACT_ATK_JUMP2_LANDING` | 4114 | 0 |  |
| `ACT_ATK_JUMP3_START` | 4115 | 0 |  |
| `ACT_ATK_JUMP3_LANDING` | 4116 | 0 |  |
| `ACT_ATK_DASH_MOVE` | 4117 | 0 |  |
| `ACT_ATK_DASH_END` | 4118 | 0 |  |
| `ACT_ATK_DASH_FINISH` | 4119 | 0 |  |
| `ACT_ATK_SPELL0_START` | 4120 | 0 |  |
| `ACT_ATK_SPELL0_SHOOT` | 4121 | 0 |  |
| `ACT_ATK_SPELL0_SET` | 4122 | 0 |  |
| `ACT_ATK_SPELL1_START` | 4123 | 0 |  |
| `ACT_ATK_SPELL1_SHOOT` | 4124 | 0 |  |
| `ACT_ATK_SPELL1_SET` | 4125 | 0 |  |
| `ACT_ATK_SPELL2_START` | 4126 | 0 |  |
| `ACT_ATK_SPELL2_SHOOT` | 4127 | 0 |  |
| `ACT_ATK_SPELL2_SET` | 4128 | 0 |  |
| `ACT_ATK_SPELL3_START` | 4129 | 0 |  |
| `ACT_ATK_SPELL3_SHOOT` | 4130 | 0 |  |
| `ACT_ATK_SPELL3_SET` | 4131 | 0 |  |
| `ACT_ATK_SPELL4_START` | 4132 | 0 |  |
| `ACT_ATK_SPELL4_SHOOT` | 4133 | 0 |  |
| `ACT_ATK_SPELL4_SET` | 4134 | 0 |  |
| `ACT_ATK_SUMMON_START` | 4135 | 0 |  |
| `ACT_ATK_SUMMON_MAIN` | 4136 | 0 |  |
| `ACT_ATK_SUMMON_SET` | 4137 | 0 |  |
| `ACT_ATK_SHELL_00` | 4138 | 0 |  |
| `ACT_ATK_SHELL_01` | 4139 | 0 |  |
| `ACT_ATK_SHELL_02` | 4140 | 0 |  |
| `ACT_ATK_SHELL_03` | 4141 | 0 |  |
| `ACT_ATK_SHELL_04` | 4142 | 0 |  |
| `ACT_ATK_SHELL_05` | 4143 | 0 |  |
| `ACT_ATK_BREATH_00` | 4144 | 0 |  |
| `ACT_ATK_BREATH_01` | 4145 | 0 |  |
| `ACT_ATK_BREATH_02` | 4146 | 0 |  |
| `ACT_ATK_BREATH_03` | 4147 | 0 |  |
| `ACT_ATK_BREATH_04` | 4148 | 0 |  |
| `ACT_ATK_BREATH_05` | 4149 | 0 |  |
| `ACT_ATK_SHAKE_OFF_00` | 4150 | 0 |  |
| `ACT_ATK_RESET_00` | 4151 | 0 |  |
| `ACT_ATK_RESET_01` | 4152 | 0 |  |
| `ACT_ATK_RESET_01_END` | 4153 | 0 |  |
| `ACT_ATTACK_BREATH_WAIT` | 4154 | 0 |  |
| `ACT_ATTACK_BREATH` | 4155 | 0 |  |
| `ACT_GUARD_COUNTER` | 4156 | 0 |  |
| `ACT_CATCH_START` | 4157 | 0 |  |
| `ACT_CATCH_WAIT` | 4158 | 0 |  |
| `ACT_CATCH_SUCCESS` | 4159 | 0 |  |
| `ACT_CATCH_LOOP` | 4160 | 0 |  |
| `ACT_CATCH_ATTACK` | 4161 | 0 |  |
| `ACT_CATCH_FAILED` | 4162 | 0 |  |
| `ACT_CATCH_RELEASE` | 4163 | 0 |  |
| `ACT_CATCH_CANCEL` | 4164 | 0 |  |
| `ACT_AIR_ATK_NEAR` | 4165 | 0 |  |
| `ACT_AIR_ATK_MIDDLE_START` | 4166 | 0 |  |
| `ACT_AIR_ATK_MIDDLE_ATTACK` | 4167 | 0 |  |
| `ACT_AIR_ATK_JUMP_START` | 4168 | 0 |  |
| `ACT_AIR_ATK_JUMP_END` | 4169 | 0 |  |
| `ACT_AIR_ATK_JUMP2_START` | 4170 | 0 |  |
| `ACT_AIR_ATK_JUMP2_END` | 4171 | 0 |  |
| `ACT_AIR_ATK_SHAKE_OFF` | 4172 | 0 |  |
| `ACT_AIR_ATK_RESET` | 4173 | 0 |  |
| `ACT_AIR_ATK_SPELL0_START` | 4174 | 0 |  |
| `ACT_AIR_ATK_SPELL0_SHOOT` | 4175 | 0 |  |
| `ACT_AIR_ATK_SPELL0_SET` | 4176 | 0 |  |
| `ACT_AIR_ATK_SPELL1_START` | 4177 | 0 |  |
| `ACT_AIR_ATK_SPELL1_SHOOT` | 4178 | 0 |  |
| `ACT_AIR_ATK_SPELL1_SET` | 4179 | 0 |  |
| `ACT_AIR_ATK_SPELL2_START` | 4180 | 0 |  |
| `ACT_AIR_ATK_SPELL2_SHOOT` | 4181 | 0 |  |
| `ACT_AIR_ATK_SPELL2_SET` | 4182 | 0 |  |
| `ACT_AIR_ATK_SPELL3_START` | 4183 | 0 |  |
| `ACT_AIR_ATK_SPELL3_SHOOT` | 4184 | 0 |  |
| `ACT_AIR_ATK_SPELL3_SET` | 4185 | 0 |  |
| `ACT_AIR_ATK_SPELL4_START` | 4186 | 0 |  |
| `ACT_AIR_ATK_SPELL4_SHOOT` | 4187 | 0 |  |
| `ACT_AIR_ATK_SPELL4_SET` | 4188 | 0 |  |
| `ACT_AIR_ATK_SUMMON_START` | 4189 | 0 |  |
| `ACT_AIR_ATK_SUMMON_MAIN` | 4190 | 0 |  |
| `ACT_AIR_ATK_SUMMON_SET` | 4191 | 0 |  |
| `ACT_AIR_ATK_SHELL_00` | 4192 | 0 |  |
| `ACT_AIR_ATK_SHELL_01` | 4193 | 0 |  |
| `ACT_AIR_ATK_SHELL_02` | 4194 | 0 |  |
| `ACT_AIR_ATK_SHELL_03` | 4195 | 0 |  |
| `ACT_AIR_ATK_SHELL_04` | 4196 | 0 |  |
| `ACT_AIR_ATK_SHELL_05` | 4197 | 0 |  |
| `ACT_AIR_ATK_BREATH` | 4198 | 0 |  |
| `ACT_AIR_ATK_BREATH2` | 4199 | 0 |  |
| `ACT_AIR_CATCH_START` | 4200 | 0 |  |
| `ACT_AIR_CATCH_WAIT` | 4201 | 0 |  |
| `ACT_AIR_CATCH_SUCCESS` | 4202 | 0 |  |
| `ACT_AIR_CATCH_LOOP` | 4203 | 0 |  |
| `ACT_AIR_CATCH_ATTACK` | 4204 | 0 |  |
| `ACT_AIR_CATCH_FAILED` | 4205 | 0 |  |
| `ACT_AIR_CATCH_RELEASE` | 4206 | 0 |  |
| `ACT_AIR_CATCH_CANCEL` | 4207 | 0 |  |
| `ACT_ATK_HERALD` | 4208 | 0 |  |
| `ACT_ATK_HERALD_VER1` | 4209 | 0 |  |
| `ACT_ATK_HERALD_VER2` | 4210 | 0 |  |
| `ACT_ATK_SING_CHARGE` | 4211 | 0 |  |
| `ACT_AIR_ATK_JUMP3_START` | 4212 | 0 |  |
| `ACT_AIR_ATK_JUMP3_END` | 4213 | 0 |  |
| `ACT_ATK_RAPID_SPELL1_START` | 4214 | 0 |  |
| `ACT_ATK_RAPID_SPELL1_SHOOT` | 4215 | 0 |  |
| `ACT_ATK_RAPID_SPELL1_SET` | 4216 | 0 |  |
| `ACT_ATK_RAPID_SPELL1_END` | 4217 | 0 |  |
| `ACT_ATK_RAPID_SPELL2_START` | 4218 | 0 |  |
| `ACT_ATK_RAPID_SPELL2_SHOOT` | 4219 | 0 |  |
| `ACT_ATK_RAPID_SPELL2_SET` | 4220 | 0 |  |
| `ACT_ATK_RAPID_SPELL2_END` | 4221 | 0 |  |
| `ACT_ATK_CHARGE_START` | 4222 | 0 |  |
| `ACT_ATK_CHARGE_LOOP` | 4223 | 0 |  |
| `ACT_ATK_CHARGE_END` | 4224 | 0 |  |
| `ACT_ATK_CHARGE2_START` | 4225 | 0 |  |
| `ACT_ATK_CHARGE2_LOOP` | 4226 | 0 |  |
| `ACT_ATK_CHARGE2_END` | 4227 | 0 |  |
| `ACT_AIR_ATK_NEAR2` | 4228 | 0 |  |
| `ACT_AIR_ATK_NEAR3` | 4229 | 0 |  |
| `ACT_AIR_ATK_NEAR4` | 4230 | 0 |  |
| `ACT_AIR_ATK_NEAR5` | 4231 | 0 |  |
| `ACT_AIR_ATK_NEAR6` | 4232 | 0 |  |
| `ACT_AIR_ATK_MIDDLE2_START` | 4233 | 0 |  |
| `ACT_AIR_ATK_MIDDLE2_ATTACK` | 4234 | 0 |  |
| `ACT_AIR_ATK_MIDDLE3_START` | 4235 | 0 |  |
| `ACT_AIR_ATK_MIDDLE3_ATTACK` | 4236 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL1_START` | 4237 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL1_SHOOT` | 4238 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL1_SET` | 4239 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL1_END` | 4240 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL2_START` | 4241 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL2_SHOOT` | 4242 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL2_SET` | 4243 | 0 |  |
| `ACT_AIR_ATK_RAPID_SPELL2_END` | 4244 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_START` | 4245 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SHOOT_0` | 4246 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SET_0` | 4247 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SHOOT_1` | 4248 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SET_1` | 4249 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_END` | 4250 | 0 |  |
| `ACT_CATCH_START_STRETCH` | 4251 | 0 |  |
| `ACT_CATCH_WAIT_STRETCH` | 4252 | 0 |  |
| `ACT_CATCH_WAIT_STRETCH_LONG` | 4253 | 0 |  |
| `ACT_CATCH_SUCCESS_STRETCH` | 4254 | 0 |  |
| `ACT_CATCH_FAILED_STRETCH` | 4255 | 0 |  |
| `ACT_CATCH_FAILED_STRETCH_LONG` | 4256 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SHOOT_2` | 4257 | 0 |  |
| `ACT_ATK_RAPID_SPELL3_SET_2` | 4258 | 0 |  |
| `ACT_AIR_ATK_AVOID_R` | 4259 | 0 |  |
| `ACT_AIR_ATK_AVOID_L` | 4260 | 0 |  |
| `ACT_BAPH_FOUNDATION_START` | 4261 | 0 |  |
| `ACT_ATTACK_END` | 4262 | 0 |  |
| `ACT_ATTACK_NUM` | 166 | 0 |  |

### `nEnemy::ACT_NO_CAUGHT`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_CAUGHT_BEARDOWN_START` | 12288 | 0 |  |
| `ACT_CAUGHT_BEARDOWN_SUCCESS` | 12289 | 0 |  |
| `ACT_CAUGHT_BEARDOWN_LOOP` | 12290 | 0 |  |
| `ACT_CAUGHT_BEARDOWN_FAILED` | 12291 | 0 |  |
| `ACT_CAUGHT_BEARDOWN_ESCAPE` | 12292 | 0 |  |
| `ACT_CAUGHT_BEARDOWN_CANCEL` | 12293 | 0 |  |
| `ACT_CAUGHT_BIND_START` | 12294 | 0 |  |
| `ACT_CAUGHT_BIND_SUCCESS` | 12295 | 0 |  |
| `ACT_CAUGHT_BIND_LOOP` | 12296 | 0 |  |
| `ACT_CAUGHT_BIND_FAILED` | 12297 | 0 |  |
| `ACT_CAUGHT_BIND_ESCAPE` | 12298 | 0 |  |
| `ACT_CAUGHT_BIND_CANCEL` | 12299 | 0 |  |
| `ACT_CAUGHT_END` | 12300 | 0 |  |
| `ACT_CAUGHT_NUM` | 12 | 0 |  |

### `nEnemy::ACT_NO_DAMAGE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_SHRINK_SF` | 8192 | 0 |  |
| `ACT_SHRINK_SB` | 8193 | 0 |  |
| `ACT_SHRINK_SR` | 8194 | 0 |  |
| `ACT_SHRINK_SL` | 8195 | 0 |  |
| `ACT_SHRINK_LF` | 8196 | 0 |  |
| `ACT_SHRINK_LB` | 8197 | 0 |  |
| `ACT_SHRINK_AIR_SF` | 8198 | 0 |  |
| `ACT_SHRINK_AIR_LF` | 8199 | 0 |  |
| `ACT_SHRINK_AIR_BLOW_S` | 8200 | 0 |  |
| `ACT_SHRINK_AIR_BLOW_L` | 8201 | 0 |  |
| `ACT_SWAYED` | 8202 | 0 |  |
| `ACT_SWAYED_END` | 8203 | 0 |  |
| `ACT_JUMP_SWAYED` | 8204 | 0 |  |
| `ACT_JUMP_SWAYED_LANDING` | 8205 | 0 |  |
| `ACT_JUMP_SWAYED_GETUP` | 8206 | 0 |  |
| `ACT_AIR_SWAYED` | 8207 | 0 |  |
| `ACT_AIR_SWAYED_LANDING` | 8208 | 0 |  |
| `ACT_AIR_SWAYED_GETUP` | 8209 | 0 |  |
| `ACT_BLOW_F` | 8210 | 0 |  |
| `ACT_BLOW_B` | 8211 | 0 |  |
| `ACT_BLOW_R` | 8212 | 0 |  |
| `ACT_BLOW_L` | 8213 | 0 |  |
| `ACT_BLOW_SLAM` | 8214 | 0 |  |
| `ACT_BLOW_LAUNCH` | 8215 | 0 |  |
| `ACT_BLOW_AIR_F` | 8216 | 0 |  |
| `ACT_BLOW_AIR_DEF` | 8217 | 0 |  |
| `ACT_BLOW_AIR_SLAM` | 8218 | 0 |  |
| `ACT_BLOW_AIR_LAUNCH` | 8219 | 0 |  |
| `ACT_BLOW_LANDING_U` | 8220 | 0 |  |
| `ACT_BLOW_LANDING_A` | 8221 | 0 |  |
| `ACT_BLOW_LANDING_R` | 8222 | 0 |  |
| `ACT_BLOW_LANDING_L` | 8223 | 0 |  |
| `ACT_CRASH_FALL` | 8224 | 0 |  |
| `ACT_CRASH_LANDING` | 8225 | 0 |  |
| `ACT_CRASH_LOOP` | 8226 | 0 |  |
| `ACT_CRASH_GETUP` | 8227 | 0 |  |
| `ACT_ALTITUDE_FALL` | 8228 | 0 |  |
| `ACT_ALTITUDE_FALL_LANDING` | 8229 | 0 |  |
| `ACT_TO_DOWN_DAMAGE_U` | 8230 | 0 |  |
| `ACT_TO_DOWN_DAMAGE_A` | 8231 | 0 |  |
| `ACT_TO_DOWN_DAMAGE_R` | 8232 | 0 |  |
| `ACT_TO_DOWN_DAMAGE_L` | 8233 | 0 |  |
| `ACT_DOWN_WAIT_U` | 8234 | 0 |  |
| `ACT_DOWN_WAIT_A` | 8235 | 0 |  |
| `ACT_DOWN_WAIT_R` | 8236 | 0 |  |
| `ACT_DOWN_WAIT_L` | 8237 | 0 |  |
| `ACT_DOWN_DAMAGE_U` | 8238 | 0 |  |
| `ACT_DOWN_DAMAGE_A` | 8239 | 0 |  |
| `ACT_DOWN_DAMAGE_R` | 8240 | 0 |  |
| `ACT_DOWN_DAMAGE_L` | 8241 | 0 |  |
| `ACT_GET_UP_U` | 8242 | 0 |  |
| `ACT_GET_UP_A` | 8243 | 0 |  |
| `ACT_GET_UP_R` | 8244 | 0 |  |
| `ACT_GET_UP_L` | 8245 | 0 |  |
| `ACT_DEAD_COLLAPSE` | 8246 | 0 |  |
| `ACT_DEAD_U` | 8247 | 0 |  |
| `ACT_DEAD_A` | 8248 | 0 |  |
| `ACT_DEAD_R` | 8249 | 0 |  |
| `ACT_DEAD_L` | 8250 | 0 |  |
| `ACT_DEAD_SELF` | 8251 | 0 |  |
| `ACT_STUN` | 8252 | 0 |  |
| `ACT_STUN_END` | 8253 | 0 |  |
| `ACT_SLEEP_START` | 8254 | 0 |  |
| `ACT_SLEEP_LOOP` | 8255 | 0 |  |
| `ACT_SLEEP_GETUP` | 8256 | 0 |  |
| `ACT_BIND` | 8257 | 0 |  |
| `ACT_BIND_AIR` | 8258 | 0 |  |
| `ACT_DMG_WIND` | 8259 | 0 |  |
| `ACT_DMG_QUAKE` | 8260 | 0 |  |
| `ACT_GUARD_HIT` | 8261 | 0 |  |
| `ACT_GUARD_BREAK` | 8262 | 0 |  |
| `ACT_FREEZE` | 8263 | 0 |  |
| `ACT_FREEZE_AIR` | 8264 | 0 |  |
| `ACT_FREEZE_FLY` | 8265 | 0 |  |
| `ACT_FREEZE_LANDING` | 8266 | 0 |  |
| `ACT_FREEZE_FALL` | 8267 | 0 |  |
| `ACT_FREEZE_END` | 8268 | 0 |  |
| `ACT_BLOW_TO_SHRINK_AIR_BLOW_S` | 8269 | 0 |  |
| `ACT_BLOW_TO_SHRINK_AIR_BLOW_L` | 8270 | 0 |  |
| `ACT_BLOW_SLAM_B` | 8271 | 0 |  |
| `ACT_MOVE_FREEZE_DIE_U` | 8272 | 0 |  |
| `ACT_MOVE_FREEZE_DIE_A` | 8273 | 0 |  |
| `ACT_MOVE_FREEZE_DIE_R` | 8274 | 0 |  |
| `ACT_MOVE_FREEZE_DIE_L` | 8275 | 0 |  |
| `ACT_CHANCE_DOWN_WAIT_U` | 8276 | 0 |  |
| `ACT_CHANCE_DOWN_WAIT_A` | 8277 | 0 |  |
| `ACT_CHANCE_DOWN_WAIT_R` | 8278 | 0 |  |
| `ACT_CHANCE_DOWN_WAIT_L` | 8279 | 0 |  |
| `ACT_CRASH_SLAM` | 8280 | 0 |  |
| `ACT_PETRIFACTION` | 8281 | 0 |  |
| `ACT_PETRI_AIR` | 8282 | 0 |  |
| `ACT_PETRI_FLY` | 8283 | 0 |  |
| `ACT_PETRI_LANDING` | 8284 | 0 |  |
| `ACT_PETRI_FALL` | 8285 | 0 |  |
| `ACT_PETRI_END` | 8286 | 0 |  |
| `ACT_GOLDEN` | 8287 | 0 |  |
| `ACT_GOLDEN_AIR` | 8288 | 0 |  |
| `ACT_GOLDEN_FLY` | 8289 | 0 |  |
| `ACT_GOLDEN_LANDING` | 8290 | 0 |  |
| `ACT_GOLDEN_FALL` | 8291 | 0 |  |
| `ACT_GOLDEN_END` | 8292 | 0 |  |
| `ACT_BLOW_TO_SHRINK_AIR_BLOW_S_FOR_FLOAT` | 8293 | 0 |  |
| `ACT_BLOW_TO_SHRINK_AIR_BLOW_L_FOR_FLOAT` | 8294 | 0 |  |
| `ACT_DMG_TO_FALL` | 8295 | 0 |  |
| `ACT_WITHDRAWAL` | 8296 | 0 |  |
| `ACT_CRASH_FALL_TO_DOWN` | 8297 | 0 |  |
| `ACT_CRASH_LANDING_TO_DOWN` | 8298 | 0 |  |
| `ACT_FALL_TO_DOWN` | 8299 | 0 |  |
| `ACT_FALL_LANDING_TO_DOWN` | 8300 | 0 |  |
| `ACT_FALL_SWAYED` | 8301 | 0 |  |
| `ACT_FALL_SWAYED_LANDING` | 8302 | 0 |  |
| `ACT_WANI_SP_DOWN_BLOW` | 8303 | 0 |  |
| `ACT_WANI_SP_DOWN_BLOW_LAND` | 8304 | 0 |  |
| `ACT_WANI_SP_DOWN_LOOP` | 8305 | 0 |  |
| `ACT_WANI_SP_DOWN_END` | 8306 | 0 |  |
| `ACT_WANI_SP_FALL_TO_DOWN` | 8307 | 0 |  |
| `ACT_GORE_SP_YOROYORO_LEFT_LOOP` | 8308 | 0 |  |
| `ACT_GORE_SP_YOROYORO_LEFT_END` | 8309 | 0 |  |
| `ACT_GORE_SP_YOROYORO_RIGHT_LOOP` | 8310 | 0 |  |
| `ACT_GORE_SP_YOROYORO_RIGHT_END` | 8311 | 0 |  |
| `ACT_GET_UP_U_FROM_CHANCE_DOWN` | 8312 | 0 |  |
| `ACT_GET_UP_A_FROM_CHANCE_DOWN` | 8313 | 0 |  |
| `ACT_GET_UP_R_FROM_CHANCE_DOWN` | 8314 | 0 |  |
| `ACT_GET_UP_L_FROM_CHANCE_DOWN` | 8315 | 0 |  |
| `ACT_DAMAGE_END` | 8316 | 0 |  |
| `ACT_DAMAGE_NUM` | 124 | 0 |  |

### `nEnemy::ACT_NO_NORMAL`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_NORMAL_WAIT` | 0 | 0 |  |
| `ACT_NORMAL_WAIT_VER1` | 1 | 0 |  |
| `ACT_NORMAL_WAIT_VER2` | 2 | 0 |  |
| `ACT_NORMAL_WALK` | 3 | 0 |  |
| `ACT_NORMAL_WALK_STOP` | 4 | 0 |  |
| `ACT_NORMAL_TRACE_WALK` | 5 | 0 |  |
| `ACT_NORMAL_TURN_TARGET` | 6 | 0 |  |
| `ACT_NORMAL_TURN_OPPOSITE` | 7 | 0 |  |
| `ACT_NORMAL_TURN90_R` | 8 | 0 |  |
| `ACT_NORMAL_TURN90_L` | 9 | 0 |  |
| `ACT_NORMAL_TURN180_R` | 10 | 0 |  |
| `ACT_NORMAL_TURN180_L` | 11 | 0 |  |
| `ACT_NORMAL_TO_BATTLE` | 12 | 0 |  |
| `ACT_NORMAL_TO_BATTLE_VER1` | 13 | 0 |  |
| `ACT_BATTLE_TO_NORMAL` | 14 | 0 |  |
| `ACT_DRAWN_SWORD` | 15 | 0 |  |
| `ACT_NORMAL_FSM` | 16 | 0 |  |
| `ACT_BATTLE_WAIT` | 17 | 0 |  |
| `ACT_BATTLE_WAIT_VER1` | 18 | 0 |  |
| `ACT_BATTLE_WAIT_VER2` | 19 | 0 |  |
| `ACT_BATTLE_WAIT_VER3` | 20 | 0 |  |
| `ACT_BATTLE_WAIT_VER4` | 21 | 0 |  |
| `ACT_BATTLE_WAIT_VER5` | 22 | 0 |  |
| `ACT_BATTLE_WALK` | 23 | 0 |  |
| `ACT_BATTLE_WALK_STOP` | 24 | 0 |  |
| `ACT_BATTLE_TRACE_WALK` | 25 | 0 |  |
| `ACT_NORMAL_RUN` | 26 | 0 |  |
| `ACT_NORMAL_RUN_STOP` | 27 | 0 |  |
| `ACT_NORMAL_TRACE_RUN` | 28 | 0 |  |
| `ACT_NORMAL_DASH` | 29 | 0 |  |
| `ACT_NORMAL_DASH_STOP` | 30 | 0 |  |
| `ACT_NORMAL_TRACE_DASH` | 31 | 0 |  |
| `ACT_BATTLE_TURN_TARGET` | 32 | 0 |  |
| `ACT_BATTLE_TURN_OPPOSITE` | 33 | 0 |  |
| `ACT_BATTLE_TURN90_R` | 34 | 0 |  |
| `ACT_BATTLE_TURN90_L` | 35 | 0 |  |
| `ACT_BATTLE_TURN180_R` | 36 | 0 |  |
| `ACT_BATTLE_TURN180_L` | 37 | 0 |  |
| `ACT_DEFAULT_JUMP` | 38 | 0 |  |
| `ACT_DURING_POINT_JUMP` | 39 | 0 |  |
| `ACT_NORMAL_LANDING` | 40 | 0 |  |
| `ACT_NORMAL_FALL` | 41 | 0 |  |
| `ACT_FALL_LANDING` | 42 | 0 |  |
| `ACT_GUARD_START` | 43 | 0 |  |
| `ACT_GUARD_WAIT` | 44 | 0 |  |
| `ACT_GUARD_END` | 45 | 0 |  |
| `ACT_ANGRY_START` | 46 | 0 |  |
| `ACT_TAKE_OFF` | 47 | 0 |  |
| `ACT_LANDING` | 48 | 0 |  |
| `ACT_LANDING_APPROACH` | 49 | 0 |  |
| `ACT_HOVER_TO_FLY` | 50 | 0 |  |
| `ACT_FLY_TO_HOVER` | 51 | 0 |  |
| `ACT_HOVER_LOOP` | 52 | 0 |  |
| `ACT_HOVER_MOVE` | 53 | 0 |  |
| `ACT_HOVER_TRACE_MOVE` | 54 | 0 |  |
| `ACT_HOVER_TURN_TARGET` | 55 | 0 |  |
| `ACT_HOVER_TURN_R` | 56 | 0 |  |
| `ACT_HOVER_TURN_L` | 57 | 0 |  |
| `ACT_FLY_MOVE` | 58 | 0 |  |
| `ACT_FLAP_MOVE` | 59 | 0 |  |
| `ACT_FLY_TRACE_MOVE` | 60 | 0 |  |
| `ACT_FLAP_TRACE_MOVE` | 61 | 0 |  |
| `ACT_RETURN_TERRITORY_WARP` | 62 | 0 |  |
| `ACT_BACK_STEP` | 63 | 0 |  |
| `ACT_BACK_TURN_90_R` | 64 | 0 |  |
| `ACT_BACK_TURN_90_L` | 65 | 0 |  |
| `ACT_BACKWORD_MOVE` | 66 | 0 |  |
| `ACT_AROUND_MOVE_R` | 67 | 0 |  |
| `ACT_AROUND_MOVE_L` | 68 | 0 |  |
| `ACT_AROUND_MOVE_STOP_R` | 69 | 0 |  |
| `ACT_AROUND_MOVE_STOP_L` | 70 | 0 |  |
| `ACT_APPEAR` | 71 | 0 |  |
| `ACT_APPEAR_VER1` | 72 | 0 |  |
| `ACT_APPEAR_VER2` | 73 | 0 |  |
| `ACT_APPEAR_VER3` | 74 | 0 |  |
| `ACT_APPEAR_VER4` | 75 | 0 |  |
| `ACT_APPEAR_END` | 76 | 0 |  |
| `ACT_APPEAR_END_VER1` | 77 | 0 |  |
| `ACT_APPEAR_END_VER2` | 78 | 0 |  |
| `ACT_APPEAR_END_VER3` | 79 | 0 |  |
| `ACT_APPEAR_END_VER4` | 80 | 0 |  |
| `ACT_HOVER_FORWORD` | 81 | 0 |  |
| `ACT_HOVER_BACKWORD` | 82 | 0 |  |
| `ACT_HOVER_LATERAL_R` | 83 | 0 |  |
| `ACT_HOVER_LATERAL_L` | 84 | 0 |  |
| `ACT_HOVER_UPWORD` | 85 | 0 |  |
| `ACT_HOVER_DOWNWORD` | 86 | 0 |  |
| `ACT_HOVER_FORWORD_STOP` | 87 | 0 |  |
| `ACT_HOVER_BACKWORD_STOP` | 88 | 0 |  |
| `ACT_HOVER_LATERAL_R_STOP` | 89 | 0 |  |
| `ACT_HOVER_LATERAL_L_STOP` | 90 | 0 |  |
| `ACT_NORMAL_FSMDIRECT` | 91 | 0 |  |
| `ACT_NORMAL_MOTION_SET` | 92 | 0 |  |
| `ACT_ENSHEATHE_SWORD` | 93 | 0 |  |
| `ACT_SUMMON_WAIT` | 94 | 0 |  |
| `ACT_SUMMON_APPEAR` | 95 | 0 |  |
| `ACT_AIR_AVOID_R` | 96 | 0 |  |
| `ACT_AIR_AVOID_L` | 97 | 0 |  |
| `ACT_NPC_TALK_MOT` | 98 | 0 |  |
| `ACT_OM_WAIT` | 99 | 0 |  |
| `ACT_AVOID_RIGHT` | 100 | 0 |  |
| `ACT_AVOID_LEFT` | 101 | 0 |  |
| `ACT_AIR_AVOID_BACK` | 102 | 0 |  |
| `ACT_REGENERATE_START` | 103 | 0 |  |
| `ACT_REGENERATE_SET` | 104 | 0 |  |
| `ACT_HOVER_DIZZILY_MOVE` | 105 | 0 |  |
| `ACT_HOVER_DIZZILY_TRACE_MOVE` | 106 | 0 |  |
| `ACT_WARP_START` | 107 | 0 |  |
| `ACT_WARP_END` | 108 | 0 |  |
| `ACT_WARP2_START` | 109 | 0 |  |
| `ACT_WARP2_END` | 110 | 0 |  |
| `ACT_WARP3_START` | 111 | 0 |  |
| `ACT_WARP3_END` | 112 | 0 |  |
| `ACT_BACK_MOVE_START` | 113 | 0 |  |
| `ACT_BACK_MOVE_END` | 114 | 0 |  |
| `ACT_EROSION_REGENERATE_ALL` | 115 | 0 |  |
| `ACT_EROSION_REGENERATE_ALL_AIR` | 116 | 0 |  |
| `ACT_EROSION_REGENERATE_INIT` | 117 | 0 |  |
| `ACT_EROSION_REGENERATE_INIT_AIR` | 118 | 0 |  |
| `ACT_EROSION_REGENERATE_PRIO` | 119 | 0 |  |
| `ACT_EROSION_REGENERATE_PRIO_AIR` | 120 | 0 |  |
| `ACT_GROUND_WARP_START` | 121 | 0 |  |
| `ACT_GROUND_WARP_END` | 122 | 0 |  |
| `ACT_GROUND_WARP2_START` | 123 | 0 |  |
| `ACT_GROUND_WARP2_END` | 124 | 0 |  |
| `ACT_GROUND_WARP3_START` | 125 | 0 |  |
| `ACT_GROUND_WARP3_END` | 126 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_ALL` | 127 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_ALL_AIR` | 128 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_INIT` | 129 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_INIT_AIR` | 130 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_PRIO` | 131 | 0 |  |
| `ACT_EROSION_REGENERATE_SET_PRIO_AIR` | 132 | 0 |  |
| `ACT_NORMAL_END` | 133 | 0 |  |
| `ACT_NORMAL_NUM` | 133 | 0 |  |

### `nEnemy::CUSTOM_WORK_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CUSTOM_WORK_HOVER_ALTITUDE00` | 256 | 0 |  |
| `CUSTOM_WORK_HOVER_ALTITUDE01` | 512 | 0 |  |
| `CUSTOM_WORK_HOVER_BASE_MODE` | 1024 | 0 |  |
| `CUSTOM_WORK_EROSION_SMALL` | 2048 | 0 |  |
| `CUSTOM_WORK_SUICIDE_REGION_1` | 16384 | 0 |  |
| `CUSTOM_WORK_SUICIDE_REGION_2` | 32768 | 0 |  |

### `nEnemy::DMG_TIMER_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DTT_NOTHING` | 0 | 0 |  |
| `DTT_FROM_BLOW` | 1 | 0 |  |
| `DTT_FROM_CRUSH` | 2 | 0 |  |
| `DTT_FROM_TAKE_DOWN` | 3 | 0 |  |
| `DTT_FROM_SWAYED` | 4 | 0 |  |
| `DTT_FROM_YOROYORO` | 5 | 0 |  |
| `DTT_MAX` | 6 | 0 |  |

### `nEnemy::DM_DIR_JUDGE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DIR_TYPE_ONLY_FRONT` | 0 | 0 |  |
| `DIR_TYPE_2DIR_FB` | 1 | 0 |  |
| `DIR_TYPE_2DIR_LR` | 2 | 0 |  |
| `DIR_TYPE_4DIR` | 3 | 0 |  |
| `DIR_TYPE_NUM` | 4 | 0 |  |

### `nEnemy::DOWN_DIR`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DOWN_DIR_NOTHING` | 0 | 1 | `uEnemy::updateObjStatus` |
| `DOWN_DIR_UTSUBUSE` | 1 | 1 | `uEnemy::updateObjStatus` |
| `DOWN_DIR_AOMUKE` | 2 | 1 | `uEnemy::updateObjStatus` |
| `DOWN_DIR_LEFT` | 3 | 1 | `uEnemy::updateObjStatus` |
| `DOWN_DIR_RIGHT` | 4 | 1 | `uEnemy::updateObjStatus` |

### `nEnemy::EMCOL_BANK`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EMCOL_BANK_NORMAL` | 0 | 0 |  |
| `EMCOL_BANK_ATTACK` | 1 | 0 |  |
| `EMCOL_BANK_PROG_EM` | 14 | 0 |  |
| `EMCOL_BANK_EROSION` | 14 | 0 |  |

### `nEnemy::EM_ADJUST_PARAM`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_ADJUST_EROSION_FRAME` | 0 | 1 | `cpErosionEnemySmall::setup` |
| `EM_ADJUST_EROSION_MASK_RATE_1` | 1 | 0 |  |
| `EM_ADJUST_EROSION_MASK_RATE_2` | 2 | 0 |  |
| `EM_ADJUST_EROSION_MASK_RATE_3` | 3 | 0 |  |
| `EM_ADJUST_EROSION_MASK_RATE_4` | 4 | 0 |  |
| `EM_ADJUST_EROSION_SMALL_SCLAE` | 5 | 0 |  |
| `EM_ADJUST_EROSION_YOJI_ADD_EVA` | 6 | 0 |  |
| `EM_ADJUST_EROSION_YOJI_SUB_EVA` | 7 | 0 |  |
| `EM_ADJUST_EROSION_LIFESPAN_MAN_EATER` | 8 | 0 |  |
| `EM_ADJUST_SHRINK_RAGE_SLOWRATE` | 9 | 0 |  |
| `EM_ADJUST_SHRINK_RAGE_SLOWTIME` | 10 | 0 |  |
| `EM_ADJUST_SHRINK_RAGE_INTERFRAME` | 11 | 0 |  |
| `EM_ADJUST_GORE_YOROYORO_VALUE` | 12 | 0 |  |
| `EM_ADJUST_GORE_YOROYORO_RECOVER_SPEED` | 13 | 0 |  |
| `EM_ADJUST_SUPER_EROSION_COREPOINT_ADJ` | 14 | 0 |  |
| `EM_ADJUST_SUPER_EROSION_TENTACLE_MIN_TIME` | 15 | 0 |  |
| `EM_ADJUST_GORE_YOROYORO_CORE_POINT_ADJ` | 16 | 0 |  |
| `EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST` | 17 | 1 | `uEnemy::getJob05ProvokeExtendDist` |
| `EM_ADJUST_SPIRIT_DRAGON_ATTACK_OM_SHAKE_BASE_ATTACK` | 18 | 0 |  |
| `EM_ADJUST_NUM` | 19 | 0 |  |

### `nEnemy::EM_CLASS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_CLASS_2LEG` | 0 | 0 |  |
| `EM_CLASS_2LEGL` | 1 | 0 |  |
| `EM_CLASS_2LEG_FLYS` | 2 | 0 |  |
| `EM_CLASS_2LEG_FLYL` | 3 | 0 |  |
| `EM_CLASS_4LEG` | 4 | 0 |  |
| `EM_CLASS_4LEGL` | 5 | 0 |  |
| `EM_CLASS_4LEG_FLYL` | 6 | 0 |  |
| `EM_CLASS_FLOAT` | 7 | 0 |  |
| `EM_CLASS_PEACE` | 8 | 0 |  |
| `EM_CLASS_WEAK` | 9 | 0 |  |
| `EM_CLASS_HUMAN` | 10 | 0 |  |
| `EM_CLASS_OM` | 11 | 0 |  |
| `EM_CLASS_WEAK_AGGRESSIVE` | 12 | 0 |  |
| `EM_CLASS_TYPE_NUM` | 13 | 0 |  |

### `nEnemy::EM_COMMON_ATTACK_MOTION`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOT_ATK_NEAR_00` | 256 | 0 |  |
| `MOT_ATK_NEAR_01` | 257 | 0 |  |
| `MOT_ATK_NEAR_02` | 258 | 0 |  |
| `MOT_ATK_NEAR_03` | 259 | 0 |  |
| `MOT_ATK_NEAR_04` | 260 | 0 |  |
| `MOT_ATK_NEAR_05` | 261 | 0 |  |
| `MOT_ATK_NEAR_06` | 262 | 0 |  |
| `MOT_ATK_NEAR_07` | 263 | 0 |  |
| `MOT_ATK_TURN_R90` | 266 | 0 |  |
| `MOT_ATK_TURN_L90` | 267 | 0 |  |
| `MOT_ATK_TURN_R180` | 268 | 0 |  |
| `MOT_ATK_TURN_L180` | 269 | 0 |  |
| `MOT_ATK_BEHIND` | 271 | 0 |  |
| `MOT_ATK_MIDDLE_00` | 276 | 0 |  |
| `MOT_ATK_MIDDLE_01` | 277 | 0 |  |
| `MOT_ATK_JUMP_START` | 286 | 0 |  |
| `MOT_ATK_JUMP_LOOP` | 287 | 0 |  |
| `MOT_ATK_JUMP_END` | 288 | 0 |  |
| `MOT_ATK_JUMP2_START` | 289 | 0 |  |
| `MOT_ATK_JUMP2_LOOP` | 290 | 0 |  |
| `MOT_ATK_JUMP2_END` | 291 | 0 |  |
| `MOT_ATK_JUMP3_START` | 292 | 0 |  |
| `MOT_ATK_JUMP3_LOOP` | 293 | 0 |  |
| `MOT_ATK_JUMP3_END` | 294 | 0 |  |
| `MOT_ATK_DASH_START` | 296 | 0 |  |
| `MOT_ATK_DASH_LOOP` | 297 | 0 |  |
| `MOT_ATK_DASH_END` | 298 | 0 |  |
| `MOT_ATK_DASH_FINISH` | 299 | 0 |  |
| `MOT_ATK_SPELL_START` | 306 | 0 |  |
| `MOT_ATK_SPELL_SHOOT` | 307 | 0 |  |
| `MOT_ATK_SPELL_SET` | 376 | 0 |  |
| `MOT_ATK_SPELL2_START` | 308 | 0 |  |
| `MOT_ATK_SPELL2_SHOOT` | 309 | 0 |  |
| `MOT_ATK_SPELL2_SET` | 377 | 0 |  |
| `MOT_ATK_SPELL3_START` | 310 | 0 |  |
| `MOT_ATK_SPELL3_SHOOT` | 311 | 0 |  |
| `MOT_ATK_SPELL3_SET` | 378 | 0 |  |
| `MOT_ATK_SPELL4_START` | 379 | 0 |  |
| `MOT_ATK_SPELL4_SHOOT` | 380 | 0 |  |
| `MOT_ATK_SPELL4_SET` | 381 | 0 |  |
| `MOT_ATK_SPELL5_START` | 382 | 0 |  |
| `MOT_ATK_SPELL5_SHOOT` | 383 | 0 |  |
| `MOT_ATK_SPELL5_SET` | 384 | 0 |  |
| `MOT_ATK_SUMMON_START` | 386 | 0 |  |
| `MOT_ATK_SUMMON_MAIN` | 387 | 0 |  |
| `MOT_ATK_SUMMON_SET` | 388 | 0 |  |
| `MOT_ATK_SHELL_00` | 316 | 0 |  |
| `MOT_ATK_SHELL_01` | 317 | 0 |  |
| `MOT_ATK_SHELL_02` | 318 | 0 |  |
| `MOT_ATK_SHELL_03` | 319 | 0 |  |
| `MOT_ATK_SHELL_04` | 320 | 0 |  |
| `MOT_ATK_SHELL_05` | 321 | 0 |  |
| `MOT_ATK_BREATH_WAIT` | 326 | 0 |  |
| `MOT_ATK_BREATH` | 326 | 0 |  |
| `MOT_ATK_BREATH_00` | 326 | 0 |  |
| `MOT_ATK_BREATH_01` | 327 | 0 |  |
| `MOT_ATK_BREATH_02` | 328 | 0 |  |
| `MOT_ATK_BREATH_03` | 329 | 0 |  |
| `MOT_ATK_BREATH_04` | 330 | 0 |  |
| `MOT_ATK_BREATH_05` | 331 | 0 |  |
| `MOT_ATK_SHAKE_OFF_00` | 356 | 0 |  |
| `MOT_ATK_SHAKE_OFF_01` | 357 | 0 |  |
| `MOT_ATK_RESET_00` | 366 | 0 |  |
| `MOT_ATK_RESET_01` | 367 | 0 |  |
| `MOT_ATK_RESET_01_END` | 368 | 0 |  |
| `MOT_HOLD_STANCE` | 276 | 0 |  |
| `MOT_HOLD_BEGIN` | 276 | 0 |  |
| `MOT_HOLD_WAIT` | 278 | 0 |  |
| `MOT_HOLD_SUCCESS` | 279 | 0 |  |
| `MOT_HOLD_FAILED` | 277 | 0 |  |
| `MOT_HOLD_LOOP` | 281 | 0 |  |
| `MOT_HOLD_END` | 280 | 0 |  |
| `MOT_HOLD_ATTACK_SLAM` | 278 | 0 |  |
| `MOT_CATCH_START` | 336 | 0 |  |
| `MOT_CATCH_WAIT` | 337 | 0 |  |
| `MOT_CATCH_FAILED` | 338 | 0 |  |
| `MOT_CATCH_SUCCESS` | 346 | 0 |  |
| `MOT_CATCH_LOOP` | 347 | 0 |  |
| `MOT_CATCH_ATTACK` | 348 | 0 |  |
| `MOT_CATCH_RELEASE` | 349 | 0 |  |
| `MOT_CATCH_CANCEL` | 350 | 0 |  |
| `MOT_AIR_ATK_NEAR` | 768 | 0 |  |
| `MOT_AIR_ATK_MIDDLE_START` | 778 | 0 |  |
| `MOT_AIR_ATK_MIDDLE_END` | 779 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_START` | 788 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_LOOP` | 789 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_END` | 790 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_START2` | 791 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_LOOP2` | 792 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_END2` | 793 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_START3` | 888 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_LOOP3` | 889 | 0 |  |
| `MOT_AIR_JUMP_ATK_MIDDLE_END3` | 890 | 0 |  |
| `MOT_AIR_ATK_SHAKE_OFF` | 798 | 0 |  |
| `MOT_AIR_ATK_RESET` | 808 | 0 |  |
| `MOT_AIR_ATK_SHELL_00` | 818 | 0 |  |
| `MOT_AIR_ATK_SHELL_01` | 819 | 0 |  |
| `MOT_AIR_ATK_SHELL_02` | 820 | 0 |  |
| `MOT_AIR_ATK_SHELL_03` | 821 | 0 |  |
| `MOT_AIR_ATK_SHELL_04` | 822 | 0 |  |
| `MOT_AIR_ATK_SHELL_05` | 823 | 0 |  |
| `MOT_AIR_ATK_BREATH` | 828 | 0 |  |
| `MOT_AIR_ATK_BREATH2` | 829 | 0 |  |
| `MOT_AIR_CATCH_START` | 838 | 0 |  |
| `MOT_AIR_CATCH_WAIT` | 839 | 0 |  |
| `MOT_AIR_CATCH_FAILED` | 840 | 0 |  |
| `MOT_AIR_CATCH_SUCCESS` | 848 | 0 |  |
| `MOT_AIR_CATCH_LOOP` | 849 | 0 |  |
| `MOT_AIR_CATCH_RELEASE` | 851 | 0 |  |
| `MOT_AIR_CATCH_CANCEL` | 852 | 0 |  |
| `MOT_AIR_CATCH_ATTACK` | 850 | 0 |  |
| `MOT_AIR_ATK_SPELL_START` | 858 | 0 |  |
| `MOT_AIR_ATK_SPELL_SHOOT` | 859 | 0 |  |
| `MOT_AIR_ATK_SPELL_SET` | 864 | 0 |  |
| `MOT_AIR_ATK_SPELL2_START` | 860 | 0 |  |
| `MOT_AIR_ATK_SPELL2_SHOOT` | 861 | 0 |  |
| `MOT_AIR_ATK_SPELL2_SET` | 865 | 0 |  |
| `MOT_AIR_ATK_SPELL3_START` | 862 | 0 |  |
| `MOT_AIR_ATK_SPELL3_SHOOT` | 863 | 0 |  |
| `MOT_AIR_ATK_SPELL3_SET` | 866 | 0 |  |
| `MOT_AIR_ATK_SPELL4_START` | 867 | 0 |  |
| `MOT_AIR_ATK_SPELL4_SHOOT` | 868 | 0 |  |
| `MOT_AIR_ATK_SPELL4_SET` | 869 | 0 |  |
| `MOT_AIR_ATK_SPELL5_START` | 870 | 0 |  |
| `MOT_AIR_ATK_SPELL5_SHOOT` | 871 | 0 |  |
| `MOT_AIR_ATK_SPELL5_SET` | 872 | 0 |  |
| `MOT_AIR_ATK_SUMMON_START` | 878 | 0 |  |
| `MOT_AIR_ATK_SUMMON_MAIN` | 879 | 0 |  |
| `MOT_AIR_ATK_SUMMON_SET` | 880 | 0 |  |
| `MOT_AIR_ATK_AVOID_R` | 769 | 0 |  |
| `MOT_AIR_ATK_AVOID_L` | 770 | 0 |  |
| `MOT_EX_ATK_VERIATION_00` | 1024 | 0 |  |
| `MOT_EX_ATK_VERIATION_01` | 1025 | 0 |  |
| `MOT_EX_ATK_VERIATION_02` | 1026 | 0 |  |
| `MOT_EX_ATK_VERIATION_03` | 1027 | 0 |  |
| `MOT_EX_ATK_VERIATION_04` | 1028 | 0 |  |
| `MOT_EX_ATK_VERIATION_05` | 1029 | 0 |  |
| `MOT_EX_ATK_VERIATION_06` | 1030 | 0 |  |
| `MOT_EX_ATK_VERIATION_07` | 1031 | 0 |  |
| `MOT_EX_ATK_VERIATION_08` | 1032 | 0 |  |
| `MOT_EX_ATK_VERIATION_09` | 1033 | 0 |  |
| `MOT_EX_ATK_VERIATION_10` | 1034 | 0 |  |
| `MOT_EX_ATK_VERIATION_11` | 1035 | 0 |  |
| `MOT_EX_ATK_VERIATION_12` | 1036 | 0 |  |
| `MOT_EX_ATK_VERIATION_13` | 1037 | 0 |  |
| `MOT_EX_ATK_VERIATION_14` | 1038 | 0 |  |
| `MOT_EX_ATK_VERIATION_15` | 1039 | 0 |  |
| `MOT_EX_ATK_VERIATION_16` | 1040 | 0 |  |
| `MOT_EX_ATK_VERIATION_17` | 1041 | 0 |  |
| `MOT_EX_ATK_VERIATION_18` | 1042 | 0 |  |
| `MOT_EX_ATK_VERIATION_19` | 1043 | 0 |  |
| `MOT_EX_ATK_VERIATION_20` | 1044 | 0 |  |
| `MOT_EX_ATK_VERIATION_21` | 1045 | 0 |  |
| `MOT_EX_ATK_VERIATION_22` | 1046 | 0 |  |
| `MOT_EX_ATK_VERIATION_23` | 1047 | 0 |  |
| `MOT_EX_ATK_VERIATION_24` | 1048 | 0 |  |
| `MOT_EX_ATK_VERIATION_25` | 1049 | 0 |  |
| `MOT_EX_ATK_VERIATION_26` | 1050 | 0 |  |
| `MOT_EX_ATK_VERIATION_27` | 1051 | 0 |  |
| `MOT_EX_ATK_VERIATION_28` | 1052 | 0 |  |
| `MOT_EX_ATK_VERIATION_29` | 1053 | 0 |  |
| `MOT_EX_ATK_VERIATION_30` | 1054 | 0 |  |
| `MOT_ATK_RAPID_SPELL_START` | 406 | 0 |  |
| `MOT_ATK_RAPID_SPELL_SHOOT` | 407 | 0 |  |
| `MOT_ATK_RAPID_SPELL_SET` | 408 | 0 |  |
| `MOT_ATK_RAPID_SPELL_END` | 409 | 0 |  |
| `MOT_ATK_RAPID_SPELL2_START` | 410 | 0 |  |
| `MOT_ATK_RAPID_SPELL2_SHOOT` | 411 | 0 |  |
| `MOT_ATK_RAPID_SPELL2_SET` | 412 | 0 |  |
| `MOT_ATK_RAPID_SPELL2_END` | 413 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_START` | 414 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SHOOT_0` | 415 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SET_0` | 416 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SHOOT_1` | 417 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SET_1` | 418 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_END` | 419 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SHOOT_2` | 420 | 0 |  |
| `MOT_ATK_RAPID_SPELL3_SET_2` | 421 | 0 |  |
| `MOT_ATK_CHARGE_START` | 396 | 0 |  |
| `MOT_ATK_CHARGE_LOOP` | 397 | 0 |  |
| `MOT_ATK_CHARGE_END` | 398 | 0 |  |
| `MOT_ATK_CHARGE2_START` | 399 | 0 |  |
| `MOT_ATK_CHARGE2_LOOP` | 400 | 0 |  |
| `MOT_ATK_CHARGE2_END` | 401 | 0 |  |
| `MOT_AIR_ATK_NEAR_02` | 770 | 0 |  |
| `MOT_AIR_ATK_NEAR_03` | 771 | 0 |  |
| `MOT_AIR_ATK_NEAR_04` | 772 | 0 |  |
| `MOT_AIR_ATK_NEAR_05` | 773 | 0 |  |
| `MOT_AIR_ATK_NEAR_06` | 774 | 0 |  |
| `MOT_AIR_ATK_MIDDLE2_START` | 780 | 0 |  |
| `MOT_AIR_ATK_MIDDLE2_END` | 781 | 0 |  |
| `MOT_AIR_ATK_MIDDLE3_START` | 782 | 0 |  |
| `MOT_AIR_ATK_MIDDLE3_END` | 783 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL_START` | 888 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL_SHOOT` | 889 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL_SET` | 890 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL_END` | 891 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL2_START` | 892 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL2_SHOOT` | 893 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL2_SET` | 894 | 0 |  |
| `MOT_AIR_ATK_RAPID_SPELL2_END` | 895 | 0 |  |
| `MOT_CATCH_START_STRETCH_7M` | 416 | 0 |  |
| `MOT_CATCH_WAIT_STRETCH_7M` | 417 | 0 |  |
| `MOT_CATCH_FAILED_STRETCH_7M` | 418 | 0 |  |
| `MOT_CATCH_SUCCESS_STRETCH_7M` | 419 | 0 |  |
| `MOT_CATCH_START_STRETCH_15M` | 420 | 0 |  |
| `MOT_CATCH_WAIT_STRETCH_15M` | 421 | 0 |  |
| `MOT_CATCH_FAILED_STRETCH_15M` | 422 | 0 |  |
| `MOT_CATCH_SUCCESS_STRETCH_15M` | 423 | 0 |  |

### `nEnemy::EM_COMMON_DAMAGE_MOTION`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOT_DAMAGE_SHRINK_F` | 512 | 0 |  |
| `MOT_DAMAGE_SHRINK_B` | 514 | 0 |  |
| `MOT_DAMAGE_SHRINK_R` | 513 | 0 |  |
| `MOT_DAMAGE_SHRINK_L` | 515 | 0 |  |
| `MOT_DAMAGE_SHRINK_L_F` | 516 | 0 |  |
| `MOT_DAMAGE_SHRINK_L_B` | 519 | 0 |  |
| `MOT_DAMAGE_SWAYED` | 520 | 0 |  |
| `MOT_DAMAGE_SWAYED_END` | 521 | 0 |  |
| `MOT_DAMAGE_BLOW_F` | 528 | 0 |  |
| `MOT_DAMAGE_BLOW_B` | 529 | 0 |  |
| `MOT_DAMAGE_BLOW_R` | 545 | 0 |  |
| `MOT_DAMAGE_BLOW_L` | 546 | 0 |  |
| `MOT_DAMAGE_SLAM` | 532 | 0 |  |
| `MOT_DAMAGE_LAUNCH` | 536 | 0 |  |
| `MOT_DAMAGE_BLOW_AIR_F` | 530 | 0 |  |
| `MOT_DAMAGE_LANDING_DOWN_U` | 547 | 0 |  |
| `MOT_DAMAGE_LANDING_DOWN_A` | 549 | 0 |  |
| `MOT_DAMAGE_LANDING_DOWN_R` | 548 | 0 |  |
| `MOT_DAMAGE_LANDING_DOWN_L` | 550 | 0 |  |
| `MOT_DAMAGE_FALL_LOOP` | 579 | 0 |  |
| `MOT_DAMAGE_FALL_LANDING` | 580 | 0 |  |
| `MOT_DAMAGE_TO_DOWN_U` | 537 | 0 |  |
| `MOT_DAMAGE_TO_DOWN_A` | 538 | 0 |  |
| `MOT_DAMAGE_TO_DOWN_R` | 539 | 0 |  |
| `MOT_DAMAGE_TO_DOWN_L` | 540 | 0 |  |
| `MOT_DAMAGE_LOOP_DOWN_U` | 551 | 0 |  |
| `MOT_DAMAGE_LOOP_DOWN_A` | 553 | 0 |  |
| `MOT_DAMAGE_LOOP_DOWN_R` | 552 | 0 |  |
| `MOT_DAMAGE_LOOP_DOWN_L` | 554 | 0 |  |
| `MOT_DAMAGE_DOWN_U` | 555 | 0 |  |
| `MOT_DAMAGE_DOWN_A` | 557 | 0 |  |
| `MOT_DAMAGE_DOWN_R` | 556 | 0 |  |
| `MOT_DAMAGE_DOWN_L` | 558 | 0 |  |
| `MOT_DAMAGE_GET_UP_U` | 563 | 0 |  |
| `MOT_DAMAGE_GET_UP_A` | 566 | 0 |  |
| `MOT_DAMAGE_GET_UP_R` | 565 | 0 |  |
| `MOT_DAMAGE_GET_UP_L` | 568 | 0 |  |
| `MOT_DIE_COLLAPSE` | 569 | 0 |  |
| `MOT_DIE_DOWN_D` | 574 | 0 |  |
| `MOT_DIE_DOWN_U` | 577 | 0 |  |
| `MOT_DIE_DOWN_R` | 575 | 0 |  |
| `MOT_DIE_DOWN_L` | 576 | 0 |  |
| `MOT_DIE_SELF` | 572 | 0 |  |
| `MOT_CLUTCHED` | 512 | 0 |  |
| `MOT_BEAR_DOWN_LOOP` | 595 | 0 |  |
| `MOT_STUN_START` | 662 | 0 |  |
| `MOT_STUN_END` | 663 | 0 |  |
| `MOT_SLEEP_START` | 610 | 0 |  |
| `MOT_SLEEP_LOOP` | 611 | 0 |  |
| `MOT_SLEEP_GETUP` | 612 | 0 |  |
| `MOT_BIND_GROUND` | 591 | 0 |  |
| `MOT_BIND_UNGROUND` | 592 | 0 |  |
| `MOT_WIND_PRESSURE` | 587 | 0 |  |
| `MOT_QUAKE` | 584 | 0 |  |
| `MOT_UPHEAVAL_START` | 642 | 0 |  |
| `MOT_UPHEAVAL_WAIT` | 643 | 0 |  |
| `MOT_UPHEAVAL_RAGE` | 644 | 0 |  |
| `MOT_UPHEAVAL_ESCAPE` | 645 | 0 |  |
| `MOT_UPHEAVAL_ESCAPE_LANDING` | 647 | 0 |  |
| `MOT_UPHEAVAL_PUT` | 646 | 0 |  |
| `MOT_UPHEAVAL_PUT_LANDING` | 649 | 0 |  |
| `MOT_UPHEAVAL_THROW` | 647 | 0 |  |
| `MOT_UPHEAVAL_DROP` | 650 | 0 |  |
| `MOT_BEAR_DOWN_START` | 652 | 0 |  |
| `MOT_BEAR_DOWN_WAIT` | 653 | 0 |  |
| `MOT_BEAR_DOWN_RAGE` | 654 | 0 |  |
| `MOT_BEAR_DOWN_DAMAGE` | 655 | 0 |  |
| `MOT_BEAR_DOWN_RELEASE` | 656 | 0 |  |
| `MOT_BEAR_DOWN_ESCAPE` | 657 | 0 |  |
| `MOT_BEAR_DOWN_KICK_SHRINK` | 658 | 0 |  |
| `MOT_BEAR_DOWN_KICK_BLOW` | 659 | 0 |  |
| `MOT_DAMAGE_AIR_SHRINK_S` | 522 | 0 |  |
| `MOT_DAMAGE_AIR_SHRINK_L` | 523 | 0 |  |
| `MOT_DAMAGE_CRASH` | 541 | 0 |  |
| `MOT_DAMAGE_CRASH_LANDING` | 542 | 0 |  |
| `MOT_DAMAGE_CRASH_DOWN` | 543 | 0 |  |
| `MOT_DAMAGE_CRASH_GETUP` | 544 | 0 |  |
| `MOT_GUARD_START` | 632 | 0 |  |
| `MOT_GUARD_LOOP` | 637 | 0 |  |
| `MOT_GUARD_END` | 633 | 0 |  |
| `MOT_GUARD_KNOCKBACK` | 634 | 0 |  |
| `MOT_GUARD_BREAK` | 635 | 0 |  |
| `MOT_GUARD_COUNTER` | 636 | 0 |  |

### `nEnemy::EM_COMMON_NORMAL_MOTION`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOT_NORMAL_WAIT` | 0 | 0 |  |
| `MOT_NORMAL_WAIT_VAL1` | 1 | 0 |  |
| `MOT_NORMAL_WAIT_VAL2` | 2 | 0 |  |
| `MOT_APPEAR_SUMMON_LOOP` | 5 | 0 |  |
| `MOT_APPEAR_SUMMON` | 6 | 0 |  |
| `MOT_NORMAL_WALK_START` | 11 | 0 |  |
| `MOT_NORMAL_WALK_LOOP` | 12 | 0 |  |
| `MOT_NORMAL_WALK_END` | 13 | 0 |  |
| `MOT_NORMAL_TURN90_R` | 15 | 0 |  |
| `MOT_NORMAL_TURN90_L` | 16 | 0 |  |
| `MOT_NORMAL_TO_BATTLE` | 19 | 0 |  |
| `MOT_NORMAL_TO_BATTLE_VAL1` | 20 | 0 |  |
| `MOT_BATTLE_TO_NORMAL` | 22 | 0 |  |
| `MOT_NORMAL_DRAWN_SWORD` | 23 | 0 |  |
| `MOT_ENSHEATHE_SWORD` | 24 | 0 |  |
| `MOT_APPEAR_TYPE_A_LOOP` | 150 | 0 |  |
| `MOT_APPEAR_TYPE_A_LOOP_VAL1` | 151 | 0 |  |
| `MOT_APPEAR_TYPE_A_LOOP_VAL2` | 152 | 0 |  |
| `MOT_APPEAR_TYPE_A_LOOP_VAL3` | 153 | 0 |  |
| `MOT_APPEAR_TYPE_A_END` | 154 | 0 |  |
| `MOT_APPEAR_TYPE_B_LOOP` | 155 | 0 |  |
| `MOT_APPEAR_TYPE_B_LOOP_VAL1` | 156 | 0 |  |
| `MOT_APPEAR_TYPE_B_LOOP_VAL2` | 157 | 0 |  |
| `MOT_APPEAR_TYPE_B_LOOP_VAL3` | 158 | 0 |  |
| `MOT_APPEAR_TYPE_B_END` | 159 | 0 |  |
| `MOT_APPEAR_TYPE_C_LOOP` | 160 | 0 |  |
| `MOT_APPEAR_TYPE_C_LOOP_VAL1` | 161 | 0 |  |
| `MOT_APPEAR_TYPE_C_LOOP_VAL2` | 162 | 0 |  |
| `MOT_APPEAR_TYPE_C_LOOP_VAL3` | 163 | 0 |  |
| `MOT_APPEAR_TYPE_C_END` | 164 | 0 |  |
| `MOT_APPEAR_TYPE_D_LOOP` | 165 | 0 |  |
| `MOT_APPEAR_TYPE_D_LOOP_VAL1` | 166 | 0 |  |
| `MOT_APPEAR_TYPE_D_LOOP_VAL2` | 167 | 0 |  |
| `MOT_APPEAR_TYPE_D_LOOP_VAL3` | 168 | 0 |  |
| `MOT_APPEAR_TYPE_D_END` | 169 | 0 |  |
| `MOT_APPEAR_TYPE_E_LOOP` | 170 | 0 |  |
| `MOT_APPEAR_TYPE_E_LOOP_VAL1` | 171 | 0 |  |
| `MOT_APPEAR_TYPE_E_LOOP_VAL2` | 172 | 0 |  |
| `MOT_APPEAR_TYPE_E_LOOP_VAL3` | 173 | 0 |  |
| `MOT_APPEAR_TYPE_E_END` | 174 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE` | 25 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE_VAL1` | 26 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE_VAL2` | 27 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE_VAL3` | 28 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE_VAL4` | 29 | 0 |  |
| `MOT_NORMAL_WAIT_BATTLE_VAL5` | 30 | 0 |  |
| `MOT_NORMAL_WALK_BATTLE_START` | 36 | 0 |  |
| `MOT_NORMAL_WALK_BATTLE_LOOP` | 37 | 0 |  |
| `MOT_NORMAL_WALK_BATTLE_END` | 38 | 0 |  |
| `MOT_NORMAL_RUN_START` | 39 | 0 |  |
| `MOT_NORMAL_RUN_LOOP` | 40 | 0 |  |
| `MOT_NORMAL_RUN_END` | 41 | 0 |  |
| `MOT_NORMAL_DASH_START` | 42 | 0 |  |
| `MOT_NORMAL_DASH_LOOP` | 43 | 0 |  |
| `MOT_NORMAL_DASH_END` | 44 | 0 |  |
| `MOT_NORMAL_BATTLE_TURN90_R` | 48 | 0 |  |
| `MOT_NORMAL_BATTLE_TURN90_L` | 49 | 0 |  |
| `MOT_NORMAL_BATTLE_TURN180_R` | 50 | 0 |  |
| `MOT_NORMAL_BATTLE_TURN180_L` | 51 | 0 |  |
| `MOT_NORMAL_FALL` | 69 | 0 |  |
| `MOT_NORMAL_FALL_LANDING` | 70 | 0 |  |
| `MOT_NORMAL_JUMP_START` | 52 | 0 |  |
| `MOT_NORMAL_JUMP_LOOP` | 53 | 0 |  |
| `MOT_NORMAL_JUMP_END` | 54 | 0 |  |
| `MOT_AROUND_START_R` | 100 | 0 |  |
| `MOT_AROUND_LOOP_R` | 101 | 0 |  |
| `MOT_AROUND_END_R` | 102 | 0 |  |
| `MOT_AROUND_START_L` | 103 | 0 |  |
| `MOT_AROUND_LOOP_L` | 104 | 0 |  |
| `MOT_AROUND_END_L` | 105 | 0 |  |
| `MOT_NORMAL_BACK_START` | 106 | 0 |  |
| `MOT_NORMAL_BACK_LOOP` | 107 | 0 |  |
| `MOT_NORMAL_BACK_END` | 108 | 0 |  |
| `MOT_BACK_STEP` | 109 | 0 |  |
| `MOT_ANGRY_START` | 35 | 0 |  |
| `MOT_NORMAL_TAKEOFF` | 71 | 0 |  |
| `MOT_NORMAL_LANDING` | 73 | 0 |  |
| `MOT_NORMAL_HOVERING_WAIT` | 74 | 0 |  |
| `MOT_NORMAL_HOVERING_RISE` | 75 | 0 |  |
| `MOT_NORMAL_HOVERING_DOWN` | 72 | 0 |  |
| `MOT_NORMAL_HOVERING_TURN_R` | 78 | 0 |  |
| `MOT_NORMAL_HOVERING_TURN_L` | 79 | 0 |  |
| `MOT_HOVER_FORWARD_START` | 85 | 0 |  |
| `MOT_HOVER_FORWARD_LOOP` | 86 | 0 |  |
| `MOT_HOVER_FORWARD_END` | 87 | 0 |  |
| `MOT_HOVER_BACKWARD_START` | 88 | 0 |  |
| `MOT_HOVER_BACKWARD_LOOP` | 89 | 0 |  |
| `MOT_HOVER_BACKWARD_END` | 90 | 0 |  |
| `MOT_HOVER_RIGHT_START` | 91 | 0 |  |
| `MOT_HOVER_RIGHT_LOOP` | 92 | 0 |  |
| `MOT_HOVER_RIGHT_END` | 93 | 0 |  |
| `MOT_HOVER_LEFT_START` | 94 | 0 |  |
| `MOT_HOVER_LEFT_LOOP` | 95 | 0 |  |
| `MOT_HOVER_LEFT_END` | 96 | 0 |  |
| `MOT_HOVER_AVOID_R` | 97 | 0 |  |
| `MOT_HOVER_AVOID_L` | 98 | 0 |  |
| `MOT_NORMAL_FLY` | 81 | 0 |  |
| `MOT_NORMAL_FLY_TURN_R` | 82 | 0 |  |
| `MOT_NORMAL_FLY_TURN_L` | 83 | 0 |  |
| `MOT_NORMAL_FLAP` | 84 | 0 |  |
| `MOT_NORMAL_FLAP_TURN_R` | 85 | 0 |  |
| `MOT_NORMAL_FLAP_TURN_L` | 86 | 0 |  |
| `MOT_NORMAL_HOVER_TO_FLY` | 80 | 0 |  |
| `MOT_NORMAL_FLY_TO_HOVER` | 87 | 0 |  |
| `MOT_AVOID_RIGHT` | 110 | 0 |  |
| `MOT_AVOID_LEFT` | 111 | 0 |  |
| `MOT_HOVER_AVOID_BACK` | 99 | 0 |  |
| `MOT_REGENERATE_START` | 112 | 0 |  |
| `MOT_REGENERATE_SET` | 113 | 0 |  |
| `MOT_HOVER_REGENERATE_START` | 183 | 0 |  |
| `MOT_HOVER_REGENERATE_SET` | 184 | 0 |  |
| `MOT_EROSION_REGENERATE_ALL` | 112 | 0 |  |
| `MOT_EROSION_REGENERATE_ALL_AIR` | 183 | 0 |  |
| `MOT_EROSION_REGENERATE_INIT` | 112 | 0 |  |
| `MOT_EROSION_REGENERATE_INIT_AIR` | 183 | 0 |  |
| `MOT_EROSION_REGENERATE_PRIORITY` | 112 | 0 |  |
| `MOT_EROSION_REGENERATE_PRIORITY_AIR` | 183 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_ALL` | 113 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_ALL_AIR` | 184 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_INIT` | 113 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_INIT_AIR` | 184 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_PRIORITY` | 113 | 0 |  |
| `MOT_EROSION_REGENERATE_SET_PRIORITY_AIR` | 184 | 0 |  |
| `MOT_HOVER_DIZZILY_START` | 180 | 0 |  |
| `MOT_HOVER_DIZZILY_LOOP` | 181 | 0 |  |
| `MOT_HOVER_DIZZILY_END` | 182 | 0 |  |
| `MOT_NORMAL_WARP_START` | 115 | 0 |  |
| `MOT_NORMAL_WARP_END` | 116 | 0 |  |

### `nEnemy::EM_FLAG`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_FLAG_NONE` | 0 | 0 |  |
| `EM_FLAG_EROSION` | 1 | 0 |  |
| `EM_FLAG_EROSION_SMALL` | 2 | 0 |  |
| `EM_FLAG_EROSION_SUPER` | 4 | 0 |  |
| `EM_FLAG_EROSION_SUPER_SMALL` | 8 | 0 |  |
| `EM_FLAG_USE_KEYFRAME_BLEND` | 16 | 0 |  |
| `EM_FLAG_USE_ENCHANT_ADV` | 32 | 0 |  |
| `EM_FLAG_EST_EX` | 64 | 0 |  |
| `EM_FLAG_USE_FLIGHT` | 128 | 0 |  |
| `EM_FLAG_NOT_COMMUNICATE` | 256 | 0 |  |
| `EM_FLAG_EROSION_INIT_ZERO` | 512 | 0 |  |
| `EM_FLAG_EYELIDS_MONTAGE` | 1024 | 0 |  |

### `nEnemy::EM_GUARD_REACTION_CHECK_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_GUARD_REACTION_NON` | 0 | 0 |  |
| `EM_GUARD_REACTION_CHECK` | 1 | 0 |  |

### `nEnemy::EM_HANG_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `HANG_TYPE_NONE` | 0 | 0 |  |
| `HANG_TYPE_CLIMBED` | 1 | 0 |  |

### `nEnemy::EM_MOT_BANK_NO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_MOT_BANK_NORMAL` | 0 | 0 |  |
| `EM_MOT_BANK_ATTACK` | 1 | 0 |  |
| `EM_MOT_BANK_DAMAGE` | 2 | 0 |  |
| `EM_MOT_BANK_ATTACK1` | 3 | 0 |  |
| `EM_MOT_BANK_EXTRA` | 4 | 0 |  |
| `EM_MOT_BANK_NPC` | 5 | 0 |  |
| `EM_MOT_BANK_WEP_NORMAL` | 8 | 0 |  |
| `EM_MOT_BANK_WEP_ATTACK` | 9 | 0 |  |
| `EM_MOT_BANK_WEP_DAMAGE` | 10 | 0 |  |
| `EM_MOT_BANK_WEP_EXTRA` | 11 | 0 |  |
| `EM_MOT_BANK_NORMAL2` | 12 | 0 |  |
| `EM_MOT_BANK_ATTACK2` | 13 | 0 |  |
| `EM_MOT_BANK_DAMAGE2` | 14 | 0 |  |
| `EM_MOT_BANK_EXTRA2` | 15 | 0 |  |

### `nEnemy::EM_REACT_NO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_REACT_ERROR` | 0 | 0 |  |
| `EM_REACT_NONE` | 1 | 0 |  |
| `EM_REACT_ALL` | 2 | 0 |  |

### `nEnemy::EM_STATUS_ADJ_INDEX`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_RAGE_ADJ` | 0 | 0 |  |

### `nEnemy::EM_THINK_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_THINK_MODE_NORMAL` | 0 | 0 |  |
| `EM_THINK_MODE_BATTLE` | 1 | 0 |  |
| `EM_THINK_MODE_MAX` | 2 | 0 |  |

### `nEnemy::ENEMY_BLOOD_STAIN_LV`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENEMY_BLOOD_STAIN_LV_0` | 0 | 0 |  |
| `ENEMY_BLOOD_STAIN_LV_1` | 1 | 0 |  |
| `ENEMY_BLOOD_STAIN_LV_2` | 2 | 0 |  |
| `ENEMY_BLOOD_STAIN_LV_3` | 3 | 0 |  |
| `ENEMY_BLOOD_STAIN_LV_NUM` | 4 | 0 |  |

### `nEnemy::ENEMY_BLOOD_STAIN_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENEMY_BLOOD_STAIN_TYPE_HP` | 0 | 0 |  |
| `ENEMY_BLOOD_STAIN_TYPE_REGION` | 1 | 0 |  |
| `ENEMY_BLOOD_STAIN_TYPE_NONE` | 2 | 0 |  |
| `ENEMY_BLOOD_STAIN_TYPE_NUM` | 3 | 0 |  |

### `nEnemy::ENEMY_BODY_SIZE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SIZE_SMALL` | 0 | 0 |  |
| `SIZE_NORMAL` | 1 | 0 |  |
| `SIZE_LARGE` | 2 | 0 |  |
| `SIZE_VERY_LARGE` | 3 | 0 |  |
| `SIZE_NUM` | 4 | 0 |  |
| `SIZE_UNKOWN` | 5 | 0 |  |

### `nEnemy::ENEMY_CATEGORY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_CATEGORY_INVALID` | 0 | 0 |  |
| `EM_CATEGORY_INIT` | 1 | 0 |  |
| `EM_CATEGORY_DEMI_HUMAN` | 1 | 0 |  |
| `EM_CATEGORY_BEAST` | 2 | 0 |  |
| `EM_CATEGORY_KIZIN` | 3 | 0 |  |
| `EM_CATEGORY_ZOMBIE` | 4 | 2 | `uEnemy::checkCalc`, `uHumanEnemy::checkCalc` |
| `EM_CATEGORY_SKELETON` | 5 | 2 | `uEnemy::checkCalc`, `uHumanEnemy::checkCalc` |
| `EM_CATEGORY_WINGED` | 6 | 0 |  |
| `EM_CATEGORY_GIANT` | 7 | 0 |  |
| `EM_CATEGORY_SOFT_BODY` | 8 | 0 |  |
| `EM_CATEGORY_GHOST` | 9 | 2 | `uEnemy::checkCalc`, `uHumanEnemy::checkCalc` |
| `EM_CATEGORY_CURSE` | 10 | 0 |  |
| `EM_CATEGORY_ART_EVIL` | 11 | 0 |  |
| `EM_CATEGORY_HUMAN` | 12 | 0 |  |
| `EM_CATEGORY_ALCHEMY` | 13 | 0 |  |
| `EM_CATEGORY_DRAGON` | 14 | 0 |  |
| `EM_CATEGORY_EVIL` | 15 | 0 |  |
| `EM_CATEGORY_EROSION` | 16 | 0 |  |
| `EM_CATEGORY_NUM` | 17 | 0 |  |

### `nEnemy::ENEMY_GROUP`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_GRP_INIT` | 0 | 0 |  |
| `EM_GRP_GOBLIN` | 0 | 0 |  |
| `EM_GRP_WOLF` | 1 | 0 |  |
| `EM_GRP_SKELTON` | 2 | 0 |  |
| `EM_GRP_SAURIAN` | 3 | 0 |  |
| `EM_GRP_UNDEAD` | 4 | 0 |  |
| `EM_GRP_HARPY` | 5 | 0 |  |
| `EM_GRP_WORM` | 6 | 0 |  |
| `EM_GRP_SLIME` | 7 | 0 |  |
| `EM_GRP_HUMAN` | 8 | 0 |  |
| `EM_GRP_INSECT` | 9 | 0 |  |
| `EM_GRP_CYCLOPS` | 10 | 0 |  |
| `EM_GRP_GOLEM` | 11 | 0 |  |
| `EM_GRP_CHIMERA` | 12 | 0 |  |
| `EM_GRP_GRIFFIN` | 13 | 0 |  |
| `EM_GRP_EVIL_EYE` | 14 | 0 |  |
| `EM_GRP_OGRE` | 15 | 0 |  |
| `EM_GRP_WIGHT` | 16 | 0 |  |
| `EM_GRP_DRAKE` | 17 | 0 |  |
| `EM_GRP_ORC` | 18 | 0 |  |
| `EM_GRP_OM` | 19 | 0 |  |
| `EM_GRP_NUM` | 20 | 0 |  |

### `nEnemy::ENEMY_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENEMY_MODE_NORMAL` | 0 | 1 | `uEnemy::getEnemyMode` |
| `ENEMY_MODE_NPC` | 1 | 0 |  |

### `nEnemy::E_ENEMY_TARGET_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ENEMY_TARGET_TYPE_NONE` | 1 | 0 |  |
| `ENEMY_TARGET_TYPE_AREA_BOSS` | 6 | 0 |  |
| `ENEMY_TARGET_TYPE_STAGE_BOSS` | 7 | 0 |  |
| `ENEMY_TARGET_TYPE_MAX` | 8 | 0 |  |

### `nEnemy::JMP_ATK_SPD_PARAM`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `JMP_ATK_SPD_PARAM1` | 0 | 0 |  |
| `JMP_ATK_SPD_PARAM2` | 1 | 0 |  |
| `JMP_ATK_SPD_PARAM3` | 2 | 0 |  |
| `JMP_ATK_SPD_PARAM4` | 3 | 0 |  |
| `JMP_ATK_SPD_PARAM_MAX` | 4 | 0 |  |

### `nEnemy::MOT_EM_KEY_FRAME`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EM_MKF_BLEND_MOTION` | 4 | 0 |  |

### `nEnemy::PARAM_RESET_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARAM_RESET_TYPE_ALL` | 0 | 0 |  |
| `PARAM_RESET_TYPE_SECOND_SET` | 1 | 0 |  |
| `PARAM_RESET_TYPE_OCD` | 2 | 0 |  |

### `nEnemy::REGION_BREAK_REACTION_NO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGION_BREAK_REACTION_INVALID` | 0 | 0 |  |
| `REGION_BREAK_REACTION_1` | 1 | 0 |  |
| `REGION_BREAK_REACTION_2` | 2 | 0 |  |
| `REGION_BREAK_REACTION_3` | 3 | 0 |  |
| `REGION_BREAK_REACTION_4` | 4 | 0 |  |
| `REGION_BREAK_REACTION_5` | 5 | 0 |  |
| `REGION_BREAK_REACTION_6` | 6 | 0 |  |
| `REGION_BREAK_REACTION_7` | 7 | 0 |  |
| `REGION_BREAK_REACTION_8` | 8 | 0 |  |
| `REGION_BREAK_REACTION_9` | 9 | 0 |  |
| `REGION_BREAK_REACTION_10` | 10 | 0 |  |
| `REGION_BREAK_REACTION_END` | 11 | 0 |  |
| `REGION_BREAK_REACTION_NUM` | 10 | 0 |  |
| `REGION_BREAK_REACTION_NON` | -1 | 0 |  |

### `nEnemy::RESOURCE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODEL_RES` | 0 | 0 |  |
| `MATERIAL_CHANGE` | 1 | 0 |  |
| `MOTION_RES_CO` | 2 | 0 |  |
| `MOTION_RES_AT` | 3 | 0 |  |
| `MOTION_RES_AT1` | 4 | 0 |  |
| `MOTION_RES_DM` | 5 | 0 |  |
| `MOTION_RES_EX` | 6 | 0 |  |
| `MOTION_RES_NP` | 7 | 0 |  |
| `MOTION_RES_CO2` | 8 | 0 |  |
| `MOTION_RES_AT2` | 9 | 0 |  |
| `MOTION_RES_DM2` | 10 | 0 |  |
| `MOTION_RES_EX2` | 11 | 0 |  |
| `MOTION_RES_WEP_CO` | 12 | 0 |  |
| `MOTION_RES_WEP_AT` | 13 | 0 |  |
| `MOTION_RES_WEP_DM` | 14 | 0 |  |
| `MOTION_RES_WEP_EX` | 15 | 0 |  |
| `MOTION_PARAM_CO` | 16 | 0 |  |
| `MOTION_PARAM_AT` | 17 | 0 |  |
| `MOTION_PARAM_AT1` | 18 | 0 |  |
| `MOTION_PARAM_DM` | 19 | 0 |  |
| `MOTION_PARAM_EX` | 20 | 0 |  |
| `MOTION_PARAM_NP` | 21 | 0 |  |
| `MOTION_PARAM_CO2` | 22 | 0 |  |
| `MOTION_PARAM_AT2` | 23 | 0 |  |
| `MOTION_PARAM_DM2` | 24 | 0 |  |
| `MOTION_PARAM_EX2` | 25 | 0 |  |
| `MOTION_PARAM_WEP_CO` | 26 | 0 |  |
| `MOTION_PARAM_WEP_AT` | 27 | 0 |  |
| `MOTION_PARAM_WEP_DM` | 28 | 0 |  |
| `MOTION_PARAM_WEP_EX` | 29 | 0 |  |
| `RKTHINK_RES` | 30 | 0 |  |
| `OBJCOL_RES` | 31 | 0 |  |
| `ATKCOL_RES` | 32 | 0 |  |
| `OBJCOLPROG_RES` | 33 | 0 |  |
| `STATUS_CHANGE_RES` | 34 | 0 |  |
| `STATUS_LOCALEST_RES` | 35 | 0 |  |
| `AI_SENSOR_RES` | 36 | 0 |  |
| `C_REGION_PARAM` | 37 | 0 |  |
| `P_REGION_PARAM` | 38 | 0 |  |
| `CHARA_PARAM` | 39 | 0 |  |
| `LOCK_ON` | 40 | 0 |  |
| `BIT_COL` | 41 | 0 |  |
| `BIT_PARTS` | 42 | 0 |  |
| `BIT_WORKRATE` | 43 | 0 |  |
| `BIT_SCALE` | 44 | 0 |  |
| `BIT_LOCAL` | 45 | 0 |  |
| `BIT_LOCAL2` | 46 | 0 |  |
| `TABLE_PARTS` | 47 | 0 |  |
| `TABLE_WORKRATE` | 48 | 0 |  |
| `TABLE_SCALE` | 49 | 0 |  |
| `TABLE_RAGE` | 50 | 0 |  |
| `SHELL_PARAM_LIST` | 51 | 0 |  |
| `SHOT_REQ_INFO` | 52 | 0 |  |
| `SHELL_PARAM_GROUP_0` | 53 | 0 |  |
| `SHELL_PARAM_GROUP_1` | 54 | 0 |  |
| `CATCH_INFO_PARAM` | 55 | 0 |  |
| `CAUGHT_INFO_PARAM` | 56 | 0 |  |
| `EM_DMG_TIMER_TBL` | 57 | 0 |  |
| `SOUNDREQ_SE` | 58 | 0 |  |
| `SOUNDREQ_VO_A` | 59 | 0 |  |
| `SOUNDREQ_VO_B` | 60 | 0 |  |
| `SOUNDREQ_VO_END` | 61 | 0 |  |
| `MOTIONSE_VO` | 62 | 0 |  |
| `EFFECT_COMMON` | 63 | 0 |  |
| `EFFECT_ORIGINAL` | 64 | 0 |  |
| `SHELL_SE` | 65 | 0 |  |
| `TABLE_EMSOUND` | 66 | 0 |  |
| `TABLE_EMEFFECT` | 67 | 0 |  |
| `TABLE_EMMATERIAL` | 68 | 0 |  |
| `OCD_STATUS_PARAM` | 69 | 0 |  |
| `OCD_IMMUNE_PARAM` | 70 | 0 |  |
| `LV_UP_PARAM` | 71 | 0 |  |
| `JOINTEX2` | 72 | 0 |  |
| `TINYCHAIN` | 73 | 0 |  |
| `CAMERA_PARAM_LIST` | 74 | 0 |  |
| `AIPAWNEM_TBL` | 75 | 0 |  |
| `AIPAWNEM_PARAM` | 76 | 0 |  |
| `HM_EM_PARAM` | 77 | 0 |  |
| `MONTAGE` | 78 | 2 | `rDDOModelMontage::applyMontage`, `rDDOModelMontage::isModelTypeNP` |
| `BIT_MONTAGE` | 79 | 0 |  |
| `JOINT_ORDER` | 80 | 0 |  |
| `HEAD_CTRL` | 81 | 0 |  |
| `LEG_CTRL` | 82 | 0 |  |
| `SHAKE_CTRL_DAMAGE` | 83 | 0 |  |
| `SHAKE_CTRL_SHAKE` | 84 | 0 |  |
| `IK_CTRL` | 85 | 0 |  |
| `RES_SOFT_BODY` | 86 | 0 |  |
| `RES_VIBLATION_ONLY` | 87 | 0 |  |
| `RES_OCD_ELECTRIC` | 88 | 0 |  |
| `RES_STATUS_ADJ` | 89 | 0 |  |
| `BIT_SYNCBIT` | 90 | 0 |  |
| `RES_HMEM_MGC_CHANT` | 91 | 0 |  |
| `RES_CONST_MODEL_PARAM` | 92 | 0 |  |
| `RES_EM_REACT_RES00` | 93 | 0 |  |
| `RES_EM_REACT_RES01` | 94 | 0 |  |
| `RES_EM_REACT_RES02` | 95 | 0 |  |
| `RES_EM_REACT_RES03` | 96 | 0 |  |
| `RES_EM_REACT_RES04` | 97 | 0 |  |
| `RES_EM_REACT_RES05` | 98 | 0 |  |
| `RES_EM_REACT_RES06` | 99 | 0 |  |
| `RES_EM_REACT_RES07` | 100 | 0 |  |
| `RES_EM_STATUS_CHECK` | 101 | 0 |  |
| `RES_EM_LOCAL_SHEL` | 102 | 0 |  |
| `RES_C_REGION_HMEM` | 103 | 0 |  |
| `EFFECT_ORIGINAL_EX` | 104 | 0 |  |
| `RES_REACTION` | 105 | 0 |  |
| `RES_EM_WARP_PARAM` | 106 | 0 |  |
| `RES_EM_EROSION_REGION` | 107 | 0 |  |
| `RES_EM_EROSION_SHL` | 108 | 0 |  |
| `RES_EM_EROSION_ATTACK_0` | 109 | 0 |  |
| `RES_EM_EROSION_ATTACK_1` | 110 | 0 |  |
| `RES_EM_EROSION_ATTACK_2` | 111 | 0 |  |
| `RES_EM_EROSION_ATTACK_3` | 112 | 0 |  |
| `RES_EM_EROSION_ATTACK_4` | 113 | 0 |  |
| `RES_EM_EROSION_SOUND` | 114 | 0 |  |
| `RES_EM_BLOOD_STAIN` | 115 | 0 |  |
| `SHOT_REQ_INFO2` | 116 | 0 |  |
| `RES_EM_EROSION_INFO` | 117 | 0 |  |
| `RES_EM_WALL_MARIA` | 118 | 0 |  |
| `RES_EM_EROSION_SMALL_INFO` | 119 | 0 |  |
| `RES_EM_EROSION_SUPER_INFO` | 120 | 0 |  |
| `RES_EM_EROSION_SUPER_SOUND` | 121 | 0 |  |
| `RESOURCE_TYPE_NUM` | 122 | 0 |  |
| `RESOURCE_TYPE_INVALID` | -1 | 0 |  |

### `nEnemy::TURN_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TURN_TYPE_TARGET` | 0 | 0 |  |
| `TURN_TYPE_OPPOSITE` | 1 | 0 |  |
| `TURN_TYPE_FIXED` | 2 | 0 |  |

### `nErosionEnemy::EROSION_BREAK_SHL_INDEX`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_BREAK_SHL_INVALID` | 0 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_1` | 1 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_2` | 2 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_3` | 3 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_4` | 4 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_5` | 5 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_6` | 6 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_7` | 7 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_8` | 8 | 0 |  |
| `EROSION_BREAK_SHL_INDEX_9` | 9 | 0 |  |
| `EROSION_BREAK_SHL_NUM` | 10 | 0 |  |

### `nErosionEnemy::EROSION_COLLISION_INDEX`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_COLNODE_INVALID` | 0 | 0 |  |
| `EROSION_COLNODE_LIPUN_LV1` | 1 | 0 |  |
| `EROSION_COLNODE_LIPUN_LV2` | 2 | 0 |  |
| `EROSION_COLNODE_LIPUN_LV3` | 3 | 0 |  |
| `EROSION_COLNODE_LIPUN_LV4` | 4 | 0 |  |
| `EROSION_COLNODE_EMPTY_5` | 5 | 0 |  |
| `EROSION_COLNODE_BUF` | 6 | 0 |  |
| `EROSION_COLNODE_EMPTY_7` | 7 | 0 |  |
| `EROSION_COLNODE_EMPTY_8` | 8 | 0 |  |
| `EROSION_COLNODE_LIPUN_CHECK_LV1` | 9 | 0 |  |
| `EROSION_COLNODE_LIPUN_CHECK_LV2` | 10 | 0 |  |
| `EROSION_COLNODE_LIPUN_CHECK_LV3` | 11 | 0 |  |
| `EROSION_COLNODE_LIPUN_HIT_NOTICE_LV1` | 12 | 0 |  |
| `EROSION_COLNODE_LIPUN_HIT_NOTICE_LV2` | 13 | 0 |  |
| `EROSION_COLNODE_LIPUN_HIT_NOTICE_LV3` | 14 | 0 |  |
| `EROSION_COLNODE_LIPUN_CHECK_LV4` | 15 | 0 |  |
| `EROSION_COLNODE_LIPUN_HIT_NOTICE_LV4` | 16 | 0 |  |

### `nErosionEnemy::EROSION_GENERATE_SHL_INDEX`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_GENERATE_SHL_INVALID` | 0 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_1` | 11 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_2` | 12 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_3` | 13 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_4` | 14 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_5` | 15 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_6` | 16 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_7` | 17 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_8` | 18 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_9` | 19 | 0 |  |
| `EROSION_GENERATE_SHL_INDEX_10` | 20 | 0 |  |

### `nErosionEnemy::EROSION_INIT_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_INIT_FROM_STAGE` | 0 | 0 |  |
| `EROSION_INIT_ZERO` | 1 | 1 | `cErosionRegion::setupContextErosion` |

### `nErosionEnemy::EROSION_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_MODE_NONE` | 0 | 1 | `cErosionRegion::cErosionRegion` |
| `EROSION_MODE_WAIT` | 1 | 2 | `cErosionRegion::changeStateBreak`, `cErosionRegion::setErosionRes` |
| `EROSION_MODE_ACTIVE` | 2 | 4 | `cErosionRegion::changeStateGenerate`, `cErosionRegion::isActiveErosion`, `cErosionRegion::isEnableBreak` |

### `nErosionEnemy::EROSION_MONTAGE_NO`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_MOTAGE_CATE1` | 40 | 0 |  |
| `EROSION_MOTAGE_CATE2` | 41 | 0 |  |
| `EROSION_MOTAGE_CATE3` | 42 | 0 |  |
| `EROSION_MOTAGE_CATE4` | 43 | 0 |  |

### `nErosionEnemy::EROSION_PROGRESSION`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_PROGRESSION_NONE` | 0 | 1 | `cpHpDamageCtrl::regionErosionRegenerateCateInit` |
| `EROSION_PROGRESSION_1` | 1 | 0 |  |
| `EROSION_PROGRESSION_2` | 2 | 0 |  |
| `EROSION_PROGRESSION_3` | 3 | 0 |  |
| `EROSION_PROGRESSION_MAX` | 3 | 0 |  |
| `EROSION_PROGRESSION_4` | 4 | 0 |  |
| `EROSION_SUPER_PROGRESSION_MAX` | 4 | 0 |  |

### `nErosionEnemy::EROSION_REGION_INIT_STATE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_REGION_INIT_STATE_NONE` | 0 | 1 | `cErosionRegion::cErosionRegion` |
| `EROSION_REGION_INIT_STATE_ACTIVE` | 1 | 0 |  |
| `EROSION_REGION_INIT_STATE_INACTIVE` | 2 | 1 | `cErosionRegion::setupContextErosion` |

### `nErosionEnemy::EROSION_SCALE_CHANGE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SCALE_CHANGE_NONE` | 0 | 0 |  |
| `SCALE_CHANGE_RADIAL` | 1 | 0 |  |
| `SCALE_CHANGE_TUBE` | 2 | 0 |  |
| `SCALE_CHANGE_TYPE_NUM` | 3 | 0 |  |

### `nErosionEnemy::EROSION_TIMER_STATE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_TIMER_STATE_WAIT` | 0 | 1 | `cpErosionEnemy::updateErosionRegenerateTimer` |
| `EROSION_TIMER_STATE_ACTIVE` | 1 | 2 | `cpErosionEnemy::isEnableErosionRegenerate`, `cpErosionEnemy::updateErosionRegenerateTimer` |
| `EROSION_TIMER_STATE_MAX` | 2 | 0 |  |

### `nErosionEnemy::EROSION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_TYPE_NORMAL` | 0 | 0 |  |
| `EROSION_TYPE_SUPER` | 1 | 0 |  |

### `nErosionEnemyBase::EROSION_LEVEL`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_LEVEL_NONE` | 0 | 10 | `cpErosionEnemy::isErosionRegionActiveNone`, `cpErosionEnemyBase::cpErosionEnemyBase`, `cpErosionEnemyBase::update` |
| `EROSION_LEVEL_1` | 1 | 5 | `cpErosionEnemySmall::activeteErosion`, `cpErosionEnemySmall::checkReciveMsg`, `cpErosionEnemySmall::setupContextErosion` |
| `EROSION_LEVEL_2` | 2 | 0 |  |
| `EROSION_LEVEL_3` | 3 | 0 |  |
| `EROSION_LEVEL_4` | 4 | 0 |  |
| `EROSION_LEVEL_MAX` | 4 | 0 |  |
| `EROSION_LEVEL_SMALL_MAX` | 1 | 0 |  |
| `EROSION_LEVEL_NUM` | 5 | 0 |  |
| `EROSION_LEVEL_SMALL_NUM` | 2 | 0 |  |

### `nErosionEnemyBase::EROSION_STATUS`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_STATUS_NORMAL` | 0 | 2 | `cpErosionEnemyBase::cpErosionEnemyBase`, `cpErosionEnemyBase::update` |
| `EROSION_STATUS_CANCEL` | 1 | 2 | `cpErosionEnemyBase::reqChangeErosionCurrentLevel`, `cpErosionEnemyBase::update` |

### `nErosionEnemySmall::EROSION_SMALL_MODE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_SMALL_MODE_NORMAL` | 0 | 4 | `cpErosionEnemySmall::activeteErosion`, `cpErosionEnemySmall::cpErosionEnemySmall`, `cpErosionEnemySmall::setupContextErosion` |
| `EROSION_SMALL_MODE_SOURCE` | 1 | 2 | `cpErosionEnemySmall::setupContextErosion`, `cpErosionEnemySmall::updateErosionMode` |
| `EROSION_SMALL_MODE_END` | 1 | 0 |  |
| `EROSION_SMALL_MODE_NUM` | 2 | 0 |  |

### `nErosionEnemySmall::EROSION_SMALL_STATUS`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_SMALL_STATUS_NORMAL` | 0 | 5 | `cpErosionEnemySmall::activeteErosion`, `cpErosionEnemySmall::callbackErosionCancel`, `cpErosionEnemySmall::cpErosionEnemySmall` |
| `EROSION_SMALL_STATUS_CANCEL` | 1 | 2 | `cpErosionEnemySmall::activeteErosion`, `cpErosionEnemySmall::update` |
| `EROSION_SMALL_STATUS_CANCEL_WAIT` | 2 | 3 | `cpErosionEnemySmall::activeteErosion`, `cpErosionEnemySmall::callbackErosionCancel`, `cpErosionEnemySmall::update` |

### `nErosionEnemySmall::EROSION_TYPE_SMALL`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EROSION_TYPE_SMALL_NORMAL` | 0 | 1 | `cpErosionEnemySmall::cpErosionEnemySmall` |
| `EROSION_TYPE_SMALL_SUPER` | 1 | 0 |  |

### `nStatusEnemy::CHECK_STATUS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_NOT` | 1 | 0 |  |
| `TYPE_MENTAL_NORMAL` | 2 | 0 |  |
| `TYPE_MENTAL_ANGER` | 3 | 0 |  |
| `TYPE_REGION_STATUS_HP_ZERO` | 4 | 0 |  |
| `TYPE_REGION_STATUS_BEND` | 5 | 0 |  |
| `TYPE_REGION_STATUS_BLOW` | 6 | 0 |  |
| `TYPE_ACTION` | 7 | 0 |  |
| `TYPE_OST` | 8 | 0 |  |
| `TYPE_STATE` | 9 | 0 |  |
| `TYPE_SEQUENCE` | 10 | 0 |  |
| `TYPE_FRAME` | 11 | 0 |  |
| `TYPE_NOT_SELECT` | 12 | 0 |  |
| `TYPE_SETUP` | 13 | 0 |  |
| `TYPE_NOT_ACTION` | 14 | 0 |  |
| `TYPE_REGION_STATUS_HP_RANGE` | 15 | 0 |  |
| `TYPE_THINKMGR_BIT` | 16 | 0 |  |
| `TYPE_RETURN_TERRITORY` | 17 | 0 |  |
| `TYPE_REGION_STATUS_HP_WIDE_PER` | 18 | 0 |  |
| `TYPE_REGION_STATUS_HP_SMALL_CHECK` | 19 | 0 |  |
| `TYPE_FRAME_HI_PRIORITY` | 20 | 0 |  |
| `TYPE_EROSION_REAL_LEVEL` | 21 | 1 | `uEnemy::callbackChangeErosionRealLevel` |
| `TYPE_EROSION_LINPUN_LEVEL` | 22 | 1 | `uEnemy::callbackChangeErosionCurrentLevel` |
| `TYPE_NUM_END` | 23 | 0 |  |

### `nStatusEnemy::CHECK_STATUS_TYPE_EX`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_EX_NOT` | 1 | 0 |  |
| `TYPE_EX_SETUP` | 2 | 0 |  |
| `TYPE_EX_REGION_BREAK` | 3 | 1 | `uEnemy::callbackRegionBreakMasterSlave` |
| `TYPE_EX_REGION_REGENERATE` | 4 | 1 | `uEnemy::callbackRegionRegenerateMasterSlave` |
| `TYPE_EX_DEAD` | 5 | 1 | `uEnemy::callbackHpZero` |
| `TYPE_EX_MOVE_FREEZE_ON` | 6 | 0 |  |
| `TYPE_EX_MOVE_FREEZE_OFF` | 7 | 1 | `uEnemy::callbackMoveFreeze_Off` |
| `TYPE_EX_UNIT_KILL` | 8 | 0 |  |
| `TYPE_EX_NUM_END` | 9 | 0 |  |

### `nStatusEnemy::STATUS_CHANGE_REASON`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STATUS_CHANGE_REASON_SETUP` | 0 | 0 |  |
| `STATUS_CHANGE_REASON_MOVE` | 1 | 4 | `uEnemy::callbackHpZero`, `uEnemy::callbackMoveFreeze_Off`, `uEnemy::callbackRegionBreakMasterSlave` |

### `nStatusEnemy::WORKRATE_CHANGE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WORKRATE_CHANGE_TYPE_SETUP` | 0 | 1 | `cEmWorkRateCtrl::changeWorkRateNo` |
| `WORKRATE_CHANGE_TYPE_SCRIPT` | 1 | 0 |  |
| `WORKRATE_CHANGE_TYPE_PROG` | 2 | 0 |  |
| `WORKRATE_CHANGE_TYPE_RECEIVE` | 3 | 0 |  |

### `nStatusEnemy::WORKRATE_STATUS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WORKRATE_STATUS_NONE` | 0 | 1 | `cEmWorkRateCtrl::cEmWorkRateCtrl` |
| `WORKRATE_STATUS_SETUP` | 1 | 1 | `cEmWorkRateCtrl::changeWorkRateNo` |
| `WORKRATE_STATUS_SCRIPT` | 2 | 0 |  |
| `WORKRATE_STATUS_PROG_INIT` | 3 | 0 |  |
| `WORKRATE_STATUS_NORMAL` | 3 | 0 |  |
| `WORKRATE_STATUS_RAGE` | 4 | 0 |  |
| `WORKRATE_STATUS_END` | 5 | 0 |  |
| `WORKRATE_STATUS_TYPE_NUM` | 5 | 0 |  |
| `WORKRATE_STATUS_INVALID` | 6 | 1 | `cEmWorkRateCtrl::changeWorkRateNo` |
