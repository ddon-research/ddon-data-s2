struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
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
    r0_.x = ((_e3.xxxx * vec4<f32>(1f, 1.0000001f, 0.5f, 0f).yyyy) + vec4<f32>(1f, 1.0000001f, 0.5f, 0f).zzzz).x;
    let _e23 = r0_;
    r0_.x = fract(_e23.xxxx).x;
    let _e30 = r0_;
    r0_.x = ((_e30.xxxx * vec4<f32>(6.2831855f, -3.1415927f, 0.01f, 0f).xxxx) + vec4<f32>(6.2831855f, -3.1415927f, 0.01f, 0f).yyyy).x;
    let _e50 = r0_;
    let _e51 = _e50.xxxx;
    let _e60 = vec4<f32>(cos(_e51.w), sin(_e51.w), 0f, 0f);
    r1_.x = _e60.x;
    r1_.y = _e60.y;
    let _e73 = v0_;
    r0_.x = (vec4<f32>(1f, 1.0000001f, 0.5f, 0f).xxxx + -(_e73.yyyy)).x;
    let _e81 = r0_;
    let _e84 = r0_;
    r0_.x = (_e81.xxxx + _e84.xxxx).x;
    let _e91 = r1_;
    let _e93 = r0_;
    let _e97 = c[1];
    let _e99 = ((_e91 * _e93.xxxx) + _e97);
    r0_.x = _e99.x;
    r0_.y = _e99.y;
    let _e106 = r0_;
    let _e111 = textureSample(t0_, s0_, _e106.xy);
    r0_ = _e111;
    let _e114 = r0_;
    let _e116 = r0_;
    let _e117 = (_e114 * _e116);
    r0_.x = _e117.x;
    r0_.y = _e117.y;
    r0_.z = _e117.z;
    let _e126 = r0_;
    r0_.w = vec4((1f / _e126.wwww.w)).w;
    let _e136 = r0_;
    let _e139 = r0_;
    let _e140 = (_e136.wwww * _e139);
    r0_.x = _e140.x;
    r0_.y = _e140.y;
    r0_.z = _e140.z;
    let _e149 = r0_;
    r0_.w = vec4(dot(_e149.xyz, vec4<f32>(0.299f, 0.587f, 0.114f, 0f).xyz)).w;
    let _e163 = r0_;
    let _e168 = c[2];
    r0_.w = (-(_e163.wwww) + _e168.yyyy).w;
    let _e175 = r0_;
    let _e184 = r0_;
    let _e188 = select(_e184, vec4<f32>(1f, 1.0000001f, 0.5f, 0f).wwww, (_e175.wwww >= vec4(0f)));
    r0_.x = _e188.x;
    r0_.y = _e188.y;
    r0_.z = _e188.z;
    let _e197 = r0_;
    let _e200 = r0_;
    r1_.x = max(_e197.xxxx, _e200.yyyy).x;
    let _e207 = r1_;
    let _e210 = r0_;
    r2_.x = max(_e207.xxxx, _e210.zzzz).x;
    let _e217 = r2_;
    r0_.w = (_e217.xxxx + -(vec4<f32>(1f, 1.0000001f, 0.5f, 0f).xxxx)).w;
    let _e231 = r2_;
    r1_.x = vec4((1f / _e231.xxxx.w)).x;
    let _e241 = r0_;
    let _e244 = r1_;
    r0_.w = select(vec4<f32>(1f, 1.0000001f, 0.5f, 0f).xxxx, _e244.xxxx, (_e241.wwww >= vec4(0f))).w;
    let _e260 = r0_;
    r1_.x = max(_e260.wwww, vec4<f32>(6.2831855f, -3.1415927f, 0.01f, 0f).zzzz).x;
    let _e273 = r0_;
    let _e275 = r1_;
    let _e277 = (_e273 * _e275.xxxx);
    r0_.x = _e277.x;
    r0_.y = _e277.y;
    r0_.z = _e277.z;
    let _e286 = r1_;
    oC0_.w = _e286.xxxx.w;
    let _e292 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e292.xxxx.w))).x;
    let _e302 = r0_;
    oC0_.x = vec4((1f / _e302.xxxx.w)).x;
    let _e312 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e312.yyyy.w))).x;
    let _e322 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e322.zzzz.w))).y;
    let _e332 = r0_;
    oC0_.z = vec4((1f / _e332.yyyy.w)).z;
    let _e342 = r0_;
    oC0_.y = vec4((1f / _e342.xxxx.w)).y;
    let _e352 = oC0_;
    return Output(_e352);
}
