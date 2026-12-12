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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r1_ = (_e13.yyyy * _e16);
    let _e20 = r1_;
    r0_.x = vec4(dot(_e20.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e34 = r0_;
    let _e37 = v0_;
    let _e40 = r0_;
    r0_ = ((_e34.yyyy * -(_e37)) + _e40.xxxx);
    let _e47 = c[2];
    let _e49 = r0_;
    let _e51 = r1_;
    r0_ = ((_e47 * _e49) + _e51);
    let _e56 = r0_;
    let _e61 = c[1];
    r1_.x = (-(_e56.wwww) + _e61.xxxx).x;
    let _e68 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e68.xxxx >= vec4(0f)));
    let _e88 = r1_;
    if ((((_e88.x < 0f) || (_e88.y < 0f)) || (_e88.z < 0f)) || (_e88.w < 0f)) {
        discard;
    }
    let _e102 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e102.xxxx.w))).x;
    let _e112 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e112.yyyy.w))).y;
    let _e122 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e122.zzzz.w))).z;
    let _e132 = r0_;
    oC0_.x = vec4((1f / _e132.xxxx.w)).x;
    let _e142 = r0_;
    oC0_.y = vec4((1f / _e142.yyyy.w)).y;
    let _e152 = r0_;
    oC0_.z = vec4((1f / _e152.zzzz.w)).z;
    let _e162 = r0_;
    oC0_.w = _e162.wwww.w;
    let _e168 = oC0_;
    return Output(_e168);
}
