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
    let _e150 = r0_;
    let _e153 = c[10];
    o7_.z = vec4(dot(_e150.xyz, _e153.xyww.xyz)).z;
    let _e163 = r0_;
    let _e166 = c[11];
    o7_.w = vec4(dot(_e163.xyz, _e166.xyww.xyz)).w;
    let _e176 = v0_;
    r0_ = ((_e176.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e195 = c[6];
    let _e197 = r0_;
    r1_.y = vec4(dot(_e195, _e197)).y;
    let _e204 = r1_;
    let _e208 = c[2];
    r2_ = (_e204.yyyy * _e208);
    let _e213 = c[5];
    let _e215 = r0_;
    r1_.x = vec4(dot(_e213, _e215)).x;
    let _e223 = c[7];
    let _e225 = r0_;
    r1_.z = vec4(dot(_e223, _e225)).z;
    let _e232 = r1_;
    let _e236 = c[1];
    let _e238 = r2_;
    r0_ = ((_e232.xxxx * _e236) + _e238);
    let _e243 = r1_;
    o4_.x = _e243.x;
    o4_.y = _e243.y;
    o4_.z = _e243.z;
    let _e252 = r1_;
    let _e256 = c[3];
    let _e258 = r0_;
    r0_ = ((_e252.zzzz * _e256) + _e258);
    let _e263 = r0_;
    let _e266 = c[4];
    r0_ = (_e263 + _e266);
    let _e271 = c[12];
    let _e274 = r0_;
    let _e278 = r0_;
    o0_.x = ((_e271.xxxx * -(_e274.wwww)) + _e278.xxxx).x;
    let _e287 = c[12];
    let _e290 = r0_;
    let _e293 = r0_;
    o0_.y = ((_e287.yyyy * _e290.wwww) + _e293.yyyy).y;
    let _e301 = r0_;
    o0_.z = _e301.z;
    o0_.w = _e301.w;
    let _e308 = r0_;
    let _e309 = _e308.zwzw;
    o1_.x = _e309.x;
    o1_.y = _e309.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e323 = v1_;
    o3_.w = _e323.wwww.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o6_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e352 = o0_;
    let _e354 = o1_;
    let _e356 = o2_;
    let _e358 = o3_;
    let _e360 = o4_;
    let _e362 = o5_;
    let _e364 = o6_;
    let _e366 = o7_;
    return Output(_e352, _e354, _e356, _e358, _e360, _e362, _e364, _e366);
}
