struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o3_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e22 = ((_e7.xyxw * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyzw) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzyw);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e34 = c[8];
    o3_.x = vec4(dot(_e31.xyz, _e34.xyww.xyz)).x;
    let _e44 = r0_;
    let _e47 = c[9];
    o3_.y = vec4(dot(_e44.xyz, _e47.xyww.xyz)).y;
    let _e57 = r0_;
    let _e60 = c[10];
    o3_.z = vec4(dot(_e57.xyz, _e60.xyww.xyz)).z;
    let _e70 = r0_;
    let _e73 = c[11];
    o3_.w = vec4(dot(_e70.xyz, _e73.xyww.xyz)).w;
    let _e89 = v2_;
    let _e91 = (vec4<f32>(1.001f, 1f, 0f, 2.2f).xxxx + -(_e89));
    r0_.x = _e91.x;
    r0_.y = _e91.y;
    r0_.z = _e91.z;
    let _e100 = r0_;
    r0_.x = vec4((1f / _e100.xxxx.w)).x;
    let _e110 = r0_;
    let _e113 = v2_;
    r0_.x = (_e110.xxxx * _e113.xxxx).x;
    let _e120 = r0_;
    r1_.x = vec4(log2(abs(_e120.xxxx.w))).x;
    let _e130 = r0_;
    r0_.x = vec4((1f / _e130.yyyy.w)).x;
    let _e140 = r0_;
    r0_.y = vec4((1f / _e140.zzzz.w)).y;
    let _e150 = r0_;
    let _e152 = v2_;
    let _e154 = (_e150 * _e152.yzzw);
    r0_.x = _e154.x;
    r0_.y = _e154.y;
    let _e161 = r0_;
    r1_.z = vec4(log2(abs(_e161.yyyy.w))).z;
    let _e171 = r0_;
    r1_.y = vec4(log2(abs(_e171.xxxx.w))).y;
    let _e181 = r1_;
    let _e188 = (_e181 * vec4<f32>(1.001f, 1f, 0f, 2.2f).wwww);
    r0_.x = _e188.x;
    r0_.y = _e188.y;
    r0_.z = _e188.z;
    let _e197 = r0_;
    o2_.x = vec4(exp2(_e197.xxxx.w)).x;
    let _e206 = r0_;
    o2_.y = vec4(exp2(_e206.yyyy.w)).y;
    let _e215 = r0_;
    o2_.z = vec4(exp2(_e215.zzzz.w)).z;
    let _e224 = v0_;
    r0_ = ((_e224.xyzx * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyyz) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzy);
    let _e243 = c[6];
    let _e245 = r0_;
    r1_.x = vec4(dot(_e243, _e245)).x;
    let _e252 = r1_;
    let _e256 = c[2];
    r1_ = (_e252.xxxx * _e256);
    let _e261 = c[5];
    let _e263 = r0_;
    r2_.x = vec4(dot(_e261, _e263)).x;
    let _e271 = c[7];
    let _e273 = r0_;
    r0_.x = vec4(dot(_e271, _e273)).x;
    let _e280 = r2_;
    let _e284 = c[1];
    let _e286 = r1_;
    r1_ = ((_e280.xxxx * _e284) + _e286);
    let _e291 = r0_;
    let _e295 = c[3];
    let _e297 = r1_;
    r0_ = ((_e291.xxxx * _e295) + _e297);
    let _e302 = r0_;
    let _e305 = c[4];
    r0_ = (_e302 + _e305);
    let _e310 = c[13];
    let _e313 = r0_;
    let _e317 = r0_;
    o0_.x = ((_e310.xxxx * -(_e313.wwww)) + _e317.xxxx).x;
    let _e326 = c[13];
    let _e329 = r0_;
    let _e332 = r0_;
    o0_.y = ((_e326.yyyy * _e329.wwww) + _e332.yyyy).y;
    let _e340 = r0_;
    let _e344 = c[12];
    o0_.z = (_e340.zzzz + _e344.zzzz).z;
    let _e351 = r0_;
    o0_.w = _e351.wwww.w;
    let _e357 = r0_;
    let _e358 = _e357.zwzw;
    o1_.x = _e358.x;
    o1_.y = _e358.y;
    let _e365 = v2_;
    o2_.w = _e365.wwww.w;
    let _e371 = o0_;
    let _e373 = o1_;
    let _e375 = o2_;
    let _e377 = o3_;
    return Output(_e371, _e373, _e375, _e377);
}
