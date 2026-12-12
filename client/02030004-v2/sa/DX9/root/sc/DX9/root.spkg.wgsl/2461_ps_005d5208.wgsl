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
    r0_.x = vec4(inverseSqrt(abs(_e84.xxxx.w))).x;
    let _e94 = r0_;
    oC0_.x = vec4((1f / _e94.xxxx.w)).x;
    let _e104 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e104.yyyy.w))).x;
    let _e114 = r0_;
    oC0_.y = vec4((1f / _e114.xxxx.w)).y;
    let _e124 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e124.zzzz.w))).x;
    let _e134 = r0_;
    oC0_.w = _e134.wwww.w;
    let _e140 = r0_;
    oC0_.z = vec4((1f / _e140.xxxx.w)).z;
    let _e150 = oC0_;
    return Output(_e150);
}
