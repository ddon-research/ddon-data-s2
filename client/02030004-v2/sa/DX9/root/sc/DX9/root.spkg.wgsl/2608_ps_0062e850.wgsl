struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = c[2];
    let _e19 = (_e13 + -(_e16.xxxx));
    r0_.x = _e19.x;
    r0_.y = _e19.y;
    r0_.z = _e19.z;
    let _e28 = r0_;
    let _e35 = max(_e28, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e35.x;
    r1_.y = _e35.y;
    r1_.z = _e35.z;
    let _e44 = v0_;
    let _e45 = _e44.zwzw;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r0_ = _e50;
    let _e53 = r0_;
    let _e56 = c[2];
    let _e59 = (_e53 + -(_e56.xxxx));
    r0_.x = _e59.x;
    r0_.y = _e59.y;
    r0_.z = _e59.z;
    let _e68 = r0_;
    let _e75 = max(_e68, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e75.x;
    r2_.y = _e75.y;
    r2_.z = _e75.z;
    let _e84 = r1_;
    let _e86 = r2_;
    let _e87 = (_e84 + _e86);
    r0_.x = _e87.x;
    r0_.y = _e87.y;
    r0_.z = _e87.z;
    let _e96 = r0_;
    let _e99 = c[1];
    let _e100 = (_e96 * _e99);
    r0_.x = _e100.x;
    r0_.y = _e100.y;
    r0_.z = _e100.z;
    let _e109 = r0_;
    let _e111 = v1_;
    let _e113 = (_e109 * _e111.xxxx);
    r0_.x = _e113.x;
    r0_.y = _e113.y;
    r0_.z = _e113.z;
    let _e122 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e122.xxxx.w))).x;
    let _e132 = r0_;
    oC0_.x = vec4((1f / _e132.xxxx.w)).x;
    let _e142 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e142.yyyy.w))).x;
    let _e152 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e152.zzzz.w))).y;
    let _e162 = r0_;
    oC0_.z = vec4((1f / _e162.yyyy.w)).z;
    let _e172 = r0_;
    oC0_.y = vec4((1f / _e172.xxxx.w)).y;
    let _e183 = c[1];
    oC0_.w = _e183.wwww.w;
    let _e189 = oC0_;
    return Output(_e189);
}
