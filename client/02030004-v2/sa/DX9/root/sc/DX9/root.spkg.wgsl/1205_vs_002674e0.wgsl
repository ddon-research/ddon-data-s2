struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v0_;
    r0_.z = _e9.zzzz.z;
    let _e15 = r0_;
    let _e18 = v3_;
    o0_.z = (_e15.zzzz + _e18.xxxx).z;
    let _e31 = v3_;
    r0_.x = (vec4<f32>(32768f, 2f, -1f, 0.00390625f).xxxx + _e31.yyyy).x;
    let _e38 = r0_;
    r0_.x = (_e38.xxxx * vec4<f32>(32768f, 2f, -1f, 0.00390625f).wwww).x;
    let _e51 = r0_;
    let _e54 = v1_;
    let _e55 = (_e51.xxxx * _e54);
    o1_.x = _e55.x;
    o1_.y = _e55.y;
    o1_.z = _e55.z;
    let _e65 = c[2];
    let _e67 = v0_;
    let _e68 = (_e65 * _e67);
    r0_.x = _e68.x;
    r0_.y = _e68.y;
    let _e75 = r0_;
    r0_.x = ((_e75.xxxx * vec4<f32>(32768f, 2f, -1f, 0.00390625f).yyyy) + vec4<f32>(32768f, 2f, -1f, 0.00390625f).zzzz).x;
    r1_.y = vec4<f32>(32768f, 2f, -1f, 0.00390625f).yyyy.y;
    let _e104 = r0_;
    let _e107 = r1_;
    let _e111 = c[1];
    r0_.y = ((_e104.yyyy * _e107.yyyy) + _e111.yyyy).y;
    let _e119 = r0_;
    o0_.y = (_e119.yyyy + -(vec4<f32>(32768f, 2f, -1f, 0.00390625f).zzzz)).y;
    let _e133 = r0_;
    let _e137 = c[1];
    o0_.x = (_e133.xxxx + -(_e137.xxxx)).x;
    o0_.w = -(vec4<f32>(32768f, 2f, -1f, 0.00390625f).zzzz).w;
    let _e155 = v1_;
    o1_.w = _e155.wwww.w;
    let _e167 = v2_;
    o2_ = (vec4<f32>(0.00024414063f, 0f, 0f, 0f).xxyy * _e167.xyxx);
    let _e172 = o0_;
    let _e174 = o1_;
    let _e176 = o2_;
    return Output(_e172, _e174, _e176);
}
