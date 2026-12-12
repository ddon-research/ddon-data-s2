struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v3_;
    let _e10 = _e9.zwzw;
    let _e15 = textureSample(t0_, s0_, _e10.xy);
    r0_ = _e15;
    let _e18 = r0_;
    let _e20 = r0_;
    let _e21 = (_e18 * _e20);
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e30 = r0_;
    let _e32 = v0_;
    r1_ = (_e30 * _e32);
    let _e36 = r0_;
    let _e39 = v0_;
    let _e43 = c[2];
    r0_.x = ((_e36.wwww * _e39.wwww) + -(_e43.xxxx)).x;
    let _e52 = r0_;
    r0_ = select(vec4<f32>(-0f, -1f, 1f, 0f).yyyy, vec4<f32>(-0f, -1f, 1f, 0f).xxxx, (_e52.xxxx >= vec4(0f)));
    let _e72 = r0_;
    if ((((_e72.x < 0f) || (_e72.y < 0f)) || (_e72.z < 0f)) || (_e72.w < 0f)) {
        discard;
    }
    let _e86 = v2_;
    let _e93 = min(_e86, vec4<f32>(-0f, -1f, 1f, 0f).zzzz);
    r0_.x = _e93.x;
    r0_.y = _e93.y;
    r0_.z = _e93.z;
    let _e102 = r1_;
    let _e104 = r0_;
    let _e106 = v1_;
    let _e108 = ((_e102 * _e104) + _e106);
    r0_.x = _e108.x;
    r0_.y = _e108.y;
    r0_.z = _e108.z;
    let _e117 = r0_;
    let _e120 = c[1];
    let _e122 = (_e117 * _e120.xxxx);
    r0_.x = _e122.x;
    r0_.y = _e122.y;
    r0_.z = _e122.z;
    let _e131 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e131.xxxx.w))).x;
    let _e141 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e141.yyyy.w))).y;
    let _e151 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e151.zzzz.w))).z;
    let _e161 = r0_;
    oC0_.x = vec4((1f / _e161.xxxx.w)).x;
    let _e171 = r0_;
    oC0_.y = vec4((1f / _e171.yyyy.w)).y;
    let _e181 = r0_;
    oC0_.z = vec4((1f / _e181.zzzz.w)).z;
    let _e191 = r1_;
    oC0_.w = _e191.wwww.w;
    let _e197 = oC0_;
    return Output(_e197);
}
