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
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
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
    let _e58 = v1_;
    let _e59 = _e58.zwzw;
    let _e64 = textureSample(t2_, s2_, _e59.xy);
    r1_ = _e64;
    let _e67 = r0_;
    let _e70 = r1_;
    r1_.y = (_e67.wwww * _e70.xxxx).y;
    let _e77 = r0_;
    let _e80 = r1_;
    let _e85 = c[1];
    r0_.w = ((_e77.wwww * -(_e80.xxxx)) + _e85.xxxx).w;
    let _e93 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e93.wwww >= vec4(0f)));
    let _e113 = r2_;
    if ((((_e113.x < 0f) || (_e113.y < 0f)) || (_e113.z < 0f)) || (_e113.w < 0f)) {
        discard;
    }
    let _e127 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e127.xxxx.w))).x;
    let _e137 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e137.yyyy.w))).y;
    let _e147 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e147.zzzz.w))).z;
    let _e157 = r0_;
    oC0_.x = vec4((1f / _e157.xxxx.w)).x;
    let _e167 = r0_;
    oC0_.y = vec4((1f / _e167.yyyy.w)).y;
    let _e177 = r0_;
    oC0_.z = vec4((1f / _e177.zzzz.w)).z;
    let _e187 = r1_;
    oC0_.w = _e187.yyyy.w;
    let _e193 = oC0_;
    return Output(_e193);
}
