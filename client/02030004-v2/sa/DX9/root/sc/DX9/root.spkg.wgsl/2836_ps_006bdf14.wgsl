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
    r0_.w = vec4((1f / _e23.wwww.w)).w;
    let _e33 = r0_;
    let _e36 = r0_;
    let _e37 = (_e33.wwww * _e36);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = r0_;
    let _e49 = c[1];
    let _e51 = (_e46 * _e49.wwww);
    r0_.x = _e51.x;
    r0_.y = _e51.y;
    r0_.z = _e51.z;
    let _e60 = r0_;
    let _e63 = c[1];
    let _e65 = (_e60 * _e63.zzzz);
    r0_.x = _e65.x;
    r0_.y = _e65.y;
    r0_.z = _e65.z;
    let _e74 = r0_;
    let _e77 = r0_;
    r1_.x = max(_e74.xxxx, _e77.yyyy).x;
    let _e84 = r1_;
    let _e87 = r0_;
    r2_.x = max(_e84.xxxx, _e87.zzzz).x;
    let _e94 = r2_;
    let _e98 = c[2];
    r0_.w = (_e94.xxxx + -(_e98.wwww)).w;
    let _e106 = r0_;
    r1_.x = max(_e106.wwww, vec4<f32>(0f, 1f, 0f, 0f).yyyy).x;
    let _e119 = r0_;
    r1_.y = max(_e119.wwww, vec4<f32>(0f, 1f, 0f, 0f).xxxx).y;
    let _e132 = r1_;
    let _e135 = r2_;
    r0_.w = (_e132.xxxx * _e135.xxxx).w;
    let _e142 = r0_;
    r0_.w = vec4((1f / _e142.wwww.w)).w;
    let _e152 = r0_;
    let _e155 = r1_;
    r0_.w = (_e152.wwww * _e155.yyyy).w;
    let _e162 = r0_;
    let _e165 = r0_;
    let _e166 = (_e162.wwww * _e165);
    r0_.x = _e166.x;
    r0_.y = _e166.y;
    r0_.z = _e166.z;
    let _e175 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e175.xxxx.w))).x;
    let _e185 = r0_;
    oC0_.x = vec4((1f / _e185.xxxx.w)).x;
    let _e195 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e195.yyyy.w))).x;
    let _e205 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e205.zzzz.w))).y;
    let _e215 = r0_;
    oC0_.z = vec4((1f / _e215.yyyy.w)).z;
    let _e225 = r0_;
    oC0_.y = vec4((1f / _e225.xxxx.w)).y;
    oC0_.w = vec4<f32>(0f, 1f, 0f, 0f).yyyy.w;
    let _e244 = oC0_;
    return Output(_e244);
}
