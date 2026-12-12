struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    r0_.x = vec4<f32>(-10f, 0f, 1f, 0f).xxxx.x;
    let _e14 = r0_;
    let _e18 = c[1];
    r0_.x = (_e14.xxxx + _e18.xxxx).x;
    let _e25 = v1_;
    let _e30 = textureSample(t0_, s0_, _e25.xy);
    r1_ = _e30;
    let _e33 = r1_;
    r2_ = ((_e33.xxxx * vec4<f32>(-10f, 0f, 1f, 0f).yyyz) + vec4<f32>(-10f, 0f, 1f, 0f).zzzy);
    let _e51 = r0_;
    let _e56 = r2_;
    let _e58 = r1_;
    r0_ = select(_e58, _e56, (-(abs(_e51.xxxx)) >= vec4(0f)));
    let _e65 = r0_;
    let _e67 = v0_;
    r0_ = (_e65 * _e67);
    let _e71 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e71.xxxx.w))).x;
    let _e81 = r0_;
    oC0_.x = vec4((1f / _e81.xxxx.w)).x;
    let _e91 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e91.yyyy.w))).x;
    let _e101 = r0_;
    oC0_.y = vec4((1f / _e101.xxxx.w)).y;
    let _e111 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e111.zzzz.w))).x;
    let _e121 = r0_;
    oC0_.w = _e121.wwww.w;
    let _e127 = r0_;
    oC0_.z = vec4((1f / _e127.xxxx.w)).z;
    let _e137 = oC0_;
    return Output(_e137);
}
