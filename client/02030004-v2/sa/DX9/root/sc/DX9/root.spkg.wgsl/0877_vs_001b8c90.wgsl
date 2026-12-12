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
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o8_: vec4<f32>;
var<private> o7_: vec4<f32>;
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
    o8_.x = vec4(dot(_e124.xyz, _e127.xyww.xyz)).x;
    let _e137 = r0_;
    let _e140 = c[9];
    o8_.y = vec4(dot(_e137.xyz, _e140.xyww.xyz)).y;
    let _e150 = v0_;
    r0_ = ((_e150.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e169 = c[5];
    let _e171 = r0_;
    r1_.x = vec4(dot(_e169, _e171)).x;
    let _e179 = c[6];
    let _e181 = r0_;
    r1_.y = vec4(dot(_e179, _e181)).y;
    let _e189 = c[7];
    let _e191 = r0_;
    r1_.z = vec4(dot(_e189, _e191)).z;
    let _e198 = r1_;
    let _e201 = c[11];
    let _e203 = (_e198 + -(_e201));
    r0_.x = _e203.x;
    r0_.y = _e203.y;
    r0_.z = _e203.z;
    let _e212 = r0_;
    let _e214 = r0_;
    r0_.w = vec4(dot(_e212.xyz, _e214.xyz)).w;
    let _e223 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e223.wwww.w))).w;
    let _e233 = r0_;
    let _e236 = r0_;
    let _e237 = (_e233.wwww * _e236);
    o7_.x = _e237.x;
    o7_.y = _e237.y;
    o7_.z = _e237.z;
    let _e246 = r1_;
    let _e250 = c[2];
    r0_ = (_e246.yyyy * _e250);
    let _e254 = r1_;
    o4_.x = _e254.x;
    o4_.y = _e254.y;
    o4_.z = _e254.z;
    let _e263 = r1_;
    let _e267 = c[1];
    let _e269 = r0_;
    r0_ = ((_e263.xxxx * _e267) + _e269);
    let _e274 = r1_;
    let _e278 = c[3];
    let _e280 = r0_;
    r0_ = ((_e274.zzzz * _e278) + _e280);
    let _e285 = r0_;
    let _e288 = c[4];
    r0_ = (_e285 + _e288);
    let _e293 = c[10];
    let _e296 = r0_;
    let _e300 = r0_;
    o0_.x = ((_e293.xxxx * -(_e296.wwww)) + _e300.xxxx).x;
    let _e309 = c[10];
    let _e312 = r0_;
    let _e315 = r0_;
    o0_.y = ((_e309.yyyy * _e312.wwww) + _e315.yyyy).y;
    let _e323 = r0_;
    o0_.z = _e323.z;
    o0_.w = _e323.w;
    let _e330 = r0_;
    let _e331 = _e330.zwzw;
    o1_.x = _e331.x;
    o1_.y = _e331.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e345 = v1_;
    o3_.w = _e345.wwww.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o6_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    o7_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e383 = v2_;
    let _e384 = _e383.xyxy;
    o8_.z = _e384.z;
    o8_.w = _e384.w;
    let _e391 = o0_;
    let _e393 = o1_;
    let _e395 = o2_;
    let _e397 = o3_;
    let _e399 = o4_;
    let _e401 = o5_;
    let _e403 = o6_;
    let _e405 = o7_;
    let _e407 = o8_;
    return Output(_e391, _e393, _e395, _e397, _e399, _e401, _e403, _e405, _e407);
}
