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
    let _e89 = r0_;
    let _e92 = r1_;
    r1_.y = (_e89.wwww * _e92.xxxx).y;
    let _e99 = r0_;
    let _e102 = r1_;
    let _e107 = c[2];
    r0_.w = ((_e99.wwww * -(_e102.xxxx)) + _e107.xxxx).w;
    let _e115 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e115.wwww >= vec4(0f)));
    let _e135 = r2_;
    if ((((_e135.x < 0f) || (_e135.y < 0f)) || (_e135.z < 0f)) || (_e135.w < 0f)) {
        discard;
    }
    let _e149 = r0_;
    let _e151 = r1_;
    let _e153 = (_e149 * _e151.yyyy);
    r0_.x = _e153.x;
    r0_.y = _e153.y;
    r0_.z = _e153.z;
    let _e162 = r0_;
    let _e165 = c[1];
    let _e167 = (_e162 * _e165.xxxx);
    r0_.x = _e167.x;
    r0_.y = _e167.y;
    r0_.z = _e167.z;
    let _e176 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e176.xxxx.w))).x;
    let _e186 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e186.yyyy.w))).y;
    let _e196 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e196.zzzz.w))).z;
    let _e206 = r0_;
    oC0_.x = vec4((1f / _e206.xxxx.w)).x;
    let _e216 = r0_;
    oC0_.y = vec4((1f / _e216.yyyy.w)).y;
    let _e226 = r0_;
    oC0_.z = vec4((1f / _e226.zzzz.w)).z;
    let _e236 = r1_;
    oC0_.w = _e236.yyyy.w;
    let _e242 = oC0_;
    return Output(_e242);
}
