struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = vec4(dot(_e11.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).x;
    let _e25 = r0_;
    let _e30 = c[2];
    r0_.y = (-(_e25.xxxx) + _e30.wwww).y;
    let _e37 = r0_;
    let _e40 = r0_;
    oC0_.w = select(vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xxxx, _e40.xxxx, (_e37.yyyy >= vec4(0f))).w;
    let _e56 = v0_;
    let _e61 = textureSample(t1_, s1_, _e56.xy);
    r0_ = _e61;
    let _e64 = r0_;
    let _e66 = r0_;
    let _e67 = (_e64 * _e66);
    r0_.x = _e67.x;
    r0_.y = _e67.y;
    r0_.z = _e67.z;
    let _e76 = r0_;
    r0_.w = vec4((1f / _e76.wwww.w)).w;
    let _e86 = r0_;
    let _e89 = r0_;
    let _e90 = (_e86.wwww * _e89);
    r0_.x = _e90.x;
    r0_.y = _e90.y;
    r0_.z = _e90.z;
    let _e99 = r0_;
    let _e102 = c[1];
    let _e104 = (_e99 * _e102.wwww);
    r0_.x = _e104.x;
    r0_.y = _e104.y;
    r0_.z = _e104.z;
    let _e113 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e113.xxxx.w))).x;
    let _e123 = r0_;
    oC0_.x = vec4((1f / _e123.xxxx.w)).x;
    let _e133 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e133.yyyy.w))).x;
    let _e143 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e143.zzzz.w))).y;
    let _e153 = r0_;
    oC0_.z = vec4((1f / _e153.yyyy.w)).z;
    let _e163 = r0_;
    oC0_.y = vec4((1f / _e163.xxxx.w)).y;
    let _e173 = oC0_;
    return Output(_e173);
}
