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
    let _e96 = v1_;
    let _e97 = _e96.zwzw;
    let _e102 = textureSample(t2_, s2_, _e97.xy);
    r0_ = _e102;
    let _e105 = r0_;
    let _e108 = r2_;
    r0_.y = (_e105.xxxx * _e108.wwww).y;
    let _e115 = r2_;
    let _e118 = r0_;
    let _e123 = c[1];
    r0_.x = ((_e115.wwww * -(_e118.xxxx)) + _e123.xxxx).x;
    let _e131 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e131.xxxx >= vec4(0f)));
    let _e151 = r1_;
    if ((((_e151.x < 0f) || (_e151.y < 0f)) || (_e151.z < 0f)) || (_e151.w < 0f)) {
        discard;
    }
    let _e165 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e165.xxxx.w))).x;
    let _e175 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e175.yyyy.w))).z;
    let _e185 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e185.zzzz.w))).w;
    let _e195 = r0_;
    oC0_.x = vec4((1f / _e195.xxxx.w)).x;
    let _e205 = r0_;
    oC0_.y = vec4((1f / _e205.zzzz.w)).y;
    let _e215 = r0_;
    oC0_.z = vec4((1f / _e215.wwww.w)).z;
    let _e225 = r0_;
    oC0_.w = _e225.yyyy.w;
    let _e231 = oC0_;
    return Output(_e231);
}
