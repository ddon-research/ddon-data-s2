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
    let _e6 = c[2];
    let _e8 = v1_;
    let _e9 = (_e6 + _e8);
    r0_.x = _e9.x;
    r0_.y = _e9.y;
    let _e16 = v1_;
    let _e18 = r0_;
    let _e21 = c[2];
    let _e25 = select(_e21, _e18, (_e16 >= vec4(0f)));
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e33 = c[2];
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
    r1_ = (_e64 * _e66);
    let _e70 = r1_;
    r2_.x = vec4(dot(_e70.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e84 = r0_;
    let _e86 = v0_;
    let _e89 = r2_;
    r0_ = ((_e84 * -(_e86)) + _e89.xxxx);
    let _e96 = c[3];
    let _e98 = r0_;
    let _e100 = r1_;
    r0_ = ((_e96 * _e98) + _e100);
    let _e105 = v1_;
    let _e106 = _e105.zwzw;
    let _e111 = textureSample(t1_, s1_, _e106.xy);
    r1_ = _e111;
    let _e114 = r0_;
    let _e117 = r1_;
    r1_.y = (_e114.wwww * _e117.xxxx).y;
    let _e124 = r0_;
    let _e127 = r1_;
    let _e132 = c[1];
    r0_.w = ((_e124.wwww * -(_e127.xxxx)) + _e132.xxxx).w;
    let _e140 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e140.wwww >= vec4(0f)));
    let _e160 = r2_;
    if ((((_e160.x < 0f) || (_e160.y < 0f)) || (_e160.z < 0f)) || (_e160.w < 0f)) {
        discard;
    }
    let _e174 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e174.xxxx.w))).x;
    let _e184 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e184.yyyy.w))).y;
    let _e194 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e194.zzzz.w))).z;
    let _e204 = r0_;
    oC0_.x = vec4((1f / _e204.xxxx.w)).x;
    let _e214 = r0_;
    oC0_.y = vec4((1f / _e214.yyyy.w)).y;
    let _e224 = r0_;
    oC0_.z = vec4((1f / _e224.zzzz.w)).z;
    let _e234 = r1_;
    oC0_.w = _e234.yyyy.w;
    let _e240 = oC0_;
    return Output(_e240);
}
