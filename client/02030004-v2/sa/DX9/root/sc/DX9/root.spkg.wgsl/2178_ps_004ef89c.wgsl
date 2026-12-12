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
    let _e32 = (_e29 * _e31);
    r0_.x = _e32.x;
    r0_.y = _e32.y;
    r0_.z = _e32.z;
    let _e41 = v0_;
    let _e44 = r0_;
    let _e48 = c[3];
    r0_.w = ((_e41.wwww * _e44.wwww) + -(_e48.xxxx)).w;
    let _e58 = c[3];
    let _e63 = c[3];
    r1_.x = (-(_e58.xxxx) + _e63.yyyy).x;
    let _e70 = r1_;
    r1_.x = vec4((1f / _e70.xxxx.w)).x;
    let _e80 = r0_;
    let _e83 = r1_;
    r0_.w = saturate((_e80.wwww * _e83.xxxx)).w;
    let _e91 = r0_;
    let _e96 = c[2];
    r1_.x = (-(_e91.wwww) + _e96.xxxx).x;
    let _e103 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 1f, 0f).yyyy, vec4<f32>(-1f, -0f, 1f, 0f).xxxx, (_e103.xxxx >= vec4(0f)));
    let _e123 = r1_;
    if ((((_e123.x < 0f) || (_e123.y < 0f)) || (_e123.z < 0f)) || (_e123.w < 0f)) {
        discard;
    }
    let _e137 = v2_;
    let _e144 = min(_e137, vec4<f32>(-1f, -0f, 1f, 0f).zzzz);
    r1_.x = _e144.x;
    r1_.y = _e144.y;
    r1_.z = _e144.z;
    let _e153 = r0_;
    let _e155 = r1_;
    let _e157 = v1_;
    let _e159 = ((_e153 * _e155) + _e157);
    r0_.x = _e159.x;
    r0_.y = _e159.y;
    r0_.z = _e159.z;
    let _e168 = r0_;
    let _e171 = c[1];
    let _e173 = (_e168 * _e171.xxxx);
    r0_.x = _e173.x;
    r0_.y = _e173.y;
    r0_.z = _e173.z;
    let _e182 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e182.xxxx.w))).x;
    let _e192 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e192.yyyy.w))).y;
    let _e202 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e202.zzzz.w))).z;
    let _e212 = r0_;
    oC0_.x = vec4((1f / _e212.xxxx.w)).x;
    let _e222 = r0_;
    oC0_.y = vec4((1f / _e222.yyyy.w)).y;
    let _e232 = r0_;
    oC0_.z = vec4((1f / _e232.zzzz.w)).z;
    let _e242 = r0_;
    oC0_.w = _e242.wwww.w;
    let _e248 = oC0_;
    return Output(_e248);
}
