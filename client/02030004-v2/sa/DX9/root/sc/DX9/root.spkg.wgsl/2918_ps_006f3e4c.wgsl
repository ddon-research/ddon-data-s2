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
var<private> r2_: vec4<f32>;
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
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    r1_ = (_e25 * _e27);
    let _e31 = r1_;
    r2_.x = vec4(dot(_e31.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e45 = r0_;
    let _e47 = v0_;
    let _e50 = r2_;
    r0_ = ((_e45 * -(_e47)) + _e50.xxxx);
    let _e57 = c[2];
    let _e59 = r0_;
    let _e61 = r1_;
    r0_ = ((_e57 * _e59) + _e61);
    let _e66 = r0_;
    let _e71 = c[1];
    r1_.x = (-(_e66.wwww) + _e71.xxxx).x;
    let _e78 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e78.xxxx >= vec4(0f)));
    let _e98 = r1_;
    if ((((_e98.x < 0f) || (_e98.y < 0f)) || (_e98.z < 0f)) || (_e98.w < 0f)) {
        discard;
    }
    let _e112 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e112.xxxx.w))).x;
    let _e122 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e122.yyyy.w))).y;
    let _e132 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e132.zzzz.w))).z;
    let _e142 = r0_;
    oC0_.x = vec4((1f / _e142.xxxx.w)).x;
    let _e152 = r0_;
    oC0_.y = vec4((1f / _e152.yyyy.w)).y;
    let _e162 = r0_;
    oC0_.z = vec4((1f / _e162.zzzz.w)).z;
    let _e172 = r0_;
    oC0_.w = _e172.wwww.w;
    let _e178 = oC0_;
    return Output(_e178);
}
