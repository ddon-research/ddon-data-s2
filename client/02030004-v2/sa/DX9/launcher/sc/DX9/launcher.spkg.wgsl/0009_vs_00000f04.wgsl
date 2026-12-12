struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    r0_.x = vec4(log2(abs(_e7.xxxx.w))).x;
    let _e17 = v1_;
    r0_.y = vec4(log2(abs(_e17.yyyy.w))).y;
    let _e27 = v1_;
    r0_.z = vec4(log2(abs(_e27.zzzz.w))).z;
    let _e37 = r0_;
    let _e44 = (_e37 * vec4<f32>(2.2f, 1f, 0f, 0f).xxxx);
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    r0_.z = _e44.z;
    let _e53 = r0_;
    o1_.x = vec4(exp2(_e53.xxxx.w)).x;
    let _e62 = r0_;
    o1_.y = vec4(exp2(_e62.yyyy.w)).y;
    let _e71 = r0_;
    o1_.z = vec4(exp2(_e71.zzzz.w)).z;
    let _e81 = c[2];
    let _e83 = v0_;
    r0_ = (_e81 * _e83.yyyy);
    let _e88 = v0_;
    let _e92 = c[1];
    let _e94 = r0_;
    r0_ = ((_e88.xxxx * _e92) + _e94);
    let _e99 = v0_;
    let _e103 = c[3];
    let _e105 = r0_;
    r0_ = ((_e99.zzzz * _e103) + _e105);
    let _e110 = r0_;
    let _e113 = c[4];
    r0_ = (_e110 + _e113);
    let _e118 = c[5];
    let _e121 = r0_;
    let _e125 = r0_;
    o0_.x = ((_e118.xxxx * -(_e121.wwww)) + _e125.xxxx).x;
    let _e134 = c[5];
    let _e137 = r0_;
    let _e140 = r0_;
    o0_.y = ((_e134.yyyy * _e137.wwww) + _e140.yyyy).y;
    let _e148 = r0_;
    o0_.z = _e148.z;
    o0_.w = _e148.w;
    let _e155 = v1_;
    o1_.w = _e155.wwww.w;
    let _e167 = v2_;
    o2_ = (vec4<f32>(2.2f, 1f, 0f, 0f).yyzz * _e167.xyxx);
    let _e172 = o0_;
    let _e174 = o1_;
    let _e176 = o2_;
    return Output(_e172, _e174, _e176);
}
