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
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    let _e6 = _e5.zwzw;
    let _e11 = textureSample(t0_, s0_, _e6.xy);
    r0_ = _e11;
    let _e14 = r0_;
    let _e16 = r0_;
    let _e17 = (_e14 * _e16);
    r0_.x = _e17.x;
    r0_.y = _e17.y;
    r0_.z = _e17.z;
    let _e26 = v0_;
    let _e31 = textureSample(t0_, s0_, _e26.xy);
    r1_ = _e31;
    let _e34 = r1_;
    let _e36 = r1_;
    let _e38 = r0_;
    let _e40 = ((_e34 * _e36) + _e38);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    r0_.z = _e40.z;
    let _e49 = v1_;
    let _e54 = textureSample(t0_, s0_, _e49.xy);
    r1_ = _e54;
    let _e57 = r1_;
    let _e59 = r1_;
    let _e61 = r0_;
    let _e63 = ((_e57 * _e59) + _e61);
    r0_.x = _e63.x;
    r0_.y = _e63.y;
    r0_.z = _e63.z;
    let _e72 = v1_;
    let _e73 = _e72.zwzw;
    let _e78 = textureSample(t0_, s0_, _e73.xy);
    r1_ = _e78;
    let _e81 = r1_;
    let _e83 = r1_;
    let _e85 = r0_;
    let _e87 = ((_e81 * _e83) + _e85);
    r0_.x = _e87.x;
    r0_.y = _e87.y;
    r0_.z = _e87.z;
    let _e96 = r0_;
    let _e103 = (_e96 * vec4<f32>(0.25f, 1f, 0f, 0f).xxxx);
    r0_.x = _e103.x;
    r0_.y = _e103.y;
    r0_.z = _e103.z;
    let _e112 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e112.xxxx.w))).x;
    let _e122 = r0_;
    oC0_.x = vec4((1f / _e122.xxxx.w)).x;
    let _e132 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e132.yyyy.w))).x;
    let _e142 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e142.zzzz.w))).y;
    let _e152 = r0_;
    oC0_.z = vec4((1f / _e152.yyyy.w)).z;
    let _e162 = r0_;
    oC0_.y = vec4((1f / _e162.xxxx.w)).y;
    oC0_.w = vec4<f32>(0.25f, 1f, 0f, 0f).yyyy.w;
    let _e181 = oC0_;
    return Output(_e181);
}
