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
    let _e93 = r0_;
    let _e98 = c[1];
    r1_.x = (-(_e93.wwww) + _e98.xxxx).x;
    let _e105 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e105.xxxx >= vec4(0f)));
    let _e125 = r1_;
    if ((((_e125.x < 0f) || (_e125.y < 0f)) || (_e125.z < 0f)) || (_e125.w < 0f)) {
        discard;
    }
    let _e139 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e139.xxxx.w))).x;
    let _e149 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e149.yyyy.w))).y;
    let _e159 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e159.zzzz.w))).z;
    let _e169 = r0_;
    oC0_.x = vec4((1f / _e169.xxxx.w)).x;
    let _e179 = r0_;
    oC0_.y = vec4((1f / _e179.yyyy.w)).y;
    let _e189 = r0_;
    oC0_.z = vec4((1f / _e189.zzzz.w)).z;
    let _e199 = r0_;
    oC0_.w = _e199.wwww.w;
    let _e205 = oC0_;
    return Output(_e205);
}
