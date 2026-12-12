struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main() -> Output {
    let _e2 = c[1];
    r0_.x = vec4(inverseSqrt(abs(_e2.xxxx.w))).x;
    let _e12 = r0_;
    oC0_.x = vec4((1f / _e12.xxxx.w)).x;
    let _e23 = c[1];
    r0_.x = vec4(inverseSqrt(abs(_e23.yyyy.w))).x;
    let _e33 = r0_;
    oC0_.y = vec4((1f / _e33.xxxx.w)).y;
    let _e44 = c[1];
    r0_.x = vec4(inverseSqrt(abs(_e44.zzzz.w))).x;
    let _e54 = r0_;
    oC0_.z = vec4((1f / _e54.xxxx.w)).z;
    let _e65 = c[1];
    oC0_.w = _e65.wwww.w;
    let _e71 = oC0_;
    return Output(_e71);
}
