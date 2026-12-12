struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_.x = vec4((1f / _e3.yyyy.w)).x;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_.x = (_e13.xxxx * _e16.xxxx).x;
    let _e23 = r0_;
    let _e30 = (_e23.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e30.x;
    r0_.y = _e30.y;
    r0_.z = _e30.z;
    let _e39 = r0_;
    let _e40 = fract(_e39);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    r0_.z = _e40.z;
    let _e49 = r0_;
    let _e59 = r0_;
    let _e61 = ((_e49.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e59);
    oC0_.x = _e61.x;
    oC0_.y = _e61.y;
    oC0_.z = _e61.z;
    let _e71 = c[1];
    oC0_.w = _e71.yyyy.w;
    let _e77 = oC0_;
    return Output(_e77);
}
