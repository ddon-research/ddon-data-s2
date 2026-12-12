struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    r0_.x = vec4(dot(_e5.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e20 = c[2];
    let _e22 = r0_;
    let _e25 = v0_;
    r1_ = mix(_e25, _e22.xxxx, _e20);
    let _e29 = v1_;
    let _e30 = _e29.zwzw;
    let _e35 = textureSample(t0_, s0_, _e30.xy);
    r0_ = _e35;
    let _e38 = r0_;
    let _e41 = r1_;
    r0_.y = (_e38.xxxx * _e41.wwww).y;
    let _e48 = r1_;
    let _e51 = r0_;
    let _e56 = c[1];
    r0_.x = ((_e48.wwww * -(_e51.xxxx)) + _e56.xxxx).x;
    let _e64 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e64.xxxx >= vec4(0f)));
    let _e84 = r2_;
    if ((((_e84.x < 0f) || (_e84.y < 0f)) || (_e84.z < 0f)) || (_e84.w < 0f)) {
        discard;
    }
    let _e98 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e98.xxxx.w))).x;
    let _e108 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e108.yyyy.w))).z;
    let _e118 = r1_;
    r0_.w = vec4(inverseSqrt(abs(_e118.zzzz.w))).w;
    let _e128 = r0_;
    oC0_.x = vec4((1f / _e128.xxxx.w)).x;
    let _e138 = r0_;
    oC0_.y = vec4((1f / _e138.zzzz.w)).y;
    let _e148 = r0_;
    oC0_.z = vec4((1f / _e148.wwww.w)).z;
    let _e158 = r0_;
    oC0_.w = _e158.yyyy.w;
    let _e164 = oC0_;
    return Output(_e164);
}
