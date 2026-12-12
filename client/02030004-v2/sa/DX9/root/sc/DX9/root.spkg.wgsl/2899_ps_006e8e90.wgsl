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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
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
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    r0_ = (_e25 * _e27);
    let _e32 = c[2];
    r1_ = _e32;
    let _e35 = r0_;
    let _e37 = r1_;
    let _e40 = c[3];
    r0_ = ((_e35 * _e37) + _e40);
    let _e45 = v1_;
    let _e46 = _e45.zwzw;
    let _e51 = textureSample(t1_, s1_, _e46.xy);
    r1_ = _e51;
    let _e54 = r0_;
    let _e57 = r1_;
    r1_.y = (_e54.wwww * _e57.xxxx).y;
    let _e64 = r0_;
    let _e67 = r1_;
    let _e72 = c[1];
    r0_.w = ((_e64.wwww * -(_e67.xxxx)) + _e72.xxxx).w;
    let _e80 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e80.wwww >= vec4(0f)));
    let _e100 = r2_;
    if ((((_e100.x < 0f) || (_e100.y < 0f)) || (_e100.z < 0f)) || (_e100.w < 0f)) {
        discard;
    }
    let _e114 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e114.xxxx.w))).x;
    let _e124 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e124.yyyy.w))).y;
    let _e134 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e134.zzzz.w))).z;
    let _e144 = r0_;
    oC0_.x = vec4((1f / _e144.xxxx.w)).x;
    let _e154 = r0_;
    oC0_.y = vec4((1f / _e154.yyyy.w)).y;
    let _e164 = r0_;
    oC0_.z = vec4((1f / _e164.zzzz.w)).z;
    let _e174 = r1_;
    oC0_.w = _e174.yyyy.w;
    let _e180 = oC0_;
    return Output(_e180);
}
