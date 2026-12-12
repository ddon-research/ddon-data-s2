struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[1];
    r0_ = _e4;
    let _e7 = v0_;
    let _e9 = r0_;
    let _e12 = c[2];
    r0_ = ((_e7 * _e9) + _e12);
    let _e17 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e17.xxxx.w))).x;
    let _e27 = r0_;
    oC0_.x = vec4((1f / _e27.xxxx.w)).x;
    let _e37 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e37.yyyy.w))).x;
    let _e47 = r0_;
    oC0_.y = vec4((1f / _e47.xxxx.w)).y;
    let _e57 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e57.zzzz.w))).x;
    let _e67 = r0_;
    oC0_.w = _e67.wwww.w;
    let _e73 = r0_;
    oC0_.z = vec4((1f / _e73.xxxx.w)).z;
    let _e83 = oC0_;
    return Output(_e83);
}
