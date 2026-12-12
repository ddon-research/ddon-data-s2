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
    let _e150 = r0_;
    let _e153 = c[10];
    o8_.z = vec4(dot(_e150.xyz, _e153.xyww.xyz)).z;
    let _e163 = r0_;
    let _e166 = c[11];
    o8_.w = vec4(dot(_e163.xyz, _e166.xyww.xyz)).w;
    let _e176 = v0_;
    r0_ = ((_e176.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e195 = c[5];
    let _e197 = r0_;
    r1_.x = vec4(dot(_e195, _e197)).x;
    let _e205 = c[6];
    let _e207 = r0_;
    r1_.y = vec4(dot(_e205, _e207)).y;
    let _e215 = c[7];
    let _e217 = r0_;
    r1_.z = vec4(dot(_e215, _e217)).z;
    let _e224 = r1_;
    let _e227 = c[13];
    let _e229 = (_e224 + -(_e227));
    r0_.x = _e229.x;
    r0_.y = _e229.y;
    r0_.z = _e229.z;
    let _e238 = r0_;
    let _e240 = r0_;
    r0_.w = vec4(dot(_e238.xyz, _e240.xyz)).w;
    let _e249 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e249.wwww.w))).w;
    let _e259 = r0_;
    let _e262 = r0_;
    let _e263 = (_e259.wwww * _e262);
    o7_.x = _e263.x;
    o7_.y = _e263.y;
    o7_.z = _e263.z;
    let _e272 = r1_;
    let _e276 = c[2];
    r0_ = (_e272.yyyy * _e276);
    let _e280 = r1_;
    o4_.x = _e280.x;
    o4_.y = _e280.y;
    o4_.z = _e280.z;
    let _e289 = r1_;
    let _e293 = c[1];
    let _e295 = r0_;
    r0_ = ((_e289.xxxx * _e293) + _e295);
    let _e300 = r1_;
    let _e304 = c[3];
    let _e306 = r0_;
    r0_ = ((_e300.zzzz * _e304) + _e306);
    let _e311 = r0_;
    let _e314 = c[4];
    r0_ = (_e311 + _e314);
    let _e319 = c[12];
    let _e322 = r0_;
    let _e326 = r0_;
    o0_.x = ((_e319.xxxx * -(_e322.wwww)) + _e326.xxxx).x;
    let _e335 = c[12];
    let _e338 = r0_;
    let _e341 = r0_;
    o0_.y = ((_e335.yyyy * _e338.wwww) + _e341.yyyy).y;
    let _e349 = r0_;
    o0_.z = _e349.z;
    o0_.w = _e349.w;
    let _e356 = r0_;
    let _e357 = _e356.zwzw;
    o1_.x = _e357.x;
    o1_.y = _e357.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e371 = v1_;
    o3_.w = _e371.wwww.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o6_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    o7_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e409 = o0_;
    let _e411 = o1_;
    let _e413 = o2_;
    let _e415 = o3_;
    let _e417 = o4_;
    let _e419 = o5_;
    let _e421 = o6_;
    let _e423 = o7_;
    let _e425 = o8_;
    return Output(_e409, _e411, _e413, _e415, _e417, _e419, _e421, _e423, _e425);
}
