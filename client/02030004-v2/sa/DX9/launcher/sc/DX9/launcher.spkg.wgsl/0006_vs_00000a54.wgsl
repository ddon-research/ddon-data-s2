struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
}

var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;

@vertex 
fn main() -> Output {
    let _e4 = vec4<f32>(-1f, 1f, 0f, 0f);
    r0_.x = _e4.x;
    r0_.y = _e4.y;
    r0_.z = _e4.z;
    let _e14 = c[1];
    let _e17 = r0_;
    let _e20 = r0_;
    o0_ = ((_e14.xyxx * _e17.xyzz) + _e20.zzzy);
    let _e26 = o0_;
    return Output(_e26);
}
