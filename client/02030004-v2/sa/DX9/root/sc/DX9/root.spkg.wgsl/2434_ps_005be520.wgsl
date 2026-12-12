struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(6) 
var t3_: texture_2d<f32>;
@group(1) @binding(7) 
var s3_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t1_, s1_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = v0_;
    let _e28 = textureSample(t0_, s0_, _e23.xy);
    r1_ = _e28;
    let _e31 = r1_;
    let _e33 = r1_;
    let _e35 = r0_;
    let _e37 = ((_e31 * _e33) + _e35);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = v0_;
    let _e51 = textureSample(t2_, s2_, _e46.xy);
    r1_ = _e51;
    let _e54 = r1_;
    let _e56 = r1_;
    let _e58 = r0_;
    let _e60 = ((_e54 * _e56) + _e58);
    r0_.x = _e60.x;
    r0_.y = _e60.y;
    r0_.z = _e60.z;
    let _e69 = v0_;
    let _e74 = textureSample(t3_, s3_, _e69.xy);
    r1_ = _e74;
    let _e77 = r1_;
    let _e79 = r1_;
    let _e81 = r0_;
    let _e83 = ((_e77 * _e79) + _e81);
    r0_.x = _e83.x;
    r0_.y = _e83.y;
    r0_.z = _e83.z;
    let _e92 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e92.xxxx.w))).x;
    let _e102 = r0_;
    oC0_.x = vec4((1f / _e102.xxxx.w)).x;
    let _e112 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e112.yyyy.w))).x;
    let _e122 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e122.zzzz.w))).y;
    let _e132 = r0_;
    oC0_.z = vec4((1f / _e132.yyyy.w)).z;
    let _e142 = r0_;
    oC0_.y = vec4((1f / _e142.xxxx.w)).y;
    oC0_.w = vec4<f32>(1f, 0f, 0f, 0f).xxxx.w;
    let _e161 = oC0_;
    return Output(_e161);
}
