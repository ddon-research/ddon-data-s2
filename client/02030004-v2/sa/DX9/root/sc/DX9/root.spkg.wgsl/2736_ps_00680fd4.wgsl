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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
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
    let _e16 = v0_;
    r1_ = (_e13.yyyy * _e16);
    let _e20 = r1_;
    r0_.x = vec4(dot(_e20.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e34 = r0_;
    let _e37 = v0_;
    let _e40 = r0_;
    r0_ = ((_e34.yyyy * -(_e37)) + _e40.xxxx);
    let _e47 = c[2];
    let _e49 = r0_;
    let _e51 = r1_;
    r0_ = ((_e47 * _e49) + _e51);
    let _e56 = v1_;
    let _e57 = _e56.zwzw;
    let _e62 = textureSample(t1_, s1_, _e57.xy);
    r1_ = _e62;
    let _e65 = r0_;
    let _e68 = r1_;
    r1_.y = (_e65.wwww * _e68.xxxx).y;
    let _e75 = r0_;
    let _e78 = r1_;
    let _e83 = c[1];
    r0_.w = ((_e75.wwww * -(_e78.xxxx)) + _e83.xxxx).w;
    let _e91 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e91.wwww >= vec4(0f)));
    let _e111 = r2_;
    if ((((_e111.x < 0f) || (_e111.y < 0f)) || (_e111.z < 0f)) || (_e111.w < 0f)) {
        discard;
    }
    let _e125 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e125.xxxx.w))).x;
    let _e135 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e135.yyyy.w))).y;
    let _e145 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e145.zzzz.w))).z;
    let _e155 = r0_;
    oC0_.x = vec4((1f / _e155.xxxx.w)).x;
    let _e165 = r0_;
    oC0_.y = vec4((1f / _e165.yyyy.w)).y;
    let _e175 = r0_;
    oC0_.z = vec4((1f / _e175.zzzz.w)).z;
    let _e185 = r1_;
    oC0_.w = _e185.yyyy.w;
    let _e191 = oC0_;
    return Output(_e191);
}
