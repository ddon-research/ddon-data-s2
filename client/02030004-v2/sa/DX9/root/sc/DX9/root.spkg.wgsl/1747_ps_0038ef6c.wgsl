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
    let _e61 = r0_;
    let _e66 = c[1];
    r1_.x = (-(_e61.wwww) + _e66.xxxx).x;
    let _e73 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e73.xxxx >= vec4(0f)));
    let _e93 = r1_;
    if ((((_e93.x < 0f) || (_e93.y < 0f)) || (_e93.z < 0f)) || (_e93.w < 0f)) {
        discard;
    }
    let _e107 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e107.xxxx.w))).x;
    let _e117 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e117.yyyy.w))).y;
    let _e127 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e127.zzzz.w))).z;
    let _e137 = r0_;
    oC0_.x = vec4((1f / _e137.xxxx.w)).x;
    let _e147 = r0_;
    oC0_.y = vec4((1f / _e147.yyyy.w)).y;
    let _e157 = r0_;
    oC0_.z = vec4((1f / _e157.zzzz.w)).z;
    let _e167 = r0_;
    oC0_.w = _e167.wwww.w;
    let _e173 = oC0_;
    return Output(_e173);
}
