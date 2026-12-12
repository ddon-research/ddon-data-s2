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
    let _e95 = c[3];
    r0_.w = (_e91.wwww * _e95.zzzz).w;
    let _e102 = r0_;
    r0_.w = (_e102.wwww * vec4<f32>(-5.77078f, 1f, -1f, -0f).xxxx).w;
    let _e115 = r0_;
    r0_.w = vec4(exp2(_e115.wwww.w)).w;
    let _e124 = r0_;
    r0_.w = (-(_e124.wwww) + vec4<f32>(-5.77078f, 1f, -1f, -0f).yyyy).w;
    let _e138 = r0_;
    let _e143 = c[2];
    r1_.x = (-(_e138.wwww) + _e143.xxxx).x;
    let _e150 = r1_;
    r1_ = select(vec4<f32>(-5.77078f, 1f, -1f, -0f).wwww, vec4<f32>(-5.77078f, 1f, -1f, -0f).zzzz, (_e150.xxxx >= vec4(0f)));
    let _e170 = r1_;
    if ((((_e170.x < 0f) || (_e170.y < 0f)) || (_e170.z < 0f)) || (_e170.w < 0f)) {
        discard;
    }
    let _e184 = v2_;
    let _e191 = min(_e184, vec4<f32>(-5.77078f, 1f, -1f, -0f).yyyy);
    r1_.x = _e191.x;
    r1_.y = _e191.y;
    r1_.z = _e191.z;
    let _e200 = r0_;
    let _e202 = r1_;
    let _e204 = v1_;
    let _e206 = ((_e200 * _e202) + _e204);
    r0_.x = _e206.x;
    r0_.y = _e206.y;
    r0_.z = _e206.z;
    let _e215 = r0_;
    let _e218 = c[1];
    let _e220 = (_e215 * _e218.xxxx);
    r0_.x = _e220.x;
    r0_.y = _e220.y;
    r0_.z = _e220.z;
    let _e229 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e229.xxxx.w))).x;
    let _e239 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e239.yyyy.w))).y;
    let _e249 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e249.zzzz.w))).z;
    let _e259 = r0_;
    oC0_.x = vec4((1f / _e259.xxxx.w)).x;
    let _e269 = r0_;
    oC0_.y = vec4((1f / _e269.yyyy.w)).y;
    let _e279 = r0_;
    oC0_.z = vec4((1f / _e279.zzzz.w)).z;
    let _e289 = r0_;
    oC0_.w = _e289.wwww.w;
    let _e295 = oC0_;
    return Output(_e295);
}
