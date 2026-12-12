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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = v1_;
    let _e14 = _e13.zwzw;
    let _e19 = textureSample(t1_, s1_, _e14.xy);
    r1_ = _e19;
    let _e22 = r1_;
    let _e24 = r1_;
    let _e25 = (_e22 * _e24);
    r1_.x = _e25.x;
    r1_.y = _e25.y;
    r1_.z = _e25.z;
    let _e34 = r0_;
    let _e37 = v0_;
    r0_ = (_e34.yyyy * _e37);
    let _e41 = r0_;
    let _e43 = r1_;
    r0_ = (_e41 * _e43);
    let _e48 = c[2];
    r1_ = _e48;
    let _e51 = r0_;
    let _e53 = r1_;
    let _e56 = c[3];
    r0_ = ((_e51 * _e53) + _e56);
    let _e61 = v1_;
    let _e62 = _e61.zwzw;
    let _e67 = textureSample(t2_, s2_, _e62.xy);
    r1_ = _e67;
    let _e70 = r0_;
    let _e73 = r1_;
    r1_.y = (_e70.wwww * _e73.xxxx).y;
    let _e80 = r0_;
    let _e83 = r1_;
    let _e88 = c[1];
    r0_.w = ((_e80.wwww * -(_e83.xxxx)) + _e88.xxxx).w;
    let _e96 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e96.wwww >= vec4(0f)));
    let _e116 = r2_;
    if ((((_e116.x < 0f) || (_e116.y < 0f)) || (_e116.z < 0f)) || (_e116.w < 0f)) {
        discard;
    }
    let _e130 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e130.xxxx.w))).x;
    let _e140 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e140.yyyy.w))).y;
    let _e150 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e150.zzzz.w))).z;
    let _e160 = r0_;
    oC0_.x = vec4((1f / _e160.xxxx.w)).x;
    let _e170 = r0_;
    oC0_.y = vec4((1f / _e170.yyyy.w)).y;
    let _e180 = r0_;
    oC0_.z = vec4((1f / _e180.zzzz.w)).z;
    let _e190 = r1_;
    oC0_.w = _e190.yyyy.w;
    let _e196 = oC0_;
    return Output(_e196);
}
