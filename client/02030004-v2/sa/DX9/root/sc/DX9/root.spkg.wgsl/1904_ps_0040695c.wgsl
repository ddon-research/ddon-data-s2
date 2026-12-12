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
    let _e6 = v0_;
    let _e8 = (_e4 + -(_e6));
    r0_.x = _e8.x;
    r0_.y = _e8.y;
    r0_.z = _e8.z;
    let _e17 = r0_;
    let _e19 = r0_;
    r0_.x = vec4(dot(_e17.xyz, _e19.xyz)).x;
    let _e28 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e28.xxxx.w))).x;
    let _e38 = r0_;
    r0_.x = vec4((1f / _e38.xxxx.w)).x;
    let _e48 = r0_;
    let _e52 = c[1];
    r0_.x = (_e48.xxxx * _e52.wwww).x;
    let _e59 = r0_;
    let _e62 = r0_;
    oC0_.y = (_e59.xxxx * _e62.xxxx).y;
    let _e69 = r0_;
    oC0_.x = _e69.xxxx.x;
    let _e79 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e79.z;
    oC0_.w = _e79.w;
    let _e86 = oC0_;
    return Output(_e86);
}
