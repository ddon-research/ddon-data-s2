struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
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
    let _e19 = v1_;
    let _e20 = _e19.zwzw;
    let _e25 = textureSample(t0_, s0_, _e20.xy);
    r1_ = _e25;
    let _e28 = r0_;
    let _e31 = r1_;
    r1_.y = (_e28.wwww * _e31.xxxx).y;
    let _e38 = r0_;
    let _e41 = r1_;
    let _e46 = c[1];
    r0_.w = ((_e38.wwww * -(_e41.xxxx)) + _e46.xxxx).w;
    let _e54 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e54.wwww >= vec4(0f)));
    let _e74 = r2_;
    if ((((_e74.x < 0f) || (_e74.y < 0f)) || (_e74.z < 0f)) || (_e74.w < 0f)) {
        discard;
    }
    let _e88 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e88.xxxx.w))).x;
    let _e98 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e98.yyyy.w))).y;
    let _e108 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e108.zzzz.w))).z;
    let _e118 = r0_;
    oC0_.x = vec4((1f / _e118.xxxx.w)).x;
    let _e128 = r0_;
    oC0_.y = vec4((1f / _e128.yyyy.w)).y;
    let _e138 = r0_;
    oC0_.z = vec4((1f / _e138.zzzz.w)).z;
    let _e148 = r1_;
    oC0_.w = _e148.yyyy.w;
    let _e154 = oC0_;
    return Output(_e154);
}
