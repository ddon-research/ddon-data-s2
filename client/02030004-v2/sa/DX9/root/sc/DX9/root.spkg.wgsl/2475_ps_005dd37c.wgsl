struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e8 = c[1];
    let _e11 = v2_;
    oC0_.w = (_e8.wwww * _e11.xxxx).w;
    let _e18 = v0_;
    let _e23 = textureSample(t0_, s0_, _e18.xy);
    r0_ = _e23;
    let _e26 = r0_;
    let _e29 = c[2];
    let _e32 = (_e26 + -(_e29.xxxx));
    r0_.x = _e32.x;
    r0_.y = _e32.y;
    r0_.z = _e32.z;
    let _e41 = r0_;
    let _e48 = max(_e41, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e48.x;
    r1_.y = _e48.y;
    r1_.z = _e48.z;
    let _e57 = v0_;
    let _e58 = _e57.zwzw;
    let _e63 = textureSample(t0_, s0_, _e58.xy);
    r0_ = _e63;
    let _e66 = r0_;
    let _e69 = c[2];
    let _e72 = (_e66 + -(_e69.xxxx));
    r0_.x = _e72.x;
    r0_.y = _e72.y;
    r0_.z = _e72.z;
    let _e81 = r0_;
    let _e88 = max(_e81, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e88.x;
    r2_.y = _e88.y;
    r2_.z = _e88.z;
    let _e97 = r1_;
    let _e99 = r2_;
    let _e100 = (_e97 + _e99);
    r0_.x = _e100.x;
    r0_.y = _e100.y;
    r0_.z = _e100.z;
    let _e109 = v1_;
    let _e114 = textureSample(t0_, s0_, _e109.xy);
    r1_ = _e114;
    let _e117 = r1_;
    let _e120 = c[2];
    let _e123 = (_e117 + -(_e120.xxxx));
    r1_.x = _e123.x;
    r1_.y = _e123.y;
    r1_.z = _e123.z;
    let _e132 = r1_;
    let _e139 = max(_e132, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e139.x;
    r2_.y = _e139.y;
    r2_.z = _e139.z;
    let _e148 = r0_;
    let _e150 = r2_;
    let _e151 = (_e148 + _e150);
    r0_.x = _e151.x;
    r0_.y = _e151.y;
    r0_.z = _e151.z;
    let _e160 = r0_;
    let _e163 = c[1];
    let _e164 = (_e160 * _e163);
    r0_.x = _e164.x;
    r0_.y = _e164.y;
    r0_.z = _e164.z;
    let _e173 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e173.xxxx.w))).x;
    let _e183 = r0_;
    oC0_.x = vec4((1f / _e183.xxxx.w)).x;
    let _e193 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e193.yyyy.w))).x;
    let _e203 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e203.zzzz.w))).y;
    let _e213 = r0_;
    oC0_.z = vec4((1f / _e213.yyyy.w)).z;
    let _e223 = r0_;
    oC0_.y = vec4((1f / _e223.xxxx.w)).y;
    let _e233 = oC0_;
    return Output(_e233);
}
