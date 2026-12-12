struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    r0_.x = vec4((1f / _e5.wwww.w)).x;
    let _e15 = r0_;
    let _e18 = v1_;
    let _e19 = (_e15.xxxx * _e18);
    r0_.x = _e19.x;
    r0_.y = _e19.y;
    let _e26 = v0_;
    r0_.z = vec4((1f / _e26.wwww.w)).z;
    let _e36 = v0_;
    let _e38 = r0_;
    let _e41 = r0_;
    let _e44 = ((_e36 * _e38.zzzz) + -(_e41));
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    let _e51 = r0_;
    let _e54 = c[1];
    let _e56 = (_e51 * _e54.zwzw);
    r0_.x = _e56.x;
    r0_.y = _e56.y;
    let _e63 = r0_;
    let _e77 = ((_e63 * vec4<f32>(4f, 0.5019608f, 1f, 0f).xxxx) + vec4<f32>(4f, 0.5019608f, 1f, 0f).yyyy);
    oC0_.x = _e77.x;
    oC0_.y = _e77.y;
    let _e84 = v0_;
    let _e98 = ((_e84.zzzz * vec4<f32>(4f, 0.5019608f, 1f, 0f)) + vec4<f32>(4f, 0.5019608f, 1f, 0f).xywz);
    oC0_.z = _e98.z;
    oC0_.w = _e98.w;
    let _e105 = oC0_;
    return Output(_e105);
}
