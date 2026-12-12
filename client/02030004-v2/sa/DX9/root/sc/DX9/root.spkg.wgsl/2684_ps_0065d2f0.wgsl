struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    let _e11 = v4_;
    let _e16 = textureSample(t0_, s0_, _e11.xy);
    r0_ = _e16;
    let _e19 = r0_;
    let _e21 = r0_;
    let _e22 = (_e19 * _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e33 = v0_;
    r1_ = (_e31 * _e33);
    let _e37 = v0_;
    let _e40 = r0_;
    let _e45 = c[2];
    r0_.x = ((_e37.wwww * -(_e40.wwww)) + _e45.xxxx).x;
    let _e53 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, -1.442695f, 1f).yyyy, vec4<f32>(-1f, -0f, -1.442695f, 1f).xxxx, (_e53.xxxx >= vec4(0f)));
    let _e73 = r0_;
    if ((((_e73.x < 0f) || (_e73.y < 0f)) || (_e73.z < 0f)) || (_e73.w < 0f)) {
        discard;
    }
    let _e88 = c[3];
    let _e90 = v3_;
    let _e92 = (_e88 + -(_e90));
    r0_.x = _e92.x;
    r0_.y = _e92.y;
    r0_.z = _e92.z;
    let _e101 = r0_;
    let _e103 = r0_;
    r0_.x = vec4(dot(_e101.xyz, _e103.xyz)).x;
    let _e112 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e112.xxxx.w))).x;
    let _e122 = r0_;
    r0_.x = vec4((1f / _e122.xxxx.w)).x;
    let _e132 = r0_;
    let _e136 = c[3];
    r0_.x = (_e132.xxxx + -(_e136.wwww)).x;
    let _e144 = r0_;
    let _e148 = c[4];
    r0_.y = (_e144.xxxx * _e148.wwww).y;
    let _e155 = r0_;
    r0_.y = (_e155.yyyy * vec4<f32>(-1f, -0f, -1.442695f, 1f).zzzz).y;
    let _e168 = r0_;
    r0_.y = vec4(exp2(_e168.yyyy.w)).y;
    let _e177 = r0_;
    let _e180 = r0_;
    r0_.x = select(vec4<f32>(-1f, -0f, -1.442695f, 1f).wwww, _e180.yyyy, (_e177.xxxx >= vec4(0f))).x;
    let _e196 = r0_;
    let _e199 = r1_;
    let _e202 = c[4];
    let _e203 = mix(_e202, _e199, _e196.xxxx);
    r2_.x = _e203.x;
    r2_.y = _e203.y;
    r2_.z = _e203.z;
    let _e212 = v2_;
    let _e219 = min(_e212, vec4<f32>(-1f, -0f, -1.442695f, 1f).wwww);
    r0_.x = _e219.x;
    r0_.y = _e219.y;
    r0_.z = _e219.z;
    let _e228 = r2_;
    let _e230 = r0_;
    let _e232 = v1_;
    let _e234 = ((_e228 * _e230) + _e232);
    r0_.x = _e234.x;
    r0_.y = _e234.y;
    r0_.z = _e234.z;
    let _e243 = r0_;
    let _e246 = c[1];
    let _e248 = (_e243 * _e246.xxxx);
    r0_.x = _e248.x;
    r0_.y = _e248.y;
    r0_.z = _e248.z;
    let _e257 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e257.xxxx.w))).x;
    let _e267 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e267.yyyy.w))).y;
    let _e277 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e277.zzzz.w))).z;
    let _e287 = r0_;
    oC0_.x = vec4((1f / _e287.xxxx.w)).x;
    let _e297 = r0_;
    oC0_.y = vec4((1f / _e297.yyyy.w)).y;
    let _e307 = r0_;
    oC0_.z = vec4((1f / _e307.zzzz.w)).z;
    let _e317 = r1_;
    oC0_.w = _e317.wwww.w;
    let _e323 = oC0_;
    return Output(_e323);
}
