struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_ = (_e13.yyyy * _e16);
    let _e21 = c[2];
    r1_ = _e21;
    let _e24 = r0_;
    let _e26 = r1_;
    let _e29 = c[3];
    r0_ = ((_e24 * _e26) + _e29);
    let _e34 = r0_;
    r1_.x = vec4(dot(_e34.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e49 = c[4];
    let _e51 = r1_;
    let _e54 = r0_;
    r2_ = mix(_e54, _e51.xxxx, _e49);
    let _e58 = r2_;
    let _e63 = c[1];
    r0_.x = (-(_e58.wwww) + _e63.xxxx).x;
    let _e70 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e70.xxxx >= vec4(0f)));
    let _e90 = r0_;
    if ((((_e90.x < 0f) || (_e90.y < 0f)) || (_e90.z < 0f)) || (_e90.w < 0f)) {
        discard;
    }
    let _e104 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e104.xxxx.w))).x;
    let _e114 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e114.yyyy.w))).y;
    let _e124 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e124.zzzz.w))).z;
    let _e134 = r0_;
    oC0_.x = vec4((1f / _e134.xxxx.w)).x;
    let _e144 = r0_;
    oC0_.y = vec4((1f / _e144.yyyy.w)).y;
    let _e154 = r0_;
    oC0_.z = vec4((1f / _e154.zzzz.w)).z;
    let _e164 = r2_;
    oC0_.w = _e164.wwww.w;
    let _e170 = oC0_;
    return Output(_e170);
}
