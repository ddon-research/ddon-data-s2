struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e11.xxxx.w))).x;
    let _e21 = r0_;
    oC0_.x = vec4((1f / _e21.xxxx.w)).x;
    let _e31 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e31.yyyy.w))).x;
    let _e41 = r0_;
    oC0_.y = vec4((1f / _e41.xxxx.w)).y;
    let _e51 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e51.zzzz.w))).x;
    let _e61 = r0_;
    oC0_.w = _e61.wwww.w;
    let _e67 = r0_;
    oC0_.z = vec4((1f / _e67.xxxx.w)).z;
    let _e77 = oC0_;
    return Output(_e77);
}
