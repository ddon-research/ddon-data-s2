struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o7_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e21 = ((_e7 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e31 = c[5];
    let _e33 = r0_;
    r1_.x = vec4(dot(_e31.xyz, _e33.xyz)).x;
    let _e43 = c[6];
    let _e45 = r0_;
    r1_.y = vec4(dot(_e43.xyz, _e45.xyz)).y;
    let _e55 = c[7];
    let _e57 = r0_;
    r1_.z = vec4(dot(_e55.xyz, _e57.xyz)).z;
    let _e66 = r1_;
    let _e68 = r1_;
    r0_.x = vec4(dot(_e66.xyz, _e68.xyz)).x;
    let _e77 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e77.xxxx.w))).x;
    let _e87 = r0_;
    let _e90 = r1_;
    let _e91 = (_e87.xxxx * _e90);
    o3_.x = _e91.x;
    o3_.y = _e91.y;
    o3_.z = _e91.z;
    let _e100 = v2_;
    let _e115 = ((_e100.xyxw * vec4<f32>(2f, -1f, 1f, 0f).zzww) + vec4<f32>(2f, -1f, 1f, 0f).wwzw);
    r0_.x = _e115.x;
    r0_.y = _e115.y;
    r0_.z = _e115.z;
    let _e124 = r0_;
    let _e127 = c[8];
    o7_.x = vec4(dot(_e124.xyz, _e127.xyww.xyz)).x;
    let _e137 = r0_;
    let _e140 = c[9];
    o7_.y = vec4(dot(_e137.xyz, _e140.xyww.xyz)).y;
    let _e150 = v0_;
    r0_ = ((_e150.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e169 = c[6];
    let _e171 = r0_;
    r1_.y = vec4(dot(_e169, _e171)).y;
    let _e178 = r1_;
    let _e182 = c[2];
    r2_ = (_e178.yyyy * _e182);
    let _e187 = c[5];
    let _e189 = r0_;
    r1_.x = vec4(dot(_e187, _e189)).x;
    let _e197 = c[7];
    let _e199 = r0_;
    r1_.z = vec4(dot(_e197, _e199)).z;
    let _e206 = r1_;
    let _e210 = c[1];
    let _e212 = r2_;
    r0_ = ((_e206.xxxx * _e210) + _e212);
    let _e217 = r1_;
    o4_.x = _e217.x;
    o4_.y = _e217.y;
    o4_.z = _e217.z;
    let _e226 = r1_;
    let _e230 = c[3];
    let _e232 = r0_;
    r0_ = ((_e226.zzzz * _e230) + _e232);
    let _e237 = r0_;
    let _e240 = c[4];
    r0_ = (_e237 + _e240);
    let _e245 = c[10];
    let _e248 = r0_;
    let _e252 = r0_;
    o0_.x = ((_e245.xxxx * -(_e248.wwww)) + _e252.xxxx).x;
    let _e261 = c[10];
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
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e297 = v1_;
    o3_.w = _e297.wwww.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o6_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e326 = v2_;
    let _e327 = _e326.xyxy;
    o7_.z = _e327.z;
    o7_.w = _e327.w;
    let _e334 = o0_;
    let _e336 = o1_;
    let _e338 = o2_;
    let _e340 = o3_;
    let _e342 = o4_;
    let _e344 = o5_;
    let _e346 = o6_;
    let _e348 = o7_;
    return Output(_e334, _e336, _e338, _e340, _e342, _e344, _e346, _e348);
}
