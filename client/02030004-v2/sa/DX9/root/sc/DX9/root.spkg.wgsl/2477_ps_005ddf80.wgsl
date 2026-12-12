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
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = v1_;
    let _e26 = _e25.zwzw;
    let _e31 = textureSample(t1_, s1_, _e26.xy);
    r1_ = _e31;
    let _e34 = r1_;
    let _e36 = r1_;
    let _e37 = (_e34 * _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    r1_.z = _e37.z;
    let _e46 = r0_;
    let _e48 = v0_;
    r0_ = (_e46 * _e48);
    let _e52 = r0_;
    let _e54 = r1_;
    r2_ = (_e52 * _e54);
    let _e58 = r2_;
    r3_.x = vec4(dot(_e58.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e72 = r0_;
    let _e74 = r1_;
    let _e77 = r3_;
    r0_ = ((_e72 * -(_e74)) + _e77.xxxx);
    let _e84 = c[2];
    let _e86 = r0_;
    let _e88 = r2_;
    r0_ = ((_e84 * _e86) + _e88);
    let _e93 = v1_;
    let _e94 = _e93.zwzw;
    let _e99 = textureSample(t2_, s2_, _e94.xy);
    r1_ = _e99;
    let _e102 = r0_;
    let _e105 = r1_;
    r1_.y = (_e102.wwww * _e105.xxxx).y;
    let _e112 = r0_;
    let _e115 = r1_;
    let _e120 = c[1];
    r0_.w = ((_e112.wwww * -(_e115.xxxx)) + _e120.xxxx).w;
    let _e128 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e128.wwww >= vec4(0f)));
    let _e148 = r2_;
    if ((((_e148.x < 0f) || (_e148.y < 0f)) || (_e148.z < 0f)) || (_e148.w < 0f)) {
        discard;
    }
    let _e162 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e162.xxxx.w))).x;
    let _e172 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e172.yyyy.w))).y;
    let _e182 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e182.zzzz.w))).z;
    let _e192 = r0_;
    oC0_.x = vec4((1f / _e192.xxxx.w)).x;
    let _e202 = r0_;
    oC0_.y = vec4((1f / _e202.yyyy.w)).y;
    let _e212 = r0_;
    oC0_.z = vec4((1f / _e212.zzzz.w)).z;
    let _e222 = r1_;
    oC0_.w = _e222.yyyy.w;
    let _e228 = oC0_;
    return Output(_e228);
}
