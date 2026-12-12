struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    r0_.x = vec4((1f / _e4.yyyy.w)).x;
    let _e14 = r0_;
    let _e18 = c[2];
    r0_.x = (_e14.xxxx * _e18.xxxx).x;
    let _e31 = v0_;
    r0_.y = (vec4<f32>(1f, 0.5f, 0f, 0f).xxxx + _e31.xxxx).y;
    let _e38 = r0_;
    let _e47 = r0_;
    o1_.x = ((_e38.yyyy * vec4<f32>(1f, 0.5f, 0f, 0f).yyyy) + _e47.xxxx).x;
    let _e56 = c[2];
    r0_.x = vec4((1f / _e56.zzzz.w)).x;
    let _e66 = r0_;
    let _e70 = c[2];
    r0_.x = (_e66.xxxx * _e70.xxxx).x;
    let _e83 = v0_;
    r0_.y = (vec4<f32>(1f, 0.5f, 0f, 0f).xxxx + -(_e83.yyyy)).y;
    let _e91 = r0_;
    let _e100 = r0_;
    o1_.y = ((_e91.yyyy * vec4<f32>(1f, 0.5f, 0f, 0f).yyyy) + _e100.xxxx).y;
    let _e109 = c[1];
    let _e113 = v0_;
    o0_.x = (-(_e109.xxxx) + _e113.xxxx).x;
    let _e121 = c[1];
    let _e124 = v0_;
    o0_.y = (_e121.yyyy + _e124.yyyy).y;
    let _e135 = vec4<f32>(1f, 0.5f, 0f, 0f).xyzx;
    o0_.z = _e135.z;
    o0_.w = _e135.w;
    let _e146 = vec4<f32>(1f, 0.5f, 0f, 0f).zzzz;
    o1_.z = _e146.z;
    o1_.w = _e146.w;
    let _e153 = o0_;
    let _e155 = o1_;
    return Output(_e153, _e155);
}
