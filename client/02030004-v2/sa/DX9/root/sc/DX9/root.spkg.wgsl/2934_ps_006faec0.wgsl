struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v0_;
    let _e8 = _e7.zwzw;
    let _e13 = textureSample(t0_, s0_, _e8.xy);
    r0_ = _e13;
    let _e16 = r0_;
    let _e19 = c[2];
    let _e22 = (_e16 + -(_e19.xxxx));
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e38 = (_e31 * vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).yyyy);
    r1_.x = _e38.x;
    r1_.y = _e38.y;
    r1_.z = _e38.z;
    let _e47 = r0_;
    let _e49 = r1_;
    let _e59 = select(vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx, _e49, (_e47 >= vec4(0f)));
    r0_.x = _e59.x;
    r0_.y = _e59.y;
    r0_.z = _e59.z;
    let _e68 = v0_;
    let _e73 = textureSample(t0_, s0_, _e68.xy);
    r1_ = _e73;
    let _e76 = r1_;
    let _e79 = c[2];
    let _e82 = (_e76 + -(_e79.xxxx));
    r1_.x = _e82.x;
    r1_.y = _e82.y;
    r1_.z = _e82.z;
    let _e91 = r1_;
    let _e98 = max(_e91, vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx);
    r2_.x = _e98.x;
    r2_.y = _e98.y;
    r2_.z = _e98.z;
    let _e107 = r0_;
    let _e109 = r2_;
    let _e110 = (_e107 + _e109);
    r0_.x = _e110.x;
    r0_.y = _e110.y;
    r0_.z = _e110.z;
    let _e119 = v1_;
    let _e124 = textureSample(t0_, s0_, _e119.xy);
    r1_ = _e124;
    let _e127 = r1_;
    let _e130 = c[2];
    let _e133 = (_e127 + -(_e130.xxxx));
    r1_.x = _e133.x;
    r1_.y = _e133.y;
    r1_.z = _e133.z;
    let _e142 = r1_;
    let _e149 = (_e142 * vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).zzzz);
    r2_.x = _e149.x;
    r2_.y = _e149.y;
    r2_.z = _e149.z;
    let _e158 = r1_;
    let _e160 = r2_;
    let _e170 = select(vec4<f32>(0f, 0.6666667f, 0.33333334f, 0f).xxxx, _e160, (_e158 >= vec4(0f)));
    r1_.x = _e170.x;
    r1_.y = _e170.y;
    r1_.z = _e170.z;
    let _e179 = r0_;
    let _e181 = r1_;
    let _e182 = (_e179 + _e181);
    r0_.x = _e182.x;
    r0_.y = _e182.y;
    r0_.z = _e182.z;
    let _e191 = r0_;
    let _e194 = c[1];
    let _e195 = (_e191 * _e194);
    r0_.x = _e195.x;
    r0_.y = _e195.y;
    r0_.z = _e195.z;
    let _e204 = r0_;
    let _e206 = v2_;
    let _e208 = (_e204 * _e206.xxxx);
    r0_.x = _e208.x;
    r0_.y = _e208.y;
    r0_.z = _e208.z;
    let _e217 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e217.xxxx.w))).x;
    let _e227 = r0_;
    oC0_.x = vec4((1f / _e227.xxxx.w)).x;
    let _e237 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e237.yyyy.w))).x;
    let _e247 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e247.zzzz.w))).y;
    let _e257 = r0_;
    oC0_.z = vec4((1f / _e257.yyyy.w)).z;
    let _e267 = r0_;
    oC0_.y = vec4((1f / _e267.xxxx.w)).y;
    let _e278 = c[1];
    oC0_.w = _e278.wwww.w;
    let _e284 = oC0_;
    return Output(_e284);
}
