struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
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
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v1_;
    let _e24 = ((_e9.xyxw * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyzw) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzyw);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    r0_.z = _e24.z;
    let _e33 = r0_;
    let _e36 = c[8];
    o3_.x = vec4(dot(_e33.xyz, _e36.xyww.xyz)).x;
    let _e46 = r0_;
    let _e49 = c[9];
    o3_.y = vec4(dot(_e46.xyz, _e49.xyww.xyz)).y;
    let _e65 = v2_;
    let _e67 = (vec4<f32>(1.001f, 1f, 0f, 2.2f).xxxx + -(_e65));
    r0_.x = _e67.x;
    r0_.y = _e67.y;
    r0_.z = _e67.z;
    let _e76 = r0_;
    r0_.x = vec4((1f / _e76.xxxx.w)).x;
    let _e86 = r0_;
    let _e89 = v2_;
    r0_.x = (_e86.xxxx * _e89.xxxx).x;
    let _e96 = r0_;
    r1_.x = vec4(log2(abs(_e96.xxxx.w))).x;
    let _e106 = r0_;
    r0_.x = vec4((1f / _e106.yyyy.w)).x;
    let _e116 = r0_;
    r0_.y = vec4((1f / _e116.zzzz.w)).y;
    let _e126 = r0_;
    let _e128 = v2_;
    let _e130 = (_e126 * _e128.yzzw);
    r0_.x = _e130.x;
    r0_.y = _e130.y;
    let _e137 = r0_;
    r1_.z = vec4(log2(abs(_e137.yyyy.w))).z;
    let _e147 = r0_;
    r1_.y = vec4(log2(abs(_e147.xxxx.w))).y;
    let _e157 = r1_;
    let _e164 = (_e157 * vec4<f32>(1.001f, 1f, 0f, 2.2f).wwww);
    r0_.x = _e164.x;
    r0_.y = _e164.y;
    r0_.z = _e164.z;
    let _e173 = r0_;
    o2_.x = vec4(exp2(_e173.xxxx.w)).x;
    let _e182 = r0_;
    o2_.y = vec4(exp2(_e182.yyyy.w)).y;
    let _e191 = r0_;
    o2_.z = vec4(exp2(_e191.zzzz.w)).z;
    let _e200 = v0_;
    r0_ = ((_e200.xyzx * vec4<f32>(1.001f, 1f, 0f, 2.2f).yyyz) + vec4<f32>(1.001f, 1f, 0f, 2.2f).zzzy);
    let _e219 = c[6];
    let _e221 = r0_;
    r1_.x = vec4(dot(_e219, _e221)).x;
    let _e228 = r1_;
    let _e232 = c[2];
    r1_ = (_e228.xxxx * _e232);
    let _e237 = c[5];
    let _e239 = r0_;
    r2_.x = vec4(dot(_e237, _e239)).x;
    let _e247 = c[7];
    let _e249 = r0_;
    r0_.x = vec4(dot(_e247, _e249)).x;
    let _e256 = r2_;
    let _e260 = c[1];
    let _e262 = r1_;
    r1_ = ((_e256.xxxx * _e260) + _e262);
    let _e267 = r0_;
    let _e271 = c[3];
    let _e273 = r1_;
    r0_ = ((_e267.xxxx * _e271) + _e273);
    let _e278 = r0_;
    let _e281 = c[4];
    r0_ = (_e278 + _e281);
    let _e286 = c[11];
    let _e289 = r0_;
    let _e293 = r0_;
    o0_.x = ((_e286.xxxx * -(_e289.wwww)) + _e293.xxxx).x;
    let _e302 = c[11];
    let _e305 = r0_;
    let _e308 = r0_;
    o0_.y = ((_e302.yyyy * _e305.wwww) + _e308.yyyy).y;
    let _e316 = r0_;
    let _e320 = c[10];
    o0_.z = (_e316.zzzz + _e320.zzzz).z;
    let _e327 = r0_;
    o0_.w = _e327.wwww.w;
    let _e333 = r0_;
    let _e334 = _e333.zwzw;
    o1_.x = _e334.x;
    o1_.y = _e334.y;
    let _e341 = v2_;
    o2_.w = _e341.wwww.w;
    let _e347 = v3_;
    let _e348 = _e347.xyxy;
    o3_.z = _e348.z;
    o3_.w = _e348.w;
    let _e355 = o0_;
    let _e357 = o1_;
    let _e359 = o2_;
    let _e361 = o3_;
    return Output(_e355, _e357, _e359, _e361);
}
