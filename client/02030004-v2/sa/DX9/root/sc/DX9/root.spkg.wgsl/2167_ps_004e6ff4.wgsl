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
    let _e19 = _e18.zwzw;
    let _e24 = textureSample(t0_, s0_, _e19.xy);
    r0_ = _e24;
    let _e27 = r0_;
    let _e30 = c[2];
    let _e33 = (_e27 + -(_e30.xxxx));
    r0_.x = _e33.x;
    r0_.y = _e33.y;
    r0_.z = _e33.z;
    let _e42 = r0_;
    let _e49 = (_e42 * vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).yyyy);
    r1_.x = _e49.x;
    r1_.y = _e49.y;
    r1_.z = _e49.z;
    let _e58 = r0_;
    let _e60 = r1_;
    let _e70 = select(vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx, _e60, (_e58 >= vec4(0f)));
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    r0_.z = _e70.z;
    let _e79 = v0_;
    let _e84 = textureSample(t0_, s0_, _e79.xy);
    r1_ = _e84;
    let _e87 = r1_;
    let _e90 = c[2];
    let _e93 = (_e87 + -(_e90.xxxx));
    r1_.x = _e93.x;
    r1_.y = _e93.y;
    r1_.z = _e93.z;
    let _e102 = r1_;
    let _e109 = max(_e102, vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx);
    r2_.x = _e109.x;
    r2_.y = _e109.y;
    r2_.z = _e109.z;
    let _e118 = r0_;
    let _e120 = r2_;
    let _e121 = (_e118 + _e120);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = v1_;
    let _e135 = textureSample(t0_, s0_, _e130.xy);
    r1_ = _e135;
    let _e138 = r1_;
    let _e141 = c[2];
    let _e144 = (_e138 + -(_e141.xxxx));
    r1_.x = _e144.x;
    r1_.y = _e144.y;
    r1_.z = _e144.z;
    let _e153 = r1_;
    let _e160 = (_e153 * vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).zzzz);
    r2_.x = _e160.x;
    r2_.y = _e160.y;
    r2_.z = _e160.z;
    let _e169 = r1_;
    let _e171 = r2_;
    let _e181 = select(vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx, _e171, (_e169 >= vec4(0f)));
    r1_.x = _e181.x;
    r1_.y = _e181.y;
    r1_.z = _e181.z;
    let _e190 = r0_;
    let _e192 = r1_;
    let _e193 = (_e190 + _e192);
    r0_.x = _e193.x;
    r0_.y = _e193.y;
    r0_.z = _e193.z;
    let _e202 = r0_;
    let _e205 = c[1];
    let _e206 = (_e202 * _e205);
    r0_.x = _e206.x;
    r0_.y = _e206.y;
    r0_.z = _e206.z;
    let _e215 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e215.xxxx.w))).x;
    let _e225 = r0_;
    oC0_.x = vec4((1f / _e225.xxxx.w)).x;
    let _e235 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e235.yyyy.w))).x;
    let _e245 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e245.zzzz.w))).y;
    let _e255 = r0_;
    oC0_.z = vec4((1f / _e255.yyyy.w)).z;
    let _e265 = r0_;
    oC0_.y = vec4((1f / _e265.xxxx.w)).y;
    let _e275 = oC0_;
    return Output(_e275);
}
