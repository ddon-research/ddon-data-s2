struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = r0_;
    r0_.w = vec4((1f / _e23.wwww.w)).w;
    let _e33 = r0_;
    let _e36 = r0_;
    let _e37 = (_e33.wwww * _e36);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = r0_;
    r1_.x = vec4(log2(abs(_e46.xxxx.w))).x;
    let _e56 = r0_;
    r1_.y = vec4(log2(abs(_e56.yyyy.w))).y;
    let _e66 = r0_;
    r1_.z = vec4(log2(abs(_e66.zzzz.w))).z;
    let _e76 = r1_;
    let _e79 = c[1];
    let _e81 = (_e76 * _e79.wwww);
    r0_.x = _e81.x;
    r0_.y = _e81.y;
    r0_.z = _e81.z;
    let _e90 = r0_;
    r1_.x = vec4(exp2(_e90.xxxx.w)).x;
    let _e99 = r0_;
    r1_.y = vec4(exp2(_e99.yyyy.w)).y;
    let _e108 = r0_;
    r1_.z = vec4(exp2(_e108.zzzz.w)).z;
    let _e117 = r1_;
    let _e120 = c[2];
    let _e121 = (_e117 * _e120);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e130.xxxx.w))).x;
    let _e140 = r0_;
    oC0_.x = vec4((1f / _e140.xxxx.w)).x;
    let _e150 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e150.yyyy.w))).x;
    let _e160 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e160.zzzz.w))).y;
    let _e170 = r0_;
    oC0_.z = vec4((1f / _e170.yyyy.w)).z;
    let _e180 = r0_;
    oC0_.y = vec4((1f / _e180.xxxx.w)).y;
    let _e191 = c[2];
    oC0_.w = _e191.wwww.w;
    let _e197 = oC0_;
    return Output(_e197);
}
