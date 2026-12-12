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
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = r0_;
    let _e26 = c[1];
    let _e28 = (_e23 * _e26.yyyy);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    r0_.z = _e28.z;
    let _e37 = r0_;
    let _e40 = c[1];
    let _e42 = (_e37 * _e40.zzzz);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    r0_.z = _e42.z;
    let _e51 = r0_;
    let _e54 = r0_;
    r1_.x = max(_e51.xxxx, _e54.yyyy).x;
    let _e61 = r1_;
    let _e64 = r0_;
    r2_.x = max(_e61.xxxx, _e64.zzzz).x;
    let _e71 = r2_;
    r0_.w = (_e71.xxxx + vec4<f32>(-1f, 1f, 0.01f, 0f).xxxx).w;
    let _e84 = r2_;
    r1_.x = vec4((1f / _e84.xxxx.w)).x;
    let _e94 = r0_;
    let _e97 = r1_;
    r0_.w = select(vec4<f32>(-1f, 1f, 0.01f, 0f).yyyy, _e97.xxxx, (_e94.wwww >= vec4(0f))).w;
    let _e113 = r0_;
    r1_.x = max(_e113.wwww, vec4<f32>(-1f, 1f, 0.01f, 0f).zzzz).x;
    let _e126 = r0_;
    let _e128 = r1_;
    let _e130 = (_e126 * _e128.xxxx);
    r0_.x = _e130.x;
    r0_.y = _e130.y;
    r0_.z = _e130.z;
    let _e139 = r1_;
    oC0_.w = _e139.xxxx.w;
    let _e145 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e145.xxxx.w))).x;
    let _e155 = r0_;
    oC0_.x = vec4((1f / _e155.xxxx.w)).x;
    let _e165 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e165.yyyy.w))).x;
    let _e175 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e175.zzzz.w))).y;
    let _e185 = r0_;
    oC0_.z = vec4((1f / _e185.yyyy.w)).z;
    let _e195 = r0_;
    oC0_.y = vec4((1f / _e195.xxxx.w)).y;
    let _e205 = oC0_;
    return Output(_e205);
}
