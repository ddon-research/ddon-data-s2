struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = vec4(dot(_e3.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e18 = c[1];
    let _e20 = r0_;
    let _e23 = v0_;
    r1_ = mix(_e23, _e20.xxxx, _e18);
    let _e27 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e27.xxxx.w))).x;
    let _e37 = r0_;
    oC0_.x = vec4((1f / _e37.xxxx.w)).x;
    let _e47 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e47.yyyy.w))).x;
    let _e57 = r0_;
    oC0_.y = vec4((1f / _e57.xxxx.w)).y;
    let _e67 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e67.zzzz.w))).x;
    let _e77 = r1_;
    oC0_.w = _e77.wwww.w;
    let _e83 = r0_;
    oC0_.z = vec4((1f / _e83.xxxx.w)).z;
    let _e93 = oC0_;
    return Output(_e93);
}
