struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
    @location(8) out_6_8_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o7_: vec4<f32>;
var<private> o8_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v1_;
    let _e23 = ((_e9 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    r0_.z = _e23.z;
    let _e33 = c[5];
    let _e35 = r0_;
    r1_.x = vec4(dot(_e33.xyz, _e35.xyz)).x;
    let _e45 = c[6];
    let _e47 = r0_;
    r1_.y = vec4(dot(_e45.xyz, _e47.xyz)).y;
    let _e57 = c[7];
    let _e59 = r0_;
    r1_.z = vec4(dot(_e57.xyz, _e59.xyz)).z;
    let _e68 = r1_;
    let _e70 = r1_;
    r0_.x = vec4(dot(_e68.xyz, _e70.xyz)).x;
    let _e79 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e79.xxxx.w))).x;
    let _e89 = r0_;
    let _e92 = r1_;
    let _e93 = (_e89.xxxx * _e92);
    o2_.x = _e93.x;
    o2_.y = _e93.y;
    o2_.z = _e93.z;
    let _e102 = v0_;
    r0_ = ((_e102.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e121 = c[5];
    let _e123 = r0_;
    r1_.x = vec4(dot(_e121, _e123)).x;
    let _e131 = c[6];
    let _e133 = r0_;
    r1_.y = vec4(dot(_e131, _e133)).y;
    let _e141 = c[7];
    let _e143 = r0_;
    r1_.z = vec4(dot(_e141, _e143)).z;
    let _e150 = r1_;
    let _e153 = c[9];
    let _e155 = (_e150 + -(_e153));
    r0_.x = _e155.x;
    r0_.y = _e155.y;
    r0_.z = _e155.z;
    let _e164 = r0_;
    let _e166 = r0_;
    r0_.w = vec4(dot(_e164.xyz, _e166.xyz)).w;
    let _e175 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e175.wwww.w))).w;
    let _e185 = r0_;
    let _e188 = r0_;
    let _e189 = (_e185.wwww * _e188);
    o6_.x = _e189.x;
    o6_.y = _e189.y;
    o6_.z = _e189.z;
    let _e198 = r1_;
    let _e202 = c[2];
    r0_ = (_e198.yyyy * _e202);
    let _e206 = r1_;
    o3_.x = _e206.x;
    o3_.y = _e206.y;
    o3_.z = _e206.z;
    let _e215 = r1_;
    let _e219 = c[1];
    let _e221 = r0_;
    r0_ = ((_e215.xxxx * _e219) + _e221);
    let _e226 = r1_;
    let _e230 = c[3];
    let _e232 = r0_;
    r0_ = ((_e226.zzzz * _e230) + _e232);
    let _e237 = r0_;
    let _e240 = c[4];
    r0_ = (_e237 + _e240);
    let _e245 = c[8];
    let _e248 = r0_;
    let _e252 = r0_;
    o0_.x = ((_e245.xxxx * -(_e248.wwww)) + _e252.xxxx).x;
    let _e261 = c[8];
    let _e264 = r0_;
    let _e267 = r0_;
    o0_.y = ((_e261.yyyy * _e264.wwww) + _e267.yyyy).y;
    let _e275 = r0_;
    o0_.z = _e275.z;
    o0_.w = _e275.w;
    let _e282 = r0_;
    let _e283 = _e282.zwzw;
    o1_.x = _e283.x;
    o1_.y = _e283.y;
    let _e290 = v1_;
    o2_.w = _e290.wwww.w;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o4_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    o6_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e328 = v2_;
    o7_.x = _e328.x;
    o7_.y = _e328.y;
    let _e335 = v3_;
    let _e336 = _e335.xyxy;
    o7_.z = _e336.z;
    o7_.w = _e336.w;
    let _e343 = v2_;
    o8_ = _e343;
    let _e346 = o0_;
    let _e348 = o1_;
    let _e350 = o2_;
    let _e352 = o3_;
    let _e354 = o4_;
    let _e356 = o5_;
    let _e358 = o6_;
    let _e360 = o7_;
    let _e362 = o8_;
    return Output(_e346, _e348, _e350, _e352, _e354, _e356, _e358, _e360, _e362);
}
