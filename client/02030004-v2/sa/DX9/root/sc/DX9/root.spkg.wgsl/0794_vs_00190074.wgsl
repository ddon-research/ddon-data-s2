struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    r0_.x = vec4<f32>(0.75f, 0f, 1f, 0f).xxxx.x;
    let _e13 = c[1];
    let _e15 = r0_;
    let _e19 = v0_;
    let _e21 = ((_e13 * -(_e15.xxxx)) + _e19);
    o1_.z = _e21.z;
    o1_.w = _e21.w;
    let _e29 = c[2];
    let _e33 = v0_;
    o0_.x = (-(_e29.xxxx) + _e33.xxxx).x;
    let _e41 = c[2];
    let _e44 = v0_;
    o0_.y = (_e41.yyyy + _e44.yyyy).y;
    let _e55 = vec4<f32>(0.75f, 0f, 1f, 0f).xyyz;
    o0_.z = _e55.z;
    o0_.w = _e55.w;
    let _e62 = v0_;
    let _e63 = _e62.zwzw;
    o1_.x = _e63.x;
    o1_.y = _e63.y;
    let _e70 = o0_;
    let _e72 = o1_;
    return Output(_e70, _e72);
}
