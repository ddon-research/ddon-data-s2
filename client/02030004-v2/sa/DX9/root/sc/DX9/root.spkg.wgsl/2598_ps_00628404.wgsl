struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[1];
    let _e8 = v1_;
    let _e9 = (_e6 + _e8);
    r0_.x = _e9.x;
    r0_.y = _e9.y;
    let _e16 = v1_;
    let _e18 = r0_;
    let _e21 = c[1];
    let _e25 = select(_e21, _e18, (_e16 >= vec4(0f)));
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e33 = c[1];
    let _e36 = r0_;
    let _e37 = min(_e33.zwzw, _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    let _e44 = r1_;
    let _e49 = textureSample(t0_, s0_, _e44.xy);
    r0_ = _e49;
    let _e52 = r0_;
    let _e54 = r0_;
    let _e55 = (_e52 * _e54);
    r0_.x = _e55.x;
    r0_.y = _e55.y;
    r0_.z = _e55.z;
    let _e64 = r0_;
    let _e66 = v0_;
    r0_ = (_e64 * _e66);
    let _e71 = c[2];
    r1_ = _e71;
    let _e74 = r0_;
    let _e76 = r1_;
    let _e79 = c[3];
    r0_ = ((_e74 * _e76) + _e79);
    let _e84 = r0_;
    r1_.x = vec4(dot(_e84.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e99 = c[4];
    let _e101 = r1_;
    let _e104 = r0_;
    r2_ = mix(_e104, _e101.xxxx, _e99);
    let _e108 = v1_;
    let _e109 = _e108.zwzw;
    let _e114 = textureSample(t1_, s1_, _e109.xy);
    r0_ = _e114;
    let _e117 = r0_;
    let _e120 = r2_;
    oC0_.w = (_e117.xxxx * _e120.wwww).w;
    let _e127 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e127.xxxx.w))).x;
    let _e137 = r0_;
    oC0_.x = vec4((1f / _e137.xxxx.w)).x;
    let _e147 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e147.yyyy.w))).x;
    let _e157 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e157.zzzz.w))).y;
    let _e167 = r0_;
    oC0_.z = vec4((1f / _e167.yyyy.w)).z;
    let _e177 = r0_;
    oC0_.y = vec4((1f / _e177.xxxx.w)).y;
    let _e187 = oC0_;
    return Output(_e187);
}
