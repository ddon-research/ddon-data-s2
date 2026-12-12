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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v3_;
    let _e14 = textureSample(t0_, s0_, _e9.xy);
    r0_ = _e14;
    let _e17 = r0_;
    let _e19 = r0_;
    let _e20 = (_e17 * _e19);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e31 = v0_;
    r0_ = (_e29 * _e31);
    let _e36 = c[3];
    let _e38 = r0_;
    r1_.x = vec4(dot(_e36.xyz, _e38.xyz)).x;
    let _e47 = r1_;
    let _e51 = c[4];
    r1_.x = (_e47.xxxx + -(_e51.xxxx)).x;
    let _e60 = c[4];
    let _e65 = c[4];
    r1_.y = (-(_e60.xxxx) + _e65.yyyy).y;
    let _e72 = r1_;
    r1_.y = vec4((1f / _e72.yyyy.w)).y;
    let _e82 = r1_;
    let _e85 = r1_;
    r1_.x = saturate((_e82.yyyy * _e85.xxxx)).x;
    let _e93 = r1_;
    r1_.x = (-(_e93.xxxx) + vec4<f32>(1f, 5.77078f, -1f, -0f).xxxx).x;
    let _e107 = r1_;
    let _e111 = c[4];
    r1_.x = (_e107.xxxx * _e111.zzzz).x;
    let _e118 = r1_;
    r1_.x = (_e118.xxxx * vec4<f32>(1f, 5.77078f, -1f, -0f).yyyy).x;
    let _e131 = r1_;
    r1_.x = vec4(exp2(_e131.xxxx.w)).x;
    let _e140 = r0_;
    let _e143 = r1_;
    r1_.y = (_e140.wwww * _e143.xxxx).y;
    let _e150 = r0_;
    let _e153 = r1_;
    let _e158 = c[2];
    r0_.w = ((_e150.wwww * -(_e153.xxxx)) + _e158.xxxx).w;
    let _e166 = r0_;
    r2_ = select(vec4<f32>(1f, 5.77078f, -1f, -0f).wwww, vec4<f32>(1f, 5.77078f, -1f, -0f).zzzz, (_e166.wwww >= vec4(0f)));
    let _e186 = r2_;
    if ((((_e186.x < 0f) || (_e186.y < 0f)) || (_e186.z < 0f)) || (_e186.w < 0f)) {
        discard;
    }
    let _e200 = v2_;
    let _e208 = min(_e200.xyyz, vec4<f32>(1f, 5.77078f, -1f, -0f).xxxx);
    r1_.x = _e208.x;
    r1_.z = _e208.z;
    r1_.w = _e208.w;
    let _e217 = r0_;
    let _e219 = r1_;
    let _e222 = v1_;
    let _e224 = ((_e217 * _e219.xzww) + _e222);
    r0_.x = _e224.x;
    r0_.y = _e224.y;
    r0_.z = _e224.z;
    let _e233 = r0_;
    let _e236 = c[1];
    let _e238 = (_e233 * _e236.xxxx);
    r0_.x = _e238.x;
    r0_.y = _e238.y;
    r0_.z = _e238.z;
    let _e247 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e247.xxxx.w))).x;
    let _e257 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e257.yyyy.w))).y;
    let _e267 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e267.zzzz.w))).z;
    let _e277 = r0_;
    oC0_.x = vec4((1f / _e277.xxxx.w)).x;
    let _e287 = r0_;
    oC0_.y = vec4((1f / _e287.yyyy.w)).y;
    let _e297 = r0_;
    oC0_.z = vec4((1f / _e297.zzzz.w)).z;
    let _e307 = r1_;
    oC0_.w = _e307.yyyy.w;
    let _e313 = oC0_;
    return Output(_e313);
}
