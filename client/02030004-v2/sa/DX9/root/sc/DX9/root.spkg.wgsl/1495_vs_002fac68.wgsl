struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    r0_.x = vec4<f32>(0.5f, 0f, 1f, 0f).xxxx.x;
    let _e13 = c[1];
    let _e16 = r0_;
    let _e19 = v0_;
    o1_.z = ((_e13.zzzz * _e16.xxxx) + _e19.zzzz).z;
    let _e28 = c[1];
    let _e31 = r0_;
    let _e35 = v0_;
    let _e38 = ((_e28.zwzw * -(_e31.xxxx)) + _e35.zwzw);
    o1_.x = _e38.x;
    o1_.y = _e38.y;
    o1_.w = _e38.w;
    let _e48 = c[1];
    let _e51 = r0_;
    let _e55 = v0_;
    o2_.x = ((_e48.zzzz * -(_e51.xxxx)) + _e55.zzzz).x;
    let _e64 = c[1];
    let _e67 = r0_;
    let _e70 = v0_;
    let _e73 = ((_e64.xwzw * _e67.xxxx) + _e70.xwzw);
    o2_.y = _e73.y;
    o2_.z = _e73.z;
    o2_.w = _e73.w;
    let _e83 = c[2];
    let _e87 = v0_;
    o0_.x = (-(_e83.xxxx) + _e87.xxxx).x;
    let _e95 = c[2];
    let _e98 = v0_;
    o0_.y = (_e95.yyyy + _e98.yyyy).y;
    let _e109 = vec4<f32>(0.5f, 0f, 1f, 0f).xyyz;
    o0_.z = _e109.z;
    o0_.w = _e109.w;
    let _e116 = o0_;
    let _e118 = o1_;
    let _e120 = o2_;
    return Output(_e116, _e118, _e120);
}
