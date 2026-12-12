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
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    r0_ = (_e25 * _e27);
    let _e32 = c[3];
    let _e34 = r0_;
    r1_.x = vec4(dot(_e32.xyz, _e34.xyz)).x;
    let _e43 = r1_;
    let _e47 = c[4];
    r1_.x = (_e43.xxxx + -(_e47.xxxx)).x;
    let _e56 = c[4];
    let _e61 = c[4];
    r1_.y = (-(_e56.xxxx) + _e61.yyyy).y;
    let _e68 = r1_;
    r1_.y = vec4((1f / _e68.yyyy.w)).y;
    let _e78 = r1_;
    let _e81 = r1_;
    r1_.x = saturate((_e78.yyyy * _e81.xxxx)).x;
    let _e89 = r1_;
    let _e93 = c[4];
    r1_.x = (_e89.xxxx * _e93.zzzz).x;
    let _e100 = r1_;
    r1_.x = (_e100.xxxx * vec4<f32>(-5.77078f, 1f, -1f, -0f).xxxx).x;
    let _e113 = r1_;
    r1_.x = vec4(exp2(_e113.xxxx.w)).x;
    let _e122 = r1_;
    r1_.x = (-(_e122.xxxx) + vec4<f32>(-5.77078f, 1f, -1f, -0f).yyyy).x;
    let _e136 = r0_;
    let _e139 = r1_;
    r1_.y = (_e136.wwww * _e139.xxxx).y;
    let _e146 = r0_;
    let _e149 = r1_;
    let _e154 = c[2];
    r0_.w = ((_e146.wwww * -(_e149.xxxx)) + _e154.xxxx).w;
    let _e162 = r0_;
    r2_ = select(vec4<f32>(-5.77078f, 1f, -1f, -0f).wwww, vec4<f32>(-5.77078f, 1f, -1f, -0f).zzzz, (_e162.wwww >= vec4(0f)));
    let _e182 = r2_;
    if ((((_e182.x < 0f) || (_e182.y < 0f)) || (_e182.z < 0f)) || (_e182.w < 0f)) {
        discard;
    }
    let _e196 = r0_;
    let _e199 = c[1];
    let _e201 = (_e196 * _e199.xxxx);
    r0_.x = _e201.x;
    r0_.y = _e201.y;
    r0_.z = _e201.z;
    let _e210 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e210.xxxx.w))).x;
    let _e220 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e220.yyyy.w))).y;
    let _e230 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e230.zzzz.w))).z;
    let _e240 = r0_;
    oC0_.x = vec4((1f / _e240.xxxx.w)).x;
    let _e250 = r0_;
    oC0_.y = vec4((1f / _e250.yyyy.w)).y;
    let _e260 = r0_;
    oC0_.z = vec4((1f / _e260.zzzz.w)).z;
    let _e270 = r1_;
    oC0_.w = _e270.yyyy.w;
    let _e276 = oC0_;
    return Output(_e276);
}
