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
var<private> r2_: vec4<f32>;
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
    let _e49 = r0_;
    r1_.x = max(_e46.xxxx, _e49.yyyy).x;
    let _e56 = r1_;
    let _e59 = r0_;
    r2_.x = max(_e56.xxxx, _e59.zzzz).x;
    let _e66 = r2_;
    r0_.w = (_e66.xxxx + vec4<f32>(-1f, 1f, 0.01f, 0f).xxxx).w;
    let _e79 = r2_;
    r1_.x = vec4((1f / _e79.xxxx.w)).x;
    let _e89 = r0_;
    let _e92 = r1_;
    r0_.w = select(vec4<f32>(-1f, 1f, 0.01f, 0f).yyyy, _e92.xxxx, (_e89.wwww >= vec4(0f))).w;
    let _e108 = r0_;
    r1_.x = max(_e108.wwww, vec4<f32>(-1f, 1f, 0.01f, 0f).zzzz).x;
    let _e121 = r0_;
    let _e123 = r1_;
    let _e125 = (_e121 * _e123.xxxx);
    r0_.x = _e125.x;
    r0_.y = _e125.y;
    r0_.z = _e125.z;
    let _e134 = r1_;
    oC0_.w = _e134.xxxx.w;
    let _e140 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e140.xxxx.w))).x;
    let _e150 = r0_;
    oC0_.x = vec4((1f / _e150.xxxx.w)).x;
    let _e160 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e160.yyyy.w))).x;
    let _e170 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e170.zzzz.w))).y;
    let _e180 = r0_;
    oC0_.z = vec4((1f / _e180.yyyy.w)).z;
    let _e190 = r0_;
    oC0_.y = vec4((1f / _e190.xxxx.w)).y;
    let _e200 = oC0_;
    return Output(_e200);
}
