struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    r0_ = _e6;
    let _e9 = v0_;
    let _e11 = r0_;
    let _e14 = c[3];
    r0_ = ((_e9 * _e11) + _e14);
    let _e19 = r0_;
    r1_.x = vec4(dot(_e19.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e34 = c[4];
    let _e36 = r1_;
    let _e39 = r0_;
    r2_ = mix(_e39, _e36.xxxx, _e34);
    let _e43 = v1_;
    let _e44 = _e43.zwzw;
    let _e49 = textureSample(t0_, s0_, _e44.xy);
    r0_ = _e49;
    let _e52 = r0_;
    let _e55 = r2_;
    r0_.y = (_e52.xxxx * _e55.wwww).y;
    let _e62 = r2_;
    let _e65 = r0_;
    let _e70 = c[1];
    r0_.x = ((_e62.wwww * -(_e65.xxxx)) + _e70.xxxx).x;
    let _e78 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e78.xxxx >= vec4(0f)));
    let _e98 = r1_;
    if ((((_e98.x < 0f) || (_e98.y < 0f)) || (_e98.z < 0f)) || (_e98.w < 0f)) {
        discard;
    }
    let _e112 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e112.xxxx.w))).x;
    let _e122 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e122.yyyy.w))).z;
    let _e132 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e132.zzzz.w))).w;
    let _e142 = r0_;
    oC0_.x = vec4((1f / _e142.xxxx.w)).x;
    let _e152 = r0_;
    oC0_.y = vec4((1f / _e152.zzzz.w)).y;
    let _e162 = r0_;
    oC0_.z = vec4((1f / _e162.wwww.w)).z;
    let _e172 = r0_;
    oC0_.w = _e172.yyyy.w;
    let _e178 = oC0_;
    return Output(_e178);
}
