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
    let _e6 = _e5.zwzw;
    let _e11 = textureSample(t0_, s0_, _e6.xy);
    r0_ = _e11;
    let _e14 = r0_;
    let _e17 = c[2];
    let _e20 = (_e14 + -(_e17.xxxx));
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e36 = (_e29 * vec4<f32>(0f, 0.5f, 0f, 0f).yyyy);
    r1_.x = _e36.x;
    r1_.y = _e36.y;
    r1_.z = _e36.z;
    let _e45 = r0_;
    let _e47 = r1_;
    let _e57 = select(vec4<f32>(0f, 0.5f, 0f, 0f).xxxx, _e47, (_e45 >= vec4(0f)));
    r0_.x = _e57.x;
    r0_.y = _e57.y;
    r0_.z = _e57.z;
    let _e66 = v0_;
    let _e71 = textureSample(t0_, s0_, _e66.xy);
    r1_ = _e71;
    let _e74 = r1_;
    let _e77 = c[2];
    let _e80 = (_e74 + -(_e77.xxxx));
    r1_.x = _e80.x;
    r1_.y = _e80.y;
    r1_.z = _e80.z;
    let _e89 = r1_;
    let _e96 = max(_e89, vec4<f32>(0f, 0.5f, 0f, 0f).xxxx);
    r2_.x = _e96.x;
    r2_.y = _e96.y;
    r2_.z = _e96.z;
    let _e105 = r0_;
    let _e107 = r2_;
    let _e108 = (_e105 + _e107);
    r0_.x = _e108.x;
    r0_.y = _e108.y;
    r0_.z = _e108.z;
    let _e117 = r0_;
    let _e120 = c[1];
    let _e121 = (_e117 * _e120);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = r0_;
    let _e132 = v1_;
    let _e134 = (_e130 * _e132.xxxx);
    r0_.x = _e134.x;
    r0_.y = _e134.y;
    r0_.z = _e134.z;
    let _e143 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e143.xxxx.w))).x;
    let _e153 = r0_;
    oC0_.x = vec4((1f / _e153.xxxx.w)).x;
    let _e163 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e163.yyyy.w))).x;
    let _e173 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e173.zzzz.w))).y;
    let _e183 = r0_;
    oC0_.z = vec4((1f / _e183.yyyy.w)).z;
    let _e193 = r0_;
    oC0_.y = vec4((1f / _e193.xxxx.w)).y;
    let _e204 = c[1];
    oC0_.w = _e204.wwww.w;
    let _e210 = oC0_;
    return Output(_e210);
}
