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
var<private> o7_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v2_;
    let _e22 = ((_e7.xyxw * vec4<f32>(2f, -1f, 1f, 0f).zzww) + vec4<f32>(2f, -1f, 1f, 0f).wwzw);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e34 = c[8];
    o7_.x = vec4(dot(_e31.xyz, _e34.xyww.xyz)).x;
    let _e44 = r0_;
    let _e47 = c[9];
    o7_.y = vec4(dot(_e44.xyz, _e47.xyww.xyz)).y;
    let _e57 = v1_;
    let _e71 = ((_e57 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e71.x;
    r0_.y = _e71.y;
    r0_.z = _e71.z;
    let _e81 = c[5];
    let _e83 = r0_;
    r1_.x = vec4(dot(_e81.xyz, _e83.xyz)).x;
    let _e93 = c[6];
    let _e95 = r0_;
    r1_.y = vec4(dot(_e93.xyz, _e95.xyz)).y;
    let _e105 = c[7];
    let _e107 = r0_;
    r1_.z = vec4(dot(_e105.xyz, _e107.xyz)).z;
    let _e116 = r1_;
    let _e123 = _e116.xyz;
    let _e127 = (_e116 * vec4(inverseSqrt(dot(_e123, _e123))));
    r0_.x = _e127.x;
    r0_.y = _e127.y;
    r0_.z = _e127.z;
    let _e136 = v0_;
    r1_ = ((_e136.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e155 = c[5];
    let _e157 = r1_;
    r2_.x = vec4(dot(_e155, _e157)).x;
    let _e165 = c[6];
    let _e167 = r1_;
    r2_.y = vec4(dot(_e165, _e167)).y;
    let _e175 = c[7];
    let _e177 = r1_;
    r2_.z = vec4(dot(_e175, _e177)).z;
    let _e184 = r2_;
    let _e187 = c[11];
    let _e189 = (_e184 + -(_e187));
    r1_.x = _e189.x;
    r1_.y = _e189.y;
    r1_.z = _e189.z;
    let _e198 = r1_;
    let _e205 = _e198.xyz;
    let _e209 = (_e198 * vec4(inverseSqrt(dot(_e205, _e205))));
    r3_.x = _e209.x;
    r3_.y = _e209.y;
    r3_.z = _e209.z;
    let _e218 = r3_;
    let _e220 = r0_;
    r0_.w = vec4(dot(_e218.xyz, _e220.xyz)).w;
    let _e229 = r0_;
    let _e232 = r0_;
    r0_.w = (_e229.wwww + _e232.wwww).w;
    let _e239 = r0_;
    let _e241 = r0_;
    let _e245 = r3_;
    let _e247 = ((_e239 * -(_e241.wwww)) + _e245);
    o6_.x = _e247.x;
    o6_.y = _e247.y;
    o6_.z = _e247.z;
    let _e256 = r0_;
    o3_.x = _e256.x;
    o3_.y = _e256.y;
    o3_.z = _e256.z;
    let _e265 = r3_;
    o5_.x = _e265.x;
    o5_.y = _e265.y;
    o5_.z = _e265.z;
    let _e274 = r2_;
    let _e278 = c[2];
    r0_ = (_e274.yyyy * _e278);
    let _e282 = r2_;
    o4_.x = _e282.x;
    o4_.y = _e282.y;
    o4_.z = _e282.z;
    let _e291 = r2_;
    let _e295 = c[1];
    let _e297 = r0_;
    r0_ = ((_e291.xxxx * _e295) + _e297);
    let _e302 = r2_;
    let _e306 = c[3];
    let _e308 = r0_;
    r0_ = ((_e302.zzzz * _e306) + _e308);
    let _e313 = r0_;
    let _e316 = c[4];
    r0_ = (_e313 + _e316);
    let _e321 = c[10];
    let _e324 = r0_;
    let _e328 = r0_;
    o0_.x = ((_e321.xxxx * -(_e324.wwww)) + _e328.xxxx).x;
    let _e337 = c[10];
    let _e340 = r0_;
    let _e343 = r0_;
    o0_.y = ((_e337.yyyy * _e340.wwww) + _e343.yyyy).y;
    let _e351 = r0_;
    o0_.z = _e351.z;
    o0_.w = _e351.w;
    let _e358 = r0_;
    let _e359 = _e358.zwzw;
    o1_.x = _e359.x;
    o1_.y = _e359.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o6_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e409 = v2_;
    let _e410 = _e409.xyxy;
    o7_.z = _e410.z;
    o7_.w = _e410.w;
    let _e417 = o0_;
    let _e419 = o1_;
    let _e421 = o2_;
    let _e423 = o3_;
    let _e425 = o4_;
    let _e427 = o5_;
    let _e429 = o6_;
    let _e431 = o7_;
    return Output(_e417, _e419, _e421, _e423, _e425, _e427, _e429, _e431);
}
