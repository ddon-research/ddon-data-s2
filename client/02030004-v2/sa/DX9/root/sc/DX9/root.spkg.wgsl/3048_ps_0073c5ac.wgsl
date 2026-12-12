struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t2_, s2_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = (_e11.wwww + vec4<f32>(-0.0625f, -0.5f, 1.596f, 0.813f).yyyy).x;
    let _e24 = r0_;
    let _e32 = (_e24.xxxx * vec4<f32>(-0.0625f, -0.5f, 1.596f, 0.813f).zwzw);
    r0_.x = _e32.x;
    r0_.y = _e32.y;
    let _e39 = v0_;
    let _e44 = textureSample(t1_, s1_, _e39.xy);
    r1_ = _e44;
    let _e47 = r1_;
    r0_.z = (_e47.wwww + vec4<f32>(-0.0625f, -0.5f, 1.596f, 0.813f).yyyy).z;
    let _e60 = r0_;
    let _e69 = r0_;
    r0_.y = ((_e60.zzzz * vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).zzzz) + -(_e69.yyyy)).y;
    let _e78 = r0_;
    r0_.z = (_e78.zzzz * vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).yyyy).z;
    let _e91 = v0_;
    let _e96 = textureSample(t0_, s0_, _e91.xy);
    r1_ = _e96;
    let _e99 = r1_;
    r0_.w = (_e99.wwww + vec4<f32>(-0.0625f, -0.5f, 1.596f, 0.813f).xxxx).w;
    let _e112 = r0_;
    let _e121 = r0_;
    r1_.y = ((_e112.wwww * vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).xxxx) + _e121.yyyy).y;
    let _e129 = r0_;
    let _e138 = r0_;
    r1_.x = ((_e129.wwww * vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).xxxx) + _e138.xxxx).x;
    let _e146 = r0_;
    let _e155 = r0_;
    r1_.z = ((_e146.wwww * vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).xxxx) + _e155.zzzz).z;
    let _e163 = r1_;
    let _e170 = (_e163 + vec4<f32>(0.07739938f, 0.055f, 0.9478673f, 2.4f).yyyy);
    r0_.x = _e170.x;
    r0_.y = _e170.y;
    r0_.z = _e170.z;
    let _e179 = r0_;
    let _e186 = (_e179 * vec4<f32>(0.07739938f, 0.055f, 0.9478673f, 2.4f).zzzz);
    r0_.x = _e186.x;
    r0_.y = _e186.y;
    r0_.z = _e186.z;
    let _e195 = r0_;
    r2_.x = vec4(log2(abs(_e195.xxxx.w))).x;
    let _e205 = r0_;
    r2_.y = vec4(log2(abs(_e205.yyyy.w))).y;
    let _e215 = r0_;
    r2_.z = vec4(log2(abs(_e215.zzzz.w))).z;
    let _e225 = r2_;
    let _e232 = (_e225 * vec4<f32>(0.07739938f, 0.055f, 0.9478673f, 2.4f).wwww);
    r0_.x = _e232.x;
    r0_.y = _e232.y;
    r0_.z = _e232.z;
    let _e241 = r0_;
    r2_.x = vec4(exp2(_e241.xxxx.w)).x;
    let _e250 = r0_;
    r2_.y = vec4(exp2(_e250.yyyy.w)).y;
    let _e259 = r0_;
    r2_.z = vec4(exp2(_e259.zzzz.w)).z;
    let _e268 = r1_;
    let _e276 = (-(_e268) + vec4<f32>(1.164f, 2.018f, -0.391f, 0.003131f).wwww);
    r0_.x = _e276.x;
    r0_.y = _e276.y;
    r0_.z = _e276.z;
    let _e285 = r1_;
    let _e292 = (_e285 * vec4<f32>(0.07739938f, 0.055f, 0.9478673f, 2.4f).xxxx);
    r1_.x = _e292.x;
    r1_.y = _e292.y;
    r1_.z = _e292.z;
    let _e301 = r0_;
    let _e303 = r1_;
    let _e305 = r2_;
    let _e309 = select(_e305, _e303, (_e301 >= vec4(0f)));
    r0_.x = _e309.x;
    r0_.y = _e309.y;
    r0_.z = _e309.z;
    let _e318 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e318.xxxx.w))).x;
    let _e328 = r0_;
    oC0_.x = vec4((1f / _e328.xxxx.w)).x;
    let _e338 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e338.yyyy.w))).x;
    let _e348 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e348.zzzz.w))).y;
    let _e358 = r0_;
    oC0_.z = vec4((1f / _e358.yyyy.w)).z;
    let _e368 = r0_;
    oC0_.y = vec4((1f / _e368.xxxx.w)).y;
    oC0_.w = vec4<f32>(1f, 0f, 0f, 0f).xxxx.w;
    let _e387 = oC0_;
    return Output(_e387);
}
