struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v1_;
    let _e23 = ((_e9 * vec4<f32>(2f, -1f, 1.001f, -0f).xxxx) + vec4<f32>(2f, -1f, 1.001f, -0f).yyyy);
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
    o3_.x = _e93.x;
    o3_.y = _e93.y;
    o3_.z = _e93.z;
    let _e108 = v3_;
    let _e110 = (vec4<f32>(2f, -1f, 1.001f, -0f).zzzz + -(_e108));
    r0_.x = _e110.x;
    r0_.y = _e110.y;
    r0_.z = _e110.z;
    let _e119 = r0_;
    r0_.x = vec4((1f / _e119.xxxx.w)).x;
    let _e129 = r0_;
    let _e132 = v3_;
    r0_.x = (_e129.xxxx * _e132.xxxx).x;
    let _e139 = r0_;
    r1_.x = vec4(log2(abs(_e139.xxxx.w))).x;
    let _e149 = r0_;
    r0_.x = vec4((1f / _e149.yyyy.w)).x;
    let _e159 = r0_;
    r0_.y = vec4((1f / _e159.zzzz.w)).y;
    let _e169 = r0_;
    let _e171 = v3_;
    let _e173 = (_e169 * _e171.yzzw);
    r0_.x = _e173.x;
    r0_.y = _e173.y;
    let _e180 = r0_;
    r1_.z = vec4(log2(abs(_e180.yyyy.w))).z;
    let _e190 = r0_;
    r1_.y = vec4(log2(abs(_e190.xxxx.w))).y;
    let _e200 = r1_;
    let _e207 = (_e200 * vec4<f32>(2.2f, 0f, 0f, 0f).xxxx);
    r0_.x = _e207.x;
    r0_.y = _e207.y;
    r0_.z = _e207.z;
    let _e216 = r0_;
    o2_.x = vec4(exp2(_e216.xxxx.w)).x;
    let _e225 = r0_;
    o2_.y = vec4(exp2(_e225.yyyy.w)).y;
    let _e234 = r0_;
    o2_.z = vec4(exp2(_e234.zzzz.w)).z;
    let _e243 = v0_;
    r0_ = ((_e243.xyzx * -(vec4<f32>(2f, -1f, 1.001f, -0f).yyyw)) + -(vec4<f32>(2f, -1f, 1.001f, -0f).wwwy));
    let _e264 = c[6];
    let _e266 = r0_;
    r1_.x = vec4(dot(_e264, _e266)).x;
    let _e273 = r1_;
    let _e277 = c[2];
    r1_ = (_e273.xxxx * _e277);
    let _e282 = c[5];
    let _e284 = r0_;
    r2_.x = vec4(dot(_e282, _e284)).x;
    let _e292 = c[7];
    let _e294 = r0_;
    r0_.x = vec4(dot(_e292, _e294)).x;
    let _e301 = r2_;
    let _e305 = c[1];
    let _e307 = r1_;
    r1_ = ((_e301.xxxx * _e305) + _e307);
    let _e312 = r0_;
    let _e316 = c[3];
    let _e318 = r1_;
    r0_ = ((_e312.xxxx * _e316) + _e318);
    let _e323 = r0_;
    let _e326 = c[4];
    r0_ = (_e323 + _e326);
    let _e331 = c[8];
    let _e334 = r0_;
    let _e338 = r0_;
    o0_.x = ((_e331.xxxx * -(_e334.wwww)) + _e338.xxxx).x;
    let _e347 = c[8];
    let _e350 = r0_;
    let _e353 = r0_;
    o0_.y = ((_e347.yyyy * _e350.wwww) + _e353.yyyy).y;
    let _e361 = r0_;
    o0_.z = _e361.z;
    o0_.w = _e361.w;
    let _e368 = r0_;
    let _e369 = _e368.zwzw;
    o1_.x = _e369.x;
    o1_.y = _e369.y;
    let _e376 = v3_;
    o2_.w = _e376.wwww.w;
    let _e382 = v1_;
    o3_.w = _e382.wwww.w;
    o4_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).wyww);
    o5_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).ywww);
    let _e404 = v2_;
    o6_ = _e404.xyxy;
    let _e408 = o0_;
    let _e410 = o1_;
    let _e412 = o2_;
    let _e414 = o3_;
    let _e416 = o4_;
    let _e418 = o5_;
    let _e420 = o6_;
    return Output(_e408, _e410, _e412, _e414, _e416, _e418, _e420);
}
