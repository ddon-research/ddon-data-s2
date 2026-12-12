struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = vec4(inverseSqrt(abs(_e3.xxxx.w))).x;
    let _e13 = r0_;
    oC0_.x = vec4((1f / _e13.xxxx.w)).x;
    let _e23 = v0_;
    r0_.x = vec4(inverseSqrt(abs(_e23.yyyy.w))).x;
    let _e33 = r0_;
    oC0_.y = vec4((1f / _e33.xxxx.w)).y;
    let _e43 = v0_;
    r0_.x = vec4(inverseSqrt(abs(_e43.zzzz.w))).x;
    let _e53 = r0_;
    oC0_.z = vec4((1f / _e53.xxxx.w)).z;
    let _e63 = v0_;
    oC0_.w = _e63.wwww.w;
    let _e69 = oC0_;
    return Output(_e69);
}
