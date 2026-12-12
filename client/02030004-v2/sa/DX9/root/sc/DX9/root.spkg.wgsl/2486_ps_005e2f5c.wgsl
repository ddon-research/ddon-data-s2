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
    r0_ = (_e52 * _e54);
    let _e59 = c[2];
    r1_ = _e59;
    let _e62 = r0_;
    let _e64 = r1_;
    let _e67 = c[3];
    r0_ = ((_e62 * _e64) + _e67);
    let _e72 = r0_;
    r1_.x = vec4(dot(_e72.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e87 = c[4];
    let _e89 = r1_;
    let _e92 = r0_;
    r2_ = mix(_e92, _e89.xxxx, _e87);
    let _e96 = r2_;
    let _e101 = c[1];
    r0_.x = (-(_e96.wwww) + _e101.xxxx).x;
    let _e108 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e108.xxxx >= vec4(0f)));
    let _e128 = r0_;
    if ((((_e128.x < 0f) || (_e128.y < 0f)) || (_e128.z < 0f)) || (_e128.w < 0f)) {
        discard;
    }
    let _e142 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e142.xxxx.w))).x;
    let _e152 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e152.yyyy.w))).y;
    let _e162 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e162.zzzz.w))).z;
    let _e172 = r0_;
    oC0_.x = vec4((1f / _e172.xxxx.w)).x;
    let _e182 = r0_;
    oC0_.y = vec4((1f / _e182.yyyy.w)).y;
    let _e192 = r0_;
    oC0_.z = vec4((1f / _e192.zzzz.w)).z;
    let _e202 = r2_;
    oC0_.w = _e202.wwww.w;
    let _e208 = oC0_;
    return Output(_e208);
}
