struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[1];
    let _e9 = v1_;
    oC0_.w = (_e6.wwww * _e9.xxxx).w;
    let _e16 = v0_;
    let _e21 = textureSample(t0_, s0_, _e16.xy);
    r0_ = _e21;
    let _e24 = r0_;
    let _e27 = c[2];
    let _e30 = (_e24 + -(_e27.xxxx));
    r0_.x = _e30.x;
    r0_.y = _e30.y;
    r0_.z = _e30.z;
    let _e39 = r0_;
    let _e46 = max(_e39, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e46.x;
    r1_.y = _e46.y;
    r1_.z = _e46.z;
    let _e55 = v0_;
    let _e56 = _e55.zwzw;
    let _e61 = textureSample(t0_, s0_, _e56.xy);
    r0_ = _e61;
    let _e64 = r0_;
    let _e67 = c[2];
    let _e70 = (_e64 + -(_e67.xxxx));
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    r0_.z = _e70.z;
    let _e79 = r0_;
    let _e86 = max(_e79, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e86.x;
    r2_.y = _e86.y;
    r2_.z = _e86.z;
    let _e95 = r1_;
    let _e97 = r2_;
    let _e98 = (_e95 + _e97);
    r0_.x = _e98.x;
    r0_.y = _e98.y;
    r0_.z = _e98.z;
    let _e107 = r0_;
    let _e110 = c[1];
    let _e111 = (_e107 * _e110);
    r0_.x = _e111.x;
    r0_.y = _e111.y;
    r0_.z = _e111.z;
    let _e120 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e120.xxxx.w))).x;
    let _e130 = r0_;
    oC0_.x = vec4((1f / _e130.xxxx.w)).x;
    let _e140 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e140.yyyy.w))).x;
    let _e150 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e150.zzzz.w))).y;
    let _e160 = r0_;
    oC0_.z = vec4((1f / _e160.yyyy.w)).z;
    let _e170 = r0_;
    oC0_.y = vec4((1f / _e170.xxxx.w)).y;
    let _e180 = oC0_;
    return Output(_e180);
}
