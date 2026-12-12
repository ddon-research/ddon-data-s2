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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = v1_;
    let _e14 = _e13.zwzw;
    let _e19 = textureSample(t1_, s1_, _e14.xy);
    r1_ = _e19;
    let _e22 = r1_;
    let _e24 = r1_;
    let _e25 = (_e22 * _e24);
    r1_.x = _e25.x;
    r1_.y = _e25.y;
    r1_.z = _e25.z;
    let _e34 = r0_;
    let _e37 = v0_;
    r0_ = (_e34.yyyy * _e37);
    let _e41 = r0_;
    let _e43 = r1_;
    r0_ = (_e41 * _e43);
    let _e48 = c[2];
    r1_ = _e48;
    let _e51 = r0_;
    let _e53 = r1_;
    let _e56 = c[3];
    r0_ = ((_e51 * _e53) + _e56);
    let _e61 = r0_;
    r1_.x = vec4(dot(_e61.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e76 = c[4];
    let _e78 = r1_;
    let _e81 = r0_;
    r2_ = mix(_e81, _e78.xxxx, _e76);
    let _e85 = r2_;
    let _e90 = c[1];
    r0_.x = (-(_e85.wwww) + _e90.xxxx).x;
    let _e97 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e97.xxxx >= vec4(0f)));
    let _e117 = r0_;
    if ((((_e117.x < 0f) || (_e117.y < 0f)) || (_e117.z < 0f)) || (_e117.w < 0f)) {
        discard;
    }
    let _e131 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e131.xxxx.w))).x;
    let _e141 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e141.yyyy.w))).y;
    let _e151 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e151.zzzz.w))).z;
    let _e161 = r0_;
    oC0_.x = vec4((1f / _e161.xxxx.w)).x;
    let _e171 = r0_;
    oC0_.y = vec4((1f / _e171.yyyy.w)).y;
    let _e181 = r0_;
    oC0_.z = vec4((1f / _e181.zzzz.w)).z;
    let _e191 = r2_;
    oC0_.w = _e191.wwww.w;
    let _e197 = oC0_;
    return Output(_e197);
}
